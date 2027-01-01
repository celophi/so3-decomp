#include "align.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3454-00/battle_stage.h"
#include "overlays/3253-00/characters/ally_plan.h"
#include "overlays/3253-00/characters/base_polygon.h"
#include "overlays/3253-00/characters/battle_field.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_collision.h"
#include "overlays/3253-00/characters/character_element2.h"
#include "overlays/3253-00/characters/character_element3.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/enemies/giant_bat.h"
#include "overlays/3253-00/system/battle_init.h"
#include "overlays/3253-00/system/Init.h"
#include "overlays/3253-00/system/character_records.h"
#include "overlays/3454-00/battle_player_actor.h"

class BattleActor;
class BattleGeneralAttack;

struct Battle1E7F00Object15;
class Battle1E7F00Object6;
struct Battle26FE50Object2;
struct Battle270F90Object2;
struct Battle29FB00Object;
struct Battle2A2190Object2;
extern const char g_pack_text[];
extern const char g_data_utility_cpp_name[];

struct Battle1E7F00Object15
{
    u8 unk00[0x78];
    Battle1E7F00Object6* unk78[11];
    BattleIndexedDataBlock* unka4[11];
    s32 unkd0[1];
};

/**
 * @brief Check that a file is a pack of the known version.
 * @param file File.
 */
static inline void check_pack(const BattleIndexedDataBlock* file)
{
    const u16* version = &file->version;

    if (memcmp(file, g_pack_text, 4) != 0)
    {
        debug_report_error(43, g_data_utility_cpp_name, 0x186BA, 0, 0, 0, 0);
        debug_show_errors(g_display);
    }

    if (*version != 0)
    {
        debug_report_error(49, g_data_utility_cpp_name, 0x186BB, 0, 0, 0, 0);
        debug_show_errors(g_display);
    }
}

/**
 * @brief Count the entries of a pack.
 * @param file File.
 * @return Number of entries.
 */
static inline s32 count_entries(const BattleIndexedDataBlock* file)
{
    check_pack(file);
    return file->entry_count;
}

/** A pack and its number of entries. */
struct Battle1E7F00Reader
{
    BattleIndexedDataBlock* data;
    s32 count;

    /**
     * @brief Read from a pack.
     * @param value Pack.
     */
    void set(BattleIndexedDataBlock* value)
    {
        // TODO: My guess is that the pack came as an address here; the cast keeps its pointer apart from other checks.
        check_pack((const BattleIndexedDataBlock*)(u32)value);
        data = value;
        count = value->entry_count;
    }
};

class Battle1E7F00Object6
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(s32 value0, float value1, s32 value2, s32 value3);

    virtual void func_slot24();

    virtual void func_slot28();

    virtual void func_slot2C();

    virtual void func_slot30();

    virtual void func_slot34();

    virtual void func_slot38();

    virtual void func_slot3C();

    virtual void func_slot40();

    virtual void func_slot44();

    virtual void func_slot48();

    virtual void func_slot4C();

    virtual void func_slot50();

    virtual void func_slot54();

    virtual void func_slot58();

    virtual void func_slot5C();

    virtual void func_slot60();

    virtual void func_slot64();

    virtual void func_slot68();

    virtual void func_slot6C();

    virtual void func_slot70();

    virtual void func_slot74();

    virtual void func_slot78();

    virtual void func_slot7C();

    virtual void func_slot80();

    virtual void func_slot84();

    virtual void func_slot88();

    virtual void func_slot8C();

    virtual void func_slot90();

    virtual void func_slot94();

    virtual void func_slot98();

    virtual void func_slot9C();

    virtual s32 func_slotA0();

    virtual void func_slotA4();

    virtual void func_slotA8();

    virtual void func_slotAC();

    virtual void func_slotB0();

    virtual void func_slotB4();

    virtual void func_slotB8();

    virtual void func_slotBC();

    virtual void func_slotC0();

    virtual void func_slotC4();

    virtual void func_slotD4();

    u8 unk04[0x5C];
    FieldVec4A unk60;
    u8 unk70[0x180];
    u8 unk1f0[832];
    s8 unk530;
    u8 unk531[0x2];
    u8 unk533;
    u8 unk534[0x10];
    u8 was_strengthened : 1;
    u8 has_petrify_tint : 1;
    u8 has_poison_tint : 1;
    u8 has_freeze_tint : 1;
    u8 bit4 : 4;
    u8 slows_in_air;

    u8 is_ready;

    u8 touches_ground;

    u8 ignores_gravity;

    u8 skips_state_update;

    u8 has_vanished;

    u8 unk545_2;

    u8 aligns_to_model;

    u8 is_landing;

    u8 fades_when_blocking_view;

    u8 snaps_to_standing;

    u8 was_restarted;
    u8 unk546[0xB];
    s8 unk553;
    u8 unk554[0x4];
    u8 unk558;
    u8 unk559[0x13E];
    float unk698;
    u8 unk69c[0xC];
    float unk6a8;
    u8 unk6ac[0x61C];
    Battle1E7F00Reader unkcc0;
    u8 unkcc8[0x8C];
    s32 unkd54;
    u8 unkd58[0x4];
    BattleIndexedDataBlock* unkd5c[6];
    s32 unkd8c[6];
    Battle1E7F00Reader unkda4[6];
    u8 unkdd4[0x158];
    u8 unkf14;
    u8 unkf15[0x1F63];
    u8 unk2ea8;
    s8 unk2ea9;
    s8 unk2eaa;
};

