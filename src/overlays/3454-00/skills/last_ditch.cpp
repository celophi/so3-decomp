#include "overlays/3454-00/skills/last_ditch.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_element2.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/effects/status_effect.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3454-00/skills/roger.h"
#include "overlays/3454-00/skills/tri_funnel.h"
#include "overlays/3454-00/system/battle_setup.h"

struct Battle2BF390Object
{
    u8 unk00[0x600];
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
    apply_attack_window_hit((BattleGeneralAttack*)self, origin, point, hit_actor);
    self->unk600 = point->unk00;
    self->unk610 = (s32)hit_actor;
}

class BattleActor;
struct BattleIndexedData;
class LibTransform;

struct BattlePartSet;

class BattleLastDitchEffect;

/**
 * @brief Keep the hit effect in front of the attacker's head, and release it when the motion has passed the frame 245.
 */
void BattleLastDitchEffect::update()
{
    FieldVec4A position;

    if (!has_missing_bits(g_battle->status->pause_flags, effect_pause_mask))
    {
        BattleGeneralAttack::update();
        LibTransform* head_joint = (LibTransform*)((LibTransform*)((BattleActor*)attacker)->head_joint);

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
    u8 unk00[0x39D];
    u8 unk39d;
};

struct NestedWordResultOwnertext_002BF510
{
    u8 unk00[0x50];
    u32 unk50;
    u8 unk54[0x1DC];
    u32 unk230;
    u32 unk234;
    u8 unk238[0x228];
    u32 unk460;
    u8 unk464[0x10];
    u32 unk474;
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
            void* hit_actor = (void*)(s32)effect->hit_actor;

            if (((BattleActor*)hit_actor)->is_actor_invincible() != 0 || ((BattleActor*)hit_actor)->is_down() ||
                is_out_of_battle((const BattleObjectB84*)hit_actor))
            {
                return 0;
            }

            ((FieldVec4B*)&rotation)->lib_quaternion_inverse_z_direction(&forward);

            if (uses_body == 0)
            {
                LibTransform* head_joint = (LibTransform*)this->head_joint;

                if (head_joint->matrix_ready == 0)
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

            vu0_move_along_xyz(&position, &position, &forward, 35.0f);
            return battle_point_near_actor((Battle3ACC50Object*)&position, (BattleActor*)hit_actor, 45.0f);
        }

        ability_effect.object = 0;
    }

    return 0;
}

struct Battle2BF720Object9
{
    BattleEffect* unk00;
    s16 unk04;
    s16 unk06;
    s32 unk08;
};

