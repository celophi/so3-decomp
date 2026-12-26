#include "overlays/3253-00/system/data_utility.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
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
#include "overlays/3253-00/system/battle_setup.h"
#include "overlays/3253-00/system/character_records.h"

class BattleActor;
class BattleGeneralAttack;

struct Battle1E7F00Object15;
struct Battle1E7F00Object18;
struct Battle1E7F00Object22;
struct Battle1E7F00Object23;
struct Battle1E7F00Object25;
class Battle1E7F00Object6;
struct Battle1EE5A0Actor;
struct Battle265660Object3;
struct Battle26FE50Object2;
struct Battle270F90Object2;
struct Battle28A6E0Object;
struct Battle29FB00Object;
struct Battle2A2070Object3;
struct Battle2A2190Object2;
class Battle2AB440Object;

extern s32 D_1B6650;
extern const char D_3DFA38[];
extern const char D_3DFA40[];

void func_00123A00(s32 value0, s32 value1, s32 value2);

struct Battle1E7F00Object16
{
    s32 unk00;
    s32 unk04;
};

struct Battle1E7F00Object7
{
    char magic[4];
    u16 version;
    u16 unk06;
    Battle1E7F00Object16 unk08[1];
};

struct Battle1E7F00Object12
{
    u8 unk00[0x1C];
    s32 unk1c;
    u8 unk20[0x30];
    s16 unk54;
    u8 unk56[0x10];
    s16 unk66[19];
    float unk8c;
    u8 unk90[0xC];
    float unka8;
    float unkac;
    float unkb0;
    float unkb4;
    u8 unkb8[0x10];
    Battle1E7F00Object18* unkd0;
    u8 unkd4[0x8];
    s32 unkdc;
    u8 unke0[0x2C];
    Battle1E7F00Object7* unk10c[30];
    u8 unk184[0x274];
    FieldVec4A unk400[3];
    FieldVec4A unk430[8];
    float unk4b0[1];
};

struct Battle1E7F00Object18
{
    u8 unk00[0x6C];
    Battle1E7F00Object22* unk6c;
    Battle1E7F00Object15* unk70;
    u8 unk74[0x4];
    Battle1E7F00Object23* unk78;
};

struct Battle1E7F00Object15
{
    u8 unk00[0x78];
    Battle1E7F00Object6* unk78[11];
    Battle1E7F00Object7* unka4[11];
    s32 unkd0[1];
};

struct Battle1E7F00Object6Bits544
{
    u8 bit0 : 5;
    u8 bit5 : 1;
    u8 bit6 : 1;
    u8 bit7 : 1;
};

/**
 * @brief Check that a file is a pack of the known version.
 * @param file File.
 */
static inline void check_pack(const Battle1E7F00Object7* file)
{
    const u16* version = &file->version;

    if (memcmp(file, D_3DFA38, 4) != 0)
    {
        func_115C20(43, D_3DFA40, 0x186BA, 0, 0, 0, 0);
        func_001158F0(g_display);
    }

    if (*version != 0)
    {
        func_115C20(49, D_3DFA40, 0x186BB, 0, 0, 0, 0);
        func_001158F0(g_display);
    }
}

/**
 * @brief Count the entries of a pack.
 * @param file File.
 * @return Number of entries.
 */
static inline s32 count_entries(const Battle1E7F00Object7* file)
{
    check_pack(file);
    return file->unk06;
}

/** A pack and its number of entries. */
struct Battle1E7F00Reader
{
    Battle1E7F00Object7* data;
    s32 count;

