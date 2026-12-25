#include "overlays/3454-00/skills/roger.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/characters/ally_plan.h"
#include "overlays/3454-00/characters/base_polygon.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_element2.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_actions.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/skills/cannon_shield.h"
#include "overlays/3454-00/skills/cannon_shield_object.h"
#include "overlays/3454-00/skills/heat_axe.h"
#include "overlays/3454-00/skills/heat_whip.h"
#include "overlays/3454-00/skills/last_ditch.h"
#include "overlays/3454-00/skills/piercing_claw.h"
#include "overlays/3454-00/skills/raging_helmet.h"
#include "overlays/3454-00/skills/star_fall.h"
#include "overlays/3454-00/skills/stream_attack.h"
#include "overlays/3454-00/skills/stream_attack_object.h"
#include "overlays/3454-00/skills/tri_funnel.h"
#include "overlays/3454-00/skills/turrell_mine.h"
#include "overlays/3454-00/system/battle_setup.h"

class Battle2B2050Object;
struct Battle2BF720Object2;
class BattleActor;
class BattleEffect;
class LibTransform;

struct BattleIndexedDataBlock;
struct BattlePartSet;
class BattlePlayerActor;

struct Battle2C5C50Object2;
class Battle2C80E0Object5;
class Battle2C86F0Object3;
class Battle2C9920Object11;
class Battle2CA9D0Object4;
struct Battle3ADD30Object;
struct Battle3B5870Object;

extern u8 D_160350[];
extern u8 D_3E0988[];
extern u8 D_3E0998[];
extern u8 D_3E09A8[];
extern u8 D_3E09B0[];

u32 func_0010CF80();

float func_004CCBE0(void* object0, void* object1);

/** @brief Update the ability Roger is using, unless the player cancels it into another one. */
void BattleRogerActor::update_ability()
{
    if (can_cancel == 0 || !check_ability_cancel((Battle278710Object4*)this, 0))
    {
        switch (ability)
        {
        case 0x55:
            update_heat_axe_skill(this);
            return;
        case 0x56:
            update_turrell_mine_skill((Battle2C40C0Object5*)this);
            return;
        case 0x57:
            update_heat_whip_skill((Battle2C4B60Object5*)this);
            return;
        case 0x58:
            update_stream_attack_skill((Battle2C9920Object11*)this);
            return;
        case 0x59:
            update_piercing_claw_skill((Battle2C86F0Object3*)this);
            return;
        case 90:
            update_last_ditch_skill((Battle2BF720Object5*)this);
            return;
        case 0x5B:
            update_raging_helmet_skill(this);
            return;
        case 0x5C:
            update_tri_funnel(this);
            return;
        case 0x5D:
            update_cannon_shield_skill((Battle2C80E0Object5*)this);
            return;
        case 0x5E:
            update_star_fall_skill((Battle2CA9D0Object4*)this);
            break;
        }
    }
}

/**
 * @brief Make an actor spin when Roger's long heavy attack hits it from behind.
 * @param self Roger.
 * @param target Actor that was hit.
 * @param unused Unused.
 * @param unused2 Unused.
 * @param hp_damage HP damage.
 * @param mp_damage MP damage.
 * @param is_ignored Nonzero to ignore the hit.
 */
void record_roger_damage_dealt(BattleRogerActor* self, void* target, s32 unused, s32 unused2, s32 hp_damage, s32 mp_damage, s32 is_ignored)
{
    if (self->action == 8 && is_ignored == 0)
    {
        if (hp_damage <= 0)
        {
            if (mp_damage > 0)
            {
                goto block_5;
            }
        }
        else
        {
        block_5:

            if (!battle_actor_is_down((BattleActor*)target) && !get_actor_disable_flags((BattleActor*)target) &&
                !(battle_get_angle_to((Battle3AD460Object*)target, (Battle3AD460Object2*)self) < 2.3561945f) &&
                !get_actor_disable_flags((BattleActor*)target) && g_battle->status->phase < 5)
            {
                spin_actor((BattleActor*)target, 5.0f, 0.6981317f);
            }
        }
    }

    record_failed_player_hit(self, (Battle286650Object*)target, unused, unused2, hp_damage, mp_damage, is_ignored);
}

