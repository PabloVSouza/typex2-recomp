/* DirectMusic 8 for standard MIDI files (Chaos Breaker's music): IDirectMusic8,
 * IDirectMusicPerformance8, IDirectMusicLoader8 and IDirectMusicSegment8, enough to load a
 * MIDI file as a segment and play it, looped or once, at a master volume.
 *
 * Windows plays these through its software synthesizer and the GS sound set in gm.dls, which
 * can't be redistributed. Here TinySoundFont (MIT) plays them with a General MIDI SoundFont: the
 * one the game's build embeds (X2GameTables.sf2: GeneralUser GS for Chaos Breaker), else the
 * file X2_SOUNDFONT names. Without one, everything succeeds and the music is silent.
 *
 * One sequencer for the whole process: the primary segment last played. The audio backend's
 * pull (x2_dsound_mix -> x2_dmusic_mix) advances it, so music follows the sound clock. */
#include <math.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* the vendored library as it is: its offset macro subtracts from a null pointer */
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wpragmas"
#pragma GCC diagnostic ignored "-Wunknown-warning-option"
#pragma GCC diagnostic ignored "-Wnull-pointer-subtraction"
#define TSF_IMPLEMENTATION
#define TSF_NO_STDIO
#include "../third_party/tsf.h"
#define TML_IMPLEMENTATION
#define TML_NO_STDIO
#include "../third_party/tml.h"
#pragma GCC diagnostic pop

#include "../com.h"
#include "dmusic.h"
#include "dsound.h"

#define S_FALSE                   1u
#define DMUS_E_LOADER_FAILEDOPEN  0x88781181u
#define DMUS_E_UNSUPPORTED_STREAM 0x88781205u
#define DMUS_OBJ_FILENAME         0x10u
#define DMUS_OBJ_FULLPATH         0x40u
#define DMUS_OBJ_MEMORY           0x400u
#define DMUS_SEG_REPEAT_INFINITE  0xFFFFFFFFu
#define GUID_PERF_MASTER_VOLUME   0xd2ac28b1u /* {d2ac28b1-b39b-11d1-8704-00600893b1bd} */
#define DMUS_PPQ                  768         /* music-time ticks per quarter note */
/* TinySoundFont at 0 dB plays a full General MIDI arrangement near full scale, far above the
 * game's sound effects (Chaos Breaker's attract music peaked at +5 dBFS). -12 dB is about
 * FluidSynth's default gain and puts the music level with the effects, as on the cabinet. */
#define SYNTH_GAIN_DB -12.f

typedef struct Segment {
    X2ComObj com;
    tml_message *midi; /* tml_load_memory's list, one allocation */
    u32 length_ms;
    u32 repeats;
} Segment;

typedef struct {
    X2ComObj com;
} Plain; /* the IDirectMusic8, performance and loader objects keep no state of their own */

static pthread_mutex_t dm_lock = PTHREAD_MUTEX_INITIALIZER;
static tsf *synth;          /* loaded once, on the first performance */
static u32 synth_rate;      /* the output rate synth is set up for */
static Segment *playing;    /* the segment being played, or NULL */
static tml_message *cursor; /* its next message */
static double pos_ms;       /* position in it */
static u32 repeats_left;
static float master = 1.f; /* GUID_PerfMasterVolume as gain */
static s32 master_db100;   /* ... as the game set it (hundredths of dB) */

static void load_synth(void) {
    static bool tried;
    if (tried) return;
    tried = true;
    const char *path = getenv("X2_SOUNDFONT");
    if (path && *path) {
        FILE *f = fopen(path, "rb");
        if (f) {
            fseek(f, 0, SEEK_END);
            long n = ftell(f);
            fseek(f, 0, SEEK_SET);
            void *buf = n > 0 ? malloc((size_t)n) : NULL;
            if (buf && fread(buf, 1, (size_t)n, f) == (size_t)n) synth = tsf_load_memory(buf, (int)n);
            free(buf);
            fclose(f);
        }
        x2_log("DirectMusic: SoundFont %s%s", path, synth ? "" : " could not be read");
    }
    if (!synth && x2_game && x2_game->sf2) synth = tsf_load_memory(x2_game->sf2, (int)x2_game->sf2_size);
    if (!synth) {
        x2_log("DirectMusic: no SoundFont (X2_SOUNDFONT), the music is silent");
        return;
    }
    tsf_set_max_voices(synth, 256); /* a fixed pool: no allocation in the audio thread */
}

