# The runtime, shared by every game build:
#   x2rt        standalone platform (SDL3 window/audio/input): desktop and the Android app
#   x2rt_retro  libretro platform: the RetroArch core (x2_add_libretro_core)
# Movies need FFmpeg (optional: without it they are skipped).
find_package(PkgConfig QUIET)
if(PkgConfig_FOUND AND NOT CMAKE_CROSSCOMPILING) # host pkg-config would find the host's FFmpeg
  pkg_check_modules(FFMPEG IMPORTED_TARGET libavformat libavcodec libswscale libswresample libavutil)
endif()
set(X2_HAVE_FFMPEG OFF)
if(FFMPEG_FOUND AND NOT CMAKE_CROSSCOMPILING)
  set(X2_HAVE_FFMPEG ON)
elseif(ANDROID)
  # static FFmpeg cross-built by tools/android/build_ffmpeg.sh (WMV/WMA only)
  set(X2_FFMPEG_ANDROID ${CMAKE_SOURCE_DIR}/third_party/ffmpeg-android CACHE PATH "Android FFmpeg prefix")
  if(EXISTS ${X2_FFMPEG_ANDROID}/lib/libavcodec.a)
    add_library(x2_ffmpeg INTERFACE)
    target_include_directories(x2_ffmpeg INTERFACE ${X2_FFMPEG_ANDROID}/include)
    foreach(l avformat avcodec swscale swresample avutil)
      target_link_libraries(x2_ffmpeg INTERFACE ${X2_FFMPEG_ANDROID}/lib/lib${l}.a)
    endforeach()
    target_link_libraries(x2_ffmpeg INTERFACE m)
    add_library(PkgConfig::FFMPEG ALIAS x2_ffmpeg)
    set(X2_HAVE_FFMPEG ON)
  else()
    message(STATUS "Android FFmpeg not found in ${X2_FFMPEG_ANDROID}: movies disabled "
                   "(build it with tools/android/build_ffmpeg.sh)")
  endif()
endif()
message(STATUS "x2: movies ${X2_HAVE_FFMPEG}")

# GDI text: CoreText on Apple by default, stb_truetype (system TrueType/OpenType fonts) elsewhere
if(APPLE)
  option(X2_FONT_CORETEXT "Use CoreText for GDI fonts (else stb_truetype)" ON)
else()
  set(X2_FONT_CORETEXT OFF)
endif()
# everything but the platform layer, compiled once for both runtimes
add_library(x2rt_common OBJECT
  src/boot.c
  src/compat_win.c
  src/png.c
  src/natives.c
  src/padmap.c
  src/cp932.c
  src/mem.c
  src/loader.c
  src/dispatch.c
  src/thread.c
  src/hle/k32_sync.c
  src/hle/k32_file.c
  src/hle/k32_misc.c
  src/hle/idmac.c
  src/hle/nesys.c
  src/hle/xact.c
  src/hle/d3dx_sprite.c
  src/hle/d3dx_font.c
  src/com.c
  src/savestate.c
  src/jvs.c
  src/image.c
  $<IF:$<BOOL:${X2_FONT_CORETEXT}>,src/font_coretext.c,src/font_stb.c>
  $<IF:$<BOOL:${X2_HAVE_FFMPEG}>,src/video_ffmpeg.c,src/video_none.c>
  src/hle/user32.c
  src/hle/d3d9.c
  src/hle/dsound.c
  src/hle/dmusic.c
  src/hle/msvcrt.c
  src/hle/mmio.c
  src/hle/ddraw.c
  src/hle/d3dx9.c
  src/hle/d3dx_effect.c
  src/hle/d3dx_mesh.c
  src/gfx/fx.c
  src/gfx/ffp.c
  src/hle/advapi32.c
  src/txac.c
  src/hle/dshow.c
  src/hle/gdi32.c
  src/hle/net.c
  src/hle/pending.c
  src/gfx/gfx_record.c
  src/gfx/gfx_texconv.c
  src/gfx/gfx_gl.c
  src/gfx/gl_win.c
  src/gfx/gfx_gl_draw.c
  src/gfx/sm3_glsl.c
  src/gfx/d3dasm.c
  src/prof.c
  src/gfx/hlsl_glsl.c)
set_target_properties(x2rt_common PROPERTIES POSITION_INDEPENDENT_CODE ON)
target_include_directories(x2rt_common PUBLIC include)
target_compile_options(x2rt_common PRIVATE -Wall -Wextra -Wno-unused-parameter)
set_source_files_properties(src/boot.c PROPERTIES COMPILE_DEFINITIONS "X2_VERSION=\"${PROJECT_VERSION}\"")
# X2_ASAN=ON: AddressSanitizer on the runtime only (the generated code stays uninstrumented)
option(X2_ASAN "AddressSanitizer for the runtime" OFF)
if(X2_ASAN)
  target_compile_options(x2rt_common PRIVATE -fsanitize=address -fno-omit-frame-pointer)
  target_link_options(x2rt_common PUBLIC -fsanitize=address)
