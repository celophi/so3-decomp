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

struct Battle2ABE30ObjectItem
{
    u8 unk00[0x10];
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
    if (is_item(item_id))
    {
        return &items[item_id - 1];
    }

    return 0;
}

/**
 * @brief Let the weapon or the accessories of an actor break by chance.
 *
 * Accessories that revive do not break here. After a break the bonuses are computed again.
 *
 * @param self Actor that wears them.
 * @param accessories 0 for the weapon, nonzero for the accessories.
 */
void wear_equipment(BattleActor* self, s32 accessories)
{
    LibCharacterEquipment* equipment = (LibCharacterEquipment*)self->get_equipment();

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

        if (item_id)
        {
            Battle2ABE30ObjectItem* item = item_record((Battle2ABE30ObjectItem*)D_1B6578, item_id);

            if (item != 0)
            {
                s32 chance = func_0040D680((ItemCreationAllocationRecord*)item);

                if (chance > func_0010D570(100))
                {
                    func_0042EFB0(D_1B6578, item_id);
                    set_equipment_item_id(equipment, first_slot + slot, 0);
                    show_item_found((Battle37B590Object2*)g_battle->app->item_effects, self);
                    add_word_popup((s32)g_battle->app->word_popups, self, 3);
                    broken = true;
                }
            }
        }
    }

    if (broken)
    {
        self->refresh_equipment();
    }
}

/** @brief Enemies have no equipment to compute bonuses from. */
void BattleActor::refresh_equipment()
{
}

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

/**
 * @brief Finds the record of an item.
 *
 * @param items Item table.
 * @param item_id Item ID.
 * @return The record, or 0 for an invalid ID.
 */
static inline Battle2AC310ObjectItem* item_record(Battle2AC310ObjectItem* items, s32 item_id)
{
    if (is_item(item_id))
    {
        return &items[item_id - 1];
    }

    return 0;
}

/**
 * @brief Break the equipped item that has a certain factor, by the chance of that factor.
 * @param self Actor that wears it.
 * @param factor Factor to look for.
 * @param always Nonzero to break it without a chance.
 * @return True if an item broke.
 */
bool try_break_factor_item(BattleActor* self, s32 factor, u8 always)
{
    LibCharacterEquipment* equipment = (LibCharacterEquipment*)self->get_equipment();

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

    for (s32 slot = 0; slot < 2; slot++)
    {
        s16 item_id = equipment_item_id(equipment, slot + 2);

        if (item_id)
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
                            set_equipment_item_id(equipment, slot + 2, 0);
                            show_item_found((Battle37B590Object2*)g_battle->app->item_effects, self);
                            add_word_popup((s32)g_battle->app->word_popups, self, 3);
                            self->refresh_equipment();
                            return true;
                        }
                    }
                }
            }
        }
    }

    return false;
}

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
        wear_equipment(self, 1);
    }

    s32 value5f8 = self->factor_flags3;
    s32 value5fc = self->factor_flags4;
    s32 state = 0;

    if (value5f8 & 0x1000)
    {
        state = try_break_factor_item(self, 120, always) & 0xFF;
    }

    if (state == 0 && value5f8 & 0x2000)
    {
        state = try_break_factor_item(self, 0x251, always) & 0xFF;
    }

    if (state == 0 && value5f8 & 0x4000)
    {
        try_break_factor_item(self, 0x79, always);
    }

    if (by_effect == 0)
    {
        s32 state2 = 0;

        if (value5f8 & 0x80000000)
        {
            state2 = try_break_factor_item(self, 0x87, 0) & 0xFF;
        }

        if (state2 == 0 && value5fc & 1)
        {
            state2 = try_break_factor_item(self, 0x88, 0) & 0xFF;
        }

        if (state2 == 0 && value5fc & 2)
        {
            try_break_factor_item(self, 0x89, 0);
        }

        s32 state3 = 0;

        if (value5f8 & 0x400000)
        {
            state3 = try_break_factor_item(self, 0xC5, 0) & 0xFF;
        }

        if (state3 == 0 && value5f8 & 0x800000)
        {
            state3 = try_break_factor_item(self, 0xC6, 0) & 0xFF;
        }

        if (state3 == 0 && value5f8 & 0x1000000)
        {
            try_break_factor_item(self, 0xC7, 0);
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
