#include "overlays/3454-00/interface/battle_trophies.h"
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_player_actor.h"

class BattleActor;

class BattlePlayerActor;

class Battle230880Object2;
struct Battle230880Object5;

extern ItemCreationAllocationRecord* D_1B64F8;

s32 func_0010CF80();

s32 func_00456F10(void* object0, s32 value1);

struct Battle230880ObjectBits2c
{
    u8 bit0 : 7;
    u8 bit7 : 1;
};

struct Battle230880Object
{
    u8 unk00[0x4];
    u8* unk04;
    u8 unk08[0x10];
    BattleData_18* unk18;
    u8 unk1c[0x10];
    union
    {
    u8 unk2c;
    Battle230880ObjectBits2c unk2c_bits;
    };
    u8 unk2d[0x3B];
    BattleStatus* unk68;
};

struct Battle230880Object5
{
    u8 unk00[0x78];
    Battle230880Object2* unk78[11];
};

class Battle230880Object2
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

    virtual LibCharacterEquipment* func_slotA0();
};

struct Battle230880Item
{
    u8 unk00[0x10];
};

struct Battle230880Object6
{
    s32 unk00;
    s32 unk04;
};

extern Battle230880Object6 D_3DC950[];

/**
 * @brief Read an equipped item after validating the equipment checksum.
 * @param equipment Character equipment record.
 * @param slot Slot index, from zero through the slot limit.
 * @return Item ID, or zero for an invalid checksum or slot.
 */
static inline s16 worn_item_id(LibCharacterEquipment* equipment, s32 slot)
{
    if (equipment->equipment_checksum != (equipment->checksum_salt ^ ((equipment->encoded_equipment_ids[1] + equipment->encoded_equipment_ids[2]) ^
                                                                      (equipment->encoded_equipment_ids[3] + equipment->encoded_equipment_ids[0]))))
    {
        return 0;
    }

    if (slot < 0)
    {
        return 0;
    }

    if (slot > static_cast<s32>(equipment->encoded_slot_limit ^ 0x7E93u))
    {
        return 0;
    }

    return equipment->encoded_equipment_ids[slot] ^ 0x7E93;
}

/**
 * @brief Take an equipped item off after validating the equipment checksum.
 * @param equipment Character equipment record.
 * @param slot Slot index, from zero through the slot limit.
 */
static inline void remove_item(LibCharacterEquipment* equipment, s32 slot)
{
    const LibCharacterEquipment* view = equipment;

    if (view->equipment_checksum != (view->checksum_salt ^ ((view->encoded_equipment_ids[1] + view->encoded_equipment_ids[2]) ^
                                                            (view->encoded_equipment_ids[3] + view->encoded_equipment_ids[0]))))
    {
        return;
    }

    if (slot < 0)
    {
        return;
    }

    if (slot > (view->encoded_slot_limit ^ 0x7E93))
    {
        return;
    }

    equipment->encoded_equipment_ids[slot] = 0x7E93;
    equipment->equipment_checksum = equipment->checksum_salt ^ ((equipment->encoded_equipment_ids[1] + equipment->encoded_equipment_ids[2]) ^
                                                                (equipment->encoded_equipment_ids[3] + equipment->encoded_equipment_ids[0]));
}

/**
 * @brief Find the record of an item.
 * @param items Item table.
 * @param item_id Item ID.
 * @return Item record, or null for an invalid ID.
 */
static inline Battle230880Item* item_record(Battle230880Item* items, s16 item_id)
{
    u8 valid = item_id >= 1 && item_id < 0xBB9;

    if (valid)
    {
        return &items[item_id - 1];
    }

    return 0;
}

/**
 * @brief Add up the item factors and trophy bonuses that work for the whole party: party effects, enemy attack and defense, experience and money.
 * @param self Unused.
 */
void refresh_party_item_effects(void* self)
{
    u16 rate = 0;
    s16 chance = 0;
    s32 experience = 0x2000;
    u16 money = 0;
    ((Battle230880Object*)g_battle)->unk68->party_effects = 0;
    s32 i;
    Battle230880Object5* party = (Battle230880Object5*)((Battle230880Object*)g_battle)->unk18->characters;

    for (i = 0; i < 0xB; i++)
    {
        Battle230880Object2* member = party->unk78[i];

        if (member == 0 || battle_get_side((BattleActor*)member, 0) == 1)
        {
            continue;
        }

        LibCharacterEquipment* equipment = member->func_slotA0();

        if (equipment == 0)
        {
            continue;
        }

        for (s32 slot = 0; slot < (equipment->encoded_slot_limit ^ 0x7E93); slot++)
        {
            s16 item_id = worn_item_id(equipment, slot);

            if (item_id == 0)
            {
                continue;
            }

            Battle230880Item* item = item_record(((Battle230880Item*)D_1B64F8), item_id);

            if (item == 0)
            {
                remove_item(equipment, slot);
                continue;
            }

            for (s32 j = 0; j < 8; j++)
            {
                u16 factor = func_0040D930(item, j);

                if (factor == 0)
                {
                    continue;
                }

                switch (factor)
                {
                case 0xED:
                case 0x27A:
                case 0x27B:
                    ((Battle230880Object*)g_battle)->unk68->party_effects |= 1;
                    break;
                case 0xEE:
                case 0x27C:
                case 0x27D:
                    ((Battle230880Object*)g_battle)->unk68->party_effects |= 2;
                    break;
                case 0xEF:
                    ((Battle230880Object*)g_battle)->unk68->party_effects |= 4;
                    break;
                case 0x8A:
                case 0x25E:
                case 0x25F:
                    ((Battle230880Object*)g_battle)->unk68->party_effects |= 0x200;
                    break;
                case 0x8B:
                    ((Battle230880Object*)g_battle)->unk68->party_effects |= 0x400;
                    break;
                case 0x67:
                case 0x24B:
                case 0x24C:
                    experience += 0x333;
                    break;
                case 0x68:
                    experience += 0x666;
                    break;
                case 0x69:
                    experience += 0x999;
                    break;
                case 0x13F:
                    experience -= 0x1000;
                    break;
                case 0x140:
                    experience -= 0x1CCC;
                    break;
                case 0x13A:
                    ((Battle230880Object*)g_battle)->unk68->party_effects |= 0x800;
                    break;
                case 0x137:
                    rate += 0x500;
                    break;
                case 0x13B:
                    chance += 0x4C;
                    break;
                case 0x13C:
                    chance += 0x4C;
                    money += 0x300;
                    break;
                case 0x13D:
                    chance += 0x80;
                    money += 0x500;
                    break;
                case 0x13E:
                    chance += 0x100;
                    money += 0xA00;
                    break;
                }
            }

            if (experience > 0x4000)
            {
                experience = 0x4000;
            }
            else if (experience < 0x333)
            {
                experience = 0x333;
            }

            if (rate > 0x1400)
            {
                rate = 0x1400;
            }
            else if (rate < 0x20)
            {
                rate = 0x20;
            }

            if (money > 0x1400)
            {
                money = 0x1400;
            }
            else if (money < 0x19)
            {
                money = 0x19;
            }

            if (chance > 0x400)
            {
                chance = 0x400;
            }
            else if (chance < 0)
            {
                chance = 0;
            }
        }
    }

    if (rate < 0x100)
    {
        rate = 0x100;
    }

    if (money < 0x100)
    {
        money = 0x100;
    }

    ((Battle230880Object*)g_battle)->unk68->enemy_defense_rate = rate;
    ((Battle230880Object*)g_battle)->unk68->enemy_attack_bonus = chance;
    ((Battle230880Object*)g_battle)->unk68->experience_rate = experience;
    ((Battle230880Object*)g_battle)->unk68->money_rate = money;

    if (((Battle230880Object*)g_battle)->unk2c_bits.bit7 == 0)
    {
        void* trophies = ((Battle230880Object*)g_battle)->unk04 + 0xA8;
        s32 flags = ((Battle230880Object*)g_battle)->unk68->party_effects;

        for (u32 i = 0; i < 6; i++)
        {
            if (func_00456F10(trophies, D_3DC950[i].unk00) != 0)
            {
                flags |= D_3DC950[i].unk04;
            }
        }

        ((Battle230880Object*)g_battle)->unk68->party_effects |= flags;
    }
}

struct Battle230EA0Item
{
    u8 unk00[0x10];
};

struct Battle230EA0Object4
{
    u8 unk00[0x57C];
    u8 unk57c[0x1];
    s8 unk57d;
    s8 unk57e;
    u8 unk57f[0x1];
    u16 unk580;
    u8 unk582[0x12];
    s16 unk594;
    s16 unk596;
    s16 unk598;
    s16 unk59a;
    u16 unk59c;
    u16 unk59e;
    u16 unk5a0;
    u16 unk5a2;
    s16 unk5a4;
    s16 unk5a6;
    s16 unk5a8;
    s16 unk5aa;
    u8 unk5ac[0x44];
    s32 unk5f0[4];
    u8 unk600[0x70];
    float unk670;
    u8 unk674[0x510];
    LibCharacterRecord* unkb84;
    u8 unkb88[0x165];
    s8 unkced;
    s8 unkcee;
    u8 unkcef[0x69];
    LibCharacterEquipment* unkd58;
    u8 unkd5c[0xB8];
    s32 unke14;
};

/**
 * @brief Stores the maximum fury and lowers the fury to it.
 *
 * @param record Character record.
 * @param fury Displayed maximum fury.
 */
static inline void set_max_fury(LibCharacterRecord* record, float fury)
{
    fury = clamp_fury(fury);
    record->scaled_max_fury = 16.0f * fury;

    if (!(character_fury(record) <= fury))
    {
        set_character_fury(record, fury);
    }
}

/**
 * @brief Checks whether an item ID is in the item table.
 *
 * @param item_id Item ID.
 * @return Whether the ID is valid.
 */
static inline bool is_item(s32 item_id)
{
    u8 valid = item_id > 0 && item_id <= 0xBB8;
    return valid;
}

/**
 * @brief Finds the record of an item.
 *
 * @param items Item table.
 * @param item_id Item ID.
 * @return The record, or 0 for an invalid ID.
 */
static inline Battle230EA0Item* item_record(Battle230EA0Item* items, s16 item_id)
{
    if (is_item(item_id))
    {
        return &items[item_id - 1];
    }

    return 0;
}

/**
 * @brief Read the factors of the items an actor wears again: critical and gauge bonuses, HP and MP costs, survival chance, speed, recovery and resistances.
 * @param self Actor to update.
 */