endif()

find_package(Threads REQUIRED)
find_package(ZLIB)
if(NOT ZLIB_FOUND)
  # no system zlib (the launcher's llvm-mingw on Windows has none): its release, built here.
  # Its own CMakeLists needs a CMake older than 3.5, so only the sources are used.
  include(FetchContent)
  FetchContent_Declare(x2_zlib
    URL https://github.com/madler/zlib/releases/download/v1.3.1/zlib-1.3.1.tar.gz
    URL_HASH SHA256=9a93b2b7dfdac77ceba5a558a580e74667dd6fede4585b91eefb60f03b72df23
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
    SOURCE_SUBDIR no-cmake)
  FetchContent_MakeAvailable(x2_zlib)
  set(z ${x2_zlib_SOURCE_DIR})
  add_library(x2_zlib STATIC ${z}/adler32.c ${z}/compress.c ${z}/crc32.c ${z}/deflate.c ${z}/gzclose.c
    ${z}/gzlib.c ${z}/gzread.c ${z}/gzwrite.c ${z}/inflate.c ${z}/infback.c ${z}/inftrees.c ${z}/inffast.c
    ${z}/trees.c ${z}/uncompr.c ${z}/zutil.c)
  set_target_properties(x2_zlib PROPERTIES POSITION_INDEPENDENT_CODE ON)
  target_compile_options(x2_zlib PRIVATE -w)
  target_include_directories(x2_zlib SYSTEM PUBLIC ${z})
  add_library(ZLIB::ZLIB ALIAS x2_zlib)
endif()
target_link_libraries(x2rt_common PUBLIC Threads::Threads m ZLIB::ZLIB)
if(X2_HAVE_FFMPEG)
  target_link_libraries(x2rt_common PUBLIC PkgConfig::FFMPEG)
endif()
if(APPLE)
  target_link_libraries(x2rt_common PUBLIC "-framework OpenGL")
  target_link_libraries(x2rt_common PUBLIC "-framework CoreGraphics" "-framework CoreFoundation")
  target_link_libraries(x2rt_common PUBLIC "-framework CoreText")
elseif(ANDROID)
  target_link_libraries(x2rt_common PUBLIC GLESv3 EGL log android)
else()
  find_package(OpenGL REQUIRED)
  target_link_libraries(x2rt_common PUBLIC OpenGL::GL)
endif()

# ---- Vulkan (Android, Linux, Windows): shaders compiled to SPIR-V by glslang -------
# its library only: no SPIRV-Tools, no standalone tools (those need Python).
# Apple uses Metal (no MoltenVK). The desktop libretro core links no Vulkan library: it takes
# the entry points from RetroArch (gfx/vk_api.h), so a core export needs only the headers
# (the system's, else Vulkan-Headers fetched), not a Vulkan SDK.
option(X2_STANDALONE "Build the standalone executables / Android app (needs SDL3)" ON)
option(X2_DESKTOP_VULKAN "Vulkan renderer in the standalone build on Linux and Windows" ON)
option(X2_LIBRETRO "Build the libretro core (typex2_libretro)" ON)
option(X2_CORE_VULKAN "Vulkan renderer in the libretro core on Linux and Windows" ON)
set(X2_HAVE_VK OFF) # the standalone runtime
if(ANDROID OR (X2_DESKTOP_VULKAN AND X2_STANDALONE AND NOT APPLE))
  set(X2_HAVE_VK ON)
endif()
set(X2_CORE_VK OFF) # the libretro core
if(X2_LIBRETRO AND (ANDROID OR (X2_CORE_VULKAN AND NOT APPLE)))
  set(X2_CORE_VK ON)