    /**
     * @brief Read from a pack.
     * @param value Pack.
     */
    void set(Battle1E7F00Object7* value)
    {
        // TODO: My guess is that the pack came as an address here; the cast keeps its pointer apart from other checks.
        check_pack((const Battle1E7F00Object7*)(u32)value);
        data = value;
        count = value->unk06;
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
    union
    {
        u8 unk544;
        Battle1E7F00Object6Bits544 unk544_bits;
    };
    u8 flag545;

    u8 flag546;

    u8 flag547;

    u8 flag548;

    u8 flag549;

    u8 flag54a;

    u8 flag54b;

    u8 flag54c;

    u8 flag54d;

    u8 flag54e;

    u8 flag54f;

    u8 flag550;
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
    Battle1E7F00Object7* unkd5c[6];
    s32 unkd8c[6];
    Battle1E7F00Reader unkda4[6];
    u8 unkdd4[0x158];
    u8 unkf14;
    u8 unkf15[0x1F63];
    u8 unk2ea8;
    s8 unk2ea9;
    s8 unk2eaa;
};

struct Battle1E7F00Object23
{
    u8 unk00[0x40];
    Battle1E7F00Object25* unk40;
};

struct Battle1E7F00Object25
{
    u8 unk00[0x534];
    u8 unk534;
};

struct Battle1E7F00Object22
{
    u8 unk00[0x78];
    void* unk78;
};

u8 create_battle_model(void* object0, void* object1, void* object2, void* object3, void* object4, void* object5, s32 value6, s32 value7, s32 value8);

u8 load_motion(BattleGeneralAttack* self, s32 value, u32 value2, u8 value3, s32 value4);

float battle_set_part_frame(void* object0, float value1);

void find_free_place(void* object0, void* object1, s32 value2, s32 value3, s32 value4, s32 value5, float value6);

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
static inline void* find_entry(Battle1E7F00Object7* data, s32 count, s32 index)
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
    Battle1E7F00Object7* table = (Battle1E7F00Object7*)(s32)data;
    table = (Battle1E7F00Object7*)(u32)table;
    s32 offset = table->unk08[index].unk00;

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
static inline s32 entry_type(Battle1E7F00Object7* data, s32 count, s32 index)
{
    if (data == 0)
    {
        return -1;
    }

    if (index < 0 || index >= count)
    {
        return -1;
    }

    return ((Battle1E7F00Object16*)data)[index + 1].unk04;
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
static inline void set_animation(Battle1E7F00Object6* character, s32 index, Battle1E7F00Object7* animation)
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
 * @param self Battle setup.
 * @param file The actor's file.
 * @param handle Block that the file lies in.
 * @param is_enemy Zero for a party member, one for an enemy.
 * @param index Index among the party members or enemies.
 * @param resource_id Character or enemy id; unused.
 * @param member_index Party member whose sounds are registered; -1 for an enemy.
 * @param copies_motions Whether the motions get a block of their own.
 */
void set_up_actor(Battle1E7F00Object12* self, Battle1E7F00Object7* file, s32 handle, s16 is_enemy, s32 index, s32 resource_id, s32 member_index,
                  s32 copies_motions)
{
    s32 j;
    s32 entry_count = count_entries(file);
    Battle1E7F00Object15* characters = self->unkd0->unk70;
    Battle1E7F00Object6* actor = characters->unk78[is_enemy == 0 ? index : index + self->unk54];
    read_actor_settings(self, (Battle1E5B90Object*)actor, (const u8*)find_entry(file, entry_count, 0), is_enemy);

    if (is_enemy == 1)
    {
        if (self->unk8c < actor->unk698)
        {
            self->unk8c = actor->unk698;
        }

        scale_enemy_for_difficulty(self, (Battle1EE5A0Actor*)actor);
    }

    load_model_data((Battle270F90Object2*)actor, find_entry(file, entry_count, 1), 1);
    create_battle_model(actor, g_battle->app->display, g_update_list, ((void*)D_1B6650), ((void*)D_1B6654), g_renderer, 1, 2, 0);
    set_model_fog((BattleEffectBody*)actor, self->unkd0->unk78->unk40->unk534);

    if (is_enemy == 0)
    {
        actor->unk60 = self->unk400[self->unk66[index]];
        turn_actor_to_angle((BattleGiantBatActor*)actor, 0.017453292f * (270.0f), 0.0f);
    }
    else
    {
        float z = self->unkac - self->unkb4 / 10000.0f * self->unk430[index].z;
        float x = self->unka8 + self->unkb0 / 10000.0f * self->unk430[index].x;
        FieldVec4A* position = &self->unk430[index];
        position->x = x;
        position->z = z;
        position->w = 1.0f;
        actor->unk60 = self->unk430[index];
        turn_actor_to_angle((BattleGiantBatActor*)actor, self->unk4b0[index], 0.0f);

        if (actor->unkf14 != 0)
        {
            actor->unk530 = 0;
            actor->flag548 = 1;
            actor->flag549 = 1;
        }
        else if (actor->unk6a8 > 0.0f)
        {
            void* stage = self->unkd0->unk6c->unk78;
            float height = 0.0f;
            battle_sample_ground_height((BattleStage*)stage, &self->unk430[index], (Battle265660Object3*)&height);
            self->unk430[index].y = height - actor->unk6a8;
            actor->unk60 = self->unk430[index];
            actor->unk533 = 1;
        }
    }

    s32 motions = (s32)find_entry(file, entry_count, 2);
    s32 motion_allocation = 0;

    if (copies_motions != 0)
    {
        s32 size = (s32)find_entry(file, entry_count, 3) - motions;
        motion_allocation = (s32)operator new[](size + 0x100, 2321, D_3DFA28);
        func_0013DAA0(0);
        s32 source = motions;
        motions = (motion_allocation + 0x7F) & ~0x7F;
        memcpy((void*)motions, (void*)source, size + 0x48);
    }

    if (is_enemy == 0)
    {
        s32 size = (s32)find_entry(file, entry_count, 3) - motions;
        s32 motion_copy = (s32)operator new[](size + 0x80, 2331, D_3DFA28);
        func_0013DAA0(0);
        memcpy((void*)motion_copy, (void*)motions, size + 0x28);
        actor->unkd54 = motion_copy;
    }

    set_up_body_shapes((Battle26FE50Object2*)actor, (void*)motions, motion_allocation);
    Battle1E7F00Object7* skill_files[6];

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
                Battle1E7F00Object7* skill_file = self->unk10c[i + (self->unk1c * 7 + 4)];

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
            read_behavior_settings(self, (u8*)find_entry(file, entry_count, i), (Battle1E1630Object4*)actor);
        }
    }

