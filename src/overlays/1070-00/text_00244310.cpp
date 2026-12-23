#include "include_asm.h"
#include "overlays/1070-00/text_00244310.h"
#include "overlays/1070-00/text_002E55F0.h"
#include "overlays/1070-00/text_001E2B40.h"
#include "overlays/lib/movie_player.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/1067-00/field_script.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/1067-00/event_actor.h"
#include "overlays/1067-00/paired_actors.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/lib/panel.h"
#include "main/utility.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/1067-00/event_shapes.h"
#include "overlays/1067-00/animation_entries.h"
#include "overlays/1067-00/battle_resource_preloader.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/1067-00/height_map_object.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/1067-00/menu_camera.h"
#include "overlays/1067-00/script_sound_commands.h"
#include "overlays/1067-00/field_archive.h"
#include "overlays/lib/scene.h"
#include "main/decode.h"
#include "main/system.h"
#include "overlays/lib/renderer.h"
#include "ee.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "main/main.h"
#include "main/heap.h"
#include "overlays/lib/render_channels.h"
#include "overlays/lib/color_fade.h"
#include "overlays/1067-00/field_packet.h"
#include "overlays/1067-00/field_frame.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/image_model.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/1067-00/field_loader_storage.h"
#include "sdk/main/libc_guess_0013C948.h"
#include "sdk/main/libc_guess_0013CD50.h"
#include "angle.h"
#include "overlays/lib/heap_probe.h"
#include "sdk/main/libc_guess_00137290.h"
#include "sdk/main/libkernl_00121940.h"
#include "overlays/lib/save_data.h"
#include "overlays/1067-00/follow_camera.h"
#include "overlays/1067-00/player_actor.h"
#include "overlays/1067-00/script_field_commands.h"
#include "main/resident_data.h"
#include "overlays/1067-00/field_transition.h"
#include "overlays/1067-00/idle_command_list.h"
#include "overlays/1067-00/field_shapes.h"
#include "overlays/lib/link_system.h"
#include "overlays/lib/light_list.h"
#include "overlays/lib/model.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "main/sound.h"
#include "vu0.h"
#include "overlays/1067-00/named_actor_inlines.h"
#include "overlays/lib/depth_of_field.h"
#include "main/entry_table.h"
#include "overlays/1067-00/camera_motion.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/1067-00/script_command_tables.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/1067-00/credits.h"
#include "overlays/1067-00/glow_effects.h"
#include "overlays/1067-00/fountain_effect.h"
#include "overlays/1067-00/menu_windows.h"
#include "overlays/1067-00/resource_buffer_loader.h"
#include "overlays/1067-00/script_party_commands.h"
#include "overlays/1067-00/sprite_grid_effect.h"
#include "overlays/1067-00/status_camera.h"
#include "overlays/lib/character.h"
#include "overlays/lib/character_record.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/lib/item_allocation.h"
#include "overlays/1067-00/retained_field.h"

/**
 * @brief Destroy the script's attachments and its special attachment.
 * @param script Script context.
 */
static inline void release_attachments(FieldScript* script)
{
    for (s32 i = 0; i < 16; i++)
    {
        if (script->windows[i])
        {
            static_cast<LibContainer*>(script->windows[i])->destroy();
            script->windows[i] = 0;
        }
    }

    if (script->choice_window)
    {
        static_cast<LibContainer*>(script->choice_window)->destroy();
        script->choice_window = 0;
    }
}

/** Handle of a kind-10 scene entry: a transform owner with an image model. */
class FieldSceneImageEntry : public LibTransformOwner
{
public:
    u8 unk90[0x354];
    LibImageModel* image;
};


static const float NO_HEIGHT = 3.4028235e38f;

/** Bit 31 of a shape owner operand: the id belongs to box and plane shapes rather than capsules. */
enum
{
    SHAPE_OWNER_BOXES = 0x80000000
};

void func_4F87D0(void);

void func_0025A770(void* target, u16 value);

void start_map_animation(void* target, u32 key, s32 value);

s32 func_0025C620(void* object);

extern FieldContextRef* D_001B64B0;
extern u32 D_001B65CC;
extern u8 g_fixed_frame_time_flag;
extern u8 D_001B6568;
extern void* D_001B6620;

void func_121E80(void* owner, void* object);

s32 func_00244310(void* object)
{
    return 1;
}

s32 func_00244320(void* object)
{
    return 1;
}

s32 func_00244330(void* object)
{
    return 1;
}

s32 func_00244340(void* object)
{
    return 1;
}

s32 func_00244350(void* object)
{
    return 1;
}

s32 func_00244360(void* object)
{
    return 1;
}

s32 func_00244370(void* object)
{
    return 1;
}

s32 func_00244380(void* object)
{
    return 1;
}

s32 func_00244390(void* object)
{
    return 1;
}

s32 func_002443A0(void* object)
{
    return 1;
}

s32 func_002443B0(void* object)
{
    return 1;
}

s32 func_002443C0(void* object)
{
    return 1;
}

s32 func_002443D0(void* object)
{
    return 1;
}

s32 func_002443E0(void* object)
{
    return 1;
}

s32 func_002443F0(void* object)
{
    return 1;
}

s32 func_00244400(void* object)
{
    return 1;
}

s32 func_00244410(void* object)
{
    return 1;
}

s32 func_00244420(void* object)
{
    return 1;
}

s32 func_00244430(void* object)
{
    return 1;
}

s32 func_00244440(void* object)
{
    return 1;
}

s32 func_00244450(void* object)
{
    return 1;
}

s32 func_00244460(void* object)
{
    return 1;
}

s32 func_00244470(void* object)
{
    return 1;
}

s32 func_00244480(void* object)
{
    return 1;
}

s32 func_00244490(void* object)
{
    return 1;
}

s32 func_002444A0(void* object)
{
    return 1;
}

s32 func_002444B0(void* object)
{
    return 1;
}

s32 func_002444C0(void* object)
{
    return 1;
}

s32 func_002444D0(void* object)
{
    return 1;
}

s32 func_002444E0(void* object)
{
    return 1;
}

s32 func_002444F0(void* object)
{
    return 1;
}

s32 func_00244500(void* object)
{
    return 1;
}

s32 func_00244510(void* object)
{
    return 1;
}

s32 func_00244520(void* object)
{
    return 1;
}

s32 func_00244530(void* object)
{
    return 1;
}

s32 func_00244540(void* object)
{
    return 1;
}

s32 func_00244550(void* object)
{
    return 1;
}

s32 func_00244560(void* object)
{
    return 1;
}

s32 func_00244570(void* object)
{
    return 1;
}

s32 func_00244580(void* object)
{
    return 1;
}

s32 func_00244590(void* object)
{
    return 1;
}

s32 func_002445A0(void* object)
{
    return 1;
}

s32 func_002445B0(void* object)
{
    return 1;
}

s32 func_002445C0(void* object)
{
    return 1;
}

s32 func_002445D0(void* object)
{
    return 1;
}

s32 func_002445E0(void* object)
{
    return 1;
}

s32 func_002445F0(void* object)
{
    return 1;
}

s32 func_00244600(void* object)
{
    return 1;
}

s32 func_00244610(void* object)
{
    return 1;
}

s32 func_00244620(void* object)
{
    return 1;
}

s32 func_00244630(void* object)
{
    return 1;
}

s32 func_00244640(void* object)
{
    return 1;
}

s32 func_00244650(void* object)
{
    return 1;
}

s32 func_00244660(void* object)
{
    return 1;
}

s32 func_00244670(void* object)
{
    return 1;
}

s32 func_00244680(void* object)
{
    return 1;
}

s32 func_00244690(void* object)
{
    return 1;
}

s32 func_002446A0(void* object)
{
    return 1;
}

s32 func_002446B0(void* object)
{
    return 1;
}

s32 func_002446C0(void* object)
{
    return 1;
}

s32 func_002446D0(void* object)
{
    return 1;
}

s32 func_002446E0(void* object)
{
    return 1;
}

s32 func_002446F0(void* object)
{
    return 1;
}

s32 func_00244700(void* object)
{
    return 1;
}

s32 func_00244710(void* object)
{
    return 1;
}

s32 func_00244720(void* object)
{
    return 1;
}

s32 func_00244730(void* object)
{
    return 1;
}

s32 func_00244740(void* object)
{
    return 1;
}

s32 func_00244750(void* object)
{
    return 1;
}

s32 func_00244760(void* object)
{
    return 1;
}

s32 func_00244770(void* object)
{
    return 1;
}

s32 func_00244780(void* object)
{
    return 1;
}

s32 func_00244790(void* object)
{
    return 1;
}

s32 func_002447A0(void* object)
{
    return 1;
}

s32 func_002447B0(void* object)
{
    return 1;
}

s32 func_002447C0(void* object)
{
    return 1;
}

s32 func_002447D0(void* object)
{
    return 1;
}

s32 func_002447E0(void* object)
{
    return 1;
}

s32 func_002447F0(void* object)
{
    return 1;
}

s32 func_00244800(void* object)
{
    return 1;
}

s32 func_00244810(void* object)
{
    return 1;
}

s32 func_00244820(void* object)
{
    return 1;
}

s32 func_00244830(void* object)
{
    return 1;
}

s32 func_00244840(void* object)
{
    return 1;
}

s32 func_00244850(void* object)
{
    return 1;
}

s32 func_00244860(void* object)
{
    return 1;
}

s32 func_00244870(void* object)
{
    return 1;
}