endif()
if(X2_HAVE_VK OR X2_CORE_VK)
  if(X2_HAVE_VK AND NOT ANDROID)
    find_package(Vulkan REQUIRED)
  endif()
  include(FetchContent)
  set(ENABLE_OPT OFF CACHE BOOL "" FORCE)
  set(ENABLE_HLSL OFF CACHE BOOL "" FORCE)
  set(ENABLE_GLSLANG_BINARIES OFF CACHE BOOL "" FORCE)
  set(ENABLE_SPVREMAPPER OFF CACHE BOOL "" FORCE)
  set(GLSLANG_TESTS OFF CACHE BOOL "" FORCE)
  set(GLSLANG_ENABLE_INSTALL OFF CACHE BOOL "" FORCE)
  set(BUILD_EXTERNAL OFF CACHE BOOL "" FORCE)
  FetchContent_Declare(glslang
    URL https://github.com/KhronosGroup/glslang/archive/refs/tags/16.6.0.tar.gz
    URL_HASH SHA256=9c09b901149c729df745057dafa815278aaa101b84d2b6e14f16a42de52f97f2
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE)
  FetchContent_MakeAvailable(glslang)
  if(ANDROID)
    set(X2_VK_LIBS glslang glslang-default-resource-limits vulkan)
  else()
    set(X2_VK_LIBS glslang glslang-default-resource-limits Vulkan::Vulkan)
  endif()
  if(X2_CORE_VK AND NOT ANDROID) # the desktop core: headers only
    find_path(X2_VK_INCLUDE vulkan/vulkan.h HINTS ${Vulkan_INCLUDE_DIRS} $ENV{VULKAN_SDK}/include)
    if(NOT X2_VK_INCLUDE)
      FetchContent_Declare(VulkanHeaders
        URL https://github.com/KhronosGroup/Vulkan-Headers/archive/refs/tags/vulkan-sdk-1.4.363.0.tar.gz
        URL_HASH SHA256=4a078be12bef21cfebc09d878b77a63cff9d68f899254a0b00d0e37ef73e7f7e
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE)
      FetchContent_MakeAvailable(VulkanHeaders)
      set(X2_VK_INCLUDE ${vulkanheaders_SOURCE_DIR}/include CACHE PATH "" FORCE)
    endif()
  endif()
endif()
message(STATUS "x2: Vulkan renderer ${X2_HAVE_VK}, in the libretro core ${X2_CORE_VK}")

# ---- standalone runtime (SDL3) ------------------------------------------------
if(X2_STANDALONE)
  if(ANDROID)
    # SDL ships its Android Java glue in the source tree; build it from source.
    # Uses third_party/SDL when present, otherwise fetches the pinned release:
    #   git clone -b release-3.4.20 --depth 1 https://github.com/libsdl-org/SDL.git third_party/SDL
    set(SDL_SHARED ON CACHE BOOL "" FORCE)
    set(SDL_STATIC OFF CACHE BOOL "" FORCE)
    set(SDL_TEST_LIBRARY OFF CACHE BOOL "" FORCE)
    set(X2_SDL3_LOCAL ${CMAKE_SOURCE_DIR}/third_party/SDL)
    if(EXISTS ${X2_SDL3_LOCAL}/CMakeLists.txt)
      add_subdirectory(${X2_SDL3_LOCAL} ${CMAKE_BINARY_DIR}/sdl3 EXCLUDE_FROM_ALL)
      set(X2_SDL3_SOURCE_DIR ${X2_SDL3_LOCAL} CACHE INTERNAL "")
    else()
      include(FetchContent)
      FetchContent_Declare(SDL3
        URL https://github.com/libsdl-org/SDL/releases/download/release-3.4.20/SDL3-3.4.20.tar.gz
        URL_HASH SHA256=f3bb06f55bed9557227a700af2ea62e49497ebdf58037732a731a5fb3ef8581f
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE)
      FetchContent_MakeAvailable(SDL3)
      set(X2_SDL3_SOURCE_DIR ${sdl3_SOURCE_DIR} CACHE INTERNAL "")
    endif()
  else()
    # a system SDL3 (brew, MSYS2, distributions that package it), otherwise the
    # pinned release built statically (Ubuntu 24.04 has no SDL3 package)
    find_package(SDL3 CONFIG QUIET)
    if(NOT SDL3_FOUND)
      message(STATUS "x2: SDL3 not installed: building release-3.4.20")
      set(SDL_SHARED OFF CACHE BOOL "" FORCE)
      set(SDL_STATIC ON CACHE BOOL "" FORCE)
      set(SDL_TEST_LIBRARY OFF CACHE BOOL "" FORCE)
      include(FetchContent)
      FetchContent_Declare(SDL3
        URL https://github.com/libsdl-org/SDL/releases/download/release-3.4.20/SDL3-3.4.20.tar.gz
        URL_HASH SHA256=f3bb06f55bed9557227a700af2ea62e49497ebdf58037732a731a5fb3ef8581f
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE)
      FetchContent_MakeAvailable(SDL3)
    endif()
  endif()
  add_library(x2rt STATIC src/platform_sdl.c src/overlay.c)
  target_compile_options(x2rt PRIVATE -Wall -Wextra -Wno-unused-parameter)
  target_link_libraries(x2rt PUBLIC x2rt_common SDL3::SDL3)
  if(X2_HAVE_VK) # the Vulkan backend (the default renderer there) with its SDL window
    target_sources(x2rt PRIVATE src/gfx/gfx_vk.c)
    target_compile_definitions(x2rt PRIVATE X2_VULKAN X2_VK_SDL)
    target_link_libraries(x2rt PUBLIC ${X2_VK_LIBS})
  endif()
  if(APPLE)
    # the Metal backend (X2_RENDERER=metal)
    enable_language(OBJC)
    target_sources(x2rt PRIVATE src/gfx/gfx_metal.m)
    target_compile_definitions(x2rt PRIVATE X2_METAL)
    target_link_libraries(x2rt PUBLIC "-framework Metal" "-framework QuartzCore" "-framework Foundation")
  endif()
  if(NOT ANDROID)
    # x2-player: the launcher's host. Games are compiled on the player's machine
    # into a library (launcher/src-tauri/src/recomp.rs) that it loads at start;
    # the library's runtime calls (x2_mem, x2_dispatch_*, natives) bind to the
    # symbols this executable exports.
    add_executable(x2-player src/main.c)
    target_compile_definitions(x2-player PRIVATE X2_PLAYER)
    target_compile_options(x2-player PRIVATE -Wall -Wextra -Wno-unused-parameter)
    target_include_directories(x2-player PRIVATE src)
    # whole archive: the natives are referenced only by the game library
    target_link_libraries(x2-player PRIVATE "$<LINK_LIBRARY:WHOLE_ARCHIVE,x2rt>" ${CMAKE_DL_LIBS})
    # Windows: the import library game DLLs link against (libx2-player.dll.a) sits beside it
    set_target_properties(x2-player PROPERTIES ENABLE_EXPORTS ON RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}
                                               ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})
    if(MINGW) # nothing is dllexport-marked: export the runtime so the import library has it
      target_link_options(x2-player PRIVATE -Wl,--export-all-symbols)
    endif()
    set(X2_PLAYER_ICON ${PROJECT_SOURCE_DIR}/launcher/src-tauri/icons/icon.ico)
    if(WIN32 AND EXISTS ${X2_PLAYER_ICON}) # the launcher's icon on the exe and the game windows
      enable_language(RC)
      configure_file(res/x2-player.rc.in ${CMAKE_CURRENT_BINARY_DIR}/x2-player.rc @ONLY)
      target_sources(x2-player PRIVATE ${CMAKE_CURRENT_BINARY_DIR}/x2-player.rc)
    endif()
  endif()
