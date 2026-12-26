#include "overlays/3454-00/interface/battle_end.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_stage.h"
#include "overlays/3454-00/battle_voice_queue.h"
#include "overlays/3454-00/characters/base_polygon.h"
#include "overlays/3454-00/characters/battle_field.h"
#include "overlays/3454-00/characters/character_damage.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/character_status.h"
#include "overlays/3454-00/battle_decompressor.h"
#include "overlays/3454-00/interface/battle_win_calc.h"
#include "overlays/3454-00/interface/bonus_announcement.h"
#include "overlays/3454-00/interface/camera_motion.h"
#include "overlays/3454-00/battle_data_read_manager.h"
#include "overlays/3454-00/system/battle_setup.h"
#include "overlays/3454-00/system/game_over.h"
#include "overlays/3454-00/system/versus_result.h"

class BattleActor;
struct BattleIndexedData;

struct BattleIndexedDataBlock;

struct Battle1F6880Object;
struct Battle252280Object;
struct Battle252280Object4;
struct Battle252280Object5;
struct Battle2532D0Object3;
struct Battle2532D0Object4;
class Battle2537D0Object2;
struct Battle2537D0Object9;
struct Battle2539C0Object11;
class Battle2539C0Object4;
struct Battle2539C0Object6;
struct Battle253C80Object2;
struct Battle253C80Object5;
struct Battle254050Object12;
struct Battle256CC0Object3;
struct Battle270810Object6;
struct CachedDescriptorF2520;
extern u16 D_3DC5A0[];

void func_0040F020(void* object0, void* object1, s32 value2);

s32 func_00411420(void* object0, u8 value1);

s32 func_00411830(void* object0);

s32 func_0042F250(s32 value0, s32 value1, s32 value2, s32 value3, s32 value4);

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
s32 compute_victory_recovery(Battle252280Object* self, BattleActor* actor, Battle252280Object4* hp_gain, Battle252280Object5* mp_gain)
{
    if (actor == 0 || actor->is_down() || is_out_of_battle((const BattleObjectB84*)actor))
    {
        hp_gain->unk00 = 0;
        mp_gain->unk00 = 0;
        self->unk08 = 0;
        return 0;
    }

    LibCharacterEquipment* equipment = (LibCharacterEquipment*)actor->get_equipment();
    s32 stamina;
    LibCharacterRecord* record = actor->record;

    if (equipment->stamina_checksum != (equipment->checksum_salt ^ (equipment->encoded_stamina ^ (equipment->encoded_base_stamina + equipment->encoded_effective_stamina))))
    {
        stamina = 0;
    }
    else
    {
        stamina = equipment->encoded_stamina ^ 0x7E93;
    }

    void* bonus_values = g_battle->bonus_values;

    if (((LibProtectedValues*)bonus_values)->get_large_value() >= 0x1900 && ((LibProtectedValues*)bonus_values)->get_checked_word() & 8)
    {
        stamina = stamina * 0x20 / 0x10;
        stamina += 0x3D8;

        if (stamina > 0x2AE7)
        {
            stamina = 0x2AE7;
        }

        stamina -= 0x3D8;
        self->unk08 = 200;
    }
    else
    {
        self->unk08 = 0;
    }

    s32 hp;

    if (character_max_hp(record) <= 0x1963)
    {
        s32 low_max_hp = character_max_hp(record);
        hp = stamina * low_max_hp / 0x4B0;
    }
    else
    {
        s32 high_max_hp = character_max_hp(record);
        hp = stamina * high_max_hp / 0x708;
    }

    if (hp < 0)
    {
        hp = 0;
    }

    s32 limited_hp = hp + 0x26;

    if (limited_hp > 0x7F6)
    {
        limited_hp = 0x7F6;
    }

    s32 mp;

    if (character_max_mp(record) <= 0x18F)
    {
        s32 low_max_mp = character_max_mp(record);
        mp = stamina * low_max_mp / 0x4B0;
    }
    else
    {
        s32 high_max_mp = character_max_mp(record);
        mp = stamina * high_max_mp / 0x708;
    }

    if (mp < 0)
    {
        mp = 0;
    }

    s32 limited_mp = mp + 0x61;

    if (limited_mp > 0x255)
    {
        limited_mp = 0x255;
    }

    hp_gain->unk00 = limited_hp - 0x26;
    mp_gain->unk00 = limited_mp - 0x61;
    return 1;
}
#pragma pop

struct Battle252870Record
{
    s16 unk00;
    s16 unk02;
    s16 unk04;
    s16 unk6;
    u8 unk8[0x7C];
    s32 unk84;
    u8 unk88[0x20];
    s32 unka8;
    u8 unkac[0x3C];
    s32 unke8;
    u8 unkec[0x20];
    s32 unk10c;
};

struct Battle252870Game
{
    u8 unk00[0x10];
    void* unk10;
    u8 unk14[0x4];
    BattleApp* unk18;
    u8 unk1c[0x16];
    s8 unk32;
    u8 unk33[0x1];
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

