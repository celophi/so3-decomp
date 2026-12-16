#include "include_asm.h"
#include "overlays/1067-00/script_command_tables.h"
#include "overlays/1067-00/battle_resource_preloader.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/1067-00/credits.h"
#include "overlays/1067-00/glow_effects.h"
#include "overlays/1067-00/fountain_effect.h"
#include "overlays/1067-00/menu_windows.h"
#include "overlays/1067-00/resource_buffer_loader.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/1067-00/script_party_commands.h"
#include "overlays/1067-00/sprite_grid_effect.h"
#include "overlays/1067-00/status_camera.h"
#include "main/resident_data.h"
#include "overlays/lib/renderer.h"
#include "overlays/lib/character.h"
#include "overlays/lib/character_record.h"
#include "main/entry_table.h"
#include "main/system.h"
#include "main/utility.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/lib/item_allocation.h"

typedef struct FieldFlagState271B0
{
    u8 unk00[0x14];
    float unk14;
    u8 unk18[0x410];
    s32 unk428;
    u8 unk42c[0x171];
    u8 unk59d_0 : 1;
    u8 unk59d_1 : 1;
    u8 unk59d_2_7 : 6;
} FieldFlagState271B0;

/** Script state holding the active party's character ids. */
typedef struct FieldPartyState276F0
{
    u8 unk00[0x424];
    s32 count;
    s32 ids[3];
} FieldPartyState276F0;

/** Table record naming a run of bit flags. */
struct FieldFlagRun
{
    u32 unk00;
    u32 unk04;
    s32 first;
    s32 count;
    u32 unk10;
};

/** A script command handler, called with the command's argument count. */
typedef s32 (FieldClass1516A0::*FieldScriptCommand)(u32 count);

// TODO: The game assigns member-function constants here; ours are read back from the data they compiled to.
struct FieldScriptCommandConstant
{
    FieldScriptCommand command;
} __attribute__((aligned(16)));

extern "C" FieldScriptCommand g_field_script_commands[33];
extern "C" const FieldScriptCommandConstant D_30DCF0[33];
extern "C" ResidentObject1B64F8* D_001B64F8;
extern "C" FieldFlagRun D_307294;
extern "C" FieldFlagRun D_308C48;

/** @brief Fill the field script command table. */
void func_002764D0(FieldClass1516A0* script)
{
    g_field_script_commands[0] = D_30DCF0[0].command;
    g_field_script_commands[1] = D_30DCF0[1].command;
    g_field_script_commands[2] = D_30DCF0[2].command;
    g_field_script_commands[3] = D_30DCF0[3].command;
    g_field_script_commands[4] = D_30DCF0[4].command;
    g_field_script_commands[5] = D_30DCF0[5].command;
    g_field_script_commands[6] = D_30DCF0[6].command;
    g_field_script_commands[7] = D_30DCF0[7].command;
    g_field_script_commands[8] = D_30DCF0[8].command;
    g_field_script_commands[9] = D_30DCF0[9].command;
    g_field_script_commands[10] = D_30DCF0[10].command;
    g_field_script_commands[11] = D_30DCF0[11].command;
    g_field_script_commands[12] = D_30DCF0[12].command;
    g_field_script_commands[13] = D_30DCF0[13].command;
    g_field_script_commands[14] = D_30DCF0[14].command;
    g_field_script_commands[15] = D_30DCF0[15].command;
    g_field_script_commands[16] = D_30DCF0[16].command;
    g_field_script_commands[17] = D_30DCF0[17].command;
    g_field_script_commands[18] = D_30DCF0[18].command;
    g_field_script_commands[19] = D_30DCF0[19].command;
    g_field_script_commands[20] = D_30DCF0[20].command;
    g_field_script_commands[21] = D_30DCF0[21].command;
    g_field_script_commands[22] = D_30DCF0[22].command;
    g_field_script_commands[23] = D_30DCF0[23].command;
    g_field_script_commands[24] = D_30DCF0[24].command;
    g_field_script_commands[25] = D_30DCF0[25].command;
    g_field_script_commands[26] = D_30DCF0[26].command;
    g_field_script_commands[27] = D_30DCF0[27].command;
    g_field_script_commands[28] = D_30DCF0[28].command;
    g_field_script_commands[29] = D_30DCF0[29].command;
    g_field_script_commands[30] = D_30DCF0[30].command;
    g_field_script_commands[31] = D_30DCF0[31].command;
    g_field_script_commands[32] = D_30DCF0[32].command;
}

