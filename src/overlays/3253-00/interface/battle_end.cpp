#include "overlays/3253-00/interface/battle_end.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_stage.h"
#include "overlays/3454-00/battle_voice_queue.h"
#include "overlays/3253-00/characters/base_polygon.h"
#include "overlays/3253-00/characters/battle_field.h"
#include "overlays/3253-00/characters/character_damage.h"
#include "overlays/3253-00/characters/character_element.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/character_status.h"
#include "overlays/3253-00/characters/character_voice.h"
#include "overlays/3253-00/interface/background_decompress.h"
#include "overlays/3253-00/interface/battle_win_calc.h"
#include "overlays/3253-00/interface/bonus_announcement.h"
#include "overlays/3253-00/interface/camera_motion.h"
#include "overlays/3253-00/interface/data_read_manager.h"
#include "overlays/3253-00/system/battle_app.h"
#include "overlays/3253-00/system/battle_setup.h"
#include "overlays/3253-00/system/game_over.h"
#include "overlays/3253-00/system/versus_result.h"

class BattleActor;
struct BattleIndexedData;

struct BattleIndexedDataBlock;

struct Battle209260Object6;
struct Battle252280Object;
class Battle252280Object3;
struct Battle252280Object4;
struct Battle252280Object5;
struct Battle252F50Object8;
class Battle252F50Unit;
struct Battle2532D0Object3;
struct Battle2532D0Object4;
struct Battle253560Object5;
struct Battle253560Object8;
struct Battle253560Object9;
class Battle2537D0Object2;
struct Battle2537D0Object9;
struct Battle2539C0Object11;
class Battle2539C0Object4;
struct Battle2539C0Object5;
struct Battle2539C0Object6;
struct Battle253C80Object10;
struct Battle253C80Object2;
struct Battle253C80Object5;
struct Battle254050Object12;
struct Battle2550F0Object10;
struct Battle2550F0Object12;
struct Battle2550F0Object4;
struct Battle2550F0Object9;
struct Battle256CC0Object3;
struct Battle256CC0Object5;
struct Battle256CC0Object7;
struct Battle258DB0Object;
struct Battle270480Object4;
struct Battle270810Object6;
struct Battle293880Object3;
struct CachedDescriptorF2520;
extern ItemCreationAllocationRecord* D_1B6578;
extern void* D_1B667C;
extern u16 D_3DCCE0[];

s32 func_0010D570(s32 value0);

s32 func_0010DA50();

s32 func_00402F90(void* object0, s32 value1, void* object2, void* object3);

s32 func_0042F230(void* object0, u16 value1, s32 value2, s32 value3, s32 value4, s32 value5);

void func_00414C30(void* object0, void* object1, s32 value2);

s32 func_00417000(void* object0, u8 value1);

s32 func_00417420(void* object0);

s32 func_0041E7D0(s32 value0, s32 value1, s32 value2, s32 value3, s32 value4);

struct Battle252280Object4
{
    s32 unk00;
};

struct Battle252280Object5
{
    s32 unk00;
};

struct Battle252280Object
{
    s32 unk00;
    u8 unk04[0x4];
    s32 unk08;
};

class Battle252280Object3
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();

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

    u8 unk04[0xB80];
    LibCharacterRecord* unkb84;
};

struct Battle252280Object2
{
    u8 unk00[0x6];
    s16 unk06;
    s16 unk08;
    s16 unk0a;
    u8 unk0c[0xE0];
    s32 unkec;
    u8 unkf0[0x1C];
    s32 unk10c;
};

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Work out how much HP and MP a party member gets back after a victory, from its stamina and maximum HP and MP.
 * The bonus gauge can double the stamina used.
 * @param self Rewards of the battle.
 * @param actor Party member.
 * @param hp_gain Receives the HP to give back, at most 2000.
 * @param mp_gain Receives the MP to give back, at most 500.
 * @return 1, or 0 for a member that is down or out of the battle.
 */
s32 compute_victory_recovery(Battle252280Object* self, Battle252280Object3* actor, Battle252280Object4* hp_gain, Battle252280Object5* mp_gain)
{
    if (actor == 0 || battle_actor_is_down((BattleActor*)actor) || is_out_of_battle((const BattleObjectB84*)actor))
    {
        hp_gain->unk00 = 0;
        mp_gain->unk00 = 0;
        self->unk08 = 0;
        return 0;
    }

    Battle252280Object2* equipment = (Battle252280Object2*)actor->func_slotA0();
    s32 stamina;
    LibCharacterRecord* record = actor->unkb84;

    if (equipment->unkec != (equipment->unk10c ^ (equipment->unk0a ^ (equipment->unk06 + equipment->unk08))))
    {
        stamina = 0;
    }
    else
    {
        stamina = equipment->unk0a ^ 0x7E93;
    }

    void* bonus_values = g_battle->bonus_values;

    if (((LibProtectedValues*)bonus_values)->get_large_value() >= 0x1900 && ((LibProtectedValues*)bonus_values)->get_checked_word() & 8)
    {
        stamina = stamina * 0x20 / 0x10;
        stamina += 0x5E7;

        if (stamina > 0x2CF6)
        {
            stamina = 0x2CF6;
        }

        stamina -= 0x5E7;
        self->unk08 = 200;
    }
    else
    {
        self->unk08 = 0;
    }

    s32 hp;

    if (character_max_hp(record) <= 0x176F)
    {
        s32 low_max_hp = character_max_hp(record);
        hp = stamina * low_max_hp / 1400;
    }
    else
    {
        s32 high_max_hp = character_max_hp(record);
        hp = stamina * high_max_hp / 2000;
    }

    if (hp < 0)
    {
        hp = 0;
    }

    s32 limited_hp = hp + 0x21;

    if (limited_hp > 0x5FD)
    {
        limited_hp = 0x5FD;
    }

    s32 mp;

    if (character_max_mp(record) <= 0x1F3)
    {
        s32 low_max_mp = character_max_mp(record);
        mp = stamina * low_max_mp / 1400;
    }
    else
    {
        s32 high_max_mp = character_max_mp(record);
        mp = stamina * high_max_mp / 2000;
    }

    if (mp < 0)
    {
        mp = 0;
    }

    s32 limited_mp = mp + 0x3B;

    if (limited_mp > 0x167)
    {
        limited_mp = 0x167;
    }

    hp_gain->unk00 = limited_hp - 0x21;
    mp_gain->unk00 = limited_mp - 0x3B;
    return 1;
}
#pragma pop

struct Battle252870Record
{
    s16 unk00;
    s16 unk02;
    s16 unk04;
    s16 unk06;
    u8 unk08[0x7C];
    s32 unk84;
    u8 unk88[0x20];
    s32 unka8;
    u8 unkac[0x3C];
    s32 unke8;
    u8 unkec[0x20];
    s32 unk10c;
};

class Battle252870Actor
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();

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

    virtual s32 func_slot90(s32 value0);

    virtual s32 func_slot94(s32 value0);

    virtual void func_slot98();

    virtual void func_slot9C();

    virtual Battle252870Record* func_slotA0();

    u8 unk04[0xB80];
    Battle252870Record* unkb84;
    u8 unkb88[0x380];
    s32 unkef8[2];
    u8 unkf00[2];
    u8 unkf02[0x2];
    s32 unkf04;
    u8 unkf08[0x8];
    u8 unkf10;
};

struct Battle252870Group
{
    u8 unk00[0x78];
    Battle252870Actor* unk78[11];
};

struct Battle252870Game
{
    u8 unk00[0x10];
    void* unk10;
    u8 unk14[0x4];
    BattleData_18* unk18;
    u8 unk1c[0x15];
    s8 unk32;
    u16 unk34[8];
};

struct Battle252870Object
{
    u8 unk00[0xC];
    bool unk0c;
};

/**
 * @brief Decode the health of a record.
 * @param record Record to read.
 * @return Health, or 0 if the checksum is wrong.
 */
static inline s32 get_health(const Battle252870Record* record)
{
    if (record->unke8 != (record->unk10c ^ (record->unk04 ^ (record->unk00 + record->unk02))))
    {
        return 0;
    }

    return record->unk04 ^ 0x7E93;
}

/**
 * @brief Test whether an item can be dropped.
 * @param id Item number, starting at 1.
 * @return True if the number is valid and the item is in use.
 */
static inline bool is_droppable(u16 id)
{
    bool valid = id > 0 && id < 751;

    if (!valid)
    {
        return false;
    }

    if (D_1B6570[id - 1].unused)
    {
        return false;
    }

    return true;
}

/**
 * @brief Sort item numbers in ascending order.
 * @param items Item numbers.
 * @param count Number of items.
 */
static inline void sort_items(s32* items, s32 count)
{
    for (s32 i = 0; i < count - 1; i++)
    {
        s32 lowest = items[i];
        s32 index = i;

        for (s32 j = i + 1; j < count; j++)
        {
            if (items[j] < lowest)
            {
                lowest = items[j];
                index = j;
            }
        }

        if (index != i)
        {
            items[index] = items[i];
            items[i] = lowest;
        }
    }
}

/**
 * @brief Decide which items the defeated enemies leave behind and give them to the party, at most eight.
 * The party's average luck and the bonus gauge raise the chances.
 * @param self Rewards of the battle.
 * @param items Receives the item numbers in ascending order.
 * @return Number of items.
 */
s32 choose_dropped_items(Battle252870Object* self, s32* items)
{
    Battle252870Actor* defeated[11];
    s32 count = 0;
    s32 total = 0;
    Battle252870Group* group = (Battle252870Group*)((Battle252870Game*)g_battle)->unk18->characters;

    for (s32 i = 0; i < 11; i++)
    {
        Battle252870Actor* actor = group->unk78[i];

        if (actor != 0 && !battle_actor_is_down((BattleActor*)actor) && !is_out_of_battle((const BattleObjectB84*)actor) && actor->unkb84->unk02 == 0)
        {
            count++;
            total += get_health(actor->func_slotA0());
        }
    }

    if (count > 0)
    {
        total /= count;
    }
    else
    {
        total = 0;
    }

    s32 bonus = total / 16 - 7;
    bool rare;
    void* party = ((Battle252870Game*)g_battle)->unk10;

    if (func_00410A60(party) >= 0x1900 && (func_00410960(party) & 4))
    {
        rare = true;
        s32 extra = ((func_0010DA50() & 1) + 4) * 48 / 16;
        bonus += extra + (func_0010DA50() & 3);
    }
    else
    {
        rare = false;
    }

    s32 defeated_count = 0;

    for (s32 i = 0; i < 11; i++)
    {
        defeated[i] = 0;
        Battle252870Actor* actor = group->unk78[i];

        if (actor != 0 && battle_actor_is_down((BattleActor*)actor) && actor->unkb84->unk02 != 0)
        {
            defeated[defeated_count++] = actor;
        }
    }

    s32 item_count = 0;

    for (s32 i = 0; i < defeated_count; i++)
    {
        Battle252870Actor* actor = defeated[i];

        for (s32 k = 0; k < 2; k++)
        {
            s32 id = actor->func_slot90(k);

            if (actor->func_slot94(k) >= 0xFF && id > 0 && is_droppable(id) && (s16)func_0042F230(D_1B6578, id, 0, 0, 0, 1))
            {
                actor->unkf00[k] = actor->unkf10 & 0x93;
                actor->unkef8[k] = actor->unkf04 ^ 0x5F42C3F5;
                items[item_count++] = id;

                if (item_count >= 8)
                {
                    goto done;
                }
            }
        }
    }

    for (s32 i = 0; i < ((Battle252870Game*)g_battle)->unk32; i++)
    {
        s32 id = ((Battle252870Game*)g_battle)->unk34[i];

        if (is_droppable(id) && (s16)func_0042F230(D_1B6578, id, 0, 0, 0, 1))
        {
            items[item_count++] = id;
        }
    }

    if (item_count < 8)
    {
        for (s32 i = 0; i < defeated_count; i++)
        {
            Battle252870Actor* actor = defeated[i];

            for (s32 k = 0; k < 2; k++)
            {
                s32 chance = actor->func_slot94(k);

                if (chance > 0 && actor->func_slot90(k) != 0)
                {
                    chance += bonus;

                    if ((u32)func_0010D570(0xFF) < chance)
                    {
                        s32 id = actor->func_slot90(k);

                        if (id > 0 && is_droppable(id) && (s16)func_0042F230(D_1B6578, id, 0, 0, 0, 1))
                        {
                            items[item_count++] = id;

                            if (item_count >= 8)
                            {
                                goto done;
                            }
                        }
                    }
                }
            }
        }
    }

done:

    if (item_count >= 2)
    {
        sort_items(items, item_count);
    }

    if (item_count <= 0)
    {
        rare = false;
    }

    self->unk0c = rare;
    return item_count;
}