void refresh_item_factors(Battle230EA0Object4* self)
{
    LibCharacterRecord* record = self->unkb84;
    LibCharacterEquipment* equipment = self->unkd58;

    if (record == 0 || equipment == 0)
    {
        return;
    }

    set_max_fury(record, 100.0f);

    for (s32 i = 0; i < 4; i++)
    {
        self->unk5f0[i] = 0;
    }

    self->unk57d = 0;
    self->unkced = 0;
    self->unkcee = 0;
    self->unk57e = 0;
    self->unk580 = 0;
    self->unk670 = 1.0f;
    self->unk594 = 0;
    self->unk596 = 0;
    self->unk598 = 0;
    self->unk59a = 0;
    self->unk59c = 0x100;
    self->unk59e = 0x100;
    self->unk5a0 = 0x100;
    self->unk5a2 = 0;
    self->unk5a4 = 0;
    self->unk5a6 = 0;
    self->unk5a8 = 0;
    self->unk5aa = 0;
    u8 kinds = 0;

    for (s32 slot = 0; slot < (equipment->encoded_slot_limit ^ 0x7E93); slot++)
    {
        s16 item_id = equipment_item_id(equipment, slot);

        if (item_id == 0)
        {
            continue;
        }

        Battle230EA0Item* item = item_record(((Battle230EA0Item*)D_1B64F8), item_id);

        if (item == 0)
        {
            set_equipment_item_id(equipment, slot, 0);
            continue;
        }

        for (s32 i = 0; i < 8; i++)
        {
            u16 factor = func_0040D930(item, i);

            if (factor == 0)
            {
                continue;
            }

            switch (factor)
            {
            case 0x1BC:
            case 0x298:
            case 0x299:
                self->unk5aa += 3;
                break;
            case 0x1BD:
            case 0x29A:
            case 0x29B:
                self->unk5aa += 7;
                break;
            case 0x1BE:
            case 0x29C:
            case 0x29D:
                self->unk5aa += 0xC;
                break;
            case 0x1BF:
                self->unk5aa += 0x12;
                break;
            case 0x1C0:
                self->unk5aa += 0x19;
                break;
            case 0x1C1:
                self->unk5aa += 0x26;
                break;
            case 0x1C2:
                self->unk5aa += 0x33;
                break;
            case 0x1C3:
                self->unk5aa += 0x4C;
                break;
            case 0x1C4:
                self->unk5aa += 0x80;
                break;
            case 0x1C5:
                self->unk5aa += 0xCC;
                break;
            case 0x4B:
            case 0x22D:
            case 0x22E:
                self->unk57d++;
                break;
            case 0x4C:
            case 0x22F:
            case 0x230:
                self->unk57d += 2;
                break;
            case 0x4D:
            case 0x231:
            case 0x232:
                self->unk57d += 3;
                break;
            case 0x4E:
            case 0x233:
            case 0x234:
                self->unk57d += 4;
                break;
            case 0x4F:
            case 0x235:
            case 0x236:
                self->unk57d += 5;
                break;
            case 0x50:
                self->unk5f0[0] |= 1;
                break;
            case 0x51:
                self->unk5f0[0] |= 2;
                break;
            case 0x52:
                self->unk5f0[0] |= 4;
                break;
            case 0x53:
            case 0x237:
            case 0x238:
                if (self->unkced > -20)
                {
                    self->unkced = -20;
                }

                break;
            case 0x54:
            case 0x239:
            case 0x23A:
                if (self->unkced > -30)
                {
                    self->unkced = -30;
                }

                break;
            case 0x55:
            case 0x23B:
            case 0x23C:
                if (self->unkced > -40)
                {
                    self->unkced = -40;
                }

                break;
            case 0x56:
                if (self->unkced > -50)
                {
                    self->unkced = -50;
                }

                break;
            case 0x57:
            case 0x23D:
            case 0x23E:
                if (self->unkcee > -20)
                {
                    self->unkcee = -20;
                }

                break;
            case 0x58:
            case 0x23F:
            case 0x240:
                if (self->unkcee > -30)
                {
                    self->unkcee = -30;
                }

                break;
            case 0x59:
            case 0x241:
            case 0x242:
                if (self->unkcee > -40)
                {
                    self->unkcee = -40;
                }

                break;
            case 0x5A:
                if (self->unkcee > -50)
                {
                    self->unkcee = -50;
                }

                break;
            case 0x192:
                if (self->unkced == 0)
                {
                    self->unkced = 50;
                }

                if (self->unkcee == 0)
                {
                    self->unkcee = 50;
                }

                break;
            case 0xA5:
            case 0x264:
            case 0x265:
                self->unk580 += 20;
                break;
            case 0xA6:
            case 0x266:
            case 0x267:
                self->unk580 += 30;
                break;
            case 0xA7:
                self->unk580 += 50;
                break;
            case 0x136:
                self->unk5f0[0] |= 8;
                break;
            case 0x5E:
            case 0x247:
            case 0x248:
                self->unk670 += 0.05f;
                break;
            case 0x8D:
                self->unk670 += 0.02f;
                break;
            case 0x5F:
            case 0x249:
            case 0x24A:
                self->unk670 += 0.1f;
                break;
            case 0x60:
                self->unk670 += 0.2f;
                break;
            case 0x61:
                self->unk670 += 0.3f;
                break;
            case 0x141:
                self->unk670 -= 0.3f;
                break;
            case 0x6D:
            case 0x24D:
            case 0x24E:
                self->unk596 += 5;
                break;
            case 0x6E:
            case 0x24F:
            case 0x250:
                self->unk596 += 10;
                break;
            case 0x6F:
                self->unk596 += 20;
                break;
            case 0x170:
                self->unk594 -= 5;
                break;
            case 0x171:
                self->unk594 -= 10;
                break;
            case 0x172:
                self->unk594 -= 20;
                break;
            case 0x15C:
                self->unk598 += 5;
                break;
            case 0x15D:
                self->unk598 += 10;
                break;
            case 0x15E:
                self->unk598 += 20;
                break;
            case 0x15F:
                self->unk598 += 30;
                break;
            case 0x165:
                self->unk5f0[0] |= 0x10;

                if (!(character_fury(record) <= 50.0f))
                {
                    set_character_fury(record, 50.0f);
                }

                set_max_fury(record, 50.0f);
                break;
            case 0x8C:
                self->unk59a--;
                self->unk670 += 0.05f;
                break;
            case 0x5B:
            case 0x243:
            case 0x244:
                self->unk59a--;
                break;
            case 0x5C:
            case 0x245:
            case 0x246:
                self->unk59a -= 2;
                break;
            case 0x5D:
                self->unk59a -= 3;
                break;
            case 0x6A:
                self->unk59c *= 2;
                break;
            case 0x6B:
                self->unk59c *= 3;
                break;
            case 0x6C:
                self->unk59c *= 4;
                break;
            case 0x10D:
                self->unk59c >>= 1;
                self->unk5a0 /= 5;
                break;
            case 0x10E:
                self->unk59c /= 5;
                self->unk5a0 /= 10;
                break;
            case 0x10F:
                self->unk59c /= 10;
                self->unk5a0 /= 5;
                break;
            case 0x110:
                self->unk59c += static_cast<u16>(self->unk59c / 2);
                self->unk5a0 += static_cast<u16>(self->unk5a0 / 2);
                break;
            case 0x111:
                self->unk59c += static_cast<u16>(self->unk59c / 2);
                self->unk5a0 *= 2;
                break;
            case 0x112:
                self->unk59c += static_cast<u16>(self->unk59c / 2);
                self->unk5a0 *= 3;
                break;
            case 0x193:
                self->unk59a += 4;
                break;
            case 0x9B:
            case 0x260:
            case 0x261:
                self->unk5f0[0] |= 0x20;
                break;
            case 0x9C:
            case 0x262:
            case 0x263:
                self->unk5f0[0] |= 0x40;
                break;
            case 0x9D:
                self->unk5f0[0] |= 0x80;
                break;
            case 0x2A4:
                self->unk5f0[0] |= 0x100;
                break;
            case 0x7A:
            case 0x252:
            case 0x253:
                self->unk5f0[0] |= 0x200;
                self->unk5a2 += 3;
                break;
            case 0x7B:
            case 0x254:
            case 0x255:
                self->unk5f0[0] |= 0x200;
                self->unk5a2 += 6;
                break;
            case 0x7C:
                self->unk5f0[0] |= 0x200;
                self->unk5a2 += 0xC;
                break;
            case 0xBD:
                self->unk5f0[0] |= 0x400;
                break;
            case 0xBC:
                self->unk5f0[0] |= 0x800;
                break;
            case 0xBF:
                self->unk5f0[0] |= 0x1000;
                break;
            case 0xBE:
                self->unk5f0[0] |= 0x2000;
                break;
            case 0xB7:
                self->unk5f0[0] |= 0x4000;
                break;
            case 0xB8:
                self->unk5f0[0] |= 0x8000;
                break;
            case 0xB9:
                self->unk5f0[0] |= 0x10000;
                break;
            case 0xBA:
                self->unk5f0[0] |= 0x20000;
                break;
            case 0xBB:
                self->unk5f0[0] |= 0x40000;
                break;
            case 0x2BE:
                self->unk5f0[0] |= 0x80000;
                break;
            case 0x2BF:
                self->unk5f0[0] |= 0x100000;
                break;
            case 0x1AC:
                self->unk5f0[0] |= 0x200000;
                break;
            case 0x292:
                self->unk5f0[0] |= 0x400000;
                break;
            case 0x179:
                self->unk5f0[1] |= 1;
                break;
            case 0x17A:
                self->unk5f0[1] |= 2;
                break;
            case 0x17B:
                self->unk5f0[1] |= 4;
                break;
            case 0x1A8:
                self->unk5f0[1] |= 8;
                break;
            case 0x1A9:
                self->unk5f0[1] |= 0x10;
                break;
            case 0x1AA:
                self->unk5f0[1] |= 0x20;
                break;
            case 0x1AB:
                self->unk5f0[1] |= 0x40;
                break;
            case 0x28E:
                self->unk5f0[1] |= 0x80;
                break;
            case 0x28F:
                self->unk5f0[1] |= 0x100;
                break;
            case 0x290:
                self->unk5f0[1] |= 0x200;
                break;
            case 0x291:
                self->unk5f0[1] |= 0x400;
                break;
            case 0x17C:
                self->unk5f0[1] |= 0x800;
                break;
            case 0x17D:
                self->unk5f0[1] |= 0x1000;
                break;
            case 0x2B7:
                self->unk5f0[0] |= 0x800000;
                break;
            case 0x2B8:
                self->unk5f0[0] |= 0x1000000;
                break;
            case 0x2B9:
                self->unk5f0[0] |= 0x2000000;
                break;
            case 0x2BA:
                self->unk5f0[0] |= 0x4000000;
                break;
            case 0x2BB:
                self->unk5f0[0] |= 0x8000000;
                break;
            case 0x2BD:
                self->unk5f0[0] |= 0x10000000;
                break;
            case 0xC0:
                self->unk5f0[0] |= 0x20000000;
                break;
            case 0xC1:
                self->unk5f0[0] |= 0x40000000;
                break;
            case 0x175:
                self->unk5f0[1] |= 0x2000;
                break;
            case 0x176:
                self->unk5f0[1] |= 0x4000;
                break;
            case 0x177:
                self->unk5f0[1] |= 0x8000;
                break;
            case 0x1AD:
            case 0x293:
                self->unk57e++;
                break;
            case 0x1AE:
            case 0x294:
                self->unk57e += 2;
                break;
            case 0x1AF:
            case 0x295:
                self->unk57e += 3;
                break;
            case 0x16F:
                self->unk5f0[0] |= 0x80000000;
                break;
            case 0xA8:
                self->unk5a4 += 0x19;
                break;
            case 0xA9:
                self->unk5a4 += 0x33;
                break;
            case 0xAA:
                self->unk5a4 += 0x4C;
                break;
            case 0xAB:
                self->unk5a6 += 0x19;
                break;
            case 0xAC:
                self->unk5a6 += 0x33;
                break;
            case 0xAD:
                self->unk5a6 += 0x4C;
                break;
            case 0x70:
                self->unk5f0[1] |= 0x40000;
                break;
            case 0x71:
                self->unk5f0[1] |= 0x80000;
                break;
            case 0x72:
                self->unk5f0[1] |= 0x100000;
                break;
            case 0x73:
                self->unk5f0[1] |= 0x200000;
                break;
            case 0x74:
                self->unk5f0[1] |= 0x400000;
                break;
            case 0x75:
                self->unk5f0[1] |= 0x800000;
                break;
            case 0x76:
                self->unk5f0[1] |= 0x1000000;
                break;
            case 0x77:
                self->unk5f0[1] |= 0x2000000;
                break;
            case 0x173:
                self->unk5f0[1] |= 0x10000;
                kinds |= 1;
                break;
            case 0x174:
                self->unk5f0[1] |= 0x20000;
                kinds |= 2;
                break;
            case 0xAE:
                self->unk5a8 += 0x19;
                break;
            case 0xAF:
                self->unk5a8 += 0x4C;
                break;
            case 0xB0:
                self->unk5a8 += 0x80;
                break;
            case 0x8E:
                self->unk5f0[1] |= 0x4000000;
                break;
            case 0x93:
                self->unk5f0[1] |= 0x8000000;
                break;
            case 0x8F:
                self->unk5f0[1] |= 0x10000000;
                break;
            case 0x94:
                self->unk5f0[1] |= 0x20000000;
                break;
            case 0x90:
                self->unk5f0[1] |= 0x40000000;
                break;
            case 0x95:
                self->unk5f0[1] |= 0x80000000;
                break;
            case 0x91:
                self->unk5f0[2] |= 1;
                break;
            case 0x96:
                self->unk5f0[2] |= 2;
                break;
            case 0x92:
                self->unk5f0[2] |= 4;
                break;
            case 0x97:
                self->unk5f0[2] |= 8;
                break;
            case 0xCE:
                self->unk5f0[2] |= 0x10;
                break;
            case 0xCF:
                self->unk5f0[2] |= 0x20;
                break;
            case 0xD0:
                self->unk5f0[2] |= 0x40;
                break;
            case 0xD1:
                self->unk5f0[2] |= 0x80;
                break;
            case 0xD2:
                self->unk5f0[2] |= 0x100;
                break;
            case 0xD3:
                self->unk5f0[2] |= 0x200;
                break;
            case 0xD4:
                self->unk5f0[2] |= 0x400;
                break;
            case 0xD5:
                self->unk5f0[2] |= 0x800;
                break;
            case 0x78:
                self->unk5f0[2] |= 0x1000;
                break;
            case 0x251:
                self->unk5f0[2] |= 0x2000;
                break;
            case 0x79:
                self->unk5f0[2] |= 0x4000;
                break;
            case 0x83:
                self->unk5f0[2] |= 0x8000;
                break;
            case 0x84:
                self->unk5f0[2] |= 0x10000;
                break;
            case 0x85:
                self->unk5f0[2] |= 0x20000;
                break;
            case 0x86:
                self->unk5f0[2] |= 0x40000;
                break;
            case 0xC2:
                self->unk5f0[2] |= 0x80000;
                break;
            case 0xC3:
                self->unk5f0[2] |= 0x100000;
                break;
            case 0xC4:
                self->unk5f0[2] |= 0x200000;
                break;
            case 0xC5:
                self->unk5f0[2] |= 0x400000;
                break;
            case 0xC6:
                self->unk5f0[2] |= 0x800000;
                break;
            case 0xC7:
                self->unk5f0[2] |= 0x1000000;
                break;
            case 0xC8:
                self->unk5f0[2] |= 0x2000000;
                break;
            case 0xC9:
                self->unk5f0[2] |= 0x4000000;
                break;
            case 0xCA:
                self->unk5f0[2] |= 0x8000000;
                break;
            case 0xCB:
                self->unk5f0[2] |= 0x10000000;
                break;
            case 0xCC:
                self->unk5f0[2] |= 0x20000000;
                break;
            case 0xCD:
                self->unk5f0[2] |= 0x40000000;
                break;
            case 0x87:
                self->unk5f0[2] |= 0x80000000;
                break;
            case 0x88:
                self->unk5f0[3] |= 1;
                break;
            case 0x89:
                self->unk5f0[3] |= 2;
                break;
            }
        }

        if (self->unk57d > 5)
        {
            self->unk57d = 5;
        }

        if (self->unk57e > 3)
        {
            self->unk57e = 3;
        }

        if (self->unk5a8 > 128)
        {
            self->unk5a8 = 128;
        }
        else if (self->unk5a8 < 0)
        {
            self->unk5a8 = 0;
        }

        if (self->unk59c > 1024)
        {
            self->unk59c = 1024;
        }
        else if (self->unk59c < 25)
        {
            self->unk59c = 25;
        }

        if (self->unk59e > 1024)
        {
            self->unk59e = 1024;
        }
        else if (self->unk59e < 12)
        {
            self->unk59e = 12;
        }

        if (self->unk5a0 > 768)
        {
            self->unk5a0 = 768;
        }
        else if (self->unk5a0 < 25)
        {
            self->unk5a0 = 25;
        }

        if (self->unk5a6 < 0)
        {
            self->unk5a6 = 0;
        }
        else if (self->unk5a6 > 76)
        {
            self->unk5a6 = 76;
        }

        if (self->unk5a4 < 0)
        {
            self->unk5a4 = 0;
        }
        else if (self->unk5a4 > 76)
        {
            self->unk5a4 = 76;
        }

        if (self->unk5aa > 205)
        {
            self->unk5aa = 205;
        }
        else if (self->unk5aa < -64)
        {
            self->unk5aa = -64;
        }

        if (self->unk580 > 50)
        {
            self->unk580 = 50;
        }
    }

    self->unke14 = kinds;

    if (self->unk594 > 20)
    {
        self->unk594 = 20;
    }
    else if (self->unk594 < -20)
    {
        self->unk594 = -20;
    }

    if (self->unk596 > 20)
    {
        self->unk596 = 20;
    }
    else if (self->unk596 < -20)
    {
        self->unk596 = -20;
    }

    if (self->unk59a > 4)
    {
        self->unk59a = 4;
    }
    else if (self->unk59a < -4)
    {
        self->unk59a = -4;
    }

    if (self->unk598 > 30)
    {
        self->unk598 = 30;
    }
    else if (self->unk598 < -30)
    {
        self->unk598 = -30;
    }

    if (!(self->unk670 <= 1.3f))
    {
        self->unk670 = 1.3f;
    }
    else if (self->unk670 < 0.6f)
    {
        self->unk670 = 0.6f;
    }

    if (self->unk5a2 > 12)
    {
        self->unk5a2 = 12;
    }
}

/**
 * @brief Test an item record's number.
 * @param number One-based record number.
 * @return True inside the table.
 */
static inline bool is_item_number(s16 number)
{
    return number > 0 && number <= 3000;
}

/**
 * @brief Look up an item record.
 * @param records Item records.
 * @param number One-based record number.
 * @return Record, or zero for a number outside the table.
 */
static inline ItemCreationAllocationRecord* item_record(ItemCreationAllocationRecord* records, s16 number)
{
    if (!is_item_number(number))
    {
        return 0;
    }

    return &records[number - 1];
}

/**
 * @brief Calculate an item record's checksum.
 * @param record Item record.
 * @return Calculated checksum.
 */
static inline u16 item_checksum(ItemCreationAllocationRecord* record)
{
    return (0x83CF << record->checksum_shift) ^ ((((const u16*)record)[4] + (((const u16*)record)[0] + ((const u16*)record)[2])) ^
                                                 (((const u16*)record)[1] + (((const u16*)record)[3] + ((const u16*)record)[5])));
}

/**
 * @brief Test an item record's checksum.
 * @param record Item record.
 * @return True when the stored checksum differs.
 */
static inline bool is_item_invalid(ItemCreationAllocationRecord* record)
{
    return record->checksum != item_checksum(record);
}

/**
 * @brief Read an item record's definition index.
 * @param record Item record.
 * @return Definition index, or zero when the checksum differs.
 */
static inline u16 item_definition_index(ItemCreationAllocationRecord* record)
{
    if (is_item_invalid(record))
    {
        return 0;
    }

    return record->definition_factors.bits.definition_index;
}

/** Encoded stat of a character record. */
struct Battle232D70Stat
{
    s32 base;
    s32 effective;
    s32 value;
};

/**
 * @brief Return how much equipment adds to a stat.
 * @param effective Encoded stat with equipment.
 * @param base Encoded stat without equipment.
 * @param stored Stored checksum.
 * @param value Encoded current stat.
 * @param salt Checksum salt.
 * @return Difference, or zero when the checksum differs.
 */
static inline s32 stat_bonus(const Battle232D70Stat* stat, const s32& check, const u32& salt)
{
    s32 effective = stat->effective;
    s32 base = stat->base;
    s32 stored = check;
    s32 high;
    s32 low;
    s32 checksum = salt ^ (stat->value ^ (base + effective));

    if (stored != checksum)
    {
        high = 0;
    }
    else
    {
        high = effective ^ LIB_CHARACTER_XOR_WORD;
    }

    if (stored != checksum)
    {
        low = 0;
    }
    else
    {
        low = base ^ LIB_CHARACTER_XOR_WORD;
    }

    return high - low;
}

/**
 * @brief Return how much equipment adds to a stat of the equipment record.
 * @param effective Encoded stat with equipment.
 * @param base Encoded stat without equipment.
 * @param stored Stored checksum.
 * @param value Encoded current stat.
 * @param salt Checksum salt.
 * @return Difference, or zero when the checksum differs.
 */
static inline s32 half_stat_bonus(const LibCharacterEquipment* stat, const s32& check, const u32& salt)
{
    s32 effective = stat->encoded_effective_luck;
    s32 base = stat->encoded_base_luck;
    s32 stored = check;
    s32 high;
    s32 low;
    s32 checksum = salt ^ (stat->encoded_luck ^ (base + effective));

    if (stored != checksum)
    {
        high = 0;
    }
    else
    {
        high = effective ^ 0x7E93;
    }

    if (stored != checksum)
    {
        low = 0;
    }
    else
    {
        low = base ^ 0x7E93;
    }

    return high - low;
}

/**
 * @brief Return how much equipment adds to intelligence.
 * @param record Character record.
 * @return Difference, or zero when the checksum differs.
 */
static inline s32 intelligence_bonus(const LibCharacterRecord* record)
{
    s32 stored = record->hit_checksum;
    s32 high;
    s32 low;
    s32 checksum = hit_checksum(record);

    if (stored != checksum)
    {
        high = 0;
    }
    else
    {
        high = record->encoded_effective_intelligence ^ LIB_CHARACTER_XOR_WORD;
    }

    if (stored != checksum)
    {
        low = 0;
    }
    else
    {
        low = record->encoded_base_intelligence ^ LIB_CHARACTER_XOR_WORD;
    }

    return high - low;
}

/**
 * @brief Read an element's damage response.
 * @param equipment Character equipment record.
 * @param index Element index.
 * @return Damage response, or zero outside the table.
 */
static inline u8 damage_response(const LibCharacterEquipment* equipment, s32 index)
{
    if (index < 0 || index >= 4)
    {
        return 0;
    }

    return equipment->elemental_damage_responses[index];
}

/**
 * @brief Return an item definition.
 * @param definitions Item definitions.
 * @param index Definition index.
 * @return Definition.
 */
static inline const ItemCreationCategoryDefinition* definition_at(const ItemCreationCategoryDefinition* definitions, u16 index)
{
    return &definitions[index];
}

/**
 * @brief Bring everything up to date that depends on an actor's equipment: stats, item factors, elemental responses and the weapon.
 */
