#include "overlays/3253-00/skills/last_ditch.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_element.h"
#include "overlays/3253-00/characters/character_element2.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/player_character.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/general_attack_object.h"
#include "overlays/3253-00/effects/status_effect.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/skills/roger.h"
#include "overlays/3253-00/skills/star_fall.h"
#include "overlays/3253-00/skills/tri_funnel.h"
#include "overlays/3253-00/system/battle_setup.h"
#include "overlays/3253-00/skills/skill_inlines.h"

struct Battle2BF390Object
{
    u8 unk00[0x5D0];
    FieldVec4A unk600;
    s32 unk610;
};

struct Battle2BF390Object2
{
    FieldVec4A unk00;
};

/**
 * @brief Hit an actor and remember it and the point of contact.
 * @param self Hit effect.
 * @param origin Position the hit comes from.
 * @param point Position of the contact.
 * @param hit_actor Actor that was hit.
 */
void hit_actor_with_last_ditch(Battle2BF390Object* self, void* origin, Battle2BF390Object2* point, void* hit_actor)
{
    apply_attack_window_hit((Battle3C7E70Object3*)self, origin, point, hit_actor);
    self->unk600 = point->unk00;
    self->unk610 = (s32)hit_actor;
}

class Battle2B2050Object;
class BattleActor;
struct BattleIndexedData;
class LibTransform;

struct BattlePartSet;
class BattlePlayerActor;

float func_004E7600(void* object0, void* object1);

/**
 * @brief Keep the hit effect in front of the attacker's head, and release it when the motion has passed the frame 245.
 */
void BattleLastDitchEffect::update()
{
    FieldVec4A position;

    if (!has_missing_bits(g_battle->status->pause_flags, effect_pause_mask))
    {
        func_003C38B0((Battle3C83D0Object6*)this);
        LibTransform* head_joint = (LibTransform*)((Battle2B2050Object*)((BattleActor*)attacker)->head_joint);

        if (!head_joint->matrix_ready)
        {
            head_joint->update_transform_matrix();
        }

        position.x = head_joint->transform.m[0][3];
        position.y = head_joint->transform.m[1][3];
        position.z = head_joint->transform.m[2][3];
        position.w = 1.0f;
        position.x += 50.0f * direction.x;
        position.z += 50.0f * direction.z;
        this->position = position;
        float frame = battle_get_part_frame((BattlePartSet*)part_set.parts);

        if (!(frame < 245.0f) && frame < 265.0f)
        {
            static_cast<BattleEffectOwner&>(*this).release();
        }
    }
}

struct ConstantByteSetterOwnertext_002BF510
{
    u8 unk00[0x391];
    u8 unk39d;
};

/**
 * @brief Load the attack and set one more kind of target it can hit.
 * @param model_data Model file.
 * @param animation_data Animation file, or zero.
 * @param shape_data Hit shape file, or zero.
 * @param owns_shape_data Nonzero to free the shape file with the effect.
 * @return Whether loading worked.
 */
s32 BattleLastDitchEffect::load_last_ditch(void* model_data, s32 animation_data, s32 shape_data, s32 owns_shape_data)
{
    if (!(load_general_attack(model_data, animation_data, shape_data, owns_shape_data) & 0xFF))
    {
        return 0;
    }

    hit_target_flags |= 0x80;
    return 1;
}

/**
 * @brief Check whether the actor that was hit is still in front of Roger and can be hit.
 * @param uses_body Nonzero to test in front of the body, 0 to test in front of the head.
 * @return Nonzero if it is still there.
 */