s32 func_00276BE0(FieldFlagState271B0* object)
{
    object->unk428 = g_field_context_ref->context->unkdc;
    return 1;
}

/**
 * @brief Read a sealed record's halfword when the record passes its checksum.
 * @param record Sealed record.
 * @return Decoded halfword, or zero when the checksum fails.
 */
static inline u16 sealed_record_halfword(LibSealedRecord* record)
{
    if (record->checksum != lib_compute_checksum(record->key * LIB_RECORD_CHECKSUM_KEY_FACTOR, record, (u8*)&record->checksum - (u8*)record))
    {
        return 0;
    }

    return record->unk02 ^ LIB_RECORD_XOR_HALFWORD;
}

/**
 * @brief Copy the low ten bits of the settings' sealed halfword into the first ten script variables.
 * @param object Script state receiving the bits.
 * @return Always 1.
 */
extern "C" s32 func_00276C00(FieldScriptObject151D40* object)
{
    u16 bits = sealed_record_halfword(&reinterpret_cast<LibSystemSettings*>(
        resident_find_entry(resident_get_entry_table(resident_get_system()), LIB_ENTRY_SYSTEM_SETTINGS))->sealed_record);

    for (s32 i = 0; i < 10; i++)
    {
        if (bits & (1 << i))
        {
            object->unk428[i] = 1;
        }
        else
        {
            object->unk428[i] = 0;
        }
    }

    return 1;
}

/**
 * @brief Store the first ten script variables as bits of the settings' sealed halfword and reseal the record, when it
 *        passes its checksum.
 * @param object Script state holding the variables.
 * @return Always 1.
 */
extern "C" s32 func_00276CE0(FieldScriptObject151D40* object)
{
    u16 bits = 0;

    for (s32 i = 0; i < 10; i++)
    {
        if (object->unk428[i])
        {
            bits |= 1 << i;
        }
    }

    LibSealedRecord* record = &reinterpret_cast<LibSystemSettings*>(
        resident_find_entry(resident_get_entry_table(resident_get_system()), LIB_ENTRY_SYSTEM_SETTINGS))->sealed_record;

    if (record->checksum == lib_compute_checksum(record->key * LIB_RECORD_CHECKSUM_KEY_FACTOR, record, (u8*)&record->checksum - (u8*)record))
    {
        record->unk02 = bits ^ LIB_RECORD_XOR_HALFWORD;
        record->key = resident_next_random_word();
        record->checksum = lib_compute_checksum(record->key * LIB_RECORD_CHECKSUM_KEY_FACTOR, record, (u8*)&record->checksum - (u8*)record);
    }

    return 1;
}

s32 func_00276DF0(void* object)
{
    g_field_context_ref->context->unk44->unk52_0 = 1;
    return 1;
}

/**
 * @brief Create a FieldClass15BBB0 in the renderer's list and reset the script's scale.
 * @param object Script state.
 * @return Always 1.
 */
s32 func_00276E20(FieldFlagState271B0* object)
{
    static_cast<LibRenderer*>(g_renderer)->append_node(new (0) FieldClass15BBB0, -1);
    object->unk14 = 1.0f;
    return 1;
}

/**
 * @brief Find an allocation by its one-based instance identifier.
 * @param inventory Resident item inventory.
 * @param identifier One-based instance identifier.
 * @return Allocation, or null when the identifier is out of range.
 */
static inline ItemCreationAllocationRecord* inventory_allocation(ResidentObject1B64F8* inventory, s16 identifier)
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
 * @param object Script state; the word at 0x424 receives 2 for factor 0xA2, 1 for factor 0xA1, otherwise 0.
 * @return Always 1.
 */
extern "C" s32 func_00276E90(FieldScriptObject151D40* object)
{
    object->unk424 = 0;
    void* table = resident_get_entry_table(resident_get_system());
    LibCharacterRecord* record = reinterpret_cast<LibCharacterRecord*>(resident_find_entry(table, 2));
    LibCharacterEquipment* equipment = reinterpret_cast<LibCharacterEquipment*>(resident_find_entry(table, 3));

    for (s32 i = 0; i < 8; i++, record++, equipment++)
    {
        if (record->stat_limit_type != 0)
        {
            continue;
        }

        s32 limit = equipment->encoded_slot_limit ^ 0x7E93;

        for (s32 slot = 0; slot < limit; slot++)
        {
            ItemCreationAllocationRecord* item = inventory_allocation(D_001B64F8, equipment_item_id(equipment, slot));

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
                if (func_0040D930(item, factor) == 0xA2)
                {
                    object->unk424 = 2;
                    return 1;
                }

                if (func_0040D930(item, factor) == 0xA1)
                {
                    object->unk424 = 1;
                }
            }
        }
    }

    return 1;
}

