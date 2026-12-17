/* Game entry point.
 * Desktop: `<exe> <game_dir> [-v|-vv|-vvv] [-f]`; ES-DE launches this with the
 * game folder as the argument.
 * Android: built into libx2_<game>.so as x2_game_main(), called by the launcher
 * (launcher.c, libmain.so) once it has found and identified the game folder.
 * X2_GAME_TABLES names this build's game descriptor (x2g_<game>, generated).
 * X2_PLAYER: x2-player, the launcher's host. It has no game built in and loads
 * one compiled as a library (`--game-lib <file>`, exporting x2_game_tables). Without
 * --game-lib it finds the library the launcher built for the folder's game.exe in the
 * launcher's data folder (as the launcher finds it, or `--data <folder>` / X2_DATA), with the game's
 * saved settings (work/games/<id>/x2.env). */
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "core.h"

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#elif defined(X2_PLAYER)
#include <dlfcn.h>
#endif

#ifdef X2_GAME_LIB
#define main x2_game_main
__attribute__((visibility("default"))) int x2_game_main(int argc, char **argv);
#endif

#ifndef X2_PLAYER
extern const X2GameTables X2_GAME_TABLES;
#endif

#ifdef X2_PLAYER
#include <dirent.h>
#include <sys/stat.h>

#include "game_exe.h"

#define LAUNCHER_ID "io.github.typex2-recomp.launcher"
#ifdef _WIN32
#define LIB_NAME "game.dll"
#elif defined(__APPLE__)
#define LIB_NAME "game.dylib"
#else
#define LIB_NAME "game.so"
#endif

static void *lib_open(const char *path) {
#ifdef _WIN32
    return (void *)LoadLibraryA(path);
#else
    return dlopen(path, RTLD_NOW | RTLD_LOCAL);
#endif
}
static const X2GameTables *lib_tables(void *h) {
#ifdef _WIN32
    return (const X2GameTables *)(void *)GetProcAddress((HMODULE)h, "x2_game_tables");
#else
    return dlsym(h, "x2_game_tables");
#endif
}
static void lib_close(void *h) {
#ifdef _WIN32
    FreeLibrary((HMODULE)h);
#else
    dlclose(h);
#endif
}

static bool is_file(const char *p) {
    struct stat st;
    return stat(p, &st) == 0 && S_ISREG(st.st_mode);
}
static bool is_dir(const char *p) {
    struct stat st;
    return stat(p, &st) == 0 && S_ISDIR(st.st_mode);
}

/* Portable: portable.txt beside the app (the AppImage file's folder; on Windows the launcher's,
 * two above kit\bin\x2-player.exe) keeps the data in data/ there. */
static bool portable_dir(char *out, size_t n) {
    char home[1024], mark[1100];
    const char *img = getenv("APPIMAGE");
    if (img && *img) {
        snprintf(home, sizeof home, "%s", img);
        char *s = strrchr(home, '/');
        if (!s) return false;
        *s = 0;
    } else {
#ifdef _WIN32
        DWORD len = GetModuleFileNameA(NULL, home, sizeof home);
        if (len == 0 || len >= sizeof home) return false;
        char *s = strrchr(home, '\\');
        if (!s) return false;
        *s = 0;
        len = (DWORD)strlen(home);
        if (len > 8 && !_stricmp(home + len - 8, "\\kit\\bin")) home[len - 8] = 0;
#else
        return false;
#endif
    }
    snprintf(mark, sizeof mark, "%s/portable.txt", home);
    if (!is_file(mark)) return false;
    return snprintf(out, n, "%s/data", home) > 0;
}

/* The launcher's data folder, looked for as the launcher does (datadir.rs): --data, else
 * X2_DATA, else portable, else the folder chosen in the launcher (data-folder.txt in the default
 * one), else the default: Tauri's app data folder. */