endif()

# ---- libretro runtime ---------------------------------------------------------
if(X2_LIBRETRO)
  add_library(x2rt_retro STATIC src/platform_libretro.c src/overlay.c)
  set_target_properties(x2rt_retro PROPERTIES POSITION_INDEPENDENT_CODE ON)
  target_compile_options(x2rt_retro PRIVATE -Wall -Wextra -Wno-unused-parameter)
  target_include_directories(x2rt_retro PRIVATE src ${CMAKE_BINARY_DIR}/libretro)
  target_compile_definitions(x2rt_retro PRIVATE "X2_VERSION=\"${PROJECT_VERSION}\"")
  target_link_libraries(x2rt_retro PUBLIC x2rt_common ${CMAKE_DL_LIBS})
  if(NOT APPLE AND NOT WIN32) # ELF: the instance heap, see src/heap.c (the core links with --wrap)
    target_sources(x2rt_retro PRIVATE src/heap.c)
    target_compile_definitions(x2rt_retro PRIVATE X2_INSTANCE_HEAP)
  endif()
  if(X2_CORE_VK) # the Vulkan backend in RetroArch's context (its video driver vulkan; X2_RENDERER=gl: GL)
    target_sources(x2rt_retro PRIVATE src/gfx/gfx_vk.c)
    target_compile_definitions(x2rt_retro PRIVATE X2_VULKAN)
    target_include_directories(x2rt_retro PRIVATE src/libretro) # libretro_vulkan.h includes <libretro.h>
    if(ANDROID)
      target_link_libraries(x2rt_retro PUBLIC ${X2_VK_LIBS})
    else() # entry points from RetroArch: no Vulkan library (gfx/vk_api.h)
      target_compile_definitions(x2rt_retro PRIVATE X2_VK_LOAD)
      target_include_directories(x2rt_retro PRIVATE ${X2_VK_INCLUDE})
      target_link_libraries(x2rt_retro PUBLIC glslang glslang-default-resource-limits)
    endif()
  endif()
endif()