/**
 * @brief Create a FieldClass15BA30 and add it to the update list.
 * @param object Script state; unused.
 * @return Always 1.
 */
s32 func_00277110(void* object)
{
    g_update_list->append_node(new (0) FieldClass15BA30, -1);
    return 1;
}

/**
 * @brief Create a FieldClass15BA10 and add it to the update list.
 * @param object Script state; unused.
 * @return Always 1.
 */
s32 func_00277160(void* object)
{
    g_update_list->append_node(new (0) FieldClass15BA10, -1);
    return 1;
}

s32 func_002771B0(FieldFlagState271B0* object)
{
    object->unk59d_1 = object->unk428 != 0;
    return 1;
}

/**
 * @brief Set every bit flag in the two preset ranges.
 * @param object Script state; unused.
 * @return Always 1.
 */
s32 func_002771E0(void* object)
{
    FieldNameSection* section = (FieldNameSection*)resident_find_entry(resident_get_entry_table(resident_get_system()), 4);

    s32 i = D_307294.first;
    s32 end = i + D_307294.count;

    for (; i < end; i++)
    {
        if (i < 0x60000)
        {
            section->bit_flags[i / 8] |= static_cast<u8>(1 << (i % 8));
        }
    }

    i = D_308C48.first;
    end = i + D_308C48.count;

    for (; i < end; i++)
    {
        if (i < 0x60000)
        {
            section->bit_flags[i / 8] |= static_cast<u8>(1 << (i % 8));
        }
    }

    return 1;
}

s32 func_00277320(void* object)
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
 * @param object Script state; a positive first word selects that difficulty plus one, zero restores the saved one
 *               and a negative one reads the difficulty into the word at 0x424.
 * @return Always 1.
 */
extern "C" s32 func_00277330(FieldScriptObject151D40* object)
{
    s32 value = object->unk428[0];
    FieldNameSection* section = (FieldNameSection*)resident_find_entry(resident_get_entry_table(resident_get_system()), 4);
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
        object->unk424 = checked_difficulty(settings);
    }

    return 1;
}

/**
 * @brief Give each party slot the character in its variable, or clear it back to the party member, then refresh the
 *        character state.
 * @param object Script state holding the three slot variables.
 * @return Always 1.
 */
extern "C" s32 func_00277500(FieldScriptObject151D40* object)
{
    u32* slots = object->unk428;
    LibCharacterRecord* records = (LibCharacterRecord*)resident_find_entry(resident_get_entry_table(resident_get_system()), 2);

    for (s32 i = 0; i < 3; i++)
    {
        if (!slots[i])
        {
            func_0021C140(object, records[i].character_id);
        }
        else
        {
            func_0021B9F0(object, i, slots[i]);
        }
    }

    reinterpret_cast<FieldClass151D40*>(object)->refresh_field_character_state();
    return 1;
}

/**
 * @brief Create a FieldClass15B1D0 and add it to the update list.
 * @param object Script state; unused.
 * @return Always 1.
 */
s32 func_002775C0(void* object)
{
    g_update_list->append_node(new (0) FieldClass15B1D0, -1);
    return 1;
}

s32 func_00277610(FieldFlagState271B0* object)
{
    g_fixed_frame_step = (object->unk428 & 1) != 0;
    return 1;
}

s32 func_00277630(void* object)
{
    return 1;
}

s32 func_00277640(void* object)
{
    return 1;
}

/** Script state whose first six variables are floats. */
struct FieldFloatVariables277650
{
    u8 unk00[0x428];
    float values[6];
};

/**
 * @brief Create a FieldClass156E60 at the position in the first three variables, facing the next three, and add it
 *        to the update list.
 * @param object Script state.
 * @return Always 1.
 */
extern "C" s32 func_00277650(FieldFloatVariables277650* object)
{
    FieldVec4A position;
    position.x = object->values[0];
    position.y = object->values[1];
    position.z = object->values[2];
    position.w = 1.0f;
    FieldVec4A direction;
    direction.x = object->values[3];
    direction.y = object->values[4];
    direction.z = object->values[5];
    direction.w = 1.0f;
    FieldClass156E60* effect = new (0) FieldClass156E60;
    effect->unk30 = direction;
    effect->unk20 = position;
    g_update_list->append_node(effect, -1);
    return 1;
}