struct Battle252F50Object8
{
    u8 unk00[0x78];
    Battle252F50Unit* unk78[1];
};

struct Battle252F50Object5
{
    u8 unk00[0x4];
    s32 unk04;
};

struct Battle252F50Object3
{
    u8 unk00[0x1C];
    s32 unk1c;
};

struct Battle252F50Object4
{
    u8 unk00[0x2];
    s16 unk02;
    u8 unk04[0x4];
    s32 unk08;
    s32 unk0c;
    u8 unk10[0x78];
    s32 unk88;
    u8 unk8c[0x1C];
    s32 unka8;
};

class Battle252F50Unit
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();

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

    virtual Battle252F50Object3* func_slotA0();

    u8 unk04[0xB80];
    Battle252F50Object4* unkb84;
};

/**
 * @brief Decode the experience earned in the battle.
 * @param game Battle root.
 * @return Experience.
 */
static inline s32 get_earned_experience(const BattleState* game)
{
    return (game->status->encoded_experience ^ game->status->experience_key) - 0x2657;
}

/**
 * @brief Decode the experience bonus.
 * @param stats Stats to read.
 * @return Bonus in 1/128.
 */
static inline s32 get_bonus(const Battle252F50Object3* stats)
{
    return stats->unk1c ^ 0x7DE3F7E3;
}

/**
 * @brief Limit a share of the experience to the range from 0 to high.
 * @param value Value to limit.
 * @param high Highest value.
 * @return Limited share.
 */
static inline s32 store_share(s32 value, s32 high)
{
    value += 0x47F;

    if (value > high + 0x47F)
    {
        value = high + 0x47F;
    }
    else if (value < 0x47F)
    {
        value = 0x47F;
    }

    value -= 0x47F;
    return value;
}

/**
 * @brief Limit an amount of experience to an upper bound.
 * @param value Value to limit.
 * @param high Highest value.
 * @return Limited amount.
 */
static inline s32 store_amount(s32 value, s32 high)
{
    value += 0x1F;

    if (value > high + 0x1F)
    {
        value = high + 0x1F;
    }

    value -= 0x1F;
    return value;
}

/**
 * @brief Decode the experience of a record.
 * @param record Record to read.
 * @return Experience, or 0 if the checksum is wrong.
 */
static inline s32 get_experience(const Battle252F50Object4* record)
{
    if (record->unk88 != (record->unka8 ^ (record->unk0c ^ (record->unk08 + record->unka8))))
    {
        return 0;
    }

    return record->unk0c ^ 0x7DE3F7E3;
}

/**
 * @brief Store the experience of a record if its checksum is right.
 * @param record Record to change.
 * @param value New experience, limited to 0 to 999999999.
 */
static inline void set_experience(Battle252F50Object4* record, s32 value)
{
    if (record->unk88 == (record->unka8 ^ (record->unk0c ^ (record->unk08 + record->unka8))))
    {
        value += 0x7D71;
        value = ee_movn(value, 0x7D71, value < 0x7D71);
        value = ee_movz(value, 0x3B9B4770, value <= 0x3B9B4770);
        value -= 0x7D71;
        record->unk0c = value ^ 0x7DE3F7E3;
        record->unk88 = record->unka8 ^ (record->unk0c ^ (record->unk08 + record->unka8));
    }
}

/**
 * @brief Share the earned experience between the standing party members and add it to their records.
 * The bonus gauge can triple it.
 * @param self Rewards of the battle.
 * @return Experience of one member before its own bonus.
 */
s32 give_battle_experience(Battle252F50Object5* self)
{
    Battle252F50Unit* units[11];
    Battle252F50Object8* team = (Battle252F50Object8*)g_battle->app->characters;
    s32 total = 0;

    for (s32 i = 0; i < 11; i++)
    {
        Battle252F50Unit* unit = team->unk78[i];

        if (unit != 0 && !battle_actor_is_down((BattleActor*)unit) && !is_out_of_battle((const BattleObjectB84*)unit) && unit->unkb84->unk02 == 0)
        {
            units[total++] = unit;
        }
    }

    s32 experience;
    void* party = g_battle->bonus_values;

    if (func_00410A60(party) >= 0x1900 && (func_00410960(party) & 1))
    {
        experience = get_earned_experience(g_battle) / 16 * 48;
        experience += get_earned_experience(g_battle) % 16 * 48 / 16;
        self->unk04 = 300;
    }
    else
    {
        experience = get_earned_experience(g_battle);
        self->unk04 = 0;
    }

    if (total > 0)
    {
        experience = store_share(experience / total, 9999999);
    }
    else
    {
        experience = 0;
    }

    for (s32 i = 0; i < total; i++)
    {
        Battle252F50Unit* unit = units[i];
        Battle252F50Object3* stats = unit->func_slotA0();
        Battle252F50Object4* record = unit->unkb84;
        s32 amount = experience / 128 * get_bonus(stats);
        amount += experience % 128 * get_bonus(stats) / 128;
        amount += experience;
        amount = store_amount(amount, 9999999);
        set_experience(record, amount + get_experience(record));
    }

    return experience;
}

struct Battle2532D0Object4
{
    s32 unk00;
    u8 unk04[0x4];
};

struct Battle2532D0Object3
{
    u8 unk00[0x25];
    u8 unk25[0xB];
    s32 unk30;
    u8 unk34[0x6C];
    u16 unka0;
    u16 unka2;
};

u16 func_0046BB80(u16 value0, const void* object1, s32 value2);

/**
 * @brief Decode the money earned in the battle.
 * @param battle Battle state.
 * @return Money, or a random number below 64 if the check fails.
 */
static inline s32 get_earned_money(const BattleStatus* battle)
{
    s32 encoded = battle->encoded_money;

    if (encoded == (battle->money_check ^ 0xE2B1C93))
    {
        return (encoded ^ 0x101241) - 0x15F;
    }

    return func_0010DA50() & 0x3F;
}

/**
 * @brief Decode the money of a record.
 * @param record Record to read.
 * @return Money, or 0 if the checksum is wrong.
 */
static inline s32 get_money(const Battle2532D0Object3* record)
{
    s32 checksum = record->unka0;
    const u8* end = (const u8*)&record->unka0;

    if (checksum != (func_0046BB80(record->unka2, record->unk25, end - record->unk25) & 0xFFFF))
    {
        return 0;
    }

    return record->unk30 ^ 0x7DE3F7E3;
}

/**
 * @brief Store the money of a record if its checksum is right.
 * @param record Record to change.
 * @param money New money, at most 99999999.
 */
static inline void set_money(Battle2532D0Object3* record, s32 money)
{
    s32 checksum = record->unka0;
    const u8* end = (const u8*)&record->unka0;

    if (checksum == (func_0046BB80(record->unka2, record->unk25, end - record->unk25) & 0xFFFF))
    {
        money = clamp_biased(money, 99999999);
        record->unk30 = money ^ 0x7DE3F7E3;
        record->unka2 = func_0010DA50();
        end = (const u8*)&record->unka0;
        record->unka0 = func_0046BB80(record->unka2, record->unk25, end - record->unk25);
    }
}

/**
 * @brief Limit a value to an upper bound.
 * @param value Value to limit.
 * @param high Highest value.
 * @return Limited value.
 */
static inline s32 store_biased(s32 value, s32 high)
{
    value += 0xE2;

    if (value > high + 0xE2)
    {
        value = high + 0xE2;
    }

    value -= 0xE2;
    return value;
}

/**
 * @brief Add the earned money to the party's money. The bonus gauge can double it.
 * @param self Rewards of the battle.
 * @return Money given.
 */
s32 give_battle_money(Battle2532D0Object4* self)
{
    s32 money;
    void* party = g_battle->bonus_values;

    if (func_00410A60(party) >= 0x1900 && (func_00410960(party) & 2))
    {
        money = get_earned_money(g_battle->status) / 16 * 32;
        money += get_earned_money(g_battle->status) % 16 * 32 / 16;
        self->unk00 = 200;
    }
    else
    {
        self->unk00 = 0;
        money = get_earned_money(g_battle->status);
    }

    money = store_biased(money, 9999999);
    set_money((Battle2532D0Object3*)g_battle->settings, money + get_money((Battle2532D0Object3*)g_battle->settings));
    return money;
}

struct Battle253560Object6
{
    u8 unk00[0x84];
    s32 unk88;
    s32 unk8c;
    s32 unk90;
    u8 unk94[0x4];
    s32 unk98;
    s32 unk9c;
};

struct Battle253560Object
{
    u8 unk00[0x18];
    Battle253560Object8* unk18;
    u8 unk1c[0x4C];
    Battle253560Object9* unk68;
};

struct Battle253560Object8
{
    u8 unk00[0x60];
    Battle253560Object5* unk60;
};

struct Battle253560Object10
{
    u8 unk00[0x2C];
};

struct Battle253560Object5
{
    u8 unk00[0x14];
    Battle253560Object10 unk14[0x30];
    u8 unk854[0xC];
    u8 unk860;
};

struct Battle253560Object9
{
    u8 unk00[0x7C];
    void* unk84;
};

struct Battle253560Object2
{
    u8 unk00[0x8];
    s32 unk08;
};

struct Battle253560Object3Bits0
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 1;
    u8 bit3 : 5;
};

struct Battle253560Object3
{
    union
    {
    u8 unk00;
    Battle253560Object3Bits0 unk00_bits;
    };
    u8 unk01[0x7];
    s32 unk08;
};

struct Battle253560Object4Bits0
{
    u8 bit0 : 1;
    u8 bit1 : 7;
};

struct Battle253560Object4
{
    union
    {
    u8 unk00;
    Battle253560Object4Bits0 unk00_bits;
    };
    u8 unk01[0x7];
    s32 unk08;
};

struct Battle253560Object7
{
    u8 unk00[0x8];
};

/**
 * @brief Return the state of a list entry.
 * @param list List to read.
 * @param index Entry number.
 * @return 0 if ready, 1 for a bad number, 2 if unused, 3 if not finished, 4 if its data is missing.
 */
static inline s32 get_entry_state(Battle253560Object5* list, s32 index)
{
    if (index >= 0x30 || index < 0)
    {
        return 1;
    }

    Battle253560Object3* entry = (Battle253560Object3*)&list->unk14[index];

    if (!(entry->unk00 & 1))
    {
        return 2;
    }

    if (entry->unk00_bits.bit1 == 0)
    {
        return 3;
    }

    if (entry->unk00_bits.bit2 != 0 && entry->unk08 == 0)
    {
        return 4;
    }

    return 0;
}

/**
 * @brief Unpack the data that the save task needs to store new trophies. Gives up after eight tries to find memory.
 * @param self Battle end object.
 * TODO: My guess is that this is the memory card icon, because it's only handed to the save task.
 */