u8 BattleRogerActor::is_last_ditch_target_held(u8 uses_body)
{
    FieldVec4A position;
    FieldVec4A forward;
    BattleLastDitchEffect* effect = (BattleLastDitchEffect*)ability_effect.object;

    if (effect != 0)
    {
        bool is_loaded = ability_effect.is_registered();

        if (is_loaded)
        {
            BattleActor* hit_actor = effect->hit_actor;

            func_004E7600(&rotation, &forward);

            if (uses_body == 0)
            {
                LibTransform* head_joint = (LibTransform*)this->head_joint;

                if (!head_joint->matrix_ready)
                {
                    head_joint->update_transform_matrix();
                }

                position.x = head_joint->transform.m[0][3];
                position.y = head_joint->transform.m[1][3];
                position.z = head_joint->transform.m[2][3];
                position.w = 1.0f;
            }
            else
            {
                position = this->position;
                float reach = 20.0f + radius;
                position.x += forward.x * reach;
                float height = this->height;
                position.y -= 0.8f * height;
                position.z += forward.z * reach;
            }

            vu0_move_along_xyz(&position, &position, &forward, 40.0f);
            return battle_point_near_actor((Battle3ACC50Object*)&position, (BattleActor*)hit_actor, 40.0f);
        }

        ability_effect.object = 0;
    }

    return 0;
}

/**
 * @brief Let go of the target: go on at the last part of the motion and forget the hit effect.
 * @param self Roger.
 */
static inline void let_go_of_last_ditch_target(BattleRogerActor* self)
{
    skip_motion_movement(&self->part_set);
    resume_motion(&self->part_set);
    battle_set_part_frame(&self->part_set, 126.0f);
    BattleGeneralAttack* effect = self->ability_effect.object;

    if (effect != 0)
    {
        bool is_loaded = self->ability_effect.is_registered();

        if (is_loaded)
        {
            battle_set_part_frame(&effect->part_set, 126.0f);
        }

        self->ability_effect.clear();
    }
}

/**
 * @brief Update the ability in which Roger throws himself at the target.
 *
 * After a hit he holds the target, keeps it from acting and throws it away at the end. After a miss he lands and slides through the dust.
 *
 */