u8 create_battle_model(void* object0, void* object1, void* object2, void* object3, void* object4, void* object5, s32 value6, s32 value7, s32 value8);

/**
 * @brief Find an entry in a table of offsets.
 * @param data Table, or null.
 * @param count Number of entries.
 * @param index Entry.
 * @return The entry, or null.
 */
// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
static inline void* find_entry(BattleIndexedDataBlock* data, s32 count, s32 index)
{
    if (data == 0)
    {
        return 0;
    }

    if (index < 0 || index >= count)
    {
        return 0;
    }

    // TODO: the two casts keep the pointer apart from the index; I haven't worked out what the original did.
    BattleIndexedDataBlock* table = (BattleIndexedDataBlock*)(s32)data;
    table = (BattleIndexedDataBlock*)(u32)table;
    s32 offset = table->entries[index].offset;

    if (offset == 0)
    {
        return 0;
    }

    return (u8*)data + offset;
}

/**
 * @brief Get the type of an entry in a table.
 * @param data Table, or null.
 * @param count Number of entries.
 * @param index Entry.
 * @return The type, or -1.
 */
static inline s32 entry_type(BattleIndexedDataBlock* data, s32 count, s32 index)
{
    if (data == 0)
    {
        return -1;
    }

    if (index < 0 || index >= count)
    {
        return -1;
    }

    return ((BattleIndexedDataEntry*)data)[index + 1].type;
}

/**
 * @brief Compute the checksum of the five status skill levels.
 * @param levels Encoded levels.
 * @return The checksum.
 */
static inline u32 levels_checksum(const u8* levels)
{
    u32 checksum = 0x8D3C43F9;

    for (s32 entry = 0; entry < 5; entry++)
    {
        checksum ^= levels[entry];
        checksum = checksum * 2 + 0x31;
    }

    return checksum;
}

/**
 * @brief Read a status skill level.
 * @param equipment Character's equipment.
 * @param index Skill.
 * @return The level, or zero when the checksum is wrong.
 */
static inline s32 reduced_level(LibCharacterEquipment* equipment, s32 index)
{
    const u8* levels = equipment->encoded_status_skill_levels;
    return equipment->status_skill_levels_checksum != levels_checksum(levels) ? 0 : levels[index] ^ 0x77;
}

/**
 * @brief Read a status skill level.
 * @param equipment Character's equipment.
 * @param index Skill.
 * @return The level, or zero when the checksum is wrong.
 */
static inline s32 status_skill_level(LibCharacterEquipment* equipment, s32 index)
{
    const u8* levels = equipment->encoded_status_skill_levels;

    if (equipment->status_skill_levels_checksum != levels_checksum(levels))
    {
        return 0;
    }

    return levels[index] ^ 0x77;
}

/**
 * @brief Give a character an animation.
 * @param character Character.
 * @param index Animation slot.
 * @param animation Animation data.
 */
static inline void set_animation(Battle1E7F00Object6* character, s32 index, BattleIndexedDataBlock* animation)
{
    // TODO: My guess is that a pointer to another class was used here; without the cast the slots get their own counters.
    character = (Battle1E7F00Object6*)(u32)character;
    character->unkda4[index].set(animation);
    character->unkd5c[index] = animation;
}

struct Battle1E17F0Object3
{
    u8 unk00[0x592];
    s16 action_count;
    u8 unk594[0x664];
    Battle1E17F0Object* actions[1];
};

/**
 * @brief Remember where each action record of an actor lies.
 * @param table Number of records, then the records.
 * @param actor Actor that the records belong to.
 */
static inline void register_action_data(const u8* table, Battle1E17F0Object3* actor)
{
    // TODO: My guess is that this was a method of the actor; the cast keeps the count's address inside the loop.
    actor = (Battle1E17F0Object3*)(u32)actor;
    s32 count = *(const s32*)table;
    table += 4;
    actor->action_count = count;

    for (s32 index = 0; index < count; index++)
    {
        Battle1E17F0Object* record = (Battle1E17F0Object*)table;
        actor->actions[record->number] = record;
        table += sizeof(Battle1E17F0Object);
    }
}