static bool data_dir(const char *opt, char *out, size_t n) {
    const char *e = opt ? opt : getenv("X2_DATA");
    if (e && *e) return snprintf(out, n, "%s", e) > 0;
    if (portable_dir(out, n)) return true;
#ifdef _WIN32
    e = getenv("APPDATA");
    if (!e || !*e) return false;
    snprintf(out, n, "%s\\" LAUNCHER_ID, e);
#elif defined(__APPLE__)
    e = getenv("HOME");
    if (!e || !*e) return false;
    snprintf(out, n, "%s/Library/Application Support/" LAUNCHER_ID, e);
#else
    if ((e = getenv("XDG_DATA_HOME")) && *e)
        snprintf(out, n, "%s/" LAUNCHER_ID, e);
    else if ((e = getenv("HOME")) && *e)
        snprintf(out, n, "%s/.local/share/" LAUNCHER_ID, e);
    else
        return false;
#endif
    char ptr[1100], chosen[1024];
    snprintf(ptr, sizeof ptr, "%s/data-folder.txt", out);
    FILE *f = fopen(ptr, "r");
    if (f) {
        if (fgets(chosen, sizeof chosen, f)) {
            size_t l = strcspn(chosen, "\r\n");
            while (l && (chosen[l - 1] == ' ' || chosen[l - 1] == '\t')) l--;
            chosen[l] = 0;
            /* a drive not plugged in: the default folder, as in the launcher */
            if (l && is_dir(chosen)) snprintf(out, n, "%s", chosen);
        }
        fclose(f);
    }
    return true;
}

static u32 rd32le(const unsigned char *p) { return p[0] | p[1] << 8 | p[2] << 16 | (u32)p[3] << 24; }

/* base, size and entry of the folder's game.exe, as the game libraries record them */
static bool exe_image(const char *dir, X2ImageInfo *im) {
    char exe[1100];
    x2_game_exe(dir, exe, sizeof exe);
    FILE *f = fopen(exe, "rb");
    if (!f) return false;
    unsigned char h[1024];
    size_t n = fread(h, 1, sizeof h, f);
    fclose(f);
    if (n < 64 || h[0] != 'M' || h[1] != 'Z') return false;
    u32 pe = rd32le(h + 0x3c);
    if (pe + 0x58 > n || memcmp(h + pe, "PE\0\0", 4)) return false;
    const unsigned char *opt = h + pe + 24;
    im->base = rd32le(opt + 28);
    im->size = rd32le(opt + 56);
    im->entry = im->base + rd32le(opt + 16);
    return true;
}

/* the settings the launcher saved for this game: they do not replace variables already set */
static void load_settings(const char *path) {
    FILE *f = fopen(path, "r");
    if (!f) return;
    char line[512];
    while (fgets(line, sizeof line, f)) {
        line[strcspn(line, "\r\n")] = 0;
        char *eq = strchr(line, '=');
        if (line[0] == '#' || !eq) continue;
        *eq = 0;
        setenv(line, eq + 1, 0);
    }
    fclose(f);
}

/* Started without --game-lib (a front end or a cabinet starting the game directly): the
 * library the launcher built for this game folder's executable, and its saved settings. */
static const X2GameTables *find_game(const char *dir, const char *data_opt) {
    char data[1024], games[1100];
    X2ImageInfo want;
    if (!data_dir(data_opt, data, sizeof data)) return NULL;
    if (!exe_image(dir, &want)) {
        fprintf(stderr, "x2-player: no game.exe in %s\n", dir);
        return NULL;
    }
    snprintf(games, sizeof games, "%s/work/games", data);
    DIR *d = opendir(games);
    if (!d) {
        fprintf(stderr, "x2-player: no games built in %s: build the game in the launcher first\n", data);
        return NULL;
    }
    const X2GameTables *found = NULL;
    struct dirent *e;
    char path[1300];
    while (!found && (e = readdir(d))) {
        if (e->d_name[0] == '.') continue;
        snprintf(path, sizeof path, "%s/%s/lib/" LIB_NAME, games, e->d_name);
        struct stat st;
        if (stat(path, &st) != 0) continue;
        void *h = lib_open(path);
        if (!h) continue;
        const X2GameTables *t = lib_tables(h);
        const X2ImageInfo *im = t ? t->image : NULL;
        if (im && im->base == want.base && im->size == want.size && im->entry == want.entry) {
            found = t;
            snprintf(path, sizeof path, "%s/%s/x2.env", games, e->d_name);
            load_settings(path);
        } else
            lib_close(h);
    }
    closedir(d);
    if (!found) fprintf(stderr, "x2-player: this game is not built in %s: build it in the launcher first\n", data);
    return found;
}
#endif