void BattleRogerActor::update_last_ditch_skill()
{
    s32 marker;
    FieldVec4A position;
    FieldVec4A rotation;
    FieldVec4A velocity;
    FieldVec4A zero;
    FieldVec4A zero2;
    FieldVec4A throw_velocity;

    switch (action_step)
    {
    case 0:
        ability_active = 0;
        has_placed_object = 0;
        void* sequencer = this->sequencer;

        if (sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
            this->sequencer = 0;
        }

        for (s32 i = 0; i < 10; i++)
        {
            mines[i].release(0.035714287f);
        }

        end_tri_funnel();
        stop_roger_skill_effects();
        ability_active = 1;
        set_motion(find_ability_slot(this->ability) * 8 + 0xB8, 0.0f, 0, 0);
        action_step = 1;
        void* last_sequencer = this->sequencer;

        if (last_sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, last_sequencer, 3);
            this->sequencer = 0;
        }

        BattleIndexedData* record = &ability_data[find_ability_slot(this->ability)];
        this->sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry(record, 7));

        if (this->sequencer == 0)
        {
            battle_show_debug_text(new (80, D_3E29C8) BattleDebugText, D_3E29E0);
        }

        BattleLastDitchEffect* effect = new (83, D_3E29C8) BattleLastDitchEffect;

        if (effect != 0)
        {
            effect->target = target;
            effect->attacker = this;
            static_cast<BattleEffectOwner&>(*effect).link_owner();
            s32 ability = this->ability;
            effect->attack_kind = 2;
            effect->attack_index = ability;
            position = this->position;
            effect->position = position;
            rotation = this->rotation;
            effect->rotation = rotation;
            s32 source = battle_get_indexed_entry(record, 1);
            s32 copy = battle_copy_aligned(source, battle_get_indexed_entry(record, 2) - source);
            bool has_failed = 1;

            if (copy != 0)
            {
                if (effect->load((void*)battle_get_indexed_entry(record, 0), battle_get_indexed_entry(record, 2), copy, 1) & 0xFF)
                {
                    s32 slot;
                    void* manager = g_battle->app->effects;
                    slot = battle_add_effect((Battle243E90Object3*)manager, effect, 1, 2);

                    if (slot >= 0)
                    {
                        has_failed = 0;
                        effect->pool = 2;
                        effect->slot = slot;
                        effect->hit_interval = 20.0f;
                        add_attack_window((Battle3C8390Object2*)effect, 4, 50.0f, 64.0f);
                        ability_effect.pool = 2;
                        ability_effect.slot = slot;
                        ability_effect.serial = battle_get_effect_serial((Battle243E00Object2*)manager, 2, slot);
                    }
                }
            }

            if (has_failed)
            {
                delete effect;

                effect = 0;
                FlushCache(0);
            }
        }

        ability_effect.object = effect;

        if (effect == 0)
        {
            battle_show_debug_text(new (131, D_3E29C8) BattleDebugText, D_3E2A00);
        }

        break;
    case 1:
        if (get_motion_marker(&part_set, (float*)&marker))
        {
            set_motion_hold(&part_set, 1);
            action_step = 2;
            func_004E7600(&this->rotation, &velocity);
            velocity.y = 0.0f;
            velocity.x *= 75.0f;
            velocity.z *= 75.0f;
            knock_back_actor((Battle2928D0Object2*)this, &velocity, 0, 1);
            return;
        }
    default:
        break;
    case 2:
        BattleLastDitchEffect* effect2 = (BattleLastDitchEffect*)ability_effect.object;

        if (effect2 != 0)
        {
            bool is_loaded2 = ability_effect.is_registered();

            if (is_loaded2)
            {
                if (effect2->has_hit != 0)
                {
                    skip_motion_movement(&part_set);
                    resume_motion(&part_set);
                    battle_set_part_frame(&part_set, 65.0f);
                    action_step = 3;
                    action_counter2 = 0;
                    clear_vector((LibVector4*)&zero);
                    knock_back_actor((Battle2928D0Object2*)this, &zero, 0, 1);
                    battle_set_part_frame(&effect2->part_set, 65.0f);
                    turn_to_actor(effect2->hit_actor, 0.0f);
                    BattleEffect* hit_effect = new (178, D_3E29C8) BattleEffect;

                    if (hit_effect != 0)
                    {
                        hit_effect->target = this;
                        hit_effect->attacker = this;
                        static_cast<BattleEffectOwner&>(*hit_effect).link_owner();
                        hit_effect->position = effect2->hit_position;
                        hit_effect->rotation = this->rotation;
                        BattleIndexedData* data = &ability_data[find_ability_slot(this->ability)];
                        bool has_no_effect = 1;

                        if (hit_effect->load((void*)battle_get_indexed_entry(data, 3), battle_get_indexed_entry(data, 4), 0, 0) & 0xFF)
                        {
                            s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, hit_effect, 1, 2);

                            if (slot >= 0)
                            {
                                hit_effect->ends_itself = 1;
                                hit_effect->waits_for_particles = 1;
                                hit_effect->end_mode = 3;
                                hit_effect->end_limit = 0.0f;
                                hit_effect->pool = 2;
                                has_no_effect = 0;
                                hit_effect->slot = slot;
                            }
                        }

                        if (has_no_effect)
                        {
                            delete hit_effect;
                            hit_effect = 0;
                            FlushCache(0);
                        }
                    }

                    if (hit_effect == 0)
                    {
                        battle_show_debug_text(new (206, D_3E29C8) BattleDebugText, D_3E2A20);
                    }

                    void* sequencer3 = this->sequencer;

                    if (sequencer3 != 0)
                    {
                        schedule_sequencer_release(g_battle->app->sequencers, sequencer3, 20);
                        this->sequencer = 0;
                    }

                    this->sequencer =
                        battle_start_sequencer(this, (void*)battle_get_indexed_entry(&ability_data[find_ability_slot(this->ability)], 8));
                    return;
                }
            }
            else
            {
                ability_effect.object = 0;
            }
        }

        if (is_motion_held(&part_set))
        {
            skip_motion_movement(&part_set);
            resume_motion(&part_set);
            battle_set_part_frame(&part_set, 265.0f);
            action_step = 5;
            action_counter2 = 0;
            clear_vector((LibVector4*)&zero2);
            knock_back_actor((Battle2928D0Object2*)this, &zero2, 0, 1);

            if (effect2 != 0)
            {
                battle_set_part_frame(&effect2->part_set, 265.0f);
                ability_effect.object = 0;
            }

            void* sequencer4 = this->sequencer;

            if (sequencer4 != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, sequencer4, 20);
                this->sequencer = 0;
            }

            this->sequencer = battle_start_sequencer(
                this, (void*)battle_get_indexed_entry((BattleIndexedData*)(void*)(&ability_data[find_ability_slot(this->ability)]), 9));
            return;
        }

        break;
    case 3:
        BattleLastDitchEffect* effect3 = (BattleLastDitchEffect*)ability_effect.object;

        if (effect3 != 0)
        {
            bool is_loaded3 = ability_effect.is_registered();

            if (is_loaded3)
            {
                BattleActor* hit_actor = effect3->hit_actor;

                if (hit_actor->is_down() || is_out_of_battle((const BattleObjectB84*)hit_actor) || !is_last_ditch_target_held(0))
                {
                    let_go_of_last_ditch_target(this);

                    action_step = 4;
                    return;
                }
            }
            else
            {
                ability_effect.object = 0;
            }
        }

        if (battle_get_part_frame(&part_set) < 126.0f)
        {
            action_step = 4;
            return;
        }

        break;
    case 4:
        BattleLastDitchEffect* effect5 = (BattleLastDitchEffect*)ability_effect.object;

        if (effect5 != 0)
        {
            bool is_loaded5 = ability_effect.is_registered();

            if (is_loaded5)
            {
                BattleActor* hit_actor2 = effect5->hit_actor;

                if (battle_get_part_frame(&part_set) < 170.0f)
                {
                    if (is_last_ditch_target_held(1))
                    {
                        if (g_battle->status->phase <= 4 && !hit_actor2->get_actor_disable_flags())
                        {
                            func_002AFF00((Battle2AAA10Object*)hit_actor2);
                        }
                    }
                    else
                    {
                        let_go_of_last_ditch_target(this);
                    }
                }
                else
                {
                    ability_effect.object = 0;
                    func_004E7600(&this->rotation, &throw_velocity);
                    throw_velocity.x *= 18.0f;
                    throw_velocity.y = -15.0f;
                    throw_velocity.z *= 18.0f;
                    battle_actor_set_state((Battle2A0720Object4*)hit_actor2, 6);
                    knock_back_actor((Battle2928D0Object2*)hit_actor2, &throw_velocity, 1, 1);
                }
            }
            else
            {
                ability_effect.object = 0;
            }
        }

        if (is_motion_held(&part_set) != 0)
        {
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            ability_active = 0;
            void* sequencer5 = this->sequencer;

            if (sequencer5 != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, sequencer5, 3);
                this->sequencer = 0;
                return;
            }
        }

        break;
    case 5:
        if (action_counter2 == 0)
        {
            float frame = battle_get_part_frame(&part_set);

            if (!(frame < 270.0f))
            {
                func_003B7F70((Battle3BCBE0Object2*)(g_battle->app->dust_bursts), (Battle3BCBE0Object3*)((void*)&this->position), 2, radius);

                if (!(frame < 295.0f))
                {
                    action_counter2 = 1;
                }
            }
        }

        if (battle_part_is_finished(&part_set))
        {
            ability_active = 0;
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            void* sequencer6 = this->sequencer;

            if (sequencer6 != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, sequencer6, 3);
                this->sequencer = 0;
            }
        }

        break;
    }
}

/** @brief Destroy the object. */
BattleLastDitchEffect::~BattleLastDitchEffect()
{
}