void unpack_save_icon(Battle253560Object6* self)
{
    Battle253560Object7 common_entries;
    s32 entry_state = 2;
    s32 step = self->unk88;
    Battle253560Object5* decompressor = ((Battle253560Object*)g_battle)->unk18->unk60;

    switch (step)
    {
    case 0:
        self->unk8c = 0;
        self->unk98 = 0;
        self->unk9c = 0;
        self->unk88++;
    case 1:
        if (self->unk8c <= 7)
        {
            s32 allocation = 0;
            set_indexed_data((CachedDescriptorF2520*)&common_entries, (BattleIndexedDataBlock*)(((Battle253560Object*)g_battle)->unk68->unk84));
            Battle253560Object2* source = (Battle253560Object2*)battle_get_indexed_entry((BattleIndexedData*)&common_entries, 0x40);
            s32 size = source->unk08 + 0x80;

            ResidentHeap* heap = static_cast<ResidentHeap*>(g_field_allocation_heap);

            if (heap != 0)
            {
                allocation = reinterpret_cast<s32>(heap->allocate_top(size, 0));
            }

            if (allocation == 0)
            {
                allocation = allocate_low_block((Battle1DF530Object*)(((Battle253560Object*)g_battle)->unk18), size, 0x80);
            }

            if (allocation != 0)
            {
                self->unk98 = allocation;
                self->unk9c = (allocation + 0x7F) & ~0x7F;
                self->unk90 = queue_decompression((Battle257BE0Object3*)decompressor, (s32)source, self->unk9c, 0, 1);
                self->unk88++;
                return;
            }

            self->unk8c++;
            return;
        }

        self->unk88 = 0xFF;
        break;
    case 2:

        entry_state = get_entry_state(((Battle253560Object*)g_battle)->unk18->unk60, self->unk90);

        if (entry_state == 0)
        {
            if (self->unk90 <= 0x2F && self->unk90 >= 0)
            {
                Battle253560Object4* request = (Battle253560Object4*)&decompressor->unk14[self->unk90];
                request->unk00_bits.bit0 = 0;
                decompressor->unk860--;
                request->unk08 = 0;
            }

            self->unk88++;
        }

        break;
    }
}

struct Battle2537D0Object8
{
    u8 unk00[0x90];
    s32 unk94;
    s32 unk98;
    s32 unk9c;
    Battle2537D0Object9* unka0;
    Battle2537D0Object2* unka4;
};

struct Battle2537D0Object12
{
    u8 unk00[0xF10];
};

struct Battle2537D0Object10
{
    s32 unk00;
    s32 unk04[32];
};

struct Battle2537D0Object9
{
    u8 unk00[0x1C];
    Battle2537D0Object2* unk1c;
    Battle2537D0Object12* unk20;
    s32 unk24;
    s32 unk28[24];
    Battle2537D0Object10 unk88;
    u8 unk10c[0x48];
    s32 unk154;
    s32 unk158;
};

class Battle2537D0Object2
{
public:
    virtual void func_slot08(s32 value0);

    u8 unk04[0x78];
    s32 unk7c;
};

s32 func_00100E70(u32 size, s32 line, const char* file);

s32 memset_guess(void* value0, s32 value1, s32 value2);

/**
 * @brief Give a window its data and its motion and start it.
 * @param target Window to start.
 * @param data Data to copy.
 * @param motion Motion to use.
 */
static inline void start(Battle2537D0Object9* target, const Battle2537D0Object10& data, Battle2537D0Object2* motion)
{
    target->unk88 = data;
    target->unk1c = motion;
    target->unk154 = 3;
    target->unk158 = 0;
}

/**
 * @brief Start saving the trophies won in this battle to the memory card and show them in the result window.
 * @param self Battle end object.
 * @return 1, or 0 if there is nothing to save or the save cannot start.
 */
s32 start_trophy_save(Battle2537D0Object8* self)
{
    Battle2537D0Object12* entries;
    s32* ids;
    s32 i;
    Battle2537D0Object9* source = (Battle2537D0Object9*)g_battle->status->trophies;
    self->unk94 = source->unk24;

    if (self->unk94 > 0)
    {
        void* motion = (void*)func_00100E70(0x954, 1586, D_3E1138);

        if (motion != 0)
        {
            motion = (void*)func_00417420(motion);
        }

        self->unka4 = (Battle2537D0Object2*)motion;
    }

    if (self->unka4 == 0 || func_00417000(self->unka4, 0) == 0 || self->unk98 == 0)
    {
        if (self->unka4 != 0)
        {
            self->unka4->func_slot08(1);
        }

        self->unka4 = 0;
        return 0;
    }

    self->unka4->unk7c = self->unk9c;
    g_update_list->append_node(self->unka4, -1);

    entries = source->unk20;
    ids = source->unk28;

    for (i = 0; i < self->unk94; i++, entries++, ids++)
    {
        func_00414C30(self->unka4, entries, *ids);
    }

    Battle2537D0Object10 trophy_list;
    memset_guess(&trophy_list, 0, sizeof(trophy_list));

    s32* numbers = source->unk28;

    for (s32 i = 0; i < self->unk94; i++)
    {
        trophy_list.unk04[i] = numbers[i] + 1;
    }

    trophy_list.unk00 = self->unk94;
    start(self->unka0, trophy_list, self->unka4);
    return 1;
}

struct Battle2539C0Object3
{
    u8 unk00[0x9C];
    Battle2539C0Object6* unka0;
    u8 unka4[0x50];
    Battle2539C0Object4* unkf4;
    s32 unkf8;
};

struct Battle2539C0Object11
{
    u8 unk00[0x78];
    Battle2539C0Object4* unk78[1];
};

class Battle2539C0Object4
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();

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

    virtual s32 func_slotA0(s32 value0);

    u8 unk04[0xB80];
    Battle2539C0Object5* unkb84;
};

struct Battle2539C0Object5
{
    u8 unk00[0x2];
    s16 unk02;
    s16 unk04;
    s16 unk06;
    u8 unk08[0x7C];
    s32 unk84;
    u8 unk88[0x20];
    s32 unka8;
};

struct Battle2539C0Kinds
{
    s32 unk00[8];
};

struct Battle2539C0Report
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    Battle2539C0Kinds unk10;
};

struct Battle2539C0Object6
{
    u8 unk00[0x58];
    s32 unk58;
    s32 unk5c;
    s32 unk60;
    s32 unk64;
    Battle2539C0Kinds unk68;
    u8 unk88[0xCC];
    s32 unk154;
    s32 unk158;
};

s32 memset_guess(void* value0, s32 value1, s32 value2);

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Copy a report into a window and show it.
 * @param window Window to change.
 * @param report Report to copy.
 */
static inline void show_report(Battle2539C0Object6* window, const Battle2539C0Report& report)
{
    window->unk58 = report.unk00;
    window->unk5c = report.unk04;
    window->unk60 = report.unk08;
    window->unk64 = report.unk0c;
    window->unk68 = report.unk10;
    window->unk154 = 2;
    window->unk158 = 0;
}

/**
 * @brief Level up the next party member that has enough experience and show what it gained.
 * @param self Battle end object.
 * @return 1 if a member was shown, or 0 when none is left.
 */
s32 show_next_level_up(Battle2539C0Object3* self)
{
    s32 level_gain;
    s32 cp_gain;
    s32 sp_gain;
    s32 learned_count;
    Battle2539C0Report report;
    s32 learned_abilities[100];
    s32 rewards = self->unkf8;

    if (rewards == 0)
    {
        return 0;
    }

    memset_guess(&report, 0, sizeof(report));

    for (s32 i = 0; i < 11; i++)
    {
        s32 old_level;
        Battle2539C0Object4* member = ((Battle2539C0Object11*)g_battle->app->characters)->unk78[i];

        if (member != 0 && !battle_actor_is_down((BattleActor*)member) && !is_out_of_battle((const BattleObjectB84*)member))
        {
            Battle2539C0Object5* record = member->unkb84;

            if (record->unk02 == 0)
            {
                old_level = record->unk04 ^ 0x7E93;
                old_level = record->unk84 != (record->unka8 ^ (record->unk04 ^ (record->unk06 + record->unka8))) ? 1 : old_level;

                if (level_up_character(rewards, record, (void*)member->func_slotA0(record->unka8), (Battle252100Object2*)&level_gain,
                                       (Battle252100Object3*)&sp_gain, (Battle252100Object4*)&cp_gain, (Battle252100Object5*)learned_abilities,
                                       (Battle252100Object6*)&learned_count) != 0 &&
                    level_gain > 0)
                {
                    self->unkf4 = member;
                    report.unk00 = level_gain;
                    report.unk04 = sp_gain;
                    report.unk08 = cp_gain;
                    s32 count = 0;

                    s32 j = 0;

                    while (true)
                    {
                        if (j >= learned_count)
                        {
                            break;
                        }

                        bool found = false;

                        for (s32 k = 0; k < count; k++)
                        {
                            if (report.unk10.unk00[k] == learned_abilities[j])
                            {
                                found = true;
                                break;
                            }
                        }

                        if (!found)
                        {
                            report.unk10.unk00[count++] = learned_abilities[j];
                        }

                        if (count >= 8)
                        {
                            break;
                        }

                        j++;
                    }

                    report.unk0c = count;
                    BattleTrophies* trophies = g_battle->status->trophies;

                    if (trophies != 0)
                    {
                        check_level_trophies(trophies, old_level + level_gain, level_gain, (BattleActor*)member);
                    }

                    show_report(self->unka0, report);
                    return 1;
                }
            }
        }
    }

    return 0;
}
#pragma pop

struct Battle253C80Object4
{
    u8 unk00[0x7C];
    s32 unk80;
    s32 unk84;
    u8 unk88[0x18];
    Battle253C80Object2* unka0;
    u8 unka4[0x54];
    Battle253C80Object5* unkf8;
    u8 unkfc[0x5];
    union
    {
    u8 unk101;
    BattleFlagBits unk101_bits;
    };
};

struct Battle253C80Object5
{
    s32 unk00;
    u8 unk04[0x4];
    s32 unk08;
    u8 unk0c;
};

struct Battle253C80Object10
{
    u8 unk00[0x78];
    Battle252280Object3* unk78[1];
};

struct Battle253C80Object7
{
    float unk00[8];
};

struct Battle253C80Report
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    u8 unk14;
    u8 unk15[0x3];
    Battle253C80Object7 unk18;
};

struct Battle253C80Object2
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    u8 unk0c[0x2];
    s8 unk0e;
    s8 unk0f;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    u8 unk1c[0x4];
    Battle253C80Report unk20;
    u8 unk58[0xFC];
    s32 unk154;
    s32 unk158;
    u8 unk15c[0x24];
    s32 unk180;
    u8 unk184[0xB];
    s8 unk18f;
    s8 unk190;
};

s32 memset_guess(void* value0, s32 value1, s32 value2);

s32 func_00100E70(u32 size, s32 line, const char* file);

struct Battle253C80Object2Init : Battle253C80Object2
{
    Battle253C80Object2Init()
    {
    }

    ~Battle253C80Object2Init();
};

struct Battle253C80Object2Made : Battle253C80Object2Init
{
    Battle253C80Object2Made()
    {
    unk00 = (s32)D_1575F0;
    unk00 = (s32)D_157600;
    unk04 = 0;
    unk08 = 0;
    unk00 = (s32)D_157610;
    unk0e = 0;
    unk0f = 0;
    unk10 = 0;
    unk00 = (s32)D_1597B0;
    }
};

/**
 * @brief Give the party its money, items and recovered HP and MP, then open the window that shows the result.
 * @param self Battle end object.
 */