int main(int argc, char **argv) {
    const char *dir = NULL;
    bool fullscreen = false;
#ifdef __ANDROID__
    fullscreen = true;
#endif
    const X2GameTables *tables = NULL;
#ifndef X2_PLAYER
    tables = &X2_GAME_TABLES;
#endif
    const char *lib = NULL, *data = NULL;
#ifdef X2_PLAYER
    if (argc > 1 && !strcmp(argv[1], "--read-input")) { /* the launcher's button assignment */
        extern int x2_read_pad_input(void);
        return x2_read_pad_input();
    }
    if (argc > 1 && !strcmp(argv[1], "--list-pads")) { /* the launcher's controller choice */
        extern int x2_list_pads(void);
        return x2_list_pads();
    }
#endif
    for (int i = 1; i < argc; i++) {
        if (!strncmp(argv[i], "-v", 2)) x2_log_level = 1 + (int)strlen(argv[i]) - 1;
        else if (!strcmp(argv[i], "--fullscreen") || !strcmp(argv[i], "-f")) fullscreen = true;
        else if (!strcmp(argv[i], "--game-lib") && i + 1 < argc)
            lib = argv[++i];
        else if (!strcmp(argv[i], "--data") && i + 1 < argc)
            data = argv[++i];
        else dir = argv[i];
    }
#ifdef X2_PLAYER
    if (lib) {
#ifdef _WIN32
        /* the library imports the runtime from this executable (linked against its import library) */
        HMODULE h = LoadLibraryA(lib);
        if (!h) {
            fprintf(stderr, "x2-player: cannot load %s: error %lu\n", lib, (unsigned long)GetLastError());
            return 3;
        }
        tables = (const X2GameTables *)(void *)GetProcAddress(h, "x2_game_tables");
#else
        /* the library's undefined runtime symbols resolve against this executable */
        void *h = dlopen(lib, RTLD_NOW | RTLD_LOCAL);
        if (!h) {
            fprintf(stderr, "x2-player: cannot load %s: %s\n", lib, dlerror());
            return 3;
        }
        tables = dlsym(h, "x2_game_tables");
#endif
        if (!tables) {
            fprintf(stderr, "x2-player: %s is not a game library (no x2_game_tables)\n", lib);
            return 3;
        }
    } else if (dir) {
        if (!(tables = find_game(dir, data))) return 3;
        const char *fs = getenv("X2_FULLSCREEN"); /* the launcher's full-screen setting */
        if (fs && atoi(fs)) fullscreen = true;
    }
#else
    (void)lib;
    (void)data;
#endif
    if (!dir || !tables) {
        fprintf(stderr, "usage: %s <game_dir> [-v|-vv|-vvv] [-f]%s\n", argv[0],
                tables ? "" : " [--game-lib <game library> | --data <launcher data folder>]");
        return 2;
    }
    X2Thread *t = x2_boot(tables, dir);
    {
        /* compiled shaders: ~/.cache (desktop), the app's files folder (Android) */
        extern void gfx_gl_set_cache_dir(const char *base, const char *game);
        char base[512] = "";
#ifdef _WIN32
        const char *h = getenv("LOCALAPPDATA");
        if (h && *h) snprintf(base, sizeof base, "%s", h);
        char full[MAX_PATH];
        const char *d = _fullpath(full, dir, sizeof full) ? full : dir; /* "." -> the folder's name */
        const char *game = strrchr(d, '\\');
        if (!game || (strrchr(d, '/') && strrchr(d, '/') > game)) game = strrchr(d, '/');
#else
        extern const char *x2_platform_cache_base(void);
        const char *h = x2_platform_cache_base(); /* Android: the app's files folder (no HOME there) */
        if (h && *h) snprintf(base, sizeof base, "%s", h);
        else if ((h = getenv("XDG_CACHE_HOME")) && *h)
            snprintf(base, sizeof base, "%s", h);
        else if ((h = getenv("HOME")) && *h) snprintf(base, sizeof base, "%s/.cache", h);
        char full[PATH_MAX];
        const char *d = realpath(dir, full) ? full : dir; /* "." -> the folder's name */
        const char *game = strrchr(d, '/');
#endif
        gfx_gl_set_cache_dir(base, game && game[1] ? game + 1 : d);
    }
    extern int x2_platform_run(X2Thread *guest, bool fullscreen);
    return x2_platform_run(t, fullscreen);
}