void BattlePlayerActor::refresh_equipment()
{
    const LibCharacterRecord* record;
    const LibCharacterEquipment* equipment = this->equipment;
    record = this->record;
    func_003F9890(record, equipment, 0, -1);
    refresh_item_factors((Battle230EA0Object4*)this);
    refresh_party_item_effects(this);
    attack_bonus = stat_bonus((const Battle232D70Stat*)&record->encoded_base_attack, record->attack_checksum, record->checksum_salt);
    defense_bonus = stat_bonus((const Battle232D70Stat*)&record->encoded_base_defense, record->defense_checksum, record->checksum_salt);
    agility_bonus = stat_bonus((const Battle232D70Stat*)&record->encoded_base_agility, record->agility_checksum, record->checksum_salt);
    hit_bonus = stat_bonus((const Battle232D70Stat*)&record->encoded_base_hit, record->hit_checksum, record->checksum_salt);
    unk5e0 = intelligence_bonus(record);
    stamina_bonus =
        half_stat_bonus((const LibCharacterEquipment*)&equipment->encoded_base_stamina, (const s32&)equipment->stamina_checksum, equipment->checksum_salt);
    luck_bonus = half_stat_bonus((const LibCharacterEquipment*)&equipment->encoded_base_luck, (const s32&)equipment->luck_checksum, equipment->checksum_salt);

    for (s32 i = 0; i < 4; i++)
    {
        elemental_responses[i] = damage_response(equipment, i);
    }

    ItemCreationAllocationRecord* weapon = item_record(D_1B64F8, equipment_item_id(this->equipment, 0));

    if (weapon != 0)
    {
        weapon_variant = definition_at(D_1B64F0, item_definition_index(weapon))->weapon_variant;
        return;
    }

    weapon_variant = 0;
}

/**
 * @brief Count a cancel bonus in the saved record and award its trophies.
 * @param self Trophy conditions.
 * @param actor Actor that got the bonus.
 */
void count_cancel_bonus(BattleTrophies* self, BattlePlayerActor* actor)
{
    s32 count;
    LibSystemSettings* settings = self->settings;
    LibSealedRecord* record = &settings->sealed_record;
    s32 checksum = settings->sealed_record.checksum;
    const u8* end = (const u8*)&record->checksum;

    if (checksum != (lib_compute_checksum((settings->sealed_record.key * 0x25) & 0xFFFF, record, end - (const u8*)record) & 0xFFFF))
    {
        count = 0;
    }
    else
    {
        count = record->unk50 ^ LIB_RECORD_XOR_WORD;
    }

    end = (const u8*)&record->checksum;
    s32 size = end - (const u8*)record;

    if (record->checksum == (lib_compute_checksum((record->key * 0x25) & 0xFFFF, record, size) & 0xFFFF))
    {
        record->unk50 = (count + 1) ^ LIB_RECORD_XOR_WORD;
        record->key = resident_next_random_word();
        record->checksum = lib_compute_checksum((record->key * 0x25) & 0xFFFF, record, size);
    }

    if (!IS_TROPHY_DONE(self, 0x3C24) && count + 0x1166 >= 0x11C9)
    {
        award_trophy_at(self, 0x3C24, &actor->position, 0x100, 0x138, 2);
    }

    if (!IS_TROPHY_DONE(self, 0x3C25) && count + 0x1166 >= 0x154D)
    {
        award_trophy_at(self, 0x3C25, &actor->position, 0x100, 0x138, 2);
    }

    if (!IS_TROPHY_DONE(self, 0x3C26) && count + 0x1166 >= 0x1D1D)
    {
        award_trophy_at(self, 0x3C26, &actor->position, 0x100, 0x138, 2);
    }
}

u16 func_00457470(u16 value0, const void* object1, s32 value2);

/**
 * @brief Count a lucky star in the saved record and award its trophies.
 * @param self Trophy conditions.
 * @param actor Actor in the picture of the trophy.
 */
void count_lucky_star(BattleTrophies* self, BattleActor* actor)
{
    s32 count;
    LibSystemSettings* settings = self->settings;
    LibSealedRecord* record = &settings->sealed_record;
    s32 checksum = settings->sealed_record.checksum;
    const u8* end = (const u8*)&record->checksum;

    if (checksum != (func_00457470((settings->sealed_record.key * 0x25) & 0xFFFF, record, end - (const u8*)record) & 0xFFFF))
    {
        count = 0;
    }
    else
    {
        count = record->unk4C ^ LIB_RECORD_XOR_WORD;
    }

    end = (const u8*)&record->checksum;
    s32 size = end - (const u8*)record;

    if (record->checksum == (func_00457470((record->key * 0x25) & 0xFFFF, record, size) & 0xFFFF))
    {
        record->unk4C = (count + 1) ^ LIB_RECORD_XOR_WORD;
        record->key = func_0010CF80();
        record->checksum = func_00457470((record->key * 0x25) & 0xFFFF, record, size);
    }

    if (!IS_TROPHY_DONE(self, 0x3CCD) && count + 0x26BA >= 0x26C3)
    {
        award_trophy_at(self, 0x3CCD, &actor->position, 0x100, 0x138, 2);
    }

    if (!IS_TROPHY_DONE(self, 0x3CCE) && count + 0x26BA >= 0x26D7)
    {
        award_trophy_at(self, 0x3CCE, &actor->position, 0x100, 0x138, 2);
    }
}

/**
 * @brief Award the trophies for recovering exactly 777, 7777 or 77777 HP.
 * @param self Trophy conditions.
 * @param amount Recovered HP.
 * @param actor Actor that recovered.
 */
void check_recovery_trophies(BattleTrophies* self, s32 amount, BattleActor* actor)
{
    s32 shifted_amount = amount + 0x11D7;

    if (!IS_TROPHY_DONE(self, 0x3CC1) && shifted_amount == 0x14E0)
    {
        award_trophy_at(self, 0x3CC1, &actor->position, 0x100, 0x138, 2);
    }

    if (!IS_TROPHY_DONE(self, 0x3CC2) && shifted_amount == 0x3038)
    {
        award_trophy_at(self, 0x3CC2, &actor->position, 0x100, 0x138, 2);
    }

    if (!IS_TROPHY_DONE(self, 0x3CC3) && shifted_amount == 0x141A8)
    {
        award_trophy_at(self, 0x3CC3, &actor->position, 0x100, 0x138, 2);
    }
}

/**
 * @brief Count a fatal hit that an actor survived with fury, and award the trophies for it.
 * @param self Trophy conditions.
 * @param actor Actor that survived.
 */
void count_fury_survival(BattleTrophies* self, BattleActor* actor)
{
    self->fury_survival_count++;
    s32 shifted_count = self->fury_survival_count + 0x1A07;

    if (!IS_TROPHY_DONE(self, 0x3CBD) && shifted_count >= 0x1A0A)
    {
        award_trophy_at(self, 0x3CBD, &actor->position, 0x100, 0x138, 2);
    }

    if (!IS_TROPHY_DONE(self, 0x3CBE) && shifted_count >= 0x1A0C)
    {
        award_trophy_at(self, 0x3CBE, &actor->position, 0x100, 0x138, 2);
    }

    if (!IS_TROPHY_DONE(self, 0x3CBF) && shifted_count >= 0x1A11)
    {
        award_trophy_at(self, 0x3CBF, &actor->position, 0x100, 0x138, 2);
    }

    if (!IS_TROPHY_DONE(self, 0x3CC0) && shifted_count >= 0x1A16)
    {
        award_trophy_at(self, 0x3CC0, &actor->position, 0x100, 0x138, 2);
    }
}

/**
 * @brief Award the trophy for hitting often enough with a battle sphere.
 * @param self Trophy conditions.
 * @param position Center of the picture.
 */
void award_battle_sphere_trophy(BattleTrophies* self, FieldVec4A* position)
{
    u8 is_disabled = self->is_disabled;

    if (is_disabled == 0)
    {
        if (!IS_TROPHY_DONE(self, 0x3CFF))
        {
            award_trophy_at(self, 0x3CFF, position, 0x180, 0x1D4, 2);
        }
    }
}

/**
 * @brief Remember that the player gave a command, so the battle no longer counts as won automatically.
 * @param self Trophy conditions.
 */
void mark_command_used(BattleTrophies* self)
{
    if (self->is_disabled == 0)
    {
        self->unk16 = 1;
    }
}

/**
 * @brief Count a Fire Bolt that missed in the saved record and award the trophies for a row of them.
 * @param self Trophy conditions.
 * @param position Center of the picture.
 */
void count_avoided_fire_bolt(BattleTrophies* self, FieldVec4A* position)
{
    s32 is_disabled = self->is_disabled;

    if (is_disabled == 0)
    {
        if (!IS_TROPHY_DONE(self, 0x3CB8))
        {
            award_trophy_at(self, 0x3CB8, position, 0xC0, 0xEA, 2);
        }

        s32 count;
        LibSystemSettings* settings = self->settings;
        LibSealedRecord* record = &settings->sealed_record;
        s32 checksum = settings->sealed_record.checksum;
        const u8* end = (const u8*)&record->checksum;

        count = checksum != (lib_compute_checksum((settings->sealed_record.key * 0x25) & 0xFFFF, record, end - (const u8*)record) & 0xFFFF)
                    ? 0
                    : record->unk2C ^ LIB_RECORD_XOR_WORD;

        count++;

        if (count > BATTLE_COUNT_LIMIT)
        {
            count = BATTLE_COUNT_LIMIT;
        }

        end = (const u8*)&record->checksum;
        s32 size = end - (const u8*)record;

        if (record->checksum == (lib_compute_checksum((record->key * 0x25) & 0xFFFF, record, size) & 0xFFFF))
        {
            record->unk2C = count ^ LIB_RECORD_XOR_WORD;
            record->key = resident_next_random_word();
            record->checksum = lib_compute_checksum((record->key * 0x25) & 0xFFFF, record, size);
        }

        if (!IS_TROPHY_DONE(self, 0x3CD5) && count + 0x147 >= 0x151)
        {
            award_trophy_at(self, 0x3CD5, position, 0xC0, 0xEA, 2);
        }

        if (!IS_TROPHY_DONE(self, 0x3CD6) && count + 0x147 >= 0x179)
        {
            award_trophy_at(self, 0x3CD6, position, 0xC0, 0xEA, 2);
        }
    }
}

/**
 * @brief Award the trophy for an anti-attack aura that hits Mighty Vox.
 * @param self Trophy conditions.
 * @param attacker Unused.
 * @param actor Actor in the picture of the trophy.
 */
void check_aura_trophy(BattleTrophies* self, void* attacker, BattleActor* actor)
{
    u8 is_disabled = self->is_disabled;

    if (is_disabled == 0 && self->battle_id == 0xFC)
    {
        if (!IS_TROPHY_DONE(self, 0x3C8B))
        {
            award_trophy_at(self, 0x3C8B, &actor->position, 0x100, 0x138, 10);
        }
    }
}

/**
 * @brief Count guards in a row and award their trophies. A hit that was not guarded starts the row again.
 * @param self Trophy conditions.
 * @param is_guarded Nonzero when the hit was guarded.
 * @param actor Actor that was attacked.
 */
void count_guard(BattleTrophies* self, s32 is_guarded, BattleActor* actor)
{
    if (self->is_disabled == 0)
    {
        self->idle_seconds = 0;

        if (self->battle_id == 0xFC && is_guarded != 0)
        {
            if (!IS_TROPHY_DONE(self, 0x3C8A))
            {
                award_trophy_at(self, 0x3C8A, &actor->position, 0x100, 0x138, 0xF);
            }
        }

        if (is_guarded != 0)
        {
            self->consecutive_guards++;
            s32 shifted_count = self->consecutive_guards + 0x70;

            if (!IS_TROPHY_DONE(self, 0x3CDC) && shifted_count >= 0x7A)
            {
                award_trophy_at(self, 0x3CDC, &actor->position, 0x100, 0x138, 0xF);
            }

            if (!IS_TROPHY_DONE(self, 0x3CDD) && shifted_count >= 0xA2)
            {
                award_trophy_at(self, 0x3CDD, &actor->position, 0x100, 0x138, 0xF);
            }

            if (!IS_TROPHY_DONE(self, 0x3CDE) && shifted_count >= 0xD4)
            {
                award_trophy_at(self, 0x3CDE, &actor->position, 0x100, 0x138, 0xF);
            }

            if (!IS_TROPHY_DONE(self, 0x3CDF) && shifted_count >= 0x138)
            {
                award_trophy_at(self, 0x3CDF, &actor->position, 0x100, 0x138, 0xF);
            }

            if (!IS_TROPHY_DONE(self, 0x3CE0) && shifted_count >= 0x264)
            {
                award_trophy_at(self, 0x3CE0, &actor->position, 0x100, 0x138, 0xF);
            }
        }
        else
        {
            self->consecutive_guards = 0;
        }
    }
}

/**
 * @brief Count battles in a row that gave at least one item, and award the trophies for them. No item starts the row again.
 * @param self Trophy conditions.
 * @param item_count Number of items obtained in this battle.
 */
void count_received_items(BattleTrophies* self, s32 item_count)
{
    s32 is_disabled = self->is_disabled;

    if (is_disabled == 0)
    {
        if (self->battle_id == 0xFC)
        {
            if (!IS_TROPHY_DONE(self, 0x3C89) && item_count > 0)
            {
                award_trophy_in_area(self, 0x3C89, 0, -0x780, 0x2000, 0x2700, 30);
            }
        }

        s32 count;
        LibSealedRecord* record = &self->settings->sealed_record;

        if (item_count > 0)
        {
            const u8* end = (const u8*)&record->checksum;
            count = record->checksum != (lib_compute_checksum((record->key * 0x25) & 0xFFFF, record, end - (const u8*)record) & 0xFFFF)
                        ? 0
                        : record->unk40 ^ LIB_RECORD_XOR_WORD;
            count++;

            if (count > BATTLE_COUNT_LIMIT)
            {
                count = BATTLE_COUNT_LIMIT;
            }

            end = (const u8*)&record->checksum;
            s32 size = end - (const u8*)record;

            if (record->checksum == (lib_compute_checksum((record->key * 0x25) & 0xFFFF, record, size) & 0xFFFF))
            {
                record->unk40 = count ^ LIB_RECORD_XOR_WORD;
                record->key = resident_next_random_word();
                record->checksum = lib_compute_checksum((record->key * 0x25) & 0xFFFF, record, size);
            }

            if (!IS_TROPHY_DONE(self, 0x3CE4) && count + 0x637 >= 0x641)
            {
                award_trophy_in_area(self, 0x3CE4, 0, -0x780, 0x2000, 0x2700, 30);
            }
        }
        else
        {
            const u8* end = (const u8*)&record->checksum;
            s32 size = end - (const u8*)record;

            if (record->checksum == (lib_compute_checksum((record->key * 0x25) & 0xFFFF, record, size) & 0xFFFF))
            {
                record->unk40 = LIB_RECORD_XOR_WORD;
                record->key = resident_next_random_word();
                record->checksum = lib_compute_checksum((record->key * 0x25) & 0xFFFF, record, size);
            }
        }
    }
}

/**
 * @brief Raise a counter, unless trophies are disabled. Nothing reads the counter.
 * @param self Trophy conditions.
 * @param attacker Unused.
 */
void func_00234420(BattleTrophies* self, s32 attacker)
{
    if (self->is_disabled == 0)
    {
        self->unkbc++;
    }
}

/**
 * @brief Add the damage of a hit to the totals of the player's actors, and count hits in a row that do no damage.
 * @param self Trophy conditions.
 * @param actor Actor.
 * @param hp_damage HP damage.
 * @param mp_damage MP damage.
 * @param keeps_idle_time Whether the time without action goes on.
 * TODO: My guess is that the actor is always the one that was hit; one caller passes a party member that hits another.
 */
void count_damage_taken(BattleTrophies* self, BattleActor* actor, s32 hp_damage, s32 mp_damage, s32 keeps_idle_time)
{
    if (keeps_idle_time == 0)
    {
        self->idle_seconds = 0;
    }

    if (actor != 0 && actor->is_player_controlled() != 0)
    {
        self->hp_damage_taken += hp_damage;

        if (self->hp_damage_taken >= BATTLE_COUNT_LIMIT)
        {
            self->hp_damage_taken = BATTLE_COUNT_LIMIT;
        }

        self->mp_damage_taken += mp_damage;

        if (self->mp_damage_taken >= BATTLE_COUNT_LIMIT)
        {
            self->mp_damage_taken = BATTLE_COUNT_LIMIT;
        }
    }

    if (hp_damage == 0 && mp_damage == 0)
    {
        self->blocked_hits_in_row++;
        s32 state = self->blocked_hits_in_row + 0x3AF;

        if (!IS_TROPHY_DONE(self, 0x3CE9) && state >= 0x3CD)
        {
            award_trophy_in_area(self, 0x3CE9, 0, -0x780, 0x2000, 0x2700, 1);
        }

        if (!IS_TROPHY_DONE(self, 0x3CEA) && state >= 0x3E1)
        {
            award_trophy_in_area(self, 0x3CEA, 0, -0x780, 0x2000, 0x2700, 1);
        }
    }
    else
    {
        self->blocked_hits_in_row = 0;
    }
}