s32 func_00244880(void* object)
{
    return 1;
}

s32 func_00244890(void* object)
{
    return 1;
}

s32 func_002448A0(void* object)
{
    return 1;
}

s32 func_002448B0(void* object)
{
    return 1;
}

s32 func_002448C0(const FieldPointerAt540* object)
{
    D_001B65CC = *object->unk540;
    return 1;
}

s32 func_002448E0(void* object)
{
    return 1;
}

s32 func_002448F0(void* object)
{
    return 1;
}

s32 func_00244900(void* object)
{
    return 1;
}

s32 func_00244910(void* object)
{
    return 1;
}

s32 func_00244920(void* object)
{
    return 1;
}

s32 func_00244930(void* object)
{
    return 1;
}

s32 func_00244940(void* object)
{
    return 1;
}

s32 func_00244950(void* object)
{
    return 1;
}

s32 func_00244960(void* object)
{
    return 1;
}

s32 func_00244970(void* object)
{
    return 1;
}

s32 func_00244980(void* object)
{
    return 1;
}

s32 func_00244990(void* object)
{
    return 1;
}

s32 func_002449A0(void* object)
{
    return 1;
}

s32 func_002449B0(void* object)
{
    return 1;
}

s32 func_002449C0(void* object)
{
    return 1;
}

s32 func_002449D0(void* object)
{
    return 1;
}

s32 func_002449E0(void* object)
{
    return 1;
}

s32 func_002449F0(void* object)
{
    return 1;
}

s32 func_00244A00(void* object)
{
    return 1;
}

s32 func_00244A10(void* object)
{
    return 1;
}

s32 func_00244A20(void* object)
{
    return 1;
}

s32 func_00244A30(void* object)
{
    return 1;
}

s32 func_00244A40(void* object)
{
    return 1;
}

s32 func_00244A50(void* object)
{
    return 1;
}

s32 func_00244A60(void* object)
{
    return 1;
}

s32 func_00244A70(void* object)
{
    return 1;
}

s32 func_00244A80(void* object)
{
    return 1;
}

s32 func_00244A90(void* object)
{
    return 1;
}

s32 func_00244AA0(void* object)
{
    return 1;
}

s32 func_00244AB0(void* object)
{
    return 1;
}

s32 func_00244AC0(void* object)
{
    return 1;
}

s32 func_00244AD0(void* object)
{
    return 1;
}

s32 func_00244AE0(void* object)
{
    return 1;
}

s32 func_00244AF0(void* object)
{
    return 1;
}

s32 func_00244B00(void* object)
{
    return 1;
}

s32 func_00244B10(void* object)
{
    return 1;
}

s32 func_00244B20(void* object)
{
    return 1;
}

s32 func_00244B30(void* object)
{
    return 1;
}

s32 func_00244B40(void* object)
{
    return 1;
}

s32 func_00244B50(void* object)
{
    return 1;
}

s32 func_00244B60(void* object)
{
    return 1;
}

s32 func_00244B70(void* object)
{
    return 1;
}

s32 func_00244B80(void* object)
{
    return 1;
}

s32 func_00244B90(void* object)
{
    return 1;
}

s32 func_00244BA0(void* object)
{
    return 1;
}

s32 func_00244BB0(void* object)
{
    return 1;
}

s32 func_00244BC0(void* object)
{
    return 1;
}

s32 func_00244BD0(void* object)
{
    return 1;
}

s32 func_00244BE0(void* object)
{
    return 1;
}

s32 func_00244BF0(void* object)
{
    return 1;
}

s32 func_00244C00(void* object)
{
    return 1;
}

s32 func_00244C10(void* object)
{
    return 1;
}

s32 func_00244C20(void* object)
{
    return 1;
}

s32 func_00244C30(void* object)
{
    return 1;
}

s32 func_00244C40(void* object)
{
    return 1;
}

s32 func_00244C50(void* object)
{
    return 1;
}

s32 func_00244C60(void* object)
{
    return 1;
}

s32 func_00244C70(void* object)
{
    return 1;
}

s32 func_00244C80(void* object)
{
    return 1;
}

s32 func_00244C90(void* object)
{
    return 1;
}

s32 func_00244CA0(void* object)
{
    return 1;
}

s32 func_00244CB0(void* object)
{
    return 1;
}

s32 func_00244CC0(void* object)
{
    return 1;
}

s32 func_00244CD0(void* object)
{
    return 1;
}

s32 func_00244CE0(void* object)
{
    return 1;
}

s32 func_00244CF0(void* object)
{
    return 1;
}

s32 func_00244D00(void* object)
{
    return 1;
}

s32 func_00244D10(void* object)
{
    return 1;
}

s32 func_00244D20(void* object)
{
    return 1;
}

s32 func_00244D30(void* object)
{
    return 1;
}

s32 func_00244D40(void* object)
{
    return 1;
}

s32 func_00244D50(void* object)
{
    return 1;
}

s32 func_00244D60(void* object)
{
    return 1;
}

s32 func_00244D70(void* object)
{
    return 1;
}

s32 func_00244D80(void* object)
{
    return 1;
}

s32 func_00244D90(void* object)
{
    return 1;
}

s32 func_00244DA0(void* object)
{
    return 1;
}

s32 func_00244DB0(void* object)
{
    return 1;
}

s32 func_00244DC0(void* object)
{
    return 1;
}

s32 func_00244DD0(void* object)
{
    return 1;
}

s32 func_00244DE0(void* object)
{
    return 1;
}

s32 func_00244DF0(void* object)
{
    return 1;
}

s32 func_00244E00(void* object)
{
    return 1;
}

s32 func_00244E10(void* object)
{
    return 1;
}

s32 func_00244E20(void* object)
{
    return 1;
}

s32 func_00244E30(void* object)
{
    return 1;
}

s32 func_00244E40(void* object)
{
    return 1;
}

s32 func_00244E50(void* object)
{
    return 1;
}

s32 func_00244E60(void* object)
{
    return 1;
}

s32 func_00244E70(void* object)
{
    return 1;
}

s32 func_00244E80(void* object)
{
    return 1;
}

s32 func_00244E90(void* object)
{
    return 1;
}

s32 func_00244EA0(void* object)
{
    return 1;
}

s32 func_00244EB0(void* object)
{
    return 1;
}

