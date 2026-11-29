/*
 * SPDX-License-Identifier: AGPL-3.0-or-later
 *
 * Copyright (C) 2026 emexlab
 *
 * This file is part of EmexFoundation.
 *
 * EmexFoundation is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Affero General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * EmexFoundation is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU Affero General Public License for more details.
 *
 * You should have received a copy of the GNU Affero General Public License
 * along with EmexFoundation. If not, see <https://www.gnu.org/licenses/>.
 */

#ifndef EFENDIAN_H
#define EFENDIAN_H

#include <limits.h>
#include <stdint.h>

#include <EmexFoundation/EFRuntime/EFBase.h>

/* <stdbit.h> is optional for older standard libraries. */

#if defined(__has_include)
#if __has_include(<stdbit.h>)
#include <stdbit.h>
#endif
#elif defined(__STDC_VERSION__) && __STDC_VERSION__ >= 202311L
#include <stdbit.h>
#endif

/* C23 <stdbit.h>. */

#if defined(__STDC_VERSION_STDBIT_H__) && \
    __STDC_VERSION_STDBIT_H__ >= 202311L

#define EF_ENDIAN_HAS_STDBIT_C23 1

#endif

/* C2y <stdbit.h>. */

#if defined(EF_ENDIAN_HAS_STDBIT_C23) && \
    __STDC_VERSION_STDBIT_H__ > 202311L && \
    CHAR_BIT == 8

#define EF_ENDIAN_HAS_STDBIT_C2Y 1

#endif

#include <string.h>

_Static_assert(CHAR_BIT == 8, "EFEndian requires 8-bit bytes");
_Static_assert(sizeof(EFUInt128) == 16, "EFUInt128 must occupy exactly 128 bits");

/* Byte order */

/**
 * @brief Identifies little-endian byte order.
 */
#define kEFEndianLittle 0

/**
 * @brief Identifies big-endian byte order.
 */
#define kEFEndianBig 1

/**
 * @brief Identifies the host's native byte order.
 *
 * Determined at compile time using C23 `<stdbit.h>` when available,
 * otherwise using compiler-provided byte-order macros.
 *
 * @note Compilation fails if the host byte order cannot be determined
 *       or is unsupported.
 */
#if defined(EF_ENDIAN_HAS_STDBIT_C23)

#if __STDC_ENDIAN_NATIVE__ == __STDC_ENDIAN_LITTLE__
#define kEFEndianHost kEFEndianLittle
#elif __STDC_ENDIAN_NATIVE__ == __STDC_ENDIAN_BIG__
#define kEFEndianHost kEFEndianBig
#else
#error "Unsupported host byte order"
#endif

#elif defined(__BYTE_ORDER__) && \
      defined(__ORDER_LITTLE_ENDIAN__) && \
      defined(__ORDER_BIG_ENDIAN__)

#if __BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__
#define kEFEndianHost kEFEndianLittle
#elif __BYTE_ORDER__ == __ORDER_BIG_ENDIAN__
#define kEFEndianHost kEFEndianBig
#else
#error "Unsupported host byte order"
#endif

#elif defined(_WIN32)

#define kEFEndianHost kEFEndianLittle

#else

#error "Unable to determine host byte order"

#endif

/**
 * @brief Represents a byte-order identifier.
 *
 * Values are provided by `kEFEndianLittle`, `kEFEndianBig`
 * and `kEFEndianHost`.
 */
typedef UInt8 EFEndian;

/* Byte swapping */

/**
 * @brief Reverses the byte order of a 16-bit integer.
 *
 * @param v Value to reverse.
 * @return Value with its two bytes exchanged.
 */
static inline UInt16 EFEndianBSwap16(const UInt16 v)
{
#if defined(EF_ENDIAN_HAS_STDBIT_C2Y) && defined(UINT16_MAX)
    return (UInt16)stdc_memreverse8u16((uint16_t)v);
#else
    return __builtin_bswap16(v);
#endif
}

/**
 * @brief Reverses the byte order of a 32-bit integer.
 *
 * @param v Value to reverse.
 * @return Value with its four bytes exchanged.
 */
