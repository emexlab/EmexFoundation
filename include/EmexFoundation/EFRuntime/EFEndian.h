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

#include <EmexFoundation/EFRuntime/EFBase.h>

#define kEFEndianLittle 0
#define kEFEndianBig    1

#if defined(__BYTE_ORDER__) && defined(__ORDER_LITTLE_ENDIAN__) && defined(__ORDER_BIG_ENDIAN__)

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
    return __builtin_bswap16(v);
}

static inline UInt32 EFEndianBSwap32(UInt32 v)
{
    return __builtin_bswap32(v);
}

static inline UInt64 EFEndianBSwap64(UInt64 v)
{
    return __builtin_bswap64(v);
}

#if kEFEndianHost == kEFEndianBig
#define TO_HOST16(x) __builtin_bswap16(x)
#define TO_HOST32(x) __builtin_bswap32(x)
#define TO_HOST64(x) __builtin_bswap64(x)
#else
#define TO_HOST16(x) (x)
#define TO_HOST32(x) (x)
#define TO_HOST64(x) (x)
#endif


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
                   ((v & 0x0000FF00ULL))      |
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
            return v;
    }
}

static inline EFUInt128 EFEndianLoadWindowLE(const UInt8 *p,
                                             EFSize n)
{
    if(n > sizeof(EFUInt128))
    {
        return 0;
    }

    EFUInt128 v = 0;

    for(EFSize i = 0; i < n; i++)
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

    for(EFSize i = 0; i < n; i++)
    {
        p[i] = (UInt8)(v >> (8 * i));
    }
}

#endif /* EFENDIAN_H */
