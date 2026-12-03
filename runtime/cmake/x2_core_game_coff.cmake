# cmake -P script: a game's objects for the Windows libretro core.
#
# On ELF and Mach-O each game is partially linked into one object whose f_XXXXXXXX
# symbols become local, so games with overlapping guest addresses fit in one core.
# COFF has neither: lld cannot link with -r and llvm-objcopy cannot localize COFF
# symbols. Instead the game's f_ symbols get its own prefix (x2g_<game>_f_XXXXXXXX)
# in copies of its objects, packed into one archive.
#
# -DGAME=<id> -DOBJS=<objects, |-separated> -DOUT=<archive> -DNM=... -DOBJCOPY=... -DAR=...
foreach(v GAME OBJS OUT NM OBJCOPY AR)
  if(NOT DEFINED ${v})
    message(FATAL_ERROR "x2_core_game_coff: ${v} is not set")
  endif()
endforeach()

string(REPLACE "|" ";" OBJS "${OBJS}")
get_filename_component(dir ${OUT} DIRECTORY)
set(work ${dir}/x2core_${GAME}.objs)
file(REMOVE_RECURSE ${work})
file(MAKE_DIRECTORY ${work})

# every f_ symbol the game defines (its references are the same names)
execute_process(COMMAND ${NM} --defined-only --format=just-symbols ${OBJS}
  OUTPUT_VARIABLE syms RESULT_VARIABLE rc)
if(NOT rc EQUAL 0)
  message(FATAL_ERROR "x2_core_game_coff: ${NM} failed (${rc})")
endif()
string(REGEX MATCHALL "(^|\n)f_[0-9A-Fa-f]+" syms "${syms}")
list(TRANSFORM syms STRIP)
list(REMOVE_DUPLICATES syms)
set(map "")
foreach(s ${syms})
  string(APPEND map "${s} x2g_${GAME}_${s}\n")
endforeach()
file(WRITE ${work}/rename.txt "${map}")

set(copies "")
set(i 0)
foreach(o ${OBJS})
  set(c ${work}/${i}.obj)
  execute_process(COMMAND ${OBJCOPY} --redefine-syms=${work}/rename.txt ${o} ${c} RESULT_VARIABLE rc)
  if(NOT rc EQUAL 0)
    message(FATAL_ERROR "x2_core_game_coff: ${OBJCOPY} failed on ${o} (${rc})")
  endif()
  list(APPEND copies ${c})
  math(EXPR i "${i} + 1")
endforeach()

file(REMOVE ${OUT})
execute_process(COMMAND ${AR} qcs ${OUT} ${copies} RESULT_VARIABLE rc)
if(NOT rc EQUAL 0)
  message(FATAL_ERROR "x2_core_game_coff: ${AR} failed (${rc})")
endif()
file(REMOVE_RECURSE ${work})
