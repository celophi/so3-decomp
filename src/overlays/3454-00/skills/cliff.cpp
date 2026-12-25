#include "overlays/3454-00/skills/cliff.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/characters/base_polygon.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_actions.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/skills/acrobat_locus.h"
#include "overlays/3454-00/skills/aerial_raid.h"
#include "overlays/3454-00/skills/been_bugger.h"
#include "overlays/3454-00/skills/burst_tackle.h"
#include "overlays/3454-00/skills/current_knuckle.h"
#include "overlays/3454-00/skills/flash_chariot.h"
#include "overlays/3454-00/skills/hammer_of_might.h"
#include "overlays/3454-00/skills/infinity_arts.h"
#include "overlays/3454-00/skills/max_extension.h"
#include "overlays/3454-00/skills/might_discharge.h"

/**
 * @brief Let the player continue attack 6 with another attack, once its motion is over.
 * @param self Actor to work on.
 * @return Whether another attack was started.
 */
u8 update_cliff_attack_chain(BattleCliffActor* self)
{
    FieldVec4A position;
    FieldVec4A target_position;
    bool starts_action;
    u8 next_action;

    if (self->action_counter2 == 0)
    {
        switch (self->action_step)
        {
        case 0:
            if (!(battle_get_part_frame((BattlePartSet*)((void*)((s32)self + 0x1F0))) < 40.0f))
            {
                self->action_step++;
            }

            break;
        default:
            if (check_chain_input(self, 10, 0, 2) != 0)
            {
                self->action_counter2 = 1;
            }
            else if (self->action_counter3 == 0 && check_chain_input(self, 0, 0, 1) != 0)
            {
                self->action_counter3 = 1;
            }

            break;
        }
    }

    if (battle_part_is_finished((BattlePartSet*)((void*)((s32)self + 0x1F0))))
    {
        starts_action = 0;

        if (self->action_counter2 != 0)
        {
            starts_action = 1;
            next_action = 10;
        }
        else if (self->action_counter3 != 0)
        {
            position = self->position;
            target_position = self->target->position;

            if (!(position.y - target_position.y < 150.0f))
            {
                starts_action = 1;
                next_action = 1;
                func_002709E0(self, 0, 0);
            }
        }

        if (starts_action)
        {
            self->action_step = 0;
            self->action_counter2 = 0;
            self->action_counter3 = 0;
            self->action = next_action;

            if (func_00277C90((Battle277C90Object4*)self, (Battle277C90Object5*)self->target, next_action & 0xFF) != 0)
            {
                battle_actor_turn_to_actor(self, self->target, 0.1f);
                return 1;
            }
        }
    }

    return 0;
}

/**
 * @brief Run Cliff's normal attacks. It sets the knockback of attacks with two hits and switches to a high attack when the target is above him.
 */
void BattleCliffActor::update_attack()
{
    FieldVec4A position;
    FieldVec4A target_position;
    u8 action = this->action;

    if (0 <= action && action <= 5 && check_ability_cancel((Battle278710Object4*)this, 4) != 0)
    {
        can_cancel = 1;
        return;
    }

    switch (action)
    {
    case 0xC:
        update_dash_attack_loop(this, 17.0f, 19.0f);
        break;
    case 0xD:
        if (can_cancel != 0 && check_ability_cancel((Battle278710Object4*)this, 0))
        {
            return;
        }

        break;
    case 2:
        switch (action_step)
        {
        case 0:
            BattleActionData* knee_data = action_data[this->action];
            knee_data->knockback_forward = 20;
            knee_data->knockback_up = 0x23;
            action_step++;
            break;
        case 1:
            if (!(battle_get_part_frame(&part_set) < 20.0f))
            {
                BattleActionData* knee_end_data = action_data[this->action];
                knee_end_data->knockback_forward = 40;
                knee_end_data->knockback_up = 0xF;
                action_step++;
            }

            break;
        }

        break;
    case 3:
        switch (action_step)
        {
        case 0:
            BattleActionData* kick_data = action_data[this->action];
            kick_data->knockback_forward = 0xF;
            kick_data->knockback_up = 0x2D;
            action_step++;
            break;
        case 1:
            if (!(battle_get_part_frame(&part_set) < 15.0f))
            {
                BattleActionData* kick_end_data = action_data[this->action];
                kick_end_data->knockback_forward = 40;
                kick_end_data->knockback_up = 60;
                action_step++;
            }

            break;
        }

        break;
    case 0:
    case 1:
        if (action_step == 0)
        {
            position = this->position;
            target_position = this->target->position;

            if (!(position.y - target_position.y < 150.0f))
            {
                this->action = 3;
                func_00277C90((Battle277C90Object4*)this, (Battle277C90Object5*)this->target, 3);
            }
            else
            {
                action_step++;
            }
        }

        break;
    case 6:
        if (update_cliff_attack_chain(this) == 0)
        {
            break;
        }

        return;
    }

    this->BattlePlayerActor::update_attack();
}

class Battle2B2050Object;
struct Battle2BF720Object2;
struct Battle2DEF80Object;
class BattleActor;
class BattleEffect;
struct BattleIndexedData;

struct BattlePartSet;
class BattlePlayerActor;