u16 func_00457470(u16 value0, const void* object1, s32 value2);

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Award the trophies for the damage of a hit and count the kind of attack.
 * @param self Trophy conditions.
 * @param hp_damage HP damage.
 * @param mp_damage MP damage.
 * @param attack_kind 0 symbology, 1 normal attack, 2 battle skill, 3 aura, 4 item.
 * @param attack_number Number of the attack within its kind.
 * @param attacker Attacker, or null.
 * @param target Actor that was hit.
 * @param position Center of the picture.
 * @param is_unhurt Nonzero when the target had not been hit before, so the hit can defeat it with a single blow.
 * TODO: My guess for is_unhurt comes from the trophy Defeat Enemy with a Single Blow, which needs it.
 */
void check_damage_trophies(BattleTrophies* self, s32 hp_damage, s32 mp_damage, s32 attack_kind, u32 attack_number, BattleActor* attacker, BattleActor* target,
                           FieldVec4A* position, u8 is_unhurt)
{
    if (self->is_disabled != 0)
    {
        return;
    }

    if (hp_damage + 0x11F < 0x5F5E21E)
    {
        s32 hp = hp_damage + 0x529;

        if (mp_damage + 0x344 < 0x5F5E443)
        {
            s32 mp = mp_damage + 0x18B7;

            if (hp > 0x910 || mp >= 0x1C9F)
            {
                if (!IS_TROPHY_DONE(self, 0x3C1F))
                {
                    award_trophy_at(self, 0x3C1F, position, 0x90, 0xAF, 1);
                }
            }

            if (hp > 0x2C38 || mp >= 0x3FC7)
            {
                if (!IS_TROPHY_DONE(self, 0x3C20))
                {
                    award_trophy_at(self, 0x3C20, position, 0x90, 0xAF, 1);
                }
            }

            if (hp >= 0xC879 || mp >= 0xDC07)
            {
                if (!IS_TROPHY_DONE(self, 0x3C21))
                {
                    award_trophy_at(self, 0x3C21, position, 0x90, 0xAF, 1);
                }
            }

            if (hp >= 0x18BC8 || mp >= 0x19F56)
            {
                if (!IS_TROPHY_DONE(self, 0x3C22))
                {
                    award_trophy_at(self, 0x3C22, position, 0x90, 0xAF, 1);
                }
            }

            if (hp >= 0x18BC8)
            {
                if (!IS_TROPHY_DONE(self, 0x3CB4))
                {
                    ItemCreationAllocationRecord* weapon = item_record(D_1B64F8, equipment_item_id((LibCharacterEquipment*)attacker->get_equipment(), 0));

                    if (weapon != 0 && (u16)(item_definition_index(weapon) + 1) == 0x14B)
                    {
                        award_trophy_at(self, 0x3CB4, position, 0x90, 0xAF, 1);
                    }
                }
            }

            if (hp == 0x598 || mp == 0x1926)
            {
                if (!IS_TROPHY_DONE(self, 0x3CC5))
                {
                    award_trophy_at(self, 0x3CC5, position, 0x90, 0xAF, 1);
                }
            }

            if (hp == 0x607 || mp == 0x1995)
            {
                if (!IS_TROPHY_DONE(self, 0x3CC6))
                {
                    award_trophy_at(self, 0x3CC6, position, 0x90, 0xAF, 1);
                }
            }

            if (hp == 0x676 || mp == 0x1A04)
            {
                if (!IS_TROPHY_DONE(self, 0x3CC7))
                {
                    award_trophy_at(self, 0x3CC7, position, 0x90, 0xAF, 1);
                }
            }

            if (hp == 0x754 || mp == 0x1AE2)
            {
                if (!IS_TROPHY_DONE(self, 0x3CC8))
                {
                    award_trophy_at(self, 0x3CC8, position, 0x90, 0xAF, 1);
                }
            }

            if (hp == 0x832 || mp == 0x1BC0)
            {
                if (!IS_TROPHY_DONE(self, 0x3CC9))
                {
                    award_trophy_at(self, 0x3CC9, position, 0x90, 0xAF, 1);
                }
            }

            if (hp == 0x1ADC || mp == 0x2E6A)
            {
                if (!IS_TROPHY_DONE(self, 0x3CCA))
                {
                    award_trophy_at(self, 0x3CCA, position, 0x90, 0xAF, 1);
                }
            }

            if (hp == 0x238A || mp == 0x3718)
            {
                if (!IS_TROPHY_DONE(self, 0x3CCB))
                {
                    award_trophy_at(self, 0x3CCB, position, 0x90, 0xAF, 1);
                }
            }

            if (hp == 0x134FA || mp == 0x14888)
            {
                if (!IS_TROPHY_DONE(self, 0x3CCC))
                {
                    award_trophy_at(self, 0x3CCC, position, 0x90, 0xAF, 1);
                }
            }
        }
    }

    LibSealedRecord* record = &self->settings->sealed_record;

    if (attack_kind == 0 && attack_number == 1)
    {
        set_checked_count(record, record->unk2C, 0);
    }

    if (attack_kind == 4)
    {
        self->item_hit_count++;
    }
    else
    {
        self->non_item_hit_count++;

        if (attacker != 0 && attacker->was_player_controlled() != 0)
        {
            switch (attack_kind)
            {
            case 0:
                self->symbology_hit_count++;
                break;
            case 1:
                switch (attack_number)
                {
                case 0:
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                    self->minor_attack_hit_count++;
                    break;
                case 6:
                case 7:
                case 8:
                case 9:
                case 10:
                case 11:
                    self->major_attack_hit_count++;
                    break;
                case 12:
                    self->charge_hit_count++;
                    break;
                case 13:
                case 14:
                default:
                    self->other_attack_hit_count++;
                    break;
                }

                break;
            case 2:
                self->battle_skill_hit_count++;
                break;
            case 3:
                self->aura_hit_count++;
                break;
            }
        }
    }

    if (!IS_TROPHY_DONE(self, 0x3BF6) && (hp_damage == character_hp(target->record) || mp_damage == character_mp(target->record)))
    {
        award_trophy_at(self, 0x3BF6, &target->position, 320, 390, 2);
    }

    if (is_unhurt != 0 && (hp_damage >= character_hp(target->record) || mp_damage >= character_mp(target->record)))
    {
        if (!IS_TROPHY_DONE(self, 0x3BF7) && (hp_damage == character_hp(target->record) || mp_damage == character_mp(target->record)))
        {
            award_trophy_at(self, 0x3BF7, &target->position, 320, 390, 2);
        }

        if (!IS_TROPHY_DONE(self, 0x3BF5))
        {
            award_trophy_at(self, 0x3BF5, &target->position, 320, 390, 2);
        }

        s32 count = checked_count(record, record->unk44);
        count++;

        if (count > BATTLE_COUNT_LIMIT)
        {
            count = BATTLE_COUNT_LIMIT;
        }

        set_checked_count(record, record->unk44, count);

        if (!IS_TROPHY_DONE(self, 0x3CE5) && count + 0x7A9 >= 0x7B3)
        {
            award_trophy_at(self, 0x3CE5, &target->position, 320, 390, 2);
        }

        if (!IS_TROPHY_DONE(self, 0x3CE6) && count + 0x7A9 >= 0x7C7)
        {
            award_trophy_at(self, 0x3CE6, &target->position, 320, 390, 2);
        }

        if (!IS_TROPHY_DONE(self, 0x3CE7) && count + 0x7A9 >= 0x7DB)
        {
            award_trophy_at(self, 0x3CE7, &target->position, 320, 390, 2);
        }
    }
    else
    {
        set_checked_count(record, record->unk44, 0);
    }
}
#pragma pop

/**
 * @brief Count an actor that got angry in the saved record and award its trophies.
 * @param self Trophy conditions.
 * @param actor Actor that got angry.
 */
void count_anger(BattleTrophies* self, BattleActor* actor)
{
    if (self->is_disabled == 0)
    {
        s32 count;
        LibSystemSettings* settings = self->settings;
        LibSealedRecord* record = &settings->sealed_record;
        s32 checksum = settings->sealed_record.checksum;
        const u8* end = (const u8*)&record->checksum;

        count = checksum != (lib_compute_checksum((settings->sealed_record.key * 0x25) & 0xFFFF, record, end - (const u8*)record) & 0xFFFF)
                    ? 0
                    : record->unk20 ^ LIB_RECORD_XOR_WORD;
        count++;

        if (count > BATTLE_COUNT_LIMIT)
        {
            count = BATTLE_COUNT_LIMIT;
        }

        end = (const u8*)&record->checksum;
        s32 size = end - (const u8*)record;

        if (record->checksum == (lib_compute_checksum((record->key * 0x25) & 0xFFFF, record, size) & 0xFFFF))
        {
            record->unk20 = count ^ LIB_RECORD_XOR_WORD;
            record->key = resident_next_random_word();
            record->checksum = lib_compute_checksum((record->key * 0x25) & 0xFFFF, record, size);
        }

        if (!IS_TROPHY_DONE(self, 0x3C1B) && count + 0x7CA8 >= 0x7CB2)
        {
            award_trophy_at(self, 0x3C1B, &actor->position, 0xC0, 0xEA, 5);
        }

        if (!IS_TROPHY_DONE(self, 0x3C1C) && count + 0x7CA8 >= 0x7D0C)
        {
            award_trophy_at(self, 0x3C1C, &actor->position, 0xC0, 0xEA, 5);
        }

        if (!IS_TROPHY_DONE(self, 0x3C1D) && count + 0x7CA8 >= 0x7E9C)
        {
            award_trophy_at(self, 0x3C1D, &actor->position, 0xC0, 0xEA, 5);
        }

        if (!IS_TROPHY_DONE(self, 0x3C1E) && count + 0x7CA8 >= 0x8090)
        {
            award_trophy_at(self, 0x3C1E, &actor->position, 0xC0, 0xEA, 5);
        }
    }
}

/**
 * @brief Count a broken guard in the saved record and award its trophies.
 * @param self Trophy conditions.
 * @param actor Actor in the picture of the trophy.
 */
void count_guard_break(BattleTrophies* self, BattleActor* actor)
{
    if (self->is_disabled == 0)
    {
        s32 count;
        LibSystemSettings* settings = self->settings;
        LibSealedRecord* record = &settings->sealed_record;
        s32 checksum = settings->sealed_record.checksum;
        const u8* end = (const u8*)&record->checksum;

        count = checksum != (lib_compute_checksum((settings->sealed_record.key * 0x25) & 0xFFFF, record, end - (const u8*)record) & 0xFFFF)
                    ? 0
                    : record->unk1C ^ LIB_RECORD_XOR_WORD;

        count++;

        if (count > BATTLE_COUNT_LIMIT)
        {
            count = BATTLE_COUNT_LIMIT;
        }

        end = (const u8*)&record->checksum;
        s32 size = end - (const u8*)record;

        if (record->checksum == (lib_compute_checksum((record->key * 0x25) & 0xFFFF, record, size) & 0xFFFF))
        {
            record->unk1C = count ^ LIB_RECORD_XOR_WORD;
            record->key = resident_next_random_word();
            record->checksum = lib_compute_checksum((record->key * 0x25) & 0xFFFF, record, size);
        }

        if (!IS_TROPHY_DONE(self, 0x3C17) && count + 0x3021 >= 0x302B)
        {
            award_trophy_at(self, 0x3C17, &actor->position, 0x100, 0x138, 10);
        }

        if (!IS_TROPHY_DONE(self, 0x3C18) && count + 0x3021 >= 0x3085)
        {
            award_trophy_at(self, 0x3C18, &actor->position, 0x100, 0x138, 10);
        }

        if (!IS_TROPHY_DONE(self, 0x3C19) && count + 0x3021 >= 0x3215)
        {
            award_trophy_at(self, 0x3C19, &actor->position, 0x100, 0x138, 10);
        }

        if (!IS_TROPHY_DONE(self, 0x3C1A) && count + 0x3021 >= 0x3409)
        {
            award_trophy_at(self, 0x3C1A, &actor->position, 0x100, 0x138, 10);
        }

        if (self->battle_id == 0xFC)
        {
            if (!IS_TROPHY_DONE(self, 0x3C8C))
            {
                award_trophy_at(self, 0x3C8C, &actor->position, 0x100, 0x138, 10);
            }
        }
    }
}

/**
 * @brief Award the trophies for reaching a level and for gaining several levels at once.
 * @param self Trophy conditions.
 * @param level New level.
 * @param levels_gained Levels gained in this battle.
 * @param actor Actor that leveled up.
 */
void check_level_trophies(BattleTrophies* self, s32 level, s32 levels_gained, BattleActor* actor)
{
    s32 is_disabled = self->is_disabled;

    if (is_disabled == 0)
    {
        s32 shifted_level = level + 0x200;

        if (!IS_TROPHY_DONE(self, 0x3C13) && shifted_level >= 0x20A)
        {
            award_trophy_at(self, 0x3C13, &actor->position, 0x200, 0x270, 10);
        }

        if (!IS_TROPHY_DONE(self, 0x3C14) && shifted_level >= 0x24D)
        {
            award_trophy_at(self, 0x3C14, &actor->position, 0x200, 0x270, 10);
        }

        if (!IS_TROPHY_DONE(self, 0x3C15) && shifted_level >= 0x278)
        {
            award_trophy_at(self, 0x3C15, &actor->position, 0x200, 0x270, 10);
        }

        if (!IS_TROPHY_DONE(self, 0x3C16) && shifted_level >= 0x2FF)
        {
            award_trophy_at(self, 0x3C16, &actor->position, 0x200, 0x270, 10);
        }

        s32 shifted_gain = levels_gained + 0x149;

        if (!IS_TROPHY_DONE(self, 0x3CD9) && shifted_gain >= 0x14E)
        {
            award_trophy_at(self, 0x3CD9, &actor->position, 0x200, 0x270, 10);
        }

        if (!IS_TROPHY_DONE(self, 0x3CDA) && shifted_gain >= 0x153)
        {
            award_trophy_at(self, 0x3CDA, &actor->position, 0x200, 0x270, 10);
        }

        if (!IS_TROPHY_DONE(self, 0x3CDB) && shifted_gain >= 0x15D)
        {
            award_trophy_at(self, 0x3CDB, &actor->position, 0x200, 0x270, 10);
        }
    }
}

/**
 * @brief Count an incapacitated actor in the saved record, award its trophies and restart the count of survived hits.
 * @param self Trophy conditions.
 * @param actor Actor that fell.
 */
void count_incapacitation(BattleTrophies* self, BattleActor* actor)
{
    if (self->is_disabled == 0)
    {
        self->fury_survival_count = 0;
        s32 count;
        LibSystemSettings* settings = self->settings;
        LibSealedRecord* record = &settings->sealed_record;
        s32 checksum = settings->sealed_record.checksum;
        const u8* end = (const u8*)&record->checksum;

        count = checksum != (lib_compute_checksum((settings->sealed_record.key * 0x25) & 0xFFFF, record, end - (const u8*)record) & 0xFFFF)
                    ? 0
                    : record->unk10 ^ LIB_RECORD_XOR_WORD;

        count++;

        if (count > BATTLE_COUNT_LIMIT)
        {
            count = BATTLE_COUNT_LIMIT;
        }

        end = (const u8*)&record->checksum;
        s32 size = end - (const u8*)record;

        if (record->checksum == (lib_compute_checksum((record->key * 0x25) & 0xFFFF, record, size) & 0xFFFF))
        {
            record->unk10 = count ^ LIB_RECORD_XOR_WORD;
            record->key = resident_next_random_word();
            record->checksum = lib_compute_checksum((record->key * 0x25) & 0xFFFF, record, size);
        }

        if (!IS_TROPHY_DONE(self, 0x3C03) && count + 0x3BDC >= 0x3BF0)
        {
            award_trophy_at(self, 0x3C03, &actor->position, 0x80, 0x9C, 10);
        }

        if (!IS_TROPHY_DONE(self, 0x3C04) && count + 0x3BDC >= 0x3C40)
        {
            award_trophy_at(self, 0x3C04, &actor->position, 0x80, 0x9C, 10);
        }
    }
}

/**
 * @brief Count an escape from battle in the saved record and award the trophies for the total and for escapes in a row.
 * @param self Trophy conditions.
 */
