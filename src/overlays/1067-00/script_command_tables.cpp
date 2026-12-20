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
#include "overlays/1067-00/menu_camera.h"

typedef struct FieldVariableCommandScript
{
    s32 store_language();

    /**
     * @brief Create a FieldDiscChangeScreen in the renderer's list and reset the script's scale.
     * @return Always 1.
     */
    s32 add_marker_overlay();

    /**
     * @brief Lock or unlock the script's messages as the first variable says; locked message windows ignore page
     *        presses and text speed changes.
     * @return Always 1.
     */
    s32 set_locked_messages();

    s32 set_fixed_frame_step();

    /**
     * @brief Light or unlight the script's owner actor as the first variable says, and have its lights refreshed.
     * @return One, or zero (waiting a frame) while the actor has no scene.
     */
    s32 set_owner_lit();

    u8 unk00[0x14];
    float delay;
    u8 unk18[0x410];
    s32 first_variable;
    u8 unk42c[0x171];
    u8 halted : 1;
    u8 locked_messages : 1;
    u8 unk59d_2_7 : 6;
} FieldVariableCommandScript;

/** Script as the party-id command sees it: the result word, then the first three variables. */
typedef struct FieldPartyIdsScript
{
    /**
     * @brief Store the ids of the characters in the first three party slots in the first three variables (-1 for an
     *        empty one) and their number as the script result.
     * @return Always 1.
     */
    s32 store_party_ids();

    u8 unk00[0x424];
    s32 count;
    s32 ids[3];
} FieldPartyIdsScript;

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

/**
 * @brief Store the game's language in the first variable.
 * @return Always 1.
 */