/* back to the state a new performance starts in: no notes, General MIDI programs */
static void reset_channels(void) {
    if (!synth) return;
    tsf_reset(synth);
    for (int ch = 0; ch < 16; ch++) {
        tsf_channel_set_presetnumber(synth, ch, 0, ch == 9);
        tsf_channel_midi_control(synth, ch, TML_ALL_CTRL_OFF, 0);
    }
}

static void stop_locked(void) {
    playing = NULL;
    cursor = NULL;
    if (synth) tsf_note_off_all(synth);
}

static void send(const tml_message *m) {
    switch (m->type) {
    case TML_NOTE_ON:
        if (m->velocity) {
            tsf_channel_note_on(synth, m->channel, m->key, m->velocity / 127.f);
            break;
        }
        /* fall through: a note-on at velocity 0 is a note-off */
    case TML_NOTE_OFF: tsf_channel_note_off(synth, m->channel, m->key); break;
    case TML_PROGRAM_CHANGE: tsf_channel_set_presetnumber(synth, m->channel, m->program, m->channel == 9); break;
    case TML_PITCH_BEND: tsf_channel_set_pitchwheel(synth, m->channel, m->pitch_bend); break;
    case TML_CONTROL_CHANGE: tsf_channel_midi_control(synth, m->channel, m->control, m->control_value); break;
    default: break;
    }
}

void x2_dmusic_mix(float *out, u32 frames, u32 rate) {
    pthread_mutex_lock(&dm_lock);
    if (!synth || (!playing && !tsf_active_voice_count(synth))) {
        pthread_mutex_unlock(&dm_lock);
        return;
    }
    if (synth_rate != rate) {
        tsf_set_output(synth, TSF_STEREO_INTERLEAVED, (int)rate, SYNTH_GAIN_DB);
        synth_rate = rate;
    }
    float tmp[2 * 64];
    for (u32 done = 0; done < frames;) {
        u32 n = frames - done < 64 ? frames - done : 64;
        if (playing) {
            while (cursor && cursor->time <= pos_ms) send(cursor), cursor = cursor->next;
            /* render up to the next message, so events land within a frame */
            double next = cursor ? cursor->time : playing->length_ms;
            double until = ceil((next - pos_ms) * rate / 1000.0);
            if (until >= 1 && until < n) n = (u32)until;
        }
        tsf_render_float(synth, tmp, (int)n, 0);
        for (u32 i = 0; i < 2 * n; i++) out[2 * done + i] += tmp[i] * master;
        done += n;
        if (!playing) continue;
        pos_ms += n * 1000.0 / rate;
        if (!cursor && pos_ms >= playing->length_ms) {
            if (repeats_left) {
                if (repeats_left != DMUS_SEG_REPEAT_INFINITE) repeats_left--;
                pos_ms -= playing->length_ms;
                cursor = playing->midi;
            } else {
                stop_locked();
            }
        }
    }
    pthread_mutex_unlock(&dm_lock);
}

/* ---- IDirectMusicSegment8 ---------------------------------------------------- */
#define SEG Segment *s = COM_THIS(Segment)

static void seg_destroy(X2ComObj *o) {
    Segment *s = (Segment *)o;
    pthread_mutex_lock(&dm_lock);
    if (playing == s) stop_locked();
    pthread_mutex_unlock(&dm_lock);
    tml_free(s->midi);
    free(s);
}
static void G_GetLength(X2Cpu *c) { /* music time at the default 120 bpm */
    SEG;
    WR32(ARG(1), (u32)((u64)s->length_ms * DMUS_PPQ / 500));
    RET(S_OK);
}
static void G_GetRepeats(X2Cpu *c) {
    SEG;
    WR32(ARG(1), s->repeats);
    RET(S_OK);
}
static void G_SetRepeats(X2Cpu *c) {
    SEG;
    s->repeats = ARG(1);
    RET(S_OK);
}
static void G_SetStartPoint(X2Cpu *c) {
    if (ARG(1)) x2_log("DirectMusic: segment start point %d ignored", (s32)ARG(1));
    RET(S_OK);
}
static void G_GetStartPoint(X2Cpu *c) {
    WR32(ARG(1), 0);
    RET(S_OK);
}
static void G_SetLoopPoints(X2Cpu *c) { /* (0, 0) is the whole segment, the only loop we play */
    if (ARG(1) || ARG(2)) x2_log("DirectMusic: loop points %d-%d ignored (whole segment)", (s32)ARG(1), (s32)ARG(2));
    RET(S_OK);
}
static void G_GetLoopPoints(X2Cpu *c) {
    WR32(ARG(1), 0);
    WR32(ARG(2), 0);
    RET(S_OK);
}
static void G_Ok(X2Cpu *c) { RET(S_OK); } /* SetParam (GUID_StandardMIDIFile, downloads), Download, Unload */