void count_escape(BattleTrophies* self)
{
    if (self->is_disabled == 0)
    {
        s32 count;
        LibSystemSettings* settings = self->settings;
        LibSealedRecord* record = &settings->sealed_record;
        s32 checksum = settings->sealed_record.checksum;
        const u8* end = (const u8*)&record->checksum;
        s32 size = end - (const u8*)record;
        count =
            checksum != (lib_compute_checksum((settings->sealed_record.key * 0x25) & 0xFFFF, record, size) & 0xFFFF) ? 0 : record->unk0C ^ LIB_RECORD_XOR_WORD;
        count++;

        if (count > BATTLE_COUNT_LIMIT)
        {
            count = BATTLE_COUNT_LIMIT;
        }

        end = (const u8*)&record->checksum;
        s32 size2 = end - (const u8*)record;

        if (record->checksum == (lib_compute_checksum((record->key * 0x25) & 0xFFFF, record, size2) & 0xFFFF))
        {
            record->unk0C = count ^ LIB_RECORD_XOR_WORD;
            record->key = resident_next_random_word();
            record->checksum = lib_compute_checksum((record->key * 0x25) & 0xFFFF, record, size2);
        }

        if (!IS_TROPHY_DONE(self, 0x3C01) && count + 0x391 >= 0x3A5)
        {
            award_trophy_in_area(self, 0x3C01, 0x800, 0x240, 0x1000, 0x1380, 1);
        }

        if (!IS_TROPHY_DONE(self, 0x3C02) && count + 0x391 >= 0x3F5)
        {
            award_trophy_in_area(self, 0x3C02, 0x800, 0x240, 0x1000, 0x1380, 1);
        }

        s32 streak;
        streak = record->checksum != (lib_compute_checksum((record->key * 0x25) & 0xFFFF, record, size) & 0xFFFF) ? 0 : record->unk48 ^ LIB_RECORD_XOR_WORD;
        streak++;

        if (streak > BATTLE_COUNT_LIMIT)
        {
            streak = BATTLE_COUNT_LIMIT;
        }

        if (record->checksum == (lib_compute_checksum((record->key * 0x25) & 0xFFFF, record, size2) & 0xFFFF))
        {
            record->unk48 = streak ^ LIB_RECORD_XOR_WORD;
            record->key = resident_next_random_word();
            record->checksum = lib_compute_checksum((record->key * 0x25) & 0xFFFF, record, size2);
        }

        if (!IS_TROPHY_DONE(self, 0x3CE8) && streak + 0x143 >= 0x162)
        {
            award_trophy_in_area(self, 0x3CE8, 0x800, 0x240, 0x1000, 0x1380, 1);
        }
    }
}

/**
 * @brief Read an equipped item after validating the equipment checksum.
 * @param equipment Character equipment record.
 * @param slot Slot index, from zero through the slot limit.
 * @return Item ID, or zero for an invalid checksum or slot.
 */
static inline s32 equipped_item(LibCharacterEquipment* equipment, s32 slot)
{
    if (equipment->equipment_checksum != (equipment->checksum_salt ^ ((equipment->encoded_equipment_ids[1] + equipment->encoded_equipment_ids[2]) ^
                                                                      (equipment->encoded_equipment_ids[3] + equipment->encoded_equipment_ids[0]))))
    {
        return 0;
    }

    if (slot < 0)
    {
        return 0;
    }

    if (slot > static_cast<s32>(equipment->encoded_slot_limit ^ 0x7E93u))
    {
        return 0;
    }

    return static_cast<s16>(equipment->encoded_equipment_ids[slot] ^ 0x7E93);
}

/**
 * @brief Test whether an item ID is in the item table.
 * @param item_id Item ID.
 * @return Whether the ID is valid.
 */
static inline bool is_item_id(s16 item_id)
{
    u8 valid = item_id >= 1;

    if (valid)
    {
        valid = item_id < 0xBB9;
    }

    return valid;
}

/**
 * @brief Find the record of an item.
 * @param items Item table.
 * @param item_id Item ID.
 * @return Item record, or null for an invalid ID.
 */
static inline ItemCreationAllocationRecord* find_item_record(ItemCreationAllocationRecord* items, s16 item_id)
{
    if (!is_item_id(item_id))
    {
        return 0;
    }

    return &items[item_id - 1];
}

/**
 * @brief Award the trophies of a won battle: battle time, HP and state of the party, equipment, special enemies, and wins or final blows in a row.
 * @param self Trophy conditions.
 * @param actor Actor that dealt the last blow.
 */