class Battle2DF130Object2;
struct Battle2DF130Object4;
struct Battle2DF310Object;
struct Battle2DF310Object7;
struct Battle2DF5C0Object2;
struct Battle2DF5C0Object3;
class Battle2DF7D0Object2;
class Battle2DF7D0Object4;
struct Battle2DF7D0Object5;
struct Battle2E0040Object2;
class Battle2E0040Object5;
class Battle2E0520Object5;
class Battle2E0CF0Object5;
class Battle2E18D0Object4;
class Battle2E1EB0Object5;
struct Battle3AB000Object2;

extern u8 D_161070[];
extern float D_3DD668[];
extern float D_3DD670[];
extern float D_3DD678[];
extern float D_3DD680[];
extern u8 D_3E0D98[];
extern u8 D_3E0DA0[];

float func_004CCBE0(void* object0, void* object1);

/** @brief Run the battle skill in use, unless it was canceled into another one. */
void BattleCliffActor::update_ability()
{
    if (can_cancel == 0 || !check_ability_cancel((Battle278710Object4*)this, 0))
    {
        switch (ability)
        {
        case 0x34:
            update_cliff_might_discharge((Battle2DE3D0Object3*)this);
            return;
        case 0x35:
            update_cliff_hammer_of_might((Battle2E0040Object5*)this);
            return;
        case 0x36:
            update_cliff_burst_tackle((Battle2DF7D0Object4*)this);
            return;
        case 0x37:
            update_cliff_current_knuckle((Battle2DCCA0Object3*)this);
            return;
        case 0x38:
            update_cliff_aerial_raid((Battle2DB2C0Object5*)this);
            return;
        case 0x39:
            update_cliff_flash_chariot((Battle2E0520Object5*)this);
            return;
        case 0x3A:
            update_cliff_been_bugger((Battle2E0CF0Object5*)this);
            return;
        case 0x3B:
            update_cliff_acrobat_locus((Battle2DC080Object3*)this);
            return;
        case 60:
            update_cliff_infinity_arts((Battle2E1EB0Object5*)this);
            return;
        case 0x3D:
            update_cliff_max_extension((Battle2E18D0Object4*)this);
            break;
        }
    }
}

/**
 * @brief Clean up after a battle skill that was interrupted, then do what every player character does on a state change.
 * @param self Actor to work on.
 * @param new_state State that begins.
 * @param old_state State that ends.
 */
void change_cliff_state(BattleCliffActor* self, u8 new_state, s32 old_state)
{
    if (self->ability_active != 0)
    {
        u32 state = new_state & 0xFF;

        if (state - 6 > 1 && state != 0x10)
        {
            if (self->cancel_buttons != 0 && state == 0xFF)
            {
                goto block_6;
            }
        }
        else
        {
        block_6:
            u8 ability = self->ability;

            switch (ability)
            {
            case 0x34:
                stop_cliff_might_discharge(self);
                break;
            case 0x35:
                stop_cliff_hammer_of_might(self);
                break;
            case 0x36:
                self->ability_active = 0;
                void* old_sequencer = (void*)(s32)self->sequencer;

                if (old_sequencer != 0)
                {
                    schedule_sequencer_release(g_battle->app->sequencers, old_sequencer, 3);
                    self->sequencer = 0;
                }

                BattleEffect* effect = self->skill_effect.object;

                if (effect != 0)
                {
                    bool is_loaded = self->skill_effect.is_registered();

                    if (is_loaded != 0)
                    {
                        effect->advances_motion = 1;
                        battle_set_part_frame(&effect->part_set, 27.0f);
                    }

                    self->skill_effect.object = 0;
                }

                break;
            case 0x37:
                stop_cliff_current_knuckle(self);
                break;
            case 0x38:
                stop_cliff_aerial_raid(self);
                break;
            case 0x39:
                stop_cliff_flash_chariot(self);
                break;
            case 0x3A:
                stop_cliff_been_bugger(self);
                break;
            case 0x3B:
                stop_cliff_acrobat_locus(self);
                break;
            case 60:
                stop_cliff_infinity_arts(self);
                break;
            case 0x3D:
                stop_cliff_max_extension(self);
                break;
            default:
                self->ability_active = 0;
                void* running_sequencer = (void*)(s32)self->sequencer;

                if (running_sequencer != 0)
                {
                    schedule_sequencer_release(g_battle->app->sequencers, running_sequencer, 3);
                    self->sequencer = 0;
                }

                break;
            }
        }
    }

    update_player_on_state_change((Battle276C80Actor*)self, new_state, old_state);
}

/**
 * @brief Show a burst at the given position while Burst Tackle runs.
 * @param context Position of the burst.
 */
void BattleCliffActor::func_slot30(void* context)
{
    u8* actor = (u8*)this;

    if (actor[0xCD1] != 0)
    {
        if (actor[0xCDF] == 0x36)
        {
            create_tackle_burst(actor, (Battle2DF130Object4*)context);
        }
    }
}

struct Battle2DEEA0Object
{
    s32 unk00;
    u8 unk04[0x660];
    float unk664;
    u8 unk668[0x34];
    float unk69c;
    u8 unk6a0[0x2820];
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
 * @brief Construct Cliff with no running effects and his own walking speed.
 * @param self Actor to work on.
 * @return The actor.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* construct_cliff_actor(Battle2DEEA0Object* self)
{
    func_0027AE10((Battle27AE10Object2*)self);
    self->unk00 = (s32)D_161070;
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
    self->unk69c = 10.0f;
    self->unk664 = 0.75f;
    return self;
}