# x2_add_game(<target> <generated dir>): builds a game from x2recomp output.
# Its generated code becomes an object library (x2gen_<game>) used by the
# standalone build and by the libretro core. table.c is compiled through a
# wrapper that renames its tables to x2g_<game>_* and adds the descriptor
# x2g_<game> (X2GameTables), so several games can live in one binary.
# The General MIDI SoundFont embedded in games with MIDI music (hle/dmusic.c): GeneralUser GS
# 2.0.3 by S. Christian Collins (free to redistribute; THIRD-PARTY.md), from the project's own
# copy as its license asks, checked against its SHA-256. X2_SOUNDFONT_FILE: a local copy instead.
set(X2_SOUNDFONT_FILE "" CACHE FILEPATH "GeneralUser-GS.sf2 (2.0.3) for games with MIDI music; downloaded when empty")
function(x2_soundfont out)
  set(X2_SOUNDFONT_URL "https://github.com/PabloVSouza/typex2-recomp/releases/download/soundfont-generaluser-gs-2.0.3/GeneralUser-GS.sf2")
  set(X2_SOUNDFONT_SHA256 "9575028c7a1f589f5770fccc8cff2734566af40cd26ed836944e9a5152688cfe")
  set(f ${CMAKE_BINARY_DIR}/soundfont/GeneralUser-GS.sf2)
  if(X2_SOUNDFONT_FILE)
    set(f ${X2_SOUNDFONT_FILE})
  elseif(NOT EXISTS ${f})
    message(STATUS "Downloading the SoundFont for MIDI music (32 MB)")
    file(DOWNLOAD ${X2_SOUNDFONT_URL} ${f}.part STATUS st)
    list(GET st 0 code)
    if(NOT code EQUAL 0)
      file(REMOVE ${f}.part)
      message(FATAL_ERROR "Could not download ${X2_SOUNDFONT_URL}: ${st} (or set X2_SOUNDFONT_FILE)")
    endif()
    file(RENAME ${f}.part ${f})
  endif()
  file(SHA256 ${f} sum)
  if(NOT sum STREQUAL X2_SOUNDFONT_SHA256)
    message(FATAL_ERROR "${f} is not GeneralUser GS 2.0.3 (SHA-256 ${sum})")
  endif()
  set(${out} ${f} PARENT_SCOPE)
endfunction()