/**
 * @brief Collect the ids of the party's present characters.
 * @param object Script state receiving the ids and their count.
 * @return Always 1.
 */
s32 func_002776F0(FieldPartyState276F0* object)
{
    LibCharacterRecord* records = (LibCharacterRecord*)resident_find_entry(resident_get_entry_table(resident_get_system()), 2);
    s32 count;

    object->ids[0] = -1;
    object->ids[1] = -1;
    object->ids[2] = -1;
    count = 0;

    for (s32 i = 0; i < 3; i++)
    {
        if (records[i].stat_limit_type == 0 && records[i].character_id != 0)
        {
            object->ids[count] = records[i].character_id;
            count++;
        }
    }

    object->count = count;
    return 1;
}

/**
 * @brief View one row of a FieldClass15A570's rotation matrix.
 * @param effect Effect holding the matrix.
 * @param row Row index.
 * @return The row.
 */
static inline FieldVec4A& effect_matrix_row(FieldClass15A570* effect, s32 row)
{
    return matrix_row_vector(*reinterpret_cast<LibMatrix44Value*>(&effect->unk30), row);
}

/**
 * @brief Add a FieldClass15A570 effect placed, rotated and set up from the script's float arguments.
 * @param object Script state holding the arguments.
 * @return Always 1.
 */
extern "C" s32 func_00277790(FieldScriptObject151D40* object)
{
    FieldClass15A570* effect = new FieldClass15A570;

    if (!effect)
    {
        return 1;
    }

    FieldScriptStackWord* args = reinterpret_cast<FieldScriptStackWord*>(object->unk428);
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
    FieldEffectSettings15A570 settings;
    settings.unk00 = args[7].number;
    settings.unk04 = args[8].number;
    settings.unk08 = args[9].number;
    settings.unk10 = args[10].number;
    settings.unk14 = args[11].number;
    settings.unk18 = args[12].number;
    settings.unk1c = args[13].number;
    settings.unk28 = args[14].word;
    settings.unk0c = args[15].number;
    settings.unk2c = args[16].word;
    settings.unk20 = args[17].number;
    settings.unk24 = args[18].number;
    effect->position = position;
    effect->rotation = rotation;
    vu0_start_microprogram_720_vf5(&effect->rotation);
    effect_matrix_row(effect, 3).x = 0.0f;
    effect_matrix_row(effect, 3).y = 0.0f;
    effect_matrix_row(effect, 3).z = 0.0f;
    effect_matrix_row(effect, 3).w = 1.0f;
    vu0_wait_microprogram();
    vu0_store_rows_vf8_vf10(&effect->unk30);
    effect->settings = settings;
    static_cast<FieldClass154E90*>(g_field_context_ref->context->unk54)->append_node(effect, -1);
    return 1;
}

extern "C" void* func_0020F520(void*);

/**
 * @brief Set the selected actor's bit 3 at 0x4A5 from the first variable and set bit 4.
 * @param object Script state.
 * @return One, or zero with the wait value set when the actor has no model.
 */
s32 func_002779C0(FieldFlagState271B0* object)
{
    FieldClass152F00* actor = static_cast<FieldClass152F00*>(func_0020F520(object));

    if (!actor->unk7c)
    {
        object->unk14 = 1.0f;
        return 0;
    }

    actor->unk4a5_3 = object->unk428 != 0;
    actor->unk4a5_4 = 1;
    return 1;
}

/** Script state holding a panel's placement, count, position, angle and colour in its variables. */
struct FieldPanelVariables277A40
{
    u8 unk00[0x428];
    float x;
    float y;
    u32 count;
    float z;
    float position[3];
    float angle;
    u32 color;
};

/**
 * @brief Create a FieldClass15A1E0 from the script variables and add it to the context's list at 0x54.
 * @param object Script state.
 * @return Always 1.
 */
extern "C" s32 func_00277A40(FieldPanelVariables277A40* object)
{
    FieldClass15A1E0* panel = new FieldClass15A1E0;

    if (!panel)
    {
        return 1;
    }

    float x = object->x;
    float y = object->y;
    u32 count = object->count;
    float z = object->z;
    FieldVec4A position;
    position.x = object->position[0];
    position.y = object->position[1];
    position.z = object->position[2];
    func_002C1190(panel, x, y, count, z, &position, object->angle, object->color);
    static_cast<FieldClass154E90*>(g_field_context_ref->context->unk54)->append_node(panel, -1);
    return 1;
}

/**
 * @brief Create a FieldClass159E10 and add it to the context's object list.
 * @param object Script state; unused.
 * @return Always 1.
 */
