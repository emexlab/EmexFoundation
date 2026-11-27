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

/* ----------------------------------------------------------------------
 *  System Headers
 * -------------------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <stdatomic.h>
#include <pthread.h>
#include <strings.h>

/* ----------------------------------------------------------------------
 *  EmexFoundation Headers
 * -------------------------------------------------------------------- */
#include <EmexFoundation/EFRuntime/EFBase.h>
#include <EmexFoundation/EFRuntime/EFClass.h>
#include <EmexFoundation/EFRuntime/EFAllocator.h>
#include <EmexFoundation/EFString.h>

#define EFCLASS_TABLE_GROW_CAPACITY 1024

extern EFClassDefinitionNewest EFStringClass;
extern EFClassDefinitionNewest EFNumberClass;
extern EFClassDefinitionNewest EFURLClass;
extern EFClassDefinitionNewest EFUUIDClass;
extern EFClassDefinitionNewest EFDataClass;
extern EFClassDefinitionNewest EFFileHandleClass;
extern EFClassDefinitionNewest EFFileClass;
extern EFClassDefinitionNewest EFBitWalkerClass;
extern EFClassDefinitionNewest EFMappingClass;
extern EFClassDefinitionNewest EFProcessClass;
extern EFClassDefinitionNewest EFMallocBlockClass;
extern EFClassDefinitionNewest EFArrayClass;
extern EFClassDefinitionNewest EFDictionaryClass;
extern EFClassDefinitionNewest EFFileManagerClass;

static pthread_mutex_t efClassLock = PTHREAD_MUTEX_INITIALIZER;
static EFClass *efClassTable = NULL;
static EFTypeID efClassNext = kEFTypeIDFileManager;
static EFSize efClassCapacity = 0;

static inline Boolean __EFClassTableExtendIfNeeded(void)
{
    if(efClassTable == NULL)
    {
        efClassTable = EFAllocatorAllocate(kEFAllocatorDefault, sizeof(EFClass) * EFCLASS_TABLE_GROW_CAPACITY, 0);
        if(efClassTable == NULL)
        {
            return false;
        }

        efClassTable[kEFTypeIDNone]                     = NULL;
        efClassTable[kEFTypeIDString]                   = &EFStringClass;
        efClassTable[kEFTypeIDNumber]                   = &EFNumberClass;
        efClassTable[kEFTypeIDURL]                      = &EFURLClass;
        efClassTable[kEFTypeIDUUID]                     = &EFUUIDClass;
        efClassTable[kEFTypeIDData]                     = &EFDataClass;
        efClassTable[kEFTypeIDFileHandle]               = &EFFileHandleClass;
        efClassTable[kEFTypeIDFile]                     = &EFFileClass;
        efClassTable[kEFTypeIDBitWalker]                = &EFBitWalkerClass;
        efClassTable[kEFTypeIDMapping]                  = &EFMappingClass;
        efClassTable[kEFTypeIDProcess]                  = &EFProcessClass;
        efClassTable[kEFTypeIDMallocBlock]              = &EFMallocBlockClass;
        efClassTable[kEFTypeIDArray]                    = &EFArrayClass;
        efClassTable[kEFTypeIDDictionary]               = &EFDictionaryClass;
        efClassTable[kEFTypeIDFileManager]              = &EFFileManagerClass;
        efClassCapacity = 1024;
    }
    else if(efClassCapacity < efClassNext)
    {
        void *newp = EFAllocatorReallocate(kEFAllocatorDefault, efClassTable, sizeof(EFClass) * (efClassCapacity + EFCLASS_TABLE_GROW_CAPACITY), 0);
        if(newp == NULL)
        {
            return false;
        }
        efClassTable = newp;
        efClassCapacity += 1024;
    }

    return true;
}

EF_HIDDEN EFClass __EFClassGetByID(EFTypeID id)
{
    pthread_mutex_lock(&efClassLock);
    if((efClassTable == NULL && !__EFClassTableExtendIfNeeded()) || id > efClassNext)
    {
        pthread_mutex_unlock(&efClassLock);
        return NULL;
    }
    EFClass class = efClassTable[id];
    pthread_mutex_unlock(&efClassLock);
    return class;
}

EF_HIDDEN UInt16 __EFClassDetectVersion(const void *classDefinition)
{
    UInt16 version = 0;
    memcpy(&version, classDefinition, sizeof(version));

    if(version < 2 || version > EFCLASS_NEWEST_VERSION)
    {
        return 1;
    }

#if UINTPTR_MAX > 0xFFFFFFFFu
    uintptr_t firstWord = 0;
    memcpy(&firstWord, classDefinition, sizeof(firstWord));
    if(sizeof(EFTypeID) == 4 && (firstWord >> 32) != 0)
    {
        return 1;
    }
#endif /* UINTPTR_MAX > 0xFFFFFFFFu */

    return version;
}

