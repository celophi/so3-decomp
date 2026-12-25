#include "overlays/3454-00/skills/peppita.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/battle_stage.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_actions.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/skills/beyond_lure.h"
#include "overlays/3454-00/skills/doqun_blast.h"
#include "overlays/3454-00/skills/dream_combo.h"
#include "overlays/3454-00/skills/dream_combo_object.h"
#include "overlays/3454-00/skills/fairy_arts.h"
#include "overlays/3454-00/skills/fairy_arts_object.h"
#include "overlays/3454-00/skills/frozen_dagger.h"
#include "overlays/3454-00/skills/souffle_dance.h"

class Battle2B2050Object;
struct Battle2BCB50Object;
class BattleActor;
class BattleGeneralAttack;
struct BattleIndexedData;
class LibTransform;

struct BattlePartSet;
class BattlePlayerActor;

struct Battle265660Object3;
struct Battle272A10Object;
struct Battle272C90Object;
struct Battle2AAA10Object;
struct Battle2BA870Object2;
class Battle2BABD0Object;
class Battle2BABD0Object7;
class Battle2BADB0Object;
struct Battle2BADB0Object6;
class Battle2BADB0Object7;
class Battle2BDAC0Object4;
class Battle2BE9F0Object4;
struct Battle3AD460Object;
struct Battle3AD460Object2;
struct Battle3ADD30Object;
struct Battle3C8350Object;
struct Battle3C8640Object;

extern u8 D_15FDD0[];
extern const u8 D_3E07B8[];
extern u8 D_3E07C0[];
extern u8 D_3E07D0[];

u32 func_0010CF80();

float func_004CCBE0(void* object0, void* object1);

/** @brief Update the ability Peppita is using, unless the player cancels it into another one. */
void BattlePeppitaActor::update_ability()
{
    if (can_cancel == 0 || !check_ability_cancel((Battle278710Object4*)this, 0))
    {
        switch (ability)
        {
        case 0x60:
            update_frozen_dagger_skill((Battle2B9A60Object2*)this);
            return;
        case 100:
        case 0x63:
        case 0x62:
        case 0x61:
            update_souffle_dance_skill((Battle2B7DA0Object4*)this);
            return;
        case 0x65:
            update_fairy_arts_skill((Battle2BDAC0Object4*)this);
            return;
        case 0x66:
            update_beyond_lure_skill(this);
            return;
        case 0x67:
            update_doqun_blast(this);
            return;
        case 0x68:
            func_002BEFF0(this);
            return;
        case 0x69:
            update_dream_combo_skill((Battle2BE9F0Object4*)this);
            break;
        }
    }
}

void turn_direction_toward(void* self, void* object, Battle3ADD30Object* object2, s32 value, float amount);

/**
 * @brief Update the light attack from a distance: turn to the target and rush at it.
 * @param actor Peppita.
 */
void update_peppita_long_light_attack(void* actor)
{
    FieldVec4A position;
    FieldVec4A target_position;
    FieldVec4A forward;
    FieldVec4A angles;
    FieldVec4A velocity;
    FieldVec4A zero;
    BattlePeppitaActor* self = (BattlePeppitaActor*)actor;

    switch (self->action_step)
    {
    case 0:
        if (!(battle_get_part_frame((BattlePartSet*)((void*)((s32)self + 0x1F0))) < 41.0f))
        {
            battle_actor_turn_to_actor(self, self->target, 0.1f);
            self->action_step++;
        }

        break;
    case 1:
        if (!(battle_get_part_frame((BattlePartSet*)((void*)((s32)self + 0x1F0))) < 90.0f))
        {
            self->step_timer = 5.0f;
            self->action_step++;
            return;
        }

        break;
    case 2:
        position = self->position;
        target_position = self->target->position;
        target_position.y = 0.0f;
        position.y = 0.0f;
        func_004CCBE0(&self->rotation, &forward);
        turn_direction_toward(&position, &target_position, (Battle3ADD30Object*)&forward, 0, 0.08726646f);
        clear_vector((LibVector4*)&angles);
        angles.w = 1.0f;
        func_004CEE30(&angles, &forward, 0.0f);
        lib_quaternion_from_euler((FieldVec4B*)&self->rotation, (float*)&angles);
        float speed = vector_distance(&position, &target_position);
        speed -= 50.0f + self->target->radius;
        speed /= self->step_timer;
        speed = ee_min(speed, 60.0f);
        vu0_scale_xyz(&velocity, &forward, speed);
        knock_back_actor((Battle2928D0Object2*)self, (Battle2928D0Object3*)&velocity, 0, 1);
        float timer = self->step_timer - g_frame_ticks;
        self->step_timer = timer;

        if (timer <= 0.0f)
        {
            self->action_step++;
            return;
        }

        break;
    case 3:
        clear_vector((LibVector4*)&zero);
        knock_back_actor((Battle2928D0Object2*)self, (Battle2928D0Object3*)&zero, 0, 1);
        self->action_step++;
        break;
    }
}