    if (is_enemy == 0)
    {
        for (s32 i = 0; i < 6; i++)
        {
            if (skill_files[i] != 0)
            {
                Battle1E7F00Object7* skill_data = skill_files[i];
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
    allocate_motions((BattleEffectBody*)actor, motion_count);

    for (s32 i = 0; i < entry_count; i++)
    {
        s32 type = entry_type(file, entry_count, i);

        if ((type & 0xFF00) == 0x2100)
        {
            load_motion((BattleGeneralAttack*)actor, (s32)find_entry(file, entry_count, i), (u32)motion_slot, type, 1);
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
                Battle1E7F00Object7* skill_data = skill_files[i];
                count = count_entries(skill_data);

                for (j = 0; j < count; j++)
                {
                    s32 type = entry_type(skill_data, count, j);

                    if ((type & 0xFF00) == 0x2100)
                    {
                        u8 number = (u8)type;
                        number += (u8)(i * 8);
                        load_motion((BattleGeneralAttack*)actor, (s32)find_entry(skill_data, count, j), (u32)motion_slot, number, 1);
                        motion_slot++;
                    }

                    if ((type & 0xFF00) == 0x7400)
                    {
                        func_00123A00(self->unkdc, member_index, (s32)find_entry(skill_data, count, j));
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
        apply_ally_tactics((Battle28A6E0Object*)actor);
        actor->func_slotD4();
    }

    func_002B0860((Battle2AB440Object*)actor);
    set_up_ground_path((Battle29FB00Object*)actor);

    if (actor->unk533 != 0 && actor->unk6a8 > 0.0f)
    {
        actor->func_slot20(0x1A, 0.0f, 1, 0);
    }
    else
    {
        actor->func_slot20(0, 0.0f, 1, 0);
    }

    battle_set_part_frame(actor->unk1f0, (float)(battle_random() % 80));
    find_face_parts((Battle2A2070Object3*)actor);
    create_actor_aura((Battle2A2190Object2*)actor);
    battle_effect_body_set_visible((BattleEffectBody*)actor, 0);
    actor->flag546 = 1;
    FieldVec4A position;
    find_free_place(actor, &position, 1, 1, 0, 1, 60.0f);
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