void give_battle_rewards(Battle253C80Object4* self)
{
    s32 hp_gain;
    s32 mp_gain;
    Battle253C80Report report;
    memset_guess(&report, 0, sizeof(report));
    bool rewarded = false;

    if (self->unk101_bits.overrides_silent_hit == 0)
    {
        Battle253C80Object5* rewards = self->unkf8;

        if (rewards != 0)
        {
            memset_guess(&report.unk18, 0, sizeof(report.unk18));
            report.unk08 = give_battle_money((Battle2532D0Object4*)rewards);
            report.unk0c = rewards->unk00;
            report.unk00 = self->unk80;
            report.unk04 = self->unk84;
            report.unk10 = choose_dropped_items((Battle252870Object*)rewards, (s32*)&report.unk18);
            report.unk14 = rewards->unk0c;

            if (report.unk10 > 0)
            {
                BattleTrophies* trophies = (BattleTrophies*)(s32)g_battle->status->trophies;

                count_received_items(trophies, report.unk10);
                rewarded = true;
            }

            for (s32 i = 0; i < 11; i++)
            {
                Battle252280Object3* member = ((Battle253C80Object10*)g_battle->app->characters)->unk78[i];

                if (member != 0 && !battle_actor_is_down((BattleActor*)member) && !is_out_of_battle((const BattleObjectB84*)member) &&
                    member->unkb84->stat_limit_type == 0)
                {
                    compute_victory_recovery((Battle252280Object*)rewards, member, (Battle252280Object4*)&hp_gain, (Battle252280Object5*)&mp_gain);

                    if (hp_gain > 0)
                    {
                        lose_hp((BattleActor*)member, -hp_gain, 1);
                    }

                    if (mp_gain > 0)
                    {
                        lose_mp((BattleActor*)member, -mp_gain, 1);
                    }

                    if (hp_gain > 0 && mp_gain > 0 && rewards->unk08 > 0)
                    {
                        add_word_popup((s32)g_battle->app->word_popups, (BattleActor*)member, 2);
                    }
                }
            }
        }
    }

    if (!rewarded)
    {
        BattleTrophies* trophies = (BattleTrophies*)(s32)g_battle->status->trophies;

        count_received_items(trophies, 0);
    }

    s32 outcome = g_battle->status->unk07 & 7;

    if (outcome == 0)
    {
        void* bonus_values = (void*)(s32)g_battle->bonus_values;

        if (func_00410A60(bonus_values) >= 0x1900)
        {
            func_00410A10(bonus_values, func_004109E0(bonus_values) + 1);
        }
    }

    self->unka0 = new (1475, D_3E1138) Battle253C80Object2Made;
    Battle253C80Object2* window = self->unka0;

    if (window != 0)
    {
        window->unk14 = g_battle->status->item_names;
        window->unk18 = 0xFFF861;
        window->unk154 = 0;
        window->unk180 = -1;
        window->unk18f = 0;
        window->unk190 = 0;
        g_update_list->append_node(self->unka0, -1);
    }

    window = self->unka0;

    if (window != 0 && outcome == 0 && self->unk101_bits.overrides_silent_hit == 0)
    {
        window->unk20.unk00 = report.unk00;
        window->unk20.unk04 = report.unk04;
        window->unk20.unk08 = report.unk08;
        window->unk20.unk0c = report.unk0c;
        window->unk20.unk10 = report.unk10;
        window->unk20.unk14 = report.unk14;
        window->unk20.unk18 = report.unk18;
        window->unk154 = 1;
        window->unk158 = 0;
    }
}

struct Battle254050Object2
{
    u8 unk00[0x18];
    BattleData_18* unk18;
    u8 unk1c[0x4C];
    Battle254050Object12* unk68;

    Battle254050Object12* get_unk68() const
    {
    return unk68;
    }
};

struct Battle254050Object12Bits7
{
    u8 bit0 : 6;
    u8 bit6 : 1;
    u8 bit7 : 1;
};

struct Battle254050Object12
{
    u8 unk00;
    u8 unk01[0x6];
    union
    {
    u8 unk07;
    Battle254050Object12Bits7 unk07_bits;
    };
};

struct Battle254050Object7Bits101
{
    u8 bit0 : 2;
    u8 bit2 : 1;
    u8 bit3 : 5;
};

struct Battle254050Object7
{
    u8 unk00[0xFD];
    union
    {
    u8 unk101;
    Battle254050Object7Bits101 unk101_bits;
    };
};

struct Battle254050Object10
{
    u8 unk00[0xC];
    float unk0c;
};

struct Battle254050Object9
{
    float unk00;
    float unk04;
    float unk08;
    float unk0c;
};

/**
 * @brief Point the camera at a random fallen party member after a lost battle and stop any shake.
 * @param self Battle end object.
 */
void start_defeat_camera(Battle254050Object7* self)
{
    BattleActor* candidates[4];
    BattleCamera* camera = ((Battle254050Object2*)g_battle)->unk18->camera;
    s32 count = 0;

    for (s32 i = 0; i < 0xB; i++)
    {
        BattleActor* target = ((Battle254050Object2*)g_battle)->unk18->characters->actors[i];

        if (target != 0 && battle_actor_is_down(target) && target->record->stat_limit_type == 0)
        {
            candidates[count++] = target;
        }
    }

    if (count == 0)
    {
        candidates[0] = ((Battle254050Object2*)g_battle)->unk18->characters->actors[0];
    }

    BattleActor* target = candidates[func_0010D570(count)];
    bool visible = false;

    if (((Battle254050Object2*)g_battle)->unk68->unk00 == target->battle_slot)
    {
        visible = true;
    }
    else if (((Battle254050Object2*)g_battle)->get_unk68()->unk07_bits.bit6 != 0 && !battle_actor_is_down(target) &&
             !is_out_of_battle((const BattleObjectB84*)target))
    {
        visible = true;
    }

    if (visible)
    {
        camera->followed_actor = target;
    }

    set_camera_mode((Battle2492C0Object6*)camera, 9, 1);

    if (self->unk101_bits.bit2 == 0)
    {
        BattleCamera* view = ((Battle254050Object2*)g_battle)->unk18->camera;
        Battle254050Object9 amplitude;
        Battle254050Object10 origin;

        amplitude.unk00 = 0.0f;
        amplitude.unk04 = 0.0f;
        amplitude.unk08 = 0.0f;
        amplitude.unk0c = 0.0f;
        origin.unk0c = 999.9f;

        start_battle_camera_shake(view, (Battle249480Object2*)&amplitude, (Battle249480Object3*)&origin, 0.0f, 0.0f);
        func_004DD4E0(g_display_manager, D_1B667C, 1, 1, 0, 4, 0xFFEA83);
        self->unk101_bits.bit2 = 1;
    }
}

struct Battle254260Object3Bits101
{
    u8 bit0 : 2;
    u8 bit2 : 1;
    u8 bit3 : 5;
};

struct Battle254260Object3
{
    u8 unk00[0xB4];
    BattleActor* unkb8;
    u8 unkbc[0x45];
    union
    {
    u8 unk101;
    Battle254260Object3Bits101 unk101_bits;
    };
};

struct Battle254260Matrix
{
    float unk00[16];
};

/**
 * @brief Set the owner of a camera.
 * @param camera Camera to change.
 * @param owner New owner; 0 keeps the current one.
 */
static inline void set_owner(BattleCamera* camera, BattleActor* owner)
{
    if (owner != 0)
    {
        camera->followed_actor = owner;
    }
}

/**
 * @brief Pick a random close view of the winner and point the camera at it, avoiding walls near the winner.
 * @param self Battle end object.
 */
void start_victory_camera(Battle254260Object3* self)
{
    s32 shot = 0;
    s32 total = 0;
    u32 i = 0;
    const u16* weight = D_3DCCE0;

    do
    {
        total += *weight;
        i++;
        weight++;
    } while (i < 8);

    s32 limit = func_0010D570(total);
    total = 0;
    const u16* weights = D_3DCCE0;

    while (true)
    {
        total += *weights;

        if (total >= limit)
        {
            break;
        }

        weights++;
        shot++;
    }

    BattleCamera* camera = g_battle->app->camera;

    if (self->unkb8 != 0)
    {
        Battle254260Matrix projection;
        Battle254260Matrix view;
        FieldVec4A sphere;
        set_owner(camera, self->unkb8);
        float depth = func_004711A0(self->unkb8->sound_emitter, &projection, &view);
        g_shape_test_mask = 0x12;
        g_second_shape_test_mask = 0xFF;
        clear_vector((LibVector4*)&sphere);
        sphere.w = 350.0f;

        if (func_00470C70(g_battle->app->stage_holder->stage->ground, &sphere, &projection, depth) != 0)
        {
            shot = 3;
        }

        set_camera_mode((Battle2492C0Object6*)camera, 8, 1);
        camera->closeup_kind = shot;
    }

    if (self->unk101_bits.bit2 == 0)
    {
        FieldVec4A start;
        FieldVec4A end;
        BattleCamera* view = g_battle->app->camera;
        start.x = 0.0f;
        start.y = 0.0f;
        start.z = 0.0f;
        start.w = 0.0f;
        end.w = 999.9f;
        start_battle_camera_shake(view, (Battle249480Object2*)&start, (Battle249480Object3*)&end, 0.0f, 0.0f);
        func_004DD4E0(g_display_manager, D_1B667C, 1, 1, 0, 4, 0xFFEA83);
        self->unk101_bits.bit2 = 1;
    }
}

struct Battle254420Object2Bits101
{
    u8 bit0 : 4;
    u8 bit4 : 1;
    u8 bit5 : 3;
};

struct Battle254420Object2
{
    u8 unk00[0xB4];
    s32 unkb8;
    u8 unkbc[0x45];
    union
    {
    u8 unk101;
    Battle254420Object2Bits101 unk101_bits;
    };
};

void find_free_place(BattleActor* self, void* object, s8 value, s32 value2, s32 value3, s32 value4, float amount);

void set_model_render_mode(Battle270480Object4* self, u8 value);

/**
 * @brief Put the standing party members on free ground, let them celebrate and hide those who are out of the battle.
 * @param self Battle end object.
 */
void place_winning_party(Battle254420Object2* self)
{
    float ground_y;
    FieldVec4A position;
    FieldVec4A free_position;
    FieldVec4A color;
    void* stage = g_battle->app->stage_holder->stage;

    for (s32 i = 0; i < 0xB; i++)
    {
        BattleActor* actor = (g_battle->app->characters->actors)[i];

        if (actor != 0)
        {
            s32 stat_limit_type = actor->record->stat_limit_type;

            if (stat_limit_type == 0 && !battle_actor_is_down(actor))
            {
                if (!is_out_of_battle((const BattleObjectB84*)actor))
                {
                    position = actor->position;

                    if (self->unk101_bits.bit4 != 0 && g_battle->status->battle_id == 0xF6 && self->unkb8 == (s32)actor)
                    {
                        position.x = 0.0f;
                        position.z = 0.0f;
                    }

                    if (battle_sample_ground_height((BattleStage*)stage, &position, (Battle265660Object3*)&ground_y))
                    {
                        position.y = ground_y;
                        actor->position = position;
                    }

                    find_free_place(actor, &free_position, 1, 2, 0, 1, 50.0f);
                    actor->position = free_position;
                    end_stun(actor, 1);
                    battle_actor_set_state((Battle2A0720Object4*)actor, 0xE);
                    set_model_render_mode((Battle270480Object4*)actor, 0);
                    color.x = 1.0f;
                    color.y = 1.0f;
                    color.z = 1.0f;
                    color.w = 1.0f;
                    battle_effect_body_set_color((Battle270810Object6*)actor, &color);
                    battle_effect_body_set_visible(actor, 1);
                }
                else
                {
                    battle_effect_body_set_visible(actor, 0);
                }
            }
            else if (stat_limit_type == 1)
            {
                end_stun(actor, 0);
            }
        }
    }
}

struct Battle254640Object2
{
    u8 unk00[0xFD];
    u8 unk101;
};

/**
 * @brief Let all standing actors stop what they are doing at the end of the battle.
 * @param self Battle end object.
 * @param is_final 1 to stop every action and end stun, freeze and temporary conditions too, 0 for the first pass.
 */
void stop_battle_actors(Battle254640Object2* self, s32 is_final)
{
    bool keeps_conditions;

    if ((g_battle->status->unk07 & 7) == 1 && !(self->unk101 & 1))
    {
        keeps_conditions = true;
    }
    else
    {
        keeps_conditions = false;
    }

    for (s32 i = 0; i < 0xB; i++)
    {
        BattleActor* actor = (g_battle->app->characters->actors)[i];

        if (actor != 0)
        {
            if (!battle_actor_is_down(actor) && !is_out_of_battle((const BattleObjectB84*)actor))
            {
                if (g_battle->status->battle_id != 0xF6)
                {
                    u8 actor_state = actor->state;

                    if (actor_state != 0x10 && (is_final == 1 || actor_state == 1 || actor_state == 4 || actor_state == 0xB))
                    {
                        battle_actor_set_state((Battle2A0720Object4*)actor, 0);
                        actor->next_state = 0;
                    }
                }

                if (is_final == 1 && !keeps_conditions)
                {
                    end_stun(actor, 1);
                    end_freeze((Battle293880Object3*)actor, 0, 1);
                }
            }

            if (is_final == 1 && !keeps_conditions)
            {
                LibCharacterRecord* record = actor->record;

                if (record->stat_limit_type == 0)
                {
                    remove_character_flags(record, -0x10);
                }
            }
        }
    }
}

