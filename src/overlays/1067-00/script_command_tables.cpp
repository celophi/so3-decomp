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
#include "overlays/1067-00/retained_field.h"

typedef struct FieldFlagState271B0
{
    s32 func_00276BE0();

    /**
     * @brief Create a FieldMarkerOverlay in the renderer's list and reset the script's scale.
     * @return Always 1.
     */
    s32 func_00276E20();

    s32 func_002771B0();

    s32 func_00277610();

    /**
     * @brief Set the selected actor's bit 3 at 0x4A5 from the first variable and set bit 4.
     * @return One, or zero with the wait value set when the actor has no model.
     */
    s32 func_002779C0();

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
    /**
     * @brief Collect the ids of the party's present characters.
     * @return Always 1.
     */
    s32 func_002776F0();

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
typedef s32 (FieldDisplayScript::*FieldScriptCommand)(u32 count);

// TODO: The game assigns member-function constants here; ours are read back from the data they compiled to.
struct FieldScriptCommandConstant
{
    FieldScriptCommand command;
} __attribute__((aligned(16)));

extern FieldScriptCommand g_field_script_commands[33];
extern const FieldScriptCommandConstant D_30DCF0[33];
extern ResidentObject1B64F8* g_game_state;
extern FieldFlagRun D_307294;
extern FieldFlagRun D_308C48;

/** @brief Fill the field script command table. */
void FieldDisplayScript::fill_command_tables()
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

s32 FieldFlagState271B0::func_00276BE0()
{
    unk428 = g_field_context_ref->context->language;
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
 * @return Always 1.
 */
s32 FieldScriptCommandState::load_sealed_variables()
{
    u16 bits = sealed_record_halfword(&reinterpret_cast<LibSystemSettings*>(
        resident_find_entry(resident_get_entry_table(resident_get_system()), LIB_ENTRY_SYSTEM_SETTINGS))->sealed_record);

    for (s32 i = 0; i < 10; i++)
    {
        if (bits & (1 << i))
        {
            unk428[i] = 1;
        }
        else
        {
            unk428[i] = 0;
        }
    }

    return 1;
}

/**
 * @brief Store the first ten script variables as bits of the settings' sealed halfword and reseal the record, when it
 *        passes its checksum.
 * @return Always 1.
 */
s32 FieldScriptCommandState::store_sealed_variables()
{
    u16 bits = 0;

    for (s32 i = 0; i < 10; i++)
    {
        if (unk428[i])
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
    g_field_context_ref->context->menu_camera->unk52_0 = 1;
    return 1;
}

/**
 * @brief Create a FieldMarkerOverlay in the renderer's list and reset the script's scale.
 * @return Always 1.
 */
s32 FieldFlagState271B0::func_00276E20()
{
    static_cast<LibRenderer*>(g_renderer)->append_node(new (0) FieldMarkerOverlay, -1);
    unk14 = 1.0f;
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
 * @return Always 1.
 */
s32 FieldScriptCommandState::has_factor_item_equipped()
{
    unk424 = 0;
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
                if (func_0040D930(item, factor) == 0xA2)
                {
                    unk424 = 2;
                    return 1;
                }

                if (func_0040D930(item, factor) == 0xA1)
                {
                    unk424 = 1;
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

s32 FieldFlagState271B0::func_002771B0()
{
    unk59d_1 = unk428 != 0;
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
 * @return Always 1.
 */
s32 FieldScriptCommandState::change_difficulty()
{
    s32 value = unk428[0];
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
        unk424 = checked_difficulty(settings);
    }

    return 1;
}

/**
 * @brief Give each party slot the character in its variable, or clear it back to the party member, then refresh the
 *        character state.
 * @return Always 1.
 */
s32 FieldScriptCommandState::assign_party_slots()
{
    u32* slots = unk428;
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

    reinterpret_cast<FieldScript*>(this)->refresh_field_character_state();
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

s32 FieldFlagState271B0::func_00277610()
{
    g_fixed_frame_step = (unk428 & 1) != 0;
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
    /**
     * @brief Create a FieldClass156E60 at the position in the first three variables, facing the next three, and add it
     *        to the update list.
     * @return Always 1.
     */
    s32 func_00277650();

    u8 unk00[0x428];
    float values[6];
};

/**
 * @brief Create a FieldClass156E60 at the position in the first three variables, facing the next three, and add it
 *        to the update list.
 * @return Always 1.
 */
s32 FieldFloatVariables277650::func_00277650()
{
    FieldVec4A position;
    position.x = values[0];
    position.y = values[1];
    position.z = values[2];
    position.w = 1.0f;
    FieldVec4A direction;
    direction.x = values[3];
    direction.y = values[4];
    direction.z = values[5];
    direction.w = 1.0f;
    FieldClass156E60* effect = new (0) FieldClass156E60;
    effect->unk30 = direction;
    effect->unk20 = position;
    g_update_list->append_node(effect, -1);
    return 1;
}

/**
 * @brief Collect the ids of the party's present characters.
 * @return Always 1.
 */
s32 FieldPartyState276F0::func_002776F0()
{
    LibCharacterRecord* records = (LibCharacterRecord*)resident_find_entry(resident_get_entry_table(resident_get_system()), 2);
    s32 count;

    ids[0] = -1;
    ids[1] = -1;
    ids[2] = -1;
    count = 0;

    for (s32 i = 0; i < 3; i++)
    {
        if (records[i].stat_limit_type == 0 && records[i].character_id != 0)
        {
            ids[count] = records[i].character_id;
            count++;
        }
    }

    this->count = count;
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
 * @return Always 1.
 */
s32 FieldScriptCommandState::add_rotated_effect()
{
    FieldClass15A570* effect = new FieldClass15A570;

    if (!effect)
    {
        return 1;
    }

    FieldScriptStackWord* args = reinterpret_cast<FieldScriptStackWord*>(unk428);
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
    static_cast<FieldEffectList*>(g_field_context_ref->context->effects)->append_node(effect, -1);
    return 1;
}

/**
 * @brief Set the selected actor's bit 3 at 0x4A5 from the first variable and set bit 4.
 * @return One, or zero with the wait value set when the actor has no model.
 */
s32 FieldFlagState271B0::func_002779C0()
{
    FieldCharacterActor* actor = reinterpret_cast<FieldCharacterActor*>(reinterpret_cast<FieldScriptContext*>(this)->find_owner());

    if (!actor->scene)
    {
        unk14 = 1.0f;
        return 0;
    }

    actor->is_lit = unk428 != 0;
    actor->light_refresh = 1;
    return 1;
}

/** Script state holding a panel's placement, count, position, angle and colour in its variables. */
struct FieldPanelVariables277A40
{
    /**
     * @brief Create a FieldClass15A1E0 from the script variables and add it to the context's list at 0x54.
     * @return Always 1.
     */
    s32 func_00277A40();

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
 * @return Always 1.
 */
s32 FieldPanelVariables277A40::func_00277A40()
{
    FieldClass15A1E0* panel = new FieldClass15A1E0;

    if (!panel)
    {
        return 1;
    }

    float x = this->x;
    float y = this->y;
    u32 count = this->count;
    float z = this->z;
    FieldVec4A position;
    position.x = this->position[0];
    position.y = this->position[1];
    position.z = this->position[2];
    panel->setup_placement(x, y, count, z, &position, angle, color);
    static_cast<FieldEffectList*>(g_field_context_ref->context->effects)->append_node(panel, -1);
    return 1;
}

/**
 * @brief Create a FieldClass159E10 and add it to the context's object list.
 * @param object Script state; unused.
 * @return Always 1.
 */
s32 func_00277B40(void* object)
{
    FieldClass159E10* controller = new FieldClass159E10;

    if (!controller)
    {
        return 1;
    }

    g_field_context_ref->context->context_loaders->append_node(controller, -1);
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
s32 create_effect_155610(void* object)
{
    g_field_context_ref->context->context_loaders->append_node(new FieldClass155610, -1);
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
 * @return Zero, with the wait at 0x14 set to 1, when the effect has no grid, otherwise 1.
 */
s32 FieldScriptCommandState::restart_grid_effect()
{
    FieldClass1552A0* effect =
        static_cast<FieldClass1552A0*>(static_cast<FieldEffectList*>(g_field_context_ref->context->effects)->find_object(0, 0));

    if (effect)
    {
        FieldClass154F30* leaf = static_cast<FieldClass154F30*>(effect->unk1c);

        if (!leaf)
        {
            unk14 = 1.0f;
            return 0;
        }

        FieldScriptStackWord* args = reinterpret_cast<FieldScriptStackWord*>(unk428);
        FieldVec4A position(args[5].number, args[6].number, args[7].number, args[8].number);
        const FieldVec4A* target;

        if (unk428[4] & 1)
        {
            target = &position;
        }
        else
        {
            target = 0;
        }

        start_list_effect(effect, args[0].number, 0.0f, 1.0f, args[9].number, args[3].number, args[10].number,
                          (unk428[4] & 2) != 0, target);
        leaf->unk38 = args[3].number;
    }

    return 1;
}

/**
 * @brief Add four grid effects per count in the script's first argument, each starting 30 frames after the last.
 * @return Always 1.
 */
s32 FieldScriptCommandState::add_grid_effects()
{
    FieldScriptStackWord* args = reinterpret_cast<FieldScriptStackWord*>(unk428);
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

        if (unk428[4] & 1)
        {
            target = &position;
        }
        else
        {
            target = 0;
        }

        start_list_effect(effect, 1, args[1].number, args[2].number, args[9].number, args[3].number, args[10].number,
                          (unk428[4] & 2) != 0, target);
        effect->unk48 = 30.0f * i;
        static_cast<FieldEffectList*>(g_field_context_ref->context->effects)->append_node(effect, -1);
    }

    return 1;
}

/**
 * @brief Run the current script command through the command table.
 * @param count Argument count (unused).
 * @return The command's result, or 1 for a command number past the table.
 */
s32 FieldDisplayScript::func_slot0A0(u32 count)
{
    u32 command = *current;

    if (command >= 33)
    {
        return 1;
    }

    return (this->*g_field_script_commands[command])(0);
}

/** @brief Detach the controller and add it to the resident release queue. */
void FieldController::release()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}
