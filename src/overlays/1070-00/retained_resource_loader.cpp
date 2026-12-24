#include "include_asm.h"
#include "overlays/1070-00/text_00284BF0.h"
#include "overlays/1070-00/text_002649B0.h"
#include "overlays/1070-00/text_001E2B40.h"
#include "overlays/1067-00/movie_player.h"
#include "overlays/1067-00/idle_command_list.h"
#include "overlays/1067-00/foot_placement.h"
#include "overlays/1067-00/script_list_window.h"
#include "overlays/1067-00/retained_resource_loader.h"
#include "overlays/1067-00/camera_shake.h"
#include "overlays/1067-00/field_transition.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/lib/animation.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/vector_inlines.h"
#include "vu0.h"
#include "overlays/1067-00/door_state.h"
#include "overlays/1067-00/enemy_actor.h"
#include "overlays/1067-00/height_map_object.h"
#include "main/resident_data.h"
#include "overlays/lib/scene.h"
#include "overlays/lib/animation_channels.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "main/main.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/1067-00/actor_commands.h"
#include "overlays/1067-00/attached_actor.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/1067-00/track_actor.h"
#include "overlays/1067-00/field_sounds_inlines.h"
#include "overlays/lib/light_random.h"
#include "overlays/lib/model.h"
#include "overlays/1067-00/actor_face.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/1067-00/script_actor_commands.h"
#include "overlays/lib/light.h"
#include "overlays/1067-00/resource_loader_list.h"
#include "overlays/1067-00/named_actor.h"
#include "overlays/1067-00/release_rings.h"
#include "sdk/main/libkernl_00121940.h"
#include "sdk/main/libc_guess_00137290.h"
#include "sdk/main/libc_guess_0013CD50.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/lib/quaternion.h"
#include "overlays/1067-00/field_light.h"
#include "overlays/1067-00/script_field_commands_inlines.h"
#include "overlays/1067-00/field_loader_storage.h"
#include "overlays/1067-00/retained_field.h"
#include "overlays/lib/texture_scroll_channel.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/lib/transform_vu0.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/lib/label_widgets.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "overlays/lib/marker_widget_inlines.h"
#include "overlays/lib/selection_box_inlines.h"
#include "overlays/lib/movement_widget_inlines.h"
#include "overlays/1067-00/buffer_slots.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/1067-00/field_map.h"
#include "overlays/lib/lod_controller.h"
#include "overlays/1067-00/record_selection.h"
#include "overlays/1067-00/menu_manager.h"
#include "overlays/1067-00/menu_runtime.h"
#include "main/system.h"
#include "main/utility.h"
#include "overlays/1067-00/field_random.h"
#include "overlays/1067-00/map_effects.h"
#include "overlays/lib/palette_blend_channel.h"
#include "overlays/1067-00/script_inventor_commands.h"
#include "overlays/1067-00/script_party_commands.h"
#include "overlays/lib/game_state.h"
#include "overlays/lib/sound_effects.h"
#include "overlays/lib/system_settings.h"
#include "overlays/1067-00/script_flow_commands.h"
#include "overlays/1067-00/battle_start.h"
#include "overlays/1067-00/field_script.h"
#include "main/input.h"
#include "overlays/1067-00/player_actor.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/1067-00/input_state.h"
#include "overlays/1067-00/script_sound_commands.h"
#include "ee.h"
#include "overlays/lib/renderer.h"
#include "main/sound_stream.h"
#include "overlays/lib/save_data.h"
#include "main/entry_table.h"
#include "overlays/lib/movie_player.h"
#include "overlays/1067-00/field_settings.h"
#include "overlays/1070-00/text_00294DA0.h"
#include "overlays/1070-00/text_002B4F20.h"
#include "overlays/1067-00/scene_particles.h"
#include "overlays/1067-00/delayed_link_list.h"
#include "overlays/lib/transitions.h"
#include "overlays/lib/particle_history.h"
#include "overlays/lib/row_fill.h"
#include "overlays/lib/emission_vu0.h"
#include "overlays/lib/grid_frame_vu0.h"
#include "overlays/lib/grid_frame.h"
#include "overlays/lib/particle_grid.h"
#include "overlays/lib/particle_step.h"
#include "overlays/lib/particle_step_vu0.h"
#include "overlays/lib/vector.h"
#include "overlays/lib/grid_cells.h"
#include "overlays/lib/lights.h"
#include "overlays/1070-00/debug_build.h"