static inline UInt32 EFEndianBSwap32(const UInt32 v)
{
#if defined(EF_ENDIAN_HAS_STDBIT_C2Y) && defined(UINT32_MAX)
    return (UInt32)stdc_memreverse8u32((uint32_t)v);
#else
    return __builtin_bswap32(v);
#endif
}

/**
 * @brief Reverses the byte order of a 64-bit integer.
 *
 * @param v Value to reverse.
 * @return Value with its eight bytes exchanged.
 */
static inline UInt64 EFEndianBSwap64(const UInt64 v)
{
#if defined(EF_ENDIAN_HAS_STDBIT_C2Y) && defined(UINT64_MAX)
    return (UInt64)stdc_memreverse8u64((uint64_t)v);
#else
    return __builtin_bswap64(v);
#endif
}

/* Little-endian conversions */

/**
 * @brief Converts a 16-bit little-endian value to host byte order.
 *
 * @param v Little-endian value.
 * @return Equivalent value in host byte order.
 */
static inline UInt16 EFEndianLEToHost16(const UInt16 v)
{
#if kEFEndianHost == kEFEndianBig
    return EFEndianBSwap16(v);
#else
    return v;
#endif
}

/**
 * @brief Converts a 32-bit little-endian value to host byte order.
 *
 * @param v Little-endian value.
 * @return Equivalent value in host byte order.
 */
static inline UInt32 EFEndianLEToHost32(const UInt32 v)
{
#if kEFEndianHost == kEFEndianBig
    return EFEndianBSwap32(v);
#else
    return v;
#endif
}

/**
 * @brief Converts a 64-bit little-endian value to host byte order.
 *
 * @param v Little-endian value.
 * @return Equivalent value in host byte order.
 */
static inline UInt64 EFEndianLEToHost64(const UInt64 v)
{
#if kEFEndianHost == kEFEndianBig
    return EFEndianBSwap64(v);
#else
    return v;
#endif
}

/**
 * @brief Converts a 16-bit host-order value to little-endian.
 *
 * @param v Host-order value.
 * @return Equivalent little-endian value.
 */
static inline UInt16 EFEndianHostToLE16(const UInt16 v)
{
    return EFEndianLEToHost16(v);
}

/**
 * @brief Converts a 32-bit host-order value to little-endian.
 *
 * @param v Host-order value.
 * @return Equivalent little-endian value.
 */
static inline UInt32 EFEndianHostToLE32(const UInt32 v)
{
    return EFEndianLEToHost32(v);
}

/**
 * @brief Converts a 64-bit host-order value to little-endian.
 *
 * @param v Host-order value.
 * @return Equivalent little-endian value.
 */
static inline UInt64 EFEndianHostToLE64(const UInt64 v)
{
    return EFEndianLEToHost64(v);
}

/* Big-endian conversions */

/**
 * @brief Converts a 16-bit big-endian value to host byte order.
 *
 * @param v Big-endian value.
 * @return Equivalent value in host byte order.
 */
static inline UInt16 EFEndianBEToHost16(const UInt16 v)
{
#if kEFEndianHost == kEFEndianLittle
    return EFEndianBSwap16(v);
#else
    return v;
#endif
}

/**
 * @brief Converts a 32-bit big-endian value to host byte order.
 *
 * @param v Big-endian value.
 * @return Equivalent value in host byte order.
 */
static inline UInt32 EFEndianBEToHost32(const UInt32 v)
{
#if kEFEndianHost == kEFEndianLittle
    return EFEndianBSwap32(v);
#else
    return v;
#endif
}

/**
 * @brief Converts a 64-bit big-endian value to host byte order.
 *
 * @param v Big-endian value.
 * @return Equivalent value in host byte order.
 */
static inline UInt64 EFEndianBEToHost64(const UInt64 v)
{
#if kEFEndianHost == kEFEndianLittle
    return EFEndianBSwap64(v);
#else
    return v;
#endif
}

/**
 * @brief Converts a 16-bit host-order value to big-endian.
 *
 * @param v Host-order value.
 * @return Equivalent big-endian value.
 */
