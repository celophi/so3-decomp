#include "include_asm.h"
#include "vu0.h"
#include "overlays/1070-00/text_00202FB0.h"
#include "overlays/1070-00/text_00284BF0.h"
#include "overlays/1067-00/character_resources.h"
#include "overlays/1067-00/field_sounds.h"
#include "overlays/1067-00/named_actor.h"
#include "overlays/1067-00/field_transition.h"
#include "overlays/1067-00/height_map_object.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/lib/model.h"
#include "overlays/lib/scene.h"
#include "sdk/main/libc_0013CA60.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/light_random.h"
#include "main/entry_table.h"
#include "sdk/main/libc_guess_0013CD50.h"
#include "overlays/lib/shape.h"
#include "overlays/lib/animation.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/1067-00/field_sounds_inlines.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/1067-00/script_field_commands.h"
#include "overlays/1067-00/particle_effects.h"
#include "overlays/1067-00/script_object.h"
#include "main/resident_data.h"
#include "overlays/1067-00/event_actor.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/1067-00/idle_command_list.h"
#include "angle.h"
#include "overlays/1067-00/field_shapes.h"
#include "overlays/lib/link_system.h"
#include "overlays/lib/renderer.h"
#include "overlays/lib/light_list.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "main/sound.h"
#include "overlays/1067-00/field_loader_storage.h"
#include "overlays/1067-00/named_actor_inlines.h"
#include "overlays/lib/depth_of_field.h"
#include "sdk/main/libc_guess_0013C948.h"
#include "main/system.h"
#include "overlays/lib/save_data.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/1067-00/camera_motion.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/1067-00/player_actor.h"
#include "overlays/1067-00/menu_camera.h"
#include "overlays/1067-00/camera_commands.h"
#include "overlays/1067-00/field_frame.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/label_widgets.h"
#include "overlays/1067-00/resource_channel.h"
#include "overlays/lib/message_window.h"
#include "overlays/1067-00/field_message_windows.h"
#include "overlays/lib/quaternion_inlines.h"
#include "main/utility.h"
#include "overlays/1067-00/grid_effect.h"
#include "overlays/1067-00/attached_actor.h"
#include "overlays/1067-00/music_loader.h"
#include "ee.h"
#include "overlays/1067-00/segment_clamp_vu0.h"
#include "overlays/1067-00/field_settings.h"
#include "overlays/1067-00/actor_commands.h"
#include "overlays/1067-00/enemy_actor.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/1067-00/track_actor.h"
#include "overlays/1067-00/actor_face.h"
#include "overlays/1067-00/transform_list.h"
#include "main/archive.h"
#include "sdk/main/libkernl_00121940.h"
#include "overlays/lib/transitions.h"
#include "overlays/1067-00/resource_loader_list.h"
#include "overlays/1067-00/field_archive.h"
#include "overlays/1067-00/script_field_commands_inlines.h"
#include "overlays/1067-00/model_actor.h"
#include "types.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/emission.h"
#include "overlays/lib/image_model.h"
#include "main/release_queue.h"
#include "overlays/1067-00/field_delta.h"
#include "overlays/1067-00/animation_entries.h"
#include "overlays/1067-00/actor_base.h"
#include "overlays/1067-00/map_shapes.h"
#include "overlays/lib/clip_region.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/lib/color_model.h"
#include "overlays/lib/shape_vu0.h"
#include "overlays/lib/transform_inlines.h"
#include "overlays/1067-00/vector_load_vu0.h"
#include "overlays/1067-00/map_object_inlines.h"
#include "overlays/lib/camera_context.h"
#include "overlays/1067-00/retained_resource_loader.h"
#include "sdk/main/libc_guess_00137290.h"

extern void* D_001B6620;

extern FieldContextRef* D_001B64B0;

void func_121E80(void* owner, void* object);

void func_00206880(void* object);

void func_002B3010(void* context, u32 value);

static inline FieldStateListElement3C* find_state_element(FieldContext34* object, s32 key);

/**
 * @brief Find the first element whose signed key matches the supplied key.
 * @param object Receiver containing the circular list.
 * @param key Signed key to find.
 * @return The matching element, or null at the sentinel.
 */
static inline FieldStateListElement3C* find_state_element(FieldContext34* object, s32 key)
{
    FieldResourceListNode* node = &object->unk14;

    for (;;)
    {
        node = node->next;

        if (&object->unk14 == node)
        {
            break;
        }

        if (key == ((FieldStateListElement3C*)node)->unk3c)
        {
            return (FieldStateListElement3C*)node;
        }
    }

    return 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/character_resources", __dt__22FieldSingleBlockLoaderFv);

s32 func_00204470(void* object)
{
    return 2;
}

void func_00204480(FieldRecordQueue* object)
{
    if (object->unk1c != 0)
    {
        for (s32 index = 0; index < object->unk24; index++)
        {
            FieldRecord1C* record = &object->unk1c[index];
            record->unk0c = -1;
            record->unk04 = 0;
            record->unk10 = 0;
            record->unk16_0 = 0;
            record->unk16_1 = 1;
            record->unk08_0 = 0;
            record->unk16_2 = 0;
            record->unk14 = 0;
            record->unk15 = 0;
        }
    }

    object->unk20 = 0;
    object->unk33 = 0;
    object->unk31 = 0;
    object->unk32 = 0;
}

void func_00204550(void* object)
{
    func_4D7EB0(object);
    func_121E80(D_001B6620, object);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/character_resources", func_00204580);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/character_resources", func_00204870);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/character_resources", func_00204AD0);

/**
 * @brief Initialize the receiver and update its shared context value.
 * @param object Receiver containing the value at offset 0x3C.
 */
void func_00205090(void* object)
{
    func_00206880(object);
    func_002B3010(D_001B64B0->context->unk2c, *(u32*)((u8*)object + 0x3C));
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/character_resources", func_002050D0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/character_resources", func_00205260);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/character_resources", func_00205410);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/character_resources", func_00205480);