struct Battle254820ObjectBits100
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 1;
    u8 bit3 : 1;
    u8 bit4 : 1;
    u8 bit5 : 1;
    u8 bit6 : 2;
};

struct Battle254820ObjectBits101
{
    u8 bit0 : 4;
    u8 bit4 : 1;
    u8 bit5 : 3;
};

struct Battle254820Object
{
    u8 unk00[0x14];
    s32 unk14;
    u8 unk18[0xC];
    s32 unk24;
    s32 unk28;
    u8 unk2c[0x4];
    s32 unk30;
    u8 unk34[0x30];
    float unk64;
    u8 unk68[0x94];
    union
    {
    u8 unk100;
    Battle254820ObjectBits100 unk100_bits;
    };
    union
    {
    u8 unk101;
    Battle254820ObjectBits101 unk101_bits;
    };
};

/**
 * @brief Fade the battle music out, play the victory or defeat music and fade that out when the battle is left.
 * @param self Battle end object.
 */
void update_end_music(Battle254820Object* self)
{
    s32 music_id;
    s32 step = self->unk24;

    switch (step)
    {
    case 0:
        if (self->unk14 < 3)
        {
            return;
        }

        if (self->unk100_bits.bit1 != 0 || self->unk101_bits.bit4 != 0)
        {
            if (resident_sound_is_music_playing(g_sound, -1) != 0)
            {
                s32 fade_frames = (s32)self->unk64 - 0x78;

                if (fade_frames < 0)
                {
                    fade_frames = 0;
                }

                if (resident_sound_stop_music(g_sound, fade_frames, -1) != 0)
                {
                    self->unk24++;
                    return;
                }
            }
            else
            {
                self->unk24++;
                return;
            }
        }
        else
        {
            self->unk24 = step + 1;
            return;
        }

        break;
    case 1:
        if (self->unk100_bits.bit1 != 0 && self->unk101_bits.bit4 == 0)
        {
            if (self->unk100_bits.bit2 != 0)
            {
                if ((g_battle->status->unk07 & 7) == 1)
                {
                    music_id = 0x12;
                }
                else
                {
                    music_id = 0x49;
                }

                if ((resident_sound_play_music(g_sound, music_id, 1, 0, 0) & 0xFF) == 1)
                {
                    self->unk24++;
                    return;
                }
            }
        }
        else
        {
            self->unk24++;
            return;
        }

        break;
    case 2:
        s32 flags = self->unk100;

        if (self->unk100_bits.bit4 != 0)
        {
            bool is_stopped = 0;

            if (!(flags & 1))
            {
                if (resident_sound_is_music_playing(g_sound, -1) == 0)
                {
                    is_stopped = 1;
                }
                else
                {
                    s32 end_fade_frames = self->unk30 - 0x78;

                    if (end_fade_frames < 0)
                    {
                        end_fade_frames = 0;
                    }

                    if (resident_sound_stop_music(g_sound, end_fade_frames, -1) != 0)
                    {
                        is_stopped = 1;
                    }
                }
            }
            else
            {
                is_stopped = 1;
            }

            if (is_stopped)
            {
                self->unk24++;
                return;
            }
        }

        break;
    case 3:
        self->unk28++;

        if (self->unk28 > 4)
        {
            self->unk28 = 0;
            self->unk24++;
            return;
        }

        break;
    default:
        self->unk100_bits.bit5 = 1;
        break;
    }
}

struct Battle254AC0Actor
{
    u8 unk00[0x543];
    u8 unk543;
    u8 unk544[0x640];
    Battle252870Record* unkb84;
};

struct Battle254AC0Request
{
    u8 unk00_0 : 1;
    u8 unk00_1 : 1;
    u8 unk00_2 : 3;
    u8 unk00_5 : 1;
    u8 unk01[0x1];
    s16 unk02;
    u8 unk04[0x8];
    s32 unk0c;
    u8 unk10[0xC];
};

struct Battle254AC0Buffer
{
    u8 unk00_0 : 1;
    u8 unk01[0x7];
    s32 unk08;
    u8 unk0c[0x20];
};

struct Battle254AC0Buffers
{
    u8 unk00[0x14];
    Battle254AC0Buffer unk14[48];
    u8 unk854[0xC];
    u8 unk860;
};

struct Battle254AC0Queue
{
    u8 unk00[0x18];
    Battle254AC0Request unk18[56];
    Battle254AC0Buffers* unk638;
    u8 unk63c[0xF];
    u8 unk64b;
};

struct Battle254AC0Object
{
    u8 unk00[0x3C];
    s32 unk3c;
    u8 unk40[0x8];
    s32 unk48;
    u8 unk4c[0x4];
    s32 unk50;
    u8 unk54[0x54];
    Battle254AC0Queue* unka8;
    u8 unkac[0x20];
    Battle254AC0Actor* unkcc[3];
    void* unkd8[3];
    s32 unke4[3];
};

struct Battle254AC0LineData
{
    u16 unk00[5];
};

typedef Battle254AC0LineData Battle254AC0Lines __attribute__((aligned(8)));

extern Battle254AC0Lines D_3DCC58;

extern Battle254AC0Lines D_3DCC68;

extern Battle254AC0Lines D_3DCC78;

extern Battle254AC0Lines D_3DCC88;

extern Battle254AC0Lines D_3DCC98;

extern Battle254AC0Lines D_3DCCA8;

extern Battle254AC0Lines D_3DCCB8;

extern Battle254AC0Lines D_3DCCC8;

/**
 * @brief Decode the health of a status.
 * @param status Status to read.
 * @return Health, or 1 if the checksum is wrong.
 */
static inline s32 get_health(Battle252870Record* status)
{
    if (status->unk84 != (status->unka8 ^ (status->unk04 ^ (status->unk06 + status->unka8))))
    {
        return 1;
    }

    return status->unk04 ^ 0x7E93;
}

/**
 * @brief Return the state of a queued request.
 * @param queue Request queue.
 * @param index Request number.
 * @return 0 if ready, 1 for a bad number, 2 if unused, 3 if not finished, 4 if its flag bit 5 is set.
 */
static inline s32 get_request_state(Battle254AC0Queue* queue, s32 index)
{
    if (index > 0x37 || index < 0)
    {
        return 1;
    }

    Battle254AC0Request* request = &queue->unk18[index];
    s32 used = request->unk00_0;

    if (!used)
    {
        return 2;
    }

    if (!used || !request->unk00_1)
    {
        return 3;
    }

    if (request->unk00_5)
    {
        return 4;
    }

    return 0;
}

/**
 * @brief Take the data out of a buffer and mark the buffer as unused.
 * @param buffers Buffer list.
 * @param index Buffer number.
 * @return Data, or 0 for a bad number.
 */
static inline s32 take_buffer(Battle254AC0Buffers* buffers, s32 index)
{
    if (index > 0x2F || index < 0)
    {
        return 0;
    }

    Battle254AC0Buffer* buffer = &buffers->unk14[index];
    buffer->unk00_0 = 0;
    buffers->unk860--;
    s32 result = buffer->unk08;
    buffer->unk08 = 0;
    return result;
}

/**
 * @brief Take the data out of a request and mark the request as unused.
 * @param queue Request queue.
 * @param index Request number.
 * @return Data of the request or of its buffer, or 0 for a bad number.
 */
static inline s32 take_request(Battle254AC0Queue* queue, s32 index)
{
    s32 result;

    if (index > 0x37 || index < 0)
    {
        return 0;
    }

    Battle254AC0Request* request = &queue->unk18[index];
    request->unk00_0 = 0;
    queue->unk64b--;
    s32 buffer = request->unk02;

    if (buffer == -1)
    {
        result = request->unk0c;
        request->unk0c = 0;
    }
    else
    {
        result = take_buffer(queue->unk638, buffer);
        request->unk02 = -1;
    }

    return result;
}

/**
 * @brief Read a voice line for each member that leveled up and play it when the member is shown.
 * The line depends on the character and its level.
 * @param self Battle end object.
 */
void update_level_up_voices(Battle254AC0Object* self)
{
    Battle254AC0LineData lines1 = D_3DCC58;
    Battle254AC0LineData lines2 = D_3DCC68;
    Battle254AC0LineData lines3 = D_3DCC78;
    Battle254AC0LineData lines4 = D_3DCC88;
    Battle254AC0LineData lines5 = D_3DCC98;
    Battle254AC0LineData lines6 = D_3DCCA8;
    Battle254AC0LineData lines7 = D_3DCCB8;
    Battle254AC0LineData lines8 = D_3DCCC8;
    u16* lines[8] = {lines1.unk00, lines2.unk00, lines3.unk00, lines4.unk00,
                     lines5.unk00, lines6.unk00, lines7.unk00, lines8.unk00};

    switch (self->unk3c)
    {
    case 0:
        break;

    case 1:
    {
        s32 loaded = 0;

        for (s32 i = 0; i < self->unk50; i++)
        {
            Battle252870Record* status = self->unkcc[i]->unkb84;
            s32 kind = status->unk00;
            s32 health = get_health(status);
            s32 count;
            s32 first;

            if (health < 50)
            {
                count = health / 10 + 1;
                first = 0;
            }
            else if (health < 70)
            {
                count = 4;
                first = 1;
            }
            else if (health < 100)
            {
                count = 3;
                first = 2;
            }
            else
            {
                count = 2;
                first = 3;
            }

            u16* choices = lines[kind - 1];
            s32 line = choices[first + func_0010D570(count)];
            void* heap = g_battle->app;
            void* data = (void*)allocate_low_block((Battle1DF530Object*)heap, func_0011F340(D_1B6610, line), 0x80);
            func_0013DAA0(0);

            if (data != 0)
            {
                s32 request = queue_file_read((Battle2584D0Object3*)self->unka8, line, (s32)data, 0, 0, 0, 0, 0x34BC0, 1);

                if (request >= 0)
                {
                    self->unke4[i] = request;
                    loaded++;
                    self->unkd8[i] = data;
                }
                else
                {
                    func_00100D60(data);
                    data = 0;
                }
            }

            if (data == 0)
            {
                self->unkd8[i] = 0;
                self->unk48++;
            }
        }

        if (loaded <= 0)
        {
            self->unk3c = 4;
            return;
        }

        self->unk3c++;
        break;
    }

    case 2:
        for (s32 i = 0; i < self->unk50; i++)
        {
            s32 request = self->unke4[i];

            if (self->unkd8[i] != 0 && request != -1)
            {
                if (get_request_state(self->unka8, request) == 0)
                {
                    take_request(self->unka8, request);
                    self->unke4[i] = -1;
                    self->unk48++;
                }
            }
        }

        if (self->unk48 >= self->unk50)
        {
            self->unk3c++;
        }

        break;

    case 3:
    {
        s32 finished = 0;

        for (s32 i = 0; i < self->unk50; i++)
        {
            if (self->unkd8[i] != 0)
            {
                if (self->unkcc[i]->unk543 & 1)
                {
                    if (play_battle_end_voice((BattleActor*)self->unkcc[i], (s32)self->unkd8[i]) <= -1)
                    {
                        func_00100D60(self->unkd8[i]);
                    }

                    self->unkd8[i] = 0;
                    finished++;
                }
            }
            else
            {
                finished++;
            }
        }

        if (finished >= self->unk50)
        {
            self->unk3c++;
        }

        break;
    }
    }
}