static inline UInt16 EFEndianHostToBE16(const UInt16 v)
{
    return EFEndianBEToHost16(v);
}

/**
 * @brief Converts a 32-bit host-order value to big-endian.
 *
 * @param v Host-order value.
 * @return Equivalent big-endian value.
 */
static inline UInt32 EFEndianHostToBE32(const UInt32 v)
{
    return EFEndianBEToHost32(v);
}

/**
 * @brief Converts a 64-bit host-order value to big-endian.
 *
 * @param v Host-order value.
 * @return Equivalent big-endian value.
 */
static inline UInt64 EFEndianHostToBE64(const UInt64 v)
{
    return EFEndianBEToHost64(v);
}

/* Compatibility */

/**
 * @brief Converts a 16-bit little-endian value to host byte order.
 *
 * @param x Value to convert.
 * @see EFEndianLEToHost16
 */
#define TO_HOST16(x) EFEndianLEToHost16(x)

/**
 * @brief Converts a 32-bit little-endian value to host byte order.
 *
 * @param x Value to convert.
 * @see EFEndianLEToHost32
 */
#define TO_HOST32(x) EFEndianLEToHost32(x)

/**
 * @brief Converts a 64-bit little-endian value to host byte order.
 *
 * @param x Value to convert.
 * @see EFEndianLEToHost64
 */
#define TO_HOST64(x) EFEndianLEToHost64(x)

/**
 * @brief Reverses a variable-width integer's byte order.
 *
 * Reverses the lowest `num_bytes` bytes of `v`. Bytes outside the
 * selected width are discarded.
 *
 * @param v         Value whose lowest bytes are to be reversed.
 * @param num_bytes Number of bytes to reverse, from 0 to 8.
 *
 * @return The reversed value in the lowest `num_bytes` bytes.
 *         Returns zero when `num_bytes` is outside [0, 8].
 *
 * @note A width of zero also produces zero.
 */
static inline UInt64 EFEndianBSwapN(const UInt64 v,
                                    const UInt8 num_bytes)
{
    switch(num_bytes)
    {
        case 0:
            return 0;

        case 1:
            return v & 0xFF;

        case 2:
            return EFEndianBSwap16((UInt16)v);

        case 3:
            return EFEndianBSwap32((UInt32)v) >> 8;

        case 4:
            return EFEndianBSwap32((UInt32)v);

        case 5:
        case 6:
        case 7:
            return EFEndianBSwap64(v) >> ((8 - num_bytes) * 8);

        case 8:
            return EFEndianBSwap64(v);

        default:
            return 0;
    }
}

/* Window operations */

/**
 * @brief Selects the largest supported chunk fitting in a window.
 *
 * Selects a chunk of 8, 4, 2 or 1 bytes, in descending order.
 *
 * @param remaining Number of bytes remaining in the window.
 * @return Largest supported chunk not exceeding @p remaining.
 *
 * @pre @p remaining must be nonzero.
 *
 * @internal
 */
static inline EFSize EFEndianWindowChunkSize(const EFSize remaining)
{
    if(remaining >= 8)
    {
        return 8;
    }

    if(remaining >= 4)
    {
        return 4;
    }

    if(remaining >= 2)
    {
        return 2;
    }

    return 1;
}

/**
 * @brief Loads a little-endian integer chunk.
 *
 * Supports chunk sizes of 1, 2, 4 and 8 bytes.
 *
 * @param p Pointer to the input bytes.
 * @param n Number of bytes to load.
 * @return The decoded integer, or zero for an unsupported size.
 *
 * @pre For supported sizes, @p p must reference at least @p n readable bytes.
 *
 * @note Does not require @p p to be naturally aligned.
 *
 * @internal
 */