function(x2_add_game target gen_dir)
  set(X2_GEN_DIR ${gen_dir})
  include(${gen_dir}/sources.cmake)
  string(REGEX REPLACE "^x2-" "" game ${target})
  list(FILTER X2_GEN_SOURCES EXCLUDE REGEX "/table\\.c$")

  set(p x2g_${game})
  set(w "/* generated by runtime/CMakeLists.txt: ${game}'s tables as ${p} */\n")
  foreach(s func_table func_count import_table import_count image tls_callbacks)
    string(APPEND w "#define x2_${s} ${p}_${s}\n")
  endforeach()
  string(APPEND w "#include \"${gen_dir}/table.c\"\n")
  # games with MIDI music carry a General MIDI SoundFont (Chaos Breaker: DirectMusic)
  set(sf2 "")
  set(sf2_src "")
  if(game STREQUAL "chaosbreaker")
    x2_soundfont(sf2_file)
    file(SIZE ${sf2_file} sf2_size)
    set(sf2_src ${CMAKE_BINARY_DIR}/games/${p}_sf2.c)
    file(WRITE ${sf2_src}.tmp "/* generated by runtime/CMakeLists.txt */\n#include \"x2/embed.h\"\nX2_EMBED(${p}_sf2, \"${sf2_file}\")\n")
    configure_file(${sf2_src}.tmp ${sf2_src} COPYONLY)
    set_source_files_properties(${sf2_src} PROPERTIES COMPILE_OPTIONS "-fno-lto" OBJECT_DEPENDS ${sf2_file})
    string(APPEND w "extern const unsigned char ${p}_sf2[] __attribute__((visibility(\"hidden\")));\n")
    set(sf2 ", ${p}_sf2, ${sf2_size}u")
  endif()
  string(APPEND w "const X2GameTables ${p} = {x2_func_table, x2_func_count, x2_import_table, x2_import_count, &x2_image, x2_tls_callbacks, \"${game}\"${sf2}};\n")
  file(WRITE ${CMAKE_BINARY_DIR}/games/${p}.c.tmp "${w}")
  configure_file(${CMAKE_BINARY_DIR}/games/${p}.c.tmp ${CMAKE_BINARY_DIR}/games/${p}.c COPYONLY)

  add_library(x2gen_${game} OBJECT ${X2_GEN_SOURCES} ${CMAKE_BINARY_DIR}/games/${p}.c ${sf2_src})
  set_target_properties(x2gen_${game} PROPERTIES POSITION_INDEPENDENT_CODE ON)
  target_include_directories(x2gen_${game} PRIVATE ${gen_dir} ${CMAKE_CURRENT_FUNCTION_LIST_DIR}/include)
  # Generated code: huge functions, gotos everywhere, flags computed and dropped.
  set(opts "-w;-fno-strict-aliasing;-fwrapv;-fno-semantic-interposition;-O${X2_GEN_OPT};${X2_GEN_FLAGS}")
  if(X2_GEN_LTO)
    list(APPEND opts "-flto=thin")
  endif()
  if(X2_FN_TRACE)
    list(APPEND opts "-DX2_FN_TRACE")
  endif()
  if(X2_WATCH)
    list(APPEND opts "-DX2_WATCH")
  endif()
  target_compile_options(x2gen_${game} PRIVATE ${opts})

  set(label "${game}")
  if(game STREQUAL "kof12")
    set(label "The King of Fighters XII")
  elseif(game STREQUAL "kof13")
    set(label "The King of Fighters XIII")
  elseif(game STREQUAL "kof13cl")
    set(label "The King of Fighters XIII Climax")
  elseif(game STREQUAL "ssf4ae")
    set(label "Super Street Fighter IV Arcade Edition")
  elseif(game STREQUAL "bbcs")
    set(label "BlazBlue Continuum Shift")
  elseif(game STREQUAL "bbct")
    set(label "BlazBlue Calamity Trigger")
  elseif(game STREQUAL "kof98um")
    set(label "The King of Fighters '98 Ultimate Match")
  elseif(game STREQUAL "p4u")
    set(label "Persona 4 The Ultimate in Mayonaka Arena")
  elseif(game STREQUAL "chaosbreaker")
    set(label "Chaos Breaker")
  elseif(game STREQUAL "kof98umfe")
    set(label "The King of Fighters '98 Ultimate Match Final Edition")
  elseif(game STREQUAL "kofmira")
    set(label "The King of Fighters Maximum Impact Regulation A")
  elseif(game STREQUAL "sse")
    set(label "Samurai Shodown: Edge of Destiny")
  elseif(game STREQUAL "goketsuji")
    set(label "Gouketsuji Ichizoku Matsuri Senzo Kuyou")
  elseif(game STREQUAL "kof2002um")
    set(label "The King of Fighters 2002 Unlimited Match")
  endif()
  set_property(GLOBAL APPEND PROPERTY X2_GAMES_BUILT ${game})
  set_property(GLOBAL PROPERTY X2_GAME_LABEL_${game} "${label}")

  if(NOT X2_STANDALONE)
    return()
  endif()
  set(main ${CMAKE_CURRENT_FUNCTION_LIST_DIR}/src/main.c)
  if(ANDROID)
    # libx2_<game>.so: the game with the runtime, entered through x2_game_main()
    # by the launcher (libmain.so, see x2_add_android_app)
    add_library(${target} SHARED ${main} $<TARGET_OBJECTS:x2gen_${game}>)
    set_target_properties(${target} PROPERTIES OUTPUT_NAME x2_${game})
    target_compile_definitions(${target} PRIVATE X2_GAME_LIB)
    # calls between generated functions bind locally (no PLT), names stay exported
    target_link_options(${target} PRIVATE -Wl,-Bsymbolic)
    if(X2_GEN_LTO)
      target_link_options(${target} PRIVATE -flto=thin)
      set_property(TARGET ${target} PROPERTY JOB_POOL_LINK x2_lto_link)
    endif()
    # the game's image identity (from the generated x2_image) names its pack
    file(STRINGS ${gen_dir}/table.c img REGEX "const X2ImageInfo x2_image")
    string(REGEX MATCH "\\{(0x[0-9a-f]+)u, (0x[0-9a-f]+)u, (0x[0-9a-f]+)u" _ "${img}")
    # its game pack for the Android app: x2-<size>-<entry>.so (8 hex digits each), the name
    # libmain (src/launcher.c) and the app (launcher/src-tauri/src/android.rs) look for
    set(pack "x2")
    foreach(v ${CMAKE_MATCH_2} ${CMAKE_MATCH_3})
      string(REGEX REPLACE "^0x" "00000000" v "${v}")
      string(LENGTH "${v}" n)
      math(EXPR n "${n} - 8")
      string(SUBSTRING "${v}" ${n} 8 v)
      string(APPEND pack "-${v}")
    endforeach()
    set_property(GLOBAL APPEND PROPERTY X2_ANDROID_PACKS "${target}=${pack}.so")
  else()
    add_executable(${target} ${main} $<TARGET_OBJECTS:x2gen_${game}>)
  endif()
  target_compile_definitions(${target} PRIVATE X2_GAME_TABLES=${p})
  target_include_directories(${target} PRIVATE ${CMAKE_CURRENT_FUNCTION_LIST_DIR}/src)
  target_link_libraries(${target} PRIVATE x2rt)
  # export symbols so fault backtraces name the guest function (f_XXXXXXXX)
  set_target_properties(${target} PROPERTIES ENABLE_EXPORTS ON)