/**
 * @brief Update the heavy attack from a distance: turn to the target and rush at it.
 * @param self Roger.
 */
void update_roger_long_heavy_attack(BattleRogerActor* self)
{
    FieldVec4A position;
    FieldVec4A target_position;
    FieldVec4A forward;
    FieldVec4A angles;
    FieldVec4A velocity;
    FieldVec4A zero;

    switch (self->action_step)
    {
    case 0:
        if (!(battle_get_part_frame((BattlePartSet*)((void*)((s32)self + 0x1F0))) < 110.0f))
        {
            battle_actor_turn_to_actor(self, self->target, 0.2f);
            self->action_step++;
        }

        break;
    case 1:
        if (!(battle_get_part_frame((BattlePartSet*)((void*)((s32)self + 0x1F0))) < 122.0f))
        {
            self->rush_timer = 8.0f;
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
        turn_direction_toward(&position, &target_position, (Battle3ADD30Object*)&forward, 0.08726646f, 0);
        clear_vector((LibVector4*)&angles);
        angles.w = 1.0f;
        func_004CEE30(&angles, &forward, 0.0f);
        lib_quaternion_from_euler((FieldVec4B*)&self->rotation, (float*)&angles);
        float speed = vector_distance(&position, &target_position);
        speed /= self->rush_timer;
        speed = ee_min(speed, 50.0f);
        vu0_scale_xyz(&velocity, &forward, speed);
        knock_back_actor((Battle2928D0Object2*)self, (Battle2928D0Object3*)&velocity, 0, 1);
        float timer = self->rush_timer - g_frame_ticks;
        self->rush_timer = timer;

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

struct Battle2C5350Object2
{
    u8 unk00[0x60];
    u8 unk60[48];
    u8 unk90[352];
    u8 unk1f0[872];
    u8 unk558;
    u8 unk559[0x8];
    u8 unk561;
    u8 unk562[0xE];
    u8 unk570;
    u8 unk571;
    u8 unk572;
    u8 unk573;
    u8 unk574[0x614];
    void* unkb88;
    u8 unkb8c[0x2414];
    s32 unk2fa0;
    s16 unk2fa4;
    s16 unk2fa6;
    s32 unk2fa8;
};

struct Battle2C5350Object4
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    Battle2C5350Object2* unk20;
    Battle2C5350Object2* unk24;
    s16 unk28;
    s16 unk2a;
    s32 unk2c;
    s8 unk30;
    u8 unk31[0x7];
};

struct Battle2C5350Object3
{
    u8 unk00[0x8];
};

/**
 * @brief Update the close light attack and its heavy variant, which can follow each other as long as the buttons are pressed.
 * @param self Roger.
 * @return Nonzero if another action was started.
 */
s32 update_roger_light_chain(Battle2C5350Object2* self)
{
    Battle2C5350Object3 records;
    Battle2C5350Object4 settings;
    u8 next_action;

    if (self->unk561 == 0)
    {
        u8 step = self->unk570;

        if (step == 0)
        {
            self->unk570 = step + 1;
            set_indexed_data((CachedDescriptorF2520*)((void*)&records),
                             (BattleIndexedDataBlock*)((void*)((BattleState*)g_battle)->app->characters->files[self->unk558]));
            settings.unk1c = 0;
            settings.unk18 = 0;
            settings.unk10 = 0;
            settings.unk14 = 0;
            settings.unk00 = (s32)&records;
            settings.unk04 = 0x1B;
            settings.unk08 = 0x1C;
            settings.unk0c = (s32)self->unk60;
            settings.unk30 = 0;
            settings.unk14 = (s32)self->unk90;
            settings.unk20 = self;
            settings.unk24 = self;
            s32 effect = (s32)create_effect_from_settings((Battle3AC3F0Object5*)&settings);

            if (effect != 0)
            {
                self->unk2fa6 = settings.unk2a;
                self->unk2fa4 = settings.unk28;
                self->unk2fa8 = settings.unk2c;
            }

            self->unk2fa0 = effect;
        }
    }

    if (self->unk571 == 0 && self->unk572 == 0 && !(battle_get_part_frame((BattlePartSet*)((void*)self->unk1f0)) < 20.0f))
    {
        if (func_003AC860((BattleActor*)self) != 0)
        {
            if (check_chain_input((BattlePlayerActor*)((void*)self), (s32)0, (s32)0, (s32)1) != 0)
            {
                self->unk571 = 1;
            }
            else if (check_chain_input((BattlePlayerActor*)((void*)self), (s32)10, (s32)0, (s32)2) != 0)
            {
                self->unk572 = 1;
            }
        }
        else
        {
            if (self->unk573 == 0)
            {
                if ((func_0010CF80() & 0xFF) <= 0x7F)
                {
                    self->unk573 = 1;
                }
                else
                {
                    self->unk573 = 2;
                }
            }
            else if (self->unk573 == 1 && check_chain_input((BattlePlayerActor*)((void*)self), (s32)0, (s32)0, (s32)1) != 0)
            {
                self->unk571 = 1;
            }
            else if (self->unk573 == 2 && check_chain_input((BattlePlayerActor*)((void*)self), (s32)10, (s32)0, (s32)2) != 0)
            {
                self->unk572 = 1;
            }
        }
    }

    bool can_go_on = 0;

    if (self->unk561 == 0)
    {
        if (battle_part_is_finished((BattlePartSet*)self->unk1f0))
        {
            self->unk2fa0 = 0;
            can_go_on = 1;
        }
    }
    else if (!(battle_get_part_frame((BattlePartSet*)((void*)self->unk1f0)) < 80.0f) && !battle_actor_is_down((BattleActor*)self->unkb88) &&
             !is_out_of_battle((const BattleObjectB84*)self->unkb88))
    {
        can_go_on = 1;
    }

    if (can_go_on && !battle_actor_is_down((BattleActor*)self->unkb88) && !is_out_of_battle((const BattleObjectB84*)self->unkb88))
    {
        bool goes_on = 0;

        if (self->unk571 != 0)
        {
            goes_on = 1;
            next_action = 0;
        }
        else if (self->unk572 != 0)
        {
            goes_on = 1;
            next_action = 10;
        }

        if (goes_on)
        {
            self->unk570 = 0;
            self->unk571 = 0;
            self->unk572 = 0;
            self->unk573 = 0;
            self->unk561 = next_action;

            if (func_00277C90((Battle277C90Object4*)self, (Battle277C90Object5*)self->unkb88, next_action & 0xFF) != 0)
            {
                battle_actor_turn_to_actor((BattleActor*)((void*)self), (BattleActor*)((void*)self->unkb88), (float)0.1f);

                if ((u8)next_action == 10)
                {
                    func_002709E0((BattleEffectBody*)self, (s32)1, (s32)0);
                }
                else
                {
                    func_002709E0((BattleEffectBody*)self, (s32)0, (s32)0);
                }

                return 1;
            }
        }
    }

    return 0;
}

/** @brief Update the attack Roger is using, unless the player cancels it into an ability. */
void BattleRogerActor::update_attack()
{
    u8 action = this->action;

    if (0 <= action && action <= 5 && check_ability_cancel((Battle278710Object4*)this, 4) != 0)
    {
        can_cancel = 1;
        return;
    }

    switch (this->action)
    {
    case 0xC:
        update_dash_attack_loop(this, 10.0f, 12.0f);
        break;
    case 0xD:
        if (can_cancel != 0 && check_ability_cancel((Battle278710Object4*)this, 0))
        {
            return;
        }

        break;
    case 0:
    case 10:
        if (update_roger_light_chain((Battle2C5350Object2*)this) != 0)
        {
            return;
        }

        break;
    case 8:
        update_roger_long_heavy_attack(this);
        break;
    }

    this->BattlePlayerActor::update_attack();
}

/**
 * @brief Stop the running ability and the effect of the attack when Roger changes his state.
 * @param self Roger.
 * @param new_state State to enter.
 * @param previous_state State to leave.
 */
void change_roger_state(BattleRogerActor* self, u8 new_state, s32 previous_state)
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
            case 0x55:
                stop_heat_axe(self);
                break;
            case 0x56:
                stop_turrell_mine(self);
                break;
            case 0x57:
                stop_heat_whip(self);
                break;
            case 0x58:
                stop_stream_attack(self);
                break;
            case 0x59:
                stop_piercing_claw(self);
                break;
            case 90:
                self->ability_active = 0;
                void* sequencer = self->sequencer;

                if (sequencer != 0)
                {
                    schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
                    self->sequencer = 0;
                }

                Battle2BF720Object2* effect = (Battle2BF720Object2*)self->ability_effect.object;

                if (effect != 0)
                {
                    bool is_loaded = self->ability_effect.is_registered();

                    if (is_loaded)
                    {
                        effect->unk3a9 = 1;
                        effect->unk360 = 0x3D124925;
                    }

                    self->ability_effect.object = 0;
                    self->ability_effect.pool = -1;
                    self->ability_effect.slot = -1;
                    self->ability_effect.serial = -1;
                }

                break;
            case 0x5B:
                stop_raging_helmet(self);
                break;
            case 0x5C:
                break;
            case 0x5D:
                stop_cannon_shield(self);
                break;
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

    if ((previous_state & 0xFF) == 5)
    {
        Battle2BF720Object2* attack_effect = self->attack_effect;

        if (attack_effect != 0)
        {
            bool is_loaded2 = battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, self->attack_effect_pool, self->attack_effect_slot,
                                                      self->attack_effect_serial);

            if (is_loaded2)
            {
                attack_effect->unk3a9 = 1;
                attack_effect->unk360 = 0x3D124925;
            }

            self->attack_effect = 0;
            self->attack_effect_pool = -1;
            self->attack_effect_slot = -1;
            self->attack_effect_serial = -1;
        }
    }

    update_player_on_state_change((Battle276C80Actor*)self, new_state, previous_state);
}

