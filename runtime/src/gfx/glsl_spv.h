/* GLSL -> SPIR-V for the Vulkan backend.
 *
 * A small compiler for the GLSL 450 that x2's own shader generators write
 * (sm3_glsl.c and hlsl_glsl.c with SH_VKGLSL, and gfx_vk.c's internal shaders):
 * the preprocessor (#define with arguments, #if / #ifdef), scalars, vectors,
 * square matrices and arrays, uniform / buffer / push-constant blocks, samplers
 * (2D, cube, 3D, 2D shadow), user functions with overloads and out parameters,
 * structured control flow and the GLSL.std.450 built-ins those shaders call.
 * mediump (a `precision mediump float;` default) becomes RelaxedPrecision.
 * Anything outside that subset is an error with a line number, never a guess.
 *
 * Output: SPIR-V 1.3 for Vulkan 1.1, entry point "main". */
#pragma once
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/* Compiles src (NUL-terminated). On success *words (malloc'd, caller frees) holds
 * *nwords words. On failure returns false with a message in err. */
bool glsl_spv(const char *src, bool fragment, uint32_t **words, size_t *nwords, char *err, size_t errlen);