static inline UInt64 EFEndianLoadChunkLE(const UInt8 *p,
                                         const EFSize n)
{
    switch(n)
    {
        case 1:
            return p[0];

        case 2:
        {
#if defined(EF_ENDIAN_HAS_STDBIT_C2Y)
            return (UInt64)stdc_load8_leu16((const unsigned char *)p);
#else
            UInt16 v;
            memcpy(&v, p, sizeof(v));
            return EFEndianLEToHost16(v);
#endif
        }

        case 4:
        {
#if defined(EF_ENDIAN_HAS_STDBIT_C2Y)
            return (UInt64)stdc_load8_leu32((const unsigned char *)p);
#else
            UInt32 v;
            memcpy(&v, p, sizeof(v));
            return EFEndianLEToHost32(v);
#endif
        }

        case 8:
        {
#if defined(EF_ENDIAN_HAS_STDBIT_C2Y)
            return (UInt64)stdc_load8_leu64((const unsigned char *)p);
#else
            UInt64 v;
            memcpy(&v, p, sizeof(v));
            return EFEndianLEToHost64(v);
#endif
        }

        default:
            return 0;
    }
}

/**
 * @brief Loads a big-endian integer chunk.
 *
 * Supports chunk sizes of 1, 2, 4 and 8 bytes.
 *
 * @param p Pointer to the input bytes.
 * @param n Number of bytes to load.
 * @return The decoded integer, or zero for an unsupported size.
 *
 * @pre For supported sizes, @p p must reference at least @p n readable bytes.
 *
 * @note Does not require @p p to be naturally aligned.
 *
 * @internal
 */
static inline UInt64 EFEndianLoadChunkBE(const UInt8 *p,
                                         const EFSize n)
{
    switch(n)
    {
        case 1:
            return p[0];

        case 2:
        {
#if defined(EF_ENDIAN_HAS_STDBIT_C2Y)
            return (UInt64)stdc_load8_beu16((const unsigned char *)p);
#else
            UInt16 v;
            memcpy(&v, p, sizeof(v));
            return EFEndianBEToHost16(v);
#endif
        }

        case 4:
        {
#if defined(EF_ENDIAN_HAS_STDBIT_C2Y)
            return (UInt64)stdc_load8_beu32((const unsigned char *)p);
#else
            UInt32 v;
            memcpy(&v, p, sizeof(v));
            return EFEndianBEToHost32(v);
#endif
        }

        case 8:
        {
#if defined(EF_ENDIAN_HAS_STDBIT_C2Y)
            return (UInt64)stdc_load8_beu64((const unsigned char *)p);
#else
            UInt64 v;
            memcpy(&v, p, sizeof(v));
            return EFEndianBEToHost64(v);
#endif
        }

        default:
            return 0;
    }
}

/**
 * @brief Stores a little-endian integer chunk.
 *
 * Writes the lowest @p n bytes of @p v in little-endian order.
 * Supports chunk sizes of 1, 2, 4 and 8 bytes.
 *
 * @param p Destination buffer.
 * @param v Integer to store.
 * @param n Number of bytes to write.
 *
 * @pre For supported sizes, @p p must reference at least @p n writable bytes.
 *
 * @note Does not require @p p to be naturally aligned.
 * @note Higher-order bytes of @p v are discarded.
 *
 * @internal
 */
static inline void EFEndianStoreChunkLE(UInt8 *p,
                                        const UInt64 v,
                                        const EFSize n)
{
    switch(n)
    {
        case 1:
            p[0] = (UInt8)v;
            return;

        case 2:
        {
#if defined(EF_ENDIAN_HAS_STDBIT_C2Y)
            stdc_store8_leu16((uint_least16_t)v, (unsigned char *)p);
#else
            const UInt16 chunk = EFEndianHostToLE16((UInt16)v);
            memcpy(p, &chunk, sizeof(chunk));
#endif
            return;
        }

        case 4:
        {
#if defined(EF_ENDIAN_HAS_STDBIT_C2Y)
            stdc_store8_leu32((uint_least32_t)v, (unsigned char *)p);
#else
            const UInt32 chunk = EFEndianHostToLE32((UInt32)v);
            memcpy(p, &chunk, sizeof(chunk));
#endif
            return;
        }

        case 8:
        {
#if defined(EF_ENDIAN_HAS_STDBIT_C2Y)
            stdc_store8_leu64((uint_least64_t)v, (unsigned char *)p);
#else
            const UInt64 chunk = EFEndianHostToLE64(v);
            memcpy(p, &chunk, sizeof(chunk));
#endif
            return;
        }

        default:
            return;
    }
}