extern "C" s32 func_00277B40(void* object)
{
    FieldClass159E10* controller = new FieldClass159E10;

    if (!controller)
    {
        return 1;
    }

    g_field_context_ref->context->unk4c->append_node(controller, -1);
    return 1;
}

s32 func_00277CA0(void* object)
{
    return 1;
}

/**
 * @brief Create a FieldClass155610 and add it to the context's object list.
 * @param object Script state; unused.
 * @return Always 1.
 */
s32 func_00277CB0(void* object)
{
    g_field_context_ref->context->unk4c->append_node(new FieldClass155610, -1);
    return 1;
}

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
static inline void start_list_effect(FieldClass1552A0* effect, s32 count, float primitive, float start, float speed, float size,
                                     float angle, bool second, const FieldVec4A* position)
{
    effect->unk28 = count;
    effect->unk2c = primitive;
    effect->unk30.x = start;
    effect->unk30.w = (100.0f * speed) / 60.0;
    effect->unk40 = (2.0f * (3.1415927f * angle)) / 360.0f;
    effect->unk68_1 = second;
    effect->unk44 = size;

    if (position)
    {
        effect->unk68_0 = 1;
        effect->unk50 = *position;
    }
    else
    {
        effect->unk68_0 = 0;
    }

    if (effect->unk30.x == 0.0f)
    {
        effect->unk20_0 = 1;
        effect->unk20_1 = 1;
    }
}

/**
 * @brief Restart the field's key-0 grid effect from the script's float arguments.
 * @param object Script state; argument 4 holds flags selecting the position (bit 0) and the second flag (bit 1).
 * @return Zero, with the wait at 0x14 set to 1, when the effect has no grid, otherwise 1.
 */
extern "C" s32 func_00277D10(FieldScriptObject151D40* object)
{
    FieldClass1552A0* effect =
        static_cast<FieldClass1552A0*>(static_cast<FieldClass154E90*>(g_field_context_ref->context->unk54)->find_object(0, 0));

    if (effect)
    {
        FieldClass154F30* leaf = static_cast<FieldClass154F30*>(effect->unk1c);

        if (!leaf)
        {
            object->unk14 = 1.0f;
            return 0;
        }

        FieldScriptStackWord* args = reinterpret_cast<FieldScriptStackWord*>(object->unk428);
        FieldVec4A position(args[5].number, args[6].number, args[7].number, args[8].number);
        const FieldVec4A* target;

        if (object->unk428[4] & 1)
        {
            target = &position;
        }
        else
        {
            target = 0;
        }

        start_list_effect(effect, args[0].number, 0.0f, 1.0f, args[9].number, args[3].number, args[10].number,
                          (object->unk428[4] & 2) != 0, target);
        leaf->unk38 = args[3].number;
    }

    return 1;
}

/**
 * @brief Add four grid effects per count in the script's first argument, each starting 30 frames after the last.
 * @param object Script state; argument 4 holds flags selecting the position (bit 0) and the second flag (bit 1).
 * @return Always 1.
 */
extern "C" s32 func_00277F30(FieldScriptObject151D40* object)
{
    FieldScriptStackWord* args = reinterpret_cast<FieldScriptStackWord*>(object->unk428);
    s32 total = static_cast<s32>(args[0].number) * 4;

    for (s32 i = 0; i < total; i++)
    {
        FieldClass1552A0* effect = new FieldClass1552A0;

        if (!effect)
        {
            return 1;
        }

        FieldVec4A position(args[5].number, args[6].number, args[7].number, args[8].number);
        const FieldVec4A* target;

        if (object->unk428[4] & 1)
        {
            target = &position;
        }
        else
        {
            target = 0;
        }

        start_list_effect(effect, 1, args[1].number, args[2].number, args[9].number, args[3].number, args[10].number,
                          (object->unk428[4] & 2) != 0, target);
        effect->unk48 = 30.0f * i;
        static_cast<FieldClass154E90*>(g_field_context_ref->context->unk54)->append_node(effect, -1);
    }

    return 1;
}

/**
 * @brief Run the current script command through the command table.
 * @param count Argument count (unused).
 * @return The command's result, or 1 for a command number past the table.
 */
s32 FieldClass1516A0::func_slot0A0(u32 count)
{
    u32 command = *current;

    if (command >= 33)
    {
        return 1;
    }

    return (this->*g_field_script_commands[command])(0);
}

/** @brief Detach the controller and add it to the resident release queue. */
void FieldClass1553B0::func_001DD7B0()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}