s32 func_00244EC0(void* object)
{
    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00244310", fill_command_tables__11FieldScriptFv);

/**
 * @brief Find an item type's record.
 * @param state Game state holding the item types.
 * @param item_type Item type, 1 to 750.
 * @return The record, or null for an out-of-range type.
 */
static inline ItemCreationCategoryRecord* item_type_record(LibGameState* state, u16 item_type)
{
    u8 valid = item_type > 0 && item_type <= ITEM_TYPE_COUNT;

    if (valid)
    {
        return &state->item_types[item_type - 1];
    }

    return 0;
}

enum
{
    RUNTIME_FLAG_COUNT = 3072,
    GAME_COMMAND_FLAG_BASE = 1900
};

/**
 * @brief Read one packed runtime flag.
 * @param values Runtime values holding the flags.
 * @param bit Flag index; RUNTIME_FLAG_COUNT and above read as clear.
 * @return One when the flag is set, otherwise zero.
 */
static inline u8 read_flag(FieldRuntimeValues* values, s32 bit)
{
    if (bit >= RUNTIME_FLAG_COUNT)
    {
        return 0;
    }

    return (values->flags[bit / 8] & (1 << (bit % 8))) != 0;
}

/**
 * @brief Set or clear one packed runtime flag.
 * @param values Runtime values holding the flags.
 * @param bit Flag index; RUNTIME_FLAG_COUNT and above are ignored.
 * @param value New flag state.
 */
static inline void write_flag(FieldRuntimeValues* values, s32 bit, bool value)
{
    if (bit < RUNTIME_FLAG_COUNT)
    {
        values->flags[bit / 8] = (values->flags[bit / 8] & ~(1 << (bit % 8))) | ((value != 0) << (bit % 8));
    }
}

#pragma push
#pragma optimization_level 4
/**
 * @brief Set, clear and read a game flag, or add or remove items of a type.
 *
 * With bit 31 of first set, the rest of first numbers a flag after the first 1900: a positive second sets it, a
 * negative one clears it. Otherwise second items of type first are added (positive) or removed (negative).
 * @param first Flag number with bit 31 set, or item type.
 * @param second Signed change.
 * @return The flag's state, or the type's inventory count (-1 when an item can't be added).
 */
s32 FieldScript::game_flag_command(u32 first, u32 second)
{
    FieldRuntimeValues* values = (FieldRuntimeValues*)resident_find_entry(resident_get_entry_table(resident_get_system()), 4);

    if (first & 0x80000000)
    {
        s32 count = second;
        u32 index = first & 0x7FFFFFFF;

        if (count > 0)
        {
            write_flag(values, index + GAME_COMMAND_FLAG_BASE, true);
        }
        else if (count < 0)
        {
            write_flag(values, index + GAME_COMMAND_FLAG_BASE, false);
        }

        return read_flag(values, index + GAME_COMMAND_FLAG_BASE);
    }

    s32 count = second;

    if (count > 0)
    {
        s16 result;

        for (s32 i = 0; i < count; i++)
        {
            if (!(result = reinterpret_cast<LibGameState*>(g_game_state)->create_item(first, 0, 0, 0, true)))
            {
                break;
            }
        }

        if (result == 0)
        {
            return -1;
        }
    }
    else if (count < 0)
    {
        for (s32 i = 0; i > count; i--)
        {
            reinterpret_cast<LibGameState*>(g_game_state)->remove_unequipped_item(first);
        }
    }

    return item_type_record(g_game_state, first)->inventory_count;
}
#pragma pop

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00244310", func_00248D80);

/**
 * @brief Read a script variable word or a packed runtime flag.
 * @param object Script holding the local variables.
 * @param key Storage kind in the top nibble and index in the low 12 bits, or 0xFFFF for the result.
 * @return Stored word or normalized flag value; zero for an unknown selector.
 */
static inline u32 read_script_value(FieldScript* object, s32 key)
{
    FieldRuntimeValues* values;
    s32 index;

    if (key == SCRIPT_KEY_RESULT)
    {
        return object->result;
    }

    values = (FieldRuntimeValues*)resident_find_entry(resident_get_entry_table(resident_get_system()), 4);

    switch (key & SCRIPT_KEY_KIND_MASK)
    {
    case SCRIPT_KEY_LOCAL:
        return object->variables[key & SCRIPT_KEY_INDEX_MASK];
    case SCRIPT_KEY_GLOBAL:
        return values->variables[key & SCRIPT_KEY_INDEX_MASK];
    case SCRIPT_KEY_FLAG:
    case SCRIPT_KEY_FLAG_PAGE_2:
    case SCRIPT_KEY_FLAG_PAGE_3:
        index = (key & 0xFFFF) - SCRIPT_KEY_FLAG;
        return (values->flags[index / 8] & (1 << (index % 8))) != 0;
    case SCRIPT_KEY_TEMPORARY_FLAGS:
        index = key & SCRIPT_KEY_INDEX_MASK;
        return (values->temporary_flags[index / 8] & (1 << (index % 8))) != 0;
    default:
        return 0;
    }
}

/**
 * @brief Test one of the script's packed runtime flags.
 * @param script Field script.
 * @param key Flag number; only its low halfword is used.
 * @return Nonzero when the flag is set.
 */
s32 test_script_flag(FieldScript* script, s32 key)
{
    return read_script_value(script, (u16)key + SCRIPT_KEY_FLAG) != 0;
}

/**
 * @brief Write a script variable word or packed runtime flag.
 * @param key Encoded storage selector and index, or 0xFFFF for the current word.
 * @param value Value to write; packed flags use its truth value.
 */
void FieldScript::write_script_variable(s32 key, u32 value)
{
    FieldRuntimeValues* values;
    s32 index;
    s32 flag;

    if (key == 0xFFFF)
    {
        result = value;
        return;
    }

    values = (FieldRuntimeValues*)resident_find_entry(resident_get_entry_table(resident_get_system()), 4);

    switch (key & 0xF000)
    {
    case 0:
        variables[key & 0xFFF] = value;
        break;
    case 0x1000:
        values->variables[key & 0xFFF] = value;
        break;
    case 0x2000:
    case 0x3000:
    case 0x4000:
        index = (key & 0xFFFF) - 0x2000;
        values->flags[index / 8] = (values->flags[index / 8] & ~(1 << (index % 8))) | ((value != 0) << (index % 8));
        break;
    case 0x5000:
        flag = key & 0xFFF;
        values->temporary_flags[flag / 8] = (values->temporary_flags[flag / 8] & ~(1 << (flag % 8))) | ((value != 0) << (flag % 8));
        break;
    }
}

/**
 * @brief Read a script variable word or a packed runtime flag.
 * @param object Script holding the local variables.
 * @param key Storage kind in the top nibble and index in the low 12 bits, or 0xFFFF for the result.
 * @return Stored word or normalized flag value; zero for an unknown selector.
 */
u32 read_script_variable(FieldScript* object, s32 key)
{
    return read_script_value(object, key);
}

FieldKeyedListElement18* func_002492E0(FieldContext38* object, u32 key)
{
    FieldResourceListNode* node = &object->unk4c4;
    FieldResourceListNode* sentinel = node;

    for (;;)
    {
        node = node->next;

        if (sentinel == node)
        {
            break;
        }

        if (key == ((FieldKeyedListElement18*)node)->unk18)
        {
            return (FieldKeyedListElement18*)node;
        }
    }

    return 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00244310", load_script__11FieldScriptFPvPvi);

void func_00249490(FieldByteTargets548* object, u8 value)
{
    for (s32 i = 0; i < 16; i++)
    {
        FieldByteTargetCD* target = object->targets[i];

        if (target != 0)
        {
            target->unkcd = value;
        }
    }

    FieldByteTargetCD* target = object->targets[16];

    if (target != 0)
    {
        target->unkcd = value;
    }
}

/**
 * @brief Destroy the script's attachments and its special attachment.
 */
void FieldScript::destroy_attachments()
{
    release_attachments(this);
}


/** @brief Destroy the attachments and the listed objects. */
FieldScript::~FieldScript()
{
    release_attachments(this);
    release_nodes();
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00244310", update__11FieldScriptFv);

/**
 * One-shot list object with vtable D_1507C0 in main data: on its first update it shows or hides the current map
 * scene's kind-1 entries, then releases itself.
 */
class FieldSceneEntryVisibility : public FieldListObject
{
public:
    /** @brief Destroy the object. */
    virtual ~FieldSceneEntryVisibility();

    /**
     * @brief Report the list kind used when registration requests the default.
     * @return Nine.
     */
    virtual s32 get_default_list_kind();

    /** @brief Detach the object and queue it for release. */
    virtual void release();

    /** @brief Remove the object, then show or hide the current map's scene entries by mode. */
    virtual void update();

    s32 mode;
    float distance;
};


/** @brief Destroy the object. */
FieldSceneEntryVisibility::~FieldSceneEntryVisibility()
{
}

/**
 * @brief Initialize the receiver, then pass it to the shared owner.
 * @param object Receiver to initialize and process.
 */
void func_00249930(void* object)
{
    func_4D7EB0(object);
    func_121E80(D_001B6620, object);
}

s32 func_00249960(void* object)
{
    return 9;
}

s32 func_00249970(const FieldPointerAt540* object)
{
    D_001B6568 = (*object->unk540 & 1) != 0;
    return 1;
}

/**
 * @brief Script command: remove every delayed field shape with the given owner id.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldDisplayScript::remove_shapes_by_owner(u32 count)
{
    const u32* arg = current;
    current = arg + 1;
    u32 key = *arg;

    if (key & SHAPE_OWNER_BOXES)
    {
        key &= ~SHAPE_OWNER_BOXES;

        for (s32 i = 0; i < 64; i++)
        {
            LibLinkCollider* collider = static_cast<LibLinkCollider*>(g_retained_link_colliders[i]);

            if (collider)
            {
                switch (collider->type_id)
                {
                case FIELD_SHAPE_PLANE:
                    if (key == static_cast<FieldDelayedPlane*>(collider)->owner_id)
                    {
                        forget_link_collider(collider);
                        lib_object_detach_owner(collider);
                        collider->destroy();
                    }

                    break;
                case FIELD_SHAPE_BOX:
                    if (key == static_cast<FieldDelayedRect*>(collider)->owner_id)
                    {
                        forget_link_collider(collider);
                        lib_object_detach_owner(collider);
                        collider->destroy();
                    }

                    break;
                }
            }
        }
    }
    else
    {
        for (s32 i = 0; i < 64; i++)
        {
            LibLinkShape* shape = static_cast<LibLinkShape*>(g_retained_link_shapes[i]);

            if (shape && shape->type_id == FIELD_SHAPE_CAPSULE && key == static_cast<FieldDelayedCapsule*>(shape)->owner_id)
            {
                forget_link_shape(shape);
                lib_object_detach_owner(shape);
                shape->destroy();
            }
        }
    }

    return 1;
}


/**
 * @brief Move every delayed field shape with the given owner id to the next three script floats.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldDisplayScript::move_shapes_by_owner(u32 count)
{
    u32 owner = *current++;
    s32 shape_count;
    LibVectorEntry position(0.0f, 0.0f, 0.0f, 1.0f);

    position.x = *(const float*)current++;
    position.y = *(const float*)current++;
    position.z = *(const float*)current++;

    if (owner & SHAPE_OWNER_BOXES)
    {
        shape_count = count_link_colliders();

        for (s32 i = 0; i < shape_count; i++)
        {
            LibListObject* object = g_retained_link_colliders[i];

            switch (static_cast<LibTransformOwner*>(object)->type_id)
            {
            case FIELD_SHAPE_PLANE:
                if ((owner & ~SHAPE_OWNER_BOXES) == static_cast<FieldDelayedPlane*>(object)->owner_id)
                {
                    static_cast<FieldDelayedPlane*>(object)->set_translation_vector(reinterpret_cast<LibVector4*>(&position));
                }

                break;
            case FIELD_SHAPE_BOX:
                if ((owner & ~SHAPE_OWNER_BOXES) == static_cast<FieldDelayedRect*>(object)->owner_id)
                {
                    static_cast<FieldDelayedRect*>(object)->set_translation_vector(reinterpret_cast<LibVector4*>(&position));
                }

                break;
            }
        }
    }
    else
    {
        shape_count = count_link_shapes();

        for (s32 i = 0; i < shape_count; i++)
        {
            LibListObject* object = g_retained_link_shapes[i];

            if (static_cast<LibTransformOwner*>(object)->type_id == FIELD_SHAPE_CAPSULE &&
                owner == static_cast<FieldDelayedCapsule*>(object)->owner_id)
            {
                static_cast<FieldDelayedCapsule*>(object)->set_translation_vector(reinterpret_cast<LibVector4*>(&position));
            }
        }
    }

    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00244310", func_00249CF0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00244310", func_00249FB0);

/**
 * @brief Notify matching entries in the shared context list.
 * @param object Receiver containing the source key pointer at 0x540.
 * @return Always one.
 */
s32 func_0024A1F0(const FieldPointerAt540* object)
{
    func_002EC930(D_001B64B0->context->unk68, *object->unk540);
    return 1;
}

/**
 * @brief Script command: create an occluder node from the script's id, placement and size, and add it to the
 * context's occluder list.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldDisplayScript::add_occluder(u32 count)
{
    LibVector4 translation;
    LibVector4 orientation;
    FieldOccluder* object = new FieldOccluder;

    if (object)
    {
        s32 id = *(const s32*)current++;
        translation.x = *(const float*)current++;
        translation.y = *(const float*)current++;
        translation.z = *(const float*)current++;
        orientation.x = *(const float*)current++;
        orientation.y = *(const float*)current++;
        orientation.z = *(const float*)current++;
        orientation.w = *(const float*)current++;
        float half_width = *(const float*)current++;
        float half_depth = *(const float*)current++;
        object->build_occluder(id, &translation, &orientation, half_width, half_depth, (*current & 1) != 0);
        g_field_context_ref->context->occluders->append_node(object, -1);
    }

    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00244310", add_force_field__18FieldDisplayScriptFUi);

/**
 * @brief Set up a renderer blur or glow pass from script flags; only flag 2 updates the settings, and it also sets the
 * enable flag.
 * @param pass Pass to update.
 * @param flags Script flags: 2 enables the pass, 4 masks it by the frame's alpha and 8 uses 16-bit images.
 * @param color Colour (the glow's brightness threshold).
 * @param mode Which blur levels are blended back.
 * @param strength How strongly the levels are blended back.
 * @param level_gain Extra weight each further level gets.
 */
static inline void field_set_screen_pass(LibRendererPass* pass, u32 flags, u32 color, s8 mode, float strength,
                                         float level_gain)
{
    if (flags & 2)
    {
        pass->alpha_masked = (flags & 4) != 0;
        pass->low_precision = (flags & 8) != 0;
        pass->mode = mode;
        pass->color = color;
        pass->strength = strength;
        pass->level_gain = level_gain;
    }

    pass->enabled = (flags & 2) != 0;
}

/**
 * @brief Script command: set up the renderer's glow pass (flags bit 0) or its blur pass.
 * @param count Argument count (unused).
 * @return 1.
 */
s32 FieldDisplayScript::set_screen_pass_command(u32 count)
{
    u32 flags = *current++;
    u32 color = *current & 0xFFFFFF;
    s8 mode = *current++ >> 24;
    float strength = *(const float*)current++;
    float level_gain = *(const float*)current;

    if (flags & 1)
    {
        field_set_screen_pass(static_cast<LibRenderer*>(g_renderer)->glow_pass, flags, color, mode, strength, level_gain);
    }
    else
    {
        field_set_screen_pass(static_cast<LibRenderer*>(g_renderer)->blur_pass, flags, color, mode, strength, level_gain);
    }

    return 1;
}

/**
 * @brief Script command: close the named door of the current map object, waiting until the object is ready.
 * @param count Number of argument words.
 * @return 1 once started, or 0 to retry next frame.
 */
s32 FieldDisplayScript::close_named_door(u32 count)
{
    FieldObject* object = g_field_context_ref->context->loader->current_object;

    if (!object || !object->is_active())
    {
        delay = 1.0f;
        return 0;
    }

    const char* name = reinterpret_cast<const char*>(current);
    current += 4;
    float speed = *(const float*)current++;
    s32 sound = 0;

    if (count > 5)
    {
        sound = *current;
    }

    FieldDoor* door = find_door_by_name(static_cast<FieldMapObject*>(g_field_context_ref->context->loader->current_object), name);

    if (door)
    {
        close_door(door, sound, speed);
    }

    return 1;
}

/**
 * @brief Script command: open the named door of the current map object, waiting until the object is ready.
 * @param count Number of argument words.
 * @return 1 once started, or 0 to retry next frame.
 */
s32 FieldDisplayScript::open_named_door(u32 count)
{
    s32 sound;
    float speed;
    FieldObject* object = g_field_context_ref->context->loader->current_object;

    if (!object || !object->is_active())
    {
        delay = 1.0f;
        return 0;
    }

    const char* name = reinterpret_cast<const char*>(current);
    current += 4;
    speed = *(const float*)current++;
    sound = 0;

    if (count > 5)
    {
        sound = *current;
    }

    FieldDoor* door = find_door_by_name(static_cast<FieldMapObject*>(object), name);

    if (door)
    {
        open_door(door, sound, speed);
    }

    return 1;
}

/**
 * @brief Measure the vector's xyz length.
 * @param v Vector to measure.
 * @return Length of the xyz components.
 */
static inline float field_length(const FieldVec4B& v)
{
    FieldVec4A out;
    vu0_length_xyz(&out, &v);
    return out.x;
}

/**
 * @brief Remove the object, then show or hide the current map scene's kind-1 entries.
 *
 * Mode 0 shows them all, mode 1 hides the ones marked with bit 4, and mode 2 hides the ones whose bounding sphere
 * is at least the distance away from the camera.
 */
void FieldSceneEntryVisibility::update()
{
    FieldObject* field = g_field_context_ref->context->loader->current_object;

    if (!field)
    {
        return;
    }

    LibScene* scene = static_cast<LibScene*>(field->scene);

    if (!scene)
    {
        return;
    }

    lib_object_detach_owner(this);
    release();
    s32 count = scene->header->count;

    switch (mode)
    {
    case 0:
        for (s32 i = 0; i < count; i++)
        {
            LibManagedEntry* entries = scene->entries;
            LibModel* model = static_cast<LibModel*>(entries[i].handle);

            if (entries[i].unk00 == 0 && entries[i].metadata->kind == 1)
            {
                model->draw_flags &= ~LIB_DRAW_HIDDEN;
            }
        }

        break;
    case 1:
        for (s32 i = 0; i < count; i++)
        {
            LibManagedEntry* entries = scene->entries;
            LibModel* model = static_cast<LibModel*>(entries[i].handle);

            if (entries[i].unk00 == 0 && entries[i].metadata->kind == 1)
            {
                if (model->get_draw_flags() & LIB_DRAW_CULLED)
                {
                    model->draw_flags |= LIB_DRAW_HIDDEN;
                }
            }
        }

        break;
    case 2:
    {
        FieldCameraMotion* motion = &g_field_context_ref->context->camera->motion;
        const FieldVec4B& camera = reinterpret_cast<const FieldVec4B&>(motion->current_position);

        for (s32 i = 0; i < count; i++)
        {
            LibManagedEntry* entries = scene->entries;
            LibModel* model = static_cast<LibModel*>(entries[i].handle);

            if (entries[i].unk00 == 0 && entries[i].metadata->kind == 1)
            {
                LibVector4* bounds = &model->bounding_sphere;
                FieldVec4B offset;
                offset.x = model->base_transform.m[0][3];
                offset.y = model->base_transform.m[1][3];
                offset.z = model->base_transform.m[2][3];
                offset.w = 1.0f;
                offset = camera - offset;

                if (field_length(offset) - bounds->w >= distance)
                {
                    model->draw_flags |= LIB_DRAW_HIDDEN;
                }
            }
        }

        break;
    }
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00244310", func_0024ACB0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00244310", func_0024AD80);

/**
 * @brief Script command: set the map's step ground kind and step sound bank, leaving either alone when negative.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldDisplayScript::set_step_sounds(u32 count)
{
    s32 ground_kind = *current++;
    s32 sound_bank = *(const s32*)current;

    if (ground_kind >= 0)
    {
        g_field_context_ref->context->loader->step_ground_kind = ground_kind;
    }

    if (sound_bank >= 0)
    {
        g_field_context_ref->context->loader->step_sound_bank = sound_bank;
    }

    return 1;
}

/**
 * @brief Script command: move the map's light scale to a target over a duration.
 * @param count Number of arguments; with one, the target is the map's base light scale.
 * @return 1.
 */
s32 FieldDisplayScript::fade_light_scale(u32 count)
{
    FieldLoader* loader = g_field_context_ref->context->loader;
    float duration = *(const u32*)current++;
    FieldVec4A target;

    if (count > 1)
    {
        target.x = *(const float*)current++;
        target.y = *(const float*)current++;
        target.z = *(const float*)current;
    }
    else
    {
        target = *reinterpret_cast<FieldVec4A*>(&loader->base_light_scale);
    }

    move_light_scale(loader, duration, reinterpret_cast<FieldVec4B*>(&target));
    return 1;
}

/**
 * @brief Script command: during an event, start loading a map's resources.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldDisplayScript::queue_event_map_load(u32 count)
{
    if (!event_active)
    {
        return 1;
    }

    start_field_transition(g_field_context_ref->context->loader, *current, 0, 0);
    return 1;
}

#pragma push
#pragma inline_depth(5)
/** @brief Blend the ambient colour and the map's colour modulation toward the tint, then release once there. */
void FieldMapTint::update()
{
    FieldMapObject* field = static_cast<FieldMapObject*>(g_field_context_ref->context->loader->current_object);

    if (!field)
    {
        lib_object_detach_owner(this);
        release();
        return;
    }

    FieldVec4B ambient;
    FieldVec4B colour;

    if (elapsed < duration || !field)
    {
        elapsed += g_frame_ticks;
        ambient = (target_ambient - start_ambient) * (elapsed / duration) + start_ambient;
        colour = (target_colour - start_colour) * (elapsed / duration) + start_colour;
        // TODO: The fourth component starts from the ambient colour's, not the object colour's; I think that's a
        // slip in the original.
        colour.w = start_ambient.w + (target_colour.w - start_colour.w) * (elapsed / duration);
    }
    else
    {
        ambient.set(target_ambient);
        colour.set(target_colour);
        lib_object_detach_owner(this);
        release();
    }

    LibLightList* lights = g_light_list;
    float red;
    float green;
    float blue;
    red = ambient.x;
    blue = ambient.z;
    green = ambient.y;

    if (red < 0.0f)
    {
        red = 0.0f;
    }

    if (green < 0.0f)
    {
        green = 0.0f;
    }

    if (blue < 0.0f)
    {
        blue = 0.0f;
    }

    lights->ambient.x = red;
    lights->ambient.y = green;
    lights->ambient.z = blue;
    field->set_colour_modulation(reinterpret_cast<const LibVector4*>(&colour));
}
#pragma pop

/**
 * @brief Initialize the receiver, then pass it to the shared owner.
 * @param object Receiver to initialize and process.
 */
void func_0024B3E0(void* object)
{
    func_4D7EB0(object);
    func_121E80(D_001B6620, object);
}

/**
 * @brief Multiply the first three components of two vectors, keeping the left vector's fourth.
 * @param left Vector to scale.
 * @param right Per-component factors.
 * @return The product.
 */
static inline FieldVec4B multiply_xyz(const FieldVec4B& left, const FieldVec4B& right)
{
    FieldVec4B result(left);
    result.x *= right.x;
    result.y *= right.y;
    result.z *= right.z;
    return result;
}

/**
 * @brief Start tinting the map toward a colour over a duration, from the colours it has now.
 * @param colour Packed red, green and blue, 128 for full; bit 24 instead goes back to the map's own lighting.
 * @param duration Time the tint takes.
 */
void FieldMapTint::start_tint(u32 colour, float duration)
{
    if (colour & 0x1000000)
    {
        target_ambient.set(g_field_context_ref->context->loader->base_light_scale);
        target_colour.set(FieldVec4B(1.0f, 1.0f, 1.0f, 1.0f));
    }
    else
    {
        target_colour.x = (colour & 0xFF) / 128.0f;
        target_colour.y = ((colour >> 8) & 0xFF) / 128.0f;
        target_colour.z = ((colour >> 16) & 0xFF) / 128.0f;
        target_colour.w = 1.0f;
        target_ambient = multiply_xyz(target_colour, g_field_context_ref->context->loader->base_light_scale);
    }

    target_ambient.w = 1.0f;
    this->duration = duration;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00244310", func_0024B5B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00244310", func_0024B730);

void func_0024B9A0(void)
{
    func_4F87D0();
}

void func_0024B9C0(FieldLinkState41* object, FieldLinkTarget44* target)
{
    object->unk41_0 = 1;
    object->target = target;
    object->target->unk44 = object->unk3c;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00244310", func_0024B9F0);

/**
 * @brief Reset the request slots and counts as the scene loader does, then the preload area, start delay and
 *        auxiliary-file settings. Buffer addresses are cleared without freeing their storage.
 */
void FieldContextResourceLoader::reset_requests()
{
    if (requests != 0)
    {
        for (s32 i = 0; i < request_capacity; i++)
        {
            requests[i].reset_request();
        }
    }

    completion_callback = 0;
    keep_buffer = 0;
    request_count = 0;
    current_request = 0;
    preload_area = 0;
    keep_buffer = 1;
    load_auxiliary = 0;
    start_delay = 10;
    auxiliary_policy = 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00244310", func_0024BF80);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00244310", func_0024C080);

/**
 * @brief Script command: wait while one of the current map's animations plays.
 * @param count Argument count (unused).
 * @return Zero while the animation plays, otherwise one.
 */
s32 FieldDisplayScript::wait_for_map_animation(u32 count)
{
    if (static_cast<FieldMapObject*>(g_field_context_ref->context->loader->current_object)->is_animation_playing(*current))
    {
        delay = 1.0f;
        return 0;
    }

    return 1;
}

/**
 * @brief Advance the receiver's word cursor and update the shared keyed flag.
 * @param object Receiver containing the cursor at offset 0x540.
 * @return One after the helper call.
 */
s32 func_0024C130(void* object)
{
    u32** cursor = (u32**)((u8*)object + 0x540);
    u32* current = *cursor;
    *cursor = current + 1;
    u32 key = current[0];
    s32 value = (*cursor)[0];
    void* target = *(void**)((u8*)D_001B64B0->context->unk08 + 0xDC);
    start_map_animation(target, key, value);
    return 1;
}

/**
 * @brief Script command: set or clear a flag of the current map's shapes.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldDisplayScript::set_map_shape_flag(u32 count)
{
    FieldShapedObject* object = static_cast<FieldShapedObject*>(g_field_context_ref->context->loader->current_object);
    s32 id = *current++;
    set_shape_record_flag(object, id, *(const u8*)current);
    return 1;
}

/**
 * @brief Pass the receiver's source halfword to the shared context helper.
 * @param object Receiver with a pointer to the source halfword at offset 0x540.
 * @return One after the helper call.
 */
s32 func_0024C1D0(void* object)
{
    u16 value = **(u16**)((u8*)object + 0x540);
    func_0025A770(D_001B64B0->context->unk08->unkdc, value);
    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00244310", func_0024C210);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00244310", func_0024C6A0);

/**
 * @brief Stop the script's camera shake, if it has one.
 * @param count Argument count (unused).
 * @return One.
 */
s32 FieldDisplayScript::stop_camera_shake(u32 count)
{
    FieldScriptAttachment* shake = find_attached_object(this, 5);

    if (shake)
    {
        lib_object_detach_owner(shake);
        shake->release();
    }

    return 1;
}

/**
 * @brief Start a camera shake from the script's arguments: strength and duration, then optionally the ramp duration
 *        and a raw float speed (zero and one when left out).
 * @param count Number of arguments.
 * @return One.
 */
s32 FieldDisplayScript::shake_camera(u32 count)
{
    float speed = 1.0f;
    float ramp_duration = 0.0f;
    const u32* first = current;
    current = first + 1;
    float strength = (float)*first;
    const u32* second = current;
    current = second + 1;
    float duration = (float)*second;

    if (count > 2)
    {
        const u32* third = current;
        current = third + 1;
        ramp_duration = (float)*third;

        if (count > 3)
        {
            speed = *(const float*)current;
        }
    }

    start_camera_shake(this, strength, duration, ramp_duration, speed);
    return 1;
}

/** Delayed fade timer that the field's force fields mix in after their Lib base. */
struct FieldTimedFade
{
    /** @brief Start with the fade stopped. */
    FieldTimedFade()
    {
        fade.updating = 0;
    }

    u8 unk00[4];
    FieldTimedValueState fade;
};


/** LibCylinderField force field that removes itself once its fade runs out. */
class FieldFadingCylinderField : public LibCylinderField, public FieldTimedFade
{
public:
    /**
     * @brief Release storage through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);

    /**
     * @brief Allocate storage through the Lib heap.
     * @param size Bytes to allocate.
     * @return The storage.
     */
    static void* operator new(u32 size);

    FieldFadingCylinderField()
    {
    }

    /** @brief Destroy the effect and its Lib bases. */
    virtual ~FieldFadingCylinderField();

    /** @brief Update the effect, then fade its minimum push out and remove it when the fade ends. */
    virtual void update();
};


/** @brief Destroy the effect and its Lib bases. */
FieldFadingCylinderField::~FieldFadingCylinderField()
{
}

/** @brief Update the effect, then fade its minimum push out and remove it when the fade ends. */
void FieldFadingCylinderField::update()
{
    LibCylinderField::update();
    float value = min_push;

    if (fade.update(&value))
    {
        g_field_context_ref->context->object_slots->request_object_slot_removal(this);
    }
    else
    {
        min_push = value;
    }
}

/** LibRadialField force field that removes itself once its fade runs out. */
class FieldFadingRadialField : public LibRadialField, public FieldTimedFade
{
public:
    /**
     * @brief Release storage through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);

    /**
     * @brief Allocate storage through the Lib heap.
     * @param size Bytes to allocate.
     * @return The storage.
     */
    static void* operator new(u32 size);

    FieldFadingRadialField()
    {
    }

    /** @brief Destroy the effect and its Lib bases. */
    virtual ~FieldFadingRadialField();

    /** @brief Update the effect, then fade its push out and remove it when the fade ends. */
    virtual void update();
};


/** @brief Destroy the effect and its Lib bases. */
FieldFadingRadialField::~FieldFadingRadialField()
{
}

/** @brief Update the effect, then fade its push out and remove it when the fade ends. */
void FieldFadingRadialField::update()
{
    LibRadialField::update();
    float value = min_push;

    if (fade.update(&value))
    {
        g_field_context_ref->context->object_slots->request_object_slot_removal(this);
    }
    else
    {
        min_push = value;
    }
}

s32 func_0024CBC0(void* object)
{
    return 4;
}

/** LibDirectionalField force field that removes itself once its fade runs out. */
class FieldFadingDirectionalField : public LibDirectionalField, public FieldTimedFade
{
public:
    /**
     * @brief Release storage through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);

    /**
     * @brief Allocate storage through the Lib heap.
     * @param size Bytes to allocate.
     * @return The storage.
     */
    static void* operator new(u32 size);

    FieldFadingDirectionalField()
    {
    }

    /** @brief Destroy the effect and its Lib bases. */
    virtual ~FieldFadingDirectionalField();

    /** @brief Update the effect, then fade its push out and remove it when the fade ends. */
    virtual void update();
};


/** @brief Destroy the effect and its Lib bases. */
FieldFadingDirectionalField::~FieldFadingDirectionalField()
{
}

/** @brief Update the effect, then fade its push out and remove it when the fade ends. */
void FieldFadingDirectionalField::update()
{
    LibDirectionalField::update();
    float value = min_push;

    if (fade.update(&value))
    {
        g_field_context_ref->context->object_slots->request_object_slot_removal(this);
    }
    else
    {
        min_push = value;
    }
}

void func_0024CCC0(void* object)
{
}

/** @brief Release the occluder: drop its renderer occluder, detach it and delete it. */
void FieldOccluder::release()
{
    release_renderer_occluder();
    lib_object_detach_owner(this);
    delete this;
}

/** @brief Destroy the object. */
FieldOccluder::~FieldOccluder()
{
}

FieldClass16F080::~FieldClass16F080()
{
}

void FieldDelayedCapsule::update()
{
    if (elapsed())
    {
        LibCapsuleShape::update();
    }
}

s32 func_0024CEA0(void* object)
{
    return 4;
}

FieldClass16F120::~FieldClass16F120()
{
}

void FieldDelayedRect::update()
{
    if (elapsed())
    {
        LibRectCollider::update();
    }
}

s32 func_0024CFA0(void* object)
{
    return 4;
}

FieldClass16F1B0::~FieldClass16F1B0()
{
}

void FieldDelayedPlane::update()
{
    if (elapsed())
    {
        LibPlaneCollider::update();
    }
}

FieldMapTint::~FieldMapTint()
{
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00244310", func_0024D140);

/**
 * @brief Find an allocation by its one-based instance identifier.
 * @param inventory Resident item inventory.
 * @param identifier One-based instance identifier.
 * @return Allocation, or null when the identifier is out of range.
 */
static inline ItemCreationAllocationRecord* inventory_allocation(LibGameState* inventory, s16 identifier)
{
    u8 valid = identifier > 0 && identifier < 3001;

    if (valid)
    {
        return &reinterpret_cast<ItemCreationAllocationRecord*>(inventory)[identifier - 1];
    }

    return 0;
}

/**
 * @brief Report whether a party member without a stat limit has an equipped item with factor 0xA1 or 0xA2.
 * @return Always 1.
 */
s32 FieldScript::has_factor_item_equipped()
{
    result = 0;
    void* table = resident_get_entry_table(resident_get_system());
    LibCharacterRecord* record = reinterpret_cast<LibCharacterRecord*>(resident_find_entry(table, 2));
    LibCharacterEquipment* equipment = reinterpret_cast<LibCharacterEquipment*>(resident_find_entry(table, 3));

    for (s32 i = 0; i < LIB_CHARACTER_RECORD_COUNT; i++, record++, equipment++)
    {
        if (record->stat_limit_type != 0)
        {
            continue;
        }

        s32 limit = equipment->encoded_slot_limit ^ 0x7E93;

        for (s32 slot = 0; slot < limit; slot++)
        {
            ItemCreationAllocationRecord* item = inventory_allocation(g_game_state, equipment_item_id(equipment, slot));

            if (!item)
            {
                continue;
            }

            u16 code = item->definition_index() + 1;

            if (!code)
            {
                continue;
            }

            for (s32 factor = 0; factor < 8; factor++)
            {
                if (lib_allocation_factor(item, factor) == 0xA2)
                {
                    result = 2;
                    return 1;
                }

                if (lib_allocation_factor(item, factor) == 0xA1)
                {
                    result = 1;
                }
            }
        }
    }

    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00244310", func_0024D9A0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00244310", func_0024DA00);

s32 func_0024DA60(FieldConditionalFlag591* object)
{
    object->unk591_1 = object->unk428 != 0;
    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00244310", reveal_preset_maps__FPv);

s32 func_0024DBD0(void* object)
{
    return 1;
}

/**
 * @brief Store a new difficulty when the settings checksum is valid, and reseal the checksum.
 * @param settings System settings.
 * @param difficulty Difficulty to store.
 */
static inline void set_checked_difficulty(LibSystemSettings* settings, u8 difficulty)
{
    s32 size = (u8*)&settings->checksum - &settings->checksum_start;
    u16 checksum = settings->checksum;

    if (checksum == lib_compute_checksum(settings->key, &settings->checksum_start, size))
    {
        settings->difficulty = difficulty;
        settings->key = resident_next_random_word();
        settings->checksum = lib_compute_checksum(settings->key, &settings->checksum_start, size);
    }
}

/**
 * @brief Change the difficulty for a script, keeping the original in script variable 18 until it's restored.
 * @return Always 1.
 */
s32 FieldScript::change_difficulty()
{
    s32 value = variables[0];
    FieldRuntimeValues* section = (FieldRuntimeValues*)resident_find_entry(resident_get_entry_table(resident_get_system()), 4);
    LibSystemSettings* settings = reinterpret_cast<LibSystemSettings*>(
        resident_find_entry(resident_get_entry_table(resident_get_system()), LIB_ENTRY_SYSTEM_SETTINGS));

    if (value > 0)
    {
        if (section->variables[18] == 0)
        {
            section->variables[18] = checked_difficulty(settings) + 1;
        }

        set_checked_difficulty(settings, value - 1);
    }
    else if (value == 0)
    {
        if (section->variables[18] > 0)
        {
            set_checked_difficulty(settings, section->variables[18] - 1);
            section->variables[18] = 0;
        }
    }
    else
    {
        result = checked_difficulty(settings);
    }

    return 1;
}

/**
 * @brief Give each party slot the character in its variable, or clear it back to the party member, then refresh the
 *        character state.
 * @return Always 1.
 */
s32 FieldScript::assign_party_slots()
{
    u32* slots = variables;
    LibCharacterRecord* records = (LibCharacterRecord*)resident_find_entry(resident_get_entry_table(resident_get_system()), 2);

    for (s32 i = 0; i < 3; i++)
    {
        if (!slots[i])
        {
            remove_from_party(records[i].character_id);
        }
        else
        {
            swap_party_slot(i, slots[i]);
        }
    }

    refresh_field_character_state();
    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00244310", func_0024DE70);

s32 func_0024DED0(const FieldConditionalFlag591* object)
{
    g_fixed_frame_time_flag = (object->unk428 & 1) != 0;
    return 1;
}

s32 func_0024DEF0(void* object)
{
    return 1;
}

s32 func_0024DF00(void* object)
{
    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00244310", func_0024DF10);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00244310", func_0024DFB0);

/**
 * @brief View one row of a FieldFountainEffect's rotation matrix.
 * @param effect Effect holding the matrix.
 * @param row Row index.
 * @return The row.
 */
static inline FieldVec4A& effect_matrix_row(FieldFountainEffect* effect, s32 row)
{
    return matrix_row_vector(*reinterpret_cast<LibMatrix44Value*>(&effect->rotation_row0), row);
}

/**
 * @brief Add a FieldFountainEffect effect placed, rotated and set up from the script's float arguments.
 * @return Always 1.
 */
s32 FieldScript::add_rotated_effect()
{
    FieldFountainEffect* effect = new FieldFountainEffect;

    if (!effect)
    {
        return 1;
    }

    FieldScriptStackWord* args = reinterpret_cast<FieldScriptStackWord*>(variables);
    FieldVec4A position;
    position.x = args[0].number;
    position.y = args[1].number;
    position.z = args[2].number;
    position.w = 1.0f;
    FieldVec4A rotation;
    rotation.x = args[3].number;
    rotation.y = args[4].number;
    rotation.z = args[5].number;
    rotation.w = args[6].number;
    FieldFountainSettings settings;
    settings.emit_interval = args[7].number;
    settings.lifetime = args[8].number;
    settings.fade_delay = args[9].number;
    settings.speed = args[10].number;
    settings.acceleration = args[11].number;
    settings.size = args[12].number;
    settings.growth = args[13].number;
    settings.color = args[14].word;
    settings.fade_time = args[15].number;
    settings.image_kind = args[16].word;
    settings.rise_speed = args[17].number;
    settings.rise_acceleration = args[18].number;
    effect->position = position;
    effect->rotation = rotation;
    vu0_start_microprogram_720_vf5(&effect->rotation);
    effect_matrix_row(effect, 3).x = 0.0f;
    effect_matrix_row(effect, 3).y = 0.0f;
    effect_matrix_row(effect, 3).z = 0.0f;
    effect_matrix_row(effect, 3).w = 1.0f;
    vu0_wait_microprogram();
    vu0_store_rows_vf8_vf10(&effect->rotation_row0);
    effect->settings = settings;
    g_field_context_ref->context->effects->append_node(effect, -1);
    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00244310", func_0024E280);

/**
 * @brief Create a FieldStreamEffect from the script variables and add it to the context's effect list.
 * @return Always 1.
 */
s32 FieldScript::add_stream()
{
    FieldStreamEffect* panel = new FieldStreamEffect;

    if (!panel)
    {
        return 1;
    }

    FieldScriptStackWord* args = reinterpret_cast<FieldScriptStackWord*>(variables);
    float length = args[0].number;
    float radius = args[1].number;
    u32 spawn_interval = args[2].word;
    float speed = args[3].number;
    FieldVec4A position;
    position.x = args[4].number;
    position.y = args[5].number;
    position.z = args[6].number;
    panel->setup_placement(length, radius, spawn_interval, speed, &position, args[7].number, args[8].word);
    g_field_context_ref->context->effects->append_node(panel, -1);
    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00244310", func_0024E440);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00244310", func_0024E510);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00244310", func_0024E5A0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00244310", func_0024E5F0);

/**
 * @brief Restart a grid effect with new timing and size, optionally moving it.
 * @param effect Effect to restart.
 * @param count Word stored at 0x28.
 * @param primitive Primitive value for the linked image model.
 * @param start Value stored at 0x30.
 * @param speed Value stored at 0x3C scaled by 100 / 60.
 * @param size Value stored at 0x44.
 * @param angle Angle in degrees, stored in radians.
 * @param second Value for bit 1 of the flags at 0x68.
 * @param position New position, or null to keep the current one.
 */
static inline void start_list_effect(FieldPrecipitationEffect* effect, s32 count, float primitive, float start, float speed, float size,
                                     float angle, bool second, const FieldVec4A* position)
{
    effect->spawn_count = count;
    effect->primitive_scale = primitive;
    effect->ramp_and_wind.x = start;
    effect->ramp_and_wind.w = (100.0f * speed) / 60.0;
    effect->wind_heading = (2.0f * (3.1415927f * angle)) / 360.0f;
    effect->land_on_ground = second;
    effect->floor_height = size;

    if (position)
    {
        effect->use_fixed_centre = 1;
        effect->fixed_centre = *position;
    }
    else
    {
        effect->use_fixed_centre = 0;
    }

    if (effect->ramp_and_wind.x == 0.0f)
    {
        effect->prewarm_pending = 1;
        effect->prewarm = 1;
    }
}

/**
 * @brief Restart the field's key-0 grid effect from the script's float arguments.
 * @return Zero, with the wait at 0x14 set to 1, when the effect has no grid, otherwise 1.
 */
s32 FieldScript::restart_grid_effect()
{
    FieldPrecipitationEffect* effect =
        static_cast<FieldPrecipitationEffect*>(g_field_context_ref->context->effects->find_object(0, 0));

    if (effect)
    {
        FieldPrecipitationGrid* leaf = static_cast<FieldPrecipitationGrid*>(effect->particle_grid);

        if (!leaf)
        {
            delay = 1.0f;
            return 0;
        }

        FieldScriptStackWord* args = reinterpret_cast<FieldScriptStackWord*>(variables);
        FieldVec4A position(args[5].number, args[6].number, args[7].number, args[8].number);
        const FieldVec4A* target;

        if (variables[4] & 1)
        {
            target = &position;
        }
        else
        {
            target = 0;
        }

        start_list_effect(effect, args[0].number, 0.0f, 1.0f, args[9].number, args[3].number, args[10].number,
                          (variables[4] & 2) != 0, target);
        leaf->default_height = args[3].number;
    }

    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00244310", func_0024E8C0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00244310", run_subcommand__18FieldDisplayScriptFUi);

/** @brief Destroy the thread. */
LibMovieThread::~LibMovieThread()
{
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00244310", func_0024EC40);

/**
 * @brief Test a point against the current field object's collision entries.
 * @param point Point to test.
 * @param height Receives the ground height.
 * @param depth Receives the push depth.
 * @return One when the first entry that reports ground has it below the point, otherwise zero.
 */
s32 FieldMapGroundTest::test(const FieldVec4A* point, float* height, float* depth)
{
    FieldMapObject* owner = static_cast<FieldMapObject*>(g_field_context_ref->context->loader->current_object);

    if (owner == 0)
    {
        return 0;
    }

    s32 i;
    FieldHeightEntry* entry = owner->height_entries;

    if (entry == 0)
    {
        return 0;
    }

    s32 count = owner->height_entry_count;

    for (i = 0; i < count; i++, entry++)
    {
        float ground;

        if (entry->query_height(point, &ground, 50))
        {
            if (ground < point->y)
            {
                *height = ground;
                *depth = 0.5f;
                return 1;
            }

            return 0;
        }
    }

    return 0;
}

/**
 * @brief Delete the loader's worker thread.
 */
void FieldLoader::delete_worker_thread()
{
    delete thread;
    thread = 0;
}

/**
 * @brief Return the field object that owns the screen effects.
 * @return Field display object.
 */
static inline FieldDisplayScript* field_display()
{
    return g_field_context_ref->context->script;
}

/**
 * @brief Wait out the countdown, then step the current object's animation through its first 128 frames, updating its
 * kind-10 entry models, while the frame time allows; once every loader is idle, fade in, restore the hold flag and
 * release the object.
 */
void FieldLoaderStart::update()
{
    g_field_context_ref->context->script->delay = 1.0f;
    delay -= g_frame_ticks;

    if (delay > 0.0f)
    {
        return;
    }

    if (!warmup_done)
    {
        FieldObject* current;

        if (g_field_context_ref->context->loader)
        {
            current = g_field_context_ref->context->loader->current_object;
        }
        else
        {
            current = 0;
        }

        if (!current)
        {
            warmup_done = 1;
            return;
        }

        LibScene* scene = static_cast<LibScene*>(current->scene);
        LibAnimation* animation = static_cast<FieldMapObject*>(current)->animations->animation;

        if (scene && animation)
        {
            s32 count = scene->header->count;

            for (s32 i = 0; i < count; i++)
            {
                LibManagedEntry* entry = &scene->entries[i];

                if (!entry->unk00 && entry->metadata->kind == 10)
                {
                    LibImageModel* image = static_cast<FieldSceneImageEntry*>(entry->handle)->image;

                    if (image)
                    {
                        image->update_transform_matrix();
                    }
                }
            }

            for (s32 frame = warmup_frame; frame < 128; frame++)
            {
                lib_animation_apply(animation, frame, 2);

                if (frame % 4 == 0)
                {
                    lib_renderer_update_lights(static_cast<LibRenderer*>(g_renderer));
                }

                for (s32 j = 0; j < count; j++)
                {
                    LibManagedEntry* entry = &scene->entries[j];

                    if (!entry->unk00 && entry->metadata->kind == 10)
                    {
                        FieldSceneImageEntry* model = static_cast<FieldSceneImageEntry*>(entry->handle);

                        if (model)
                        {
                            LibImageModel* image = model->image;

                            if (image && (image->draw_flags & 0x10) && frame >= 60)
                            {
                                image->set_phase_period(2);
                            }
                            else
                            {
                                model->update();

                                if (image)
                                {
                                    image->update();
                                }
                            }
                        }
                    }
                }

                if ((s32)(TIMER0_COUNT / (s8)(resident_get_system()->progressive ? 2 : 1)) > 240)
                {
                    warmup_frame = frame;
                    return;
                }
            }
        }

        warmup_done = 1;
    }

    FieldResourceLoaderList* owner = g_field_context_ref->context->loader_list;

    FieldResourceLoadTask* task = reinterpret_cast<FieldResourceLoadTask*>(&owner->sentinel);

    for (;;)
    {
        task = static_cast<FieldResourceLoadTask*>(task->next);

        if (static_cast<void*>(&owner->sentinel) == task)
        {
            break;
        }

        if (task->get_load_kind() == FIELD_LOAD_KIND_SCRIPT)
        {
            return;
        }
    }

    if (fade_in)
    {
        start_screen_transition(field_display(), 0, 0x80000000, 0, 0, 0, 0, 30.0f, 0.0f, 0.0f);
    }

    g_field_context_ref->context->script->event_active = saved_event_active;
    g_field_context_ref->context->loader->map_ready = 1;

    ResidentContext* context = g_field_context_ref->context;

    if (context->wait_skip_count < 10)
    {
        context->wait_skip_count = 10;
    }

    lib_object_detach_owner(this);
    release();
}

void func_0024F480(void* object)
{
    if (object != 0)
    {
        ((FieldUnaryCallback*)object)->callback(1);
    }
}

FieldLoaderStart::~FieldLoaderStart()
{
}

#pragma push
#pragma inline_depth(5)
#pragma auto_inline on
/** @brief Start the countdown and save then set the context's hold flag. */
FieldLoaderStart::FieldLoaderStart()
{
    delay = 2.0f;
    warmup_frame = 0;
    saved_event_active = g_field_context_ref->context->script->event_active != 0;
    g_field_context_ref->context->script->event_active = 1;
    g_field_context_ref->context->script->delay = 1.0f;
    warmup_done = 0;
    fade_in = 0;
}
#pragma pop

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00244310", func_0024F630);

/** Partial receiver containing an optional object pointer at offset 0xE0. */
struct FieldPointerAtE0
{
    u8 pad00[0xE0];
    void* unkE0;
};

/**
 * @brief Return the helper result for the optional pointer at offset 0xE0.
 * @param object Receiver containing the optional pointer.
 * @return Zero when the pointer is null, otherwise the helper result.
 */
s32 func_0024F760(void* object)
{
    FieldPointerAtE0* state = (FieldPointerAtE0*)object;

    if (state->unkE0 == 0)
    {
        return 0;
    }

    return func_0025C620(state->unkE0);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00244310", func_0024F790);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00244310", func_0024F890);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00244310", func_0024F990);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00244310", func_0024FA90);

/**
 * @brief Initialize the receiver, then pass it to the shared owner.
 * @param object Receiver to initialize and process.
 */
void func_0024FB90(void* object)
{
    func_4D7EB0(object);
    func_121E80(D_001B6620, object);
}

/**
 * @brief Set the map's light scale, or start moving it to a target over a duration.
 * @param loader Field loader holding the light scale.
 * @param duration Time to reach the target; zero sets it at once.
 * @param target Light scale to reach.
 */
void move_light_scale(FieldLoader* loader, float duration, const FieldVec4B* target)
{
    if (duration == 0.0f)
    {
        loader->light_scale.set(*target);
        return;
    }

    loader->light_scale_time = duration;
    loader->light_scale_rate = (*target - loader->light_scale) * (1.0f / duration);
    loader->light_scale_target.set(*target);
}

/**
 * @brief Show or hide the current field object's scene, and clear or set flag 0 on its kind-10 entries.
 * @param visible Nonzero shows the scene and clears the flag.
 */
void FieldLoader::set_scene_visible(s32 visible)
{
    FieldObject* current = current_object;

    if (current == 0)
    {
        return;
    }

    lib_scene_set_hidden(static_cast<LibEntryManager*>(current->scene), !visible);
    LibScene* scene = static_cast<LibScene*>(current->scene);
    s32 count = scene->header->count;

    for (s32 i = 0; i < count; i++)
    {
        if (scene->entries[i].metadata->kind == 10)
        {
            LibImageModel* image = static_cast<FieldSceneImageEntry*>(scene->entries[i].handle)->image;

            if (!visible)
            {
                image->draw_flags |= 1;
            }
            else
            {
                image->draw_flags &= ~1;
            }
        }
    }
}

/**
 * @brief Handle a completed request and set state bit 2 at offset 0x60.
 * @param request Completed request.
 */
void FieldLoader::on_notify(void* request)
{
    start_scene(static_cast<FieldContextResourceLoader*>(request), 0, 0, 0.0f);
    request_complete = true;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00244310", func_0024FDA0);

static const float PRELOAD_PAUSE_TICKS = 30.0f;

/**
 * @brief Keep the context loader that already loads a resource with a policy, asking every other context loader to
 * stop, or start a new one.
 * @param resource_index Resource the context loader must load.
 * @param policy Auxiliary policy the context loader must use.
 * @return The kept or new context loader.
 */
FieldContextResourceLoader* FieldLoader::acquire_context_loader(s32 resource_index, u8 policy)
{
    FieldContextResourceLoader* found = 0;
    FieldResourceLoaderList* owner = g_field_context_ref->context->loader_list;
    FieldResourceLoadTask* task;
    FieldResourceLoadTask* next;

    for (next = reinterpret_cast<FieldResourceLoadTask*>(owner->sentinel.next);;)
    {
        task = next;

        if (!next || static_cast<void*>(&owner->sentinel) == next)
        {
            break;
        }

        next = static_cast<FieldResourceLoadTask*>(next->next);

        if (task->get_load_kind() == FIELD_LOAD_KIND_CONTEXT)
        {
            FieldContextResourceLoader* context_loader = static_cast<FieldContextResourceLoader*>(task);

            if (resource_index == context_loader->resource_index && policy == context_loader->auxiliary_policy)
            {
                found = context_loader;
            }
            else
            {
                task->request_removal();
            }
        }
    }

    if (!found)
    {
        found = static_cast<FieldContextResourceLoader*>(start_field_transition(this, resource_index, 0, policy));
    }
    else
    {
        preload_paused = 1;
        preload_pause_time = PRELOAD_PAUSE_TICKS;
    }

    return found;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00244310", func_0024FFE0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00244310", func_002501B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00244310", func_002503C0);

/**
 * @brief Find a named camera entry in the current field object's scene.
 * @param loader Loader holding the current field object.
 * @param name Entry name.
 * @return The entry, or null when there is no current object or scene.
 */
void* func_00250440(FieldLoader* loader, const char* name)
{
    FieldObject* current = loader->current_object;

    if (current != 0 && current->scene != 0)
    {
        return lib_find_camera_entry(static_cast<LibEntryManager*>(current->scene), name);
    }

    return 0;
}

/**
 * @brief Return the lowest ground height the current field object reports under a point.
 * @param position Point to test.
 * @return The lowest height, the point's own height when none is reported, or zero without a current object.
 */
float FieldLoader::lowest_ground_height(const FieldVec4A* position)
{
    if (current_object == 0)
    {
        return 0.0f;
    }

    float heights[8];
    FieldVec4A point = *position;
    s32 count = static_cast<FieldMapObject*>(current_object)->collect_heights(&point, heights, 0, 0);
    float lowest = NO_HEIGHT;

    for (s32 i = 0; i < count; i++)
    {
        lowest = ee_min(lowest, heights[i]);
    }

    if (lowest != NO_HEIGHT)
    {
        return lowest;
    }

    return point.y;
}

/**
 * @brief Return the absolute value of a float.
 * @param value Operand.
 * @return Absolute value.
 */
static inline float abs_float(float value)
{
    return __s_abs(value);
}


/**
 * @brief Return the ground height nearest a point's height, falling back to the lowest one.
 * @param position Point to test.
 * @return The nearest height, the point's own height when none is reported, or zero without a current object.
 */
float FieldLoader::nearest_ground_height(const FieldVec4A* position)
{
    if (current_object == 0)
    {
        return 0.0f;
    }

    float heights[8];
    FieldVec4A point = *position;
    s32 count = static_cast<FieldMapObject*>(current_object)->collect_heights(&point, heights, 0, 1);
    float nearest = NO_HEIGHT;
    float best = nearest;

    for (s32 i = 0; i < count; i++)
    {
        float distance = abs_float(point.y - heights[i]);

        if (distance < best)
        {
            best = distance;
            nearest = heights[i];
        }
    }

    if (nearest != NO_HEIGHT)
    {
        return nearest;
    }

    float lowest = NO_HEIGHT;

    for (s32 i = 0; i < count; i++)
    {
        lowest = ee_min(lowest, heights[i]);
    }

    if (lowest != NO_HEIGHT)
    {
        return lowest;
    }

    return point.y;
}

/**
 * @brief Find the lowest ground height under a point within one frame's step of the point's height.
 * @param position Point to test.
 * @param height Receives the height when one is found.
 * @return Nonzero when a height was found.
 */
bool FieldLoader::ground_height_within_step(const FieldVec4A* position, float* height)
{
    float heights[8];
    bool found;
    s32 count;
    s32 i;
    float lowest;

    if (current_object == 0)
    {
        return false;
    }

    found = false;
    count = static_cast<FieldMapObject*>(current_object)->collect_heights(position, heights, 50, 0);

    if (count != 0)
    {
        lowest = NO_HEIGHT;

        for (i = 0; i < count; i++)
        {
            if (ee_abs(position->y - heights[i]) < 50.0f * field_frame_ticks())
            {
                lowest = ee_min(lowest, heights[i]);
            }
        }

        if (lowest != NO_HEIGHT)
        {
            *height = lowest;
            found = true;
        }
    }

    return found;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00244310", func_00250780);

/**
 * @brief Decode a program block into an overlay slot and initialize it.
 * @param owner Unused.
 * @param source Packed program block.
 * @param index Program number; its overlay slot is three further on.
 */
static inline void load_program(void* owner, ResidentResourceHeader* source, s32 index)
{
    void* destination;
    s32 slot = index + 3;

    destination = g_overlay_slots[slot];

    if (destination)
    {
        resident_decode_resource_block(g_resident_resource_decoder, source, destination, 0);
        FlushCache(0);
        resident_system_init_overlay(resident_get_system(), destination, slot, source->decoded_size);
    }
}

/**
 * @brief Decode a resource into the overlay slot three past the given index and initialize it there.
 * @param owner Unused.
 * @param source Encoded resource.
 * @param index Overlay index; the slot used is index + 3.
 */
void load_program_overlay(void* owner, ResidentResourceHeader* source, s32 index)
{
    load_program(owner, source, index);
}

/**
 * @brief Add every listed 'MAA' resource to the current map object's animations, under its key.
 */
void FieldLoader::register_aam_resources()
{
    FieldArchiveList* list = g_field_context_ref->context->archives;
    LibListSentinel* node = &list->sentinel;

    for (;;)
    {
        node = node->next;

        if (&list->sentinel == node)
        {
            break;
        }

        FieldArchiveLoader* entry = reinterpret_cast<FieldArchiveLoader*>(node);

        if (entry->kind == 'MAA')
        {
            static_cast<FieldMapObject*>(current_object)->add_animation(reinterpret_cast<void*>(RESIDENT_ALIGN_RESOURCE(entry->allocation)), entry->resource_key);
        }
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00244310", func_00250C20);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00244310", func_00251480);

/**
 * @brief Read the loader's buffers through its record handler, then free the buffer table.
 * @param record Request whose buffer is read.
 * @param unused Second argument for install_archive_blocks.
 * @param flag Flag argument for install_archive_blocks.
 */
void FieldLoader::read_buffers(FieldSceneResourceRequest* record, u32 unused, u8 flag)
{
    read_record_buffers(record, 0, 1);
    install_archive_blocks((void*)record->buffer_address(), unused, flag, 0);
    delete[] buffers;
    buffers = 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00244310", func_00252710);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00244310", func_00252960);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00244310", func_00253F90);
