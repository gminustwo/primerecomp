#pragma once

// Use this, not <arm_neon.h>: the checker reads declarations without the intrinsics' thousands of functions.
#ifndef MPR_AST
#include <arm_neon.h>
#else
typedef __attribute__((neon_vector_type(2))) float float32x2_t;
typedef __attribute__((neon_vector_type(4))) float float32x4_t;
typedef __attribute__((neon_vector_type(2))) unsigned int uint32x2_t;
typedef __attribute__((neon_vector_type(4))) unsigned int uint32x4_t;
typedef __attribute__((neon_vector_type(2))) int int32x2_t;
typedef __attribute__((neon_vector_type(4))) int int32x4_t;
typedef __attribute__((neon_vector_type(16))) unsigned char uint8x16_t;
#endif