struct Battle2550F0Object7
{
    u8 unk00[0x2C];
    s32 unk2c[3];
    s32 unk38;
    u8 unk3c[0x4];
    s32 unk40;
    s32 unk44;
    u8 unk48[0x4];
    s32 unk4c;
    u8 unk50[0x58];
    Battle2550F0Object4* unka8;
    BattleEndVoiceQueue* unkac;
    u8 unkb0[0x4];
    Battle2550F0Object9* unkb4[3];
    s32 unkc0[15];
    union
    {
        u8 unkfc;
        BattleFlagBits unkfc_bits;
    };
};

struct Battle2550F0Object2Bits2c
{
    u8 bit0 : 7;
    u8 bit7 : 1;
};

struct Battle2550F0Object2
{
    u8 unk00[0x18];
    s32 unk18;
    u8 unk1c[0x10];
    union
    {
    u8 unk2c;
    Battle2550F0Object2Bits2c unk2c_bits;
    };
    u8 unk2d[0x3B];
    BattleStatus* unk68;
};

struct Battle2550F0Object9
{
    u8 unk00[0xB84];
    Battle2550F0Object10* unkb84;
};

struct Battle2550F0Object10
{
    s16 unk00;
};

struct Battle2550F0Object11Bits0
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 3;
    u8 bit5 : 1;
    u8 bit6 : 2;
};

struct Battle2550F0Object11
{
    union
    {
    u8 unk00;
    Battle2550F0Object11Bits0 unk00_bits;
    };
    u8 unk01[0x1B];
};

struct Battle2550F0Object4
{
    u8 unk00[0x18];
    Battle2550F0Object11 unk18[56];
    Battle2550F0Object12* unk638;
    u8 unk63c[0xF];
    u8 unk64b;
};

struct Battle2550F0Object5Bits0
{
    u8 bit0 : 1;
    u8 bit1 : 7;
};

struct Battle2550F0Object5
{
    union
    {
    u8 unk00;
    Battle2550F0Object5Bits0 unk00_bits;
    };
    u8 unk01[0x1];
    s16 unk02;
    u8 unk04[0x8];
    s32 unk0c;
};

struct Battle2550F0Object6Bits0
{
    u8 bit0 : 1;
    u8 bit1 : 7;
};

struct Battle2550F0Object6
{
    union
    {
    u8 unk00;
    Battle2550F0Object6Bits0 unk00_bits;
    };
    u8 unk01[0x7];
    s32 unk08;
    u8 unk0c[0x20];
};

struct Battle2550F0Object12
{
    u8 unk00[0x14];
    Battle2550F0Object6 unk14[48];
    u8 unk854[0xC];
    u8 unk860;
};

void add_voice_line(void* object0, void* value1, s32 value2, s32 value3, float value4);

/**
 * @brief Take the data out of a list entry and mark the entry as unused.
 * @param list List to change.
 * @param index Entry number.
 * @return Data, or 0 for a bad number.
 */
static inline s32 take_data(Battle2550F0Object12* list, s32 index)
{
    if (index > 0x2F || index < 0)
    {
        return 0;
    }

    Battle2550F0Object6* target = &list->unk14[index];
    target->unk00_bits.bit0 = 0;
    list->unk860--;
    s32 result = target->unk08;
    target->unk08 = 0;
    return result;
}

/**
 * @brief Return how long the battle took.
 * @param battle Battle to read.
 * @return Length in frames.
 */
static inline s32 get_battle_frames(const Battle2550F0Object2* battle)
{
    return battle->unk68->battle_frames;
}

/**
 * @brief Read the voice lines the winners say and hand them to the voice queue.
 * The line depends on how long and how hard the battle was.
 * @param self Battle end object.
 */
void update_victory_voices(Battle2550F0Object7* self)
{
    s32 request_state;
    s32 data;
    s32 step = self->unk38;

    switch (step)
    {
    case 0:
        break;
    case 1:
        s32 queued_count = 0;

        for (s32 j = 0; j < self->unk40; j++)
        {
            Battle2550F0Object2* battle = (Battle2550F0Object2*)g_battle;
            BattleStatus* status = battle->unk68;
            s32 file_id = func_0041E7D0(self->unkb4[j]->unkb84->unk00, get_battle_frames(battle), status->party_damage_taken, self->unk4c, status->down_count);

            void* app = (void*)((Battle2550F0Object2*)g_battle)->unk18;
            void* buffer = (void*)allocate_low_block((Battle1DF530Object*)app, (func_0011F340(D_1B6610, file_id)), (s32)0x80);
            func_0013DAA0(0);

            if (buffer != 0)
            {
                s32 new_request = queue_file_read((Battle2584D0Object3*)self->unka8, file_id, (s32)buffer, 0, 0, 0, 0, 0x34BC0, 1);

                if (new_request >= 0)
                {
                    self->unk2c[j] = new_request;
                    queued_count++;
                    self->unkc0[j] = (s32)buffer;
                }
                else
                {
                    func_00100D60(buffer);
                    buffer = 0;
                }
            }

            if (buffer == 0)
            {
                self->unkc0[j] = 0;
                self->unk44++;
            }
        }

        if (queued_count <= 0)
        {
            self->unk38 = 4;
            return;
        }

        self->unk38++;
        break;
    case 2:
        for (s32 i = 0; i < self->unk40; i++)
        {
            s32 request = self->unk2c[i];

            if (self->unkc0[i] != 0 && request != -1)
            {
                Battle2550F0Object4* reader = self->unka8;

                if (request > 0x37 || request < 0)
                {
                    request_state = 1;
                }
                else
                {
                    s32 flags = reader->unk18[request].unk00;
                    s32 is_used = flags & 1;

                    if (is_used == 0)
                    {
                        request_state = 2;
                    }
                    else if (is_used == 0 || reader->unk18[request].unk00_bits.bit1 == 0)
                    {
                        request_state = 3;
                    }
                    else if (reader->unk18[request].unk00_bits.bit5 != 0)
                    {
                        request_state = 4;
                    }
                    else
                    {
                        request_state = 0;
                    }
                }

                if (request_state == 0)
                {
                    if (request > 0x37 || request < 0)
                    {
                        data = 0;
                    }
                    else
                    {
                        Battle2550F0Object5* read_entry = (Battle2550F0Object5*)&reader->unk18[request];
                        read_entry->unk00_bits.bit0 = 0;
                        reader->unk64b--;
                        s32 decompression = read_entry->unk02;
                        Battle2550F0Object5* used_entry = read_entry;

                        if (decompression == -1)
                        {
                            data = used_entry->unk0c;
                            used_entry->unk0c = 0;
                        }
                        else
                        {
                            data = take_data(reader->unk638, decompression);
                            used_entry->unk02 = -1;
                        }
                    }

                    add_voice_line(self->unkac, self->unkb4[i], data, self->unkc0[i], 10.0f);
                    self->unk2c[i] = -1;
                    self->unk44++;
                }
            }
        }

        if (self->unk40 <= self->unk44)
        {
            self->unk38++;
        }

        break;
    case 3:
        if (self->unkfc_bits.ignores_gravity != 0)
        {
            self->unkac->is_started = 1;
            self->unk38++;
        }

        break;
    }
}

struct Battle255530Leader
{
    u8 unk00[0x50];
    float unk50;
    u8 unk54[0xF4];
    s32 unk148;
    u8 unk14c[0xC];
    float unk158;
    u8 unk15c[0x4];
    float unk160;
    u8 unk164[0xA3];
    u8 unk207;
    u8 unk208[0x4];
    u8 unk20c;
};

struct Battle255530Text
{
    u8 unk00[0x4];
    s32 unk04;
    u8* unk08;
    u8 unk0c[0xC];
    s32 unk18;
    s32 unk1c;
};

class Battle255530Panel
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    u8 unk04[0x18];
    Battle255530Text* unk1c;
    u8 unk20[0x9C];
    Battle255530Text* unkbc;
    u8 unkc0[0x14];
};

struct Battle255530Slot
{
    u8 unk00;
    u8 unk01[0x7F];
};

struct Battle255530Slots
{
    u8 unk00[0xE0];
    Battle255530Slot unke0[48];
    u8 unk18e0[0x10];
    s32 unk18f0;
};

struct Battle255530Heap
{
    u8 unk00[0x78];
    Battle255530Leader* unk78;
    u8 unk7c[0x20];
    Battle255530Slots* unk9c;
    u8 unka0[0x8];
    BattleData_18_ac* unka8;
    u8 unkac[0x48];
    BattleEndFileLoader* unkf4;
};

struct Battle255530Scene
{
    u8 unk00[0x1];
    u8 unk01;
    u8 unk02[0x5];
    u8 unk07_0 : 3;
    u8 unk08[0x2];
    s16 unk0a;
    u8 unk0c[0x8C];
    float unk98;
    float unk9c;
    u8 unka0[0x40];
    Battle255530Panel* unke0;
};

struct Battle255530Queue
{
    u8 unk00[0x644];
    s32 unk644;
    u8 unk648;
    u8 unk649;
    u8 unk64a;
};

struct Battle255530Resources
{
    u8 unk00[0xF17D];
    u8 unkf17d;
};

class Battle255530Window
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    u8 unk04[0x150];
    s32 unk154;
    u8 unk158[0x37];
    u8 unk18f;
    u8 unk190;
};

struct Battle255530Actor
{
    u8 unk00[0x543];
    u8 unk543_0 : 1;
};

struct Battle255530Archive
{
    u8 unk00[0x874];
    s32 unk874;
};

class Battle255530Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    u8 unk04[0x10];
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    s32 unk20;
    s32 unk24;
    u8 unk28[0x8];
    s32 unk30;
    s32 unk34;
    s32 unk38;
    s32 unk3c;
    u8 unk40[0x10];
    s32 unk50;
    s32 unk54;
    float unk58;
    float unk5c;
    float unk60;
    float unk64;
    float unk68;
    float unk6c;
    float unk70;
    float unk74;
    float unk78;
    u8 unk7c[0x14];
    s32 unk90;
    void* unk94;
    u8 unk98[0x4];
    Battle255530Window* unk9c;
    Battle255530Window* unka0;
    BattleGameOver* unka4;
    Battle255530Queue* unka8;
    u8 unkac[0x44];
    Battle255530Actor* unkf0;
    u8 unkf4[0x4];
    u16 unkf8;
    u16 unkfa;
    u8 unkfc_0 : 1;
    u8 unkfc_1 : 1;
    u8 unkfc_2 : 1;
    u8 unkfc_3 : 1;
    u8 unkfc_4 : 1;
    u8 unkfc_5 : 1;
    u8 unkfc_6 : 1;
    u8 unkfc_7 : 1;
    u8 unkfd_0 : 1;
    u8 unkfd_1 : 1;
    u8 unkfd_2 : 1;
    u8 unkfd_3 : 1;
    u8 unkfd_4 : 1;
    u8 unkfd_5 : 1;
};

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Test whether no resource is being loaded.
 * @return True if the resource queue is idle.
 */
static inline bool is_resource_queue_idle()
{
    return is_equal((u8)func_00102D90(D_1B6614), 0);
}

/**
 * @brief Clear the marks and slots of the battle scene.
 */
static inline void clear_marks()
{
    Battle255530Slot* slot;
    s32 i;
    memset_guess(((Battle255530Heap*)g_battle->app)->unka8->unkf0, 0, 0x800);
    Battle255530Slots* slots = ((Battle255530Heap*)g_battle->app)->unk9c;
    slot = slots->unke0;

    for (i = 0; i < 48; i++)
    {
        slot[i].unk00 = 0;
    }

    slots->unk18f0 = 0;
}

/**
 * @brief Close and release both windows.
 * @param self Owner of the windows.
 */
static inline void close_windows(Battle255530Object* self)
{
    if (self->unk9c != 0)
    {
        func_004D7EB0(self->unk9c);
        self->unk9c->func_slot10();
        self->unk9c = 0;
    }

    if (self->unka0 != 0)
    {
        func_004D7EB0(self->unka0);
        self->unka0->func_slot10();
        self->unka0 = 0;
    }
}

/**
 * @brief Close both windows in the first step and go on to the next step.
 * @param self Owner of the windows.
 */
