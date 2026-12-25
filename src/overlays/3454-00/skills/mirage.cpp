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
 * @param self Actor to work on.
 * @return Whether another attack was started.
 */
u8 update_mirage_attack_chain(BattleMirageActor* self)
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

struct Battle2EDAA0Object2
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x180];
    u8 unk1f0[881];
    u8 unk561;
    u8 unk562[0xE];
    u8 unk570;
    u8 unk571[0x617];
    BattleActor* unkb88;
    u8 unkb8c[0x6C];
    Battle2EDAA0Object* unkbf8[54];
    u8 unkcd0;
};

struct Battle2EDAA0Object
{
    u8 unk00[0x1C];
    s16 unk1c;
    s16 unk1e;
};

/**
 * @brief Run Mirage's normal attacks. It sets the knockback of attacks with two hits and switches to a high attack when the target is above her.
 */
void BattleMirageActor::update_attack()
{
    Battle2EDAA0Object2* self = (Battle2EDAA0Object2*)this;
    FieldVec4A position;
    FieldVec4A target_position;
    u8 action = self->unk561;

    if (0 <= action && action <= 5 && check_ability_cancel((Battle278710Object4*)self, 4) != 0)
    {
        self->unkcd0 = 1;
        return;
    }

    switch (action)
    {
    case 0xC:
        update_dash_attack_loop((BattlePlayerActor*)self, 26.0f, 28.0f);
        break;
    case 0xD:
        if (self->unkcd0 != 0 && check_ability_cancel((Battle278710Object4*)self, 0))
        {
            return;
        }

        switch (self->unk570)
        {
        case 0:
            Battle2EDAA0Object* dash_data = self->unkbf8[self->unk561];
            dash_data->unk1c = 0xF;
            dash_data->unk1e = 20;
            self->unk570++;
            break;
        case 1:
            if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < 40.0f))
            {
                Battle2EDAA0Object* dash_end_data = self->unkbf8[self->unk561];
                dash_end_data->unk1c = 0x2D;
                dash_end_data->unk1e = 0x4B;
                self->unk570++;
            }

            break;
        }

        break;
    case 2:
        switch (self->unk570)
        {
        case 0:
            Battle2EDAA0Object* knee_data = self->unkbf8[self->unk561];
            knee_data->unk1c = 20;
            knee_data->unk1e = 0x23;
            self->unk570++;
            break;
        case 1:
            if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < 20.0f))
            {
                Battle2EDAA0Object* knee_end_data = self->unkbf8[self->unk561];
                knee_end_data->unk1c = 40;
                knee_end_data->unk1e = 0xF;
                self->unk570++;
            }

            break;
        }

        break;
    case 3:
        switch (self->unk570)
        {
        case 0:
            Battle2EDAA0Object* kick_data = self->unkbf8[self->unk561];
            kick_data->unk1c = 0xF;
            kick_data->unk1e = 0x2D;
            self->unk570++;
            break;
        case 1:
            if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < 15.0f))
            {
                Battle2EDAA0Object* kick_end_data = self->unkbf8[self->unk561];
                kick_end_data->unk1c = 40;
                kick_end_data->unk1e = 60;
                self->unk570++;
            }

            break;
        }

        break;
    case 0:
    case 1:
        if (self->unk570 == 0)
        {
            position = self->unk60;
            target_position = self->unkb88->position;

            if (!(position.y - target_position.y < 150.0f))
            {
                self->unk561 = 3;
                func_00277C90((Battle277C90Object4*)self, (Battle277C90Object5*)self->unkb88, 3);
            }
            else
            {
                self->unk570++;
            }
        }

        break;
    case 6:
        if (update_mirage_attack_chain((BattleMirageActor*)self) == 0)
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
            update_mirage_might_discharge(this);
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
            update_mirage_crescent_locus(this);
            return;
        case 0x7F:
            update_mirage_triple_kick(this);
            break;
        }
    }
}

/**
 * @brief Stop the battle skill early and fade out its effect, if the effect has not gone past a frame.
 * @param self Actor to work on.
 * @param last_frame Frame up to which the effect still fades, or a negative value for any frame.
 */
void stop_mirage_skill(BattleMirageActor* self, float last_frame)
{
    self->ability_active = 0;
    void* sequencer = (void*)(s32)self->sequencer;

    if (sequencer != 0)
    {
        schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
        self->sequencer = 0;
    }

    if (g_battle->status->phase <= 5)
    {
        Battle2CBCA0Object* effect = (Battle2CBCA0Object*)self->skill_effect.object;

        if (effect != 0)
        {
            bool is_loaded = self->skill_effect.is_registered();

            if (is_loaded != 0)
            {
                if (!(last_frame < 0.0f))
                {
                    if (battle_get_part_frame((BattlePartSet*)effect->unk1f0) < last_frame)
                    {
                        effect->unk3a9 = 1;
                        effect->unk360 = 0x3D124925;
                    }
                }
                else
                {
                    effect->unk3a9 = 1;
                    effect->unk360 = 0x3D124925;
                }
            }

            self->skill_effect.object = 0;
            self->skill_effect.pool = -1;
            self->skill_effect.slot = -1;
            self->skill_effect.serial = -1;
        }
    }
    else
    {
        self->skill_effect.object = 0;
    }
}

/**
 * @brief Clean up after a battle skill that was interrupted, then do what every player character does on a state change.
 * @param self Actor to work on.
 * @param new_state State that begins.
 * @param old_state State that ends.
 */
void change_mirage_state(BattleMirageActor* self, u8 new_state, s32 old_state)
{
    if (self->ability_active != 0 &&
        ((u32)((new_state & 0xFF) - 6) <= 1 || (new_state & 0xFF) == 0x10 || (self->cancel_buttons != 0 && (new_state & 0xFF) == 0xFF)))
    {
        switch (self->ability)
        {
        case 0x77:
            stop_mirage_hammer_of_might(self);
            break;
        case 0x79:
            stop_mirage_skill(self, 77.0f);
            break;
        case 0x7A:
            stop_mirage_aerial_raid(self);
            break;
        case 0x7B:
            stop_mirage_blazing_cannon(self);
            break;
        case 0x7E:
            stop_mirage_skill(self, 50.0f);
            break;
        default:
            stop_mirage_skill(self, -1.0f);
            break;
        }
    }

    update_player_on_state_change((Battle276C80Actor*)self, new_state, old_state);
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
            show_mirage_blazing_cannon_hit((BattleMirageActor*)actor, (Battle2EB1B0Object*)context);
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
