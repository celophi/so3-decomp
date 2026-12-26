#include "overlays/3253-00/characters/character_equipment.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/battle_stage.h"
#include "overlays/3253-00/interface/bonus_announcement.h"
#include "overlays/3253-00/magic/item_effect_list.h"

class Battle2ABE30Object5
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

    virtual void func_slotA4();

    virtual void func_slotA8();

    virtual void func_slotAC();

    virtual void func_slotB0();

    virtual void func_slotB4();

    virtual void func_slotB8();

    virtual void func_slotBC();

    virtual void func_slotC0();

    virtual void func_slotC4();

    virtual void func_slotC8();

    virtual void func_slotCC();

    virtual void func_slotD0();

    virtual void func_slotD4();

    u8 unk04[0xCE8];
    s8 unkcec;
};

struct Battle2ABE30ObjectItem
{
    u8 unk00[0x10];
};

struct Battle2ABE30Object4
{
    u8 unk00[0x18];
    Battle2ABE30Object6* unk18;
};

struct Battle2ABE30Object6
{
    u8 unk00[0xA8];
    s32 unkac;
    u8 unkb0[0x60];
    void* unk114;
};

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
static inline Battle2ABE30ObjectItem* item_record(Battle2ABE30ObjectItem* items, s32 item_id)
{
    if (is_item((s16)item_id))
    {
        return &items[(s16)item_id - 1];
    }

    return 0;
}

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Let the weapon or the accessories of an actor break by chance.
 *
 * Accessories that revive do not break here. After a break the bonuses are computed again.
 *
 * @param self Actor that wears them.
 * @param accessories 0 for the weapon, nonzero for the accessories.
 */
void wear_equipment(Battle2ABE30Object5* self, s32 accessories)
{
    LibCharacterEquipment* equipment = self->func_slotA0();

    if (equipment == 0)
    {
        return;
    }

    s32 first_slot;
    s32 slot_count;

    if (accessories == 0)
    {
        first_slot = 0;
        slot_count = 1;
    }
    else
    {
        first_slot = 2;
        slot_count = 2;
    }

    bool broken = false;

    for (s32 slot = 0; slot < slot_count; slot++)
    {
        s16 item_id = equipment_item_id(equipment, first_slot + slot);

        if (item_id != 0)
        {
            Battle2ABE30ObjectItem* item = item_record(((Battle2ABE30ObjectItem*)D_1B6578), item_id);

            if (item != 0)
            {
                s32 special = 0;
                s32 others = 0;

                for (s32 i = 0; i < 8; i++)
                {
                    s32 code = func_00430340(item, i);

                    if (code > 0)
                    {
                        if (accessories == 0 && try_break_factor_item((Battle2AC310Object6*)self, code, (u8) false, (s32)1))
                        {
                            self->unkcec = -1;
                            return;
                        }

                        if (code == 0x83 || code == 0x84 || code == 0x85 || code == 0x86)
                        {
                            special++;
                        }
                        else
                        {
                            others++;
                        }
                    }
                }

                if (special <= 0 || others > 0)
                {
                    s32 chance = func_0040D680((ItemCreationAllocationRecord*)item);

                    if (chance > func_0010D570(100))
                    {
                        func_0042EFB0(((Battle2ABE30ObjectItem*)D_1B6578), item_id);
                        set_equipment_item_id(equipment, first_slot + slot, 0);
                        show_item_found((Battle37B590Object2*)(((Battle2ABE30Object4*)g_battle)->unk18->unk114), (BattleActor*)self);
                        add_word_popup(((Battle2ABE30Object4*)g_battle)->unk18->unkac, (BattleActor*)self, 3, 0, 0);
                        broken = true;
                    }
                }
            }
        }
    }

    if (broken)
    {
        s32 stamina;

        if (self->func_slotA0() != 0)
        {
            stamina = equipment_stamina(self->func_slotA0());
        }

        self->func_slotD4();

        if (accessories == 0)
        {
            self->unkcec = -1;
        }

        if (self->func_slotA0() != 0)
        {
            set_equipment_stamina(self->func_slotA0(), stamina);
        }
    }
}
#pragma pop

/** @brief Enemies have no equipment to compute bonuses from. */
void BattleActor::refresh_equipment()
{
}

class Battle2AC310Object6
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

    virtual void func_slotA4();

    virtual void func_slotA8();

    virtual void func_slotAC();

    virtual void func_slotB0();

    virtual void func_slotB4();

    virtual void func_slotB8();

    virtual void func_slotBC();

    virtual void func_slotC0();

    virtual void func_slotC4();

    virtual void func_slotC8();

    virtual void func_slotCC();

    virtual void func_slotD0();

    virtual void func_slotD4();
};