static inline void close_windows_once(Battle255530Object* self)
{
    switch (self->unk18)
    {
    case 0:
        close_windows(self);
        self->unk18++;
        break;
    }
}

/**
 * @brief Play a sound at full volume in the center.
 * @param id Sound number.
 */
static inline void play_sound(s32 id)
{
    func_00112FE0(D_1B6624, id, 0, 0, 0x7F, 0x40, 0);
}

/**
 * @brief Copy the characters of a text.
 * @param output Text to change; its length is used.
 * @param input Text to copy.
 */
static inline void copy_text(Battle255530Text* output, const Battle255530Text* input)
{
    s32 length = output->unk04;

    for (s32 i = 0; i < length; i++)
    {
        output->unk08[i] = input->unk08[i];
    }
}

/**
 * @brief Return the result panel of the battle.
 * @return Panel.
 */
static inline Battle255530Panel* get_panel()
{
    return ((Battle255530Scene*)g_battle->status)->unke0;
}

/**
 * @brief Run the end of the battle step by step: final blow, victory pose or defeat, rewards, level ups, trophies and the way back to the field.
 */
void BattleEnd::update()
{
    Battle255530Object* self = (Battle255530Object*)this;
    BattleState* game = g_battle;

    if (game->status->phase >= 9)
    {
        func_004D7EB0(self);
        self->func_slot10();
        return;
    }

    if (game->status->pause_flags & 9)
    {
        return;
    }

    self->unk54 = g_battle->pads->pads[0].pressed & g_battle->pads->pads[0].button_mask;

    switch (self->unk14)
    {
    case 0:
        if (func_00102FF0(D_1B6614) && g_battle->pending_boss_file_count <= 0)
        {
            Battle255530Queue* queue = self->unka8;
            queue->unk644 = -1;
            queue->unk64a = 0;
            queue->unk649 = 1;

            for (s32 i = 0; i < 0x38; i++)
            {
                func_00103FD0(D_1B6614, 0, 0, i + 0x80000100, -1, 0);
            }

            self->unk14++;
        }

        break;

    case 1:
        if (is_resource_queue_idle())
        {
            reset_file_reader((Battle258DB0Object*)self->unka8);

            if (self->unkfc_6)
            {
                self->unk38 = 1;
            }

            if (self->unk50 > 0)
            {
                self->unk3c = 1;
            }

            self->unk14++;
        }

        break;

    case 2:
    {
        BattleEndFileLoader* loader = new (408, D_3E1138) BattleEndFileLoader;

        if (loader != 0)
        {
            g_update_list->append_node(loader, -1);
            ((Battle255530Heap*)g_battle->app)->unkf4 = loader;
            func_004D7EB0(((Battle255530Scene*)g_battle->status)->unke0);

            if (g_battle->dying_boss_count > 0 && ((Battle255530Scene*)g_battle->status)->unk0a != 0xF6 && !self->unkfd_4)
            {
                Battle255530Leader* leader = ((Battle255530Heap*)g_battle->app)->unk78;

                if ((s32)g_battle->dying_boss != 0)
                {
                    leader->unk148 = (s32)g_battle->dying_boss;
                }

                set_camera_mode((Battle2492C0Object6*)leader, 0xF, 1);
            }

            self->unk14++;
        }

        break;
    }

    case 3:
        if (!(self->unk58 <= 0.0f))
        {
            self->unk58 -= g_battle->frame_ticks;
        }
        else if (self->unk24 > 0)
        {
            self->unk58 = 0.0f;

            if (((Battle255530Scene*)g_battle->status)->unk07_0 != 1 && g_battle->dying_boss_count <= 0)
            {
                self->unkfc_2 = 1;
            }

            stop_battle_actors((Battle254640Object2*)self, 0);

            if (self->unkfc_3)
            {
                self->unk14 += 2;
            }
            else
            {
                self->unk14++;
            }
        }

        break;

    case 4:
    {
        float level = ((Battle255530Scene*)g_battle->status)->unk98;
        level += 0.015f * static_cast<float>(g_battle->frame_ticks);

        if (!(level < 1.0f))
        {
            level = 1.0f;
            self->unk14++;
        }

        ((Battle255530Scene*)g_battle->status)->unk98 = level;
        break;
    }

    case 5:
        self->unk58 += g_battle->frame_ticks;

        if (!(self->unk58 < self->unk5c) && (self->unk38 <= 0 || self->unk38 > 2) && (self->unk3c <= 0 || self->unk3c > 2) && g_battle->dying_boss_count <= 0)
        {
            if (((Battle255530Scene*)g_battle->status)->unk07_0 != 1)
            {
                self->unkfc_2 = 1;
            }

            stop_battle_actors((Battle254640Object2*)self, 1);
            ((Battle255530Scene*)g_battle->status)->unk01 = 7;
            self->unk58 = 0.0f;
            self->unkfc_7 = 1;

            start_pad_motor_fade(g_battle->pads, 0, 1, 0, 0, 0);
            start_pad_motor_fade(g_battle->pads, 0, 0, 0, 0, 0);
            self->unk5c = 0.0f;
            s32 kind = ((Battle255530Scene*)g_battle->status)->unk07_0;
            u8 split = 0;

            if (kind == 0)
            {
                clear_marks();
                place_winning_party((Battle254420Object2*)self);
                start_victory_camera((Battle254260Object3*)self);

                if (self->unkfd_1)
                {
                    self->unk60 = 50.0f;
                }
                else
                {
                    self->unk60 = 0.0f;
                }
            }
            else if (kind == 1)
            {
                self->unkfc_2 = 1;

                if (self->unkfd_0)
                {
                    self->unk60 = 50.0f;
                }
                else
                {
                    clear_marks();
                    start_defeat_camera((Battle254050Object7*)self);
                    BattleGameOver* menu = new (525, D_3E1138) BattleGameOver;

                    self->unka4 = menu;

                    if (self->unka4 != 0)
                    {
                        if (set_up_game_over_screen((Battle209260Object6*)self->unka4))
                        {
                            ((LibUpdateList*)g_renderer)->append_node(self->unka4, -1);
                        }
                        else
                        {
                            delete self->unka4;
                            self->unka4 = 0;
                        }
                    }
                }
            }
            else if (kind == 3)
            {
                self->unk60 = 15.0f;
            }
            else if (kind == 2)
            {
                self->unk60 = 10.0f;
            }

            give_battle_rewards((Battle253C80Object4*)self);
            self->unk14++;
        }

        break;

    case 6:
    {
        s32 kind = ((Battle255530Scene*)g_battle->status)->unk07_0;

        if (self->unk9c != 0 && (kind == 0 || kind == 2 || kind == 3))
        {
            switch (self->unk18)
            {
            case 0:
                if (kind == 0 && !self->unkfd_1)
                {
                    if (is_equal(self->unk9c->unk154, 0))
                    {
                        self->unk18++;
                    }
                }
                else
                {
                    self->unk18 = 4;
                }

                break;

            case 1:
                if (!show_next_level_up((Battle2539C0Object3*)self))
                {
                    ((Battle255530Heap*)g_battle->app)->unk78->unk50 = 1.0f;
                    self->unk18 = 4;
                }
                else
                {
                    self->unk68 = ((Battle255530Heap*)g_battle->app)->unk78->unk50 = 0.05f;
                    self->unk18++;
                }

                break;

            case 2:
            {
                Battle255530Leader* leader = ((Battle255530Heap*)g_battle->app)->unk78;

                if (self->unkf0 != 0)
                {
                    leader->unk148 = (s32)self->unkf0;
                }

                set_camera_mode((Battle2492C0Object6*)leader, 8, 1);
                leader->unk207 = 7;
                play_sound(0x12);
                self->unk18++;
                break;
            }

            case 3:
                if (self->unk68 < 1.0f)
                {
                    self->unk68 += 0.045f;

                    if (!(self->unk68 <= 1.0f))
                    {
                        self->unk68 = 1.0f;
                    }

                    ((Battle255530Heap*)g_battle->app)->unk78->unk50 = self->unk68;
                }

                if (self->unk1c >= 10)
                {
                    self->unkf0->unk543_0 = 1;
                }
                else
                {
                    self->unk1c++;
                }

                if (!(self->unk68 < 1.0f) && self->unk1c >= 10 && is_equal(self->unk9c->unk154, 0))
                {
                    self->unk1c = 0;
                    self->unk18 = 1;
                }

                break;

            case 4:
                if (start_trophy_save((Battle2537D0Object8*)self))
                {
                    if (!self->unkfd_4)
                    {
                        play_sound(0x14);
                    }

                    self->unk60 = 0.0f;
                    self->unk18++;
                }
                else
                {
                    if (self->unkfd_4 && ((Battle255530Scene*)g_battle->status)->unk0a == 0xF6)
                    {
                        self->unk5c = -220.0f;
                    }
                    else
                    {
                        self->unk5c = -self->unk60;
                    }

                    self->unk18 = 0xFF;
                }

                break;

            case 5:
                if (self->unk9c->unk18f)
                {
                    Battle255530Leader* leader = ((Battle255530Heap*)g_battle->app)->unk78;

                    if (!self->unkfd_2)
                    {
                        FieldVec4A position;
                        FieldVec4A limits;
                        position.x = 0.0f;
                        position.y = 0.0f;
                        position.z = 0.0f;
                        position.w = 0.0f;

                        // TODO: adding zero to both pointers looks odd, but it's what keeps their copies ahead of the limit; I haven't found the original form.
                        void* view = leader;
                        view = (u8*)view + 0;
                        void* start = &position;
                        start = (u8*)start + 0;
                        limits.w = 999.9f;
                        start_battle_camera_shake((BattleCamera*)view, (Battle249480Object2*)start, (Battle249480Object3*)&limits, 0.0f, 0.0f);
                        func_004DD4E0(g_display_manager, D_1B667C, 1, 1, 0, 4, 0xFFEA83);
                        self->unkfd_2 = 1;
                    }

                    self->unk6c = self->unk70 = leader->unk160;
                    self->unk74 = self->unk78 = leader->unk158;
                    leader->unk20c = 0;
                    self->unkfd_5 = 1;
                    self->unk18++;
                }

                break;

            case 6:
                if (is_equal(self->unk9c->unk154, 0))
                {
                    self->unkfd_3 = self->unk9c->unk190;
                    self->unk18++;
                }

                break;

            default:
                close_windows(self);
                self->unk18 = 0;
                self->unk14 += 2;
                break;
            }

            if (self->unk18 >= 6 && self->unk18 < 8)
            {
                float elapsed = g_battle->frame_ticks;

                if (self->unk18 == 6)
                {
                    self->unk6c -= 120.0f * elapsed;

                    if (self->unk6c < 0.1f)
                    {
                        self->unk6c = 0.1f;
                    }
                }

                Battle255530Leader* leader = ((Battle255530Heap*)g_battle->app)->unk78;
                leader->unk160 = self->unk6c;
                leader->unk158 = self->unk74;
            }
        }
        else if (self->unka4 != 0)
        {
            close_windows_once(self);

            if (self->unk54 & (self->unkfa | self->unkf8))
            {
                self->unk14++;
            }
        }
        else
        {
            close_windows_once(self);
            self->unk60 -= g_battle->frame_ticks;

            if (self->unk60 <= 0.0f)
            {
                self->unk14 += 2;
            }
        }

        break;
    }

    case 7:
        if (self->unka4->is_ready)
        {
            func_00210130(self->unka4);
            self->unk14++;
        }

        break;

    case 8:
    {
        bool ready;
        BattleEndFileLoader* loader = ((Battle255530Heap*)g_battle->app)->unkf4;
        self->unk5c += g_battle->frame_ticks;
        ready = false;

        if (self->unkfd_4 && ((Battle255530Scene*)g_battle->status)->unk0a == 0xF6)
        {
            if (!(self->unk5c < 0.0f))
            {
                ready = true;
            }
        }
        else if (loader->is_finished || !loader->has_all_memory || !(self->unk5c < 14.0f))
        {
            ready = true;
        }

        if (ready)
        {
            func_00100D60(self->unk94);
            self->unk94 = 0;
            self->unk5c = 0.0f;
            self->unk14++;
        }

        break;
    }

    case 9:
        if (self->unk24 >= 2 && (!self->unkfc_6 || self->unk38 >= 4) && (self->unk50 <= 0 || self->unk3c >= 4))
        {
            BattleEndFileLoader* loader = ((Battle255530Heap*)g_battle->app)->unkf4;
            float time;

            if (loader->is_finished || !loader->has_all_memory)
            {
                time = 45.0f;
            }
            else
            {
                s32 size = ((Battle255530Archive*)resident_find_entry(resident_get_entry_table(resident_get_system()), 5))->unk874;
                time = 40.0f;

                if (size < 0x1B0)
                {
                    time += 22.0f;
                }
                else if (size >= 0x356)
                {
                    if (size >= 0x426)
                    {
                        time -= 15.0f;
                        self->unk34 = self->unk34 * 4 / 10;
                    }
                    else
                    {
                        time -= 10.0f;
                        self->unk34 = self->unk34 * 6 / 10;
                    }
                }

                time += (float)self->unk34;

                if ((u32)(size - 0xFB) <= 11 || size == 0x2B2)
                {
                    time += 45.0f;
                }

                if (time < 45.0f)
                {
                    time = 45.0f;
                }
            }

            if (((Battle255530Resources*)D_1B6610)->unkf17d != 0)
            {
                time -= 60.0f;

                if (time < 45.0f)
                {
                    time = 45.0f;
                }
            }

            if (self->unkfd_4)
            {
                if (((Battle255530Scene*)g_battle->status)->unk0a == 0xF6)
                {
                    Battle255530Leader* leader = ((Battle255530Heap*)g_battle->app)->unk78;
                    set_camera_mode((Battle2492C0Object6*)leader, 0x10, 1);

                    if (self->unkfd_5)
                    {
                        leader->unk20c = 1;
                    }

                    time = 320.0f;
                }
                else
                {
                    time += 60.0f;
                }
            }

            ((Battle255530Scene*)g_battle->status)->unk9c = time;
            ((Battle255530Scene*)g_battle->status)->unk01 = 8;
            self->unk30 = (s32)time + 6;
            Battle255530Panel* panel = get_panel();

            if (panel != 0)
            {
                if (!self->unkfd_3 && self->unk90 > 0)
                {
                    Battle255530Text* text = panel->unkbc;
                    s32 input = text->unk18;
                    s32 checksum;
                    func_0046BD80(text, &input, &checksum);

                    if (text->unk1c == checksum)
                    {
                        copy_text(panel->unk1c, panel->unkbc);
                        func_0046BCB0(panel->unk1c);
                    }
                }

                get_panel()->func_slot10();
                ((Battle255530Scene*)g_battle->status)->unke0 = 0;
            }

            self->unkfc_4 = 1;
            self->unk14++;
        }

        break;

    default:
        if (self->unkfc_5)
        {
            func_004D7EB0(self);
            self->func_slot10();
            return;
        }

        break;
    }

    update_victory_voices((Battle2550F0Object7*)self);
    update_level_up_voices((Battle254AC0Object*)self);
    update_end_music((Battle254820Object*)self);
    unpack_save_icon((Battle253560Object6*)self);
}
#pragma pop

