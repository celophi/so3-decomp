#include "overlays/3454-00/skills/mirage.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3454-00/characters/base_polygon.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_actions.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/skills/mirage_acrobat_locus.h"
#include "overlays/3454-00/skills/mirage_aerial_raid.h"
#include "overlays/3454-00/skills/mirage_avenger_charge.h"
#include "overlays/3454-00/skills/mirage_blazing_cannon.h"
#include "overlays/3454-00/skills/mirage_crescent_locus.h"
#include "overlays/3454-00/skills/mirage_current_knuckle.h"
#include "overlays/3454-00/skills/mirage_hammer_of_might.h"
#include "overlays/3454-00/skills/mirage_infinity_arts.h"
#include "overlays/3454-00/skills/mirage_might_discharge.h"
#include "overlays/3454-00/skills/mirage_triple_kick.h"

/**
 * @brief Let the player continue attack 6 with another attack, once its motion is over.
 * @return Whether another attack was started.
 */
u8 BattleMirageActor::update_mirage_attack_chain()
{
    FieldVec4A position;
    FieldVec4A target_position;
    bool starts_action;
    u8 next_action;

    if (action_counter2 == 0)
    {
        switch (action_step)
        {
        case 0:
            if (!(battle_get_part_frame((BattlePartSet*)((void*)((s32)this + 0x1F0))) < 40.0f))
            {
                action_step++;
            }

            break;
        default:
            if (check_chain_input(10, 0, 2) != 0)
            {
                action_counter2 = 1;
            }
            else if (action_counter3 == 0 && check_chain_input(0, 0, 1) != 0)
            {
                action_counter3 = 1;
            }

            break;
        }
    }

    if (battle_part_is_finished((BattlePartSet*)((void*)((s32)this + 0x1F0))))
    {
        starts_action = 0;

        if (action_counter2 != 0)
        {
            starts_action = 1;
            next_action = 10;
        }
        else if (action_counter3 != 0)
        {
            position = this->position;
            target_position = target->position;

            if (!(position.y - target_position.y < 150.0f))
            {
                starts_action = 1;
                next_action = 1;
                func_002709E0(0, 0);
            }
        }

        if (starts_action)
        {
            action_step = 0;
            action_counter2 = 0;
            action_counter3 = 0;
            action = next_action;

            if (func_00277C90((Battle277C90Object4*)this, (Battle277C90Object5*)target, next_action & 0xFF) != 0)
            {
                battle_actor_turn_to_actor(target, 0.1f);
                return 1;
            }
        }
    }

    return 0;
}

/**
 * @brief Run Mirage's normal attacks. It sets the knockback of attacks with two hits and switches to a high attack when the target is above her.
 */
void BattleMirageActor::update_attack()
{
    BattleMirageActor* self = (BattleMirageActor*)this;
    FieldVec4A position;
    FieldVec4A target_position;
    u8 action = self->action;

    if (0 <= action && action <= 5 && check_ability_cancel((Battle278710Object4*)self, 4) != 0)
    {
        self->can_cancel = 1;
        return;
    }

    switch (action)
    {
    case 0xC:
        self->update_dash_attack_loop(26.0f, 28.0f);
        break;
    case 0xD:
        if (self->can_cancel != 0 && check_ability_cancel((Battle278710Object4*)self, 0))
        {
            return;
        }

        switch (self->action_step)
        {
        case 0:
            BattleActionData* dash_data = (BattleActionData*)self->action_data[self->action];
            dash_data->knockback_forward = 0xF;
            dash_data->knockback_up = 20;
            self->action_step++;
            break;
        case 1:
            if (!(battle_get_part_frame((BattlePartSet*)&self->part_set) < 40.0f))
            {
                BattleActionData* dash_end_data = (BattleActionData*)self->action_data[self->action];
                dash_end_data->knockback_forward = 0x2D;
                dash_end_data->knockback_up = 0x4B;
                self->action_step++;
            }

            break;
        }

        break;
    case 2:
        switch (self->action_step)
        {
        case 0:
            BattleActionData* knee_data = (BattleActionData*)self->action_data[self->action];
            knee_data->knockback_forward = 20;
            knee_data->knockback_up = 0x23;
            self->action_step++;
            break;
        case 1:
            if (!(battle_get_part_frame((BattlePartSet*)&self->part_set) < 20.0f))
            {
                BattleActionData* knee_end_data = (BattleActionData*)self->action_data[self->action];
                knee_end_data->knockback_forward = 40;
                knee_end_data->knockback_up = 0xF;
                self->action_step++;
            }

            break;
        }

        break;
    case 3:
        switch (self->action_step)
        {
        case 0:
            BattleActionData* kick_data = (BattleActionData*)self->action_data[self->action];
            kick_data->knockback_forward = 0xF;
            kick_data->knockback_up = 0x2D;
            self->action_step++;
            break;
        case 1:
            if (!(battle_get_part_frame((BattlePartSet*)&self->part_set) < 15.0f))
            {
                BattleActionData* kick_end_data = (BattleActionData*)self->action_data[self->action];
                kick_end_data->knockback_forward = 40;
                kick_end_data->knockback_up = 60;
                self->action_step++;
            }

            break;
        }

        break;
    case 0:
    case 1:
        if (self->action_step == 0)
        {
            position = self->position;
            target_position = self->target->position;

            if (!(position.y - target_position.y < 150.0f))
            {
                self->action = 3;
                func_00277C90((Battle277C90Object4*)self, (Battle277C90Object5*)self->target, 3);
            }
            else
            {
                self->action_step++;
            }
        }

        break;
    case 6:
        if (self->update_mirage_attack_chain() == 0)
        {
            break;
        }

        return;
    }

    ((BattlePlayerActor*)self)->BattlePlayerActor::update_attack();
}