/* ---- IDirectMusicLoader8 ------------------------------------------------------- */
static u32 vt_seg;
static u32 new_segment(const void *data, u32 size) {
    tml_message *midi = tml_load_memory(data, (int)size);
    if (!midi) return 0;
    Segment *s = calloc(1, sizeof *s);
    s->midi = midi;
    tml_get_info(midi, NULL, NULL, NULL, NULL, &s->length_ms);
    s->com.destroy = seg_destroy;
    return x2_com_wrap(&s->com, vt_seg, "IDirectMusicSegment8");
}

/* GetObject(DMUS_OBJECTDESC *desc, REFIID, void **out): a segment from memory or a file */
static void L_GetObject(X2Cpu *c) {
    u32 d = ARG(1), valid = RD32(d + 4), out = ARG(3), seg = 0;
    WR32(out, 0);
    if (valid & DMUS_OBJ_MEMORY) {
        seg = new_segment(X2P(RD32(d + 0x348)), RD32(d + 0x340));
    } else if (valid & DMUS_OBJ_FILENAME) {
        char name[260], host[1024];
        u32 i = 0;
        for (; i + 1 < sizeof name && RD16(d + 0x138 + 2 * i); i++) name[i] = (char)RD16(d + 0x138 + 2 * i);
        name[i] = 0;
        if (!(valid & DMUS_OBJ_FULLPATH))
            x2_log("DirectMusic: %s relative to the game folder (no search directory)", name);
        x2_host_path(name, host, sizeof host);
        FILE *f = fopen(host, "rb");
        if (!f) {
            RET(DMUS_E_LOADER_FAILEDOPEN);
            return;
        }
        fseek(f, 0, SEEK_END);
        long n = ftell(f);
        fseek(f, 0, SEEK_SET);
        void *buf = n > 0 ? malloc((size_t)n) : NULL;
        if (buf && fread(buf, 1, (size_t)n, f) == (size_t)n) seg = new_segment(buf, (u32)n);
        free(buf);
        fclose(f);
    } else {
        x2_log("DirectMusic: GetObject with data 0x%x not supported", valid);
    }
    if (!seg) {
        RET(DMUS_E_UNSUPPORTED_STREAM);
        return;
    }
    WR32(out, seg);
    RET(S_OK);
}