struct Battle2AC310ObjectCode
{
    s16 code;
    s16 chance;
};

struct Battle2AC310ObjectCodes
{
    Battle2AC310ObjectCode entries[22];
};

extern const Battle2AC310ObjectCodes D_3DD1E0;

struct Battle2AC310ObjectItem
{
    u8 unk00[0x10];
};

struct Battle2AC310Object3
{
    u8 unk00[0x18];
    Battle2AC310Object9* unk18;
};

struct Battle2AC310Object9
{
    u8 unk00[0xA8];
    s32 unkac;
    u8 unkb0[0x60];
    void* unk114;
};

/**
 * @brief Finds the record of an item.
 *
 * @param items Item table.
 * @param item_id Item ID.
 * @return The record, or 0 for an invalid ID.
 */
static inline Battle2AC310ObjectItem* item_record(Battle2AC310ObjectItem* items, s32 item_id)
{
    if (is_item((s16)item_id))
    {
        return &items[(s16)item_id - 1];
    }

    return 0;
}

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Break the equipped item that has a certain factor, by the chance of that factor.
 * @param self Actor that wears it.
 * @param factor Factor to look for.
 * @param always Nonzero to break it without a chance.
 * @param weapon Nonzero for the weapon, 0 for the accessories.
 * @return True if an item broke.
 */
bool try_break_factor_item(Battle2AC310Object6* self, s32 factor, u8 always, s32 weapon)
{
    LibCharacterEquipment* equipment = self->func_slotA0();

    if (equipment == 0)
    {
        return false;
    }

    Battle2AC310ObjectCodes table = D_3DD1E0;
    s32 chance = 0;

    for (u32 i = 0; i < 22; i++)
    {
        if (factor == table.entries[i].code)
        {
            chance = table.entries[i].chance;
        }
    }

    if (chance <= 0)
    {
        return false;
    }

    s32 first_slot;
    s32 slot_count;

    if (weapon != 0)
    {
        first_slot = 0;
        slot_count = 1;
    }
    else
    {
        first_slot = 2;
        slot_count = 2;
    }

    for (s32 slot = 0; slot < slot_count; slot++)
    {
        s16 item_id = equipment_item_id(equipment, first_slot + slot);

        if (item_id != 0)
        {
            Battle2AC310ObjectItem* item = item_record((Battle2AC310ObjectItem*)D_1B6578, item_id);

            if (item != 0)
            {
                for (s32 i = 0; i < 8; i++)
                {
                    if (factor == func_00430340(item, i))
                    {
                        if (!(chance <= func_0010D570(100)) || always)
                        {
                            func_0042EFB0(D_1B6578, item_id);
                            set_equipment_item_id(equipment, first_slot + slot, 0);
                            show_item_found((Battle37B590Object2*)(((Battle2AC310Object3*)g_battle)->unk18->unk114), (BattleActor*)self);
                            add_word_popup(((Battle2AC310Object3*)g_battle)->unk18->unkac, (BattleActor*)self, 3, 0, 0);
                            s32 stamina;

                            if (self->func_slotA0() != 0)
                            {
                                stamina = equipment_stamina(self->func_slotA0());
                            }

                            self->func_slotD4();

                            if (self->func_slotA0() != 0)
                            {
                                set_equipment_stamina(self->func_slotA0(), stamina);
                            }

                            return true;
                        }
                    }
                }
            }
        }
    }

    return false;
}
#pragma pop

/**
 * @brief Let the accessories that protected an actor from a hit break by chance.
 * @param self Actor that was hit.
 * @param by_effect Nonzero if an effect hit it.
 * @param always Nonzero to skip the chance.
 */