/** @brief Run the battle skill in use, unless it was canceled into another one. */
void BattleMirageActor::update_ability()
{
    if (can_cancel == 0 || !check_ability_cancel((Battle278710Object4*)this, 0))
    {
        switch (ability)
        {
        case 0x76:
            update_mirage_might_discharge();
            return;
        case 0x77:
            update_mirage_hammer_of_might((Battle2EEC10Object6*)this);
            return;
        case 120:
            update_mirage_avenger_charge((Battle2EC680Object5*)this);
            return;
        case 0x79:
            update_mirage_current_knuckle((Battle2ECF30Object3*)this);
            return;
        case 0x7A:
            update_mirage_aerial_raid((Battle2EE2E0Object5*)this);
            return;
        case 0x7B:
            update_mirage_blazing_cannon((Battle2EB470Object11*)this);
            return;
        case 0x7C:
            update_mirage_acrobat_locus((Battle2ED490Object3*)this);
            return;
        case 0x7D:
            update_mirage_infinity_arts((Battle2EAB50Object5*)this);
            return;
        case 0x7E:
            update_mirage_crescent_locus();
            return;
        case 0x7F:
            update_mirage_triple_kick();
            break;
        }
    }
}

/**
 * @brief Stop the battle skill early and fade out its effect, if the effect has not gone past a frame.
 * @param last_frame Frame up to which the effect still fades, or a negative value for any frame.
 */
void BattleMirageActor::stop_mirage_skill(float last_frame)
{
    ability_active = 0;
    void* sequencer = (void*)(s32)this->sequencer;

    if (sequencer != 0)
    {
        schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
        this->sequencer = 0;
    }

    if (g_battle->status->phase <= 5)
    {
        BattleEffect* effect = skill_effect.object;

        if (effect != 0)
        {
            bool is_loaded = skill_effect.is_registered();

            if (is_loaded != 0)
            {
                if (!(last_frame < 0.0f))
                {
                    if (battle_get_part_frame(&effect->part_set) < last_frame)
                    {
                        effect->is_fading = 1;
                        effect->fade_rate = 0.035714287f;
                    }
                }
                else
                {
                    effect->is_fading = 1;
                    effect->fade_rate = 0.035714287f;
                }
            }

            skill_effect.clear();
        }
    }
    else
    {
        skill_effect.object = 0;
    }
}

/**
 * @brief Clean up after a battle skill that was interrupted, then do what every player character does on a state change.
 * @param new_state State that begins.
 * @param old_state State that ends.
 */
void BattleMirageActor::change_mirage_state(u8 new_state, s32 old_state)
{
    if (ability_active != 0 &&
        ((u32)((new_state & 0xFF) - 6) <= 1 || (new_state & 0xFF) == 0x10 || (cancel_buttons != 0 && (new_state & 0xFF) == 0xFF)))
    {
        switch (ability)
        {
        case 0x77:
            stop_mirage_hammer_of_might();
            break;
        case 0x79:
            stop_mirage_skill(77.0f);
            break;
        case 0x7A:
            stop_mirage_aerial_raid();
            break;
        case 0x7B:
            stop_mirage_blazing_cannon();
            break;
        case 0x7E:
            stop_mirage_skill(50.0f);
            break;
        default:
            stop_mirage_skill(-1.0f);
            break;
        }
    }

    update_player_on_state_change((Battle276C80Actor*)this, new_state, old_state);
}

/**
 * @brief Show an effect at the given position while Blazing Cannon runs.
 * @param context Position of the effect.
 */
void BattleMirageActor::func_slot30(void* context)
{
    u8* actor = (u8*)this;

    if (actor[0xCD1] != 0)
    {
        if (actor[0xCDF] == 0x7B)
        {
            ((BattleMirageActor*)actor)->show_mirage_blazing_cannon_hit((Battle2EB1B0Object*)context);
        }
    }
}

struct Battle2EE190Object
{
    s32 unk00;
    u8 unk04[0x2EBC];
    s32 unk2ec0;
    s16 unk2ec4;
    s16 unk2ec6;
    s32 unk2ec8;
    s32 unk2ecc;
    s16 unk2ed0;
    s16 unk2ed2;
    s32 unk2ed4;
    s32 unk2ed8;
    s16 unk2edc;
    s16 unk2ede;
    s32 unk2ee0;
    s32 unk2ee4;
    s16 unk2ee8;
    s16 unk2eea;
    s32 unk2eec;
};

/**
 * @brief Construct Mirage with no running effects.
 * @param self Actor to work on.
 * @return The actor.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* construct_mirage_actor(Battle2EE190Object* self)
{
    func_0027AE10((Battle27AE10Object2*)self);
    self->unk00 = (s32)D_1617D0;
    self->unk2ec0 = 0;
    self->unk2ec4 = -1;
    self->unk2ec6 = -1;
    self->unk2ec8 = -1;
    self->unk2ecc = 0;
    self->unk2ed0 = -1;
    self->unk2ed2 = -1;
    self->unk2ed4 = -1;
    self->unk2ed8 = 0;
    self->unk2edc = -1;
    self->unk2ede = -1;
    self->unk2ee0 = -1;
    self->unk2ee4 = 0;
    self->unk2ee8 = -1;
    self->unk2eea = -1;
    self->unk2eec = -1;
    return self;
}