/**
 * @brief Stores a big-endian integer chunk.
 *
 * Writes the lowest @p n bytes of @p v in big-endian order.
 * Supports chunk sizes of 1, 2, 4 and 8 bytes.
 *
 * @param p Destination buffer.
 * @param v Integer to store.
 * @param n Number of bytes to write.
 *
 * @pre For supported sizes, @p p must reference at least @p n writable bytes.
 *
 * @note Does not require @p p to be naturally aligned.
 * @note Higher-order bytes of @p v are discarded.
 *
 * @internal
 */
static inline void EFEndianStoreChunkBE(UInt8 *p,
                                        const UInt64 v,
                                        const EFSize n)
{
    switch(n)
    {
        case 1:
            p[0] = (UInt8)v;
            return;

        case 2:
        {
#if defined(EF_ENDIAN_HAS_STDBIT_C2Y)
            stdc_store8_beu16((uint_least16_t)v, (unsigned char *)p);
#else
            const UInt16 chunk = EFEndianHostToBE16((UInt16)v);
            memcpy(p, &chunk, sizeof(chunk));
#endif
            return;
        }

        case 4:
        {
#if defined(EF_ENDIAN_HAS_STDBIT_C2Y)
            stdc_store8_beu32((uint_least32_t)v, (unsigned char *)p);
#else
            const UInt32 chunk = EFEndianHostToBE32((UInt32)v);
            memcpy(p, &chunk, sizeof(chunk));
#endif
            return;
        }

        case 8:
        {
#if defined(EF_ENDIAN_HAS_STDBIT_C2Y)
            stdc_store8_beu64((uint_least64_t)v, (unsigned char *)p);
#else
            const UInt64 chunk = EFEndianHostToBE64(v);
            memcpy(p, &chunk, sizeof(chunk));
#endif
            return;
        }

        default:
            return;
    }
}

/**
 * @brief Loads a variable-length little-endian integer.
 *
 * Decodes up to sizeof(EFUInt128) bytes as an unsigned integer.
 *
 * On little-endian hosts, copies directly into the integer's object
 * representation. Otherwise, loads and combines 8-, 4-, 2- and
 * 1-byte chunks.
 *
 * @param p Pointer to the input bytes.
 * @param n Number of bytes to read.
 *
 * @return The decoded integer, or zero when @p n exceeds the supported
 *         window size.
 *
 * @pre When @p n is nonzero and valid, @p p must reference at least
 *      @p n readable bytes.
 *
 * @note Supports unaligned input buffers.
 * @note A zero-length window returns zero without accessing @p p.
 */
static inline EFUInt128 EFEndianLoadWindowLE(const UInt8 *p,
                                             const EFSize n)
{
    if(n > sizeof(EFUInt128))
    {
        return 0;
    }

    if(n == 0)
    {
        return 0;
    }

#if kEFEndianHost == kEFEndianLittle

    EFUInt128 v = 0;
    memcpy(&v, p, n);

    return v;

#else

    EFUInt128 v = 0;

    for(EFSize offset = 0; offset < n;)
    {
        const EFSize chunk = EFEndianWindowChunkSize(n - offset);

        v |= (EFUInt128)EFEndianLoadChunkLE(p + offset, chunk)
             << (offset * 8);

        offset += chunk;
    }

    return v;

#endif
}

/**
 * @brief Stores a variable-length little-endian integer.
 *
 * Writes the lowest @p n bytes of @p v in little-endian order.
 *
 * On little-endian hosts, copies directly from the integer's object
 * representation. Otherwise, decomposes the value into 8-, 4-, 2-
 * and 1-byte chunks.
 *
 * @param p Destination buffer.
 * @param v Integer to store.
 * @param n Number of bytes to write.
 *
 * @pre When @p n is nonzero and valid, @p p must reference at least
 *      @p n writable bytes.
 *
 * @note Supports unaligned output buffers.
 * @note Higher-order bytes are discarded when @p n is smaller than
 *       sizeof(EFUInt128).
 * @note A zero-length window performs no writes.
 * @note Invalid lengths leave the destination unchanged.
 */
