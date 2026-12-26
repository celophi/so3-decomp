#include "overlays/3253-00/interface/battle_trophies.h"
#include "overlays/3253-00/characters/character_element3.h"
#include "overlays/3253-00/characters/character_element.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_player_actor.h"

class BattleActor;

class BattlePlayerActor;

class Battle230880Object2;
struct Battle230880Object5;

extern ItemCreationAllocationRecord* D_1B6578;

s32 func_0046B6D0(void* object0, s32 value1);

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

extern Battle230880Object6 D_3DD000[];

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
    s16 experience = 0x100;
    u16 money = 0;
    ((Battle230880Object*)g_battle)->unk68->party_effects = 0;
    s32 i;
    Battle230880Object5* party = (Battle230880Object5*)((Battle230880Object*)g_battle)->unk18->characters;

    for (i = 0; i < 0xB; i++)
    {
        Battle230880Object2* member = party->unk78[i];

        if (member == 0 || ((BattleActor*)member)->is_enemy == 1)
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

            Battle230880Item* item = item_record(((Battle230880Item*)D_1B6578), item_id);

            if (item == 0)
            {
                remove_item(equipment, slot);
                continue;
            }

            for (s32 j = 0; j < 8; j++)
            {
                u16 factor = func_00430340(item, j);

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
                    experience += 0x19;
                    break;
                case 0x68:
                    experience += 0x33;
                    break;
                case 0x69:
                    experience += 0x4C;
                    break;
                case 0x13F:
                    experience -= 0x80;
                    break;
                case 0x140:
                    experience -= 0xE6;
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

            if (experience > 0x200)
            {
                experience = 0x200;
            }
            else if (experience < 0x19)
            {
                experience = 0x19;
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

    {
        void* trophies = ((Battle230880Object*)g_battle)->unk04 + 0xA4;
        s32 flags = ((Battle230880Object*)g_battle)->unk68->party_effects;

        for (u32 i = 0; i < 6; i++)
        {
            if (func_0046B6D0(trophies, D_3DD000[i].unk00) != 0)
            {
                flags |= D_3DD000[i].unk04;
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
    u8 unk00[0x586];
    s8 unk57d;
    s8 unk57e;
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
    u8 unk674[0x508];
    LibCharacterRecord* unkb84;
    u8 unkb88[0x172];
    s8 unkced;
    s8 unkcee;
    u8 unkcef[0x6C];
    LibCharacterEquipment* unkd58;
    u8 unkd5c[0x9C];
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

        Battle230EA0Item* item = item_record(((Battle230EA0Item*)D_1B6578), item_id);

        if (item == 0)
        {
            set_equipment_item_id(equipment, slot, 0);
            continue;
        }

        for (s32 i = 0; i < 8; i++)
        {
            u16 factor = func_00430340(item, i);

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
                self->unkced--;
                break;
            case 0x54:
            case 0x239:
            case 0x23A:
                self->unkced -= 2;
                break;
            case 0x55:
            case 0x23B:
            case 0x23C:
                self->unkced -= 3;
                break;
            case 0x56:
                self->unkced -= 4;
                break;
            case 0x57:
            case 0x23D:
            case 0x23E:
                self->unkcee--;
                break;
            case 0x58:
            case 0x23F:
            case 0x240:
                self->unkcee -= 2;
                break;
            case 0x59:
            case 0x241:
            case 0x242:
                self->unkcee -= 3;
                break;
            case 0x5A:
                self->unkcee -= 4;
                break;
            case 0x192:
                self->unkced += 3;
                self->unkcee += 3;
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
                self->unk59e += 0x100;
                break;
            case 0x6B:
                self->unk59c *= 3;
                self->unk59e += 0x200;
                break;
            case 0x6C:
                self->unk59c *= 4;
                self->unk59e += 0x300;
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

        if (self->unkced > 6)
        {
            self->unkced = 6;
        }
        else if (self->unkced < -4)
        {
            self->unkced = -4;
        }

        if (self->unkcee > 6)
        {
            self->unkcee = 6;
        }
        else if (self->unkcee < -4)
        {
            self->unkcee = -4;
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
    func_003F9EF0(record, equipment, 0, -1);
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

    ItemCreationAllocationRecord* weapon = item_record(D_1B6578, equipment_item_id(this->equipment, 0));

    if (weapon != 0)
    {
        weapon_variant = definition_at(D_1B6570, item_definition_index(weapon))->weapon_variant;
        return;
    }

    weapon_variant = 0;
}

/**
 * @brief Award the trophies that are still open, up to the limit of one battle.
 * @param self Trophy conditions.
 */
void award_open_trophies(BattleTrophies* self)
{
    s32 awarded = 0;

    for (s32 i = 0; i < 300 && awarded < BATTLE_TROPHY_LIMIT; i++)
    {
        if (!is_trophy_done(self, (u32)i / 8, (u32)i % 8))
        {
            award_trophy_in_area(self, i + 0x3BD9, 0, -0x780, 0x2000, 0x2700, 1);
            awarded++;
        }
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
        if (!IS_TROPHY_DONE(self, 0x3CFB))
        {
            award_trophy_at(self, 0x3CFB, position, 0x180, 0x1D4, 2);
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
        if (!IS_TROPHY_DONE(self, 0x3CBB))
        {
            award_trophy_at(self, 0x3CBB, position, 0xC0, 0xEA, 2);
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

        if (!IS_TROPHY_DONE(self, 0x3CCE) && count + 0x147 >= 0x151)
        {
            award_trophy_at(self, 0x3CCE, position, 0xC0, 0xEA, 2);
        }

        if (!IS_TROPHY_DONE(self, 0x3CCF) && count + 0x147 >= 0x179)
        {
            award_trophy_at(self, 0x3CCF, position, 0xC0, 0xEA, 2);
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
        if (!IS_TROPHY_DONE(self, 0x3C91))
        {
            award_trophy_at(self, 0x3C91, &actor->position, 0x100, 0x138, 10);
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
            if (!IS_TROPHY_DONE(self, 0x3C90))
            {
                award_trophy_at(self, 0x3C90, &actor->position, 0x100, 0x138, 0xF);
            }
        }

        if (is_guarded != 0)
        {
            self->consecutive_guards++;
            s32 shifted_count = self->consecutive_guards + 0x70;

            if (!IS_TROPHY_DONE(self, 0x3CD6) && shifted_count >= 0x7A)
            {
                award_trophy_at(self, 0x3CD6, &actor->position, 0x100, 0x138, 0xF);
            }

            if (!IS_TROPHY_DONE(self, 0x3CD7) && shifted_count >= 0x8E)
            {
                award_trophy_at(self, 0x3CD7, &actor->position, 0x100, 0x138, 0xF);
            }

            if (!IS_TROPHY_DONE(self, 0x3CD8) && shifted_count >= 0xA2)
            {
                award_trophy_at(self, 0x3CD8, &actor->position, 0x100, 0x138, 0xF);
            }

            if (!IS_TROPHY_DONE(self, 0x3CD9) && shifted_count >= 0xD4)
            {
                award_trophy_at(self, 0x3CD9, &actor->position, 0x100, 0x138, 0xF);
            }

            if (!IS_TROPHY_DONE(self, 0x3CDA) && shifted_count >= 0x138)
            {
                award_trophy_at(self, 0x3CDA, &actor->position, 0x100, 0x138, 0xF);
            }

            if (!IS_TROPHY_DONE(self, 0x3CDB) && shifted_count >= 0x264)
            {
                award_trophy_at(self, 0x3CDB, &actor->position, 0x100, 0x138, 0xF);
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
            if (!IS_TROPHY_DONE(self, 0x3C8F) && item_count > 0)
            {
                award_trophy_in_area(self, 0x3C8F, 0, -0x780, 0x2000, 0x2700, 30);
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

            if (!IS_TROPHY_DONE(self, 0x3CDF) && count + 0x637 >= 0x641)
            {
                award_trophy_in_area(self, 0x3CDF, 0, -0x780, 0x2000, 0x2700, 30);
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
 * @brief Count a taunt of the player, and award the trophies for taunting ten times against certain bosses.
 * @param self Trophies of the battle.
 * @param actor Actor that taunted.
 */
void count_taunt(BattleTrophies* self, BattleActor* actor)
{
    if (self->is_disabled == 0)
    {
        self->taunt_count++;
        s32 shifted_count = self->taunt_count + 0x277;

        switch (self->battle_id)
        {
        case 0xE8:
            if (shifted_count >= 0x281 && !IS_TROPHY_DONE(self, 0x3C8C))
            {
                award_trophy_at(self, 0x3C8C, &actor->position, 0x1C0, 0x222, 2);
            }

            break;
        case 0xFC:
            if (shifted_count >= 0x281 && !IS_TROPHY_DONE(self, 0x3C97))
            {
                award_trophy_at(self, 0x3C97, &actor->position, 0x1C0, 0x222, 2);
            }

            if (shifted_count >= 0x295 && !IS_TROPHY_DONE(self, 0x3C98))
            {
                award_trophy_at(self, 0x3C98, &actor->position, 0x1C0, 0x222, 2);
            }

            break;
        case 0xFE:
            if (shifted_count >= 0x281 && !IS_TROPHY_DONE(self, 0x3C8B))
            {
                award_trophy_at(self, 0x3C8B, &actor->position, 0x1C0, 0x222, 2);
            }

            break;
        }
    }
}

/**
 * @brief Count an attack that missed, and award the trophy for ten of them in one of the battles.
 * @param self Trophy conditions.
 * @param attacker Actor that missed.
 */
void func_00234420(BattleTrophies* self, s32 attacker)
{
    if (self->is_disabled == 0)
    {
        self->unkbc++;
        s32 shifted_count = self->unkbc + 0x45;

        if (self->battle_id == 0xBD && shifted_count >= 0x4F && !IS_TROPHY_DONE(self, 0x3C27))
        {
            award_trophy_at(self, 0x3C27, &((BattleActor*)attacker)->position, 0xC0, 0xEA, 1);
        }
    }
}

/**
 * @brief Add the damage of a hit to the totals of the player's actors, and count hits in a row that do no damage.
 * @param self Trophy conditions.
 * @param actor Actor.
 * @param hp_damage HP damage.
 * @param mp_damage MP damage.
 * TODO: My guess is that the actor is always the one that was hit; one caller passes a party member that hits another.
 */
void count_damage_taken(BattleTrophies* self, BattleActor* actor, s32 hp_damage, s32 mp_damage)
{
    self->idle_seconds = 0;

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

        if (!IS_TROPHY_DONE(self, 0x3CE4) && state >= 0x3CD)
        {
            award_trophy_in_area(self, 0x3CE4, 0, -0x780, 0x2000, 0x2700, 1);
        }

        if (!IS_TROPHY_DONE(self, 0x3CE5) && state >= 0x3E1)
        {
            award_trophy_in_area(self, 0x3CE5, 0, -0x780, 0x2000, 0x2700, 1);
        }
    }
    else
    {
        self->blocked_hits_in_row = 0;
    }
}

/**
 * @brief Report whether the player controls an actor.
 * @param actor Actor.
 * @return Whether the player controls it.
 */
u8 is_actor_player_controlled(const BattlePlayerActor* actor)
{
    return actor->player_controlled;
}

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
 */
// TODO: My guess for is_unhurt comes from the trophy Defeat Enemy with a Single Blow, which needs it.
void check_damage_trophies(BattleTrophies* self, s32 hp_damage, s32 mp_damage, s32 attack_kind, u32 attack_number, BattleActor* attacker, BattleActor* target,
                           FieldVec4A* position, u8 is_unhurt)
{
    if (self->is_disabled != 0)
    {
        return;
    }

    if (hp_damage < BATTLE_COUNT_LIMIT - 1 && mp_damage < BATTLE_COUNT_LIMIT - 1)
    {
        s32 hp = hp_damage + 0x529;
        s32 mp = mp_damage + 0x18B7;

        if (hp > 0x910 || mp >= 0x1C9F)
        {
            if (!IS_TROPHY_DONE(self, 0x3C1F))
            {
                award_trophy_at(self, 0x3C1F, position, 0x90, 0xAF, 1);
            }
        }

        if (hp > 0x18B0 || mp >= 0x2C3F)
        {
            if (!IS_TROPHY_DONE(self, 0x3C20))
            {
                award_trophy_at(self, 0x3C20, position, 0x90, 0xAF, 1);
            }
        }

        if (hp > 0x2C38 || mp >= 0x3FC7)
        {
            if (!IS_TROPHY_DONE(self, 0x3C21))
            {
                award_trophy_at(self, 0x3C21, position, 0x90, 0xAF, 1);
            }
        }

        if (hp >= 0xC879 || mp >= 0xDC07)
        {
            if (!IS_TROPHY_DONE(self, 0x3C22))
            {
                award_trophy_at(self, 0x3C22, position, 0x90, 0xAF, 1);
            }
        }

        if (hp >= 0x18BC8 || mp >= 0x19F56)
        {
            if (!IS_TROPHY_DONE(self, 0x3C23))
            {
                award_trophy_at(self, 0x3C23, position, 0x90, 0xAF, 1);
            }
        }

        if (hp == 0x598 || mp == 0x1926)
        {
            if (!IS_TROPHY_DONE(self, 0x3CC0))
            {
                award_trophy_at(self, 0x3CC0, position, 0x90, 0xAF, 1);
            }
        }

        if (hp == 0x607 || mp == 0x1995)
        {
            if (!IS_TROPHY_DONE(self, 0x3CC1))
            {
                award_trophy_at(self, 0x3CC1, position, 0x90, 0xAF, 1);
            }
        }

        if (hp == 0x676 || mp >= 0x1A04)
        {
            if (!IS_TROPHY_DONE(self, 0x3CC2))
            {
                award_trophy_at(self, 0x3CC2, position, 0x90, 0xAF, 1);
            }
        }

        if (hp == 0x754 || mp == 0x1AE2)
        {
            if (!IS_TROPHY_DONE(self, 0x3CC3))
            {
                award_trophy_at(self, 0x3CC3, position, 0x90, 0xAF, 1);
            }
        }

        if (hp == 0x832 || mp == 0x1BC0)
        {
            if (!IS_TROPHY_DONE(self, 0x3CC4))
            {
                award_trophy_at(self, 0x3CC4, position, 0x90, 0xAF, 1);
            }
        }

        if (hp == 0x1ADC || mp == 0x2E6A)
        {
            if (!IS_TROPHY_DONE(self, 0x3CC5))
            {
                award_trophy_at(self, 0x3CC5, position, 0x90, 0xAF, 1);
            }
        }

        if (hp == 0x238A || mp == 0x3718)
        {
            if (!IS_TROPHY_DONE(self, 0x3CC6))
            {
                award_trophy_at(self, 0x3CC6, position, 0x90, 0xAF, 1);
            }
        }

        if (hp == 0x134FA || mp == 0x14888)
        {
            if (!IS_TROPHY_DONE(self, 0x3CC7))
            {
                award_trophy_at(self, 0x3CC7, position, 0x90, 0xAF, 1);
            }
        }

        if (self->battle_id == 0xFC && (hp > 0x2C38 || mp >= 0x3FC7))
        {
            if (!IS_TROPHY_DONE(self, 0x3C95))
            {
                award_trophy_at(self, 0x3C95, position, 0xC0, 0xEA, 1);
            }
        }

        if (self->battle_id == 0xFC && (hp >= 0xC879 || mp >= 0xDC07))
        {
            if (!IS_TROPHY_DONE(self, 0x3C96))
            {
                award_trophy_at(self, 0x3C96, position, 0xC0, 0xEA, 1);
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

    if (is_unhurt != 0)
    {
        s32 count = checked_count(record, record->unk44);
        count++;

        if (count > BATTLE_COUNT_LIMIT)
        {
            count = BATTLE_COUNT_LIMIT;
        }

        set_checked_count(record, record->unk44, count);

        if (!IS_TROPHY_DONE(self, 0x3CE0) && count + 0x7A9 >= 0x7B3)
        {
            award_trophy_at(self, 0x3CE0, &target->position, 320, 390, 2);
        }

        if (!IS_TROPHY_DONE(self, 0x3CE1) && count + 0x7A9 >= 0x7C7)
        {
            award_trophy_at(self, 0x3CE1, &target->position, 320, 390, 2);
        }

        if (!IS_TROPHY_DONE(self, 0x3CE2) && count + 0x7A9 >= 0x7DB)
        {
            award_trophy_at(self, 0x3CE2, &target->position, 320, 390, 2);
        }
    }
    else
    {
        set_checked_count(record, record->unk44, 0);
    }
}

/**
 * @brief Report whether the player controlled an actor before.
 * @param actor Actor.
 * @return Whether the player controlled it.
 */
u8 was_actor_player_controlled(const BattlePlayerActor* actor)
{
    return actor->was_controlled;
}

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

        if (!IS_TROPHY_DONE(self, 0x3C1A) && count + 0x7CA8 >= 0x7CB2)
        {
            award_trophy_at(self, 0x3C1A, &actor->position, 0xC0, 0xEA, 5);
        }

        if (!IS_TROPHY_DONE(self, 0x3C1B) && count + 0x7CA8 >= 0x7CDA)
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

        if (!IS_TROPHY_DONE(self, 0x3C15) && count + 0x3021 >= 0x302B)
        {
            award_trophy_at(self, 0x3C15, &actor->position, 0x100, 0x138, 10);
        }

        if (!IS_TROPHY_DONE(self, 0x3C16) && count + 0x3021 >= 0x3053)
        {
            award_trophy_at(self, 0x3C16, &actor->position, 0x100, 0x138, 10);
        }

        if (!IS_TROPHY_DONE(self, 0x3C17) && count + 0x3021 >= 0x3085)
        {
            award_trophy_at(self, 0x3C17, &actor->position, 0x100, 0x138, 10);
        }

        if (!IS_TROPHY_DONE(self, 0x3C18) && count + 0x3021 >= 0x3215)
        {
            award_trophy_at(self, 0x3C18, &actor->position, 0x100, 0x138, 10);
        }

        if (!IS_TROPHY_DONE(self, 0x3C19) && count + 0x3021 >= 0x3409)
        {
            award_trophy_at(self, 0x3C19, &actor->position, 0x100, 0x138, 10);
        }

        if (self->battle_id == 0xFC)
        {
            if (!IS_TROPHY_DONE(self, 0x3C92))
            {
                award_trophy_at(self, 0x3C92, &actor->position, 0x100, 0x138, 10);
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

        if (!IS_TROPHY_DONE(self, 0x3C10) && shifted_level >= 0x20A)
        {
            award_trophy_at(self, 0x3C10, &actor->position, 0x200, 0x270, 10);
        }

        if (!IS_TROPHY_DONE(self, 0x3C11) && shifted_level >= 0x24D)
        {
            award_trophy_at(self, 0x3C11, &actor->position, 0x200, 0x270, 10);
        }

        if (!IS_TROPHY_DONE(self, 0x3C12) && shifted_level >= 0x264)
        {
            award_trophy_at(self, 0x3C12, &actor->position, 0x200, 0x270, 10);
        }

        if (!IS_TROPHY_DONE(self, 0x3C13) && shifted_level >= 0x280)
        {
            award_trophy_at(self, 0x3C13, &actor->position, 0x200, 0x270, 10);
        }

        if (!IS_TROPHY_DONE(self, 0x3C14) && shifted_level >= 0x2FF)
        {
            award_trophy_at(self, 0x3C14, &actor->position, 0x200, 0x270, 10);
        }

        s32 shifted_gain = levels_gained + 0x149;

        if (!IS_TROPHY_DONE(self, 0x3CD3) && shifted_gain >= 0x14E)
        {
            award_trophy_at(self, 0x3CD3, &actor->position, 0x200, 0x270, 10);
        }

        if (!IS_TROPHY_DONE(self, 0x3CD4) && shifted_gain >= 0x153)
        {
            award_trophy_at(self, 0x3CD4, &actor->position, 0x200, 0x270, 10);
        }

        if (!IS_TROPHY_DONE(self, 0x3CD5) && shifted_gain >= 0x15D)
        {
            award_trophy_at(self, 0x3CD5, &actor->position, 0x200, 0x270, 10);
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

        if (!IS_TROPHY_DONE(self, 0x3C05) && count + 0x3BDC >= 0x3BE6)
        {
            award_trophy_at(self, 0x3C05, &actor->position, 0x80, 0x9C, 10);
        }

        if (!IS_TROPHY_DONE(self, 0x3C06) && count + 0x3BDC >= 0x3C0E)
        {
            award_trophy_at(self, 0x3C06, &actor->position, 0x80, 0x9C, 10);
        }

        if (!IS_TROPHY_DONE(self, 0x3C07) && count + 0x3BDC >= 0x3C40)
        {
            award_trophy_at(self, 0x3C07, &actor->position, 0x80, 0x9C, 10);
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

        if (!IS_TROPHY_DONE(self, 0x3C02) && count + 0x391 >= 0x39B)
        {
            award_trophy_in_area(self, 0x3C02, 0x800, 0x240, 0x1000, 0x1380, 1);
        }

        if (!IS_TROPHY_DONE(self, 0x3C03) && count + 0x391 >= 0x3C3)
        {
            award_trophy_in_area(self, 0x3C03, 0x800, 0x240, 0x1000, 0x1380, 1);
        }

        if (!IS_TROPHY_DONE(self, 0x3C04) && count + 0x391 >= 0x3F5)
        {
            award_trophy_in_area(self, 0x3C04, 0x800, 0x240, 0x1000, 0x1380, 1);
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

        if (!IS_TROPHY_DONE(self, 0x3CE3) && streak + 0x143 >= 0x161)
        {
            award_trophy_in_area(self, 0x3CE3, 0x800, 0x240, 0x1000, 0x1380, 1);
        }
    }
}

/**
 * @brief Award the trophies of a won battle: battle time, damage taken, kinds of attacks used, special enemies, and wins or final blows in a row.
 * @param self Trophy conditions.
 * @param actor Actor that dealt the last blow.
 */
void check_win_trophies(BattleTrophies* self, BattleActor* actor)
{
    if (self->is_disabled != 0)
    {
        return;
    }

    if (!IS_TROPHY_DONE(self, 0x3BFE) && self->battle_seconds <= 30.0f)
    {
        award_trophy_in_area(self, 0x3BFE, 0x800, 0x240, 0x1000, 0x1380, 1);
    }

    if (!IS_TROPHY_DONE(self, 0x3BFF) && self->battle_seconds <= 20.0f)
    {
        award_trophy_in_area(self, 0x3BFF, 0x800, 0x240, 0x1000, 0x1380, 1);
    }

    if (!IS_TROPHY_DONE(self, 0x3C00) && self->battle_seconds <= 15.0f)
    {
        award_trophy_in_area(self, 0x3C00, 0x800, 0x240, 0x1000, 0x1380, 1);
    }

    if (!IS_TROPHY_DONE(self, 0x3C01) && self->battle_seconds <= 10.0f)
    {
        award_trophy_in_area(self, 0x3C01, 0x800, 0x240, 0x1000, 0x1380, 1);
    }

    LibSealedRecord* record = &self->settings->sealed_record;

    if (actor->is_player_controlled() != 0)
    {
        s32 wins = checked_count(record, record->unk18);
        wins++;

        if (wins > BATTLE_COUNT_LIMIT)
        {
            wins = BATTLE_COUNT_LIMIT;
        }

        set_checked_count(record, record->unk18, wins);

        if (!IS_TROPHY_DONE(self, 0x3C0B) && wins + 0x3344 >= 0x334E)
        {
            award_trophy_at(self, 0x3C0B, &actor->position, 0xC0, 0xEA, 5);
        }

        if (!IS_TROPHY_DONE(self, 0x3C0C) && wins + 0x3344 >= 0x3376)
        {
            award_trophy_at(self, 0x3C0C, &actor->position, 0xC0, 0xEA, 5);
        }

        if (!IS_TROPHY_DONE(self, 0x3C0D) && wins + 0x3344 >= 0x33A8)
        {
            award_trophy_at(self, 0x3C0D, &actor->position, 0xC0, 0xEA, 5);
        }

        if (!IS_TROPHY_DONE(self, 0x3C0E) && wins + 0x3344 >= 0x3538)
        {
            award_trophy_at(self, 0x3C0E, &actor->position, 0xC0, 0xEA, 5);
        }

        if (!IS_TROPHY_DONE(self, 0x3C0F) && wins + 0x3344 >= 0x372C)
        {
            award_trophy_at(self, 0x3C0F, &actor->position, 0xC0, 0xEA, 5);
        }

        s32 streak = checked_count(record, record->unk30);
        streak++;

        if (streak > BATTLE_COUNT_LIMIT)
        {
            streak = BATTLE_COUNT_LIMIT;
        }

        set_checked_count(record, record->unk30, streak);

        if (!IS_TROPHY_DONE(self, 0x3CD0) && streak + 0x2C8 >= 0x2D2)
        {
            award_trophy_at(self, 0x3CD0, &actor->position, 0xC0, 0xEA, 5);
        }

        if (!IS_TROPHY_DONE(self, 0x3CD1) && streak + 0x2C8 >= 0x2DC)
        {
            award_trophy_at(self, 0x3CD1, &actor->position, 0xC0, 0xEA, 5);
        }

        if (!IS_TROPHY_DONE(self, 0x3CD2) && streak + 0x2C8 >= 0x2FA)
        {
            award_trophy_at(self, 0x3CD2, &actor->position, 0xC0, 0xEA, 5);
        }
    }
    else
    {
        set_checked_count(record, record->unk30, 0);
    }

    if (self->hp_damage_taken == 0 && self->mp_damage_taken == 0 && !IS_TROPHY_DONE(self, 0x3C24))
    {
        award_trophy_at(self, 0x3C24, &actor->position, 0xC0, 0xEA, 5);
    }

    if (self->hp_damage_taken == 0 && self->mp_damage_taken == 0)
    {
        s32 untouched_count = checked_count(record, record->unk24);
        untouched_count++;

        if (untouched_count > BATTLE_COUNT_LIMIT)
        {
            untouched_count = BATTLE_COUNT_LIMIT;
        }

        set_checked_count(record, record->unk24, untouched_count);

        if (!IS_TROPHY_DONE(self, 0x3CC8) && untouched_count + 0x144 >= 0x14E)
        {
            award_trophy_at(self, 0x3CC8, &actor->position, 0xC0, 0xEA, 5);
        }

        if (!IS_TROPHY_DONE(self, 0x3CC9) && untouched_count + 0x144 >= 0x176)
        {
            award_trophy_at(self, 0x3CC9, &actor->position, 0xC0, 0xEA, 5);
        }

        if (!IS_TROPHY_DONE(self, 0x3CCA) && untouched_count + 0x144 >= 0x1A8)
        {
            award_trophy_at(self, 0x3CCA, &actor->position, 0xC0, 0xEA, 5);
        }
    }
    else
    {
        set_checked_count(record, record->unk24, 0);
    }

    switch (self->battle_id)
    {
    case 0xDD:
        if (!IS_TROPHY_DONE(self, 0x3C5A) && self->battle_seconds <= 60.0f)
        {
            award_trophy_at(self, 0x3C5A, &actor->position, 0x100, 0x138, 1);
        }

        if (!IS_TROPHY_DONE(self, 0x3C5B) && self->hp_damage_taken == 0 && self->mp_damage_taken == 0)
        {
            award_trophy_at(self, 0x3C5B, &actor->position, 0x100, 0x138, 1);
        }

        break;
    case 0xF2:
        if (!IS_TROPHY_DONE(self, 0x3C56) && self->battle_seconds <= 60.0f)
        {
            award_trophy_at(self, 0x3C56, &actor->position, 0x100, 0x138, 1);
        }

        if (!IS_TROPHY_DONE(self, 0x3C57) && self->hp_damage_taken == 0 && self->mp_damage_taken == 0)
        {
            award_trophy_at(self, 0x3C57, &actor->position, 0x100, 0x138, 1);
        }

        break;
    case 0x108:
        if (!IS_TROPHY_DONE(self, 0x3C4C) && self->battle_seconds <= 60.0f)
        {
            award_trophy_at(self, 0x3C4C, &actor->position, 0x100, 0x138, 1);
        }

        if (!IS_TROPHY_DONE(self, 0x3C4D) && self->hp_damage_taken == 0 && self->mp_damage_taken == 0)
        {
            award_trophy_at(self, 0x3C4D, &actor->position, 0x100, 0x138, 1);
        }

        break;
    case 0xD0:
        if (!IS_TROPHY_DONE(self, 0x3C36) && self->battle_seconds <= 60.0f)
        {
            award_trophy_at(self, 0x3C36, &actor->position, 0x100, 0x138, 1);
        }

        if (!IS_TROPHY_DONE(self, 0x3C37) && self->hp_damage_taken == 0 && self->mp_damage_taken == 0)
        {
            award_trophy_at(self, 0x3C37, &actor->position, 0x100, 0x138, 1);
        }

        break;
    }

    if (self->minor_attack_hit_count > 9 && self->symbology_hit_count == 0 && self->major_attack_hit_count == 0 && self->charge_hit_count == 0 &&
        self->other_attack_hit_count == 0 && self->battle_skill_hit_count == 0 && self->aura_hit_count == 0 && self->item_hit_count == 0)
    {
        if (!IS_TROPHY_DONE(self, 0x3C99))
        {
            award_trophy_at(self, 0x3C99, &actor->position, 0xC0, 0xEA, 5);
        }

        if (self->minor_attack_hit_count > 49)
        {
            switch (self->battle_id)
            {
            case 0xF6:
                if (!IS_TROPHY_DONE(self, 0x3C9A))
                {
                    award_trophy_at(self, 0x3C9A, &actor->position, 0x100, 0x138, 5);
                }

                break;
            case 0xE8:
                if (!IS_TROPHY_DONE(self, 0x3C9B))
                {
                    award_trophy_at(self, 0x3C9B, &actor->position, 0x100, 0x138, 5);
                }

                break;
            case 0x109:
                if (!IS_TROPHY_DONE(self, 0x3C9C))
                {
                    award_trophy_at(self, 0x3C9C, &actor->position, 0x100, 0x138, 5);
                }

                break;
            }
        }
    }

    if (self->minor_attack_hit_count == 0 && self->symbology_hit_count == 0 && self->major_attack_hit_count > 9 && self->charge_hit_count == 0 &&
        self->other_attack_hit_count == 0 && self->battle_skill_hit_count == 0 && self->aura_hit_count == 0 && self->item_hit_count == 0)
    {
        if (!IS_TROPHY_DONE(self, 0x3C9D))
        {
            award_trophy_at(self, 0x3C9D, &actor->position, 0xC0, 0xEA, 5);
        }

        if (self->major_attack_hit_count > 49)
        {
            switch (self->battle_id)
            {
            case 0xF6:
                if (!IS_TROPHY_DONE(self, 0x3C9E))
                {
                    award_trophy_at(self, 0x3C9E, &actor->position, 0x100, 0x138, 5);
                }

                break;
            case 0xFE:
                if (!IS_TROPHY_DONE(self, 0x3C9F))
                {
                    award_trophy_at(self, 0x3C9F, &actor->position, 0x100, 0x138, 5);
                }

                break;
            case 0x10A:
                if (!IS_TROPHY_DONE(self, 0x3CA0))
                {
                    award_trophy_at(self, 0x3CA0, &actor->position, 0x100, 0x138, 5);
                }

                break;
            }
        }
    }

    if (self->minor_attack_hit_count == 0 && self->symbology_hit_count == 0 && self->major_attack_hit_count == 0 && self->charge_hit_count == 0 &&
        self->other_attack_hit_count == 0 && self->battle_skill_hit_count == 0 && self->aura_hit_count > 9 && self->item_hit_count == 0)
    {
        if (!IS_TROPHY_DONE(self, 0x3CA1))
        {
            award_trophy_at(self, 0x3CA1, &actor->position, 0xC0, 0xEA, 5);
        }

        if (self->aura_hit_count > 49)
        {
            switch (self->battle_id)
            {
            case 0xF6:
                if (!IS_TROPHY_DONE(self, 0x3CA2))
                {
                    award_trophy_at(self, 0x3CA2, &actor->position, 0x100, 0x138, 5);
                }

                break;
            case 0xFE:
                if (!IS_TROPHY_DONE(self, 0x3CA3))
                {
                    award_trophy_at(self, 0x3CA3, &actor->position, 0x100, 0x138, 5);
                }

                break;
            case 0xE8:
                if (!IS_TROPHY_DONE(self, 0x3CA4))
                {
                    award_trophy_at(self, 0x3CA4, &actor->position, 0x100, 0x138, 5);
                }

                break;
            }
        }
    }

    if (self->item_hit_count > 0 && self->non_item_hit_count == 0)
    {
        if (!IS_TROPHY_DONE(self, 0x3CA5))
        {
            award_trophy_at(self, 0x3CA5, &actor->position, 0xC0, 0xEA, 5);
        }

        switch (self->battle_id)
        {
        case 0xC9:
            if (!IS_TROPHY_DONE(self, 0x3CA6))
            {
                award_trophy_at(self, 0x3CA6, &actor->position, 0x100, 0x138, 5);
            }

            break;
        case 0xCA:
            if (!IS_TROPHY_DONE(self, 0x3CA7))
            {
                award_trophy_at(self, 0x3CA7, &actor->position, 0x100, 0x138, 5);
            }

            break;
        case 0xCB:
            if (!IS_TROPHY_DONE(self, 0x3CA8))
            {
                award_trophy_at(self, 0x3CA8, &actor->position, 0x100, 0x138, 5);
            }

            break;
        }
    }

    if (self->minor_attack_hit_count == 0 && self->symbology_hit_count > 0 && self->major_attack_hit_count == 0 && self->charge_hit_count == 0 &&
        self->other_attack_hit_count == 0 && self->battle_skill_hit_count == 0 && self->aura_hit_count == 0 && self->item_hit_count == 0)
    {
        if (!IS_TROPHY_DONE(self, 0x3CA9))
        {
            award_trophy_at(self, 0x3CA9, &actor->position, 0xC0, 0xEA, 5);
        }

        if (self->symbology_hit_count > 49)
        {
            switch (self->battle_id)
            {
            case 0xF6:
                if (!IS_TROPHY_DONE(self, 0x3CAA))
                {
                    award_trophy_at(self, 0x3CAA, &actor->position, 0x100, 0x138, 5);
                }

                break;
            case 0xFE:
                if (!IS_TROPHY_DONE(self, 0x3CAB))
                {
                    award_trophy_at(self, 0x3CAB, &actor->position, 0x100, 0x138, 5);
                }

                break;
            case 0x10A:
                if (!IS_TROPHY_DONE(self, 0x3CAC))
                {
                    award_trophy_at(self, 0x3CAC, &actor->position, 0x100, 0x138, 5);
                }

                break;
            }
        }
    }

    if (self->minor_attack_hit_count == 0 && self->symbology_hit_count == 0 && self->major_attack_hit_count == 0 && self->charge_hit_count > 9 &&
        self->other_attack_hit_count == 0 && self->battle_skill_hit_count == 0 && self->aura_hit_count == 0 && self->item_hit_count == 0)
    {
        if (!IS_TROPHY_DONE(self, 0x3CAD))
        {
            award_trophy_at(self, 0x3CAD, &actor->position, 0xC0, 0xEA, 5);
        }

        if (self->charge_hit_count > 49)
        {
            switch (self->battle_id)
            {
            case 0xF6:
                if (!IS_TROPHY_DONE(self, 0x3CAE))
                {
                    award_trophy_at(self, 0x3CAE, &actor->position, 0x100, 0x138, 5);
                }

                break;
            case 0xFE:
                if (!IS_TROPHY_DONE(self, 0x3CAF))
                {
                    award_trophy_at(self, 0x3CAF, &actor->position, 0x100, 0x138, 5);
                }

                break;
            case 0x10A:
                if (!IS_TROPHY_DONE(self, 0x3CB0))
                {
                    award_trophy_at(self, 0x3CB0, &actor->position, 0x100, 0x138, 5);
                }

                break;
            }
        }
    }

    if (self->minor_attack_hit_count == 0 && self->symbology_hit_count == 0 && self->major_attack_hit_count == 0 && self->charge_hit_count == 0 &&
        self->other_attack_hit_count == 0 && self->battle_skill_hit_count > 0 && self->aura_hit_count == 0 && self->item_hit_count == 0)
    {
        if (!IS_TROPHY_DONE(self, 0x3CB1))
        {
            award_trophy_at(self, 0x3CB1, &actor->position, 0xC0, 0xEA, 5);
        }

        if (self->battle_skill_hit_count > 49)
        {
            switch (self->battle_id)
            {
            case 0xF6:
                if (!IS_TROPHY_DONE(self, 0x3CB2))
                {
                    award_trophy_at(self, 0x3CB2, &actor->position, 0x100, 0x138, 5);
                }

                break;
            case 0xE8:
                if (!IS_TROPHY_DONE(self, 0x3CB3))
                {
                    award_trophy_at(self, 0x3CB3, &actor->position, 0x100, 0x138, 5);
                }

                break;
            case 0x109:
                if (!IS_TROPHY_DONE(self, 0x3CB4))
                {
                    award_trophy_at(self, 0x3CB4, &actor->position, 0x100, 0x138, 5);
                }

                break;
            }
        }
    }

    if (self->most_standing_members == 1)
    {
        s32 difficulty = checked_difficulty(self->settings);

        if (!IS_TROPHY_DONE(self, 0x3CB5))
        {
            award_trophy_in_area(self, 0x3CB5, 0, -0x780, 0x2000, 0x2700, 3);
        }

        switch (self->battle_id)
        {
        case 0xF6:
            if (!IS_TROPHY_DONE(self, 0x3CB6))
            {
                award_trophy_in_area(self, 0x3CB6, 0, -0x780, 0x2000, 0x2700, 3);
            }

            if (difficulty == 2 && !IS_TROPHY_DONE(self, 0x3CE6))
            {
                award_trophy_in_area(self, 0x3CE6, 0, -0x780, 0x2000, 0x2700, 3);
            }

            if (difficulty == 3 && !IS_TROPHY_DONE(self, 0x3CEB))
            {
                award_trophy_in_area(self, 0x3CEB, 0, -0x780, 0x2000, 0x2700, 3);
            }

            break;
        case 0xFE:
            if (!IS_TROPHY_DONE(self, 0x3CB7))
            {
                award_trophy_in_area(self, 0x3CB7, 0, -0x780, 0x2000, 0x2700, 3);
            }

            if (difficulty == 2 && !IS_TROPHY_DONE(self, 0x3CE7))
            {
                award_trophy_in_area(self, 0x3CE7, 0, -0x780, 0x2000, 0x2700, 3);
            }

            if (difficulty == 3 && !IS_TROPHY_DONE(self, 0x3CEC))
            {
                award_trophy_in_area(self, 0x3CEC, 0, -0x780, 0x2000, 0x2700, 3);
            }

            break;
        case 0xE8:
            if (!IS_TROPHY_DONE(self, 0x3CB8))
            {
                award_trophy_in_area(self, 0x3CB8, 0, -0x780, 0x2000, 0x2700, 3);
            }

            if (difficulty == 2 && !IS_TROPHY_DONE(self, 0x3CE8))
            {
                award_trophy_in_area(self, 0x3CE8, 0, -0x780, 0x2000, 0x2700, 3);
            }

            if (difficulty == 3 && !IS_TROPHY_DONE(self, 0x3CED))
            {
                award_trophy_in_area(self, 0x3CED, 0, -0x780, 0x2000, 0x2700, 3);
            }

            break;
        case 0x10A:
            if (!IS_TROPHY_DONE(self, 0x3CB9))
            {
                award_trophy_in_area(self, 0x3CB9, 0, -0x780, 0x2000, 0x2700, 3);
            }

            if (difficulty == 2 && !IS_TROPHY_DONE(self, 0x3CE9))
            {
                award_trophy_in_area(self, 0x3CE9, 0, -0x780, 0x2000, 0x2700, 3);
            }

            if (difficulty == 3 && !IS_TROPHY_DONE(self, 0x3CEE))
            {
                award_trophy_in_area(self, 0x3CEE, 0, -0x780, 0x2000, 0x2700, 3);
            }

            break;
        case 0x109:
            if (!IS_TROPHY_DONE(self, 0x3CBA))
            {
                award_trophy_in_area(self, 0x3CBA, 0, -0x780, 0x2000, 0x2700, 3);
            }

            if (difficulty == 2 && !IS_TROPHY_DONE(self, 0x3CEA))
            {
                award_trophy_in_area(self, 0x3CEA, 0, -0x780, 0x2000, 0x2700, 3);
            }

            if (difficulty == 3 && !IS_TROPHY_DONE(self, 0x3CEF))
            {
                award_trophy_in_area(self, 0x3CEF, 0, -0x780, 0x2000, 0x2700, 3);
            }

            break;
        }

        s32 solo_count = checked_count(record, record->unk28);
        solo_count++;

        if (solo_count > BATTLE_COUNT_LIMIT)
        {
            solo_count = BATTLE_COUNT_LIMIT;
        }

        set_checked_count(record, record->unk28, solo_count);

        if (!IS_TROPHY_DONE(self, 0x3CCB) && solo_count + 0x22C >= 0x25E)
        {
            award_trophy_in_area(self, 0x3CCB, 0, -0x780, 0x2000, 0x2700, 3);
        }

        if (!IS_TROPHY_DONE(self, 0x3CCC) && solo_count + 0x22C >= 0x290)
        {
            award_trophy_in_area(self, 0x3CCC, 0, -0x780, 0x2000, 0x2700, 3);
        }

        if (!IS_TROPHY_DONE(self, 0x3CCD) && solo_count + 0x22C >= 0x420)
        {
            award_trophy_in_area(self, 0x3CCD, 0, -0x780, 0x2000, 0x2700, 3);
        }
    }

    if (self->unk16 == 0 && !IS_TROPHY_DONE(self, 0x3CFA))
    {
        award_trophy_at(self, 0x3CFA, &actor->position, 0x100, 0x138, 5);
    }

    set_checked_count(record, record->unk48, 0);
}

/**
 * @brief Read the definition index from an item record.
 * @param record Item record.
 * @return The definition index.
 */
u16 get_item_definition_index(ItemCreationAllocationRecord* record)
{
    return record->definition_index();
}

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
 * @brief Count a defeated enemy in the saved record and award the trophies for it, for its battle and for a party of only men or only women.
 * @param self Trophy conditions.
 * @param enemy Enemy that was defeated.
 */
void count_defeated_enemy(BattleTrophies* self, BattleActor* enemy)
{
    if (self->is_disabled != 0)
    {
        return;
    }

    s32 count;
    LibSystemSettings* settings = self->settings;
    LibSealedRecord* record = &settings->sealed_record;
    s32 checksum = settings->sealed_record.checksum;
    const u8* end = (const u8*)&record->checksum;

    count = checksum != (lib_compute_checksum((settings->sealed_record.key * 0x25) & 0xFFFF, record, end - (const u8*)record) & 0xFFFF)
                ? 0
                : record->unk08 ^ LIB_RECORD_XOR_WORD;
    count++;

    if (count > BATTLE_COUNT_LIMIT)
    {
        count = BATTLE_COUNT_LIMIT;
    }

    set_checked_count(record, record->unk08, count);

    s32 party_level = 0;
    s32 man_count = 0;
    s32 woman_count = 0;
    s32 i;
    BattleCharacterManager* party = g_battle->app->characters;

    for (i = 0; i < 11; i++)
    {
        BattleActor* actor = party->actors[i];

        if (actor != 0 && actor->is_enemy == 0)
        {
            const LibCharacterRecord* member = actor->record;

            if (party_level < character_level(member))
            {
                party_level = character_level(member);
            }

            switch (member->character_id)
            {
            case 1:
            case 4:
            case 6:
            case 7:
            case 9:
                man_count++;
                break;
            case 2:
            case 3:
            case 5:
            case 8:
            case 10:
                woman_count++;
                break;
            }
        }
    }

    if (!is_trophy_unavailable(self, 0x3BF6) && count + 0x49 >= 0x175)
    {
        award_trophy_at(self, 0x3BF6, &enemy->position, 0xC0, 0xEA, 1);
    }

    if (!is_trophy_unavailable(self, 0x3BF7) && count + 0x49 >= 0x2A1)
    {
        award_trophy_at(self, 0x3BF7, &enemy->position, 0xC0, 0xEA, 1);
    }

    if (!is_trophy_unavailable(self, 0x3BF8) && count + 0x49 >= 0x3CD)
    {
        award_trophy_at(self, 0x3BF8, &enemy->position, 0xC0, 0xEA, 1);
    }

    if (!is_trophy_unavailable(self, 0x3BF9) && count + 0x49 >= 0x625)
    {
        award_trophy_at(self, 0x3BF9, &enemy->position, 0xC0, 0xEA, 1);
    }

    if (!is_trophy_unavailable(self, 0x3BFA) && count + 0x49 >= 0xC01)
    {
        award_trophy_at(self, 0x3BFA, &enemy->position, 0xC0, 0xEA, 1);
    }

    if (!is_trophy_unavailable(self, 0x3BFB) && count + 0x49 >= 0x17B9)
    {
        award_trophy_at(self, 0x3BFB, &enemy->position, 0xC0, 0xEA, 1);
    }

    if (!is_trophy_unavailable(self, 0x3BFC) && count + 0x49 >= 0x2759)
    {
        award_trophy_at(self, 0x3BFC, &enemy->position, 0xC0, 0xEA, 1);
    }

    if (!is_trophy_unavailable(self, 0x3BFD) && count + 0x49 >= 0xC399)
    {
        award_trophy_at(self, 0x3BFD, &enemy->position, 0xC0, 0xEA, 1);
    }

    switch (enemy->record->character_id)
    {
    case 0x118:
        if (!is_trophy_unavailable(self, 0x3CBC))
        {
            award_trophy_at(self, 0x3CBC, &enemy->position, 0xC0, 0xEA, 1);
        }

        break;
    case 0x241:
        if (!is_trophy_unavailable(self, 0x3CBD))
        {
            award_trophy_at(self, 0x3CBD, &enemy->position, 0xC0, 0xEA, 1);
        }

        break;
    case 0x58:
        if (!is_trophy_unavailable(self, 0x3CBF))
        {
            award_trophy_at(self, 0x3CBF, &enemy->position, 0xC0, 0xEA, 1);
        }

        break;
    case 0x1FB:
        if (!is_trophy_unavailable(self, 0x3C2C) && self->battle_seconds <= 60.0f)
        {
            award_trophy_at(self, 0x3C2C, &enemy->position, 0x100, 0x138, 1);
        }

        if (!is_trophy_unavailable(self, 0x3C2D) && self->hp_damage_taken == 0 && self->mp_damage_taken == 0)
        {
            award_trophy_at(self, 0x3C2D, &enemy->position, 0x100, 0x138, 1);
        }

        break;
    case 0x1FC:
        if (!is_trophy_unavailable(self, 0x3C38) && self->battle_seconds <= 60.0f)
        {
            award_trophy_at(self, 0x3C38, &enemy->position, 0x100, 0x138, 1);
        }

        if (!is_trophy_unavailable(self, 0x3C39) && self->hp_damage_taken == 0 && self->mp_damage_taken == 0)
        {
            award_trophy_at(self, 0x3C39, &enemy->position, 0x100, 0x138, 1);
        }

        break;
    case 0x1FF:
        if (!is_trophy_unavailable(self, 0x3C42) && self->battle_seconds <= 60.0f)
        {
            award_trophy_at(self, 0x3C42, &enemy->position, 0x100, 0x138, 1);
        }

        if (!is_trophy_unavailable(self, 0x3C43) && self->hp_damage_taken == 0 && self->mp_damage_taken == 0)
        {
            award_trophy_at(self, 0x3C43, &enemy->position, 0x100, 0x138, 1);
        }

        break;
    }

    s32 difficulty = checked_difficulty(self->settings);

    switch (self->battle_id)
    {
    case 0xBD:
        if (!is_trophy_unavailable(self, 0x3C25) && self->battle_seconds <= 30.0f)
        {
            award_trophy_at(self, 0x3C25, &enemy->position, 0x100, 0x138, 1);
        }

        if (!is_trophy_unavailable(self, 0x3C26) && self->hp_damage_taken == 0 && self->mp_damage_taken == 0)
        {
            award_trophy_at(self, 0x3C26, &enemy->position, 0x100, 0x138, 1);
        }

        break;
    case 0xBE:
        if (!is_trophy_unavailable(self, 0x3C28) && self->battle_seconds <= 60.0f)
        {
            award_trophy_at(self, 0x3C28, &enemy->position, 0x100, 0x138, 1);
        }

        if (!is_trophy_unavailable(self, 0x3C29) && self->hp_damage_taken == 0 && self->mp_damage_taken == 0)
        {
            award_trophy_at(self, 0x3C29, &enemy->position, 0x100, 0x138, 1);
        }

        break;
    case 0xBF:
        if (!is_trophy_unavailable(self, 0x3C2A) && self->battle_seconds <= 60.0f)
        {
            award_trophy_at(self, 0x3C2A, &enemy->position, 0x180, 0x1D4, 1);
        }

        if (!is_trophy_unavailable(self, 0x3C2B) && self->hp_damage_taken == 0 && self->mp_damage_taken == 0)
        {
            award_trophy_at(self, 0x3C2B, &enemy->position, 0x180, 0x1D4, 1);
        }

        break;
    case 0xC2:
        if (!is_trophy_unavailable(self, 0x3C2E) && self->battle_seconds <= 60.0f)
        {
            award_trophy_at(self, 0x3C2E, &enemy->position, 0x100, 0x138, 1);
        }

        if (!is_trophy_unavailable(self, 0x3C2F) && self->hp_damage_taken == 0 && self->mp_damage_taken == 0)
        {
            award_trophy_at(self, 0x3C2F, &enemy->position, 0x100, 0x138, 1);
        }

        break;
    case 0xC3:
        if (!is_trophy_unavailable(self, 0x3C30) && self->battle_seconds <= 60.0f)
        {
            award_trophy_at(self, 0x3C30, &enemy->position, 0x100, 0x138, 1);
        }

        if (!is_trophy_unavailable(self, 0x3C31) && self->hp_damage_taken == 0 && self->mp_damage_taken == 0)
        {
            award_trophy_at(self, 0x3C31, &enemy->position, 0x100, 0x138, 1);
        }

        break;
    case 0xC6:
        if (!is_trophy_unavailable(self, 0x3C32) && self->battle_seconds <= 60.0f)
        {
            award_trophy_at(self, 0x3C32, &enemy->position, 0x100, 0x138, 1);
        }

        if (!is_trophy_unavailable(self, 0x3C33) && self->hp_damage_taken == 0 && self->mp_damage_taken == 0)
        {
            award_trophy_at(self, 0x3C33, &enemy->position, 0x100, 0x138, 1);
        }

        break;
    case 0x100:
        if (!is_trophy_unavailable(self, 0x3C34) && self->battle_seconds <= 60.0f)
        {
            award_trophy_at(self, 0x3C34, &enemy->position, 0x100, 0x138, 1);
        }

        if (!is_trophy_unavailable(self, 0x3C35) && self->hp_damage_taken == 0 && self->mp_damage_taken == 0)
        {
            award_trophy_at(self, 0x3C35, &enemy->position, 0x100, 0x138, 1);
        }

        break;
    case 0xD2:
        if (!is_trophy_unavailable(self, 0x3C3A) && self->battle_seconds <= 60.0f)
        {
            award_trophy_at(self, 0x3C3A, &enemy->position, 0x180, 0x1D4, 1);
        }

        if (!is_trophy_unavailable(self, 0x3C3B) && self->hp_damage_taken == 0 && self->mp_damage_taken == 0)
        {
            award_trophy_at(self, 0x3C3B, &enemy->position, 0x180, 0x1D4, 1);
        }

        break;
    case 0xD6:
        if (!is_trophy_unavailable(self, 0x3C3C) && self->battle_seconds <= 60.0f)
        {
            award_trophy_at(self, 0x3C3C, &enemy->position, 0x100, 0x138, 1);
        }

        if (!is_trophy_unavailable(self, 0x3C3D) && self->hp_damage_taken == 0 && self->mp_damage_taken == 0)
        {
            award_trophy_at(self, 0x3C3D, &enemy->position, 0x100, 0x138, 1);
        }

        break;
    case 0xD7:
        if (!is_trophy_unavailable(self, 0x3C3E) && self->battle_seconds <= 60.0f)
        {
            award_trophy_at(self, 0x3C3E, &enemy->position, 0x100, 0x138, 1);
        }

        if (!is_trophy_unavailable(self, 0x3C3F) && self->hp_damage_taken == 0 && self->mp_damage_taken == 0)
        {
            award_trophy_at(self, 0x3C3F, &enemy->position, 0x100, 0x138, 1);
        }

        break;
    case 0xD8:
        if (!is_trophy_unavailable(self, 0x3C40) && self->battle_seconds <= 60.0f)
        {
            award_trophy_at(self, 0x3C40, &enemy->position, 0x200, 0x270, 1);
        }

        if (!is_trophy_unavailable(self, 0x3C41) && self->hp_damage_taken == 0 && self->mp_damage_taken == 0)
        {
            award_trophy_at(self, 0x3C41, &enemy->position, 0x200, 0x270, 1);
        }

        break;
    case 0xDA:
        if (!is_trophy_unavailable(self, 0x3C44) && self->battle_seconds <= 60.0f)
        {
            award_trophy_at(self, 0x3C44, &enemy->position, 0x100, 0x138, 1);
        }

        if (!is_trophy_unavailable(self, 0x3C45) && self->hp_damage_taken == 0 && self->mp_damage_taken == 0)
        {
            award_trophy_at(self, 0x3C45, &enemy->position, 0x100, 0x138, 1);
        }

        break;
    case 0xDC:
        if (!is_trophy_unavailable(self, 0x3C46) && self->battle_seconds <= 60.0f)
        {
            award_trophy_at(self, 0x3C46, &enemy->position, 0x100, 0x138, 1);
        }

        if (!is_trophy_unavailable(self, 0x3C47) && self->hp_damage_taken == 0 && self->mp_damage_taken == 0)
        {
            award_trophy_at(self, 0x3C47, &enemy->position, 0x100, 0x138, 1);
        }

        break;
    case 0xEA:
        if (!is_trophy_unavailable(self, 0x3C48) && self->battle_seconds <= 60.0f)
        {
            award_trophy_at(self, 0x3C48, &enemy->position, 0x100, 0x138, 1);
        }

        if (!is_trophy_unavailable(self, 0x3C49) && self->hp_damage_taken == 0 && self->mp_damage_taken == 0)
        {
            award_trophy_at(self, 0x3C49, &enemy->position, 0x100, 0x138, 1);
        }

        break;
    case 0xEB:
        if (!is_trophy_unavailable(self, 0x3C4A) && self->battle_seconds <= 60.0f)
        {
            award_trophy_at(self, 0x3C4A, &enemy->position, 0x180, 0x1D4, 1);
        }

        if (!is_trophy_unavailable(self, 0x3C4B) && self->hp_damage_taken == 0 && self->mp_damage_taken == 0)
        {
            award_trophy_at(self, 0x3C4B, &enemy->position, 0x180, 0x1D4, 1);
        }

        break;
    case 0xED:
        if (!is_trophy_unavailable(self, 0x3C4E) && self->battle_seconds <= 60.0f)
        {
            award_trophy_at(self, 0x3C4E, &enemy->position, 0x100, 0x138, 1);
        }

        if (!is_trophy_unavailable(self, 0x3C4F) && self->hp_damage_taken == 0 && self->mp_damage_taken == 0)
        {
            award_trophy_at(self, 0x3C4F, &enemy->position, 0x100, 0x138, 1);
        }

        break;
    case 0xEE:
        if (!is_trophy_unavailable(self, 0x3C50) && self->battle_seconds <= 60.0f)
        {
            award_trophy_at(self, 0x3C50, &enemy->position, 0x100, 0x138, 1);
        }

        if (!is_trophy_unavailable(self, 0x3C51) && self->hp_damage_taken == 0 && self->mp_damage_taken == 0)
        {
            award_trophy_at(self, 0x3C51, &enemy->position, 0x100, 0x138, 1);
        }

        break;
    case 0xEF:
        if (!is_trophy_unavailable(self, 0x3C52) && self->battle_seconds <= 60.0f)
        {
            award_trophy_at(self, 0x3C52, &enemy->position, 0x100, 0x138, 1);
        }

        if (!is_trophy_unavailable(self, 0x3C53) && self->hp_damage_taken == 0 && self->mp_damage_taken == 0)
        {
            award_trophy_at(self, 0x3C53, &enemy->position, 0x100, 0x138, 1);
        }

        break;
    case 0xF0:
        if (!is_trophy_unavailable(self, 0x3C54) && self->battle_seconds <= 60.0f)
        {
            award_trophy_at(self, 0x3C54, &enemy->position, 0x100, 0x138, 1);
        }

        if (!is_trophy_unavailable(self, 0x3C55) && self->hp_damage_taken == 0 && self->mp_damage_taken == 0)
        {
            award_trophy_at(self, 0x3C55, &enemy->position, 0x100, 0x138, 1);
        }

        break;
    case 0xF3:
        if (!is_trophy_unavailable(self, 0x3C58) && self->battle_seconds <= 60.0f)
        {
            award_trophy_at(self, 0x3C58, &enemy->position, 0x100, 0x138, 1);
        }

        if (!is_trophy_unavailable(self, 0x3C59) && self->hp_damage_taken == 0 && self->mp_damage_taken == 0)
        {
            award_trophy_at(self, 0x3C59, &enemy->position, 0x100, 0x138, 1);
        }

        break;
    case 0xF6:
        if (!is_trophy_unavailable(self, 0x3C5C))
        {
            award_trophy_at(self, 0x3C5C, &enemy->position, 0x100, 0x138, 1);
        }

        if (!is_trophy_unavailable(self, 0x3C5D) && self->battle_seconds <= 60.0f)
        {
            award_trophy_at(self, 0x3C5D, &enemy->position, 0x100, 0x138, 1);
        }

        if (!is_trophy_unavailable(self, 0x3C5E) && self->hp_damage_taken == 0 && self->mp_damage_taken == 0)
        {
            award_trophy_at(self, 0x3C5E, &enemy->position, 0x100, 0x138, 1);
        }

        if (!is_trophy_unavailable(self, 0x3C5F) && party_level == 1)
        {
            award_trophy_at(self, 0x3C5F, &enemy->position, 0x100, 0x138, 1);
        }

        if (difficulty == 2)
        {
            if (!is_trophy_unavailable(self, 0x3C60))
            {
                award_trophy_at(self, 0x3C60, &enemy->position, 0x100, 0x138, 1);
            }

            if (!is_trophy_unavailable(self, 0x3C62) && self->battle_seconds <= 60.0f)
            {
                award_trophy_at(self, 0x3C62, &enemy->position, 0x100, 0x138, 1);
            }

            if (!is_trophy_unavailable(self, 0x3C61) && self->hp_damage_taken == 0 && self->mp_damage_taken == 0)
            {
                award_trophy_at(self, 0x3C61, &enemy->position, 0x100, 0x138, 1);
            }

            if (!is_trophy_unavailable(self, 0x3C63) && party_level < 11)
            {
                award_trophy_at(self, 0x3C63, &enemy->position, 0x100, 0x138, 1);
            }
        }

        if (difficulty == 3)
        {
            if (!is_trophy_unavailable(self, 0x3C65) && self->battle_seconds <= 60.0f)
            {
                award_trophy_at(self, 0x3C65, &enemy->position, 0x100, 0x138, 1);
            }

            if (!is_trophy_unavailable(self, 0x3C64) && self->hp_damage_taken == 0 && self->mp_damage_taken == 0)
            {
                award_trophy_at(self, 0x3C64, &enemy->position, 0x100, 0x138, 1);
            }

            if (!is_trophy_unavailable(self, 0x3C66) && party_level < 11)
            {
                award_trophy_at(self, 0x3C66, &enemy->position, 0x100, 0x138, 1);
            }
        }

        break;
    case 0xFE:
        if (!is_trophy_unavailable(self, 0x3C67))
        {
            award_trophy_at(self, 0x3C67, &enemy->position, 0x100, 0x138, 1);
        }

        if (!is_trophy_unavailable(self, 0x3C69) && self->battle_seconds <= 60.0f)
        {
            award_trophy_at(self, 0x3C69, &enemy->position, 0x100, 0x138, 1);
        }

        if (!is_trophy_unavailable(self, 0x3C68) && self->hp_damage_taken == 0 && self->mp_damage_taken == 0)
        {
            award_trophy_at(self, 0x3C68, &enemy->position, 0x100, 0x138, 1);
        }

        if (difficulty == 2)
        {
            if (!is_trophy_unavailable(self, 0x3C6A))
            {
                award_trophy_at(self, 0x3C6A, &enemy->position, 0x100, 0x138, 1);
            }

            if (!is_trophy_unavailable(self, 0x3C6C) && self->battle_seconds <= 60.0f)
            {
                award_trophy_at(self, 0x3C6C, &enemy->position, 0x100, 0x138, 1);
            }

            if (!is_trophy_unavailable(self, 0x3C6B) && self->hp_damage_taken == 0 && self->mp_damage_taken == 0)
            {
                award_trophy_at(self, 0x3C6B, &enemy->position, 0x100, 0x138, 1);
            }
        }

        if (difficulty == 3)
        {
            if (!is_trophy_unavailable(self, 0x3C6D))
            {
                award_trophy_at(self, 0x3C6D, &enemy->position, 0x100, 0x138, 1);
            }

            if (!is_trophy_unavailable(self, 0x3C6F) && self->battle_seconds <= 60.0f)
            {
                award_trophy_at(self, 0x3C6F, &enemy->position, 0x100, 0x138, 1);
            }

            if (!is_trophy_unavailable(self, 0x3C6E) && self->hp_damage_taken == 0 && self->mp_damage_taken == 0)
            {
                award_trophy_at(self, 0x3C6E, &enemy->position, 0x100, 0x138, 1);
            }
        }

        break;
    case 0xE8:
        if (!is_trophy_unavailable(self, 0x3C70))
        {
            award_trophy_at(self, 0x3C70, &enemy->position, 0x100, 0x138, 1);
        }

        if (!is_trophy_unavailable(self, 0x3C72) && self->battle_seconds <= 300.0f)
        {
            award_trophy_at(self, 0x3C72, &enemy->position, 0x100, 0x138, 1);
        }

        if (!is_trophy_unavailable(self, 0x3C71) && self->hp_damage_taken == 0 && self->mp_damage_taken == 0)
        {
            award_trophy_at(self, 0x3C71, &enemy->position, 0x100, 0x138, 1);
        }

        if (difficulty == 2)
        {
            if (!is_trophy_unavailable(self, 0x3C73))
            {
                award_trophy_at(self, 0x3C73, &enemy->position, 0x100, 0x138, 1);
            }

            if (!is_trophy_unavailable(self, 0x3C75) && self->battle_seconds <= 540.0f)
            {
                award_trophy_at(self, 0x3C75, &enemy->position, 0x100, 0x138, 1);
            }

            if (!is_trophy_unavailable(self, 0x3C74) && self->hp_damage_taken == 0 && self->mp_damage_taken == 0)
            {
                award_trophy_at(self, 0x3C74, &enemy->position, 0x100, 0x138, 1);
            }
        }

        if (difficulty == 3)
        {
            if (!is_trophy_unavailable(self, 0x3C76))
            {
                award_trophy_at(self, 0x3C76, &enemy->position, 0x100, 0x138, 1);
            }

            if (!is_trophy_unavailable(self, 0x3C78) && self->battle_seconds <= 1080.0f)
            {
                award_trophy_at(self, 0x3C78, &enemy->position, 0x100, 0x138, 1);
            }

            if (!is_trophy_unavailable(self, 0x3C77) && self->hp_damage_taken == 0 && self->mp_damage_taken == 0)
            {
                award_trophy_at(self, 0x3C77, &enemy->position, 0x100, 0x138, 1);
            }
        }

        break;
    case 0x10A:
        if (!is_trophy_unavailable(self, 0x3C79))
        {
            award_trophy_at(self, 0x3C79, &enemy->position, 0x100, 0x138, 1);
        }

        if (!is_trophy_unavailable(self, 0x3C7B) && self->battle_seconds <= 300.0f)
        {
            award_trophy_at(self, 0x3C7B, &enemy->position, 0x100, 0x138, 1);
        }

        if (!is_trophy_unavailable(self, 0x3C7A) && self->hp_damage_taken == 0 && self->mp_damage_taken == 0)
        {
            award_trophy_at(self, 0x3C7A, &enemy->position, 0x100, 0x138, 1);
        }

        if (difficulty == 2)
        {
            if (!is_trophy_unavailable(self, 0x3C7C))
            {
                award_trophy_at(self, 0x3C7C, &enemy->position, 0x100, 0x138, 1);
            }

            if (!is_trophy_unavailable(self, 0x3C7E) && self->battle_seconds <= 360.0f)
            {
                award_trophy_at(self, 0x3C7E, &enemy->position, 0x100, 0x138, 1);
            }

            if (!is_trophy_unavailable(self, 0x3C7D) && self->hp_damage_taken == 0 && self->mp_damage_taken == 0)
            {
                award_trophy_at(self, 0x3C7D, &enemy->position, 0x100, 0x138, 1);
            }
        }

        if (difficulty == 3)
        {
            if (!is_trophy_unavailable(self, 0x3C7F))
            {
                award_trophy_at(self, 0x3C7F, &enemy->position, 0x100, 0x138, 1);
            }

            if (!is_trophy_unavailable(self, 0x3C81) && self->battle_seconds <= 900.0f)
            {
                award_trophy_at(self, 0x3C81, &enemy->position, 0x100, 0x138, 1);
            }

            if (!is_trophy_unavailable(self, 0x3C80) && self->hp_damage_taken == 0 && self->mp_damage_taken == 0)
            {
                award_trophy_at(self, 0x3C80, &enemy->position, 0x100, 0x138, 1);
            }
        }

        break;
    case 0x109:
        if (!is_trophy_unavailable(self, 0x3C82))
        {
            award_trophy_at(self, 0x3C82, &enemy->position, 0x100, 0x138, 1);
        }

        if (!is_trophy_unavailable(self, 0x3C84) && self->battle_seconds <= 900.0f)
        {
            award_trophy_at(self, 0x3C84, &enemy->position, 0x100, 0x138, 1);
        }

        if (!is_trophy_unavailable(self, 0x3C83) && self->hp_damage_taken == 0 && self->mp_damage_taken == 0)
        {
            award_trophy_at(self, 0x3C83, &enemy->position, 0x100, 0x138, 1);
        }

        if (difficulty == 2)
        {
            if (!is_trophy_unavailable(self, 0x3C85))
            {
                award_trophy_at(self, 0x3C85, &enemy->position, 0x100, 0x138, 1);
            }

            if (!is_trophy_unavailable(self, 0x3C87) && self->battle_seconds <= 1200.0f)
            {
                award_trophy_at(self, 0x3C87, &enemy->position, 0x100, 0x138, 1);
            }

            if (!is_trophy_unavailable(self, 0x3C86) && self->hp_damage_taken == 0 && self->mp_damage_taken == 0)
            {
                award_trophy_at(self, 0x3C86, &enemy->position, 0x100, 0x138, 1);
            }
        }

        if (difficulty == 3)
        {
            if (!is_trophy_unavailable(self, 0x3C88))
            {
                award_trophy_at(self, 0x3C88, &enemy->position, 0x100, 0x138, 1);
            }

            if (!is_trophy_unavailable(self, 0x3C8A) && self->battle_seconds <= 3000.0f)
            {
                award_trophy_at(self, 0x3C8A, &enemy->position, 0x100, 0x138, 1);
            }

            if (!is_trophy_unavailable(self, 0x3C89) && self->hp_damage_taken == 0 && self->mp_damage_taken == 0)
            {
                award_trophy_at(self, 0x3C89, &enemy->position, 0x100, 0x138, 1);
            }
        }

        break;
    case 0xFC:
        if (!is_trophy_unavailable(self, 0x3C8E))
        {
            award_trophy_at(self, 0x3C8E, &enemy->position, 0x100, 0x138, 1);
        }

        break;
    }

    if (man_count == 3 && woman_count == 0)
    {
        switch (self->battle_id)
        {
        case 0xF6:
            if (!is_trophy_unavailable(self, 0x3CF0))
            {
                award_trophy_in_area(self, 0x3CF0, 0, -0x780, 0x2000, 0x2700, 3);
            }

            break;
        case 0xFE:
            if (!is_trophy_unavailable(self, 0x3CF1))
            {
                award_trophy_in_area(self, 0x3CF1, 0, -0x780, 0x2000, 0x2700, 3);
            }

            break;
        case 0xE8:
            if (!is_trophy_unavailable(self, 0x3CF2))
            {
                award_trophy_in_area(self, 0x3CF2, 0, -0x780, 0x2000, 0x2700, 3);
            }

            break;
        case 0x10A:
            if (!is_trophy_unavailable(self, 0x3CF3))
            {
                award_trophy_in_area(self, 0x3CF3, 0, -0x780, 0x2000, 0x2700, 3);
            }

            break;
        case 0x109:
            if (!is_trophy_unavailable(self, 0x3CF4))
            {
                award_trophy_in_area(self, 0x3CF4, 0, -0x780, 0x2000, 0x2700, 3);
            }

            break;
        }
    }

    if (man_count == 0 && woman_count == 3)
    {
        switch (self->battle_id)
        {
        case 0xF6:
            if (!is_trophy_unavailable(self, 0x3CF5))
            {
                award_trophy_in_area(self, 0x3CF5, 0, -0x780, 0x2000, 0x2700, 3);
            }

            break;
        case 0xFE:
            if (!is_trophy_unavailable(self, 0x3CF6))
            {
                award_trophy_in_area(self, 0x3CF6, 0, -0x780, 0x2000, 0x2700, 3);
            }

            break;
        case 0xE8:
            if (!is_trophy_unavailable(self, 0x3CF7))
            {
                award_trophy_in_area(self, 0x3CF7, 0, -0x780, 0x2000, 0x2700, 3);
            }

            break;
        case 0x10A:
            if (!is_trophy_unavailable(self, 0x3CF8))
            {
                award_trophy_in_area(self, 0x3CF8, 0, -0x780, 0x2000, 0x2700, 3);
            }

            break;
        case 0x109:
            if (!is_trophy_unavailable(self, 0x3CF9))
            {
                award_trophy_in_area(self, 0x3CF9, 0, -0x780, 0x2000, 0x2700, 3);
            }

            break;
        }
    }
}

/**
 * @brief Convert a clock value from packed decimal digits.
 * @param value Two decimal digits, one in each half of the byte.
 * @return Number.
 */
static inline s32 from_bcd(u8 value)
{
    return (value & 0xF) + ((value & 0xF0) >> 4) * 10;
}

/**
 * @brief Award the trophies for fighting on certain dates and for 10 to 300 consecutive blows.
 * @param self Trophy conditions.
 * @param hit_count Length of the combo.
 * @param target Unused.
 */
void check_hit_trophies(BattleTrophies* self, s32 hit_count, BattleActor* target)
{
    if (self->is_disabled == 0)
    {
        ResidentClock clock;
        resident_archive_get_clock(g_resource_archive, &clock);

        if (clock.status != 0)
        {
            clock.year = 3;
            clock.month = 2;
            clock.day = 27;
            clock.hour = 12;
            clock.status = 0;
            clock.minute = 0;
            clock.second = 0;
        }

        s32 year = from_bcd(clock.year) + 0xC7;
        s32 month = from_bcd(clock.month) + 0xC7;
        s32 day = from_bcd(clock.day) + 0xC7;

        if (year >= 0xC7 + 3 && month == 0xC7 + 1 && day == 0xC7 + 1 && !IS_TROPHY_DONE(self, 0x3D00))
        {
            award_trophy_in_area(self, 0x3D00, 0x1000, -0x380, 0x2000, 0x2700, 0xF);
        }

        if (year >= 0xC7 + 3 && month == 0xC7 + 12 && day == 0xC7 + 25 && !IS_TROPHY_DONE(self, 0x3D01))
        {
            award_trophy_in_area(self, 0x3D01, 0x1000, -0x380, 0x2000, 0x2700, 0xF);
        }

        if (year >= 0xC7 + 3 && month == 0xC7 + 7 && day == 0xC7 + 19 && !IS_TROPHY_DONE(self, 0x3D02))
        {
            award_trophy_in_area(self, 0x3D02, 0x1000, -0x380, 0x2000, 0x2700, 0xF);
        }

        if (year >= 0xC7 + 3 && month == 0xC7 + 7 && day == 0xC7 + 30 && !IS_TROPHY_DONE(self, 0x3D03))
        {
            award_trophy_in_area(self, 0x3D03, 0x1000, -0x380, 0x2000, 0x2700, 0xF);
        }

        if (year >= 0xC7 + 4 && month == 0xC7 + 2 && day == 0xC7 + 27 && !IS_TROPHY_DONE(self, 0x3D04))
        {
            award_trophy_in_area(self, 0x3D04, 0x1000, -0x380, 0x2000, 0x2700, 0xF);
        }

        if (hit_count + 0x24 >= 0x2E)
        {
            s32 total = hit_count + 0x5B;

            if (!IS_TROPHY_DONE(self, 0x3BE0) && total >= 0x65)
            {
                award_trophy_in_area(self, 0x3BE0, 0x1880, 0xC58, 0x600, 0x750, 0xF);
            }

            if (!IS_TROPHY_DONE(self, 0x3BE1) && total >= 0x79)
            {
                award_trophy_in_area(self, 0x3BE1, 0x1880, 0xC58, 0x600, 0x750, 0xF);
            }

            if (!IS_TROPHY_DONE(self, 0x3BE2) && total >= 0x8D)
            {
                award_trophy_in_area(self, 0x3BE2, 0x1880, 0xC58, 0x600, 0x750, 0xF);
            }

            if (!IS_TROPHY_DONE(self, 0x3BE3) && total >= 0xA1)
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

            if (self->battle_id == 0xFC && !IS_TROPHY_DONE(self, 0x3C93) && total >= 0x6F)
            {
                award_trophy_in_area(self, 0x3C93, 0x1C00, 0xB20, 0x800, 0x9C0, 0xF);
            }

            if (self->battle_id == 0xFC && !IS_TROPHY_DONE(self, 0x3C94) && total >= 0x8D)
            {
                award_trophy_in_area(self, 0x3C94, 0x1C00, 0xB20, 0x800, 0x9C0, 0xF);
            }
        }
    }
}

/**
 * @brief Start the trophies of a battle: count the encounter in the saved record and award the trophies for encounters and for chained battles.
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

    if (!IS_TROPHY_DONE(self, 0x3BD9) && count + 0x25 >= 0x57)
    {
        award_trophy_in_area(self, 0x3BD9, 0x800, 0x240, 0x1000, 0x1380, 0x10);
    }

    if (!IS_TROPHY_DONE(self, 0x3BDA) && count + 0x25 >= 0x219)
    {
        award_trophy_in_area(self, 0x3BDA, 0x800, 0x240, 0x1000, 0x1380, 0x10);
    }

    if (!IS_TROPHY_DONE(self, 0x3BDB) && count + 0x25 >= 0x40D)
    {
        award_trophy_in_area(self, 0x3BDB, 0x800, 0x240, 0x1000, 0x1380, 0x10);
    }

    if (!IS_TROPHY_DONE(self, 0x3BDC) && count + 0x25 >= 0x7F5)
    {
        award_trophy_in_area(self, 0x3BDC, 0x800, 0x240, 0x1000, 0x1380, 0x10);
    }

    if (!IS_TROPHY_DONE(self, 0x3BDD) && count + 0x25 >= 0x13AD)
    {
        award_trophy_in_area(self, 0x3BDD, 0x800, 0x240, 0x1000, 0x1380, 0x10);
    }

    if (!IS_TROPHY_DONE(self, 0x3BDE) && count + 0x25 >= 0x2735)
    {
        award_trophy_in_area(self, 0x3BDE, 0x800, 0x240, 0x1000, 0x1380, 0x10);
    }

    if (!IS_TROPHY_DONE(self, 0x3BDF) && count + 0x25 >= 0xC375)
    {
        award_trophy_in_area(self, 0x3BDF, 0x800, 0x240, 0x1000, 0x1380, 0x10);
    }

    s32 total = chain_count + 0x79;

    if (!IS_TROPHY_DONE(self, 0x3BE9) && total >= 0x7C)
    {
        award_trophy_in_area(self, 0x3BE9, 0x1C00, 0x520, 0x800, 0x9C0, 70);
    }

    if (!IS_TROPHY_DONE(self, 0x3BEA) && total >= 0x83)
    {
        award_trophy_in_area(self, 0x3BEA, 0x1C00, 0x520, 0x800, 0x9C0, 70);
    }

    if (!IS_TROPHY_DONE(self, 0x3BEB) && total >= 0x8D)
    {
        award_trophy_in_area(self, 0x3BEB, 0x1C00, 0x520, 0x800, 0x9C0, 70);
    }

    if (!IS_TROPHY_DONE(self, 0x3BEC) && total >= 0x97)
    {
        award_trophy_in_area(self, 0x3BEC, 0x1C00, 0x520, 0x800, 0x9C0, 70);
    }

    if (!IS_TROPHY_DONE(self, 0x3BED) && total >= 0xA1)
    {
        award_trophy_in_area(self, 0x3BED, 0x1C00, 0x520, 0x800, 0x9C0, 70);
    }

    if (!IS_TROPHY_DONE(self, 0x3BEE) && total >= 0xAB)
    {
        award_trophy_in_area(self, 0x3BEE, 0x1C00, 0x520, 0x800, 0x9C0, 70);
    }

    if (!IS_TROPHY_DONE(self, 0x3BEF) && total >= 0xB5)
    {
        award_trophy_in_area(self, 0x3BEF, 0x1C00, 0x520, 0x800, 0x9C0, 70);
    }

    if (!IS_TROPHY_DONE(self, 0x3BF0) && total >= 0xBF)
    {
        award_trophy_in_area(self, 0x3BF0, 0x1C00, 0x520, 0x800, 0x9C0, 70);
    }

    if (!IS_TROPHY_DONE(self, 0x3BF1) && total >= 0xC9)
    {
        award_trophy_in_area(self, 0x3BF1, 0x1C00, 0x520, 0x800, 0x9C0, 70);
    }

    if (!IS_TROPHY_DONE(self, 0x3BF2) && total >= 0xD3)
    {
        award_trophy_in_area(self, 0x3BF2, 0x1C00, 0x520, 0x800, 0x9C0, 70);
    }

    if (!IS_TROPHY_DONE(self, 0x3BF3) && total >= 0xDD)
    {
        award_trophy_in_area(self, 0x3BF3, 0x1B80, 0x488, 0x900, 0xAF0, 70);
    }

    if (!IS_TROPHY_DONE(self, 0x3BF4) && total >= 0x141)
    {
        award_trophy_in_area(self, 0x3BF4, 0x1B80, 0x488, 0x900, 0xAF0, 70);
    }

    if (!IS_TROPHY_DONE(self, 0x3BF5) && total >= 0x26D)
    {
        award_trophy_in_area(self, 0x3BF5, 0x1B80, 0x488, 0x900, 0xAF0, 70);
    }

    if (battle_id == 0xFC && !IS_TROPHY_DONE(self, 0x3C8D))
    {
        award_trophy_in_area(self, 0x3C8D, 0, -0x780, 0x2000, 0x2700, 30);
    }

    if ((battle_id == 0x75 || battle_id == 0x76 || battle_id == 0xFD) && !IS_TROPHY_DONE(self, 0x3CBE))
    {
        award_trophy_in_area(self, 0x3CBE, 0, -0x780, 0x2000, 0x2700, 30);
    }
}