s32 FieldVariableCommandScript::store_language()
{
    first_variable = g_field_context_ref->context->language;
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
s32 FieldScript::load_sealed_variables()
{
    u16 bits = sealed_record_halfword(&reinterpret_cast<LibSystemSettings*>(
        resident_find_entry(resident_get_entry_table(resident_get_system()), LIB_ENTRY_SYSTEM_SETTINGS))->sealed_record);

    for (s32 i = 0; i < 10; i++)
    {
        if (bits & (1 << i))
        {
            variables[i] = 1;
        }
        else
        {
            variables[i] = 0;
        }
    }

    return 1;
}

/**
 * @brief Store the first ten script variables as bits of the settings' sealed halfword and reseal the record, when it
 *        passes its checksum.
 * @return Always 1.
 */
s32 FieldScript::store_sealed_variables()
{
    u16 bits = 0;

    for (s32 i = 0; i < 10; i++)
    {
        if (variables[i])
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

/**
 * @brief Make the field menu switch the map mode to 1 while it is open, restoring it when the menu closes.
 * @param object Script state; unused.
 * @return Always 1.
 */
s32 override_menu_map_mode(void* object)
{
    g_field_context_ref->context->menu_camera->override_map_mode = 1;
    return 1;
}

/**
 * @brief Create a FieldDiscChangeScreen in the renderer's list and reset the script's scale.
 * @return Always 1.
 */
s32 FieldVariableCommandScript::add_marker_overlay()
{
    static_cast<LibRenderer*>(g_renderer)->append_node(new (0) FieldDiscChangeScreen, -1);
    delay = 1.0f;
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
s32 FieldScript::has_factor_item_equipped()
{
    result = 0;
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

/**
 * @brief Create a FieldCreditsScene and add it to the update list.
 * @param object Script state; unused.
 * @return Always 1.
 */
s32 start_credits(void* object)
{
    g_update_list->append_node(new (0) FieldCreditsScene, -1);
    return 1;
}

/**
 * @brief Create a FieldSavePrompt and add it to the update list.
 * @param object Script state; unused.
 * @return Always 1.
 */
s32 open_save_prompt(void* object)
{
    g_update_list->append_node(new (0) FieldSavePrompt, -1);
    return 1;
}

/**
 * @brief Lock or unlock the script's messages as the first variable says; locked message windows ignore page
 *        presses and text speed changes.
 * @return Always 1.
 */
s32 FieldVariableCommandScript::set_locked_messages()
{
    locked_messages = first_variable != 0;
    return 1;
}

/**
 * @brief Set every bit flag in the two preset ranges.
 * @param object Script state; unused.
 * @return Always 1.
 */
s32 set_preset_flag_runs(void* object)
{
    FieldRuntimeValues* section = (FieldRuntimeValues*)resident_find_entry(resident_get_entry_table(resident_get_system()), 4);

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

/**
 * @brief Field script subcommand 4, which does nothing in this build.
 * @param object Script state; unused.
 * @return Always 1.
 */
s32 unused_subcommand_4(void* object)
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

/**
 * @brief Create a FieldProgramExit and add it to the update list.
 * @param object Script state; unused.
 * @return Always 1.
 */
s32 exit_program(void* object)
{
    g_update_list->append_node(new (0) FieldProgramExit, -1);
    return 1;
}

/**
 * @brief Turn the fixed frame step on or off with bit 0 of the first variable.
 * @return Always 1.
 */
s32 FieldVariableCommandScript::set_fixed_frame_step()
{
    g_fixed_frame_step = (first_variable & 1) != 0;
    return 1;
}

/**
 * @brief Field script subcommand 12, which does nothing in this build.
 * @param object Script state; unused.
 * @return Always 1.
 */
s32 unused_subcommand_12(void* object)
{
    return 1;
}

/**
 * @brief Field script subcommand 11, which does nothing in this build.
 * @param object Script state; unused.
 * @return Always 1.
 */
s32 unused_subcommand_11(void* object)
{
    return 1;
}

/** Script state whose first six variables are floats. */
struct FieldGlowBurstVariables
{
    /**
     * @brief Create a FieldGlowBurst at the position in the first three variables, facing the next three, and add it
     *        to the update list.
     * @return Always 1.
     */
    s32 add_glow_burst();

    u8 unk00[0x428];
    float values[6];
};

/**
 * @brief Create a FieldGlowBurst at the position in the first three variables, facing the next three, and add it
 *        to the update list.
 * @return Always 1.
 */
s32 FieldGlowBurstVariables::add_glow_burst()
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
    FieldGlowBurst* effect = new (0) FieldGlowBurst;
    effect->angles = direction;
    effect->position = position;
    g_update_list->append_node(effect, -1);
    return 1;
}

/**
 * @brief Store the ids of the characters in the first three party slots in the first three variables (-1 for an empty
 *        one) and their number as the script result.
 * @return Always 1.
 */
s32 FieldPartyIdsScript::store_party_ids()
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

/**
 * @brief Light or unlight the script's owner actor as the first variable says, and have its lights refreshed.
 * @return One, or zero (waiting a frame) while the actor has no scene.
 */
s32 FieldVariableCommandScript::set_owner_lit()
{
    FieldCharacterActor* actor = reinterpret_cast<FieldCharacterActor*>(reinterpret_cast<FieldScriptContext*>(this)->find_owner());

    if (!actor->scene)
    {
        delay = 1.0f;
        return 0;
    }

    actor->is_lit = first_variable != 0;
    actor->light_refresh = 1;
    return 1;
}

/** Script state holding a panel's placement, count, position, angle and colour in its variables. */
struct FieldStreamVariables
{
    /**
     * @brief Create a FieldStreamEffect from the script variables and add it to the context's list at 0x54.
     * @return Always 1.
     */
    s32 add_stream();

    u8 unk00[0x428];
    float length;
    float radius;
    u32 spawn_interval;
    float speed;
    float position[3];
    float angle;
    u32 color;
};

/**
 * @brief Create a FieldStreamEffect from the script variables and add it to the context's list at 0x54.
 * @return Always 1.
 */
s32 FieldStreamVariables::add_stream()
{
    FieldStreamEffect* panel = new FieldStreamEffect;

    if (!panel)
    {
        return 1;
    }

    float x = this->length;
    float y = this->radius;
    u32 count = this->spawn_interval;
    float z = this->speed;
    FieldVec4A position;
    position.x = this->position[0];
    position.y = this->position[1];
    position.z = this->position[2];
    panel->setup_placement(x, y, count, z, &position, angle, color);
    g_field_context_ref->context->effects->append_node(panel, -1);
    return 1;
}

/**
 * @brief Create a FieldFootstepDustController and add it to the context's object list.
 * @param object Script state; unused.
 * @return Always 1.
 */
s32 add_footstep_dust(void* object)
{
    FieldFootstepDustController* controller = new FieldFootstepDustController;

    if (!controller)
    {
        return 1;
    }

    g_field_context_ref->context->controllers->append_node(controller, -1);
    return 1;
}

/**
 * @brief Field script subcommand 3, which does nothing in this build.
 * @param object Script state; unused.
 * @return Always 1.
 */
s32 unused_subcommand_3(void* object)
{
    return 1;
}

/**
 * @brief Create a FieldFootprintController and add it to the context's object list.
 * @param object Script state; unused.
 * @return Always 1.
 */
s32 create_effect_155610(void* object)
{
    g_field_context_ref->context->controllers->append_node(new FieldFootprintController, -1);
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

/**
 * @brief Add four grid effects per count in the script's first argument, each starting 30 frames after the last.
 * @return Always 1.
 */
s32 FieldScript::add_grid_effects()
{
    FieldScriptStackWord* args = reinterpret_cast<FieldScriptStackWord*>(variables);
    s32 total = static_cast<s32>(args[0].number) * 4;

    for (s32 i = 0; i < total; i++)
    {
        FieldPrecipitationEffect* effect = new FieldPrecipitationEffect;

        if (!effect)
        {
            return 1;
        }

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

        start_list_effect(effect, 1, args[1].number, args[2].number, args[9].number, args[3].number, args[10].number,
                          (variables[4] & 2) != 0, target);
        effect->start_delay = 30.0f * i;
        g_field_context_ref->context->effects->append_node(effect, -1);
    }

    return 1;
}

/**
 * @brief Run the current script command through the command table.
 * @param count Argument count (unused).
 * @return The command's result, or 1 for a command number past the table.
 */
s32 FieldDisplayScript::run_subcommand(u32 count)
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
