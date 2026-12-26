#include "overlays/3454-00/skills/heat_axe.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/characters/battle_field.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3454-00/skills/roger.h"
#include "overlays/3454-00/skills/tri_funnel.h"
#include "overlays/3454-00/system/battle_setup.h"

/**
 * @brief Create the explosion where the axe strikes the ground.
 * @param position Position of the explosion.
 */
void BattleHeatAxeEffect::create_heat_axe_explosion(void* position)
{

    if (g_battle->status->phase <= 5)
    {
        BattleAttackSettings settings;
        settings.data = (BattleIndexedData*)ability_record;
        settings.model_entry = 3;
        settings.animation_entry = 5;
        settings.shape_entry = 4;
        settings.position = (FieldVec4A*)position;
        settings.attacker = (BattleActor*)attacker;
        settings.target = (BattleActor*)target;
        settings.attack_kind = attack_kind;
        settings.attack_index = attack_index;
        settings.hit_interval = 16.0f;
        BattleGeneralAttack* attack = create_attack_from_settings(&settings);

        if (attack != 0)
        {
            attack->power_rate = power_rate;
            attack->power = 0x40;
            attack->add_window(4, 1.0f, 32.0f);

            if (((BattleEffectOwner*)(&attack->pool))->allocate_sound_slots(1) != 0)
            {
                s32 sound = resident_sound_play_at(g_sound, 440, attack->sound_emitter, 0, 0, 0x7F, 0);
                s32* sounds = attack->sounds;

                if (sounds != 0)
                {
                    sounds[0] = sound;
                }
            }
        }
    }
}

class Battle2C5D70Object4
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

    virtual float func_slot8C();

    u8 unk04[0x55C];
    FieldVec4A unk560;
};

/**
 * @brief Update the axe.
 *
 * It follows its holder and hits between the times 160 and 165. Then it creates an explosion if the ground is close. When it was canceled it fades out.
 *
 */
void BattleHeatAxeEffect::update()
{
    float ground;
    FieldVec4A hit_position;
    FieldVec4A blast_position;
    FieldVec4A color;
    bool has_ended;
    float time;
    LibTransform* hit_transform;
    LibTransform* hit_node;
    LibTransform* hit_transform2;
    LibTransform* hit_node2;
    Battle2C5D70Object4* axe_shape;
    float fade_time;
    Battle2C5D70Object4* axe_shape2;

    if (has_missing_bits(g_battle->status->pause_flags, effect_pause_mask) || g_battle->status->phase >= 9)
    {
        return;
    }

    BattleEffect::update();
    has_ended = 0;

    if (is_canceled == 0)
    {
        if (!battle_part_is_finished((BattlePartSet*)part_set.parts))
        {
            position = (holder)->position;
            rotation = (holder)->rotation;
            time = timer;

            if (has_struck == 0)
            {
                if (time <= 165.0f)
                {
                    if (160.0f <= time)
                    {
                        hit_transform = (LibTransform*)this->hit_node;

                        if (hit_transform != 0)
                        {
                            if (!hit_transform->matrix_ready)
                            {
                                hit_transform->update_transform_matrix();
                            }

                            hit_node = (LibTransform*)this->hit_node;
                            hit_position.x = hit_node->transform.m[0][3];
                            hit_position.y = hit_node->transform.m[1][3];
                            hit_position.z = hit_node->transform.m[2][3];
                            hit_position.w = 1.0f;
                        }
                        else
                        {
                            hit_position = position;
                        }

                        test_effect_hit((BattleEffectOwner*)&pool, &hit_position, 0xF, 4);
                    }
                }
                else
                {
                    has_struck = 1;
                    hit_transform2 = (LibTransform*)this->hit_node;

                    if (hit_transform2 != 0)
                    {
                        if (!hit_transform2->matrix_ready)
                        {
                            hit_transform2->update_transform_matrix();
                        }

                        hit_node2 = (LibTransform*)this->hit_node;
                        blast_position.x = hit_node2->transform.m[0][3];
                        blast_position.y = hit_node2->transform.m[1][3];
                        blast_position.z = hit_node2->transform.m[2][3];
                        blast_position.w = 1.0f;
                    }
                    else
                    {
                        blast_position = position;
                    }

                    g_battle->app->stage_holder->stage->sample_ground_height(&blast_position, (Battle265660Object3*)&ground);

                    if (ground <= 60.0f + blast_position.y)
                    {
                        blast_position.y = ground;
                        create_heat_axe_explosion(&blast_position);
                    }
                }
            }

            time += g_frame_ticks;
            timer = time;
        }
        else
        {
            has_ended = 1;
        }
    }
    else
    {
        axe_shape = fading_shape;

        if (axe_shape != 0)
        {
            fade_time = timer;

            if (fade_time <= 10.0f)
            {
                color = axe_shape->unk560;
                color.w = ee_max(1.0f - 0.1f * fade_time, 0.0f);
                axe_shape2 = fading_shape;
                axe_shape2->unk560 = color;
                axe_shape2->func_slot8C();
                fade_time += g_frame_ticks;
                timer = fade_time;
            }
            else if (((BattleEffectOwner*)(&pool))->has_live_particles() == 0)
            {
                has_ended = 1;
            }
        }
        else
        {
            has_ended = 1;
        }
    }

    if (has_ended)
    {
        static_cast<BattleEffectOwner&>(*this).release();
    }
}