/**
 * @brief Turn a close attack into its counter version when the target faces Peppita and is attacking. She cannot be hit for a while then.
 * @param self Peppita.
 */
void start_peppita_counter(BattlePeppitaActor* self)
{
    if (self->action_step == 0)
    {
        BattleActor* target = self->target;
        s32 target_state = target->state;

        if (target_state != 5)
        {
            if (target_state == 0xC)
            {
                goto block_4;
            }

            goto block_11;
        }

    block_4:

        if (battle_get_angle_to((Battle3AD460Object*)target, (Battle3AD460Object2*)self) <= 0.43633232f)
        {
            if (self->action == 0)
            {
                self->action = 3;
                func_00277C90((Battle277C90Object4*)self, (Battle277C90Object5*)self->target, 3);

                if (self->brief_invincibility_timer < 60.0f)
                {
                    self->brief_invincibility_timer = 60.0f;
                    self->unk546_bits.overrides_silent_hit = 0;
                }
            }
            else
            {
                self->action = 9;
                func_00277C90((Battle277C90Object4*)self, (Battle277C90Object5*)self->target, 9);

                if (self->brief_invincibility_timer < 120.0f)
                {
                    self->brief_invincibility_timer = 120.0f;
                    self->unk546_bits.overrides_silent_hit = 0;
                }
            }

            return;
        }

    block_11:
        self->action_step++;
    }
}

/** @brief Update the attack Peppita is using, unless the player cancels it into an ability. */
void BattlePeppitaActor::update_attack()
{
    u8 action = this->action;

    if (0 <= action && action <= 5 && check_ability_cancel((Battle278710Object4*)this, 4) != 0)
    {
        can_cancel = 1;
        return;
    }

    u8 current_action = this->action;

    switch (current_action)
    {
    case 0xC:
        update_dash_attack_loop(this, 24.0f, 26.0f);
        break;
    case 0xD:
        if (can_cancel != 0 && check_ability_cancel((Battle278710Object4*)this, 0))
        {
            return;
        }

        break;
    case 0:
    case 6:
        start_peppita_counter(this);
        break;
    case 3:
        switch (action_step)
        {
        case 0:
            BattleActionData* attack_data = action_data[current_action];
            attack_data->down_chance = 0xFF;
            attack_data->knockback_forward = 0x19;
            attack_data->knockback_up = 40;
            action_step++;
            break;
        case 1:
            if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < 61.0f))
            {
                BattleActionData* attack_data2 = action_data[this->action];
                attack_data2->down_chance = 0xFF;
                attack_data2->knockback_forward = 0x19;
                attack_data2->knockback_up = 70;
                action_step++;
            }

            break;
        }

        break;
    case 2:
        update_peppita_long_light_attack(this);
        break;
    }

    this->BattlePlayerActor::update_attack();
}

struct Battle2BA870Object4
{
    Battle2BA870Object2* unk00;
    u8 unk04[0x4];
};

struct Battle2BA870Object
{
    u8 unk00[0x34];
    Battle2BA870Object4 unk34[12];
    u8 unk94[0x1];
    s8 unk95;
    u8 unk96[0x2CA];
    s32 unk360;
    u8 unk364[0x45];
    s8 unk3a9;
};