/**
 * @brief Set an actor up from its file: settings, model, motions, action records and place. A party member also
 *        gets the files of its six battle skills.
 * @param file The actor's file.
 * @param handle Block that the file lies in.
 * @param is_enemy Zero for a party member, one for an enemy.
 * @param index Index among the party members or enemies.
 * @param resource_id Character or enemy id; unused.
 * @param member_index Party member whose sounds are registered; -1 for an enemy.
 * @param copies_motions Whether the motions get a block of their own.
 */
void BattleSetup::set_up_actor(BattleIndexedDataBlock* file, s32 handle, s16 is_enemy, s32 index, s32 resource_id, s32 member_index,
                                s32 copies_motions)
{
    s32 j;
    s32 entry_count = count_entries(file);
    Battle1E7F00Object15* characters = (Battle1E7F00Object15*)app->characters;
    Battle1E7F00Object6* actor = characters->unk78[is_enemy == 0 ? index : index + member_count];
    read_actor_settings(this, (Battle1E5B90Object*)actor, (const u8*)find_entry(file, entry_count, 0), is_enemy);

    if (is_enemy == 1)
    {
        if (tallest_enemy_height < actor->unk698)
        {
            tallest_enemy_height = actor->unk698;
        }

        scale_enemy_for_difficulty((BattleActor*)actor);
    }

    load_model_data((Battle270F90Object2*)actor, find_entry(file, entry_count, 1), 1);
    create_battle_model(actor, g_battle->app->display, g_update_list, g_light_list, g_display_manager, g_renderer, 1, 2, 0);
    ((BattleEffectBody*)actor)->set_model_fog(app->camera->camera->fog_enabled);

    if (is_enemy == 0)
    {
        actor->unk60 = member_positions[member_slots[index]];
        ((BattleGiantBatActor*)actor)->turn_actor_to_angle(0.017453292f * (270.0f), 0.0f);
    }
    else
    {
        float z = field_front - field_depth / 10000.0f * enemy_positions[index].z;
        float x = field_left + field_width / 10000.0f * enemy_positions[index].x;
        FieldVec4A* position = &enemy_positions[index];
        position->x = x;
        position->z = z;
        position->w = 1.0f;
        actor->unk60 = enemy_positions[index];
        ((BattleGiantBatActor*)actor)->turn_actor_to_angle(enemy_angles[index], 0.0f);

        if (actor->unkf14 != 0)
        {
            actor->unk530 = 0;
            actor->ignores_gravity = 1;
            actor->skips_state_update = 1;
        }
        else if (actor->unk6a8 > 0.0f)
        {
            void* stage = app->stage_holder->stage;
            float height = 0.0f;
            ((BattleStage*)stage)->sample_ground_height(&enemy_positions[index], (float*)&height);
            enemy_positions[index].y = height - actor->unk6a8;
            actor->unk60 = enemy_positions[index];
            actor->unk533 = 1;
        }
    }

    s32 motions = (s32)find_entry(file, entry_count, 2);
    s32 motion_allocation = 0;

    if (copies_motions != 0)
    {
        s32 size = (s32)find_entry(file, entry_count, 3) - motions;
        motion_allocation = (s32)operator new[](size + 0x100, 2321, g_init_cpp_name);
        FlushCache(0);
        s32 source = motions;
        motions = align_128(motion_allocation);
        memcpy((void*)motions, (void*)source, size + 0x48);
    }

    if (is_enemy == 0)
    {
        s32 size = (s32)find_entry(file, entry_count, 3) - motions;
        s32 motion_copy = (s32)operator new[](size + 0x80, 2331, g_init_cpp_name);
        FlushCache(0);
        memcpy((void*)motion_copy, (void*)motions, size + 0x28);
        actor->unkd54 = motion_copy;
    }

    set_up_body_shapes((Battle26FE50Object2*)actor, (void*)motions, motion_allocation);
    BattleIndexedDataBlock* skill_files[6];

    for (s32 i = 5; i >= 0; i--)
    {
        skill_files[i] = 0;
    }

    if (is_enemy == 0)
    {
        for (s32 i = 0; i < 6; i++)
        {
            s32 id = actor->unkd8c[i];

            if (id > 0)
            {
                BattleIndexedDataBlock* skill_file = (BattleIndexedDataBlock*)unpacked_files[i + (loading_member * FILES_PER_MEMBER + LibBattleSetup::FILE_FIRST_MEMBER + 1)];

                if (skill_file != 0)
                {
                    skill_files[i] = skill_file;
                }
                else
                {
                    for (j = 0; j < 6; j++)
                    {
                        if (id == actor->unkd8c[j])
                        {
                            skill_files[i] = skill_files[j];
                            break;
                        }
                    }
                }
            }
        }
    }

    s32 motion_count = 0;

    for (s32 i = 0; i < entry_count; i++)
    {
        s32 type = entry_type(file, entry_count, i) & 0xFF00;

        if (type == 0x2100)
        {
            motion_count++;
        }

        if (type == 0x8000)
        {
            register_action_data((const u8*)find_entry(file, entry_count, i), (Battle1E17F0Object3*)actor);
        }

        if (type == 0x8100)
        {
            read_behavior_settings(this, (u8*)find_entry(file, entry_count, i), (Battle1E1630Object4*)actor);
        }
    }

    if (is_enemy == 0)
    {
        for (s32 i = 0; i < 6; i++)
        {
            if (skill_files[i] != 0)
            {
                BattleIndexedDataBlock* skill_data = skill_files[i];
                s32 count = count_entries(skill_data);

                for (s32 j = 0; j < count; j++)
                {
                    if ((entry_type(skill_data, count, j) & 0xFF00) == 0x2100)
                    {
                        motion_count++;
                    }
                }
            }
        }
    }

    s32 motion_slot = 0;
    ((BattleEffectBody*)actor)->allocate_motions(motion_count);

    for (s32 i = 0; i < entry_count; i++)
    {
        s32 type = entry_type(file, entry_count, i);

        if ((type & 0xFF00) == 0x2100)
        {
            ((BattleGeneralAttack*)actor)->load_motion((s32)find_entry(file, entry_count, i), (u32)motion_slot, type, 1);
            motion_slot++;
        }
    }

    if (is_enemy == 0)
    {
        for (s32 i = 0; i < 6; i++)
        {
            if (skill_files[i] != 0)
            {
                set_animation(actor, i, skill_files[i]);
                s32 count;
                s32 j;
                BattleIndexedDataBlock* skill_data = skill_files[i];
                count = count_entries(skill_data);

                for (j = 0; j < count; j++)
                {
                    s32 type = entry_type(skill_data, count, j);

                    if ((type & 0xFF00) == 0x2100)
                    {
                        u8 number = (u8)type;
                        number += (u8)(i * 8);
                        ((BattleGeneralAttack*)actor)->load_motion((s32)find_entry(skill_data, count, j), (u32)motion_slot, number, 1);
                        motion_slot++;
                    }

                    if ((type & 0xFF00) == 0x7400)
                    {
                        resident_sound_bank_set_register((ResidentSoundBankSet*)sound_banks, member_index, (s32*)find_entry(skill_data, count, j));
                    }
                }
            }
        }

        characters->unka4[actor->unk558] = file;
        characters->unkd0[actor->unk558] = handle;
    }
    else
    {
        actor->unkcc0.set(file);
    }

    if (is_enemy == 0)
    {
        LibCharacterEquipment* equipment = (LibCharacterEquipment*)actor->func_slotA0();
        actor->unk2ea8 = equipment->battle_strategy;
        actor->unk2ea9 = reduced_level(equipment, 2);
        actor->unk2eaa = status_skill_level(equipment, 3);
        ((BattlePlayerActor*)actor)->apply_ally_tactics();
        actor->func_slotD4();
    }

    func_002B0860((BattlePlayerActor*)actor);
    set_up_ground_path((Battle29FB00Object*)actor);

    if (actor->unk533 != 0 && actor->unk6a8 > 0.0f)
    {
        actor->func_slot20(0x1A, 0.0f, 1, 0);
    }
    else
    {
        actor->func_slot20(0, 0.0f, 1, 0);
    }

    ((BattleEffectBody*)actor)->motion_player.set_frame((float)(battle_random() % 80));
    find_face_parts((BattlePlayerActor*)actor);
    create_actor_aura((Battle2A2190Object2*)actor);
    ((BattleEffectBody*)actor)->set_visible(0);
    actor->is_ready = 1;
    FieldVec4A position;
    ((BattleActor*)actor)->find_free_place(&position, 1, 1, 0, 1, 60.0f);
    actor->unk60 = position;
}
#pragma pop

struct WordGetterOwnertext_001DD3C0
{
    u8 unk00[0xD68];
    u32 unkd58;
};

/**
 * @brief Get a player character's equipment.
 * @param object Player character.
 * @return Its equipment.
 */
u32 get_player_equipment(const void* object)
{
    const WordGetterOwnertext_001DD3C0* actor = (const WordGetterOwnertext_001DD3C0*)object;
    return actor->unkd58;
}
