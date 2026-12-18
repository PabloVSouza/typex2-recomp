cmake_minimum_required(VERSION 3.24)
project(typex2_recomp VERSION 0.9.7 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_C_STANDARD 11)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release)
endif()

# Host tools (recompiler, archive tools). Skipped when cross-compiling the
# runtime for Android/iOS; build them with a host configuration instead.
option(X2_BUILD_TOOLS "Build host tools (x2recomp, arc, kofarc)" ${PROJECT_IS_TOP_LEVEL})

if(X2_BUILD_TOOLS AND NOT CMAKE_CROSSCOMPILING)
  # x2recomp and the archive tools are Rust (the Cargo workspace in Cargo.toml): cargo
  # builds them, and each lands where the CMake build always put it
  # (build/recompiler/x2recomp, build/tools/arc, ...). Capstone comes with its crate.
  find_program(X2_CARGO cargo HINTS "$ENV{CARGO_HOME}/bin" "$ENV{HOME}/.cargo/bin" "$ENV{USERPROFILE}/.cargo/bin")
  if(NOT X2_CARGO)
    message(FATAL_ERROR "cargo not found: install Rust (https://rustup.rs), or configure with -DX2_BUILD_TOOLS=OFF")
  endif()
  set(X2_CARGO_TARGET_DIR ${CMAKE_BINARY_DIR}/cargo)
  set(X2_CARGO_ENV CARGO_TARGET_DIR=${X2_CARGO_TARGET_DIR})
  if(WIN32) # no Visual C++ runtime to install next to x2recomp.exe
    list(APPEND X2_CARGO_ENV CARGO_TARGET_X86_64_PC_WINDOWS_MSVC_RUSTFLAGS=-Ctarget-feature=+crt-static)
  endif()
  # x2_cargo_bin(<target> <package> <output dir> [VAR=value...]): a program of the workspace
  function(x2_cargo_bin target package dir)
    set(exe ${package}${CMAKE_EXECUTABLE_SUFFIX})
    add_custom_target(${target} ALL
      COMMAND ${CMAKE_COMMAND} -E env ${X2_CARGO_ENV} ${ARGN}
              ${X2_CARGO} build --release --locked --manifest-path ${CMAKE_SOURCE_DIR}/Cargo.toml -p ${package}
      COMMAND ${CMAKE_COMMAND} -E copy_if_different ${X2_CARGO_TARGET_DIR}/release/${exe} ${dir}/${exe}
      WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
      USES_TERMINAL
      COMMENT "cargo build -p ${package}")
  endfunction()

  add_subdirectory(recompiler)
  add_subdirectory(tools)
endif()

# Runtime and games. A game is built only after its code has been generated:
#   build/recompiler/x2recomp <path/to/game.exe> games/<game>/gen
if(ANDROID)
  # measured on a Cortex-A76 (Helio G99): -O2 is ~14% faster than -O1 on heavy frames
  set(X2_GEN_OPT 2 CACHE STRING "Optimization level for generated code (0-3)")
else()
  set(X2_GEN_OPT 1 CACHE STRING "Optimization level for generated code (0-3)")
endif()
# Guest memory ordering on ARM (runtime/include/x2/recomp.h): 1 = acquire loads +
# release stores (full x86 TSO), 2 = release stores only, 0 = none. Android
# defaults to 2: acquire loads cost ~25% of a heavy frame on Cortex-A76 cores.
if(ANDROID)
  set(X2_TSO 2 CACHE STRING "Guest memory ordering on ARM: 0 none, 1 full TSO, 2 release stores")
else()
  set(X2_TSO "" CACHE STRING "Guest memory ordering on ARM: 0 none, 1 full TSO, 2 release stores (empty = 1 on ARM)")
endif()
if(NOT X2_TSO STREQUAL "")
  add_compile_definitions(X2_TSO=${X2_TSO})
endif()
set(X2_GEN_FLAGS "" CACHE STRING "Extra compile flags for generated code (e.g. -DX2_TSO=0)")
# ThinLTO for generated code: one guest function inlined into another across the generated
# files. Games built unoptimised call one-line getters everywhere, each call a spill and reload
# of every register: KOF XIII Climax's game thread needs 15-20 % less time per frame on the
# test tablet. Android only (it costs link time; the libretro core's partial link does the LTO).
if(ANDROID)
  option(X2_GEN_LTO "ThinLTO for generated code" ON)
else()
  option(X2_GEN_LTO "ThinLTO for generated code" OFF)
endif()
if(X2_GEN_LTO)
  # a game's ThinLTO link takes every core and several GB: one at a time (several at once
  # swapped an 18 GB Mac for over an hour)
  set_property(GLOBAL APPEND PROPERTY JOB_POOLS x2_lto_link=1)
endif()
# save states and the profiler walk frame pointers (runtime/src/savestate.c, prof.c): keep them
# where -O2 drops them by default (x86-64 Linux and Windows; Apple and ARM64 keep them)
if(NOT APPLE AND CMAKE_SYSTEM_PROCESSOR MATCHES "x86_64|AMD64|amd64")
  add_compile_options(-fno-omit-frame-pointer)
endif()
add_subdirectory(runtime)
# every games/<name>/gen produced by x2recomp becomes an x2-<name> executable
set(X2_GAMES "" CACHE STRING "Games to build (e.g. kof12;kof13); empty = every games/*/gen")
# the launcher keeps generated code outside the source tree (X2_GAMES_DIR=<work>/games)
set(X2_GAMES_DIR ${CMAKE_CURRENT_SOURCE_DIR}/games CACHE PATH "Folder holding <game>/gen")
file(GLOB X2_GAME_GENS LIST_DIRECTORIES true ${X2_GAMES_DIR}/*/gen)
foreach(gen ${X2_GAME_GENS})
  if(EXISTS ${gen}/sources.cmake)
    get_filename_component(game_dir ${gen} DIRECTORY)
    get_filename_component(game ${game_dir} NAME)
    if(X2_GAMES AND NOT game IN_LIST X2_GAMES)
      continue()
    endif()
    x2_add_game(x2-${game} ${gen})
  endif()
endforeach()
if(ANDROID)
  x2_add_android_app() # `x2app` (the app's libmain + SDL) and `packs` (one per game)
endif()
x2_add_libretro_core() # typex2_libretro: every game in one RetroArch core