    if (g_item_catalog[id - 1].unused)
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
 * @brief Choose what the defeated enemies leave behind: certain drops first, then the battle's own rewards, then drops by chance. Stops at eight.
 * @param defeated Defeated enemies.
 * @param defeated_count Number of them.
 * @param bonus Added to every chance.
 * @param items Receives the item numbers.
 * @param item_count Number of items so far; counts up.
 */
static inline void roll_dropped_items(BattleEnemyActor** defeated, s32 defeated_count, s32 bonus, s32* items, s32& item_count)
{
    for (s32 i = 0; i < defeated_count; i++)
    {
        BattleEnemyActor* actor = defeated[i];

        for (s32 k = 0; k < 2; k++)
        {
            s32 id = actor->get_drop_item(k);

            if (actor->get_drop_chance(k) >= 0xFF && id > 0 && is_droppable(id) && g_game_state->create_item(id, 0, 0, 0, true) != 0)
            {
                actor->encoded_drop_chances[k] = actor->drop_chance_key & 0x3D;
                actor->encoded_drop_items[k] = actor->drop_item_key ^ 0x4CC45916;
                items[item_count++] = id;

                if (item_count >= 8)
                {
                    return;
                }
            }
        }
    }

    for (s32 i = 0; i < ((Battle252870Game*)g_battle)->unk32; i++)
    {
        s32 id = ((Battle252870Game*)g_battle)->unk34[i];

        if (is_droppable(id) && g_game_state->create_item(id, 0, 0, 0, true) != 0)
        {
            items[item_count++] = id;
        }
    }

    if (item_count < 8)
    {
        for (s32 i = 0; i < defeated_count; i++)
        {
            BattleEnemyActor* actor = defeated[i];

            for (s32 k = 0; k < 2; k++)
            {
                s32 chance = actor->get_drop_chance(k);

                if (chance > 0 && actor->get_drop_item(k) != 0)
                {
                    chance += bonus;

                    if ((u32)resident_random_below(0xFF) < chance)
                    {
                        s32 id = actor->get_drop_item(k);

                        if (id > 0 && is_droppable(id) && g_game_state->create_item(id, 0, 0, 0, true) != 0)
                        {
                            items[item_count++] = id;

                            if (item_count >= 8)
                            {
                                return;
                            }
                        }
                    }
                }
            }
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
    BattleEnemyActor* defeated[11];
    s32 count = 0;
    s32 total = 0;
    BattleCharacterManager* group = g_battle->app->characters;

    for (s32 i = 0; i < 11; i++)
    {
        BattlePlayerActor* actor = (BattlePlayerActor*)group->actors[i];

        if (actor != 0 && !((BattleActor*)actor)->is_down() && !is_out_of_battle((const BattleObjectB84*)actor) && ((Battle252870Record*)actor->record)->unk02 == 0)
        {
            count++;
            total += get_health((Battle252870Record*)actor->get_equipment());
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

    if (((LibProtectedValues*)party)->get_large_value() >= 0x1900 && ((s32)((LibProtectedValues*)party)->get_checked_word() & 4))
    {
        rare = true;
        s32 extra = (((s32)resident_next_random_word() & 1) + 4) * 48 / 16;
        bonus += extra + ((s32)resident_next_random_word() & 3);
    }
    else
    {
        rare = false;
    }

    s32 defeated_count = 0;

    for (s32 i = 0; i < 11; i++)
    {
        defeated[i] = 0;
        BattleEnemyActor* actor = (BattleEnemyActor*)group->actors[i];

        if (actor != 0 && actor->is_down() && ((Battle252870Record*)actor->record)->unk02 != 0)
        {
            defeated[defeated_count++] = actor;
        }
    }

    s32 item_count = 0;
    roll_dropped_items(defeated, defeated_count, bonus, items, item_count);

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

struct Battle252F50Object5
{
    s32 unk00;
};

struct Battle252F50Object3
{
    u8 unk00[0x1C];
    s32 unk1c;
};

/**
 * @brief Decode the experience earned in the battle.
 * @param game Battle root.
 * @return Experience.
 */
static inline s32 get_earned_experience(const BattleState* game)
{
    return (game->status->encoded_experience ^ game->status->experience_key) - 0xEB2;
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
    value += 0xC6;

    if (value > high + 0xC6)
    {
        value = high + 0xC6;
    }
    else if (value < 0xC6)
    {
        value = 0xC6;
    }

    value -= 0xC6;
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
    value += 0x2AA;

    if (value > high + 0x2AA)
    {
        value = high + 0x2AA;
    }

    value -= 0x2AA;
    return value;
}

/**
 * @brief Decode the experience of a record.
 * @param record Record to read.
 * @return Experience, or 0 if the checksum is wrong.
 */
static inline s32 get_experience(const LibCharacterRecord* record)
{
    if (record->flags_experience_checksum != (record->checksum_salt ^ (record->encoded_experience ^ (record->encoded_flags + record->checksum_salt))))
    {
        return 0;
    }

    return record->encoded_experience ^ 0x7DE3F7E3;
}

/**
 * @brief Store the experience of a record if its checksum is right.
 * @param record Record to change.
 * @param value New experience, limited to 0 to 999999999.
 */
static inline void set_experience(LibCharacterRecord* record, s32 value)
{
    if (record->flags_experience_checksum == (record->checksum_salt ^ (record->encoded_experience ^ (record->encoded_flags + record->checksum_salt))))
    {
        value += 0x7D71;
        value = ee_movn(value, 0x7D71, value < 0x7D71);
        value = ee_movz(value, 0x3B9B4770, value <= 0x3B9B4770);
        value -= 0x7D71;
        record->encoded_experience = value ^ 0x7DE3F7E3;
        record->flags_experience_checksum = record->checksum_salt ^ (record->encoded_experience ^ (record->encoded_flags + record->checksum_salt));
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
    BattleActor* units[11];
    BattleCharacterManager* team = g_battle->app->characters;
    s32 total = 0;

    for (s32 i = 0; i < 11; i++)
    {
        BattleActor* unit = team->actors[i];

        if (unit != 0 && !unit->is_down() && !is_out_of_battle((const BattleObjectB84*)unit) && unit->record->stat_limit_type == 0)
        {
            units[total++] = unit;
        }
    }

    s32 experience;
    void* party = g_battle->bonus_values;

    if (((LibProtectedValues*)party)->get_large_value() >= 0x1900 && ((s32)((LibProtectedValues*)party)->get_checked_word() & 1))
    {
        experience = get_earned_experience(g_battle) / 16 * 48;
        experience += get_earned_experience(g_battle) % 16 * 48 / 16;
        self->unk00 = 300;
    }
    else
    {
        experience = get_earned_experience(g_battle);
        self->unk00 = 0;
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
        BattleActor* unit = units[i];
        Battle252F50Object3* stats = (Battle252F50Object3*)unit->get_equipment();
        LibCharacterRecord* record = unit->record;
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
    u8 unk00[0x4];
    s32 unk04;
};

struct Battle2532D0Object3
{
    u8 unk00[0x26];
    u8 unk26[14];
    s32 unk34;
    u8 unk38[0x6C];
    u16 unka4;
    u16 unka6;
};

/**
 * @brief Decode the money earned in the battle.
 * @param battle Battle state.
 * @return Money, or a random number below 64 if the check fails.
 */
static inline s32 get_earned_money(const BattleStatus* battle)
{
    s32 encoded = battle->encoded_money;

    if (encoded == (battle->money_check ^ 0xF3CA49))
    {
        return (encoded ^ 0xC843D) - 0x22D1;
    }

    return (s32)resident_next_random_word() & 0x3F;
}

/**
 * @brief Decode the money of a record.
 * @param record Record to read.
 * @return Money, or 0 if the checksum is wrong.
 */
static inline s32 get_money(const Battle2532D0Object3* record)
{
    s32 checksum = record->unka4;
    const u8* end = (const u8*)&record->unka4;

    if (checksum != (lib_compute_checksum(record->unka6, record->unk26, end - record->unk26) & 0xFFFF))
    {
        return 0;
    }

    return record->unk34 ^ 0x7CE3C7F7;
}

/**
 * @brief Store the money of a record if its checksum is right.
 * @param record Record to change.
 * @param money New money, at most 99999999.
 */
static inline void set_money(Battle2532D0Object3* record, s32 money)
{
    s32 checksum = record->unka4;
    const u8* end = (const u8*)&record->unka4;

    if (checksum == (lib_compute_checksum(record->unka6, record->unk26, end - record->unk26) & 0xFFFF))
    {
        money = clamp_biased(money, 99999999);
        record->unk34 = money ^ 0x7CE3C7F7;
        record->unka6 = (s32)resident_next_random_word();
        end = (const u8*)&record->unka4;
        record->unka4 = lib_compute_checksum(record->unka6, record->unk26, end - record->unk26);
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
    value += 0xB4B;

    if (value > high + 0xB4B)
    {
        value = high + 0xB4B;
    }

    value -= 0xB4B;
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

    if (((LibProtectedValues*)party)->get_large_value() >= 0x1900 && ((s32)((LibProtectedValues*)party)->get_checked_word() & 2))
    {
        money = get_earned_money(g_battle->status) / 16 * 32;
        money += get_earned_money(g_battle->status) % 16 * 32 / 16;
        self->unk04 = 200;
    }
    else
    {
        self->unk04 = 0;
        money = get_earned_money(g_battle->status);
    }

    money = store_biased(money, 9999999);
    set_money((Battle2532D0Object3*)g_battle->settings, money + get_money((Battle2532D0Object3*)g_battle->settings));
    return money;
}

struct Battle253560Object2
{
    u8 unk00[0x8];
    s32 unk08;
};

struct Battle253560Object7
{
    u8 unk00[0x8];
};

/**
 * @brief Unpack the data that the save task needs to store new trophies. Gives up after eight tries to find memory.
 * @param self Battle end object.
 * TODO: My guess is that this is the memory card icon, because it's only handed to the save task.
 */
void unpack_save_icon(BattleEnd* self)
{
    Battle253560Object7 common_entries;
    s32 entry_state = 2;
    s32 allocation;
    Battle253560Object2* source;
    s32 step = self->icon_step;
    BattleDecompressor* decompressor = ((BattleState*)g_battle)->app->decompressor;

    switch (step)
    {
    case 0:
        self->icon_try_count[0] = 0;
        self->icon_allocation = 0;
        self->icon_data = 0;
        self->icon_step++;
    case 1:
        if (self->icon_try_count[0] <= 7)
        {
            allocation = 0;
            set_indexed_data((CachedDescriptorF2520*)&common_entries, (BattleIndexedDataBlock*)(((BattleState*)g_battle)->status->common_file));
            source = (Battle253560Object2*)battle_get_indexed_entry((BattleIndexedData*)&common_entries, 0x40);
            s32 size = source->unk08 + 0x80;

            if (g_field_allocation_heap != 0)
            {
                allocation = (s32)resident_heap_allocate_top((ResidentHeap*)g_field_allocation_heap, size);
            }

            if (allocation == 0)
            {
                allocation = ((BattleState*)g_battle)->app->allocate_low_block(size, 0x80);
            }

            if (allocation != 0)
            {
                self->icon_allocation = allocation;
                self->icon_data = (allocation + 0x7F) & ~0x7F;
                self->icon_try_count[1] = decompressor->queue_request((s32)source, self->icon_data, 0, 1);
                self->icon_step++;
                return;
            }

            self->icon_try_count[0]++;
            return;
        }

        self->icon_step = 0xFF;
        break;
    case 2:

        entry_state = ((BattleState*)g_battle)->app->decompressor->find_request_state(self->icon_try_count[1]);

        if (entry_state == 0)
        {
            decompressor->remove_data(self->icon_try_count[1]);

            self->icon_step++;
        }

        break;
    }
}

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
    u8 unk20[0x4];
    Battle2537D0Object12* unk24;
    s32 unk28;
    s32 unk2c[23];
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
    lib_system_save_set_overwrite_refused(target->unk1c, 1);
    target->unk154 = 3;
    target->unk158 = 0;
}

/**
 * @brief Start saving the trophies won in this battle to the memory card and show them in the result window.
 * @param self Battle end object.
 * @return 1, or 0 if there is nothing to save or the save cannot start.
 */
s32 start_trophy_save(BattleEnd* self)
{
    Battle2537D0Object12* entries;
    s32* ids;
    s32 i;
    Battle2537D0Object9* source = (Battle2537D0Object9*)g_battle->status->trophies;
    self->trophy_count = source->unk28;

    if (self->trophy_count > 0)
    {
        void* motion = operator new(0x990, 0);

        if (motion != 0)
        {
            motion = (void*)func_00411830(motion);
        }

        self->save_task = (s32)((Battle2537D0Object2*)motion);
    }

    if ((Battle2537D0Object2*)self->save_task == 0 || func_00411420((Battle2537D0Object2*)self->save_task, 0) == 0 || self->icon_allocation == 0)
    {
        if ((Battle2537D0Object2*)self->save_task != 0)
        {
            ((Battle2537D0Object2*)self->save_task)->func_slot08(1);
        }

        self->save_task = 0;
        return 0;
    }

    ((Battle2537D0Object2*)self->save_task)->unk7c = self->icon_data;
    g_update_list->append_node((Battle2537D0Object2*)self->save_task, -1);

    entries = source->unk24;
    ids = source->unk2c;

    for (i = 0; i < self->trophy_count; i++, entries++, ids++)
    {
        func_0040F020((Battle2537D0Object2*)self->save_task, entries, *ids);
    }

    Battle2537D0Object10 trophy_list;
    memset(&trophy_list, 0, sizeof(trophy_list));

    s32* numbers = source->unk2c;

    for (s32 i = 0; i < self->trophy_count; i++)
    {
        trophy_list.unk04[i] = numbers[i] + 1;
    }

    trophy_list.unk00 = self->trophy_count;
    start((Battle2537D0Object9*)self->result_window, trophy_list, (Battle2537D0Object2*)self->save_task);
    return 1;
}

struct Battle2539C0Object3
{
    u8 unk00[0xA0];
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
    LibCharacterRecord* unkb84;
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

    memset(&report, 0, sizeof(report));

    for (s32 i = 0; i < 11; i++)
    {
        s32 old_level;
        Battle2539C0Object4* member = ((Battle2539C0Object11*)g_battle->app->characters)->unk78[i];

        if (member != 0 && !((BattleActor*)member)->is_down() && !is_out_of_battle((const BattleObjectB84*)member))
        {
            LibCharacterRecord* record = member->unkb84;

            if (record->stat_limit_type == 0)
            {
                old_level = record->encoded_level ^ 0x7E93;
                old_level = record->level_checksum != (record->checksum_salt ^ (record->encoded_level ^ (record->encoded_base_level + record->checksum_salt))) ? 1 : old_level;

                if (level_up_character(rewards, record, (void*)member->func_slotA0(record->checksum_salt), (Battle252100Object2*)&level_gain,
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

struct Battle253C80Object5
{
    u8 unk00[0x4];
    s32 unk04;
    s32 unk08;
    u8 unk0c;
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
    unk00 = (s32)D_15BE40;
    unk00 = (s32)D_15BE50;
    unk04 = 0;
    unk08 = 0;
    unk00 = (s32)D_15BE60;
    unk0e = 0;
    unk0f = 0;
    unk10 = 0;
    unk00 = (s32)D_15E1B0;
    }
};

/**
 * @brief Give the party its money, items and recovered HP and MP, then open the window that shows the result.
 */
void BattleEnd::give_battle_rewards()
{
    s32 hp_gain;
    s32 mp_gain;
    Battle253C80Report report;
    memset(&report, 0, sizeof(report));
    bool rewarded = false;

    if (unk101_bits.bit1 == 0)
    {
        Battle253C80Object5* rewards = (Battle253C80Object5*)this->rewards;

        if (rewards != 0)
        {
            memset(&report.unk18, 0, sizeof(report.unk18));
            report.unk08 = give_battle_money((Battle2532D0Object4*)rewards);
            report.unk0c = rewards->unk04;
            report.unk00 = experience;
            report.unk04 = experience_percent;
            report.unk10 = choose_dropped_items((Battle252870Object*)rewards, (s32*)&report.unk18);
            report.unk14 = rewards->unk0c;

            if (report.unk10 > 0)
            {
                BattleTrophies* trophies = (BattleTrophies*)(s32)g_battle->status->trophies;

                if (trophies != 0)
                {
                    count_received_items(trophies, report.unk10);
                }

                rewarded = true;
            }

            for (s32 i = 0; i < 11; i++)
            {
                BattleActor* member = g_battle->app->characters->actors[i];

                if (member != 0 && !member->is_down() && !is_out_of_battle((const BattleObjectB84*)member) &&
                    member->record->stat_limit_type == 0)
                {
                    compute_victory_recovery((Battle252280Object*)rewards, member, (Battle252280Object4*)&hp_gain, (Battle252280Object5*)&mp_gain);

                    if (hp_gain > 0)
                    {
                        lose_hp(member, -hp_gain, 1, 0, 0);
                    }

                    if (mp_gain > 0)
                    {
                        lose_mp(member, -mp_gain, 1, 0, 0);
                    }

                    if (hp_gain > 0 && mp_gain > 0 && rewards->unk08 > 0)
                    {
                        add_word_popup((s32)g_battle->app->word_popups, member, 2, 0, 0);
                    }
                }
            }
        }
    }

    if (!rewarded)
    {
        BattleTrophies* trophies = (BattleTrophies*)(s32)g_battle->status->trophies;

        if (trophies != 0)
        {
            count_received_items(trophies, 0);
        }
    }

    s32 outcome = g_battle->status->unk07 & 7;

    if (outcome == 0)
    {
        void* bonus_values = (void*)(s32)g_battle->bonus_values;

        if (((LibProtectedValues*)bonus_values)->get_large_value() >= 0x1900)
        {
            ((LibProtectedValues*)bonus_values)->set_small_value(((LibProtectedValues*)bonus_values)->get_small_value() + 1);
        }
    }

    result_window = (Battle253C80Object2*)(new (0) Battle253C80Object2Made);
    Battle253C80Object2* window = result_window;

    if (window != 0)
    {
        window->unk14 = g_battle->status->item_names;
        window->unk18 = 0xFFF861;
        window->unk154 = 0;
        window->unk180 = -1;
        window->unk18f = 0;
        window->unk190 = 0;
        g_update_list->append_node(result_window, -1);
    }

    window = result_window;

    if (window != 0 && outcome == 0 && unk101_bits.bit1 == 0)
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
    BattleApp* unk18;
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
 */
void BattleEnd::start_defeat_camera()
{
    BattleActor* candidates[4];
    BattleCamera* camera = ((Battle254050Object2*)g_battle)->unk18->camera;
    s32 count = 0;

    for (s32 i = 0; i < 0xB; i++)
    {
        BattleActor* target = ((Battle254050Object2*)g_battle)->unk18->characters->actors[i];

        if (target != 0 && target->is_down() && target->record->stat_limit_type == 0)
        {
            candidates[count++] = target;
        }
    }

    if (count == 0)
    {
        candidates[0] = ((Battle254050Object2*)g_battle)->unk18->characters->actors[0];
    }

    BattleActor* target = candidates[(s32)resident_random_below(count)];
    bool visible = false;

    if (((Battle254050Object2*)g_battle)->unk68->unk00 == target->battle_slot)
    {
        visible = true;
    }
    else if (((Battle254050Object2*)g_battle)->get_unk68()->unk07_bits.bit6 != 0 && !target->is_down() &&
             !is_out_of_battle((const BattleObjectB84*)target))
    {
        visible = true;
    }

    if (visible)
    {
        camera->followed_actor = target;
    }

    camera->set_camera_mode(9, 1);

    if (unk101_bits.bit2 == 0)
    {
        BattleCamera* view = ((Battle254050Object2*)g_battle)->unk18->camera;
        Battle254050Object9 amplitude;
        Battle254050Object10 origin;

        amplitude.unk00 = 0.0f;
        amplitude.unk04 = 0.0f;
        amplitude.unk08 = 0.0f;
        amplitude.unk0c = 0.0f;
        origin.unk0c = 999.9f;

        view->start_battle_camera_shake((FieldVec4A*)&amplitude, (FieldVec4A*)&origin, 0.0f, 0.0f);
        g_display_manager->set_display_effect(g_display, 1, 1, 0, 4, 0xFFEA83);
        unk101_bits.bit2 = 1;
    }
}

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
 */
void BattleEnd::start_victory_camera()
{
    s32 shot = 0;
    s32 total = 0;
    u32 i = 0;
    const u16* weight = D_3DC5A0;

    do
    {
        total += *weight;
        i++;
        weight++;
    } while (i < 8);

    s32 limit = resident_random_below(total);
    total = 0;
    const u16* weights = D_3DC5A0;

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

    if (speakers[0] != 0)
    {
        Battle254260Matrix projection;
        Battle254260Matrix view;
        FieldVec4A sphere;
        set_owner(camera, speakers[0]);
        float depth = shape_transform_matrices(speakers[0]->sound_emitter, (LibMatrix44Value*)&projection, (LibMatrix44Value*)&view);
        g_shape_test_mask = 0x12;
        g_second_shape_test_mask = 0xFF;
        clear_vector((LibVector4*)&sphere);
        sphere.w = 350.0f;

        if (collision_hits_sphere(g_battle->app->stage_holder->stage->ground, (const LibVector4*)&sphere, &projection, depth) != 0)
        {
            shot = 3;
        }

        camera->set_camera_mode(8, 1);
        camera->closeup_kind = shot;
    }

    if (unk101_bits.bit2 == 0)
    {
        FieldVec4A start;
        FieldVec4A end;
        BattleCamera* view = g_battle->app->camera;
        start.x = 0.0f;
        start.y = 0.0f;
        start.z = 0.0f;
        start.w = 0.0f;
        end.w = 999.9f;
        view->start_battle_camera_shake(&start, &end, 0.0f, 0.0f);
        g_display_manager->set_display_effect(g_display, 1, 1, 0, 4, 0xFFEA83);
        unk101_bits.bit2 = 1;
    }
}

/**
 * @brief Put the standing party members on free ground, let them celebrate and hide those who are out of the battle.
 */
void BattleEnd::place_winning_party()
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

            if (stat_limit_type == 0 && !actor->is_down())
            {
                if (!is_out_of_battle((const BattleObjectB84*)actor))
                {
                    position = actor->position;

                    if (unk101_bits.bit4 != 0 && g_battle->status->battle_id == 0xF6 && (s32)speakers[0] == (s32)actor)
                    {
                        position.x = 0.0f;
                        position.z = 0.0f;
                    }

                    if (((BattleStage*)stage)->sample_ground_height(&position, (Battle265660Object3*)&ground_y))
                    {
                        position.y = ground_y;
                        actor->position = position;
                    }

                    actor->find_free_place(&free_position, 1, 2, 0, 1, 50.0f);
                    actor->position = free_position;
                    actor->end_stun(1);
                    battle_actor_set_state((Battle2A0720Object4*)actor, 0xE);
                    actor->set_model_render_mode(0);
                    color.x = 1.0f;
                    color.y = 1.0f;
                    color.z = 1.0f;
                    color.w = 1.0f;
                    battle_effect_body_set_color((Battle270810Object6*)actor, &color);
                    actor->set_visible(1);
                }
                else
                {
                    actor->set_visible(0);
                }
            }
            else if (stat_limit_type == 1)
            {
                actor->end_stun(0);
            }
        }
    }
}

/**
 * @brief Let all standing actors stop what they are doing at the end of the battle.
 * @param is_final 1 to stop every action and end stun, freeze and temporary conditions too, 0 for the first pass.
 */
void BattleEnd::stop_battle_actors(s32 is_final)
{
    bool keeps_conditions;

    if ((g_battle->status->unk07 & 7) == 1 && !(unk101 & 1))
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
            if (!actor->is_down() && !is_out_of_battle((const BattleObjectB84*)actor))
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
                    actor->end_stun(1);
                    actor->end_freeze(0, 1);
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

/**
 * @brief Fade the battle music out, play the victory or defeat music and fade that out when the battle is left.
 * @param self Battle end object.
 */
void update_end_music(BattleEnd* self)
{
    s32 music_id;
    s32 step = self->music_step;

    switch (step)
    {
    case 0:
        if (self->step < 3)
        {
            return;
        }

        if (self->unk100_bits.bit1 != 0 || self->unk101_bits.bit4 != 0)
        {
            if (resident_sound_is_music_playing(g_sound, -1) != 0)
            {
                s32 fade_frames = (s32)self->music_fade_frames - 0xF;

                if (fade_frames < 0)
                {
                    fade_frames = 0;
                }

                if (resident_sound_stop_music(g_sound, fade_frames, -1) != 0)
                {
                    self->music_step++;
                    return;
                }
            }
            else
            {
                self->music_step++;
                return;
            }
        }
        else
        {
            self->music_step = step + 1;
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
                    self->music_step++;
                    return;
                }
            }
        }
        else
        {
            self->music_step++;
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
                    s32 end_fade_frames = self->unk30 - 0xF;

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
                self->music_step++;
                return;
            }
        }

        break;
    case 3:
        self->music_frames++;

        if (self->music_frames > 4)
        {
            self->music_frames = 0;
            self->music_step++;
            return;
        }

        break;
    default:
        self->unk100_bits.bit5 = 1;
        break;
    }
}

struct Battle254AC0Object
{
    u8 unk00[0x3C];
    s32 unk3c;
    u8 unk40[0xC];
    s32 unk4c;
    u8 unk50[0x4];
    s32 unk54;
    u8 unk58[0x54];
    BattleDataReadManager* unkac;
    u8 unkb0[0x20];
    BattleActor* unkd0[3];
    void* unkdc[3];
    s32 unke8[3];
};

struct Battle254AC0LineData
{
    u16 unk00[5];
};

typedef Battle254AC0LineData Battle254AC0Lines __attribute__((aligned(8)));

extern Battle254AC0Lines D_3DC4F8;

extern Battle254AC0Lines D_3DC508;

extern Battle254AC0Lines D_3DC518;

extern Battle254AC0Lines D_3DC528;

extern Battle254AC0Lines D_3DC538;

extern Battle254AC0Lines D_3DC548;

extern Battle254AC0Lines D_3DC558;

extern Battle254AC0Lines D_3DC568;

extern Battle254AC0Lines D_3DC578;

extern Battle254AC0Lines D_3DC588;

/**
 * @brief Decode the health of a status.
 * @param status Status to read.
 * @return Health, or 1 if the checksum is wrong.
 */
static inline s32 get_health(Battle252870Record* status)
{
    if (status->unk84 != (status->unka8 ^ (status->unk04 ^ (status->unk6 + status->unka8))))
    {
        return 1;
    }

    return status->unk04 ^ 0x7E93;
}

/**
 * @brief Read a voice line for each member that leveled up and play it when the member is shown.
 * The line depends on the character and its level.
 * @param self Battle end object.
 */
void update_level_up_voices(Battle254AC0Object* self)
{
    Battle254AC0LineData lines1 = D_3DC4F8;
    Battle254AC0LineData lines2 = D_3DC508;
    Battle254AC0LineData lines3 = D_3DC518;
    Battle254AC0LineData lines4 = D_3DC528;
    Battle254AC0LineData lines5 = D_3DC538;
    Battle254AC0LineData lines6 = D_3DC548;
    Battle254AC0LineData lines7 = D_3DC558;
    Battle254AC0LineData lines8 = D_3DC568;
    Battle254AC0LineData lines9 = D_3DC578;
    Battle254AC0LineData lines10 = D_3DC588;
    u16* lines[10] = {lines1.unk00, lines2.unk00, lines3.unk00, lines4.unk00, lines5.unk00,
                      lines6.unk00, lines7.unk00, lines8.unk00, lines9.unk00, lines10.unk00};

    switch (self->unk3c)
    {
    case 0:
        break;

    case 1:
    {
        s32 loaded = 0;

        for (s32 i = 0; i < self->unk54; i++)
        {
            Battle252870Record* status = (Battle252870Record*)self->unkd0[i]->record;
            s32 kind = status->unk00;
            s32 health = get_health(status);
            s32 count;
            s32 first;

            if (health < 50)
            {
                count = health / 10 + 1;

                if (count > 5)
                {
                    count = 5;
                }

                first = 0;
            }
            else if (health < 78)
            {
                count = 4;
                first = 1;
            }
            else if (health < 115)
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
            s32 line = choices[first + (s32)resident_random_below(count)];
            self->unke8[i] = -1;
            BattleApp* app = g_battle->app;
            void* data = (void*)app->allocate_low_block(resident_get_resource_size((const ResidentArchive*)(s32)g_resource_archive, line), 0x80);
            FlushCache(0);

            if (data != 0)
            {
                s32 request = ((BattleDataReadManager*)self->unkac)->queue_request(line, (s32)data, 0, 0, 0, 0, 0x34BC0, 1);

                if (request >= 0)
                {
                    self->unke8[i] = request;
                    loaded++;
                    self->unkdc[i] = data;
                }
                else
                {
                    operator delete(data);
                    data = 0;
                }
            }

            if (data == 0)
            {
                self->unkdc[i] = 0;
                self->unk4c++;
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
        for (s32 i = 0; i < self->unk54; i++)
        {
            s32 request = self->unke8[i];

            if (self->unkdc[i] != 0 && request != -1)
            {
                if (self->unkac->find_request_state(request) == 0)
                {
                    self->unkac->remove_data(request);
                    self->unke8[i] = -1;
                    self->unk4c++;
                }
            }
        }

        if (self->unk4c >= self->unk54)
        {
            self->unk3c++;
        }

        break;

    case 3:
    {
        s32 finished = 0;

        for (s32 i = 0; i < self->unk54; i++)
        {
            if (self->unkdc[i] != 0)
            {
                if (self->unkd0[i]->unk543_0)
                {
                    if (self->unkd0[i]->play_battle_end_voice((s32)self->unkdc[i]) <= -1)
                    {
                        operator delete(self->unkdc[i]);
                    }

                    self->unkdc[i] = 0;
                    finished++;
                }
            }
            else
            {
                finished++;
            }
        }

        if (finished >= self->unk54)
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
    s32 unk48;
    u8 unk4c[0x4];
    s32 unk50;
    u8 unk54[0x58];
    BattleDataReadManager* unkac;
    BattleEndVoiceQueue* unkb0;
    u8 unkb4[0x4];
    BattleActor* unkb8[3];
    s32 unkc4[15];
    union
    {
    u8 unk100;
    BattleFlagBits unk100_bits;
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

void add_voice_line(void* object0, void* value1, s32 value2, s32 value3, float value4);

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
            s32 frame_count = ((Battle2550F0Object2*)g_battle)->unk68->battle_frames;

            if (((Battle2550F0Object2*)g_battle)->unk2c_bits.bit7 != 0 && ((s32)resident_next_random_word() & 0xFFFF) <= 0x6F53)
            {
                frame_count = frame_count * 0x10U / 10;
            }

            BattleStatus* status = ((Battle2550F0Object2*)g_battle)->unk68;
            s32 file_id = func_0042F250(self->unkb8[j]->record->character_id, frame_count, status->party_damage_taken, self->unk50, status->down_count);

            if (self->unk44 <= 1)
            {
                if (file_id == 0x13C9)
                {
                    file_id = 0x13CC;
                }
            }
            else if (file_id == 0x13CC)
            {
                file_id = 0x13C9;
            }

            BattleApp* app = g_battle->app;
            void* buffer = (void*)app->allocate_low_block(resident_get_resource_size((const ResidentArchive*)(s32)g_resource_archive, file_id), 0x80);
            FlushCache(0);

            if (buffer != 0)
            {
                s32 new_request = ((BattleDataReadManager*)self->unkac)->queue_request(file_id, (s32)buffer, 0, 0, 0, 0, 0x34BC0, 1);

                if (new_request >= 0)
                {
                    self->unk2c[j] = new_request;
                    queued_count++;
                    self->unkc4[j] = (s32)buffer;
                }
                else
                {
                    operator delete(buffer);
                    buffer = 0;
                }
            }

            if (buffer == 0)
            {
                self->unkc4[j] = 0;
                self->unk48++;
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

            if (self->unkc4[i] != 0 && request != -1)
            {
                BattleDataReadManager* reader = self->unkac;

                request_state = reader->find_request_state(request);

                if (request_state == BattleDataReadManager::REQUEST_READY)
                {
                    data = reader->remove_data(request);
                    add_voice_line(self->unkb0, self->unkb8[i], data, self->unkc4[i], 10.0f);
                    self->unk2c[i] = -1;
                    self->unk48++;
                }
            }
        }

        if (self->unk40 <= self->unk48)
        {
            self->unk38++;
        }

        break;
    case 3:
        if (self->unk100_bits.bit7 != 0)
        {
            self->unkb0->is_started = 1;
            self->unk38++;
        }

        break;
    }
}

class Battle255530Panel
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    u8 unk04[0x1C];
    LibTrophyFlags* unk20;
    u8 unk24[0xAC];
    LibTrophyFlags* unkd0;
};

struct Battle255530Slot
{
    u8 unk00;
    u8 unk01[0x7F];
};

struct Battle255530Slots
{
    u8 unk00[0xE0];
    Battle255530Slot unke0[64];
    u8 unk20e0[0x10];
    s32 unk20f0;
};

struct Battle255530Scene
{
    u8 unk00[0x1];
    u8 unk01;
    u8 unk02;
    u8 unk03[0x4];
    u8 unk07_0 : 3;
    u8 unk08[0x2];
    u8 unk0a;
    u8 unk0b[0x1];
    s16 unk0c;
    u8 unk0e[0x96];
    float unka4;
    float unka8;
    u8 unkac[0x44];
    Battle255530Panel* unkf0;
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

struct Battle255530Archive
{
    u8 unk00[0x874];
    s32 unk874;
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
    if (resident_update_resource_queue(g_resource_queue))
    {
        return false;
    }

    if ((g_resource_archive)->read_busy != 0)
    {
        return false;
    }

    return true;
}

/**
 * @brief Draw random numbers until one differs from the first.
 */
static inline void wait_random()
{
    s32 first = resident_next_random_word();

    do
    {
    } while (first == (s32)resident_next_random_word());
}

/**
 * @brief Clear the marks and slots of the battle scene.
 */
static inline void clear_marks()
{
    Battle255530Slot* slot;
    s32 i;
    memset(g_battle->app->word_popups->popups, 0, 0x480);
    Battle255530Slots* slots = (Battle255530Slots*)g_battle->app->damage_numbers;
    slot = slots->unke0;

    for (i = 0; i < 64; i++)
    {
        slot[i].unk00 = 0;
    }

    slots->unk20f0 = 0;
}

/**
 * @brief Close and release both windows.
 * @param self Owner of the windows.
 */
static inline void close_windows(BattleEnd* self)
{
    if ((Battle255530Window*)self->result_window != 0)
    {
        lib_object_detach_owner(self->result_window);
        ((Battle255530Window*)self->result_window)->func_slot10();
        self->result_window = 0;
    }

    if ((Battle255530Window*)self->save_task != 0)
    {
        lib_object_detach_owner((Battle255530Window*)self->save_task);
        ((Battle255530Window*)self->save_task)->func_slot10();
        self->save_task = 0;
    }
}

/**
 * @brief Close both windows in the first step and go on to the next step.
 * @param self Owner of the windows.
 */
static inline void close_windows_once(BattleEnd* self)
{
    switch (self->report_step)
    {
    case 0:
        close_windows(self);
        self->report_step++;
        break;
    }
}

/**
 * @brief Play a sound at full volume in the center.
 * @param id Sound number.
 */
static inline void play_sound(s32 id)
{
    resident_sound_play(g_sound, id, 0, 0, 0x7F, 0x40, 0);
}

/**
 * @brief Copy the characters of a text.
 * @param output Text to change; its length is used.
 * @param input Text to copy.
 */
static inline void copy_text(LibTrophyFlags* output, const LibTrophyFlags* input)
{
    s32 length = output->flags.size;

    for (s32 i = 0; i < length; i++)
    {
        output->flags.bytes[i] = input->flags.bytes[i];
    }
}

/**
 * @brief Return the result panel of the battle.
 * @return Panel.
 */
static inline Battle255530Panel* get_panel()
{
    return ((Battle255530Scene*)g_battle->status)->unkf0;
}

/**
 * @brief Run the end of the battle step by step: final blow, victory pose or defeat, rewards, level ups, trophies and the way back to the field.
 */
void BattleEnd::update()
{
    BattleEnd* self = (BattleEnd*)this;
    BattleState* game = g_battle;

    if (game->status->phase >= 9)
    {
        lib_object_detach_owner(self);
        self->destroy();
        return;
    }

    if (game->status->pause_flags & 9)
    {
        return;
    }

    self->pressed_buttons = g_battle->pads->pads[0].pressed & g_battle->pads->pads[0].button_mask;

    if (g_battle->unk2c_bits.is_versus && g_battle->unk2d_bits.player_count >= 2)
    {
        self->pressed_buttons |= g_battle->pads->pads[1].pressed & g_battle->pads->pads[1].button_mask;
    }

    switch (self->step)
    {
    case 0:
        if (resident_poll_resource_queue(g_resource_queue) && g_battle->pending_boss_file_count <= 0)
        {
            BattleDataReadManager* queue = (BattleDataReadManager*)self->file_reader;
            queue->current_request = -1;
            queue->is_reading = 0;
            queue->is_paused = 1;

            for (s32 i = 0; i < 0x38; i++)
            {
                resident_cancel_resource_requests(g_resource_queue, 0, 0, i + 0x80000100, -1, 0);
            }

            self->step++;
        }

        break;

    case 1:
        if (is_resource_queue_idle())
        {
            ((BattleDataReadManager*)self->file_reader)->reset();

            if (self->unk100_bits.bit6)
            {
                self->victory_voice_step = 1;
            }

            if (self->leveled_count > 0)
            {
                self->level_voice_step = 1;
            }

            self->step++;
        }

        break;

    case 2:
    {
        BattleEndFileLoader* loader = new (0) BattleEndFileLoader;

        if (loader != 0)
        {
            g_update_list->append_node(loader, -1);
            ((BattleApp*)g_battle->app)->field_file_reader = (BattleEndFileLoader*)loader;
            lib_object_detach_owner(((Battle255530Scene*)g_battle->status)->unkf0);

            if (g_battle->dying_boss_count > 0 && ((Battle255530Scene*)g_battle->status)->unk0c != 0xF6 && !self->unk101_bits.bit4)
            {
                BattleCamera* leader = (BattleCamera*)((BattleApp*)g_battle->app)->camera;

                if ((s32)g_battle->dying_boss != 0)
                {
                    leader->followed_actor = (BattleActor*)((s32)g_battle->dying_boss);
                }

                leader->set_camera_mode(0xF, 1);
            }

            self->step++;
        }

        break;
    }

    case 3:
        if (!(self->delay <= 0.0f))
        {
            self->delay -= g_battle->frame_ticks;
        }
        else if (self->music_step > 0)
        {
            self->delay = 0.0f;

            if (((Battle255530Scene*)g_battle->status)->unk07_0 != 1 && g_battle->dying_boss_count <= 0)
            {
                self->unk100_bits.bit2 = 1;
            }

            ((BattleEnd*)self)->stop_battle_actors(0);

            if (self->unk100_bits.bit3)
            {
                self->step += 2;
            }
            else
            {
                self->step++;
            }
        }

        break;

    case 4:
    {
        float level = ((Battle255530Scene*)g_battle->status)->unka4;
        level += 0.015f * static_cast<float>(g_battle->frame_ticks);

        if (!(level < 1.0f))
        {
            level = 1.0f;
            self->step++;
        }

        ((Battle255530Scene*)g_battle->status)->unka4 = level;
        break;
    }

    case 5:
        self->delay += g_battle->frame_ticks;

        if (!(self->delay < self->wait_time) && (self->victory_voice_step <= 0 || self->victory_voice_step > 2) && (self->level_voice_step <= 0 || self->level_voice_step > 2) && g_battle->dying_boss_count <= 0)
        {
            if (((Battle255530Scene*)g_battle->status)->unk07_0 != 1)
            {
                self->unk100_bits.bit2 = 1;
            }

            ((BattleEnd*)self)->stop_battle_actors(1);
            ((Battle255530Scene*)g_battle->status)->unk01 = 7;
            self->delay = 0.0f;
            self->unk100_bits.bit7 = 1;

            for (s32 i = 0; i < 2; i++)
            {
                g_battle->pads->start_pad_motor_fade(i, 1, 0, 0, 0);
                g_battle->pads->start_pad_motor_fade(i, 0, 0, 0, 0);
            }

            self->wait_time = 0.0f;
            s32 kind = ((Battle255530Scene*)g_battle->status)->unk07_0;
            u8 split = g_battle->unk2c_bits.is_versus;

            if (kind == 0)
            {
                if (split)
                {
                    void* banner = ((BattleApp*)g_battle->app)->versus_result;

                    if (banner != 0)
                    {
                        s32 side;

                        if (((Battle255530Scene*)g_battle->status)->unk0a == 0)
                        {
                            side = 0;
                        }
                        else if (((Battle255530Scene*)g_battle->status)->unk0a == 1)
                        {
                            side = 1;
                        }
                        else
                        {
                            side = 2;
                        }

                        show_versus_winner((Battle1F6880Object*)banner, side);
                    }
                }

                clear_marks();
                ((BattleEnd*)self)->place_winning_party();
                ((BattleEnd*)self)->start_victory_camera();

                if (self->unk101_bits.bit1 && !split)
                {
                    self->report_time = 50.0f;
                }
                else
                {
                    self->report_time = 0.0f;
                }
            }
            else if (kind == 1)
            {
                self->unk100_bits.bit2 = 1;

                if (self->unk101_bits.bit0)
                {
                    self->report_time = 50.0f;
                }
                else
                {
                    clear_marks();
                    ((BattleEnd*)self)->start_defeat_camera();
                    BattleGameOver* menu = new (0) BattleGameOver;

                    self->defeat_menu = (s32)menu;

                    if ((BattleGameOver*)self->defeat_menu != 0)
                    {
                        if (set_up_game_over_screen((BattleGameOver*)(BattleGameOver*)self->defeat_menu))
                        {
                            ((LibUpdateList*)g_renderer)->append_node((BattleGameOver*)self->defeat_menu, -1);
                        }
                        else
                        {
                            delete (BattleGameOver*)self->defeat_menu;
                            self->defeat_menu = 0;
                        }
                    }
                }
            }
            else if (kind == 3)
            {
                if (split)
                {
                    if (g_battle->unk2d_bits.is_versus_quit)
                    {
                        self->report_time = 20.0f;
                    }
                    else
                    {
                        void* banner = ((BattleApp*)g_battle->app)->versus_result;

                        if (banner != 0)
                        {
                            show_versus_winner((Battle1F6880Object*)banner, 3);
                        }

                        self->report_time = 10.0f;
                    }
                }
                else
                {
                    self->report_time = 15.0f;
                }
            }
            else if (kind == 2)
            {
                self->report_time = 10.0f;
            }

            ((BattleEnd*)self)->give_battle_rewards();
            self->step++;
        }

        break;

    case 6:
    {
        s32 kind = ((Battle255530Scene*)g_battle->status)->unk07_0;

        if ((Battle255530Window*)self->result_window != 0 && (kind == 0 || kind == 2 || kind == 3 || (kind == 1 && self->unk101_bits.bit0)))
        {
            switch (self->report_step)
            {
            case 0:
                if (kind == 0 && !self->unk101_bits.bit1)
                {
                    if (is_equal(((Battle255530Window*)self->result_window)->unk154, 0))
                    {
                        self->report_step++;
                    }
                }
                else
                {
                    if (!g_battle->unk2c_bits.is_versus || g_battle->unk2d_bits.is_versus_quit)
                    {
                        self->report_step = 4;
                    }
                    else
                    {
                        s32 first = 0;
                        s32 second = 0;

                        if (kind == 3 || ((Battle255530Scene*)g_battle->status)->unk0a == 2)
                        {
                            if (g_battle->unk2d_bits.player_count < 2)
                            {
                                first = self->confirm_buttons | self->cancel_buttons;
                            }
                            else
                            {
                                second = self->confirm_buttons | self->cancel_buttons;
                                first = second;
                            }
                        }
                        else if (((Battle255530Scene*)g_battle->status)->unk0a == 1)
                        {
                            second = self->confirm_buttons | self->cancel_buttons;
                        }
                        else
                        {
                            first = self->confirm_buttons | self->cancel_buttons;
                        }

                        BattlePads* pad = g_battle->pads;

                        if ((first & (pad->pads[0].held & pad->pads[0].button_mask)) || (second & (pad->pads[1].held & pad->pads[1].button_mask)))
                        {
                            play_sound(1);
                            self->report_step = 4;
                        }
                    }

                    wait_random();
                }

                break;

            case 1:
                if (!show_next_level_up((Battle2539C0Object3*)self))
                {
                    ((BattleCamera*)((BattleApp*)g_battle->app)->camera)->display_scale = 1.0f;
                    self->report_step = 4;
                }
                else
                {
                    self->display_scale[0] = ((BattleCamera*)((BattleApp*)g_battle->app)->camera)->display_scale = 0.05f;
                    self->report_step++;
                }

                break;

            case 2:
            {
                BattleCamera* leader = (BattleCamera*)((BattleApp*)g_battle->app)->camera;

                if ((BattleActor*)self->unkf4 != 0)
                {
                    leader->followed_actor = (BattleActor*)((s32)(BattleActor*)self->unkf4);
                }

                leader->set_camera_mode(8, 1);
                leader->closeup_kind = 7;
                play_sound(0x12);
                self->report_step++;
                break;
            }

            case 3:
                if (self->display_scale[0] < 1.0f)
                {
                    self->display_scale[0] += 0.045f;

                    if (!(self->display_scale[0] <= 1.0f))
                    {
                        self->display_scale[0] = 1.0f;
                    }

                    ((BattleCamera*)((BattleApp*)g_battle->app)->camera)->display_scale = self->display_scale[0];
                }

                if (self->step_frames >= 10)
                {
                    ((BattleActor*)self->unkf4)->unk543_0 = 1;
                }
                else
                {
                    self->step_frames++;
                }

                if (!(self->display_scale[0] < 1.0f) && self->step_frames >= 10 && is_equal(((Battle255530Window*)self->result_window)->unk154, 0))
                {
                    self->step_frames = 0;
                    self->report_step = 1;
                }

                break;

            case 4:
                self->step_frames++;

                if (self->step_frames >= 20)
                {
                    if (start_trophy_save((BattleEnd*)self))
                    {
                        if (!self->unk101_bits.bit4)
                        {
                            play_sound(0x14);
                        }

                        self->report_time = 0.0f;
                        self->report_step++;
                    }
                    else
                    {
                        if (self->unk101_bits.bit4 && ((Battle255530Scene*)g_battle->status)->unk0c == 0xF6)
                        {
                            self->wait_time = -220.0f;
                        }
                        else
                        {
                            self->wait_time = -self->report_time;
                        }

                        self->report_step = 0xFF;
                    }

                    self->step_frames = 0;
                }

                break;

            case 5:
                if (((Battle255530Window*)self->result_window)->unk18f)
                {
                    BattleCamera* leader = (BattleCamera*)((BattleApp*)g_battle->app)->camera;

                    if (!self->unk101_bits.bit2)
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
                        ((BattleCamera*)view)->start_battle_camera_shake((FieldVec4A*)start, (FieldVec4A*)&limits, 0.0f, 0.0f);
                        g_display_manager->set_display_effect(g_display, 1, 1, 0, 4, 0xFFEA83);
                        self->unk101_bits.bit2 = 1;
                    }

                    self->display_scale[1] = self->display_scale[2] = leader->target_distance;
                    self->display_scale[3] = self->display_scale[4] = leader->aperture;
                    leader->measures_target_distance = 0;
                    self->unk101_bits.bit5 = 1;
                    self->report_step++;
                }

                break;

            case 6:
                if (is_equal(((Battle255530Window*)self->result_window)->unk154, 0))
                {
                    self->unk101_bits.bit3 = ((Battle255530Window*)self->result_window)->unk190;
                    self->report_step++;
                }

                break;

            default:
                close_windows(self);
                self->report_step = 0;
                self->step += 2;
                break;
            }

            if (self->report_step >= 6 && self->report_step < 8)
            {
                float elapsed = g_battle->frame_ticks;

                if (self->report_step == 6)
                {
                    self->display_scale[1] -= 120.0f * elapsed;

                    if (self->display_scale[1] < 0.1f)
                    {
                        self->display_scale[1] = 0.1f;
                    }
                }

                BattleCamera* leader = (BattleCamera*)((BattleApp*)g_battle->app)->camera;
                leader->target_distance = self->display_scale[1];
                leader->aperture = self->display_scale[3];
            }
        }
        else if ((BattleGameOver*)self->defeat_menu != 0)
        {
            close_windows_once(self);

            if (self->pressed_buttons & (self->cancel_buttons | self->confirm_buttons))
            {
                self->step++;
            }
        }
        else
        {
            close_windows_once(self);
            self->report_time -= g_battle->frame_ticks;

            if (self->report_time <= 0.0f)
            {
                self->step += 2;
            }
        }

        break;
    }

    case 7:
        if (((BattleGameOver*)self->defeat_menu)->is_ready)
        {
            wait_random();
            func_00208EA0((BattleGameOver*)self->defeat_menu);
            self->step++;
        }

        break;

    case 8:
    {
        bool ready;
        BattleEndFileLoader* loader = (BattleEndFileLoader*)((BattleApp*)g_battle->app)->field_file_reader;
        self->wait_time += g_battle->frame_ticks;
        ready = false;

        if (self->unk101_bits.bit4 && ((Battle255530Scene*)g_battle->status)->unk0c == 0xF6)
        {
            if (!(self->wait_time < 0.0f))
            {
                ready = true;
            }
        }
        else if (loader->is_finished || !loader->has_all_memory || !(self->wait_time < 14.0f))
        {
            ready = true;
        }

        if (ready)
        {
            operator delete((void*)self->icon_allocation);
            self->icon_allocation = 0;
            self->wait_time = 0.0f;
            self->step++;
        }

        break;
    }

    case 9:
        if (self->music_step >= 2 && (!self->unk100_bits.bit6 || self->victory_voice_step >= 4) && (self->leveled_count <= 0 || self->level_voice_step >= 4))
        {
            BattleEndFileLoader* loader = (BattleEndFileLoader*)((BattleApp*)g_battle->app)->field_file_reader;
            float time;

            if (loader->is_finished || !loader->has_all_memory)
            {
                time = 40.0f;
            }
            else
            {
                s32 size = ((Battle255530Archive*)resident_find_entry(resident_get_entry_table(resident_get_system()), 5))->unk874;
                time = 40.0f;

                if (size < 0x1B0)
                {
                    time += 25.0f;
                }
                else if (size >= 0x356)
                {
                    if (size >= 0x426)
                    {
                        time -= 15.0f;
                        self->added_exit_frames = self->added_exit_frames * 4 / 10;
                    }
                    else
                    {
                        time -= 10.0f;
                        self->added_exit_frames = self->added_exit_frames * 6 / 10;
                    }
                }

                if (g_battle->unk2c_bits.is_versus)
                {
                    if (g_battle->unk2d_bits.is_versus_quit)
                    {
                        time += 65.0f;
                    }

                    time += 40.0f;
                }

                time += (float)self->added_exit_frames;

                if ((u32)(size - 0xFB) <= 11 || size == 0x2B2)
                {
                    time += 45.0f;
                }

                if (time < 40.0f)
                {
                    time = 40.0f;
                }
            }

            if (self->unk101_bits.bit4)
            {
                if (((Battle255530Scene*)g_battle->status)->unk0c == 0xF6)
                {
                    BattleCamera* leader = (BattleCamera*)((BattleApp*)g_battle->app)->camera;
                    leader->set_camera_mode(0x10, 1);

                    if (self->unk101_bits.bit5)
                    {
                        leader->measures_target_distance = 1;
                    }

                    time = 320.0f;
                }
                else
                {
                    time += 60.0f;
                }
            }

            ((Battle255530Scene*)g_battle->status)->unka8 = time;
            ((Battle255530Scene*)g_battle->status)->unk01 = 8;
            self->unk30 = (s32)time + 6;
            Battle255530Panel* panel = get_panel();

            if (panel != 0)
            {
                if (!self->unk101_bits.bit3 && self->trophy_count > 0)
                {
                    LibTrophyFlags* text = panel->unkd0;
                    s32 input = text->checksum_seed;
                    s32 checksum;
                    lib_trophy_flags_checksum(text, (const u32*)&input, (u32*)&checksum);

                    if (text->checksum == checksum)
                    {
                        copy_text(panel->unk20, panel->unkd0);
                        lib_trophy_flags_update_checksum(panel->unk20);
                    }
                }

                panel->func_slot10();
                ((Battle255530Scene*)g_battle->status)->unkf0 = 0;
            }

            self->unk100_bits.bit4 = 1;
            self->step++;
        }

        break;

    default:
        if (self->unk100_bits.bit5)
        {
            lib_object_detach_owner(self);
            self->destroy();
            return;
        }

        break;
    }

    update_victory_voices((Battle2550F0Object7*)self);
    update_level_up_voices((Battle254AC0Object*)self);
    update_end_music((BattleEnd*)self);
    unpack_save_icon((BattleEnd*)self);
}
#pragma pop

/** @brief Release the battle end object and its rewards. */
BattleEnd::~BattleEnd()
{
    if (unkb4 != 0)
    {
        lib_object_detach_owner(unkb4);
        unkb4->destroy();
        unkb4 = 0;
    }

    operator delete(rewards);
    rewards = 0;
}

struct Battle256CC0Object12Bits100
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 1;
    u8 bit3 : 1;
    u8 bit4 : 1;
    u8 bit5 : 1;
    u8 bit6 : 1;
    u8 bit7 : 1;
};

struct Battle256CC0ObjectBits2c
{
    u8 bit0 : 7;
    u8 bit7 : 1;
};

struct Battle256CC0Object
{
    BattlePads* unk00;
    LibSystemSettings* unk04;
    u8 unk08[0x10];
    Battle256CC0Object3* unk18;
    u8 unk1c[0x10];
    union
    {
    u8 unk2c;
    Battle256CC0ObjectBits2c unk2c_bits;
    };
    u8 unk2d;
    u8 unk2e[0x2];
    s8 unk30;
    u8 unk31[0x37];
    BattleStatus* unk68;
};

struct Battle256CC0Object3
{
    u8 unk00[0x64];
    s32 unk64;
    u8 unk68[0x8];
    BattleCharacterManager* unk70;
    u8 unk74[0x1C];
    BattleMemberPanels* unk90;
    u8 unk94[0x84];
    s32 unk118;
    u8 unk11c[0xC8];
    Battle256CC0Object12Bits100 unk1e4;
};

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4

/**
 * @brief Prepare the end of the battle: read the outcome, give the experience, list who speaks and who levels up, and set the times.
 */
BattleEnd::BattleEnd()
{
    step = 0;
    report_step = 0;
    step_frames = 0;
    unk20 = 0;
    music_step = 0;
    music_frames = 0;
    victory_voice_step = 0;
    level_voice_step = 0;
    trophy_count = 0;
    icon_step = 0;
    defeat_menu = 0;
    result_window = 0;
    save_task = 0;
    unkb4 = 0;
    this->rewards = 0;
    icon_allocation = 0;
    wait_time = 0.0f;
    report_time = 75.0f;
    s32 result_actor_index;
    BattleStatus* status = ((Battle256CC0Object*)g_battle)->unk68;

    if (!(status->setup_flags & 4))
    {
        unk100_bits.bit0 = 0;
    }
    else
    {
        unk100_bits.bit0 = 1;
    }

    if (status->setup_flags & 1)
    {
        unk101_bits.bit0 = 1;
    }
    else
    {
        unk101_bits.bit0 = 0;
    }

    s32 outcome = ((Battle256CC0Object*)g_battle)->unk68->unk07 & 7;
    unk101_bits.bit1 = 1;

    if (!(status->setup_flags & 0x10) && outcome == 0 && ((Battle256CC0Object*)g_battle)->unk2c_bits.bit7 == 0)
    {
        unk101_bits.bit1 = 0;
    }

    if (!(unk100 & 1) && !(status->setup_flags & 8) && outcome != 2 && outcome != 3)
    {
        unk100_bits.bit1 = 1;
    }
    else
    {
        unk100_bits.bit1 = 0;
    }

    s32 battle_id = ((Battle256CC0Object*)g_battle)->unk68->battle_id;

    if ((battle_id == 0xF6 || battle_id == 0xF5) && outcome == 0)
    {
        unk101_bits.bit4 = 1;
    }
    else
    {
        unk101_bits.bit4 = 0;
    }

    if (outcome == 2 || outcome == 3)
    {
        if (((Battle256CC0Object*)g_battle)->unk2c_bits.bit7 != 0)
        {
            added_exit_frames = 0xF;
        }
        else
        {
            added_exit_frames = 0x23;
        }
    }
    else
    {
        added_exit_frames = 0;
    }

    if (outcome == 1)
    {
        if (unk101 & 1)
        {
            added_exit_frames = 20;
            unk100_bits.bit1 = 0;
        }
        else
        {
            u8 enabled = 1;
            ((Battle256CC0Object*)g_battle)->unk18->unk1e4.bit1 = enabled;
            unk100_bits.bit1 = enabled;
        }
    }

    if (outcome != 0)
    {
        ((Battle256CC0Object*)g_battle)->unk18->unk90->is_closing = 1;
    }

    unk100_bits.bit2 = 0;
    unk100_bits.bit3 = 0;
    unk100_bits.bit4 = 0;
    unk100_bits.bit5 = 0;
    unk100_bits.bit7 = 0;
    unk101_bits.bit2 = 0;
    unk101_bits.bit3 = 0;
    unk101_bits.bit5 = 0;
    LibSystemSettings* settings = ((Battle256CC0Object*)g_battle)->unk04;
    confirm_buttons = settings->confirm_buttons;
    cancel_buttons = settings->cancel_buttons;
    file_reader = ((Battle256CC0Object*)g_battle)->unk18->unk64;

    for (s32 i = 0; i < 3; i++)
    {
        speakers[i] = 0;
        victory_voice_data[i] = 0;
    }

    speaker_count = 0;
    ready_victory_voices = 0;
    ready_level_voices = 0;
    party_hp = 0;

    for (s32 i = 0; i < 3; i++)
    {
        level_voice_data[i] = 0;
        leveled_actors[i] = 0;
    }

    leveled_count = 0;

    if (outcome == 0)
    {
        BattleCharacterManager* characters = ((Battle256CC0Object*)g_battle)->unk18->unk70;

        if (unk101_bits.bit1 == 0)
        {
            this->rewards = (Battle252F50Object5*)operator new(0x10, 0);
            Battle252F50Object5* rewards = this->rewards;

            if (rewards != 0)
            {
                experience = give_battle_experience(rewards);
                experience_percent = this->rewards->unk00;
            }
        }

        void* experience_table = operator new(0x508, 0);

        if (experience_table != 0)
        {
            experience_table = (void*)func_00402990(experience_table);
        }

        result_actor_index = -1;

        for (s32 i = 0; i < 0xB; i++)
        {
            BattleActor* actor = characters->actors[i];

            if (actor != 0 && actor->record->stat_limit_type == 0 && !actor->is_down() &&
                !is_out_of_battle((const BattleObjectB84*)actor))
            {
                LibCharacterRecord* record = actor->record;

                if (this->rewards != 0 && experience_table != 0)
                {
                    s32 level = lib_character_level(record);

                    if (lib_experience_needed((LibExperienceTable*)experience_table, level + 1, record, 0) <= 0)
                    {
                        leveled_actors[leveled_count] = actor;
                        leveled_count++;
                    }
                }

                if (((Battle256CC0Object*)g_battle)->unk18->unk118 == (s32)actor)
                {
                    result_actor_index = speaker_count;
                }

                speakers[speaker_count] = actor;
                party_hp += character_hp(record);
                speaker_count++;
            }
        }

        operator delete(experience_table);

        if (speaker_count != 0)
        {
            if (result_actor_index == -1 || (g_battle->pads->pads[0].held & g_battle->pads->pads[0].button_mask & 0x300))
            {
                if (speaker_count >= 2)
                {
                    for (s32 i = 0; i < 8; i++)
                    {
                        s32 index = resident_random_below(speaker_count);
                        BattleActor* first = speakers[0];
                        speakers[0] = speakers[index];
                        speakers[index] = first;
                    }
                }
            }
            else
            {
                speakers[0] = speakers[result_actor_index];
            }

            standing_count = speaker_count;
            speaker_count = 1;
            BattleEndVoiceQueue* new_queue = new (0) BattleEndVoiceQueue;

            this->voice_queue = new_queue;
            BattleEndVoiceQueue* voice_queue = this->voice_queue;

            if (voice_queue != 0)
            {
                g_update_list->append_node(voice_queue, -1);
            }
        }
        else
        {
            this->voice_queue = 0;
        }
    }

    if (speaker_count > 0 && this->voice_queue != 0 && !(status->setup_flags & 0x20))
    {
        unk100_bits.bit6 = 1;
    }
    else
    {
        unk100_bits.bit6 = 0;
    }

    if (leveled_count > 0 && status->setup_flags & 0x20)
    {
        leveled_count = 0;
    }

    wait_time = 12.0f;

    if (outcome == 2 || outcome == 3)
    {
        music_fade_frames = 15.0f;

        if (((Battle256CC0Object*)g_battle)->unk2c_bits.bit7 == 0)
        {
            music_fade_frames += 20.0f;
        }
        else if (((Battle256CC0Object*)g_battle)->unk2d & 1)
        {
            wait_time += 75.0f;
        }

        unk100_bits.bit3 = 1;
        delay = music_fade_frames;
    }
    else
    {
        ((Battle256CC0Object*)g_battle)->unk68->time_scale = 0.3f;
        music_fade_frames = 34.0f;

        if (outcome == 1)
        {
            music_fade_frames += 20.0f;
            wait_time += 6.0f;
        }

        delay = music_fade_frames;

        if (((Battle256CC0Object*)g_battle)->unk30 > 0)
        {
            music_fade_frames += 210.0f;
        }

        if (unk101_bits.bit4 != 0 && ((Battle256CC0Object*)g_battle)->unk68->battle_id == 0xF6)
        {
            music_fade_frames += 260.0f;
        }
    }

    BattleTrophies* trophies = (BattleTrophies*)(s32)((Battle256CC0Object*)g_battle)->unk68->trophies;

    if (trophies != 0)
    {
        BattleActor* speaker = speakers[0];

        if (speaker != 0)
        {
            check_win_trophies(trophies, speaker);
        }

        if (outcome == 2)
        {
            count_escape(trophies);
        }
    }

    s32 first_random = resident_next_random_word();

    do
    {
    } while (first_random == (s32)resident_next_random_word());
}
#pragma pop
