#include "include_asm.h"
#include "overlays/1067-00/text_0025E420.h"
#include "overlays/1067-00/text_00257750.h"
#include "overlays/1067-00/text_001ED7E0.h"
#include "overlays/1067-00/text_001DED80.h"
#include "overlays/1067-00/text_0022DC70.h"
#include "overlays/lib/render_channels.h"
#include "overlays/lib/disc_effects.h"
#include "overlays/lib/heap_probe.h"
#include "sdk/main/libc_guess_00137290.h"
#include "sdk/main/libkernl_00121940.h"


INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0025E420", func_0025E420);

extern "C" u32 D_001B61B4;
extern "C" u32 D_001B65AC;
extern "C" u32 D_001B651C;
extern "C" u32 D_001B6548;
extern "C" u32 D_001B654C;

/** @brief Stop the loader, release its buffers and worker thread, and clear the global ground hooks. */
FieldClass153CD0::~FieldClass153CD0()
{
    func_00258860(this, 0, 0);
    delete[] unk4c;
    unk4c = 0;
    delete unk58;
    unk58 = 0;
    D_001B61B4 = 0;
    D_001B65AC = 0;
    D_001B651C = 0;
    D_001B6548 = 0;
    D_001B654C = 0;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0025E420", __ct__16FieldClass153CD0Fv);

struct SmallConditionalInput04
{
    u8 unk00[4];
    float unk04;
};

/**
 * @brief Write the output pair for positive or NaN input.
 * @param object Unused interface argument.
 * @param value Input whose float at offset 4 is tested.
 * @param zero_output Receives zero when the test passes; otherwise unchanged.
 * @param small_output Receives 0.05 when the test passes; otherwise unchanged.
 * @return One for positive or NaN input, otherwise zero.
 */
s32 func_0025E840(void* object, const void* value, float* zero_output, float* small_output)
{
    const struct SmallConditionalInput04* state = (const struct SmallConditionalInput04*)value;

    if (!(state->unk04 <= 0.0f))
    {
        *zero_output = 0.0f;
        *small_output = 0.05f;
        return 1;
    }

    return 0;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0025E420", func_0025E880);

/**
 * @brief Report the receiver's fixed category.
 * @param object Unused receiver.
 * @return Always 16.
 */
s32 func_0025E910(FieldObject153CB0* object)
{
    return 16;
}

/**
 * @brief Report this object's default list kind.
 * @return Always 4.
 */
s32 FieldClass153CD0::get_default_list_kind()
{
    return 4;
}

/** @brief Detach this object and add it to the resident release queue. */
void FieldClass153CD0::func_001DD7B0()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0025E420", func_0025E960);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0025E420", func_0025EAD0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0025E420", func_0025EBC0);

/**
 * @brief Release resources in every allocated request slot.
 * @param object Loader view containing the request array and slot capacity.
 */
extern "C" void func_0025ED00(FieldLateNodes* object)
{
    for (int i = 0; i < object->count; i++)
    {
        FieldLateNode20* node = &object->nodes[i];
        node->unk00();
    }
}

/**
 * @brief Flush the cache once and mark the request callback ready.
 * @param object Loader view containing the callback-ready flag.
 */
extern "C" void func_0025ED80(FieldLateFlag30* object)
{
    if (!object->unk30_1)
    {
        FlushCache(0);
        object->unk30_1 = 1;
    }
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0025E420", func_0025EDD0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0025E420", func_0025EF40);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0025E420", func_0025F030);

/**
 * @brief Release resources in every allocated request slot.
 * @param object Loader view containing the request array and slot capacity.
 */
extern "C" void func_0025F170(FieldLateNodes* object)
{
    for (int i = 0; i < object->count; i++)
    {
        FieldLateNode20* node = &object->nodes[i];
        node->unk00();
    }
}

/**
 * @brief Flush the cache once and mark the request callback ready.
 * @param object Loader view containing the callback-ready flag.
 */
extern "C" void func_0025F1F0(FieldLateFlag30* object)
{
    if (!object->unk30_1)
    {
        FlushCache(0);
        object->unk30_1 = 1;
    }
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0025E420", func_0025F240);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0025E420", func_0025F2F0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0025E420", func_0025F5A0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0025E420", func_0025FAB0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0025E420", func_0025FC50);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0025E420", func_0025FF00);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0025E420", func_00260410);

/**
 * @brief Allocate a 128-byte-aligned buffer, retrying after other listed loaders release storage.
 * @param loader Loader attached to the resource list.
 * @param size Requested buffer size in bytes.
 * @param mode Nonzero for the library allocator, zero for the resident allocator.
 * @return Allocated buffer, or null when allocation or recovery fails after at most eight attempts.
 */
extern "C" void* func_002605B0(FieldListObject* loader, u32 size, s32 mode)
{
    FieldResourceLoaderList* manager = static_cast<FieldResourceLoaderList*>(loader->owner);

    for (s32 attempt = 0; attempt < 8; attempt++)
    {
        void* result;

        if (mode)
        {
            func_00433AA0();
            result = func_00433880(size, 128);
        }
        else
        {
            result = memalign(128, size);
        }

        if (result)
        {
            return result;
        }

        if (manager->node_count == 1 || !field_reclaim_loader_buffers(manager, loader))
        {
            break;
        }
    }

    return 0;
}

/**
 * @brief Allocate a 128-byte-aligned buffer, retrying after other listed loaders release storage.
 * @param loader Loader attached to the resource list.
 * @param size Requested buffer size in bytes.
 * @param mode Nonzero for the library allocator, zero for the resident allocator.
 * @return Allocated buffer, or null when allocation or recovery fails after at most eight attempts.
 */
extern "C" void* func_00260690(FieldListObject* loader, u32 size, s32 mode)
{
    FieldResourceLoaderList* manager = static_cast<FieldResourceLoaderList*>(loader->owner);

    for (s32 attempt = 0; attempt < 8; attempt++)
    {
        void* result;

        if (mode)
        {
            func_00433AA0();
            result = func_00433880(size, 128);
        }
        else
        {
            result = memalign(128, size);
        }

        if (result)
        {
            return result;
        }

        if (manager->node_count == 1 || !field_reclaim_loader_buffers(manager, loader))
        {
            break;
        }
    }

    return 0;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0025E420", func_00260790);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0025E420", func_002607A0);