void check_win_trophies(BattleTrophies* self, BattleActor* actor)
{
    s32 wins;
    s32 paralyzed_count;
    s32 solo_count;
    s32 frozen_count;
    s32 hp_total;
    s32 metal_pipe_count;
    s32 streak;
    s32 untouched_count;
    s32 difficulty;
    s32 fallen_party;
    s32 party_count;
    s32 exact_hp_count;
    s32 equipped_count;
    s32 i;
    s32 j;
    s32 k;
    s32 m;
    LibSealedRecord* record;
    BattleActor* member;
    BattleActor* second_member;
    BattleActor* standing_member;
    BattleActor* armed_member;
    BattleCharacterManager* party;
    s32 hp;
    ItemCreationAllocationRecord* item;

    if (self->is_disabled == 0)
    {
        if (!is_trophy_unavailable(self, 0x3BFE) && self->battle_seconds <= 30.0f)
        {
            award_trophy_in_area(self, 0x3BFE, 0x800, 0x240, 0x1000, 0x1380, 1);
        }

        if (!is_trophy_unavailable(self, 0x3BFF) && self->battle_seconds <= 20.0f)
        {
            award_trophy_in_area(self, 0x3BFF, 0x800, 0x240, 0x1000, 0x1380, 1);
        }

        if (!is_trophy_unavailable(self, 0x3C00) && self->battle_seconds <= 10.0f)
        {
            award_trophy_in_area(self, 0x3C00, 0x800, 0x240, 0x1000, 0x1380, 1);
        }

        if (!is_trophy_unavailable(self, 0x3D03) && !self->has_come_close)
        {
            award_trophy_in_area(self, 0x3D03, 0x800, 0x240, 0x1000, 0x1380, 1);
        }

        if (is_trophy_unavailable(self, 0x3C05) == 0)
        {
            paralyzed_count = 0;
            fallen_party = 0;
            party = g_battle->app->characters;

            for (i = 0; i < 0xB; i++)
            {
                member = (party->actors)[i];

                if (member != 0 && battle_get_side(member, 0) == 0)
                {
                    LibCharacterRecord* member_record = member->record;
                    fallen_party++;

                    if (character_flags(member_record) & 2)
                    {
                        paralyzed_count++;
                    }
                }
            }

            if (paralyzed_count == fallen_party)
            {
                award_trophy_in_area(self, 0x3C05, 0x800, 0x240, 0x1000, 0x1380, 1);
            }
        }

        if (is_trophy_unavailable(self, 0x3C06) == 0)
        {
            frozen_count = 0;
            party_count = 0;
            party = g_battle->app->characters;

            for (j = 0; j < 0xB; j++)
            {
                second_member = (party->actors)[j];

                if (second_member != 0 && battle_get_side(second_member, 0) == 0)
                {
                    LibCharacterRecord* second_record = second_member->record;
                    party_count++;

                    if (character_flags(second_record) & 0x20)
                    {
                        frozen_count++;
                    }
                }
            }

            if (frozen_count == party_count)
            {
                award_trophy_in_area(self, 0x3C06, 0x800, 0x240, 0x1000, 0x1380, 1);
            }
        }

        hp_total = 0;
        exact_hp_count = 0;
        party = g_battle->app->characters;

        for (k = 0; k < 0xB; k++)
        {
            standing_member = (party->actors)[k];

            if (standing_member != 0 && battle_get_side(standing_member, 0) == 0 && !battle_actor_is_down(standing_member))
            {
                LibCharacterRecord* third_record = standing_member->record;
                s32 encoded_hp_value = (s32)third_record->encoded_hp;

                if ((s32)third_record->hp_checksum !=
                    ((s32)third_record->checksum_salt ^ (encoded_hp_value ^ (s32)third_record->encoded_base_hp + (s32)third_record->encoded_max_hp)))
                {
                    lib_character_add_flags(third_record, 1);
                    hp = 0;
                }
                else
                {
                    hp = encoded_hp_value ^ LIB_CHARACTER_XOR_WORD;
                }

                hp_total += hp;

                if (hp + 0xCCC == 0x13C9D)
                {
                    exact_hp_count++;
                }
            }
        }

        switch (hp_total + 0xCCC)
        {
        case 0xCCD:
            if (is_trophy_unavailable(self, 0x3C0B) == 0)
            {
                award_trophy_in_area(self, 0x3C0B, 0x800, 0x240, 0x1000, 0x1380, 1);
            }

            break;
        case 0xCCE:
            if (is_trophy_unavailable(self, 0x3C0A) == 0)
            {
                award_trophy_in_area(self, 0x3C0A, 0x800, 0x240, 0x1000, 0x1380, 1);
            }

            break;
        case 0xCCF:
            if (is_trophy_unavailable(self, 0x3C09) == 0)
            {
                award_trophy_in_area(self, 0x3C09, 0x800, 0x240, 0x1000, 0x1380, 1);
            }

            break;
        case 0xCD0:
            if (is_trophy_unavailable(self, 0x3C08) == 0)
            {
                award_trophy_in_area(self, 0x3C08, 0x800, 0x240, 0x1000, 0x1380, 1);
            }

            break;
        case 0xCD1:
            if (is_trophy_unavailable(self, 0x3C07) == 0)
            {
                award_trophy_in_area(self, 0x3C07, 0x800, 0x240, 0x1000, 0x1380, 1);
            }

            break;
        }

        if (!is_trophy_unavailable(self, 0x3CC4) && exact_hp_count > 0)
        {
            award_trophy_in_area(self, 0x3CC4, 0x800, 0x240, 0x1000, 0x1380, 1);
        }

        metal_pipe_count = 0;
        equipped_count = 0;
        party = g_battle->app->characters;

        for (m = 0; m < 0xB; m++)
        {
            armed_member = (party->actors)[m];

            if (armed_member != 0 && battle_get_side(armed_member, 0) == 0 && !battle_actor_is_down(armed_member))
            {
                item = find_item_record(D_1B64F8, equipped_item((LibCharacterEquipment*)armed_member->get_equipment(), 0));

                if (item != 0 && ((get_item_definition_index(item) & 0xFFFF) + 1 & 0xFFFF) == 0x14B)
                {
                    metal_pipe_count++;
                }

                if (equipped_item((LibCharacterEquipment*)armed_member->get_equipment(), 1) != 0 ||
                    equipped_item((LibCharacterEquipment*)armed_member->get_equipment(), 2) != 0 ||
                    equipped_item((LibCharacterEquipment*)armed_member->get_equipment(), 3) != 0)
                {
                    equipped_count++;
                }
            }
        }

        if (metal_pipe_count > 0 && self->most_standing_members == 1)
        {
            if (is_trophy_unavailable(self, 0x3CB2) == 0)
            {
                award_trophy_in_area(self, 0x3CB2, 0x800, 0x240, 0x1000, 0x1380, 1);
            }

            if (is_trophy_unavailable(self, 0x3CB3) == 0)
            {
                s32 battle_id = self->battle_id;

                if (battle_id == 0xBD || battle_id == 0xDE)
                {
                    award_trophy_in_area(self, 0x3CB3, 0x800, 0x240, 0x1000, 0x1380, 1);
                }
            }

            if (!is_trophy_unavailable(self, 0x3CB5) && self->battle_id == 0xF6)
            {
                award_trophy_in_area(self, 0x3CB5, 0x800, 0x240, 0x1000, 0x1380, 1);
            }

            if (!is_trophy_unavailable(self, 0x3CB6) && self->battle_id == 0x10A)
            {
                award_trophy_in_area(self, 0x3CB6, 0x800, 0x240, 0x1000, 0x1380, 1);
            }
        }

        if (!equipped_count && !is_trophy_unavailable(self, 0x3CB7) && self->battle_id == 0xF6)
        {
            award_trophy_in_area(self, 0x3CB7, 0x800, 0x240, 0x1000, 0x1380, 1);
        }

        record = &self->settings->sealed_record;

        if (actor->is_player_controlled() != 0)
        {
            wins = checked_count(record, record->unk18);
            wins++;

            if (wins > BATTLE_COUNT_LIMIT)
            {
                wins = BATTLE_COUNT_LIMIT;
            }

            set_checked_count(record, record->unk18, wins);

            if (!is_trophy_unavailable(self, 0x3C0F) && wins + 0x3344 >= 0x334E)
            {
                award_trophy_at(self, 0x3C0F, &actor->position, 0xC0, 0xEA, 5);
            }

            if (!is_trophy_unavailable(self, 0x3C10) && wins + 0x3344 >= 0x33A8)
            {
                award_trophy_at(self, 0x3C10, &actor->position, 0xC0, 0xEA, 5);
            }

            if (!is_trophy_unavailable(self, 0x3C11) && wins + 0x3344 >= 0x3538)
            {
                award_trophy_at(self, 0x3C11, &actor->position, 0xC0, 0xEA, 5);
            }

            if (!is_trophy_unavailable(self, 0x3C12) && wins + 0x3344 >= 0x372C)
            {
                award_trophy_at(self, 0x3C12, &actor->position, 0xC0, 0xEA, 5);
            }

            streak = checked_count(record, record->unk30);
            streak++;

            if (streak > BATTLE_COUNT_LIMIT)
            {
                streak = BATTLE_COUNT_LIMIT;
            }

            set_checked_count(record, record->unk30, streak);

            if (!is_trophy_unavailable(self, 0x3CD7) && streak + 0x2C8 >= 0x2D2)
            {
                award_trophy_at(self, 0x3CD7, &actor->position, 0xC0, 0xEA, 5);
            }

            if (!is_trophy_unavailable(self, 0x3CD8) && streak + 0x2C8 >= 0x2FA)
            {
                award_trophy_at(self, 0x3CD8, &actor->position, 0xC0, 0xEA, 5);
            }
        }
        else
        {
            set_checked_count(record, record->unk30, 0);
        }

        if (!self->hp_damage_taken && !self->mp_damage_taken && !is_trophy_unavailable(self, 0x3C23))
        {
            award_trophy_at(self, 0x3C23, &actor->position, 0xC0, 0xEA, 5);
        }

        if (!self->hp_damage_taken && !self->mp_damage_taken)
        {
            untouched_count = checked_count(record, record->unk24);
            untouched_count++;

            if (untouched_count > BATTLE_COUNT_LIMIT)
            {
                untouched_count = BATTLE_COUNT_LIMIT;
            }

            set_checked_count(record, record->unk24, untouched_count);

            if (!is_trophy_unavailable(self, 0x3CCF) && untouched_count + 0x144 >= 0x14E)
            {
                award_trophy_at(self, 0x3CCF, &actor->position, 0xC0, 0xEA, 5);
            }

            if (!is_trophy_unavailable(self, 0x3CD0) && untouched_count + 0x144 >= 0x176)
            {
                award_trophy_at(self, 0x3CD0, &actor->position, 0xC0, 0xEA, 5);
            }

            if (!is_trophy_unavailable(self, 0x3CD1) && untouched_count + 0x144 >= 0x1A8)
            {
                award_trophy_at(self, 0x3CD1, &actor->position, 0xC0, 0xEA, 5);
            }
        }
        else
        {
            set_checked_count(record, record->unk24, 0);
        }

        difficulty = checked_difficulty(self->settings);

        switch (self->battle_id)
        {
        case 0xDD:
            if (!is_trophy_unavailable(self, 0x3C55) && self->battle_seconds <= 60.0f)
            {
                award_trophy_at(self, 0x3C55, &actor->position, 0x100, 0x138, 1);
            }

            if (!is_trophy_unavailable(self, 0x3C56) && !self->hp_damage_taken && !self->mp_damage_taken)
            {
                award_trophy_at(self, 0x3C56, &actor->position, 0x100, 0x138, 1);
            }

            break;
        case 0xF2:
            if (!is_trophy_unavailable(self, 0x3C51) && self->battle_seconds <= 60.0f)
            {
                award_trophy_at(self, 0x3C51, &actor->position, 0x100, 0x138, 1);
            }

            if (!is_trophy_unavailable(self, 0x3C52) && !self->hp_damage_taken && !self->mp_damage_taken)
            {
                award_trophy_at(self, 0x3C52, &actor->position, 0x100, 0x138, 1);
            }

            break;
        case 0x108:
            if (!is_trophy_unavailable(self, 0x3C47) && self->battle_seconds <= 60.0f)
            {
                award_trophy_at(self, 0x3C47, &actor->position, 0x100, 0x138, 1);
            }

            if (!is_trophy_unavailable(self, 0x3C48) && !self->hp_damage_taken && !self->mp_damage_taken)
            {
                award_trophy_at(self, 0x3C48, &actor->position, 0x100, 0x138, 1);
            }

            break;
        case 0xD0:
            break;
        case 0x155:
        case 0x163:
            if (is_trophy_unavailable(self, 0x3CED) == 0)
            {
                award_trophy_at(self, 0x3CED, &actor->position, 0x100, 0x138, 1);
            }

            if (!is_trophy_unavailable(self, 0x3CF7) && !self->hp_damage_taken && !self->mp_damage_taken)
            {
                award_trophy_at(self, 0x3CF7, &actor->position, 0x100, 0x138, 1);
            }

            break;
        case 0x156:
        case 0x164:
            if (is_trophy_unavailable(self, 0x3CEE) == 0)
            {
                award_trophy_at(self, 0x3CEE, &actor->position, 0x100, 0x138, 1);
            }

            if (!is_trophy_unavailable(self, 0x3CF8) && !self->hp_damage_taken && !self->mp_damage_taken)
            {
                award_trophy_at(self, 0x3CF8, &actor->position, 0x100, 0x138, 1);
            }

            break;
        case 0x157:
        case 0x165:
            if (is_trophy_unavailable(self, 0x3CEF) == 0)
            {
                award_trophy_at(self, 0x3CEF, &actor->position, 0x100, 0x138, 1);
            }

            if (!is_trophy_unavailable(self, 0x3CF9) && !self->hp_damage_taken && !self->mp_damage_taken)
            {
                award_trophy_at(self, 0x3CF9, &actor->position, 0x100, 0x138, 1);
            }

            break;
        case 0x158:
        case 0x166:
            if (is_trophy_unavailable(self, 0x3CF0) == 0)
            {
                award_trophy_at(self, 0x3CF0, &actor->position, 0x100, 0x138, 1);
            }

            if (!is_trophy_unavailable(self, 0x3CFA) && !self->hp_damage_taken && !self->mp_damage_taken)
            {
                award_trophy_at(self, 0x3CFA, &actor->position, 0x100, 0x138, 1);
            }

            break;
        case 0x159:
        case 0x15A:
        case 0x15B:
        case 0x15C:
        case 0x15D:
        case 350:
        case 0x15F:
        case 0x160:
        case 0x161:
        case 0x162:
            if (is_trophy_unavailable(self, 0x3CF1) == 0)
            {
                award_trophy_at(self, 0x3CF1, &actor->position, 0x100, 0x138, 1);
            }

            if (!is_trophy_unavailable(self, 0x3CFB) && !self->hp_damage_taken && !self->mp_damage_taken)
            {
                award_trophy_at(self, 0x3CFB, &actor->position, 0x100, 0x138, 1);
            }

            if (difficulty == 2 && !is_trophy_unavailable(self, 0x3CFC))
            {
                award_trophy_at(self, 0x3CFC, &actor->position, 0x100, 0x138, 1);
            }

            if (difficulty == 3 && !is_trophy_unavailable(self, 0x3CFD))
            {
                award_trophy_at(self, 0x3CFD, &actor->position, 0x100, 0x138, 1);
            }

            break;
        }

        if (self->minor_attack_hit_count > 9 && !self->symbology_hit_count && !self->major_attack_hit_count && !self->charge_hit_count &&
            !self->other_attack_hit_count && !self->battle_skill_hit_count && !self->aura_hit_count && !self->item_hit_count)
        {
            if (is_trophy_unavailable(self, 0x3C90) == 0)
            {
                award_trophy_at(self, 0x3C90, &actor->position, 0xC0, 0xEA, 5);
            }

            if (self->minor_attack_hit_count > 0x31)
            {
                switch (self->battle_id)
                {
                case 0xF6:
                    if (is_trophy_unavailable(self, 0x3C91) == 0)
                    {
                        award_trophy_at(self, 0x3C91, &actor->position, 0x100, 0x138, 5);
                    }

                    break;
                case 0xE8:
                    if (is_trophy_unavailable(self, 0x3C92) == 0)
                    {
                        award_trophy_at(self, 0x3C92, &actor->position, 0x100, 0x138, 5);
                    }

                    break;
                case 0x109:
                    if (is_trophy_unavailable(self, 0x3C93) == 0)
                    {
                        award_trophy_at(self, 0x3C93, &actor->position, 0x100, 0x138, 5);
                    }

                    break;
                }
            }
        }

        if (!self->minor_attack_hit_count && !self->symbology_hit_count && self->major_attack_hit_count > 9 && !self->charge_hit_count &&
            !self->other_attack_hit_count && !self->battle_skill_hit_count && !self->aura_hit_count && !self->item_hit_count)
        {
            if (is_trophy_unavailable(self, 0x3C94) == 0)
            {
                award_trophy_at(self, 0x3C94, &actor->position, 0xC0, 0xEA, 5);
            }

            if (self->major_attack_hit_count > 0x31)
            {
                switch (self->battle_id)
                {
                case 0xF6:
                    if (is_trophy_unavailable(self, 0x3C95) == 0)
                    {
                        award_trophy_at(self, 0x3C95, &actor->position, 0x100, 0x138, 5);
                    }

                    break;
                case 0xFE:
                    if (is_trophy_unavailable(self, 0x3C96) == 0)
                    {
                        award_trophy_at(self, 0x3C96, &actor->position, 0x100, 0x138, 5);
                    }

                    break;
                case 0x10A:
                    if (is_trophy_unavailable(self, 0x3C97) == 0)
                    {
                        award_trophy_at(self, 0x3C97, &actor->position, 0x100, 0x138, 5);
                    }

                    break;
                }
            }
        }

        if (!self->minor_attack_hit_count && !self->symbology_hit_count && !self->major_attack_hit_count && !self->charge_hit_count &&
            !self->other_attack_hit_count && !self->battle_skill_hit_count && self->aura_hit_count > 9 && !self->item_hit_count)
        {
            if (is_trophy_unavailable(self, 0x3C98) == 0)
            {
                award_trophy_at(self, 0x3C98, &actor->position, 0xC0, 0xEA, 5);
            }

            if (self->aura_hit_count > 0x31)
            {
                switch (self->battle_id)
                {
                case 0xF6:
                    if (is_trophy_unavailable(self, 0x3C99) == 0)
                    {
                        award_trophy_at(self, 0x3C99, &actor->position, 0x100, 0x138, 5);
                    }

                    break;
                case 0xFE:
                    if (is_trophy_unavailable(self, 0x3C9A) == 0)
                    {
                        award_trophy_at(self, 0x3C9A, &actor->position, 0x100, 0x138, 5);
                    }

                    break;
                case 0xE8:
                    if (is_trophy_unavailable(self, 0x3C9B) == 0)
                    {
                        award_trophy_at(self, 0x3C9B, &actor->position, 0x100, 0x138, 5);
                    }

                    break;
                }
            }
        }

        if (self->item_hit_count > 0 && !self->non_item_hit_count)
        {
            if (is_trophy_unavailable(self, 0x3C9C) == 0)
            {
                award_trophy_at(self, 0x3C9C, &actor->position, 0xC0, 0xEA, 5);
            }

            switch (self->battle_id)
            {
            case 0xC9:
                if (is_trophy_unavailable(self, 0x3C9D) == 0)
                {
                    award_trophy_at(self, 0x3C9D, &actor->position, 0x100, 0x138, 5);
                }

                break;
            case 0xCA:
                if (is_trophy_unavailable(self, 0x3C9E) == 0)
                {
                    award_trophy_at(self, 0x3C9E, &actor->position, 0x100, 0x138, 5);
                }

                break;
            case 0xCB:
                if (is_trophy_unavailable(self, 0x3C9F) == 0)
                {
                    award_trophy_at(self, 0x3C9F, &actor->position, 0x100, 0x138, 5);
                }

                break;
            }
        }

        if (!self->minor_attack_hit_count && self->symbology_hit_count > 0 && !self->major_attack_hit_count && !self->charge_hit_count &&
            !self->other_attack_hit_count && !self->battle_skill_hit_count && !self->aura_hit_count && !self->item_hit_count)
        {
            if (is_trophy_unavailable(self, 0x3CA0) == 0)
            {
                award_trophy_at(self, 0x3CA0, &actor->position, 0xC0, 0xEA, 5);
            }

            if (self->symbology_hit_count > 0x31)
            {
                switch (self->battle_id)
                {
                case 0xF6:
                    if (is_trophy_unavailable(self, 0x3CA1) == 0)
                    {
                        award_trophy_at(self, 0x3CA1, &actor->position, 0x100, 0x138, 5);
                    }

                    break;
                case 0xFE:
                    if (is_trophy_unavailable(self, 0x3CA2) == 0)
                    {
                        award_trophy_at(self, 0x3CA2, &actor->position, 0x100, 0x138, 5);
                    }

                    break;
                case 0x10A:
                    if (is_trophy_unavailable(self, 0x3CA3) == 0)
                    {
                        award_trophy_at(self, 0x3CA3, &actor->position, 0x100, 0x138, 5);
                    }

                    break;
                }
            }
        }

        if (!self->minor_attack_hit_count && !self->symbology_hit_count && !self->major_attack_hit_count && self->charge_hit_count > 9 &&
            !self->other_attack_hit_count && !self->battle_skill_hit_count && !self->aura_hit_count && !self->item_hit_count)
        {
            if (is_trophy_unavailable(self, 0x3CA4) == 0)
            {
                award_trophy_at(self, 0x3CA4, &actor->position, 0xC0, 0xEA, 5);
            }

            if (self->charge_hit_count > 0x31)
            {
                switch (self->battle_id)
                {
                case 0xF6:
                    if (is_trophy_unavailable(self, 0x3CA5) == 0)
                    {
                        award_trophy_at(self, 0x3CA5, &actor->position, 0x100, 0x138, 5);
                    }

                    break;
                case 0xFE:
                    if (is_trophy_unavailable(self, 0x3CA6) == 0)
                    {
                        award_trophy_at(self, 0x3CA6, &actor->position, 0x100, 0x138, 5);
                    }

                    break;
                case 0x10A:
                    if (is_trophy_unavailable(self, 0x3CA7) == 0)
                    {
                        award_trophy_at(self, 0x3CA7, &actor->position, 0x100, 0x138, 5);
                    }

                    break;
                }
            }
        }

        if (!self->minor_attack_hit_count && !self->symbology_hit_count && !self->major_attack_hit_count && !self->charge_hit_count &&
            !self->other_attack_hit_count && self->battle_skill_hit_count > 0 && !self->aura_hit_count && !self->item_hit_count)
        {
            if (is_trophy_unavailable(self, 0x3CA8) == 0)
            {
                award_trophy_at(self, 0x3CA8, &actor->position, 0xC0, 0xEA, 5);
            }

            if (self->battle_skill_hit_count > 0x31)
            {
                switch (self->battle_id)
                {
                case 0xF6:
                    if (is_trophy_unavailable(self, 0x3CA9) == 0)
                    {
                        award_trophy_at(self, 0x3CA9, &actor->position, 0x100, 0x138, 5);
                    }

                    break;
                case 0xE8:
                    if (is_trophy_unavailable(self, 0x3CAA) == 0)
                    {
                        award_trophy_at(self, 0x3CAA, &actor->position, 0x100, 0x138, 5);
                    }

                    break;
                case 0x109:
                    if (is_trophy_unavailable(self, 0x3CAB) == 0)
                    {
                        award_trophy_at(self, 0x3CAB, &actor->position, 0x100, 0x138, 5);
                    }

                    break;
                }
            }
        }

        if (self->most_standing_members == 1)
        {
            checked_difficulty(self->settings);

            if (is_trophy_unavailable(self, 0x3CAC) == 0)
            {
                award_trophy_in_area(self, 0x3CAC, 0, -0x780, 0x2000, 0x2700, 3);
            }

            switch (self->battle_id)
            {
            case 0xF6:
                if (is_trophy_unavailable(self, 0x3CAD) == 0)
                {
                    award_trophy_in_area(self, 0x3CAD, 0, -0x780, 0x2000, 0x2700, 3);
                }

                break;
            case 0xFE:
                if (is_trophy_unavailable(self, 0x3CAE) == 0)
                {
                    award_trophy_in_area(self, 0x3CAE, 0, -0x780, 0x2000, 0x2700, 3);
                }

                break;
            case 0xE8:
                if (is_trophy_unavailable(self, 0x3CAF) == 0)
                {
                    award_trophy_in_area(self, 0x3CAF, 0, -0x780, 0x2000, 0x2700, 3);
                }

                break;
            case 0x10A:
                if (is_trophy_unavailable(self, 0x3CB0) == 0)
                {
                    award_trophy_in_area(self, 0x3CB0, 0, -0x780, 0x2000, 0x2700, 3);
                }

                break;
            case 0x109:
                if (is_trophy_unavailable(self, 0x3CB1) == 0)
                {
                    award_trophy_in_area(self, 0x3CB1, 0, -0x780, 0x2000, 0x2700, 3);
                }

                break;
            case 0x155:
            case 0x163:
                if (is_trophy_unavailable(self, 0x3CF2) == 0)
                {
                    award_trophy_in_area(self, 0x3CF2, 0x100, 0xC0, 0x200, 0x270, 3);
                }

                break;
            case 0x156:
            case 0x164:
                if (is_trophy_unavailable(self, 0x3CF3) == 0)
                {
                    award_trophy_in_area(self, 0x3CF3, 0x100, 0xC0, 0x200, 0x270, 3);
                }

                break;
            case 0x157:
            case 0x165:
                if (is_trophy_unavailable(self, 0x3CF4) == 0)
                {
                    award_trophy_in_area(self, 0x3CF4, 0x100, 0xC0, 0x200, 0x270, 3);
                }

                break;
            case 0x158:
            case 0x166:
                if (is_trophy_unavailable(self, 0x3CF5) == 0)
                {
                    award_trophy_in_area(self, 0x3CF5, 0x100, 0xC0, 0x200, 0x270, 3);
                }

                break;
            case 0x159:
            case 0x15A:
            case 0x15B:
            case 0x15C:
            case 0x15D:
            case 350:
            case 0x15F:
            case 0x160:
            case 0x161:
            case 0x162:
                if (is_trophy_unavailable(self, 0x3CF6) == 0)
                {
                    award_trophy_in_area(self, 0x3CF6, 0x100, 0xC0, 0x200, 0x270, 3);
                }

                break;
            }

            solo_count = checked_count(record, record->unk28);
            solo_count++;

            if (solo_count > BATTLE_COUNT_LIMIT)
            {
                solo_count = BATTLE_COUNT_LIMIT;
            }

            set_checked_count(record, record->unk28, solo_count);

            if (!is_trophy_unavailable(self, 0x3CD2) && solo_count + 0x22C >= 0x25E)
            {
                award_trophy_in_area(self, 0x3CD2, 0, -0x780, 0x2000, 0x2700, 3);
            }

            if (!is_trophy_unavailable(self, 0x3CD3) && solo_count + 0x22C >= 0x290)
            {
                award_trophy_in_area(self, 0x3CD3, 0, -0x780, 0x2000, 0x2700, 3);
            }

            if (!is_trophy_unavailable(self, 0x3CD4) && solo_count + 0x22C >= 0x420)
            {
                award_trophy_in_area(self, 0x3CD4, 0, -0x780, 0x2000, 0x2700, 3);
            }
        }
        else
        {
            set_checked_count(record, record->unk28, 0);
        }

        if (!self->unk16 && !is_trophy_unavailable(self, 0x3CFE))
        {
            award_trophy_at(self, 0x3CFE, &actor->position, 0x100, 0x138, 5);
        }

        set_checked_count(record, record->unk48, 0);
    }
}

#pragma push
#pragma optimization_level 4
/**
 * @brief Read the definition index from an item record.
 * @param record Item record.
 * @return The definition index.
 */
u16 get_item_definition_index(ItemCreationAllocationRecord* record)
{
    return record->definition_index();
}
#pragma pop

/** Number of an enemy and the number it counts as. */
struct Battle238ED0Entry
{
    u16 unk00;
    u16 unk02;
};

extern Battle238ED0Entry D_3DC8F0[];

struct Battle238ED0Number
{
    u16 unk00;
    u8 unk02[0x2];
};

extern Battle238ED0Number D_3DC8F2[];

/**
 * @brief Read a character's level.
 * @param record Character record.
 * @return Level, or one for a failed checksum.
 */
static inline s32 character_level(const LibCharacterRecord* record)
{
    s32 salt = record->checksum_salt;
    s32 level = record->encoded_level;
    s32 base_level = record->encoded_base_level;

    if (record->level_checksum != (salt ^ (level ^ (base_level + salt))))
    {
        return 1;
    }

    return level ^ 0x7E93;
}

/**
 * @brief Find the highest level among the party members.
 * @return Highest level.
 */
static inline s32 highest_level()
{
    s32 highest;
    s32 i;
    BattleActor* actor;
    BattleCharacterManager* party;

    party = g_battle->app->characters;
    highest = 0;

    for (i = 0; i < 11; i++)
    {
        actor = (party->actors)[i];

        if (actor != 0 && battle_get_side(actor, 0) == 0)
        {
            const LibCharacterRecord* record = actor->record;

            if (highest < character_level(record))
            {
                highest = character_level(record);
            }
        }
    }

    return highest;
}

/**
 * @brief Set one bit of an encoded flag table.
 * @param flags Encoded flags.
 * @param index Flag index.
 */
static inline void set_flag(u8* flags, s32 index)
{
    u8* flag = &flags[index / 8];
    u8 value = *flag ^ 0xD7;
    u8 mask = 1 << (index & 7);
    value |= mask;
    *flag = value ^ 0xD7;
}

/**
 * @brief Count a defeated enemy in the saved record, mark its kind as defeated and award the trophies for it.
 * @param self Trophy conditions.
 * @param enemy Enemy that was defeated.
 */