struct Battle2BA870Object2
{
    u8 unk00[0x49F];
    s8 unk49f;
};

/**
 * @brief Stop the running ability when Peppita changes her state.
 * @param self Peppita.
 * @param new_state State to enter.
 * @param previous_state State to leave.
 */
void change_peppita_state(BattlePeppitaActor* self, u8 new_state, s32 previous_state)
{
    if (self->ability_active != 0)
    {
        s32 state = new_state & 0xFF;

        if ((u32)(state - 6) > 1 && state != 0x10)
        {
            if (self->cancel_buttons != 0 && state == 0xFF)
            {
                goto block_6;
            }
        }
        else
        {
        block_6:

            switch (self->ability)
            {
            case 0x60:
                self->ability_active = 0;
                void* sequencer = self->sequencer;

                if (sequencer != 0)
                {
                    schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
                    self->sequencer = 0;
                }

                Battle2BA870Object* daggers = (Battle2BA870Object*)self->ability_effect.object;

                if (daggers != 0)
                {
                    bool is_loaded = self->ability_effect.is_registered();

                    if (is_loaded)
                    {
                        daggers->unk95 = 1;

                        for (s32 i = 0; i < 4; i++)
                        {
                            Battle2BA870Object2* dagger = daggers->unk34[i].unk00;

                            if (dagger != 0)
                            {
                                dagger->unk49f = 1;
                            }
                        }
                    }

                    self->ability_effect.object = 0;
                    self->ability_effect.pool = -1;
                    self->ability_effect.slot = -1;
                    self->ability_effect.serial = -1;
                }

                break;
            case 100:
            case 0x63:
            case 0x62:
            case 0x61:
                stop_souffle_dance(self);
                break;
            case 0x65:
                stop_fairy_arts(self);
                break;
            case 0x66:
                stop_beyond_lure((Battle2BADB0Object7*)self);
                break;
            case 0x69:
                stop_dream_combo(self);
                break;
            case 0x68:
                if (g_battle->status->phase <= 5)
                {
                    Battle2BA870Object* effect = (Battle2BA870Object*)self->ability_effect.object;

                    if (effect != 0)
                    {
                        bool is_loaded2 = self->ability_effect.is_registered();

                        if (is_loaded2)
                        {
                            effect->unk3a9 = 1;
                            effect->unk360 = 0x3D124925;
                        }
                    }
                }

                self->ability_effect.object = 0;
            default:
                self->ability_active = 0;
                void* sequencer2 = self->sequencer;

                if (sequencer2 != 0)
                {
                    schedule_sequencer_release(g_battle->app->sequencers, sequencer2, 3);
                    self->sequencer = 0;
                }

                break;
            }
        }
    }

    update_player_on_state_change((Battle276C80Actor*)self, new_state, previous_state);
}

/** @brief Update Peppita, and pull the lure back when the battle ends. */
void BattlePeppitaActor::update()
{
    if (unk544_bits.is_countered != 0)
    {
        if (is_lure_out != 0 && g_battle->status->phase >= 7)
        {
            reset_beyond_lure((Battle2BABD0Object7*)this);
        }

        this->BattlePlayerActor::update();
    }
}

/** @brief Find the joints of the model and the tip of the cord. */
void BattlePeppitaActor::on_model_created()
{
    N57Owner2F24* self = (N57Owner2F24*)this;
    find_model_joints((Battle2A1390Object4*)this);
    self->unk2f24 = func_473390(self->unk50, D_3E07B8);
}

struct Battle2BAB50Object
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
    u8 unk2ef0[0x3C];
    s8 unk2f2c;
};

/**
 * @brief Create Peppita with no running effects.
 * @param self Actor to set up.
 * @return The actor.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_002BAB50(Battle2BAB50Object* self)
{
    func_0027AE10((Battle27AE10Object2*)self);
    self->unk00 = (s32)D_15FDD0;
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
    self->unk2f2c = 0;
    return self;
}