/**
 * @brief Load the effect and find the point of the axe that hits.
 * @param model_data Model file.
 * @param animation_data Animation file, or zero.
 * @param shape_data Hit shape file, or zero.
 * @param owns_shape_data Nonzero to free the shape file with the effect.
 * @return Whether loading worked.
 */
s32 BattleHeatAxeEffect::load_heat_axe(void* model_data, s32 animation_data, s32 shape_data, s32 owns_shape_data)
{
    if (!(load_effect((Battle3B31B0Object2*)this, model_data, animation_data, shape_data, owns_shape_data) & 0xFF))
    {
        return 0;
    }

    hit_node = (void*)((s32)lib_find_named_entry((LibEntryManager*)model, (char*)D_3E0878));
    return 1;
}

/** @brief Destroy the object. */
BattleHeatAxeEffect::~BattleHeatAxeEffect()
{
}

struct Battle2C6170Object
{
    u8 unk00[0x50];
    void* unk50;
    u8 unk54[0x97];
    s8 unkeb;
    u8 unkec[0x1A4];
    u8 unk290[216];
    s32 unk368;
    u8 unk36c[0x100];
    s32 unk46c;
    u8 unk470[0x1];
    s8 unk471;
};

struct Battle2C6170Object2
{
    u8 unk00[0x6A];
    s16 unk6a;
};

/**
 * @brief Stop the ability. An axe that has not struck yet is hidden and fades out.
 */
void BattleRogerActor::stop_heat_axe()
{
    ability_active = 0;
    BattleSequencer* sequencer = this->sequencer;

    release_sequencer(3);

    if (g_battle->status->phase <= 5)
    {
        Battle2C6170Object* effect = (Battle2C6170Object*)ability_effect.object;

        if (effect != 0)
        {
            if (action_step <= 1)
            {
                bool is_loaded = ability_effect.is_registered();

                if (is_loaded)
                {
                    effect->unk471 = 1;
                    effect->unk368 = 0;
                    effect->unkeb = 0;
                    stop_effect_emitters(effect->unk290);
                    Battle2C6170Object2* flame_shape = (Battle2C6170Object2*)lib_find_renderable_entry((LibEntryManager*)effect->unk50, (const char*)D_3E09A8);

                    if (flame_shape != 0)
                    {
                        flame_shape->unk6a = 1;
                    }

                    effect->unk46c = (s32)lib_find_renderable_entry((LibEntryManager*)effect->unk50, (const char*)D_3E09B0);
                }
            }

            ability_effect.clear();
        }
    }
    else
    {
        ability_effect.object = 0;
    }
}

class BattleActor;
struct BattleIndexedData;

struct BattlePartSet;

class BattleHeatAxeEffect;

/**
 * @brief Update Heat Axe: create its effect, then turn to the target and dash at it with a speed that depends on the distance.
 */