extern const char D_335640[];
extern FieldContextRef* D_001B64B0;

s32 func_002064D0(void* object);

/** Partial receiver with the conditional word at offset 0x40. */
struct FieldConditionalWord40
{
    u8 unk00[0x40];
    u32 unk40;
};

/** 0x5C-byte zeroed record stored in the resident entry table under key 0x9525090, which lib frees again. */
struct FieldBlockEntry
{
    u8 unk00[0x5C];
};


/**
 * @brief Allocate a zeroed record and store it in the resident entry table.
 * @return The entry table's store result.
 */
u32 create_field_block_entry()
{
    FieldBlockEntry* entry = ::new (17, D_335640) FieldBlockEntry;
    memset(entry, 0, sizeof(FieldBlockEntry));
    return resident_store_entry(resident_get_entry_table(resident_get_system()), entry, 0x9525090);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/retained_resource_loader", __dt__24FieldInventionInfoLoaderFv);

/**
 * @brief Store ten in the receiver word when its predicate returns one.
 * @param object Receiver checked by the predicate.
 */
void func_00294BA0(FieldConditionalWord40* object)
{
    if (func_002064D0(object) == 1)
    {
        object->unk40 = 10;
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/retained_resource_loader", func_00294BE0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/retained_resource_loader", func_00294DA0__FP23FieldRequestState294DA0);

void func_00294FE0(FieldFlagState34* object)
{
    if ((*(const u8*)&object->unk34 & 1) != 0)
    {
        object->unk34.bits.bit0 = 0;

        if (object->unk15 == 1)
        {
            while (object->unk32 < object->unk31)
            {
                object->unk32++;

                if (!object->unk1c[object->unk32].unk16_0)
                {
                    break;
                }
            }

            if (object->unk32 >= object->unk31)
            {
                object->unk15 = 5;
            }
            else
            {
                object->unk15 = 0;
            }
        }
    }
}

/** Release the allocation prefix of a nonnull entry buffer. */
static inline void release_buffer(void* buffer)
{
    if (buffer)
    {
        func_100CB0((u8*)buffer - 0x10);
    }
}

FieldClass16C970::~FieldClass16C970()
{
    if (unk1c)
    {
        func_slot48();
        release_buffer(unk1c);
        unk1c = 0;
    }

    if (unk2c != -1)
    {
        func_002BAF30(D_001B64B0->context->unke4, unk2c);
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/retained_resource_loader", func_slot1c__16FieldClass16C970Fi);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/retained_resource_loader", func_slot20__16FieldClass16C970Fv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/retained_resource_loader", func_slot24__16FieldClass16C970Fv);

void func_00295A10(FieldEntryArray295A10* object)
{
    s32 i;

    for (i = 0; i < object->unk24; i++)
    {
        func_0021A970(&object->unk1c[i]);
    }
}

void func_00295A80(FieldFlagState34* object)
{
    object->unk34.bits.bit0 = 1;
}

s32 func_00295AA0(FieldRetryState295AA0* object, u32 value, s32 mode)
{
    FieldReceiver21AB20* receiver = static_cast<FieldReceiver21AB20*>(object->unk10);

    for (s32 attempt = 0; attempt < 8; attempt++)
    {
        s32 result;

        if (mode)
        {
            lib_settle_c_heap();
            result = (s32)lib_allocate_highest(value, 0x40);
        }
        else
        {
            result = (s32)lib_memalign(0x80, value);
        }

        if (result)
        {
            return result;
        }

        if (receiver->unk0c == 1 || !func_0021AB20(receiver, object))
        {
            break;
        }
    }

    return 0;
}