/* ---- IDirectMusicPerformance8 ------------------------------------------------- */
static void P_Init(X2Cpu *c) { /* Init / InitAudio(IDirectMusic **, IDirectSound **, ...) */
    if (ARG(1) && !RD32(ARG(1))) WR32(ARG(1), x2_dmusic_create(DMUS_CLASS_DIRECTMUSIC));
    if (ARG(2) && !RD32(ARG(2))) WR32(ARG(2), x2_dsound_create());
    pthread_mutex_lock(&dm_lock);
    load_synth();
    stop_locked();
    reset_channels();
    master = 1.f;
    master_db100 = 0;
    pthread_mutex_unlock(&dm_lock);
    RET(S_OK);
}
static void play(X2Cpu *c, u32 seg_guest, u32 state_out) {
    Segment *s = (Segment *)x2_com_get(seg_guest);
    if (state_out) WR32(state_out, 0); /* no segment states (nothing asks for them yet) */
    if (!s || strcmp(s->com.iface, "IDirectMusicSegment8")) {
        RET(E_FAIL);
        return;
    }
    pthread_mutex_lock(&dm_lock);
    stop_locked();
    if (synth) tsf_reset(synth);
    playing = s;
    cursor = s->midi;
    pos_ms = 0;
    repeats_left = s->repeats;
    pthread_mutex_unlock(&dm_lock);
    RET(S_OK);
}
/* PlaySegment(seg, flags, REFERENCE_TIME start, IDirectMusicSegmentState **) */
static void P_PlaySegment(X2Cpu *c) { play(c, ARG(1), ARG(5)); }
/* PlaySegmentEx(source, name, transition, flags, REFERENCE_TIME start, state **, from, path) */
static void P_PlaySegmentEx(X2Cpu *c) { play(c, ARG(1), ARG(7)); }
static void P_Stop(X2Cpu *c) { /* Stop / StopEx: the given segment, or everything for NULL */
    pthread_mutex_lock(&dm_lock);
    if (playing && (!ARG(1) || x2_com_get(ARG(1)) == &playing->com)) stop_locked();
    pthread_mutex_unlock(&dm_lock);
    RET(S_OK);
}
static void P_IsPlaying(X2Cpu *c) {
    pthread_mutex_lock(&dm_lock);
    bool on = playing && (!ARG(1) || x2_com_get(ARG(1)) == &playing->com);
    pthread_mutex_unlock(&dm_lock);
    RET(on ? S_OK : S_FALSE);
}
static void P_GetGlobalParam(X2Cpu *c) { /* (REFGUID, void *, size) */
    if (RD32(ARG(1)) == GUID_PERF_MASTER_VOLUME && ARG(3) >= 4) {
        WR32(ARG(2), (u32)master_db100);
        RET(S_OK);
        return;
    }
    RET(E_FAIL);
}
static void P_SetGlobalParam(X2Cpu *c) {
    if (RD32(ARG(1)) == GUID_PERF_MASTER_VOLUME && ARG(3) >= 4) {
        s32 v = (s32)RD32(ARG(2));
        pthread_mutex_lock(&dm_lock);
        master_db100 = v;
        master = v <= -9600 ? 0.f : powf(10.f, (float)v / 2000.f);
        pthread_mutex_unlock(&dm_lock);
        RET(S_OK);
        return;
    }
    RET(S_OK); /* other global parameters (tempo, groove level) are accepted and ignored */
}
static void P_CloseDown(X2Cpu *c) {
    pthread_mutex_lock(&dm_lock);
    stop_locked();
    if (synth) tsf_reset(synth);
    pthread_mutex_unlock(&dm_lock);
    RET(S_OK);
}
static void P_GetTime(X2Cpu *c) { /* (REFERENCE_TIME *, MUSIC_TIME *): the sequencer position */
    pthread_mutex_lock(&dm_lock);
    double ms = pos_ms;
    pthread_mutex_unlock(&dm_lock);
    if (ARG(1)) {
        u64 rt = (u64)(ms * 10000.0);
        WR32(ARG(1), (u32)rt);
        WR32(ARG(1) + 4, (u32)(rt >> 32));
    }
    if (ARG(2)) WR32(ARG(2), (u32)(ms * DMUS_PPQ / 500));
    RET(S_OK);
}

/* ---- IDirectMusic8 -------------------------------------------------------------- */
static void D_EnumPort(X2Cpu *c) { RET(S_FALSE); } /* no ports to list: the default one plays */
static void D_GetDefaultPort(X2Cpu *c) {
    /* CLSID_DirectMusicSynth {58c2b4d0-46e7-11d1-89ac-00a0c9054129} */
    static const u8 synth_guid[16] = {0xd0, 0xb4, 0xc2, 0x58, 0xe7, 0x46, 0xd1, 0x11,
                                      0x89, 0xac, 0x00, 0xa0, 0xc9, 0x05, 0x41, 0x29};
    memcpy(X2P(ARG(1)), synth_guid, 16);
    RET(S_OK);
}

#define M(name, fn, n) {#name, fn, n}
#define U(name, n)     {#name, NULL, n}
#define IUNKNOWN                                                                                                       \
    M(QueryInterface, x2_com_QueryInterface_self, 3), M(AddRef, x2_com_AddRef, 1), M(Release, x2_com_Release, 1)