void count_defeated_enemy(BattleTrophies* self, BattleActor* enemy)
{
    LibSealedRecord* record;
    s32 level;
    s32 flag_count;
    s32 number;
    s32 first_count;
    s32 second_count;
    s32 party_level;

    if (self->is_disabled == 0)
    {
        record = &self->settings->sealed_record;
        s32 count = checked_count(record, record->unk08);
        count++;

        if (count > BATTLE_COUNT_LIMIT)
        {
            count = BATTLE_COUNT_LIMIT;
        }

        set_checked_count(record, record->unk08, count);
        party_level = highest_level();

        if (is_trophy_unavailable(self, 0x3BF8) == 0 && count + 0x49 >= 0x175)
        {
            award_trophy_at(self, 0x3BF8, &enemy->position, 0xC0, 0xEA, 1);
        }

        if (is_trophy_unavailable(self, 0x3BF9) == 0 && count + 0x49 >= 0x23D)
        {
            award_trophy_at(self, 0x3BF9, &enemy->position, 0xC0, 0xEA, 1);
        }

        if (is_trophy_unavailable(self, 0x3BFA) == 0 && count + 0x49 >= 0x431)
        {
            award_trophy_at(self, 0x3BFA, &enemy->position, 0xC0, 0xEA, 1);
        }

        if (is_trophy_unavailable(self, 0x3BFB) == 0 && count + 0x49 >= 0x13D1)
        {
            award_trophy_at(self, 0x3BFB, &enemy->position, 0xC0, 0xEA, 1);
        }

        if (is_trophy_unavailable(self, 0x3BFC) == 0 && count + 0x49 >= 0x2759)
        {
            award_trophy_at(self, 0x3BFC, &enemy->position, 0xC0, 0xEA, 1);
        }

        if (is_trophy_unavailable(self, 0x3BFD) == 0 && count + 0x49 >= 0xC399)
        {
            award_trophy_at(self, 0x3BFD, &enemy->position, 0xC0, 0xEA, 1);
        }

        switch (enemy->record->character_id)
        {
        case 280:
            if (is_trophy_unavailable(self, 0x3CB9) == 0)
            {
                award_trophy_at(self, 0x3CB9, &enemy->position, 0xC0, 0xEA, 1);
            }

            break;
        case 0x241:
            if (is_trophy_unavailable(self, 0x3CBA) == 0)
            {
                award_trophy_at(self, 0x3CBA, &enemy->position, 0xC0, 0xEA, 1);
            }

            break;
        case 0x58:
        case 490:
        case 0x1EB:
        case 0x1EC:
        case 0x1ED:
            if (is_trophy_unavailable(self, 0x3CBC) == 0)
            {
                award_trophy_at(self, 0x3CBC, &enemy->position, 0xC0, 0xEA, 1);
            }

            break;
        case 0x1FB:
            if (is_trophy_unavailable(self, 0x3C2B) == 0 && self->battle_seconds <= 60.0f)
            {
                award_trophy_at(self, 0x3C2B, &enemy->position, 0x100, 0x138, 1);
            }

            if (is_trophy_unavailable(self, 0x3C2C) == 0 && self->hp_damage_taken == 0 && self->mp_damage_taken == 0)
            {
                award_trophy_at(self, 0x3C2C, &enemy->position, 0x100, 0x138, 1);
            }

            break;
        case 0x1FC:
            if (is_trophy_unavailable(self, 0x3C35) == 0 && self->battle_seconds <= 60.0f)
            {
                award_trophy_at(self, 0x3C35, &enemy->position, 0x100, 0x138, 1);
            }

            if (is_trophy_unavailable(self, 0x3C36) == 0 && self->hp_damage_taken == 0 && self->mp_damage_taken == 0)
            {
                award_trophy_at(self, 0x3C36, &enemy->position, 0x100, 0x138, 1);
            }

            break;
        case 0x1FF:
            if (is_trophy_unavailable(self, 0x3C3F) == 0 && self->battle_seconds <= 60.0f)
            {
                award_trophy_at(self, 0x3C3F, &enemy->position, 0x100, 0x138, 1);
            }

            if (is_trophy_unavailable(self, 0x3C40) == 0 && self->hp_damage_taken == 0 && self->mp_damage_taken == 0)
            {
                award_trophy_at(self, 0x3C40, &enemy->position, 0x100, 0x138, 1);
            }

            break;
        }

        level = checked_difficulty(self->settings);

        switch (self->battle_id)
        {
        case 0xBD:
            if (is_trophy_unavailable(self, 0x3C27) == 0 && self->battle_seconds <= 30.0f)
            {
                award_trophy_at(self, 0x3C27, &enemy->position, 0x100, 0x138, 1);
            }

            if (is_trophy_unavailable(self, 0x3C28) == 0 && self->hp_damage_taken == 0 && self->mp_damage_taken == 0)
            {
                award_trophy_at(self, 0x3C28, &enemy->position, 0x100, 0x138, 1);
            }

            break;
        case 190:
            if (is_trophy_unavailable(self, 0x3C29) == 0 && self->battle_seconds <= 60.0f)
            {
                award_trophy_at(self, 0x3C29, &enemy->position, 0x100, 0x138, 1);
            }

            if (is_trophy_unavailable(self, 0x3C2A) == 0 && self->hp_damage_taken == 0 && self->mp_damage_taken == 0)
            {
                award_trophy_at(self, 0x3C2A, &enemy->position, 0x100, 0x138, 1);
            }

            break;
        case 0xC2:
            if (is_trophy_unavailable(self, 0x3C2D) == 0 && self->battle_seconds <= 60.0f)
            {
                award_trophy_at(self, 0x3C2D, &enemy->position, 0x100, 0x138, 1);
            }

            if (is_trophy_unavailable(self, 0x3C2E) == 0 && self->hp_damage_taken == 0 && self->mp_damage_taken == 0)
            {
                award_trophy_at(self, 0x3C2E, &enemy->position, 0x100, 0x138, 1);
            }

            break;
        case 0xC3:
            if (is_trophy_unavailable(self, 0x3C2F) == 0 && self->battle_seconds <= 60.0f)
            {
                award_trophy_at(self, 0x3C2F, &enemy->position, 0x100, 0x138, 1);
            }

            if (is_trophy_unavailable(self, 0x3C30) == 0 && self->hp_damage_taken == 0 && self->mp_damage_taken == 0)
            {
                award_trophy_at(self, 0x3C30, &enemy->position, 0x100, 0x138, 1);
            }

            break;
        case 0xC6:
            if (is_trophy_unavailable(self, 0x3C31) == 0 && self->battle_seconds <= 60.0f)
            {
                award_trophy_at(self, 0x3C31, &enemy->position, 0x100, 0x138, 1);
            }

            if (is_trophy_unavailable(self, 0x3C32) == 0 && self->hp_damage_taken == 0 && self->mp_damage_taken == 0)
            {
                award_trophy_at(self, 0x3C32, &enemy->position, 0x100, 0x138, 1);
            }

            break;
        case 0x100:
            if (is_trophy_unavailable(self, 0x3C33) == 0 && self->battle_seconds <= 60.0f)
            {
                award_trophy_at(self, 0x3C33, &enemy->position, 0x100, 0x138, 1);
            }

            if (is_trophy_unavailable(self, 0x3C34) == 0 && self->hp_damage_taken == 0 && self->mp_damage_taken == 0)
            {
                award_trophy_at(self, 0x3C34, &enemy->position, 0x100, 0x138, 1);
            }

            break;
        case 210:
            if (is_trophy_unavailable(self, 0x3C37) == 0 && self->battle_seconds <= 60.0f)
            {
                award_trophy_at(self, 0x3C37, &enemy->position, 0x180, 0x1D4, 1);
            }

            if (is_trophy_unavailable(self, 0x3C38) == 0 && self->hp_damage_taken == 0 && self->mp_damage_taken == 0)
            {
                award_trophy_at(self, 0x3C38, &enemy->position, 0x180, 0x1D4, 1);
            }

            break;
        case 0xD6:
            if (is_trophy_unavailable(self, 0x3C39) == 0 && self->battle_seconds <= 60.0f)
            {
                award_trophy_at(self, 0x3C39, &enemy->position, 0x100, 0x138, 1);
            }

            if (is_trophy_unavailable(self, 0x3C3A) == 0 && self->hp_damage_taken == 0 && self->mp_damage_taken == 0)
            {
                award_trophy_at(self, 0x3C3A, &enemy->position, 0x100, 0x138, 1);
            }

            break;
        case 0xD7:
            if (is_trophy_unavailable(self, 0x3C3B) == 0 && self->battle_seconds <= 60.0f)
            {
                award_trophy_at(self, 0x3C3B, &enemy->position, 0x100, 0x138, 1);
            }

            if (is_trophy_unavailable(self, 0x3C3C) == 0 && self->hp_damage_taken == 0 && self->mp_damage_taken == 0)
            {
                award_trophy_at(self, 0x3C3C, &enemy->position, 0x100, 0x138, 1);
            }

            break;
        case 0xD8:
        case 0x16C:
            if (is_trophy_unavailable(self, 0x3C3D) == 0 && self->battle_seconds <= 60.0f)
            {
                award_trophy_at(self, 0x3C3D, &enemy->position, 0x200, 0x270, 1);
            }

            if (is_trophy_unavailable(self, 0x3C3E) == 0 && self->hp_damage_taken == 0 && self->mp_damage_taken == 0)
            {
                award_trophy_at(self, 0x3C3E, &enemy->position, 0x200, 0x270, 1);
            }

            break;
        case 0xDA:
            if (is_trophy_unavailable(self, 0x3C41) == 0 && self->battle_seconds <= 60.0f)
            {
                award_trophy_at(self, 0x3C41, &enemy->position, 0x100, 0x138, 1);
            }

            if (is_trophy_unavailable(self, 0x3C42) == 0 && self->hp_damage_taken == 0 && self->mp_damage_taken == 0)
            {
                award_trophy_at(self, 0x3C42, &enemy->position, 0x100, 0x138, 1);
            }

            break;
        case 220:
            if (is_trophy_unavailable(self, 0x3C43) == 0 && self->battle_seconds <= 60.0f)
            {
                award_trophy_at(self, 0x3C43, &enemy->position, 0x100, 0x138, 1);
            }

            if (is_trophy_unavailable(self, 0x3C44) == 0 && self->hp_damage_taken == 0 && self->mp_damage_taken == 0)
            {
                award_trophy_at(self, 0x3C44, &enemy->position, 0x100, 0x138, 1);
            }

            break;
        case 0xEA:
            if (is_trophy_unavailable(self, 0x3C45) == 0 && self->battle_seconds <= 60.0f)
            {
                award_trophy_at(self, 0x3C45, &enemy->position, 0x100, 0x138, 1);
            }

            if (is_trophy_unavailable(self, 0x3C46) == 0 && self->hp_damage_taken == 0 && self->mp_damage_taken == 0)
            {
                award_trophy_at(self, 0x3C46, &enemy->position, 0x100, 0x138, 1);
            }

            break;
        case 0xED:
            if (is_trophy_unavailable(self, 0x3C49) == 0 && self->battle_seconds <= 60.0f)
            {
                award_trophy_at(self, 0x3C49, &enemy->position, 0x100, 0x138, 1);
            }

            if (is_trophy_unavailable(self, 0x3C4A) == 0 && self->hp_damage_taken == 0 && self->mp_damage_taken == 0)
            {
                award_trophy_at(self, 0x3C4A, &enemy->position, 0x100, 0x138, 1);
            }

            break;
        case 0xEE:
            if (is_trophy_unavailable(self, 0x3C4B) == 0 && self->battle_seconds <= 60.0f)
            {
                award_trophy_at(self, 0x3C4B, &enemy->position, 0x100, 0x138, 1);
            }

            if (is_trophy_unavailable(self, 0x3C4C) == 0 && self->hp_damage_taken == 0 && self->mp_damage_taken == 0)
            {
                award_trophy_at(self, 0x3C4C, &enemy->position, 0x100, 0x138, 1);
            }

            break;
        case 0xEF:
            if (is_trophy_unavailable(self, 0x3C4D) == 0 && self->battle_seconds <= 60.0f)
            {
                award_trophy_at(self, 0x3C4D, &enemy->position, 0x100, 0x138, 1);
            }

            if (is_trophy_unavailable(self, 0x3C4E) == 0 && self->hp_damage_taken == 0 && self->mp_damage_taken == 0)
            {
                award_trophy_at(self, 0x3C4E, &enemy->position, 0x100, 0x138, 1);
            }

            break;
        case 240:
            if (is_trophy_unavailable(self, 0x3C4F) == 0 && self->battle_seconds <= 60.0f)
            {
                award_trophy_at(self, 0x3C4F, &enemy->position, 0x100, 0x138, 1);
            }

            if (is_trophy_unavailable(self, 0x3C50) == 0 && self->hp_damage_taken == 0 && self->mp_damage_taken == 0)
            {
                award_trophy_at(self, 0x3C50, &enemy->position, 0x100, 0x138, 1);
            }

            break;
        case 0xF3:
            if (is_trophy_unavailable(self, 0x3C53) == 0 && self->battle_seconds <= 60.0f)
            {
                award_trophy_at(self, 0x3C53, &enemy->position, 0x100, 0x138, 1);
            }

            if (is_trophy_unavailable(self, 0x3C54) == 0 && self->hp_damage_taken == 0 && self->mp_damage_taken == 0)
            {
                award_trophy_at(self, 0x3C54, &enemy->position, 0x100, 0x138, 1);
            }

            break;
        case 0xF6:
            if (is_trophy_unavailable(self, 0x3C57) == 0)
            {
                award_trophy_at(self, 0x3C57, &enemy->position, 0x100, 0x138, 1);
            }

            if (is_trophy_unavailable(self, 0x3C58) == 0 && self->battle_seconds <= 300.0f)
            {
                award_trophy_at(self, 0x3C58, &enemy->position, 0x100, 0x138, 1);
            }

            if (is_trophy_unavailable(self, 0x3C59) == 0 && self->hp_damage_taken == 0 && self->mp_damage_taken == 0)
            {
                award_trophy_at(self, 0x3C59, &enemy->position, 0x100, 0x138, 1);
            }

            if (is_trophy_unavailable(self, 0x3C5A) == 0 && party_level == 1)
            {
                award_trophy_at(self, 0x3C5A, &enemy->position, 0x100, 0x138, 1);
            }

            if (level == 2)
            {
                if (is_trophy_unavailable(self, 0x3C5B) == 0)
                {
                    award_trophy_at(self, 0x3C5B, &enemy->position, 0x100, 0x138, 1);
                }

                if (is_trophy_unavailable(self, 0x3C5D) == 0 && self->battle_seconds <= 480.0f)
                {
                    award_trophy_at(self, 0x3C5D, &enemy->position, 0x100, 0x138, 1);
                }

                if (is_trophy_unavailable(self, 0x3C5C) == 0 && self->hp_damage_taken == 0 && self->mp_damage_taken == 0)
                {
                    award_trophy_at(self, 0x3C5C, &enemy->position, 0x100, 0x138, 1);
                }

                if (is_trophy_unavailable(self, 0x3C5E) == 0 && party_level < 0xB)
                {
                    award_trophy_at(self, 0x3C5E, &enemy->position, 0x100, 0x138, 1);
                }
            }

            if (level == 3)
            {
                if (is_trophy_unavailable(self, 0x3C60) == 0 && self->battle_seconds <= 600.0f)
                {
                    award_trophy_at(self, 0x3C60, &enemy->position, 0x100, 0x138, 1);
                }

                if (is_trophy_unavailable(self, 0x3C5F) == 0 && self->hp_damage_taken == 0 && self->mp_damage_taken == 0)
                {
                    award_trophy_at(self, 0x3C5F, &enemy->position, 0x100, 0x138, 1);
                }

                if (is_trophy_unavailable(self, 0x3C61) == 0 && party_level < 0xB)
                {
                    award_trophy_at(self, 0x3C61, &enemy->position, 0x100, 0x138, 1);
                }
            }

            break;
        case 0xFE:
            if (is_trophy_unavailable(self, 0x3C62) == 0)
            {
                award_trophy_at(self, 0x3C62, &enemy->position, 0x100, 0x138, 1);
            }

            if (is_trophy_unavailable(self, 0x3C64) == 0 && self->battle_seconds <= 300.0f)
            {
                award_trophy_at(self, 0x3C64, &enemy->position, 0x100, 0x138, 1);
            }

            if (is_trophy_unavailable(self, 0x3C63) == 0 && self->hp_damage_taken == 0 && self->mp_damage_taken == 0)
            {
                award_trophy_at(self, 0x3C63, &enemy->position, 0x100, 0x138, 1);
            }

            if (level == 2)
            {
                if (is_trophy_unavailable(self, 0x3C65) == 0)
                {
                    award_trophy_at(self, 0x3C65, &enemy->position, 0x100, 0x138, 1);
                }

                if (is_trophy_unavailable(self, 0x3C67) == 0 && self->battle_seconds <= 480.0f)
                {
                    award_trophy_at(self, 0x3C67, &enemy->position, 0x100, 0x138, 1);
                }

                if (is_trophy_unavailable(self, 0x3C66) == 0 && self->hp_damage_taken == 0 && self->mp_damage_taken == 0)
                {
                    award_trophy_at(self, 0x3C66, &enemy->position, 0x100, 0x138, 1);
                }
            }

            if (level == 3)
            {
                if (is_trophy_unavailable(self, 0x3C68) == 0)
                {
                    award_trophy_at(self, 0x3C68, &enemy->position, 0x100, 0x138, 1);
                }

                if (is_trophy_unavailable(self, 0x3C6A) == 0 && self->battle_seconds <= 600.0f)
                {
                    award_trophy_at(self, 0x3C6A, &enemy->position, 0x100, 0x138, 1);
                }

                if (is_trophy_unavailable(self, 0x3C69) == 0 && self->hp_damage_taken == 0 && self->mp_damage_taken == 0)
                {
                    award_trophy_at(self, 0x3C69, &enemy->position, 0x100, 0x138, 1);
                }
            }

            break;
        case 0xE8:
            first_count = checked_count(record, record->unk54);

            set_checked_count(record, record->unk54, first_count + 1);

            if (is_trophy_unavailable(self, 0x3CEB) == 0 && first_count + 0x220 >= 0x224)
            {
                award_trophy_at(self, 0x3CEB, &enemy->position, 0x100, 0x138, 1);
            }

            if (is_trophy_unavailable(self, 0x3C6B) == 0)
            {
                award_trophy_at(self, 0x3C6B, &enemy->position, 0x100, 0x138, 1);
            }

            if (is_trophy_unavailable(self, 0x3C6D) == 0 && self->battle_seconds <= 600.0f)
            {
                award_trophy_at(self, 0x3C6D, &enemy->position, 0x100, 0x138, 1);
            }

            if (is_trophy_unavailable(self, 0x3C6C) == 0 && self->hp_damage_taken == 0 && self->mp_damage_taken == 0)
            {
                award_trophy_at(self, 0x3C6C, &enemy->position, 0x100, 0x138, 1);
            }

            if (level == 2)
            {
                if (is_trophy_unavailable(self, 0x3C6E) == 0)
                {
                    award_trophy_at(self, 0x3C6E, &enemy->position, 0x100, 0x138, 1);
                }

                if (is_trophy_unavailable(self, 0x3C70) == 0 && self->battle_seconds <= 900.0f)
                {
                    award_trophy_at(self, 0x3C70, &enemy->position, 0x100, 0x138, 1);
                }

                if (is_trophy_unavailable(self, 0x3C6F) == 0 && self->hp_damage_taken == 0 && self->mp_damage_taken == 0)
                {
                    award_trophy_at(self, 0x3C6F, &enemy->position, 0x100, 0x138, 1);
                }
            }

            if (level == 3)
            {
                if (is_trophy_unavailable(self, 0x3C71) == 0)
                {
                    award_trophy_at(self, 0x3C71, &enemy->position, 0x100, 0x138, 1);
                }

                if (is_trophy_unavailable(self, 0x3C73) == 0 && self->battle_seconds <= 1200.0f)
                {
                    award_trophy_at(self, 0x3C73, &enemy->position, 0x100, 0x138, 1);
                }

                if (is_trophy_unavailable(self, 0x3C72) == 0 && self->hp_damage_taken == 0 && self->mp_damage_taken == 0)
                {
                    award_trophy_at(self, 0x3C72, &enemy->position, 0x100, 0x138, 1);
                }
            }

            break;
        case 0x10A:
            if (is_trophy_unavailable(self, 0x3C74) == 0)
            {
                award_trophy_at(self, 0x3C74, &enemy->position, 0x100, 0x138, 1);
            }

            if (is_trophy_unavailable(self, 0x3C76) == 0 && self->battle_seconds <= 600.0f)
            {
                award_trophy_at(self, 0x3C76, &enemy->position, 0x100, 0x138, 1);
            }

            if (is_trophy_unavailable(self, 0x3C75) == 0 && self->hp_damage_taken == 0 && self->mp_damage_taken == 0)
            {
                award_trophy_at(self, 0x3C75, &enemy->position, 0x100, 0x138, 1);
            }

            if (level == 2)
            {
                if (is_trophy_unavailable(self, 0x3C77) == 0)
                {
                    award_trophy_at(self, 0x3C77, &enemy->position, 0x100, 0x138, 1);
                }

                if (is_trophy_unavailable(self, 0x3C79) == 0 && self->battle_seconds <= 900.0f)
                {
                    award_trophy_at(self, 0x3C79, &enemy->position, 0x100, 0x138, 1);
                }

                if (is_trophy_unavailable(self, 0x3C78) == 0 && self->hp_damage_taken == 0 && self->mp_damage_taken == 0)
                {
                    award_trophy_at(self, 0x3C78, &enemy->position, 0x100, 0x138, 1);
                }
            }

            if (level == 3)
            {
                if (is_trophy_unavailable(self, 0x3C7A) == 0)
                {
                    award_trophy_at(self, 0x3C7A, &enemy->position, 0x100, 0x138, 1);
                }

                if (is_trophy_unavailable(self, 0x3C7C) == 0 && self->battle_seconds <= 1200.0f)
                {
                    award_trophy_at(self, 0x3C7C, &enemy->position, 0x100, 0x138, 1);
                }

                if (is_trophy_unavailable(self, 0x3C7B) == 0 && self->hp_damage_taken == 0 && self->mp_damage_taken == 0)
                {
                    award_trophy_at(self, 0x3C7B, &enemy->position, 0x100, 0x138, 1);
                }
            }

            break;
        case 0x109:
            second_count = checked_count(record, record->unk58);

            set_checked_count(record, record->unk58, second_count + 1);

            if (is_trophy_unavailable(self, 0x3CEC) == 0 && second_count + 0x1990 >= 0x1994)
            {
                award_trophy_at(self, 0x3CEC, &enemy->position, 0x100, 0x138, 1);
            }

            if (is_trophy_unavailable(self, 0x3C7D) == 0)
            {
                award_trophy_at(self, 0x3C7D, &enemy->position, 0x100, 0x138, 1);
            }

            if (is_trophy_unavailable(self, 0x3C7F) == 0 && self->battle_seconds <= 900.0f)
            {
                award_trophy_at(self, 0x3C7F, &enemy->position, 0x100, 0x138, 1);
            }

            if (is_trophy_unavailable(self, 0x3C7E) == 0 && self->hp_damage_taken == 0 && self->mp_damage_taken == 0)
            {
                award_trophy_at(self, 0x3C7E, &enemy->position, 0x100, 0x138, 1);
            }

            if (level == 2)
            {
                if (is_trophy_unavailable(self, 0x3C80) == 0)
                {
                    award_trophy_at(self, 0x3C80, &enemy->position, 0x100, 0x138, 1);
                }

                if (is_trophy_unavailable(self, 0x3C82) == 0 && self->battle_seconds <= 1200.0f)
                {
                    award_trophy_at(self, 0x3C82, &enemy->position, 0x100, 0x138, 1);
                }

                if (is_trophy_unavailable(self, 0x3C81) == 0 && self->hp_damage_taken == 0 && self->mp_damage_taken == 0)
                {
                    award_trophy_at(self, 0x3C81, &enemy->position, 0x100, 0x138, 1);
                }
            }

            if (level == 3)
            {
                if (is_trophy_unavailable(self, 0x3C83) == 0)
                {
                    award_trophy_at(self, 0x3C83, &enemy->position, 0x100, 0x138, 1);
                }

                if (is_trophy_unavailable(self, 0x3C85) == 0 && self->battle_seconds <= 3600.0f)
                {
                    award_trophy_at(self, 0x3C85, &enemy->position, 0x100, 0x138, 1);
                }

                if (is_trophy_unavailable(self, 0x3C84) == 0 && self->hp_damage_taken == 0 && self->mp_damage_taken == 0)
                {
                    award_trophy_at(self, 0x3C84, &enemy->position, 0x100, 0x138, 1);
                }
            }

            break;
        case 0xFC:
            if (is_trophy_unavailable(self, 0x3C88) == 0)
            {
                award_trophy_at(self, 0x3C88, &enemy->position, 0x100, 0x138, 1);
            }

            break;
        }

        number = enemy->record->character_id;

        if (number > 0x260)
        {
            u32 index = 0;
            Battle238ED0Entry* entry = D_3DC8F0;

            do
            {
                if (number == entry->unk00)
                {
                    number = D_3DC8F2[index].unk00;
                    break;
                }

                index++;
                entry++;
            } while (index < 0x18);
        }

        if (number > 0 && number <= 0x260)
        {
            if (record->checksum == lib_compute_checksum(record->key * LIB_RECORD_CHECKSUM_KEY_FACTOR, record, (u8*)&record->checksum - (u8*)record))
            {
                set_flag(record->encoded_tail, number - 1);
                record->key = resident_next_random_word();
                record->checksum = record_checksum(record);
            }

            if (record->checksum != lib_compute_checksum(record->key * LIB_RECORD_CHECKSUM_KEY_FACTOR, record, (u32)&record->checksum - (u32)record))
            {
                flag_count = 0;
            }
            else
            {
                flag_count = 0;

                for (s32 i = 0; i < 0x4C; i++)
                {
                    u8 flags = record->encoded_tail[i] ^ 0xD7;

                    for (s32 j = 0; j < 8; j++)
                    {
                        if (flags & 1)
                        {
                            flag_count++;
                        }

                        flags >>= 1;
                    }
                }
            }

            if (is_trophy_unavailable(self, 0x3BE9) == 0 && flag_count + 0x1920 >= 0x1984)
            {
                award_trophy_at(self, 0x3BE9, &enemy->position, 0x100, 0x138, 1);
            }

            if (is_trophy_unavailable(self, 0x3BEA) == 0 && flag_count + 0x1920 >= 0x19E8)
            {
                award_trophy_at(self, 0x3BEA, &enemy->position, 0x100, 0x138, 1);
            }

            if (is_trophy_unavailable(self, 0x3BEB) == 0 && flag_count + 0x1920 >= 0x1A4C)
            {
                award_trophy_at(self, 0x3BEB, &enemy->position, 0x100, 0x138, 1);
            }

            if (is_trophy_unavailable(self, 0x3BEC) == 0 && flag_count + 0x1920 >= 0x1AB0)
            {
                award_trophy_at(self, 0x3BEC, &enemy->position, 0x100, 0x138, 1);
            }

            if (is_trophy_unavailable(self, 0x3BED) == 0 && flag_count + 0x1920 >= 0x1AC4)
            {
                award_trophy_at(self, 0x3BED, &enemy->position, 0x100, 0x138, 1);
            }
        }

        if (self->frames_since_defeat == 0)
        {
            self->consecutive_defeats++;

            switch (self->consecutive_defeats + 0x46C)
            {
            case 0x46D:
                if (is_trophy_unavailable(self, 0x3BDE) == 0)
                {
                    award_trophy_at(self, 0x3BDE, &enemy->position, 0x100, 0x138, 1);
                }

                break;
            case 0x46E:
                if (is_trophy_unavailable(self, 0x3BDF) == 0)
                {
                    award_trophy_at(self, 0x3BDF, &enemy->position, 0x100, 0x138, 1);
                }

                break;
            case 0x46F:
                if (is_trophy_unavailable(self, 0x3BE0) == 0)
                {
                    award_trophy_at(self, 0x3BE0, &enemy->position, 0x100, 0x138, 1);
                }

                break;
            }
        }
        else
        {
            self->consecutive_defeats = 0;
        }

        self->frames_since_defeat = 0;
    }
}

