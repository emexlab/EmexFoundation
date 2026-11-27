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

#ifndef EFCLASS_H
#define EFCLASS_H

/* ----------------------------------------------------------------------
 *  EmexFoundation Headers
 * -------------------------------------------------------------------- */
#include <EmexFoundation/EFRuntime/EFBase.h>

#define EFCLASS_NEWEST_VERSION 4

/* can never be changed */
typedef struct {
    UInt16 version;
    EFTypeID typeID;
    EFStringRef name;
} EFClassStableHeader;

/* changes after registration are meaningless */
typedef struct {
    const char *name;
    EFTypeID typeID;

    EFObjectInitCallback init;
    EFObjectDeinitCallback deinit;
    EFObjectEqualCallback equal;
    EFObjectCopyDescriptionCallback copyDescription;
    EFObjectHashCallback hash;
} EFClassDefinitionV1;

typedef struct {
    EFClassStableHeader header;

    /* shall not be there anymore in V3 */
    const char *name;

    /* callbacks */
    EFObjectInitCallback init;
    EFObjectDeinitCallback deinit;
    EFObjectEqualCallback equal;
    EFObjectCopyDescriptionCallback copyDescription;
    EFObjectHashCallback hash;
} EFClassDefinitionV2;

typedef struct {
    EFClassStableHeader header;

    /* callbacks */
    EFObjectInitCallback init;
    EFObjectDeinitCallback deinit;
    EFObjectEqualCallback equal;
    EFObjectCopyDescriptionCallback copyDescription;
    EFObjectHashCallback hash;
} EFClassDefinitionV3;

typedef struct {
    EFClassStableHeader header;

    /* callbacks */
    EFObjectInitCallback init;
    EFObjectDeinitCallback deinit;
    EFObjectEqualCallback equal;
    EFObjectHashCallback hash;
    EFObjectCopyDescriptionCallback copyDescription;        /* for user output, formatted for the user, readable basically */
    EFObjectCopyDescriptionCallback copyDebugDescription;   /* debugging output */
} EFClassDefinitionV4;

typedef EFClassDefinitionV4 EFClassDefinitionNewest;  /* bleeding edge could be unstable if many users from many platforms compile it */
typedef EFClassDefinitionV4 *EFClass;

EF_EXTERN EFTypeID EFClassRegister(const void *classDefinition);

#endif /* EFCLASS_H */