void BattleRogerActor::update_heat_axe_skill()
{
    FieldVec4A start;
    FieldVec4A goal;
    FieldVec4A direction;
    FieldVec4A angles;
    FieldVec4A movement;
    FieldVec4A no_movement;
    float frame = battle_get_part_frame(&part_set);

    if (126.0f <= frame && frame <= 164.0f)
    {
        start = position;
        goal = target->position;
        goal.y = 0.0f;
        start.y = 0.0f;

        if (frame <= 162.0f)
        {
            ((FieldVec4B*)&rotation)->lib_quaternion_inverse_z_direction(&direction);
            turn_direction_toward(&start, &goal, (FieldVec4A*)&direction, 0.13962634f, 0);
            clear_vector((LibVector4*)&angles);
            angles.w = 1.0f;
            lib_direction_angles_xz((LibVector4*)&angles, (const LibVector4*)&direction, 0.0f);
            lib_quaternion_from_euler((FieldVec4B*)&rotation, (const float*)&angles);
        }
        else
        {
            ((FieldVec4B*)&rotation)->lib_quaternion_inverse_z_direction(&direction);
        }
    }

    u8 step = action_step;

    switch (step)
    {
    case 0:
        ability_active = 0;
        has_placed_object = 0;
        release_sequencer(3);

        for (s32 i = 0; i < 10; i++)
        {
            BattleEffect* mine = mines[i].object;

            if (mine != 0)
            {
                bool is_live = is_effect_live(&mines[i]);

                if (is_live)
                {
                    mine->is_fading = 1;
                    mine->fade_rate = 0.035714287f;
                }

                mines[i].clear();
            }
        }

        end_tri_funnel();
        stop_roger_skill_effects();
        ability_active = 1;
        set_motion(find_ability_slot(this->ability) * 8 + 0xB8, 0.0f, 0, 0);
        action_step++;
        release_sequencer(3);

        void* ability_data = &this->ability_data[find_ability_slot(this->ability)];
        sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry((BattleIndexedData*)ability_data, (s32)8));
        BattleHeatAxeEffect* made = new (0) BattleHeatAxeEffect;
        BattleHeatAxeEffect* effect = made;

        if (effect != 0)
        {
            effect->set_actors(target, this);
            s32 ability = this->ability;
            effect->set_attack(2, ability);
            effect->model->linked = model;
            effect->holder = this;
            s32 shape_source = battle_get_indexed_entry((BattleIndexedData*)ability_data, (s32)1);
            s32 shape_data = battle_copy_aligned(shape_source, battle_get_indexed_entry((BattleIndexedData*)ability_data, (s32)2) - shape_source);
            bool has_failed = 1;

            if (shape_data != 0)
            {
                if (effect->load((void*)battle_get_indexed_entry((BattleIndexedData*)ability_data, (s32)0),
                                        battle_get_indexed_entry((BattleIndexedData*)ability_data, (s32)2), shape_data, 1) &
                    0xFF)
                {
                    BattleEffectManager* manager = g_battle->app->effects;
                    s32 effect_slot = manager->add(effect, 1, 4);

                    if (effect_slot >= 0)
                    {
                        effect->power_rate = from_sixteenths(get_chain_bonus());
                        effect->shape_follows_node = 1;
                        effect->shape_node = (void*)lib_find_named_entry(effect->model, (const char*)D_3E06E0);
                        effect->ability_record = (s32)ability_data;
                        effect->pool = 4;
                        effect->slot = effect_slot;
                        effect->hit_mode = 2;
                        has_failed = 0;
                        ability_effect.pool = 4;
                        ability_effect.slot = effect_slot;
                        ability_effect.serial = manager->get_serial((s32)4, effect_slot);
                    }
                }
            }

            if (has_failed)
            {
                effect->destroy();
                effect = 0;
                FlushCache(0);
            }
        }

        ability_effect.object = (BattleGeneralAttack*)effect;
        break;
    case 1:
        if (!(frame < 156.0f))
        {
            action_step = step + 1;
            ability_effect.object = 0;
        }

        break;
    case 2:
        float distance = vector_distance(&start, &goal);
        distance *= 0.5f;
        float speed = distance;
        speed = ee_min(speed, 65.0f);

        if (frame < 164.0f)
        {
            vu0_scale_xyz(&movement, &direction, speed);
            knock_back_actor((BattleActor*)this, (Battle2928D0Object3*)&movement, 0, 1);
            return;
        }

        clear_vector((LibVector4*)&no_movement);
        knock_back_actor((BattleActor*)this, (Battle2928D0Object3*)&no_movement, 0, 1);
        action_step++;
        break;
    default:
        if (battle_part_is_finished(&part_set))
        {
            ability_active = 0;
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            release_sequencer(3);
        }

        break;
    }
}
