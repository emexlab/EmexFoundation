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

/* Byte order */

#define kEFEndianLittle 0
#define kEFEndianBig    1

#if defined(__BYTE_ORDER__) && defined(__ORDER_LITTLE_ENDIAN__) && defined(__ORDER_BIG_ENDIAN__)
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

typedef UInt8 EFEndian;

/* Byte swapping */

static inline UInt16 EFEndianBSwap16(UInt16 v)
{
#if defined(EF_ENDIAN_HAS_STDBIT_C2Y) && defined(UINT16_MAX)
    return (UInt16)stdc_memreverse8u16((uint16_t)v);
#else
    return __builtin_bswap16(v);
#endif
}

static inline UInt32 EFEndianBSwap32(UInt32 v)
{
#if defined(EF_ENDIAN_HAS_STDBIT_C2Y) && defined(UINT32_MAX)
    return (UInt32)stdc_memreverse8u32((uint32_t)v);
#else
    return __builtin_bswap32(v);
#endif
}

static inline UInt64 EFEndianBSwap64(UInt64 v)
{
#if defined(EF_ENDIAN_HAS_STDBIT_C2Y) && defined(UINT64_MAX)
    return (UInt64)stdc_memreverse8u64((uint64_t)v);
#else
    return __builtin_bswap64(v);
#endif
}

/* Little-endian conversions */

static inline UInt16 EFEndianLEToHost16(UInt16 v)
{
#if kEFEndianHost == kEFEndianBig
    return EFEndianBSwap16(v);
#else
    return v;
#endif
}

static inline UInt32 EFEndianLEToHost32(UInt32 v)
{
#if kEFEndianHost == kEFEndianBig
    return EFEndianBSwap32(v);
#else
    return v;
#endif
}

static inline UInt64 EFEndianLEToHost64(UInt64 v)
{
#if kEFEndianHost == kEFEndianBig
    return EFEndianBSwap64(v);
#else
    return v;
#endif
}

static inline UInt16 EFEndianHostToLE16(UInt16 v)
{
    return EFEndianLEToHost16(v);
}

static inline UInt32 EFEndianHostToLE32(UInt32 v)
{
    return EFEndianLEToHost32(v);
}

static inline UInt64 EFEndianHostToLE64(UInt64 v)
{
    return EFEndianLEToHost64(v);
}

/* Big-endian conversions */

static inline UInt16 EFEndianBEToHost16(UInt16 v)
{
#if kEFEndianHost == kEFEndianLittle
    return EFEndianBSwap16(v);
#else
    return v;
#endif
}

static inline UInt32 EFEndianBEToHost32(UInt32 v)
{
#if kEFEndianHost == kEFEndianLittle
    return EFEndianBSwap32(v);
#else
    return v;
#endif
}

static inline UInt64 EFEndianBEToHost64(UInt64 v)
{
#if kEFEndianHost == kEFEndianLittle
    return EFEndianBSwap64(v);
#else
    return v;
#endif
}

static inline UInt16 EFEndianHostToBE16(UInt16 v)
{
    return EFEndianBEToHost16(v);
}

static inline UInt32 EFEndianHostToBE32(UInt32 v)
{
    return EFEndianBEToHost32(v);
}

static inline UInt64 EFEndianHostToBE64(UInt64 v)
{
    return EFEndianBEToHost64(v);
}

/* Compatibility */

#define TO_HOST16(x) EFEndianLEToHost16(x)
#define TO_HOST32(x) EFEndianLEToHost32(x)
#define TO_HOST64(x) EFEndianLEToHost64(x)

static inline UInt64 EFEndianBSwapN(UInt64 v,
                                   UInt8 num_bytes)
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
            return ((v & 0x000000FFULL) << 16) |
                   ((v & 0x0000FF00ULL))       |
                   ((v & 0x00FF0000ULL) >> 16);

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

static inline EFUInt128 EFEndianLoadWindowLE(const UInt8 *p,
                                             EFSize n)
{
    if(n > sizeof(EFUInt128))
    {
        return 0;
    }

#if defined(EF_ENDIAN_HAS_STDBIT_C2Y)
    switch(n)
    {
        case 1:
            return (EFUInt128)stdc_load8_leu8((const unsigned char *)p);

        case 2:
            return (EFUInt128)stdc_load8_leu16((const unsigned char *)p);

        case 4:
            return (EFUInt128)stdc_load8_leu32((const unsigned char *)p);

        case 8:
            return (EFUInt128)stdc_load8_leu64((const unsigned char *)p);

        default:
            break;
    }
#endif

    EFUInt128 v = 0;

    for(EFSize i = 0; i < n; ++i)
    {
        v |= (EFUInt128)p[i] << (8 * i);
    }

    return v;
}

static inline void EFEndianStoreWindowLE(UInt8 *p,
                                         EFUInt128 v,
                                         EFSize n)
{
    if(n > sizeof(EFUInt128))
    {
        return;
    }

#if defined(EF_ENDIAN_HAS_STDBIT_C2Y)
    switch(n)
    {
        case 1:
            stdc_store8_leu8((uint_least8_t)v, (unsigned char *)p);
            return;

        case 2:
            stdc_store8_leu16((uint_least16_t)v, (unsigned char *)p);
            return;

        case 4:
            stdc_store8_leu32((uint_least32_t)v, (unsigned char *)p);
            return;

        case 8:
            stdc_store8_leu64((uint_least64_t)v, (unsigned char *)p);
            return;

        default:
            break;
    }
#endif

    for(EFSize i = 0; i < n; ++i)
    {
        p[i] = (UInt8)(v >> (8 * i));
    }
}

static inline EFUInt128 EFEndianLoadWindowBE(const UInt8 *p,
                                             EFSize n)
{
    if(n > sizeof(EFUInt128))
    {
        return 0;
    }

#if defined(EF_ENDIAN_HAS_STDBIT_C2Y)
    switch(n)
    {
        case 1:
            return (EFUInt128)stdc_load8_beu8((const unsigned char *)p);

        case 2:
            return (EFUInt128)stdc_load8_beu16((const unsigned char *)p);

        case 4:
            return (EFUInt128)stdc_load8_beu32((const unsigned char *)p);

        case 8:
            return (EFUInt128)stdc_load8_beu64((const unsigned char *)p);

        default:
            break;
    }
#endif

    EFUInt128 v = 0;

    for(EFSize i = 0; i < n; ++i)
    {
        v = (v << 8) | p[i];
    }

    return v;
}

static inline void EFEndianStoreWindowBE(UInt8 *p,
                                         EFUInt128 v,
                                         EFSize n)
{
    if(n > sizeof(EFUInt128))
    {
        return;
    }

#if defined(EF_ENDIAN_HAS_STDBIT_C2Y)
    switch(n)
    {
        case 1:
            stdc_store8_beu8((uint_least8_t)v, (unsigned char *)p);
            return;

        case 2:
            stdc_store8_beu16((uint_least16_t)v, (unsigned char *)p);
            return;

        case 4:
            stdc_store8_beu32((uint_least32_t)v, (unsigned char *)p);
            return;

        case 8:
            stdc_store8_beu64((uint_least64_t)v, (unsigned char *)p);
            return;

        default:
            break;
    }
#endif

    for(EFSize i = 0; i < n; ++i)
    {
        p[n - i - 1] = (UInt8)(v >> (8 * i));
    }
}

#undef EF_ENDIAN_HAS_STDBIT_C23
#undef EF_ENDIAN_HAS_STDBIT_C2Y

#endif /* EFENDIAN_H */
