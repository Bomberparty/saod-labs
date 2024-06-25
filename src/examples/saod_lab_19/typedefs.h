#include <stdint.h>

#ifndef __PRJ_TYPEDEFS_H__
#define __PRJ_TYPEDEFS_H__

/* Signed 8-bit integer [-128, 127] */
#define i8 int8_t

/* Signed 16-bit integer [-32768, 32767] */
#define i16 int16_t

/* Signed 32-bit integer [-2147483648, 2147483647] */
#define i32 int32_t

/* Signed 64-bit integer [-9223372036854775808, 9223372036854775807] */
#define i64 int64_t

/* Unsigned 8-bit integer [0, 255] */
#define u8 uint8_t

/* Unsigned 16-bit integer [0, 65535] */
#define u16 uint16_t

/* Unsigned 32-bit integer [0, 4294967295] */
#define u32 uint32_t

/* Unsigned 64-bit integer [0, 18446744073709551615] */
#define u64 uint64_t

/* 16-bit floating-point number */
#define f16 _Float16

/* 32-bit floating-point number */
#define f32 float

/* 64-bit floating-point number */
#define f64 double

/* 128-bit floating-point number */
#define f128 __float128

/* Character placeholder type [0, 255] */
#define char_t uint8_t

#define EXIT_SUCCESS 0
#define EXIT_FAILURE 1

#endif