void wear_protective_accessories(BattlePlayerActor* self, s32 by_effect, u8 always)
{
    if (by_effect == 0)
    {
        wear_equipment((Battle2ABE30Object5*)self, 1);
    }

    s32 value5f8 = self->factor_flags3;
    s32 value5fc = self->factor_flags4;
    s32 state = 0;

    if (value5f8 & 0x1000)
    {
        state = try_break_factor_item((Battle2AC310Object6*)self, 120, always, 0) & 0xFF;
    }

    if (state == 0 && value5f8 & 0x2000)
    {
        state = try_break_factor_item((Battle2AC310Object6*)self, 0x251, always, 0) & 0xFF;
    }

    if (state == 0 && value5f8 & 0x4000)
    {
        try_break_factor_item((Battle2AC310Object6*)self, 0x79, always, 0);
    }

    if (by_effect == 0)
    {
        s32 state2 = 0;

        if (value5f8 & 0x80000000)
        {
            state2 = try_break_factor_item((Battle2AC310Object6*)self, 0x87, 0, 0) & 0xFF;
        }

        if (state2 == 0 && value5fc & 1)
        {
            state2 = try_break_factor_item((Battle2AC310Object6*)self, 0x88, 0, 0) & 0xFF;
        }

        if (state2 == 0 && value5fc & 2)
        {
            try_break_factor_item((Battle2AC310Object6*)self, 0x89, 0, 0);
        }

        s32 state3 = 0;

        if (value5f8 & 0x400000)
        {
            state3 = try_break_factor_item((Battle2AC310Object6*)self, 0xC5, 0, 0) & 0xFF;
        }

        if (state3 == 0 && value5f8 & 0x800000)
        {
            state3 = try_break_factor_item((Battle2AC310Object6*)self, 0xC6, 0, 0) & 0xFF;
        }

        if (state3 == 0 && value5f8 & 0x1000000)
        {
            try_break_factor_item((Battle2AC310Object6*)self, 0xC7, 0, 0);
        }
    }
}

/**
 * @brief Give an actor the lasting effect of an item.
 *
 * These are resistances and boosts, abilities without cost, a countdown to defeat, or a ban on attacks.
 *
 * @param self Actor to change.
 * @param factor Factor of the item.
 */
void start_item_effect(BattleActor* self, s32 factor)
{
    switch (factor)
    {
    case 0xF1:
        self->item_effect_flags |= 4;
        return;
    case 0xF2:
        self->item_effect_flags |= 8;
        return;
    case 0xF3:
        self->item_effect_flags |= 0x10;
        return;
    case 0xF4:
        self->item_effect_flags |= 0x20;
        return;
    case 0xF5:
        self->item_effect_flags |= 0x40;
        return;
    case 0x2B4:
    case 0x2B5:
        self->item_effect_flags |= 0x400;
        return;
    case 0x113:
        self->item_effect_flags |= 0x80;
        return;
    case 0x114:
        self->item_effect_flags |= 0x100;
        return;
    case 0x115:
        self->item_effect_flags |= 0x200;
        return;
    case 0x102:
    case 0x284:
    case 0x285:
        self->item_effect_flags |= 1;
        return;
    case 0x103:
        self->item_effect_flags |= 2;
        return;
    case 0xFC:
    case 640:
    case 0x281:
        if (!(self->free_mp_cost_timer <= 1800.0f))
        {
            return;
        }

        self->free_mp_cost_timer = 1800.0f;
        return;
    case 0xFD:
        if (self->free_mp_cost_timer <= 3600.0f)
        {
            self->free_mp_cost_timer = 3600.0f;
            return;
        }

        break;
    case 0xFE:
        if (self->free_mp_cost_timer <= 7200.0f)
        {
            self->free_mp_cost_timer = 7200.0f;
            return;
        }

        break;
    case 0xFF:
    case 0x282:
    case 0x283:
        if (self->free_hp_cost_timer <= 1800.0f)
        {
            self->free_hp_cost_timer = 1800.0f;
            return;
        }

        break;
    case 0x100:
        if (self->free_hp_cost_timer <= 3600.0f)
        {
            self->free_hp_cost_timer = 3600.0f;
            return;
        }

        break;
    case 0x101:
        if (self->free_hp_cost_timer <= 7200.0f)
        {
            self->free_hp_cost_timer = 7200.0f;
            return;
        }

        break;
    case 260:
        if (self->doom_timer <= 0.0f)
        {
            self->doom_timer = 3600.0f;
            return;
        }

        break;
    case 0x105:
        if (self->doom_timer <= 0.0f)
        {
            self->doom_timer = 7200.0f;
            return;
        }

        break;
    case 0x106:
        if (self->doom_timer <= 0.0f)
        {
            self->doom_timer = 10800.0f;
            return;
        }

        break;
    case 0x107:
        if (self->attack_ban_timer <= 0.0f)
        {
            self->attack_ban_timer = 1800.0f;
            return;
        }

        break;
    case 0x108:
        if (self->attack_ban_timer <= 0.0f)
        {
            self->attack_ban_timer = 3600.0f;
            return;
        }

        break;
    case 0x109:
        if (self->attack_ban_timer <= 0.0f)
        {
            self->attack_ban_timer = 7200.0f;
        }

        break;
    }
}