endfunction()

# x2_add_libretro_core(): after every x2_add_game, the RetroArch core holding all
# games: typex2_libretro.dylib / .so, typex2_libretro_android.so on Android.
# Each game's objects are partially linked into one object whose f_XXXXXXXX
# symbols are made local, so games with overlapping addresses can coexist.
function(x2_add_libretro_core)
  get_property(games GLOBAL PROPERTY X2_GAMES_BUILT)
  if(NOT games OR NOT X2_LIBRETRO)
    # no core without games (CI, a fresh checkout): its game table is generated here
    if(TARGET x2rt_retro)
      set_target_properties(x2rt_retro PROPERTIES EXCLUDE_FROM_ALL ON)
    endif()
    return()
  endif()
  set(h "/* generated by runtime/CMakeLists.txt */\n#include \"x2/recomp.h\"\n")
  set(rows "")
  set(objs "")
  foreach(g ${games})
    get_property(label GLOBAL PROPERTY X2_GAME_LABEL_${g})
    string(APPEND h "extern const X2GameTables x2g_${g};\n")
    string(APPEND rows "    {\"${label}\", &x2g_${g}},\n")
    set(o ${CMAKE_BINARY_DIR}/libretro/x2core_${g}.o)
    if(WIN32) # COFF: no partial link, the f_ symbols get the game's prefix (see the script)
      set(o ${CMAKE_BINARY_DIR}/libretro/x2core_${g}.a)
      get_filename_component(bin ${CMAKE_C_COMPILER} DIRECTORY)
      find_program(X2_OBJCOPY NAMES llvm-objcopy objcopy HINTS ${bin} REQUIRED)
      find_program(X2_NM NAMES llvm-nm nm HINTS ${bin} REQUIRED)
      set(cmd ${CMAKE_COMMAND} -DGAME=${g} "-DOBJS=$<JOIN:$<TARGET_OBJECTS:x2gen_${g}>,|>" -DOUT=${o} -DNM=${X2_NM}
        -DOBJCOPY=${X2_OBJCOPY} -DAR=${CMAKE_AR} -P ${CMAKE_CURRENT_FUNCTION_LIST_DIR}/cmake/x2_core_game_coff.cmake)
    elseif(APPLE)
      set(cmd ${CMAKE_LINKER} -r -o ${o} $<TARGET_OBJECTS:x2gen_${g}> -unexported_symbol "_f_*")
    else()
      find_program(X2_OBJCOPY NAMES llvm-objcopy objcopy HINTS ${ANDROID_TOOLCHAIN_ROOT}/bin REQUIRED)
      set(cmd ${CMAKE_LINKER} -r -o ${o} $<TARGET_OBJECTS:x2gen_${g}>
        COMMAND ${X2_OBJCOPY} --wildcard --localize-symbol=f_* ${o})
    endif()
    set(pool "")
    if(X2_GEN_LTO) # the partial link does the game's LTO (see JOB_POOLS)
      set(pool JOB_POOL x2_lto_link)
    endif()
    add_custom_command(OUTPUT ${o}
      COMMAND ${cmd}
      DEPENDS x2gen_${g} $<TARGET_OBJECTS:x2gen_${g}>
      COMMENT "Partially linking ${g} for the libretro core"
      ${pool}
      COMMAND_EXPAND_LISTS
      VERBATIM)
    set_source_files_properties(${o} PROPERTIES EXTERNAL_OBJECT TRUE GENERATED TRUE)
    list(APPEND objs ${o})
  endforeach()
  string(APPEND h "struct X2CoreGame { const char *name; const X2GameTables *tables; };\n")
  string(APPEND h "static const struct X2CoreGame x2_core_games[] = {\n${rows}};\n")
  file(WRITE ${CMAKE_BINARY_DIR}/libretro/x2_core_games.h.tmp "${h}")
  configure_file(${CMAKE_BINARY_DIR}/libretro/x2_core_games.h.tmp ${CMAKE_BINARY_DIR}/libretro/x2_core_games.h COPYONLY)

  add_library(typex2_libretro SHARED ${objs})
  set_target_properties(typex2_libretro PROPERTIES PREFIX "" LINKER_LANGUAGE C)
  if(X2_CORE_VK) # glslang (Vulkan) is C++
    set_target_properties(typex2_libretro PROPERTIES LINKER_LANGUAGE CXX)
    if(NOT ANDROID AND NOT APPLE AND NOT WIN32) # loads on distributions with an older libstdc++
      target_link_options(typex2_libretro PRIVATE -static-libstdc++ -static-libgcc)
    endif()
  endif()
  if(ANDROID)
    set_target_properties(typex2_libretro PROPERTIES OUTPUT_NAME typex2_libretro_android)
  endif()
  # whole x2rt_retro: its retro_* entry points are only referenced by the frontend
  target_link_libraries(typex2_libretro PRIVATE $<LINK_LIBRARY:WHOLE_ARCHIVE,x2rt_retro>)
  if(APPLE)
    target_link_options(typex2_libretro PRIVATE "LINKER:-exported_symbol,_retro_*")
  elseif(WIN32) # the DLL exports what is dllexport-marked: the retro_* entry points (RETRO_API, EXPORT)
    # -static: winpthread inside the DLL (RetroArch ships no libwinpthread-1.dll); system DLLs stay imports
    target_link_options(typex2_libretro PRIVATE "LINKER:--gc-sections" -static)
  else()
    set(vs ${CMAKE_BINARY_DIR}/libretro/exports.map)
    file(WRITE ${vs} "{ global: retro_*; local: *; };\n")
    target_link_options(typex2_libretro PRIVATE "LINKER:--version-script=${vs}" "LINKER:-Bsymbolic" "LINKER:--gc-sections")
    # every allocation of the core through src/heap.c
    target_link_options(typex2_libretro PRIVATE "LINKER:--wrap=malloc,--wrap=free,--wrap=calloc,--wrap=realloc"
                        "LINKER:--wrap=posix_memalign,--wrap=strdup,--wrap=strndup,--wrap=vasprintf")
    if(ANDROID AND CMAKE_STRIP) # debug info is ~90% of the file; RetroArch installs copy it
      add_custom_command(TARGET typex2_libretro POST_BUILD COMMAND ${CMAKE_COMMAND} -E copy $<TARGET_FILE:typex2_libretro> $<TARGET_FILE:typex2_libretro>.sym
                         COMMAND ${CMAKE_STRIP} --strip-unneeded $<TARGET_FILE:typex2_libretro> VERBATIM)
    endif()
  endif()
