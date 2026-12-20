#ifndef SO3_OVERLAYS_1067_00_RESOURCE_LIST_H
#define SO3_OVERLAYS_1067_00_RESOURCE_LIST_H

#include "types.h"

/** Link of a listed object, as the archive list walks it. */
typedef struct FieldResourceListNode
{
    u8 unk00[8];
    struct FieldResourceListNode* next;
} FieldResourceListNode;

/** Partial view of FieldArchiveList: the list of archive loaders that 1070's copies of its helpers walk. */
typedef struct FieldArchiveListView
{
    u8 unk00[0x14];
    FieldResourceListNode sentinel;
} FieldArchiveListView;

/** Partial view of a listed FieldArchiveLoader. */
typedef struct FieldResourceListEntry
{
    FieldResourceListNode link;
    u8 unk0c[8];
    u32 allocation;
    u32 buffer;
    u32 kind;
    u32 resource_key;
    u8 stream[0x1C];
    s32 ref_count;
    u8 unk44[5];
    u8 persistent : 1;
    u8 started : 1;
    u8 ready : 1;
    u8 decoded : 1;
    u8 unk49_4_7 : 4;
} FieldResourceListEntry;

#endif