/**
 * @brief Award the trophies for 10 to 300 consecutive blows.
 * @param self Trophy conditions.
 * @param hit_count Length of the combo.
 * @param target Unused.
 */
void check_hit_trophies(BattleTrophies* self, s32 hit_count, BattleActor* target)
{
    s32 is_disabled = self->is_disabled;

    if (is_disabled == 0)
    {
        if (hit_count + 0x24 >= 0x2E)
        {
            s32 total = hit_count + 0x5B;

            if (!IS_TROPHY_DONE(self, 0x3BE1) && total >= 0x65)
            {
                award_trophy_in_area(self, 0x3BE1, 0x1880, 0xC58, 0x600, 0x750, 0xF);
            }

            if (!IS_TROPHY_DONE(self, 0x3BE2) && total >= 0x79)
            {
                award_trophy_in_area(self, 0x3BE2, 0x1880, 0xC58, 0x600, 0x750, 0xF);
            }

            if (!IS_TROPHY_DONE(self, 0x3BE3) && total >= 0x8D)
            {
                award_trophy_in_area(self, 0x3BE3, 0x1880, 0xC58, 0x600, 0x750, 0xF);
            }

            if (!IS_TROPHY_DONE(self, 0x3BE4) && total >= 0xBF)
            {
                award_trophy_in_area(self, 0x3BE4, 0x1780, 0xB20, 0x800, 0x9C0, 0xF);
            }

            if (!IS_TROPHY_DONE(self, 0x3BE5) && total >= 0xF1)
            {
                award_trophy_in_area(self, 0x3BE5, 0x1780, 0xB20, 0x800, 0x9C0, 0xF);
            }

            if (!IS_TROPHY_DONE(self, 0x3BE6) && total >= 0x123)
            {
                award_trophy_in_area(self, 0x3BE6, 0x1780, 0xB20, 0x800, 0x9C0, 0xF);
            }

            if (!IS_TROPHY_DONE(self, 0x3BE7) && total >= 0x155)
            {
                award_trophy_in_area(self, 0x3BE7, 0x1780, 0xB20, 0x800, 0x9C0, 0xF);
            }

            if (!IS_TROPHY_DONE(self, 0x3BE8) && total >= 0x187)
            {
                award_trophy_in_area(self, 0x3BE8, 0x1780, 0xB20, 0x800, 0x9C0, 0xF);
            }
        }
    }
}

u16 func_00457470(u16 value0, const void* object1, s32 value2);

/**
 * @brief Start the trophies of a battle: count the encounter in the saved record and award the trophies for encounters and for chained battles. Tutorials and
 * versus battles turn trophies off.
 * @param self Trophy conditions.
 * @param battle_id Number of the battle.
 * @param formation_kind Kind of formation.
 * @param chain_count Number of battles in the chain.
 */
void start_battle_trophies(BattleTrophies* self, s32 battle_id, s32 formation_kind, s32 chain_count)
{
    s32 count;

    if (self->is_disabled != 0)
    {
        return;
    }

    if (g_battle != 0 && (g_battle->status->tutorial_id > 0 || g_battle->unk2c_bits.is_versus != 0))
    {
        self->is_disabled = 1;
        return;
    }

    LibSealedRecord* record = &self->settings->sealed_record;
    self->battle_id = battle_id;
    self->unke0 = formation_kind;
    count = checked_count(record, record->encoded_encounters);
    count++;

    if (count > BATTLE_COUNT_LIMIT)
    {
        count = BATTLE_COUNT_LIMIT;
    }

    set_checked_count(record, record->encoded_encounters, count);

    if (!IS_TROPHY_DONE(self, 0x3BD9) && count + 0x25 >= 0x89)
    {
        award_trophy_in_area(self, 0x3BD9, 0x800, 0x240, 0x1000, 0x1380, 0x10);
    }

    if (!IS_TROPHY_DONE(self, 0x3BDA) && count + 0x25 >= 0x40D)
    {
        award_trophy_in_area(self, 0x3BDA, 0x800, 0x240, 0x1000, 0x1380, 0x10);
    }

    if (!IS_TROPHY_DONE(self, 0x3BDB) && count + 0x25 >= 0x13AD)
    {
        award_trophy_in_area(self, 0x3BDB, 0x800, 0x240, 0x1000, 0x1380, 0x10);
    }

    if (!IS_TROPHY_DONE(self, 0x3BDC) && count + 0x25 >= 0x2735)
    {
        award_trophy_in_area(self, 0x3BDC, 0x800, 0x240, 0x1000, 0x1380, 0x10);
    }

    if (!IS_TROPHY_DONE(self, 0x3BDD) && count + 0x25 >= 0xC375)
    {
        award_trophy_in_area(self, 0x3BDD, 0x800, 0x240, 0x1000, 0x1380, 0x10);
    }

    s32 total = chain_count + 0x79;

    if (!IS_TROPHY_DONE(self, 0x3BEE) && total >= 0x7C)
    {
        award_trophy_in_area(self, 0x3BEE, 0x1C00, 0x520, 0x800, 0x9C0, 70);
    }

    if (!IS_TROPHY_DONE(self, 0x3BEF) && total >= 0x83)
    {
        award_trophy_in_area(self, 0x3BEF, 0x1C00, 0x520, 0x800, 0x9C0, 70);
    }

    if (!IS_TROPHY_DONE(self, 0x3BF0) && total >= 0x97)
    {
        award_trophy_in_area(self, 0x3BF0, 0x1C00, 0x520, 0x800, 0x9C0, 70);
    }

    if (!IS_TROPHY_DONE(self, 0x3BF1) && total >= 0xB5)
    {
        award_trophy_in_area(self, 0x3BF1, 0x1C00, 0x520, 0x800, 0x9C0, 70);
    }

    if (!IS_TROPHY_DONE(self, 0x3BF2) && total >= 0xDD)
    {
        award_trophy_in_area(self, 0x3BF2, 0x1B80, 0x488, 0x900, 0xAF0, 70);
    }

    if (!IS_TROPHY_DONE(self, 0x3BF3) && total >= 0x173)
    {
        award_trophy_in_area(self, 0x3BF3, 0x1B80, 0x488, 0x900, 0xAF0, 70);
    }

    if (!IS_TROPHY_DONE(self, 0x3BF4) && total >= 0x26D)
    {
        award_trophy_in_area(self, 0x3BF4, 0x1B80, 0x488, 0x900, 0xAF0, 70);
    }

    if ((battle_id == 0x75 || battle_id == 0x76 || battle_id == 0xFD) && !IS_TROPHY_DONE(self, 0x3CBB))
    {
        award_trophy_in_area(self, 0x3CBB, 0, -0x780, 0x2000, 0x2700, 30);
    }
}