u32 x2_dmusic_create(DMusicClass cls) {
    static u32 vt_dm, vt_perf, vt_loader;
    if (!vt_dm) {
        static const X2Method dm[] = {
            IUNKNOWN,
            M(EnumPort, D_EnumPort, 3),
            U(CreateMusicBuffer, 4),
            U(CreatePort, 5),
            U(EnumMasterClock, 3),
            U(GetMasterClock, 3),
            U(SetMasterClock, 2),
            M(Activate, G_Ok, 2),
            M(GetDefaultPort, D_GetDefaultPort, 2),
            M(SetDirectSound, G_Ok, 3),
            U(SetExternalMasterClock, 2),
        };
        vt_dm = x2_com_vtable("IDirectMusic8", dm, sizeof dm / sizeof *dm);
        static const X2Method perf[] = {
            IUNKNOWN,
            M(Init, P_Init, 4),
            M(PlaySegment, P_PlaySegment, 6),
            M(Stop, P_Stop, 5),
            U(GetSegmentState, 3),
            U(SetPrepareTime, 2),
            U(GetPrepareTime, 2),
            U(SetBumperLength, 2),
            U(GetBumperLength, 2),
            U(SendPMsg, 2),
            U(MusicToReferenceTime, 3),
            U(ReferenceToMusicTime, 4),
            M(IsPlaying, P_IsPlaying, 3),
            M(GetTime, P_GetTime, 3),
            U(AllocPMsg, 3),
            U(FreePMsg, 2),
            U(GetGraph, 2),
            U(SetGraph, 2),
            U(SetNotificationHandle, 4),
            U(GetNotificationPMsg, 2),
            U(AddNotificationType, 2),
            U(RemoveNotificationType, 2),
            U(AddPort, 2),
            U(RemovePort, 2),
            U(AssignPChannelBlock, 4),
            U(AssignPChannel, 5),
            U(PChannelInfo, 5),
            U(DownloadInstrument, 6),
            U(Invalidate, 3),
            U(GetParam, 7),
            U(SetParam, 6),
            M(GetGlobalParam, P_GetGlobalParam, 4),
            M(SetGlobalParam, P_SetGlobalParam, 4),
            U(GetLatencyTime, 2),
            U(GetQueueTime, 2),
            U(AdjustTime, 3),
            M(CloseDown, P_CloseDown, 1),
            U(GetResolvedTime, 5),
            U(MIDIToMusic, 6),
            U(MusicToMIDI, 6),
            U(TimeToRhythm, 7),
            U(RhythmToTime, 6),
            M(InitAudio, P_Init, 8),
            M(PlaySegmentEx, P_PlaySegmentEx, 10),
            M(StopEx, P_Stop, 5),
            U(ClonePMsg, 3),
            U(CreateAudioPath, 4),
            U(CreateStandardAudioPath, 5),
            U(SetDefaultAudioPath, 2),
            U(GetDefaultAudioPath, 2),
            U(GetParamEx, 8),
            U(SetParamEx, 7),
        };
        vt_perf = x2_com_vtable("IDirectMusicPerformance8", perf, sizeof perf / sizeof *perf);
        static const X2Method loader[] = {
            IUNKNOWN,
            M(GetObject, L_GetObject, 4),
            U(SetObject, 2),
            U(SetSearchDirectory, 4),
            U(ScanDirectory, 4),
            U(CacheObject, 2),
            U(ReleaseObject, 2),
            M(ClearCache, G_Ok, 2),
            M(EnableCache, G_Ok, 3),
            U(EnumObject, 4),
            M(CollectGarbage, G_Ok, 1),
            U(ReleaseObjectByUnknown, 2),
            U(LoadObjectFromFile, 5),
        };
        vt_loader = x2_com_vtable("IDirectMusicLoader8", loader, sizeof loader / sizeof *loader);
        static const X2Method seg[] = {
            IUNKNOWN,
            M(GetLength, G_GetLength, 2),
            U(SetLength, 2),
            M(GetRepeats, G_GetRepeats, 2),
            M(SetRepeats, G_SetRepeats, 2),
            U(GetDefaultResolution, 2),
            U(SetDefaultResolution, 2),
            U(GetTrack, 5),
            U(GetTrackGroup, 3),
            U(InsertTrack, 3),
            U(RemoveTrack, 2),
            U(InitPlay, 5),
            U(GetGraph, 2),
            U(SetGraph, 2),
            U(AddNotificationType, 2),
            U(RemoveNotificationType, 2),
            U(GetParam, 7),
            M(SetParam, G_Ok, 6),
            U(Clone, 4),
            M(SetStartPoint, G_SetStartPoint, 2),
            M(GetStartPoint, G_GetStartPoint, 2),
            M(SetLoopPoints, G_SetLoopPoints, 3),
            M(GetLoopPoints, G_GetLoopPoints, 3),
            U(SetPChannelsUsed, 3),
            U(SetTrackConfig, 6),
            U(GetAudioPathConfig, 2),
            U(Compose, 5),
            M(Download, G_Ok, 2),
            M(Unload, G_Ok, 2),
        };
        vt_seg = x2_com_vtable("IDirectMusicSegment8", seg, sizeof seg / sizeof *seg);
    }
    Plain *o = calloc(1, sizeof *o);
    switch (cls) {
    case DMUS_CLASS_DIRECTMUSIC: return x2_com_wrap(&o->com, vt_dm, "IDirectMusic8");
    case DMUS_CLASS_PERFORMANCE: return x2_com_wrap(&o->com, vt_perf, "IDirectMusicPerformance8");
    case DMUS_CLASS_LOADER: return x2_com_wrap(&o->com, vt_loader, "IDirectMusicLoader8");
    }
    free(o);
    return 0;
}