/** @brief Release the battle end object and its rewards. */
BattleEnd::~BattleEnd()
{
    if (unkb0 != 0)
    {
        lib_object_detach_owner(unkb0);
        unkb0->destroy();
        unkb0 = 0;
    }

    operator delete(unkf4);
    unkf4 = 0;
}

struct Battle256CC0Object
{
    BattlePads* unk00;
    BattleData_4* unk04;
    u8 unk08[0x10];
    Battle256CC0Object3* unk18;
    u8 unk1c[0x13];
    s8 unk2f;
    u8 unk30[0x38];
    BattleStatus* unk68;
};

struct Battle256CC0Object3
{
    u8 unk00[0x64];
    s32 unk64;
    u8 unk68[0x8];
    Battle256CC0Object5* unk70;
    u8 unk74[0x18];
    BattleData_18_90* unk8c;
    u8 unk90[0x80];
    Battle256CC0Object7* unk110;
    u8 unk114[0xC8];
    BattleEndBits unk1dc;
};

struct Battle256CC0Object5
{
    u8 unk00[0x78];
    Battle256CC0Object7* unk78[1];
};

struct Battle256CC0Object7
{
    u8 unk00[0xB84];
    LibCharacterRecord* unkb84;
};

s32 func_00100E70(u32 size, s32 line, const char* file);

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4

/**
 * @brief Prepare the end of the battle: read the outcome, give the experience, list who speaks and who levels up, and set the times.
 */
BattleEnd::BattleEnd()
{
    unk14 = 0;
    unk18 = 0;
    unk1c = 0;
    unk20 = 0;
    unk24 = 0;
    unk28 = 0;
    unk38 = 0;
    unk3c = 0;
    unk90 = 0;
    unk84 = 0;
    unka4 = 0;
    unk9c = 0;
    unka0 = 0;
    unkb0 = 0;
    unkf4 = 0;
    unk94 = 0;
    unk5c = 0.0f;
    unk60 = 75.0f;
    s32 result_actor_index;
    BattleStatus* status = ((Battle256CC0Object*)g_battle)->unk68;

    if (!(status->setup_flags & 4))
    {
        unkfc_bits.bit0 = 0;
    }
    else
    {
        unkfc_bits.bit0 = 1;
    }

    if (status->setup_flags & 1)
    {
        unkfd_bits.bit0 = 1;
    }
    else
    {
        unkfd_bits.bit0 = 0;
    }

    s32 outcome = ((Battle256CC0Object*)g_battle)->unk68->unk07 & 7;
    unkfd_bits.bit1 = 1;

    if (!(status->setup_flags & 0x10) && outcome == 0)
    {
        unkfd_bits.bit1 = 0;
    }

    if (!(unkfc & 1) && !(status->setup_flags & 8) && outcome != 2 && outcome != 3)
    {
        unkfc_bits.bit1 = 1;
    }
    else
    {
        unkfc_bits.bit1 = 0;
    }

    s32 battle_id = ((Battle256CC0Object*)g_battle)->unk68->battle_id;

    if ((battle_id == 0xF6 || battle_id == 0xF5) && outcome == 0)
    {
        unkfd_bits.bit4 = 1;
    }
    else
    {
        unkfd_bits.bit4 = 0;
    }

    if (outcome == 2 || outcome == 3)
    {
        unk34 = 0x23;
    }
    else
    {
        unk34 = 0;
    }

    if (outcome == 1)
    {
        if (unkfd & 1)
        {
            unk34 = 20;
            unkfc_bits.bit1 = 0;
        }
        else
        {
            u8 enabled = 1;
            ((Battle256CC0Object*)g_battle)->unk18->unk1dc.bit1 = enabled;
            unkfc_bits.bit1 = enabled;
        }
    }

    if (outcome != 0)
    {
        ((Battle256CC0Object*)g_battle)->unk18->unk8c->is_closing = 1;
    }

    unkfc_bits.bit2 = 0;
    unkfc_bits.bit3 = 0;
    unkfc_bits.bit4 = 0;
    unkfc_bits.bit5 = 0;
    unkfc_bits.bit7 = 0;
    unkfd_bits.bit2 = 0;
    unkfd_bits.bit3 = 0;
    unkfd_bits.bit5 = 0;
    BattleData_4* settings = ((Battle256CC0Object*)g_battle)->unk04;
    unkf8 = settings->unk00;
    unkfa = settings->unk02;
    unka8 = ((Battle256CC0Object*)g_battle)->unk18->unk64;

    for (s32 i = 0; i < 3; i++)
    {
        unkb4[i] = 0;
        unkc0[i] = 0;
    }

    unk40 = 0;
    unk44 = 0;
    unk48 = 0;
    unk4c = 0;

    for (s32 i = 0; i < 3; i++)
    {
        unkd8[i] = 0;
        unkcc[i] = 0;
    }

    unk50 = 0;

    if (outcome == 0)
    {
        Battle256CC0Object5* characters = ((Battle256CC0Object*)g_battle)->unk18->unk70;

        if (unkfd_bits.bit1 == 0)
        {
            unkf4 = (Battle252F50Object5*)func_00100E70(0x10, 240, D_3E1138);
            Battle252F50Object5* rewards = unkf4;

            if (rewards != 0)
            {
                unk7c = give_battle_experience(rewards);
                unk80 = unkf4->unk04;
            }
        }

        void* experience_table = (void*)func_00100E70(0x508, 247, D_3E1138);

        if (experience_table != 0)
        {
            experience_table = (void*)func_00403060(experience_table);
        }

        result_actor_index = -1;

        for (s32 i = 0; i < 0xB; i++)
        {
            Battle256CC0Object7* actor = characters->unk78[i];

            if (actor != 0 && actor->unkb84->stat_limit_type == 0 && !battle_actor_is_down((BattleActor*)actor) &&
                !is_out_of_battle((const BattleObjectB84*)actor))
            {
                LibCharacterRecord* record = actor->unkb84;

                if (unkf4 != 0 && experience_table != 0)
                {
                    s32 level = lib_character_level(record);

                    if (func_00402F90(experience_table, level + 1, record, 0) <= 0)
                    {
                        unkcc[unk50] = actor;
                        unk50++;
                    }
                }

                if (((Battle256CC0Object*)g_battle)->unk18->unk110 == actor)
                {
                    result_actor_index = unk40;
                }

                unkb4[unk40] = actor;
                unk4c += character_hp(record);
                unk40++;
            }
        }

        func_00100D60(experience_table);

        if (unk40 != 0)
        {
            if (result_actor_index == -1 || (g_battle->pads->pads[0].held & g_battle->pads->pads[0].button_mask & 0x9000))
            {
                if (unk40 >= 2)
                {
                    for (s32 i = 0; i < 8; i++)
                    {
                        s32 index = func_0010D570(unk40);
                        Battle256CC0Object7* first = unkb4[0];
                        unkb4[0] = unkb4[index];
                        unkb4[index] = first;
                    }
                }
            }
            else
            {
                unkb4[0] = unkb4[result_actor_index];
            }

            unk40 = 1;
            BattleEndVoiceQueue* new_queue = new (296, D_3E1138) BattleEndVoiceQueue;

            unkac = new_queue;
            BattleEndVoiceQueue* voice_queue = unkac;

            if (voice_queue != 0)
            {
                g_update_list->append_node(voice_queue, -1);
            }
        }
        else
        {
            unkac = 0;
        }
    }

    if (unk40 > 0 && unkac != 0 && !(status->setup_flags & 0x20))
    {
        unkfc_bits.bit6 = 1;
    }
    else
    {
        unkfc_bits.bit6 = 0;
    }

    if (unk50 > 0 && status->setup_flags & 0x20)
    {
        unk50 = 0;
    }

    unk5c = 12.0f;

    if (outcome == 2 || outcome == 3)
    {
        unk64 = 35.0f;
        unkfc_bits.bit3 = 1;
        unk58 = unk64;
    }
    else
    {
        ((Battle256CC0Object*)g_battle)->unk68->time_scale = 0.3f;
        unk64 = 34.0f;

        if (outcome == 1)
        {
            unk64 += 20.0f;
            unk5c += 6.0f;
        }

        unk58 = unk64;

        if (((Battle256CC0Object*)g_battle)->unk2f > 0)
        {
            unk64 += 210.0f;
        }

        if (unkfd_bits.bit4 != 0 && ((Battle256CC0Object*)g_battle)->unk68->battle_id == 0xF6)
        {
            unk64 += 260.0f;
        }
    }

    BattleTrophies* trophies = (BattleTrophies*)(s32)((Battle256CC0Object*)g_battle)->unk68->trophies;

    if (unkb4[0] != 0)
    {
        check_win_trophies(trophies, reinterpret_cast<BattleActor*>(unkb4[0]));
    }

    if (outcome == 2)
    {
        count_escape(trophies);
    }
}
#pragma pop