struct Battle2BF720Object6
{
    float unk00;
    s32 unk04;
    float unk08;
    u8 unk0c[0x4];
};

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
    Battle2BF720Object6 velocity;
    FieldVec4A zero;

    switch (action_step)
    {
    case 0:
        ability_active = 0;
        has_placed_object = 0;
        release_sequencer(3);

        for (s32 i = 0; i < 10; i++)
        {
            mines[i].release(0.035714287f);
        }

        end_tri_funnel();
        stop_roger_skill_effects();
        ability_active = 1;
        set_motion(find_ability_slot(ability) * 8 + 0xB8, 0.0f, 0, 0);
        action_step = 1;
        release_sequencer(3);

        void* record = &ability_data[find_ability_slot(ability)];
        this->sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry((BattleIndexedData*)record, (s32)7));
        BattleLastDitchEffect* new_effect = new (0) BattleLastDitchEffect;
        BattleLastDitchEffect* effect = new_effect;

        if (effect != 0)
        {
            effect->set_actors((void*)target, this);
            s32 index = ability;
            effect->set_attack(2, index);
            effect->position = position = this->position;
            effect->rotation = rotation = this->rotation;
            s32 source = battle_get_indexed_entry((BattleIndexedData*)record, (s32)1);
            s32 copy = battle_copy_aligned(source, battle_get_indexed_entry((BattleIndexedData*)record, (s32)2) - source);
            bool has_failed = 1;

            if (copy != 0)
            {
                if (effect->load((void*)battle_get_indexed_entry((BattleIndexedData*)record, (s32)0),
                                        battle_get_indexed_entry((BattleIndexedData*)record, (s32)2), copy, 1) &
                    0xFF)
                {
                    s32 slot;
                    BattleEffectManager* manager = g_battle->app->effects;
                    slot = manager->add(effect, (s32)1, (s32)2);

                    if (slot >= 0)
                    {
                        float chain_rate = from_sixteenths(get_chain_bonus());
                        has_failed = 0;
                        effect->power_rate = chain_rate;
                        effect->pool = 2;
                        effect->slot = slot;
                        effect->hit_interval = 20.0f;
                        effect->add_window((s32)4, (float)50.0f, (float)64.0f);
                        ability_effect.pool = 2;
                        ability_effect.slot = slot;
                        ability_effect.serial = manager->get_serial((s32)2, slot);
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
        break;
    case 1:
        if (get_motion_marker(&part_set, (float*)&marker))
        {
            set_motion_hold(&part_set, (u8)1);
            action_step = 2;
            ((FieldVec4B*)&this->rotation)->lib_quaternion_inverse_z_direction((FieldVec4A*)&velocity);
            velocity.unk04 = 0;
            velocity.unk00 *= 75.0f;
            velocity.unk08 *= 75.0f;
            knock_back_actor((BattleActor*)this, (Battle2928D0Object3*)&velocity, 0, 1);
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
                    battle_set_part_frame(&part_set, (float)65.0f);
                    action_step = 3;
                    action_counter2 = 0;
                    clear_vector((LibVector4*)&zero);
                    knock_back_actor((BattleActor*)this, (Battle2928D0Object3*)&zero, 0, 1);
                    battle_set_part_frame(&effect2->part_set, (float)65.0f);
                    turn_to_actor((BattleActor*)effect2->hit_actor, (float)0.0f);
                    BattleIndexedData* effect_data = (BattleIndexedData*)&ability_data[find_ability_slot(ability)];
                    BattleEffectSettings settings;
                    settings.model_entry = 3;
                    effect2 = (BattleLastDitchEffect*)((u8*)effect2 + 0x600);
                    settings.animation_entry = 4;
                    settings.position = (FieldVec4A*)effect2;
                    settings.data = effect_data;
                    settings.rotation = &this->rotation;
                    settings.attacker = this;
                    settings.target = this;
                    create_effect_from_settings(&settings);
                    release_sequencer(20);

                    this->sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry(effect_data, (s32)8));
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
            battle_set_part_frame(&part_set, (float)265.0f);
            action_step = 5;
            action_counter2 = 0;
            FieldVec4A zero2;
            clear_vector((LibVector4*)&zero2);
            knock_back_actor((BattleActor*)this, (Battle2928D0Object3*)&zero2, 0, 1);

            if (effect2 != 0)
            {
                battle_set_part_frame(&effect2->part_set, (float)265.0f);
                ability_effect.object = 0;
            }

            release_sequencer(20);

            this->sequencer = battle_start_sequencer(
                this, (void*)battle_get_indexed_entry(
                          (BattleIndexedData*)(void*)(&ability_data[find_ability_slot(ability)]), (s32)9));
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
                void* hit_actor = effect3->hit_actor;

                if (((BattleActor*)hit_actor)->is_down() || is_out_of_battle((const BattleObjectB84*)hit_actor) ||
                    ((BattleActor*)hit_actor)->is_actor_invincible() != 0 || !is_last_ditch_target_held((u8)0))
                {
                    skip_motion_movement(&part_set);
                    resume_motion(&part_set);
                    battle_set_part_frame(&part_set, (float)126.0f);
                    BattleLastDitchEffect* effect4 = (BattleLastDitchEffect*)ability_effect.object;

                    if (effect4 != 0)
                    {
                        bool is_loaded4 = ability_effect.is_registered();

                        if (is_loaded4)
                        {
                            battle_set_part_frame(&effect4->part_set, (float)126.0f);
                        }

                        ability_effect.clear();
                    }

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
                void* hit_actor2 = effect5->hit_actor;

                if (battle_get_part_frame(&part_set) < 170.0f)
                {
                    if (is_last_ditch_target_held((u8)1))
                    {
                        if (g_battle->status->phase <= 4 && !((BattleActor*)hit_actor2)->get_actor_disable_flags() &&
                            ((BattleActor*)hit_actor2)->is_actor_invincible() == 0 && !((BattleActor*)hit_actor2)->is_down() &&
                            !is_out_of_battle((const BattleObjectB84*)hit_actor2))
                        {
                            func_002AAA10((Battle2AAA10Object*)hit_actor2);
                        }
                        else if (((BattleActor*)hit_actor2)->is_down() || is_out_of_battle((const BattleObjectB84*)hit_actor2) ||
                                 ((BattleActor*)hit_actor2)->is_actor_invincible() != 0)
                        {
                            skip_motion_movement(&part_set);
                            resume_motion(&part_set);
                            battle_set_part_frame(&part_set, (float)126.0f);
                            BattleLastDitchEffect* effect6 = (BattleLastDitchEffect*)ability_effect.object;

                            if (effect6 != 0)
                            {
                                bool is_loaded6 = ability_effect.is_registered();

                                if (is_loaded6)
                                {
                                    battle_set_part_frame(&effect6->part_set, (float)126.0f);
                                }

                                ability_effect.clear();
                            }
                        }
                    }
                    else
                    {
                        skip_motion_movement(&part_set);
                        resume_motion(&part_set);
                        battle_set_part_frame(&part_set, (float)126.0f);
                        BattleLastDitchEffect* effect7 = (BattleLastDitchEffect*)ability_effect.object;

                        if (effect7 != 0)
                        {
                            bool is_loaded7 = ability_effect.is_registered();

                            if (is_loaded7)
                            {
                                battle_set_part_frame(&effect7->part_set, (float)126.0f);
                            }

                            ability_effect.clear();
                        }
                    }
                }
                else if (!((BattleActor*)hit_actor2)->is_down() && !is_out_of_battle((const BattleObjectB84*)hit_actor2) &&
                         ((BattleActor*)hit_actor2)->is_actor_invincible() == 0)
                {
                    ability_effect.object = 0;
                    FieldVec4A throw_velocity;
                    ((FieldVec4B*)&this->rotation)->lib_quaternion_inverse_z_direction(&throw_velocity);
                    throw_velocity.x *= 18.0f;
                    throw_velocity.y = -15.0f;
                    throw_velocity.z *= 18.0f;
                    battle_actor_set_state((Battle2A0720Object4*)hit_actor2, 6);
                    knock_back_actor((BattleActor*)hit_actor2, (Battle2928D0Object3*)&throw_velocity, 1, 1);
                }
                else
                {
                    skip_motion_movement(&part_set);
                    resume_motion(&part_set);
                    battle_set_part_frame(&part_set, (float)126.0f);
                    BattleLastDitchEffect* effect8 = (BattleLastDitchEffect*)ability_effect.object;

                    if (effect8 != 0)
                    {
                        bool is_loaded8 = ability_effect.is_registered();

                        if (is_loaded8)
                        {
                            battle_set_part_frame(&effect8->part_set, (float)126.0f);
                        }

                        ability_effect.clear();
                    }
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
            BattleSequencer* sequencer5 = this->sequencer;

            if (sequencer5 != 0)
            {
                g_battle->app->sequencers->schedule_release(sequencer5, 3);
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
                func_003BCBE0((Battle3BCBE0Object2*)(g_battle->app->dust_bursts), (Battle3BCBE0Object3*)((void*)&this->position), (s32)2, radius);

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
            release_sequencer(3);
        }

        break;
    }
}

/** @brief Destroy the object. */
BattleLastDitchEffect::~BattleLastDitchEffect()
{
}