FieldRecord1C* func_00205620(FieldRecord1C* record)
{
    record->unk0c = -1;
    record->unk04 = 0;
    record->unk10 = 0;
    record->unk16_0 = 0;
    record->unk16_1 = 1;
    record->unk08_0 = 0;
    record->unk16_2 = 0;
    record->unk14 = 0;
    record->unk15 = 0;
    return record;
}

/**
 * @brief Release the requests of every loader in the manager's list.
 */
void FieldLoaderManager::release_all_requests()
{
    FieldListLinks* node = reinterpret_cast<FieldListLinks*>(&sentinel);

    for (;;)
    {
        node = node->next;

        if (!node || reinterpret_cast<FieldListLinks*>(&sentinel) == node)
        {
            break;
        }

        static_cast<FieldRangeLoader*>(node)->release_requests();
    }
}

/** @brief Update the loaders, then run and drop the completion callback once every loader has finished. */
void FieldLoaderManager::update()
{
    update_nodes();

    if (finished_callback != 0)
    {
        bool finished = true;
        FieldListLinks* node = reinterpret_cast<FieldListLinks*>(&sentinel);

        for (;;)
        {
            node = node->next;

            if (reinterpret_cast<FieldListLinks*>(&sentinel) == node)
            {
                break;
            }

            if (static_cast<FieldRangeLoader*>(node)->request_state < 5)
            {
                finished = false;
            }
        }

        if (finished)
        {
            finished_callback->on_notify(0);
            finished_callback = 0;
        }
    }
}

/**
 * @brief Release every loader's requests and move the loaders to the field's loader list.
 */
void FieldLoaderManager::retire_loaders()
{
    FieldListLinks* node = list_head()->next;

    for (;;)
    {
        FieldRangeLoader* loader = static_cast<FieldRangeLoader*>(node);

        if (!node || list_head() == node)
        {
            break;
        }

        node = node->next;
        loader->release_requests();
        loader->request_state = FIELD_REQUEST_IDLE;
        lib_object_detach_owner(loader);
        g_field_context_ref->context->loader_list->append_node(loader, -1);
    }
}

/**
 * @brief Ask the loader with a key to remove itself.
 * @param manager The field's loader manager.
 * @param key Loader key.
 * @param unused Unused.
 */
void remove_loader_by_key(void* manager, u32 key, u32 unused)
{
    FieldRangeLoader* loader = static_cast<FieldLoaderManager*>(manager)->find_loader(key);

    if (loader != 0)
    {
        loader->request_removal();
    }
}

u8 func_002058A0(FieldContext34* object, s32 key)
{
    FieldStateListElement3C* found = find_state_element(object, key);

    if (found == 0)
    {
        return 0xFE;
    }

    return found->unk15;
}

FieldStateListElement3C* func_002058F0(FieldContext34* object, s32 key, s32 unused)
{
    return find_state_element(object, key);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/character_resources", __dt__28FieldHeapSceneResourceLoaderFv);

s32 func_002059A0(void* object)
{
    return 3;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/character_resources", func_002059B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/character_resources", __dt__16FieldRangeLoaderFv);

/** @brief Destroy the loader manager. */
FieldLoaderManager::~FieldLoaderManager()
{
}

s32 func_00205BD0(void* object)
{
    return 3;
}

void func_00205BE0(void* object)
{
    func_4D7EB0(object);
    func_121E80(D_001B6620, object);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/character_resources", func_00205C10);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/character_resources", func_00205E50);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/character_resources", func_00205F20);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/character_resources", func_00206030);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/character_resources", func_002064D0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/character_resources", func_00206760);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/character_resources", func_00206880);

void FieldClass16C970::func_slot0c(void* arg)
{
    unk34_0 = 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/character_resources", __dt__16FieldClass16C940Fv);

/**
 * @brief Allocate a buffer, retrying after other listed loaders release storage.
 * @param size Requested buffer size in bytes.
 * @param mode Nonzero for the library allocator, zero for the resident allocator.
 * @return Allocated buffer, or null when allocation or recovery fails after at most eight attempts.
 */
void* FieldListObject::allocate_loader_buffer(u32 size, s32 mode)
{
    FieldResourceLoaderList* manager = static_cast<FieldResourceLoaderList*>(owner);

    for (s32 attempt = 0; attempt < 8; attempt++)
    {
        void* result;

        if (mode)
        {
            lib_settle_c_heap();
            result = lib_allocate_highest(size, 0x40);
        }
        else
        {
            result = lib_memalign(0x80, size);
        }

        if (result)
        {
            return result;
        }

        if (manager->node_count == 1 || !field_reclaim_loader_buffers(manager, this))
        {
            break;
        }
    }

    return 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/character_resources", func_00206A90);