/** @brief Update Roger, drop his mines and count down the abilities that go on without him. */
void BattleRogerActor::update()
{
    if (unk544_bits.is_countered != 0 && (this->BattlePlayerActor::update(), (g_battle->status->pause_flags & 0x13) == 0) && ability_active != 0)
    {
        switch (ability)
        {
        case 0x56:
            drop_turrell_mines((Battle2C3D50Object3*)this);
            break;
        case 0x5C:
            float timer = unkcc0 + g_frame_ticks;
            unkcc0 = timer;

            if (!(timer < tri_funnel_duration))
            {
                ability_active = 0;
                unkcda = 0;
                return;
            }

            break;
        case 0x5E:
            float timer2 = unkcc0 + g_frame_ticks;
            unkcc0 = timer2;

            if (!(timer2 < 495.0f))
            {
                ability_active = 0;
                unkcda = 0;
            }

            break;
        }
    }
}

/** @brief Find the joints of the model and the two shapes of the axe. */
void BattleRogerActor::on_model_created()
{
    find_model_joints((Battle2A1390Object4*)this);
    axe_shapes[0] = (void*)func_00473940(model, (const char*)D_3E0988);
    axe_shapes[1] = (void*)func_00473940(model, (const char*)D_3E0998);
}

struct Battle2C5B80Object2
{
    s32 unk00;
    u8 unk04[0x8];
};

struct Battle2C5B80Object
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
    s32 unk2ef0;
    s32 unk2ef4;
    Battle2C5B80Object2 unk2ef8[10];
    s32 unk2f70;
    u8 unk2f74[0x8];
    s32 unk2f7c;
    u8 unk2f80[0x8];
    s32 unk2f88;
    u8 unk2f8c[0x8];
    s32 unk2f94;
    u8 unk2f98[0x8];
    s32 unk2fa0;
    u8 unk2fa4[0x3C];
    s8 unk2fe0;
};

/**
 * @brief Create Roger with no running effects.
 * @param self Actor to set up.
 * @return The actor.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_002C5B80(Battle2C5B80Object* self)
{
    func_0027AE10((Battle27AE10Object2*)self);
    self->unk00 = (s32)D_160350;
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

    for (s32 i = 0; i < 10; i++)
    {
        self->unk2ef8[i].unk00 = 0;
    }

    self->unk2f70 = 0;
    self->unk2f7c = 0;
    self->unk2f88 = 0;
    self->unk2f94 = 0;
    self->unk2fa0 = 0;
    self->unk2ef0 = 0;
    self->unk2ef4 = 0;
    self->unk2fe0 = 0;
    return self;
}
