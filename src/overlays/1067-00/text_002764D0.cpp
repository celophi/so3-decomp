#include "include_asm.h"
#include "overlays/1067-00/text_002764D0.h"
#include "sdk/main/libkernl_00121940.h"
#include "overlays/1067-00/text_002CABC0.h"
#include "main/resident_data.h"
#include "overlays/lib/battle_setup.h"
#include "overlays/1067-00/text_0021FB80.h"
#include "main/sound_set.h"
#include "main/sound.h"
#include "overlays/1067-00/text_002F3310.h"
#include "overlays/1067-00/text_002D3BD0.h"
#include "overlays/1067-00/text_002AE9E0.h"
#include "overlays/1067-00/text_002F9C90.h"
#include "overlays/lib/renderer.h"
#include "ee.h"
#include "overlays/lib/character.h"
#include "overlays/lib/character_record.h"
#include "main/entry_table.h"
#include "main/system.h"
#include "main/utility.h"
#include "sdk/main/libc_guess_00137290.h"
#include "overlays/1067-00/text_00207AF0.h"
#include "overlays/1067-00/text_0022B490.h"
#include "overlays/1067-00/text_0020E4B0.h"
#include "overlays/1067-00/text_001E6C50.h"
#include "overlays/1067-00/text_00272360.h"
#include "overlays/1067-00/text_00273720.h"
#include "overlays/1067-00/text_001FD860.h"
#include "overlays/1067-00/text_0027E520.h"
#include "overlays/1067-00/text_002180F0.h"
#include "overlays/1067-00/text_002C04E0.h"
#include "overlays/1067-00/text_002CEAF0.h"
#include "overlays/1067-00/text_0022DC70.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/1067-00/segment_clamp_vu0.h"
#include "overlays/1067-00/field_settings.h"
#include "overlays/1067-00/field_class_154E20_inlines.h"


/** Resource blob header; the blob's byte size is its second word. */
struct FieldResourceBlob155560
{
    u32 unk00;
    u32 size;
};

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

typedef struct FieldEntry293F0
{
    u8 unk00[4];
    u32 unk04;
    u8 unk08[0x14];
    u8 unk1c_0 : 1;
    u8 unk1c_1_7 : 7;
    u8 unk1d[3];
} FieldEntry293F0;

typedef struct FieldEntryOwner293F0
{
    u8 unk00[0x1C];
    FieldEntry293F0* entries;
} FieldEntryOwner293F0;

typedef struct FieldLookupNode2BF70
{
    u8 unk00[8];
    struct FieldLookupNode2BF70* next;
    u8 unk0c[8];
    u32 unk14;
} FieldLookupNode2BF70;

typedef struct FieldLookupList2BF70
{
    u8 unk00[0x14];
    FieldLookupNode2BF70 head;
} FieldLookupList2BF70;

typedef struct FieldFloatState28F00
{
    u8 unk00[0x340];
    float unk340;
    float unk344;
    float unk348;
    float unk34c;
} FieldFloatState28F00;

typedef struct FieldState2BAF0
{
    u8 unk00[0x1CC];
    u32 unk1cc;
    u8 unk1d0[0x18];
    u8 unk1e8;
} FieldState2BAF0;

typedef struct FieldQword27A9A0
{
    unsigned __int128 value;
} FieldQword27A9A0;

typedef struct FieldState27B2A0
{
    u8 unk00[0x14];
    u32 unk14;
    u32 unk18;
    u8 unk1c[0x0C];
    u32 unk28;
    u32 unk2c;
    u32 unk30;
    u32 unk34;
} FieldState27B2A0;

typedef struct FieldSource2A550
{
    u8 unk00[0x70];
    u32 unk70;
} FieldSource2A550;

typedef struct FieldState2A550
{
    u8 unk00[0x14];
    u32 unk14;
    u32 unk18;
    u8 unk1c[0x0C];
    u32 unk28;
    u32 unk2c;
    u32 unk30;
    u8 unk34[0x1C];
    u32 unk50;
    u32 unk54;
    u8 unk58[0x10];
    u8 unk68;
    u8 unk69_0 : 1;
    u8 unk69_1_7 : 7;
} FieldState2A550;

typedef struct FieldState27A9A0
{
    u8 unk00[0x14];
    u32 unk14;
    u32 unk18;
    u8 unk1c[0x0C];
    u32 unk28;
    u32 unk2c;
    u32 unk30;
    u8 unk34[0x24C];
    FieldQword27A9A0 unk280;
    FieldQword27A9A0 unk290;
} FieldState27A9A0;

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

/* US Field uses shortened names for these resident copy and fill routines. */
extern "C" s32 func_004339F0();

extern "C" s32 func_465100(FieldRuntime* runtime, u32 slot, s32 key, u8* arguments);

extern "C" s32 func_433880(void*, s32);

extern "C" void* memcpy_guess(void* destination, const void* source, u32 size);

extern "C" void* memset_guess(void* destination, s32 value, u32 size);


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
 * @brief Read the settings' difficulty when the settings block passes its checksum.
 * @param settings System settings.
 * @return The difficulty, or zero when the checksum fails.
 */