static inline void EFEndianStoreWindowLE(UInt8 *p,
                                         const EFUInt128 v,
                                         const EFSize n)
{
    if(n > sizeof(EFUInt128))
    {
        return;
    }

    if(n == 0)
    {
        return;
    }

#if kEFEndianHost == kEFEndianLittle

    memcpy(p, &v, n);

#else

    for(EFSize offset = 0; offset < n;)
    {
        const EFSize chunk = EFEndianWindowChunkSize(n - offset);

        EFEndianStoreChunkLE(
            p + offset,
            (UInt64)(v >> (offset * 8)),
            chunk
        );

        offset += chunk;
    }

#endif
}

/**
 * @brief Loads a variable-length big-endian integer.
 *
 * Decodes up to sizeof(EFUInt128) bytes as an unsigned integer.
 *
 * On big-endian hosts, copies directly into the least significant
 * portion of the integer's object representation. Otherwise, loads
 * and combines 8-, 4-, 2- and 1-byte chunks.
 *
 * @param p Pointer to the input bytes.
 * @param n Number of bytes to read.
 *
 * @return The decoded integer, or zero when @p n exceeds the supported
 *         window size.
 *
 * @pre When @p n is nonzero and valid, @p p must reference at least
 *      @p n readable bytes.
 *
 * @note Supports unaligned input buffers.
 * @note A zero-length window returns zero without accessing @p p.
 */
static inline EFUInt128 EFEndianLoadWindowBE(const UInt8 *p,
                                             const EFSize n)
{
    if(n > sizeof(EFUInt128))
    {
        return 0;
    }

    if(n == 0)
    {
        return 0;
    }

#if kEFEndianHost == kEFEndianBig

    EFUInt128 v = 0;

    memcpy(
        (unsigned char *)&v + sizeof(v) - n,
        p,
        n
    );

    return v;

#else

    EFUInt128 v = 0;

    for(EFSize offset = 0; offset < n;)
    {
        const EFSize chunk = EFEndianWindowChunkSize(n - offset);

        v = (v << (chunk * 8)) |
            EFEndianLoadChunkBE(p + offset, chunk);

        offset += chunk;
    }

    return v;

#endif
}

/**
 * @brief Stores a variable-length big-endian integer.
 *
 * Writes the lowest @p n bytes of @p v in big-endian order.
 *
 * On big-endian hosts, copies directly from the least significant
 * portion of the integer's object representation. Otherwise,
 * decomposes the value into 8-, 4-, 2- and 1-byte chunks.
 *
 * @param p Destination buffer.
 * @param v Integer to store.
 * @param n Number of bytes to write.
 *
 * @pre When @p n is nonzero and valid, @p p must reference at least
 *      @p n writable bytes.
 *
 * @note Supports unaligned output buffers.
 * @note Higher-order bytes are discarded when @p n is smaller than
 *       sizeof(EFUInt128).
 * @note A zero-length window performs no writes.
 * @note Invalid lengths leave the destination unchanged.
 */
static inline void EFEndianStoreWindowBE(UInt8 *p,
                                         const EFUInt128 v,
                                         const EFSize n)
{
    if(n > sizeof(EFUInt128))
    {
        return;
    }

    if(n == 0)
    {
        return;
    }

#if kEFEndianHost == kEFEndianBig

    memcpy(
        p,
        (const unsigned char *)&v + sizeof(v) - n,
        n
    );

#else

    for(EFSize offset = 0; offset < n;)
    {
        const EFSize remaining = n - offset;
        const EFSize chunk = EFEndianWindowChunkSize(remaining);
        const EFSize shift = (remaining - chunk) * 8;

        EFEndianStoreChunkBE(
            p + offset,
            (UInt64)(v >> shift),
            chunk
        );

        offset += chunk;
    }

#endif
}

#undef EF_ENDIAN_HAS_STDBIT_C23
#undef EF_ENDIAN_HAS_STDBIT_C2Y

#endif /* EFENDIAN_H */