endfunction()

# x2_add_android_app(): the Android app's native side. `x2app` builds libmain.so (the launcher,
# which SDL's activity loads) without games, plus libSDL3.so and SDL's Java activity (java/), into
# <build>/app/: the app (launcher/, Tauri) carries them and loads the game packs `packs` builds.
function(x2_add_android_app)
  if(NOT ANDROID OR NOT X2_STANDALONE)
    return()
  endif()
  add_library(x2app SHARED ${CMAKE_CURRENT_FUNCTION_LIST_DIR}/src/launcher.c)
  set_target_properties(x2app PROPERTIES OUTPUT_NAME main LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/app)
  target_link_libraries(x2app PRIVATE SDL3::SDL3 log android dl)
  add_custom_command(TARGET x2app POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy $<TARGET_FILE:SDL3::SDL3-shared> ${CMAKE_BINARY_DIR}/app/
    COMMAND ${CMAKE_COMMAND} -E copy_directory ${X2_SDL3_SOURCE_DIR}/android-project/app/src/main/java ${CMAKE_BINARY_DIR}/app/java
    VERBATIM)
  if(CMAKE_STRIP)
    add_custom_command(TARGET x2app POST_BUILD
      COMMAND ${CMAKE_STRIP} --strip-unneeded ${CMAKE_BINARY_DIR}/app/libmain.so ${CMAKE_BINARY_DIR}/app/libSDL3.so VERBATIM)
  endif()

  # `packs`: each game's pack, its library stripped of debug info (keeping the dynamic symbols
  # fault backtraces print) and named after the game's identity, in <build>/packs/
  get_property(packs GLOBAL PROPERTY X2_ANDROID_PACKS)
  set(outs)
  foreach(p ${packs})
    string(REPLACE "=" ";" p "${p}")
    list(GET p 0 target)
    list(GET p 1 name)
    set(out ${CMAKE_BINARY_DIR}/packs/${name})
    if(CMAKE_STRIP)
      set(make_pack ${CMAKE_STRIP} --strip-debug -o ${out} $<TARGET_FILE:${target}>)
    else()
      set(make_pack ${CMAKE_COMMAND} -E copy $<TARGET_FILE:${target}> ${out})
    endif()
    add_custom_command(OUTPUT ${out}
      COMMAND ${CMAKE_COMMAND} -E make_directory ${CMAKE_BINARY_DIR}/packs
      COMMAND ${make_pack}
      DEPENDS ${target} COMMENT "Game pack ${name}" VERBATIM)
    list(APPEND outs ${out})
  endforeach()
  add_custom_target(packs DEPENDS ${outs})
endfunction()