static inline u8 checked_difficulty(LibSystemSettings* settings)
{
    if (settings->checksum != lib_compute_checksum(settings->key, &settings->checksum_start, (u8*)&settings->checksum - &settings->checksum_start))
    {
        return 0;
    }

    return settings->difficulty;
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

/** @brief Detach the object and add it to the resident release queue. */
void FieldClass155540::func_001DD7B0()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

/**
 * @brief Report the list this object joins by default.
 * @return Always 4.
 */
s32 FieldClass155540::get_default_list_kind()
{
    return 4;
}

/** Partial camera at field context offset 0x14. */
struct FieldCamera155540
{
    u8 unk00[0x30];
    FieldMotionRotation210 rotation;
    u8 unk240[0x10];
    FieldFlaggedPointerA0 unk250;
    u8 unk2f8[0x76];
    s8 mode;
};

extern "C" const char D_31AD40[];

extern "C" void func_0020F050(FieldClass1516A0* display, float strength, float x, float y, float z);

extern "C" void func_00220DB0(FieldClass150EB0* actor, s32 flag);

extern "C" void func_00226110(FieldCamera155540* camera, s32 flag);

extern "C" void func_00209EB0(FieldMotionRotation210* rotation, FieldVec4A axis);

extern "C" void func_00209F50(FieldMotionRotation210* rotation);

extern "C" void func_001FF7F0(FieldFlaggedPointerA0* pointer, u32 flag);

/** @brief Count down the delay, fade out, then hand the field back to the party leader. */
void FieldClass155540::update()
{
    if (g_field_context_ref->context->unkdd.unk7)
    {
        return;
    }

    if (g_field_context_ref->context->unkde_1 || g_field_context_ref->context->unkdd.unk4)
    {
        lib_object_detach_owner(this);
        func_001DD7B0();
        return;
    }

    unk18 = unk18 - g_frame_ticks;

    if (unk18 < 50.0f && !unk1d_0)
    {
        unk1d_0 = 1;
        func_0020F230((FieldClass1516A0*)g_field_context_ref->context->unk38, 0, 0, 0x80000000, 0, 0, 0, 30.0f, 0.0f,
                      0.0f);
    }

    if (unk18 <= 0.0f)
    {
        func_0020F050((FieldClass1516A0*)g_field_context_ref->context->unk38, 0.0f, 0.0f, 0.0f, 0.0f);
        FieldClass1DD400* callback = static_cast<FieldClass1DD400*>(g_field_context_ref->context->unk5c);

        if (callback)
        {
            s32 done = 0;
            callback->func_001DDB30(&done);

            if (!done)
            {
                ResidentContext* context = g_field_context_ref->context;
                ::operator delete(context->unk5c);
                context->unk5c = 0;
            }
        }

        lib_object_detach_owner(this);
        func_001DD7B0();
        func_001DD860(static_cast<FieldClass150060*>(g_field_context_ref->context->unk04));
        func_0020F230((FieldClass1516A0*)g_field_context_ref->context->unk38, 0, 0x80000000, 0, 0, 0, 0, 20.0f, 0.0f,
                      0.0f);

        FieldClass150EB0* actor = static_cast<FieldClass150EB0*>(g_field_context_ref->context->unk18);

        if (actor->test_unk204(0x200))
        {
            func_00222EF0(actor);
        }

        func_00220DB0(actor, 1);
        FieldClass1516A0* display = (FieldClass1516A0*)g_field_context_ref->context->unk38;
        actor->func_00205710(&display->unk5e0);
        func_002274F0(actor, (const FieldVector2624*)&display->unk5f0, 0.0f);

        if (actor->unk384)
        {
            actor->unk384->func_001DD730();
        }

        actor->func_00202580();
        actor->unk3a0->func_001E8E00(actor->unk3ac, 4, 0.0f, 0.0f, 0.0f, 1.0f, -1.0f);
        actor->func_00200110(0);
        actor->unk20c = 0.0f;

        FieldCamera155540* camera = static_cast<FieldCamera155540*>(g_field_context_ref->context->unk14);
        func_00226110(camera, 1);
        FieldVec4A axis(0.0f, ((FieldClass1516A0*)g_field_context_ref->context->unk38)->unk600, 0.0f, 1.0f);
        func_00209EB0(&camera->rotation, axis);
        func_00225790(camera, D_31AD40, 3);
        func_001FF7F0(&camera->unk250, 1);
        func_00209F50(&camera->rotation);
        camera->mode = unk1c;
        static_cast<FieldClass154E90*>(g_field_context_ref->context->unk54)->clear_objects();
        static_cast<FieldClass1502A0&>(*(FieldClass1516A0*)g_field_context_ref->context->unk38).func_001DD730();
        g_field_context_ref->context->unk38->unk4c8_0 = 0;
        g_field_context_ref->context->unkde_2 = 0;
        func_001E95B0(1);
    }
}

FieldClass155540::~FieldClass155540()
{
}

s32 func_00278760(FieldClass155540* object, s32 effect, const FieldVec4A* position, const FieldVec4A* direction,
                  float delay)
{
    if (g_field_context_ref->context->unkde_2)
    {
        return 0;
    }

    if (effect)
    {
        object->unk14 = new (0) FieldClass156E60;
        object->unk14->unk30 = *direction;
        object->unk14->unk20 = *position;
        g_update_list->append_node(object->unk14, -1);
        func_0020F110(g_field_context_ref->context->unk38, 1, 0xC4, 30.0f, 0.0f);
    }

    object->unk18 = delay;
    g_field_context_ref->context->unk38->unk4c8_0 = 1;
    g_field_context_ref->context->unkde_2 = 1;
    object->unk1c = static_cast<FieldCamera155540*>(g_field_context_ref->context->unk14)->mode;
    static_cast<FieldCamera155540*>(g_field_context_ref->context->unk14)->mode = 1;
    static_cast<FieldClass150EB0*>(g_field_context_ref->context->unk18)->unk204 |= 8;
    return 1;
}

/** @brief Free the resource copy, then destroy the inherited storage. */
FieldClass155560::~FieldClass155560()
{
    if (unk14)
    {
        ::operator delete(unk14);
        unk14 = 0;
    }
}

/** @brief Do nothing. */
void FieldClass155560::func_0020BDA0()
{
}

/**
 * @brief Copy another channel's resource blob into new aligned storage and bind it.
 * @param other Source channel.
 */
void FieldClass155560::func_0020BD00(FieldClass154D20* other)
{
    u8* data = static_cast<FieldClass155560*>(other)->unk10;

    unk10 = data;

    FieldResourceBlob155560* blob = reinterpret_cast<FieldResourceBlob155560*>(((u32)data + 0x7F) & ~0x7F);

    unk14 = static_cast<u8*>(memalign(0x80, blob->size));

    if (unk14)
    {
        memcpy_guess(reinterpret_cast<void*>(((u32)unk14 + 0x7F) & ~0x7F), blob, blob->size);
        func_0045B210(this, reinterpret_cast<void*>(((u32)unk14 + 0x7F) & ~0x7F));
    }
}

/**
 * @brief Copy a resource blob into new aligned storage and bind it to the channel.
 * @param channel Channel to bind.
 * @param data Resource blob, aligned up to 0x80 bytes before use.
 * @return The bind result, or zero when the storage cannot be allocated.
 */
extern "C" s32 func_002789F0(FieldClass155560* channel, u8* data)
{
    channel->unk10 = data;

    FieldResourceBlob155560* blob = reinterpret_cast<FieldResourceBlob155560*>(((u32)data + 0x7F) & ~0x7F);

    channel->unk14 = static_cast<u8*>(memalign(0x80, blob->size));

    if (!channel->unk14)
    {
        return 0;
    }

    memcpy_guess(reinterpret_cast<void*>(((u32)channel->unk14 + 0x7F) & ~0x7F), blob, blob->size);
    return func_0045B210(channel, reinterpret_cast<void*>(((u32)channel->unk14 + 0x7F) & ~0x7F));
}

FieldClass155580::~FieldClass155580()
{
}

/**
 * @brief Give the target back its saved transform and destroy the attached one.
 * @param actor Actor holding the attached transform.
 */
static inline void field_release_attached_transform(FieldClass155580* actor)
{
    if (actor->unk3c4)
    {
        if (actor->unk310)
        {
            reinterpret_cast<FieldVectorTarget220*>(actor->unk310)->unk210 = actor->unk3c0;
        }

        if (actor->unk3c4)
        {
            actor->unk3c4->destroy();
            actor->unk3c4 = 0;
        }

        actor->unk3c0 = 0;
    }
}

/** @brief Release through the base, restore the target's saved word and release both attached objects. */
void FieldClass155580::func_001DD7B0()
{
    FieldClass1535B0::func_001DD7B0();
    field_release_attached_transform(this);

    if (unk3a0)
    {
        unk3a0->destroy();
        unk3a0 = 0;
    }
}

/**
 * @brief Restore the actor's saved transform parts selected by the mask.
 * @param actor Actor to restore.
 * @param mask Bits selecting the parts to restore.
 */
void func_00278B70(FieldClass152430* actor, u8 mask)
{
    FieldClass155580* saved = static_cast<FieldClass155580*>(actor);

    if (mask & 1)
    {
        saved->unk20 = saved->unk360;
    }

    if (mask & 2)
    {
        saved->unk30 = saved->unk370;
    }

    if (mask & 4)
    {
        saved->unk340 = saved->unk34c = saved->unk390;
    }

    if (mask & 8)
    {
        saved->unk50 = reinterpret_cast<const FieldVec4A&>(saved->unk380);
        saved->func_00204EC0(0);
    }
}

/**
 * @brief Reattach the light when flagged, run the base handler, then refresh the attached transform.
 * @return Zero when the base handler fails, otherwise one.
 */
s32 FieldClass155580::func_00205140()
{
    LibTransform* light = unk3a0;

    if (light)
    {
        if (unk350_1)
        {
            g_light_list->append_node(light, -1);
            unk3a0 = light;
            func_0024D730(light);
            unk350_1 = 0;
        }

        if (!FieldClass152430::func_00205140())
        {
            return 0;
        }
    }
    else if (!FieldClass1535B0::func_00205140())
    {
        return 0;
    }

    if (unk3a4)
    {
        func_00278D90(this, reinterpret_cast<FieldFlaggedListObject*>(unk3a4), &unk3b0);
    }

    return 1;
}

/**
 * @brief Run the base handler, detach the light, release the attached transform and flag the light for reattaching.
 * @param value Release mode; the release ring passes zero.
 */
void FieldClass155580::func_00204E40(s32 value)
{
    FieldClass1535B0::func_00204E40(value);

    if (unk3a0)
    {
        lib_object_detach_owner(unk3a0);
        unk3a0->parent_transform = 0;
    }

    field_release_attached_transform(this);
    unk350_1 = 1;
}

static inline bool field_attach_transform(FieldClass155580* actor)
{
    if (actor->unk3c4 == 0)
    {
        FieldVectorTarget220* target = reinterpret_cast<FieldVectorTarget220*>(actor->unk310);

        if (!target)
        {
            return false;
        }

        void* saved = target->unk210;
        actor->unk3c4 = new (0) LibTransform;
        actor->unk3c0 = saved;
        target->unk210 = actor->unk3c4;
    }

    return true;
}

s32 func_00278D90(FieldClass155580* actor, FieldFlaggedListObject* node, const void* data)
{
    if (node)
    {
        if (!field_attach_transform(actor))
        {
            return 0;
        }

        LibTransform* transform = actor->unk3c4;
        reinterpret_cast<FieldVec4A&>(transform->offset_translation) = *static_cast<const FieldVec4A*>(data);
        lib_rebuild_offset_transform(transform);
        transform->transform_dirty = 1;
        actor->unk3c4->set_translation_vector(reinterpret_cast<const LibVector4*>(&reinterpret_cast<FieldClass150F90*>(node)->unk20));
    }
    else
    {
        field_release_attached_transform(actor);
    }

    actor->unk3a4 = reinterpret_cast<FieldClass150F90*>(node);
    actor->unk3b0 = *static_cast<const FieldVec4A*>(data);
    return 1;
}

/**
 * @brief Copy the vector at 0x50 to the target object's vector at 0x220.
 * @param arg Unused.
 */
void FieldClass155580::func_00204EC0(void* arg)
{
    reinterpret_cast<FieldVectorTarget220*>(unk310)->unk220 = unk50;
}

void func_00278F00(FieldFloatState28F00* object, float target, float duration)
{
    if (duration == 0.0f)
    {
        object->unk340 = target;
    }
    else
    {
        object->unk34c = target;
        object->unk348 = duration;
        object->unk344 = (target - object->unk340) / duration;
    }
}

/** @brief Run the base update, keep the attached transform on the followed object and step the value at 0x340. */
void FieldClass155580::update()
{
    FieldClass1535B0::update();

    if (!unk314)
    {
        reinterpret_cast<FieldClass1502A0*>(&unkc4)->update_nodes();
    }

    if (unk3c4)
    {
        unk3c4->set_translation_vector(reinterpret_cast<const LibVector4*>(&unk3a4->unk20));
        unk3c4->update_transform_matrix();
    }

    if (unk348 > 0.0f)
    {
        unk348 -= g_frame_ticks;

        if (unk348 <= 0.0f)
        {
            unk348 = 0.0f;
            unk340 = unk34c;
        }
        else
        {
            unk340 += unk344 * g_frame_ticks;
        }
    }
}

/** @brief Copy the value at 0x340 into the target's vector at 0x220, then run the base handler. */
void FieldClass155580::func_001DE3B0()
{
    if (unk310)
    {
        reinterpret_cast<FieldVectorTarget220*>(unk310)->unk220.w = unk340;
    }

    FieldClass1535B0::func_001DE3B0();
}

/**
 * @brief Bind a transform through the base, take its position and the target's vector once, then copy the target's
 *        vector into this actor.
 * @param target Transform to follow.
 */
void FieldClass155580::func_0024D730(LibTransform* target)
{
    FieldClass1535B0::func_0024D730(target);

    if (!unk350_0)
    {
        unk350_0 = 1;

        if (unk310)
        {
            unk2f0 = *reinterpret_cast<const FieldVec4A*>(&unk310->translation);
            func_00205710(&unk2f0);
            LibTransform* bound = unk310;
            FieldVectorTarget220* view = reinterpret_cast<FieldVectorTarget220*>(bound);
            unk390 = view->unk220.w;
            unk380 = view->unk220.x;
            unk384 = view->unk220.y;
            unk388 = view->unk220.z;
            unk360 = *reinterpret_cast<const FieldVec4A*>(&bound->translation);
            unk370 = *reinterpret_cast<const FieldVec4A*>(&bound->orientation);
        }
    }

    FieldVectorTarget220* view = reinterpret_cast<FieldVectorTarget220*>(unk310);

    if (view)
    {
        unk340 = unk390;
        unk34c = unk390;
        unk50.x = view->unk220.x;
        unk50.y = view->unk220.y;
        unk50.z = view->unk220.z;
    }
}

extern "C" void func_002AFDD0(FieldTimedQuadController* controller, FieldClass152430* object, float delay);

/** @brief Hand every shown, flagged actor in the context's object list to the controller. */
void FieldClass155610::update()
{
    if (!unk20)
    {
        return;
    }

    FieldClass150060* head = (FieldClass150060*)g_field_context_ref->context->unk04;
    FieldClass150060* current = head;

    while (true)
    {
        current = current->unk08;

        if (head == current)
        {
            break;
        }

        FieldClass152430* object = static_cast<FieldClass152430*>(current);

        // TODO: the game tests (!unk78) & 8, which is never set; I think it meant !(unk78 & 8).
        if (!object->unk78 & 8)
        {
            continue;
        }

        if (!(object->unk208 & 1))
        {
            continue;
        }

        if (object->test_unk204(2))
        {
            continue;
        }

        func_002AFDD0(unk20, object, 0.0f);
    }
}

/** @brief Destroy the object. */
FieldClass155610::~FieldClass155610()
{
}

/** @brief Create the timed quad controller and add it to the context's object list. */
FieldClass155610::FieldClass155610()
{
    unk20 = new FieldTimedQuadController;
    g_field_context_ref->context->unk4c->append_node(unk20, -1);
}

FieldBattleResourcePreloader::~FieldBattleResourcePreloader()
{
    ResidentContext* context = g_field_context_ref->context;

    if (this == context->unk1c)
    {
        context->unk1c = 0;
    }
}

void func_002793F0(FieldEntryOwner293F0* object)
{
    s32 index;

    for (index = 0; index < 26; index++)
    {
        if (object->entries[index].unk04 == 0)
        {
            object->entries[index].unk1c_0 = 0;
        }
    }
}

/**
 * @brief Free the buffer of the last request record, other than the current one, that can release it.
 * @param loader Preloader whose records are searched from record 25 down to record 1.
 * @return 1 when a record was freed and reset, otherwise 0.
 */
extern "C" s32 func_00279440(FieldResourcePreloader* loader)
{
    for (s32 i = 25; i > 0; i--)
    {
        if (i == loader->current_request)
        {
            continue;
        }

        if (!loader->requests[i].release_buffer())
        {
            continue;
        }

        loader->requests[i].reset_request();
        return 1;
    }

    return 0;
}

/**
 * @brief Build the LibClass3F5B80 option bits from the field context's word at offset 0xD0.
 * @return Bits 0, 1, 2, 4 and 3 for context bits 1, 2, 3, 4 and 5.
 */
static inline u8 settings_option_flags()
{
    u32 bits = 0;
    u32 options = g_field_context_ref->context->unkd0;
    bits |= (options & 0x2) != 0;
    bits |= (options & 0x4) ? 0x2 : 0;
    bits |= (options & 0x8) ? 0x4 : 0;
    bits |= (options & 0x10) ? 0x10 : 0;
    bits |= (options & 0x20) ? 0x8 : 0;
    return bits;
}

void FieldBattleResourcePreloader::advance_requests()
{
    if (!callback_ready)
    {
        return;
    }

    if (request_state == 1)
    {
        if (field_records_blocked())
        {
            return;
        }

        FieldPreloadRequest* record = &requests[current_request];

        if (!record->cancel_pending)
        {
            record->read_complete = 1;
        }
        else
        {
            record->read_complete = 0;
            record->cancel_pending = 0;
        }

        if (refresh_pending)
        {
            refresh_pending = 0;
            u8 flags = settings_option_flags();
            LibClass3F5B80 source;
            source.func_003F4EB0(unk7c8, unk7d4, unk7cc, flags);
            reconcile_requests(&source);
            resource_plan.func_003F5AC0();
            resource_plan.func_003F4EB0(unk7c8, unk7d4, unk7cc, flags);
        }

        for (; current_request < request_count; current_request++)
        {
            FieldPreloadRequest* next = &requests[current_request];

            if (!next->unk16_0 && !next->read_complete && next->file_key != -1)
            {
                break;
            }
        }

        if (current_request >= request_count)
        {
            request_state = 5;
        }
        else
        {
            request_state = 0;
        }
    }

    callback_ready = 0;
}

void FieldBattleResourcePreloader::reconcile_requests(LibClass3F5B80* source)
{
    for (s32 i = 0; i < 0x1A; i++)
    {
        FieldPreloadRequest* record = &requests[i];

        if (i == 0)
        {
            record->file_key = 0xD7E;
            record->byte_capacity = (func_002CBAE0() + 0x7FF) & ~0x7FF;
            record->slot_index = i;
            record->kind = 3;
            record->unk16_2 = 1;
            record->cancel_pending = 0;
            continue;
        }

        if (i == 2 && !include_optional_resource)
        {
            record->release();
            record->unk16_0 = 1;
            continue;
        }

        if (source->func_003F4B50(i) == -1)
        {
            record->release();
            record->unk16_0 = 1;
            // The original reads the member's entry here too and ignores it.
            resource_plan.func_003F4B50(i);
            continue;
        }

        record->unk16_0 = 0;

        if (resource_plan.func_003F4B50(i) != source->func_003F4B50(i))
        {
            record->release();
            s32 size = -1;

            if (i == 2)
            {
                size = 0x9C000;
            }

            s32 value = source->func_003F4B50(i);
            record = &requests[i];
            record->file_key = value;

            if (size <= 0)
            {
                record->byte_capacity = (resident_get_resource_size(g_resource_archive, record->file_key) + 0x7FF) & ~0x7FF;
            }
            else
            {
                record->byte_capacity = (size + 0x7FF) & ~0x7FF;
            }

            record->slot_index = i;
            record->kind = 3;
            record->unk16_2 = 1;
            record->read_complete = 0;
        }
    }

    current_request = 0;
}

/** @brief Rebuild the resource records from the current settings and reconcile pending reads. */
void FieldBattleResourcePreloader::rebuild_requests()
{
    start_delay = 0x1E;
    LibClass3F5B80 source;
    u8 flags = settings_option_flags();
    source.func_003F4EB0(unk7c8, unk7d4, unk7cc, flags);
    request_count = request_capacity = 0x1A;

    if (request_state == 1)
    {
        refresh_pending = 1;
        callback_ready = 1;

        for (s32 i = 1; i < 0x1A; i++)
        {
            FieldPreloadRequest* record = &requests[i];

            if (resource_plan.func_003F4B50(i) != source.func_003F4B50(i))
            {
                u32 byte_count = record->byte_capacity;
                u32 buffer_address = record->buffer_address();
                resident_cancel_resource_requests(g_resource_queue, record->file_key, buffer_address, 0x80000000, byte_count, 0);
                record->read_complete = 0;
                record->cancel_pending = 1;
            }
            else
            {
                u32 byte_count = record->byte_capacity;
                u32 buffer_address = record->buffer_address();
                record->request_address = resident_find_resource_request(g_resource_queue, record->file_key, buffer_address, 0x80000000, byte_count, 0);

                if (record->request_address)
                {
                    callback_ready = 0;
                }
            }
        }
    }
    else
    {
        reconcile_requests(&source);
        resource_plan.func_003F5AC0();
        resource_plan.func_003F4EB0(unk7c8, unk7d4, unk7cc, flags);

        for (; current_request < request_count; current_request++)
        {
            FieldPreloadRequest* next = &requests[current_request];

            if (!next->unk16_0 && !next->read_complete && next->file_key != -1)
            {
                break;
            }
        }

        if (current_request >= request_count)
        {
            request_state = 5;
        }
        else
        {
            request_state = 0;
        }
    }
}

void FieldBattleResourcePreloader::set_resource_selection(s32 id, s32 area, u8 kind, s8 mode, bool flag)
{
    unk7c8 = id;
    unk7cc = area;
    unk7d4 = kind;
    include_optional_resource = flag;
    unk7d5 = mode;
    rebuild_requests();
}

void FieldBattleResourcePreloader::update_requests(s32 flag)
{
    ResidentContext* context = g_field_context_ref->context;
    ResidentContextFlagsDD* flags = &context->unkdd;

    if (flags->unk4 && current_request > 0)
    {
        if (request_state == 0)
        {
            if (!field_records_blocked())
            {
                request_state = 5;
            }
        }
        else
        {
            FieldResourcePreloader::update_requests(flag);
        }

        return;
    }

    if (flags->unk6)
    {
        if (request_state == 10 || request_state == 7)
        {
            FieldResourcePreloader::update_requests(flag);
            return;
        }

        if (request_state == 1)
        {
            flag = 1;
        }
        else
        {
            return;
        }
    }

    if (request_state == 0 && flag == 0)
    {
        if (callback_ready)
        {
            return;
        }

        if (!(context->unk58->unk1e0 <= 0.0f))
        {
            return;
        }

        if (field_records_blocked())
        {
            return;
        }

        if (resident_sound_bank_set_get_pending(g_field_context_ref->context->unk24))
        {
            return;
        }

        if (current_request == 0)
        {
            if (start_delay > 0)
            {
                start_delay--;
                return;
            }

            FieldResourceLoaderList* owner = static_cast<FieldResourceLoaderList*>(this->owner);
            FieldClass150060* link = reinterpret_cast<FieldClass150060*>(&owner->sentinel);
            bool busy = false;

            for (;;)
            {
                link = link->unk08;

                if (reinterpret_cast<FieldClass150060*>(&owner->sentinel) == link)
                {
                    break;
                }

                FieldResourceLoadTask* item = static_cast<FieldResourceLoadTask*>(link);

                if (item->get_load_kind() == 1 && this != item && item->poll_request_release() == 2)
                {
                    busy = true;
                }
            }

            if (busy)
            {
                return;
            }
        }

        if (func_004339F0() < 0x177000)
        {
            return;
        }

        for (; current_request < request_count; current_request++)
        {
            FieldPreloadRequest* next = &requests[current_request];

            if (!next->unk16_0 && !next->read_complete && next->file_key != -1)
            {
                break;
            }
        }

        bool finished;

        if (current_request >= request_count)
        {
            request_state = 5;
            finished = true;
        }
        else
        {
            request_state = 0;
            finished = false;
        }

        if (finished)
        {
            return;
        }

        FieldPreloadRequest* record = &requests[current_request];
        record->release_buffer();

        if (!record->buffer_address())
        {
            u32 byte_count = record->byte_capacity;
            FlushCache(0);
            s32 buffer_address = func_433880((void*)byte_count, 0x40);

            if (!buffer_address)
            {
                return;
            }

            record->buffer_base = buffer_address;
            record->unk08_0 = 0;
        }

        start_current_read();
        return;
    }

    if (request_state == 1 && flag == 1)
    {
        for (s32 i = 0; i < request_count; i++)
        {
            FieldPreloadRequest* record = &requests[i];
            u32 byte_count = record->byte_capacity;
            u32 buffer_address = record->buffer_address();
            resident_cancel_resource_requests(g_resource_queue, record->file_key, buffer_address, 0x80000000, byte_count, 0);
            record->read_complete = 0;
            record->cancel_pending = 1;
        }

        current_request = 0;
        request_state = 9;
        return;
    }

    FieldResourcePreloader::update_requests(flag);
}

/** @brief Clear state bit 3 and the bit at offset 0x69, and set the handle to -3. */
void FieldClass155690::func_slot24()
{
    unk4c_3 = 0;
    unk24 = -3;
    unk69_1 = 0;
}

/** @brief Attach to the actor's named entry or transform once it is ready, then update the sound. */
void FieldClass155690::update()
{
    if (!unk69_1 && !unk4c_0)
    {
        FieldClass150F90* actor = reinterpret_cast<FieldClass150F90*>(
            func_001DEE30(static_cast<FieldFlaggedListObject*>(g_field_context_ref->context->unk04), unk54, -1));

        if (!actor)
        {
            lib_object_detach_owner(this);
            func_001DD7B0();
            return;
        }

        if (!actor->func_00204420())
        {
            return;
        }

        if (unk58[0])
        {
            if (!actor->unk7c)
            {
                return;
            }

            unk50 = lib_find_named_entry(static_cast<const LibEntryManager*>(actor->unk7c), unk58);

            if (!unk50)
            {
                return;
            }
        }
        else if (actor->unk78 & 0x100)
        {
            unk50 = static_cast<FieldClass1535B0*>(actor)->unk310;
        }
        else
        {
            unk50 = actor->unk80;
        }

        unk69_1 = 1;
    }

    FieldClass155780::update();
}

void func_0027A550(FieldState2A550* object, u32 value14, const FieldSource2A550* source,
                   const void* data, u32 value18, u32 value28, u32 value2c, u32 value30)
{
    object->unk14 = value14;
    object->unk54 = source->unk70;
    object->unk18 = value18;
    object->unk28 = value28;
    object->unk2c = value2c;
    object->unk30 = value30;

    if (data != 0)
    {
        memcpy_guess(object->unk58, data, 0x10);
    }
    else
    {
        memset_guess(object->unk58, 0, 0x10);
    }

    object->unk68 = 0;
    object->unk69_0 = 1;
}

/** @brief Look up the named entry once the scene has a model, then run the base update. */
void FieldClass1556C0::update()
{
    if (!unk69_1)
    {
        if (!unk50 && unk58[0])
        {
            FieldClass150F90* current = g_field_context_ref->context->unk08->current_object;

            if (!current)
            {
                return;
            }

            if (!current->unk7c)
            {
                return;
            }

            unk50 = lib_find_named_entry(static_cast<const LibEntryManager*>(current->unk7c), unk58);

            if (!unk50)
            {
                lib_object_detach_owner(this);
                func_001DD7B0();
                return;
            }
        }

        unk69_1 = 1;
    }

    FieldClass155780::update();
}

/** @brief Stop the sound: clear bit 3 at 0x4C, set the state to -3 and clear the lookup flag. */
void FieldClass1556C0::func_slot24()
{
    unk4c_3 = 0;
    unk24 = -3;
    unk69_1 = 0;
}

void func_0027A6F0(FieldState2A550* object, u32 value14, u32 value50,
                   const void* data, u32 value18, u32 value28, u32 value2c, u32 value30)
{
    object->unk14 = value14;
    object->unk18 = value18;
    object->unk28 = value28;
    object->unk2c = value2c;
    object->unk30 = value30;

    if (data != 0)
    {
        memcpy_guess(object->unk58, data, 0x10);
    }
    else
    {
        memset_guess(object->unk58, 0, 0x10);
    }

    object->unk68 = 0;
    object->unk50 = value50;
    object->unk69_0 = 1;
}

/**
 * @brief Keep the object on its segment at the point nearest the camera's target, clamped to 300 units from the camera.
 */
void FieldClass1556F0::update()
{
    const FieldVec4A* point;
    FieldClass152410* camera = static_cast<FieldClass152410*>(g_field_context_ref->context->unk14);
    FieldClass1514D0& eye = camera->unk30;
    FieldClass151460& focus = camera->unk250;
    point = &eye.unk10;
    const FieldVec4A* target = &focus.unk10;
    FieldVec4A offset;
    FieldVec4A closest;
    FieldVec4A axis;
    FieldVec4A from_start;
    FieldVec4A from_end;
    offset.x = target->x - point->x;
    offset.y = target->y - point->y;
    offset.z = target->z - point->z;
    offset.w = target->w;
    FieldVec4A length;
    FieldVec4A dot;
    FieldVec4A end_dot;
    vu0_length_xyz(&length, &offset);
    float distance = length.x;

    if (distance < 300.0f)
    {
        point = target;
    }
    else
    {
        vu0_add_scaled_xyz(&offset, &offset, point, 300.0f / distance);
    }

    vu0_project_on_segment(&unk280[0], &unk280[1], point);
    vu0_store_segment_projection(&closest, &axis, &from_start, &from_end);
    vu0_dot_xyz(&dot, &axis, &from_start);

    if (dot.x < 0.0f)
    {
        closest = reinterpret_cast<const FieldVec4A&>(unk280[0]);
    }
    else
    {
        vu0_dot_xyz(&end_dot, &axis, &from_end);

        if (end_dot.x > 0.0f)
        {
            closest = reinterpret_cast<const FieldVec4A&>(unk280[1]);
        }
    }

    closest.w = 1.0f;
    unk60.set_translation_vector(reinterpret_cast<const LibVector4*>(&closest));
    unk60.update_transform_matrix();
    FieldClass155780::update();
}

void func_0027A9A0(FieldState27A9A0* object, u32 value14,
                   const FieldQword27A9A0* first, const FieldQword27A9A0* second,
                   u32 value18, u32 value28, u32 value2c, u32 value30)
{
    object->unk28 = value28;
    object->unk2c = value2c;
    object->unk30 = value30;
    object->unk14 = value14;
    object->unk18 = value18;
    object->unk280 = *first;
    object->unk290 = *second;
}

/**
 * @brief Place the sound object's transform and store its operand words.
 * @param object Sound object to initialize.
 * @param value14 Word stored at offset 0x14.
 * @param position Position passed to the embedded transform.
 * @param value18 Word stored at offset 0x18.
 * @param value28 Word stored at offset 0x28.
 * @param value2c Word stored at offset 0x2C.
 * @param value30 Word stored at offset 0x30.
 */
void func_0027A9D0(FieldClass152740* object, u32 value14, const FieldVec4A* position, u32 value18, u32 value28,
                   u32 value2c, u32 value30)
{
    object->unk60.set_translation_vector(reinterpret_cast<const LibVector4*>(position));
    object->unk28 = value28;
    object->unk2c = value2c;
    object->unk30 = value30;
    object->unk14 = value14;
    object->unk18 = value18;
}

/** Resource section 4 viewed for the sound effect volume percentage. */
struct FieldSoundVolumeSection
{
    u8 unk00[0xC7E2];
    s16 unkC7E2;
};

/**
 * @brief Start the sound selected by offset 0x18 on the object at offset 0x50.
 * @return True when a sound was started.
 */
bool FieldClass155750::func_slot1c()
{
    s32 level = unk28;
    s32 volume =
        level * reinterpret_cast<FieldSoundVolumeSection*>(resident_find_entry(resident_get_entry_table(resident_get_system()), 4))->unkC7E2 /
        100;
    LibTransform* transform = static_cast<LibTransform*>(unk50);

    if (transform && !transform->matrix_ready)
    {
        transform->update_transform_matrix();
    }

    if (unk18 & 0xFF000000)
    {
        s32 kind;
        s32 number;
        u8* data;

        if (!find_sound_data(&kind, &number, &data))
        {
            return 0;
        }

        if (kind == 1)
        {
            if (reinterpret_cast<FieldClass1557B0*>(g_field_context_ref->context->unk58)->test_unk1e8())
            {
                return 0;
            }

            unk24 = resident_sound_play_at(g_sound, number, static_cast<ResidentSoundEmitter*>(unk50), 7, unk30, volume, unk2c);
        }
        else
        {
            unk24 = resident_sound_play_data_at(g_sound, data, static_cast<ResidentSoundEmitter*>(unk50), unk30, volume, unk2c, 0);
        }
    }
    else
    {
        unk24 = resident_sound_play_at(g_sound, unk18, static_cast<ResidentSoundEmitter*>(unk50), 0, unk30, volume, unk2c);
    }

    return 1;
}

/** @brief Release the object at offset 0x50 and update the state bits at offset 0x4C. */
void FieldClass155750::func_slot20()
{
    if (unk50 != 0)
    {
        resident_sound_iclear_target(g_sound, reinterpret_cast<ResidentSoundEmitter*>(unk50));
        unk50 = 0;
    }

    if (unk4c_5 == 0)
    {
        unk4c_0 = 1;
    }
    else
    {
        unk4c_3 = 1;
    }
}

/** @brief Update the object's sound. */
void FieldClass155780::update()
{
    if (unk4c_0)
    {
        if (unk24 > -1)
        {
            if (!unk4c_1)
            {
                resident_sound_stop(g_sound, unk24, 0);
                unk4c_1 = 1;
            }

            if (resident_sound_is_active(g_sound, unk24))
            {
                return;
            }
        }

        unk24 = -1;
        unk4c_0 = false;
        unk4c_1 = false;
        lib_object_detach_owner(this);
        func_001DD7B0();
        return;
    }

    if (unk4c_3)
    {
        if (unk24 > -1)
        {
            if (resident_sound_stop(g_sound, unk24, 0))
            {
                unk24 = -1;
            }
            else if (!resident_sound_is_active(g_sound, unk24))
            {
                unk24 = -1;
                lib_object_detach_owner(this);
                func_001DD7B0();
                return;
            }
        }

        return;
    }

    if (unk4c_4)
    {
        if (unk24 == -2 || (unk24 > -1 && !resident_sound_is_active(g_sound, unk24)))
        {
            unk24 = -1;
            lib_object_detach_owner(this);
            func_001DD7B0();
            return;
        }
    }

    if ((unk24 == -1 || unk24 == -3) && !unk4c_0)
    {
        if (unk20 <= 0.0f)
        {
            s32 saved = unk30;

            if (unk24 == -3)
            {
                unk30 = 0x78;
            }

            bool started = func_slot1c();
            unk30 = saved;

            if (!started)
            {
                unk24 = -1;
                return;
            }

            if (unk24 <= 0)
            {
                lib_object_detach_owner(this);
                func_001DD7B0();
                return;
            }

            unk4c_4 = 1;
        }
        else
        {
            unk20 -= g_frame_ticks;
        }
    }

    if (unk4c_2)
    {
        if (unk48 > 0)
        {
            unk48--;
            return;
        }

        if (unk24 > -1)
        {
            resident_sound_set_voice_volume(g_sound, unk24, unk38, unk40, 0);
            resident_sound_voice_command_1(g_sound, unk24, unk44, unk40);
            resident_sound_voice_command_5(g_sound, unk24, unk3c, unk40);
            unk4c_2 = false;
        }
    }
}

/** Sound number and data offset in a field sound bank. */
struct FieldSoundBankEntry
{
    u32 number;
    u32 offset;
};

/** Field sound bank ("ESP" resource), sorted by sound number. */
struct FieldSoundBank
{
    u32 count;
    u8 unk04[4];
    FieldSoundBankEntry entries[1];
};

// TODO: Only level 4 keeps the entry offset from the search for the data lookup after it, like the game does.
#pragma push
#pragma optimization_level 4
/**
 * @brief Split offset 0x18 into a sound kind and number, and find the field's data for kind other than 1.
 * @param kind Receives the kind from the top byte.
 * @param number Receives the number from the low 24 bits, then the found entry's index.
 * @param data Receives the found entry's sound data.
 * @return 1 when the sound can be played, otherwise 0.
 */
s32 FieldClass155780::find_sound_data(s32* kind, s32* number, u8** data)
{
    *kind = (unk18 & 0xFF000000) >> 24;
    *number = unk18 & 0xFFFFFF;

    if (*kind == 1)
    {
        return 1;
    }

    ResidentContext* context = g_field_context_ref->context;

    if (!context->unk08)
    {
        return 0;
    }

    if (!context->unk08->unkf5_5)
    {
        return 0;
    }

    FieldResourceList14* list = context->unk2c;
    FieldResourceListNode* node = &list->unk14;

    for (;;)
    {
        node = node->next;

        if (&list->unk14 == node)
        {
            break;
        }

        FieldResourceListEntry* entry = reinterpret_cast<FieldResourceListEntry*>(node);

        if (entry->unk1c != 0x505345)
        {
            continue;
        }

        // The game aligns the entry's data twice.
        FieldSoundBank* bank = reinterpret_cast<FieldSoundBank*>((((entry->unk14 + 0x7F) & ~0x7F) + 0x7F) & ~0x7F);

        if (!bank)
        {
            continue;
        }

        s32 step = bank->count >> 1;
        s32 index = step;
        s32 tries = 0;
        u32 target = *number;

        for (;;)
        {
            u32 key = bank->entries[index].number;

            if (target == key)
            {
                break;
            }

            step /= 2;

            if (step == 0)
            {
                tries++;
                step = 1;

                if (tries >= 9)
                {
                    break;
                }
            }

            if (key < target)
            {
                index += step;
            }
            else
            {
                index -= step;
            }
        }

        if (tries < 9)
        {
            *number = index;
            *data = reinterpret_cast<u8*>(bank) + bank->entries[index].offset;
            return 1;
        }
    }

    return 0;
}
#pragma pop

/**
 * @brief Start the sound selected by offset 0x18 at the volume at offset 0x28.
 * @return True when a sound was started.
 */
bool FieldClass155780::func_slot1c()
{
    s32 level = unk28;
    s32 volume =
        level * reinterpret_cast<FieldSoundVolumeSection*>(resident_find_entry(resident_get_entry_table(resident_get_system()), 4))->unkC7E2 /
        100;

    if (unk18 & 0xFF000000)
    {
        s32 kind;
        s32 number;
        u8* data;

        if (!find_sound_data(&kind, &number, &data))
        {
            return 0;
        }

        if (kind == 1)
        {
            if (reinterpret_cast<FieldClass1557B0*>(g_field_context_ref->context->unk58)->test_unk1e8())
            {
                return 0;
            }

            unk24 = resident_sound_play(g_sound, number, 7, unk30, volume, unk34, unk2c);
        }
        else
        {
            unk24 = resident_sound_play_data(g_sound, data, unk30, volume, unk34, unk2c, 0);
        }
    }
    else
    {
        unk24 = resident_sound_play(g_sound, unk18, 0, unk30, volume, unk34, unk2c);
    }

    return 1;
}

void func_0027B2A0(FieldState27B2A0* object, u32 value14, u32 value18,
                   u32 value28, u32 value34, u32 value2c, u32 value30)
{
    object->unk14 = value14;
    object->unk18 = value18;
    object->unk28 = value28;
    object->unk34 = value34;
    object->unk2c = value2c;
    object->unk30 = value30;
}

/** Owner of a FieldClass155780 list whose sentinel starts at offset 0x14. */
struct FieldSoundList27B2C0
{
    u8 unk00[0x14];
    FieldClass150060 head;
};

/**
 * @brief Run slot 0x24 on every listed object.
 * @param object Owner of the list.
 */
extern "C" void func_0027B2C0(ResidentContextObject58* object)
{
    FieldSoundList27B2C0* list = reinterpret_cast<FieldSoundList27B2C0*>(object);
    FieldClass150060* node = &list->head;

    for (;;)
    {
        node = node->unk08;

        if (&list->head == node)
        {
            break;
        }

        static_cast<FieldClass155780*>(node)->func_slot24();
    }
}

/** @brief Clear state bit 3 and set the handle to -3. */
void FieldClass155780::func_slot24()
{
    unk4c_3 = 0;
    unk24 = -3;
}

/** Partial list node with a flag byte at offset 0x4C. */
struct FieldNode27B350
{
    u8 unk00[8];
    FieldNode27B350* next;
    u8 unk0c[0x40];
    u8 unk4c_0 : 1;
    u8 unk4c_1_2 : 2;
    u8 unk4c_3 : 1;
    u8 unk4c_4_7 : 4;
};

/** Partial owner of a node list whose sentinel starts at offset 0x14. */
struct FieldList27B350
{
    u8 unk00[0x14];
    FieldNode27B350 head;
};

/**
 * @brief Set bit 3 of the flag byte on every listed node.
 * @param object Owner of the list.
 */
extern "C" void func_0027B350(FieldList27B350* object)
{
    FieldNode27B350* node = &object->head;

    while (1)
    {
        node = node->next;

        if (&object->head == node)
        {
            break;
        }

        node->unk4c_3 = 1;
    }
}

void func_0027B390(ResidentContextObject58* object, u32 value, s32 force)
{
    if (value != object->unk1e4 || force != 0)
    {
        object->unk1ea_4 = 1;
        object->unk1e4 = value;
    }
}

/** Music number paired with the sound bank it plays from. */
struct FieldMusicBank
{
    s32 music;
    s32 bank;
};

extern FieldMusicBank D_30DF00[];

/**
 * @brief Find the sound bank a music number plays from.
 * @param music Music number.
 * @return The bank, or -1 when the number isn't listed.
 */
static inline s32 find_music_bank(s32 music)
{
    FieldMusicBank* entry = 0;

    for (s32 i = 0; (i < D_30DF00[i].music) != -1; i++)
    {
        if (music == D_30DF00[i].music)
        {
            entry = &D_30DF00[i];
            break;
        }
    }

    return entry == 0 ? -1 : entry->bank;
}

/**
 * @brief Request a music track and switch to the sound bank the track needs.
 * @param list List holding the music state.
 * @param music Music number; negative values are ignored.
 * @param second Second request value; negative values are ignored.
 */
void func_0027B3D0(FieldClass1557B0* list, s32 music, s32 second)
{
    if (music < 0 || second < 0)
    {
        return;
    }

    list->cue_count = 1;
    list->cues[0].music = music;
    list->cues[0].second = second;
    s32 bank = find_music_bank(list->cues[0].music);

    if (bank != -1)
    {
        resident_sound_switch_bank(g_sound, bank);
        list->unk1ea_5 = 1;
    }
}

/**
 * @brief Read a text's music cues and switch to the sound bank of the first valid one.
 * @param list List receiving the cues and their count.
 * @param slot Resource slot of the text.
 * @param key Key of the text in the slot.
 */
void func_0027B4C0(FieldClass1557B0* list, s32 slot, u32 key)
{
    list->cue_count = func_465100(g_field_runtime, slot, key, reinterpret_cast<u8*>(list->cues));
    s32 bank = -1;

    for (s32 i = 0; i < list->cue_count; i++)
    {
        if (list->cues[i].music < 0 || list->cues[i].second < 0)
        {
            continue;
        }

        bank = find_music_bank(list->cues[i].music);
        break;
    }

    if (bank != -1)
    {
        resident_sound_switch_bank(g_sound, bank);
        list->unk1ea_5 = 1;
    }
}

/** Partial list node with a signed word at offset 0x24. */
struct FieldNode27B5F0
{
    u8 unk00[8];
    FieldNode27B5F0* next;
    u8 unk0c[0x18];
    s32 unk24;
};

/** Partial owner of a node list whose sentinel starts at offset 0x14. */
struct FieldList27B5F0
{
    u8 unk00[0x14];
    FieldNode27B5F0 head;
};

/**
 * @brief Test whether any listed node has a non-negative word at offset 0x24.
 * @param object Owner of the list.
 * @return One when such a node exists, otherwise zero.
 */
extern "C" s32 func_0027B5F0(const FieldList27B5F0* object)
{
    const FieldNode27B5F0* node = &object->head;

    while (1)
    {
        node = node->next;

        if (&object->head == node)
        {
            break;
        }

        s32 waiting = node->unk24 <= -1;

        if (!waiting)
        {
            return 1;
        }
    }

    return 0;
}

/** Listed object with kind flags and a key at offset 0x54 or 0x270, depending on its kind. */
struct FieldKeyedNode27B640
{
    u8 unk00[8];
    FieldKeyedNode27B640* next;
    u8 unk0c[0x10];
    u32 kind_flags;
    u8 unk20[0x2C];
    u8 unk4c_0 : 1;
    u8 unk4c_1_7 : 7;
    u8 unk4d[7];
    s32 key54;
    u8 unk58[0x218];
    s32 key270;
};

/** Partial owner of a keyed node list whose sentinel starts at offset 0x14. */
struct FieldKeyedList27B640
{
    u8 unk00[0x14];
    FieldKeyedNode27B640 head;
};

/**
 * @brief Mark every listed object whose key matches.
 * @param object Object table.
 * @param key Key to match.
 */
void func_0027B640(ResidentContextObject58* object, s32 key)
{
    FieldKeyedList27B640* list = reinterpret_cast<FieldKeyedList27B640*>(object);
    FieldKeyedNode27B640* node = &list->head;

    for (;;)
    {
        node = node->next;

        if (&list->head == node)
        {
            break;
        }

        if (node->kind_flags & 2)
        {
            if (key == node->key54)
            {
                node->unk4c_0 = 1;
            }
        }
        else if (node->kind_flags & 8)
        {
            if (key == node->key270)
            {
                node->unk4c_0 = 1;
            }
        }
    }
}

/**
 * @brief Set bit 0 of the flag byte on every listed node.
 * @param object Owner of the list.
 */
extern "C" void func_0027B6D0(FieldList27B350* object)
{
    FieldNode27B350* node = &object->head;

    while (1)
    {
        node = node->next;

        if (&object->head == node)
        {
            break;
        }

        node->unk4c_0 = 1;
    }
}

/**
 * @brief Test the state byte of the receiver's attached object.
 * @param object Field-context object to inspect.
 * @return One when the attachment exists and its byte at +0x15 is 5.
 */
s32 func_0027B710(ResidentContextObject58* object)
{
    ResidentContextAttachment* attachment = object->unk1c8;

    if (attachment == 0)
    {
        return 0;
    }

    if (attachment->unk15 == 5)
    {
        return 1;
    }

    return 0;
}

/**
 * @brief Stop the music if it's playing, then ask the music loader to remove itself and forget it.
 * @param list List holding the loader.
 */
void func_0027B740(FieldClass1557B0* list)
{
    list->release_music_loader();
}

/** Music file table entry. */
struct FieldMusicFile
{
    u16 unk00;
    u16 file_key;
};

extern "C" FieldMusicFile D_143BFC[];

/**
 * @brief Start loading a music track unless it's the one already loaded, replacing the current music loader.
 * @param list Sound list holding the music loader.
 * @param index Music table index, below 90.
 */
void func_0027B7D0(FieldClass1557B0* list, s32 index)
{
    if (index < 90)
    {
        s32 file_key = D_143BFC[index].file_key;
        FieldClass15B040* loader = static_cast<FieldClass15B040*>(list->music_loader);

        if (loader)
        {
            if (file_key == loader->requests->file_key)
            {
                return;
            }

            loader->unk34_0 = 1;
            list->music_loader->request_removal();

            if (list->music_playing)
            {
                list->music_playing = 0;
                list->music_stopped = 1;
                resident_sound_stop_music(g_sound, 0, -1);
            }
        }

        list->music_loader = new FieldClass15B040;
        FieldResourceLoader* created = list->music_loader;

        if (created->unk30_0)
        {
            if (created->requests != 0)
            {
                delete[] created->requests;
            }

            created->requests = new (0) FieldResourceRequest[1];
        }
        else
        {
            void* previous_heap = resident_exchange_allocation_heap(g_field_context_ref->context->unk6c);

            if (created->requests != 0)
            {
                delete[] created->requests;
            }

            created->requests = new (0) FieldResourceRequest[1];
            resident_exchange_allocation_heap(previous_heap);
        }

        created->request_capacity = 1;
        field_append_resource_request(list->music_loader, file_key, 4);
        static_cast<FieldResourceLoaderList*>(g_field_context_ref->context->unk30)->insert(list->music_loader);
    }
}

void func_0027BAF0(FieldState2BAF0* object, u32 value, s32 unused)
{
    object->unk1cc = value;
    object->unk1e8 = 1;
}

/**
 * @brief Report whether a voice request is playing or waiting.
 * @param list List holding the requests.
 * @param index Request slot.
 * @return 1 while playing, 2 while waiting, otherwise 0.
 */
s32 func_0027BB00(FieldClass1557B0* list, s8 index)
{
    FieldVoiceRequest* request = &list->requests[index];

    if (request->unk1c_2)
    {
        return 1;
    }

    return request->unk1c_0 ? 2 : 0;
}

/**
 * @brief Report a voice request's playback state.
 * @param list List holding the requests.
 * @param index Request slot.
 * @return The voice level state while playing, -1 for a free slot, otherwise 0.
 */
s32 func_0027BB50(FieldClass1557B0* list, s8 index)
{
    // TODO: the game narrows each returned state to a signed byte; I think the original kept them as s8 somewhere.
    FieldVoiceRequest* request = &list->requests[index];

    if (request->unk1c_2)
    {
        s32 level = resident_sound_get_voice_level(g_sound, request->voice, 0.0f);

        if (level == 0)
        {
            return 6;
        }

        if (level == 6)
        {
            s32 before = resident_sound_get_voice_level(g_sound, request->voice, -4.0f);
            s32 after = resident_sound_get_voice_level(g_sound, request->voice, 8.0f);

            if (((before > 0 && before <= 5) || before == 7) && ((after > 0 && after <= 5) || after == 7))
            {
                return static_cast<s8>(before);
            }
        }

        return static_cast<s8>(level);
    }

    return -static_cast<s8>(!request->unk1c_0);
}

/**
 * @brief Stop and free one voice request, or all of them.
 * @param list List holding the requests.
 * @param index Request slot, or -1 for all slots.
 */
void func_0027BC80(FieldClass1557B0* list, s8 index)
{
    if (index < 0)
    {
        if (index != -1)
        {
            return;
        }

        for (s32 i = 0; i < 8; i++)
        {
            FieldVoiceRequest* request = &list->requests[i];

            if (request->voice != -1)
            {
                resident_sound_stop(g_sound, request->voice, 0);
            }

            request->unk1c_2 = false;
            request->unk1c_0 = false;
            request->voice = -1;
        }

        resident_sound_free_read_ahead(g_sound);
        return;
    }

    FieldVoiceRequest* request = &list->requests[index];

    if ((request->unk1c_0 || request->unk1c_2) && request->voice != -1)
    {
        resident_sound_stop(g_sound, request->voice, 0);
        resident_sound_free_read_ahead_voice(g_sound, request->unk0c);
    }

    request->unk1c_0 = false;
    request->unk1c_2 = false;
    request->voice = -1;
}

/**
 * @brief Queue a voice request in the next slot of the ring and switch to its sound bank.
 * @param list List holding the requests.
 * @param number Sound number, also the music number whose bank is needed.
 * @param second Value stored at offset 0x0C.
 * @param third Value stored at offset 0x10.
 * @param fourth Value stored at offset 0x1A.
 * @param attachment Attached object, or null.
 * @param flag Nonzero to set bit 1 of the request flags.
 * @return The request slot, or -1 when the number has no sound bank.
 */
s32 func_0027BDD0(FieldClass1557B0* list, s32 number, s32 second, s32 third, s32 fourth, void* attachment, u32 flag)
{
    s32 slot = list->next_request++;
    FieldVoiceRequest* request = &list->requests[slot];

    if (list->next_request >= 8)
    {
        list->next_request = 0;
    }

    s32 bank = find_music_bank(number);

    if (bank == -1)
    {
        return -1;
    }

    resident_sound_switch_bank(g_sound, bank);
    request->unk1c_0 = 1;
    request->unk1c_2 = false;
    request->unk1c_1 = flag != 0;
    request->attachment = attachment;
    request->number = number;
    request->unk0c = second;
    request->unk10 = third;
    request->unk1a = fourth;
    request->unk18 = 0;
    request->unk14 = 0x40;
    return slot;
}

FieldLookupNode2BF70* func_0027BF70(FieldLookupList2BF70* object, u32 key)
{
    FieldLookupNode2BF70* node = &object->head;
    FieldLookupNode2BF70* head = node;

    while (1)
    {
        node = node->next;

        if (node == 0)
        {
            break;
        }

        if (head == node)
        {
            break;
        }

        if (key == node->unk14)
        {
            return node;
        }
    }

    return 0;
}

/**
 * @brief Run slot 0x24 on every listed object, reading each link before the call.
 * @param object Owner of the list.
 */
extern "C" void func_0027BFC0(ResidentContextObject58* object)
{
    FieldSoundList27B2C0* list = reinterpret_cast<FieldSoundList27B2C0*>(object);
    FieldClass150060* node = list->head.unk08;

    for (;;)
    {
        FieldClass150060* current = node;

        if (current == 0)
        {
            break;
        }

        if (&list->head == current)
        {
            break;
        }

        node = node->unk08;
        static_cast<FieldClass155780*>(current)->func_slot24();
    }
}

/**
 * @brief Run the shutdown hook on each object in the retained list.
 * @param object Owner of the list.
 */
void func_0027C020(ResidentContextObject58* object)
{
    FieldSoundList27B2C0* list = reinterpret_cast<FieldSoundList27B2C0*>(object);
    FieldClass150060* node = list->head.unk08;

    for (;;)
    {
        FieldClass150060* current = node;

        if (current == 0)
        {
            break;
        }

        if (&list->head == current)
        {
            break;
        }

        node = node->unk08;
        static_cast<FieldClass155780*>(current)->func_slot20();
    }
}

/** @brief Set state bit 0, or state bit 3 when bit 5 is set. */
void FieldClass155780::func_slot20()
{
    if (!unk4c_5)
    {
        unk4c_0 = 1;
    }
    else
    {
        unk4c_3 = 1;
    }
}

/** Sound list entry with its id, sound handle and play parameters. */
struct FieldSoundNode27C0D0
{
    u8 unk00[8];
    FieldSoundNode27C0D0* next;
    u8 unk0c[8];
    s32 id;
    u8 unk18[0xC];
    s32 sound;
    u8 unk28[0x10];
    u32 first;
    u32 second;
    u32 third;
    u32 mode;
    s32 state;
    u8 unk4c_0_1 : 2;
    u8 unk4c_2 : 1;
    u8 unk4c_3_7 : 5;
};

/** Owner of a sound entry list whose sentinel starts at offset 0x14. */
struct FieldSoundEntries27C0D0
{
    u8 unk00[0x14];
    FieldSoundNode27C0D0 head;
};

/**
 * @brief Update the selected entry with four caller values.
 * @param context Resident entry collection.
 * @param id Selected entry identifier.
 * @param first First value to store.
 * @param mode Mode value to store.
 * @param second Second value to store.
 * @param third Third value to store.
 */
void func_0027C0D0(void* context, s32 id, u32 first, u32 mode, u32 second, u32 third)
{
    FieldSoundEntries27C0D0* entries = static_cast<FieldSoundEntries27C0D0*>(context);
    FieldSoundNode27C0D0* node = &entries->head;

    for (;;)
    {
        node = node->next;

        if (&entries->head == node)
        {
            break;
        }

        if (id == node->id)
        {
            node->first = first;
            node->mode = mode;
            node->second = second;
            node->third = third;
            node->unk4c_2 = 1;
            node->state = 5;
            break;
        }
    }
}

/**
 * @brief Stop the sound of the selected entry.
 * @param context Resident entry collection.
 * @param id Selected entry identifier.
 * @param extra Passed on to the sound stop.
 */
void func_0027C130(void* context, s32 id, u32 extra)
{
    FieldSoundEntries27C0D0* entries = static_cast<FieldSoundEntries27C0D0*>(context);
    FieldSoundNode27C0D0* node = &entries->head;

    for (;;)
    {
        node = node->next;

        if (&entries->head == node)
        {
            break;
        }

        if (id == node->id)
        {
            resident_sound_stop(g_sound, node->sound, extra);
            break;
        }
    }
}

/**
 * @brief Start moving the receiver's level at offset 0x1D0 toward a target.
 * @param object Field-context object holding the level.
 * @param target Level to reach.
 * @param duration Requested duration; raised to at least one, and lengthened when the rate would pass 2000.
 */
void func_0027C180(ResidentContextObject58* object, float target, float duration)
{
    float rate = target - object->unk1d0;

    rate = ee_abs(rate);

    if (duration < 1.0f)
    {
        duration = 1.0f;
    }

    rate /= duration;

    if (rate > 2000.0f)
    {
        duration *= rate / 2000.0f;
    }

    object->unk1d8 = duration;
    object->unk1dc = target;
    object->unk1d4 = (target - object->unk1d0) / duration;
}

/**
 * @brief Give the object the next order after the last listed object with the same key, then append it.
 * @param object Object to append.
 * @param kind List kind, or DEFAULT_NODE_KIND to use the node's virtual kind.
 */
void FieldClass1557B0::append_node(void* object, s32 kind)
{
    FieldOrderedNode1557B0* added = static_cast<FieldOrderedNode1557B0*>(object);
    float last = -1.0f;
    FieldOrderedNode1557B0* node = reinterpret_cast<FieldOrderedNode1557B0*>(&sentinel);

    for (;;)
    {
        node = node->next;

        if (reinterpret_cast<FieldOrderedNode1557B0*>(&sentinel) == node)
        {
            break;
        }

        if (node->key == added->key && node->unk24 <= -1 && !(node->order <= last))
        {
            last = node->order;
        }
    }

    if (last != -1.0f)
    {
        added->order = last + 1.0f;
    }

    LibUpdateList::append_node(object, kind);
}

/**
 * @brief Return the field's name and flag section in the resident save data.
 * @return Name section.
 */
static inline FieldNameSection* field_name_section()
{
    return (FieldNameSection*)resident_find_entry(resident_get_entry_table(resident_get_system()), 4);
}

/** @brief Run the music, voice and volume state machines, then update the attached nodes. */
void FieldClass1557B0::update()
{
    if (unk1ea_4)
    {
        if (resident_sound_set_reverb(g_sound, unk1e4))
        {
            unk1ea_4 = 0;
        }
        else
        {
            return;
        }
    }

    if (unk1ea_0 && !unk1e8)
    {
        music_playing = 0;

        if (!music_stopped && resident_sound_is_music_playing(g_sound, -1))
        {
            resident_sound_stop_music(g_sound, unk1c0, -1);
            music_stopped = 1;
        }
        else
        {
            unk1ea_0 = 0;

            if (music >= 0)
            {
                if (!resident_sound_play_music(g_sound, music, 1, unk1c4, 0))
                {
                    unk1ea_0 = 1;
                }
            }
            else if (music == -2 && music_loaded())
            {
                if (!resident_sound_load_bank(g_sound, (const void*)music_loader->requests->buffer_address(), 1, unk1c4))
                {
                    unk1ea_0 = 1;
                }
                else
                {
                    music_playing = 1;
                }
            }
        }
    }
    else if (unk1e0 > 0.0f)
    {
        unk1e0 -= g_frame_ticks;
    }

    if (unk1ea_2 && resident_sound_start_pending_music(g_sound, unk1c4))
    {
        music = unk1b8;
        unk1ea_2 = 0;
    }

    for (s32 i = 0; i < 8; i++)
    {
        FieldVoiceRequest* request = &requests[i];

        if (request->unk1c_0 && !unk1ea_5)
        {
            float delay = 0.0f;
            LibSystemSettings* settings = field_system_settings();

            if (resident_sound_count_bank_entries(g_sound))
            {
                if (field_voice_mode(settings) != 2)
                {
                    s32 volume = field_name_section()->unkC7E4 * 127 / 100;

                    if (request->unk1c_1 && request->attachment)
                    {
                        request->voice = resident_sound_play_voice_at(
                            g_sound, request->unk0c, (ResidentSoundEmitter*)request->attachment, 0, volume, 0);
                    }
                    else
                    {
                        request->voice = resident_sound_play_voice_number(g_sound, request->unk0c, 0, volume, request->unk14, 0);
                    }
                }

                u32 length;
                resident_sound_get_bank_entry(g_sound, request->unk0c, &length);
                length <<= 11;
                float frames = request->unk10 + 3;
                float seconds = (s32)length / 13714.286f;
                request->unk1c_0 = 0;
                request->unk1c_2 = 1;
                request->unk18 = 0;
                delay = seconds / (float)(s32)frames;
            }

            if ((field_voice_mode(settings) == 1 || field_voice_mode(settings) == 3) && request->unk1a != -1 && delay != 0.0f)
            {
                if (!request->unk1c_0)
                {
                    if (delay < 1e-6f)
                    {
                        delay = 1e-6f;
                    }

                    reinterpret_cast<FieldClass151D40*>(g_field_context_ref->context->unk38)->set_window_text_delay(request->unk1a, delay);
                }
                else
                {
                    reinterpret_cast<FieldClass151D40*>(g_field_context_ref->context->unk38)->set_window_text_delay(request->unk1a, 1000000.0f);
                }
            }
        }

        if (request->voice != -1)
        {
            if (request->unk1c_2)
            {
                if (!resident_sound_is_active(g_sound, request->voice))
                {
                    request->unk1c_2 = 0;
                    request->unk1c_0 = 0;
                    request->voice = -1;
                    resident_sound_free_read_ahead_voice(g_sound, request->unk0c);
                }
                else
                {
                    request->unk18++;

                    if (request->unk18 > 0x708)
                    {
                        request->unk1c_2 = 0;
                        request->unk1c_0 = 0;

                        if (request->voice != -1)
                        {
                            resident_sound_stop(g_sound, request->voice, 0);
                        }

                        request->voice = -1;
                    }
                }
            }
        }
        else if (!request->unk1c_0)
        {
            request->unk1c_2 = 0;
        }
    }

    if (unk1e8 && !g_field_context_ref->context->unkde_1)
    {
        switch (unk1e8)
        {
        case 1:
            if (resident_sound_upload_file(g_sound, (const void*)(((u32)unk1cc + 0x7F) & ~0x7F), 7, false))
            {
                unk1e8 = 2;
            }

            break;
        case 2:
        {
            ResidentSound* sound = g_sound;
            resident_sound_update(sound, 0);

            if (!sound->state)
            {
                delete[] unk1cc;
                unk1cc = 0;
                unk1e8 = 0;
            }

            break;
        }
        }
    }

    if (unk1d8 > 0.0f)
    {
        unk1d8 -= g_frame_ticks;

        if (unk1d8 <= 0.0f)
        {
            unk1d0 = unk1dc;
            unk1d8 = 0.0f;
        }
        else
        {
            unk1d0 += unk1d4;
        }

        s32 scale = 0.01f * (unk1d0 * field_name_section()->unkC7E0);

        if (scale < 0)
        {
            scale = 0;
        }

        resident_sound_set_volume_scale(g_sound, scale);
    }

    if (unk1ea_5 && resident_sound_count_bank_entries(g_sound))
    {
        for (s32 i = 0; i < cue_count; i++)
        {
            if (cues[i].second >= 0)
            {
                resident_sound_read_ahead_voice(g_sound, cues[i].second);
            }
        }

        unk1ea_5 = 0;
    }

    static_cast<FieldClass1502A0&>(*this).update_nodes();
}

/**
 * @brief Apply the stored context identifier using the supplied transition value.
 * @param object Field-context object containing the identifier.
 * @param value Second transition value.
 */
void func_0027CB20(ResidentContextObject58* object, s32 value)
{
    func_0027CB50(reinterpret_cast<FieldClass1557B0*>(object), object->unk1bc, 0, value);
}

s32 func_0027CB50(FieldClass1557B0* list, s32 identifier, s32 first, s32 second)
{
    if (list->music == identifier)
    {
        return 0;
    }

    if (identifier != -2 && list->music_loader)
    {
        list->release_music_loader();
    }

    list->previous_music = list->music;
    list->music = identifier;
    FieldNameSection* section = (FieldNameSection*)resident_find_entry(resident_get_entry_table(resident_get_system()), 4);

    if (section->unkC7E0 == 0)
    {
        return 1;
    }

    list->unk1c0 = first;
    list->unk1c4 = second;
    list->unk1ea_0 = 1;
    list->music_stopped = 0;
    list->unk1ea_2 = 0;
    list->unk1e0 = 15.0f;
    return 1;
}

/** @brief Delete the listed objects, release the music loader and free the decode buffer. */
FieldClass1557B0::~FieldClass1557B0()
{
    func_001DD730();
    release_music_loader();

    if (unk1cc)
    {
        delete[] unk1cc;
        unk1cc = 0;
    }
}

FieldClass1557B0::FieldClass1557B0()
{
    music = -1;
    unk1b8 = -1;
    unk1ea_0 = 0;
    music_stopped = 0;
    unk1ea_2 = 0;
    music_playing = 0;
    unk1ea_4 = 0;
    unk1ea_5 = 0;
    unk1e8 = 0;
    unk1e0 = 0.0f;
    music_loader = 0;
    unk1cc = 0;
    unk1d0 = 100.0f;
    unk1d8 = 0.0f;
    unk1e4 = -1;
    cue_count = 0;
    next_request = 0;
}

/** @brief Destroy the object through its base chain. */
FieldClass1556C0::~FieldClass1556C0()
{
}

// TODO: Out of line in other units but inlined here, so it is only inline in this unit.
inline FieldClass152740::~FieldClass152740()
{
}

// TODO: Inlined into FieldClass1556F0's destructor; the out-of-line copy follows it.
/** @brief Destroy the object through its base chain. */
inline FieldClass155720::~FieldClass155720()
{
}

/** @brief Destroy the object through its base chain. */
FieldClass1556F0::~FieldClass1556F0()
{
}


/**
 * @brief Report this object's default list kind.
 * @return Always 2.
 */
s32 FieldClass1557B0::get_default_list_kind()
{
    return 2;
}

/** @brief Delete this object. */
void FieldClass1557B0::func_001DD7B0()
{
    delete this;
}