static EFClassDefinitionNewest *EFClassCopySafely(const void *classDefinition)
{
    switch(__EFClassDetectVersion(classDefinition))
    {
        case 1:
        {
            EFClassDefinitionV1 *classDefinitionV1 = (EFClassDefinitionV1*)classDefinition;
            EFClassDefinitionNewest *newestClassDefinition = EFAllocatorAllocate(kEFAllocatorDefault, (EFSize)sizeof(EFClassDefinitionNewest), 0);
            if(newestClassDefinition == NULL)
            {
                return NULL;
            }

            newestClassDefinition->header.name = EFStringCreateWithCString(kEFAllocatorDefault, classDefinitionV1->name, kEFStringEncodingUTF8);
            newestClassDefinition->header.version = EFCLASS_NEWEST_VERSION;
            newestClassDefinition->init = classDefinitionV1->init;
            newestClassDefinition->deinit = classDefinitionV1->deinit;
            newestClassDefinition->equal = classDefinitionV1->equal;
            newestClassDefinition->hash = classDefinitionV1->hash;
            newestClassDefinition->copyDescription = classDefinitionV1->copyDescription;

            return newestClassDefinition;
        }
        case 2:
        {
            EFClassDefinitionV2 *classDefinitionV2 = (EFClassDefinitionV2*)classDefinition;
            EFClassDefinitionNewest *newestClassDefinition = EFAllocatorAllocate(kEFAllocatorDefault, (EFSize)sizeof(EFClassDefinitionNewest), 0);
            if(newestClassDefinition == NULL)
            {
                return NULL;
            }

            newestClassDefinition->header.name = EFStringCreateWithCString(kEFAllocatorDefault, classDefinitionV2->name, kEFStringEncodingUTF8);
            newestClassDefinition->header.version = EFCLASS_NEWEST_VERSION;
            newestClassDefinition->init = classDefinitionV2->init;
            newestClassDefinition->deinit = classDefinitionV2->deinit;
            newestClassDefinition->equal = classDefinitionV2->equal;
            newestClassDefinition->hash = classDefinitionV2->hash;
            newestClassDefinition->copyDescription = NULL;
            newestClassDefinition->copyDebugDescription = classDefinitionV2->copyDescription;

            return newestClassDefinition;
        }
        case 3:
        {
            EFClassDefinitionV3 *classDefinitionV3 = (EFClassDefinitionV3*)classDefinition;
            EFClassDefinitionNewest *newestClassDefinition = EFAllocatorAllocate(kEFAllocatorDefault, (EFSize)sizeof(EFClassDefinitionNewest), 0);
            if(newestClassDefinition == NULL)
            {
                return NULL;
            }

            newestClassDefinition->header.name = EFStringCreateCopy(kEFAllocatorDefault, classDefinitionV3->header.name);
            newestClassDefinition->header.version = EFCLASS_NEWEST_VERSION;
            newestClassDefinition->init = classDefinitionV3->init;
            newestClassDefinition->deinit = classDefinitionV3->deinit;
            newestClassDefinition->equal = classDefinitionV3->equal;
            newestClassDefinition->hash = classDefinitionV3->hash;
            newestClassDefinition->copyDescription = NULL;
            newestClassDefinition->copyDebugDescription = classDefinitionV3->copyDescription;

            return newestClassDefinition;
        }
        case 4:
        {
            EFClassDefinitionV4 *classDefinitionV4 = (EFClassDefinitionV4*)classDefinition;
            EFClassDefinitionNewest *newestClassDefinition = EFAllocatorAllocate(kEFAllocatorDefault, (EFSize)sizeof(EFClassDefinitionNewest), 0);
            if(newestClassDefinition == NULL)
            {
                return NULL;
            }

            bcopy(classDefinitionV4, newestClassDefinition, sizeof(EFClassDefinitionNewest));

            return newestClassDefinition;
        }
        default:
            return NULL;
    }
}

EFTypeID EFClassRegister(const void *classDefinition)
{
    assert(classDefinition != NULL);
    EFClassDefinitionNewest *classDefinitionCopy = (EFClassDefinitionNewest*)EFClassCopySafely(classDefinition);
    assert(classDefinitionCopy != NULL);

    pthread_mutex_lock(&efClassLock);

    EFTypeID id = ++efClassNext;
    assert(id != 0 && __EFClassTableExtendIfNeeded());
    ((EFClassStableHeader*)classDefinition)->typeID = id;
    classDefinitionCopy->header.typeID = id;
    efClassTable[id] = classDefinitionCopy;

    pthread_mutex_unlock(&efClassLock);

    return id;
}
