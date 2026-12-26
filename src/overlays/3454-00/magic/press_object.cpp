#include "overlays/3454-00/magic/press_object.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_models.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_stage.h"
#include "overlays/3454-00/characters/base_polygon.h"
#include "overlays/3454-00/characters/battle_field.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/effects/battle_field_modifier.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/multi_wave_object.h"

class BattleActor;

struct BattlePartSet;

struct Battle265660Object3;
class Battle2928D0Object2;
struct Battle2928D0Object3;
struct Battle3ACC50Object;
struct Battle3B1520Object;
struct Battle3B1590Object2;

s32 func_0010CF80();

struct Battle384190Object11
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    BattleActor* unk20;
    s32 unk24;
    u8 unk28[0x8];
    s8 unk30;
    u8 unk31[0xF];
};

struct Battle384190Object7
{
    s32 unk00;
    u8 unk04[0xC];
    FieldVec4A unk10;
    float unk20;
    float unk24;
    float unk28;
    float unk2c;
    u8 unk30[0x24];
    s8 unk54;
    u8 unk55[0xB];
    float unk60;
    float unk64;
    float unk68;
    float unk6c;
    u8 unk70[0x4];
    s8 unk74;
};

struct Battle384190Object7Init : Battle384190Object7
{
    Battle384190Object7Init()
    {
    func_003B1520((Battle3B1520Object*)this);
    }

    ~Battle384190Object7Init();
};

struct Battle384190Object7Made : Battle384190Object7Init
{
    Battle384190Object7Made()
    {
    unk00 = (s32)D_16F450;
    *(s32*)&unk60 = 0;
    *(s32*)&unk64 = 0;
    *(s32*)&unk68 = 0;
    unk74 = 0;
    }
};

/** @brief Absolute value. */
static inline s32 absolute(s32 value)
{
    if (value < 0)
    {
        value = -value;
    }

    return value;
}

/**
 * @brief Read a character's level when the encoded levels pass their checksum.
 * @param record Character record.
 * @return Level, or one for a failed checksum.
 */
static inline s32 read_level(const LibCharacterRecord* record)
{
    s32 checksum = record->level_checksum;

    if (checksum != level_checksum(record))
    {
        return 1;
    }

    return record->encoded_level ^ 0x7E93;
}

/**
 * @brief Update the falling weight. It hits actors on the way down. On the ground it hits all targets in reach again and can flatten them, shakes the field and
 * fades out.
 * TODO: My guess is that the last knock back flattens the actor; it pushes straight down when the level check succeeds.
 */
void BattlePressEffect::update()
{
    if (has_missing_bits(g_battle->status->pause_flags, effect_pause_mask) || g_battle->status->phase >= 9)
    {
        return;
    }

    func_003B2750((Battle3B2750Object11*)this);
    float time = this->timer;
    this->timer = time + D_1B6688;

    switch (state)
    {
    case 0:
        if (battle_part_is_finished(&part_set))
        {
            state = 1;
            this->timer = 0.0f;
        }

        break;
    case 1:
    {
        float seconds = 0.016666668f * time;
        float weight_y = -500.0f + 1470.0f * seconds * seconds;
        FieldVec4A position = this->position;
        position.y = weight_y;
        BattleState* battle = g_battle;
        bool landed = false;

        if (battle->ground_y <= position.y)
        {
            float floor = get_ground_height(&position);
            floor += 50.0f;

            if (!(position.y < floor))
            {
                position.y = floor;
                landed = true;
            }
        }

        this->position = position;

        if (landed)
        {
            if (g_battle->status->phase <= 5)
            {
                state = 2;
                this->timer = 0.0f;
                Battle384190Object11 smoke_settings;
                smoke_settings.unk1c = 0;
                smoke_settings.unk18 = 0;
                smoke_settings.unk10 = 0;
                smoke_settings.unk14 = 0;
                smoke_settings.unk30 = 0;
                smoke_settings.unk00 = 0;
                smoke_settings.unk04 = smoke_model_data;
                smoke_settings.unk08 = smoke_animation_data;
                smoke_settings.unk0c = (s32)&position;
                smoke_settings.unk20 = (BattleActor*)attacker;
                smoke_settings.unk24 = (s32)this->target;
                (s32) create_effect_from_settings((Battle3AC3F0Object5*)&smoke_settings);
                FieldVec4A size;
                FieldVec4A end_size;
                clear_vector((LibVector4*)&size);
                clear_vector((LibVector4*)&end_size);
                size.y = 1500.0f;
                size.x = 1500.0f;
                end_size.y = 2000.0f;
                end_size.x = 2000.0f;
                BattleMultiWaveSettings wave_settings;
                BattleWaveRing* wave_layer = wave_settings.rings;
                wave_layer->alpha_speed = -400.0f;
                wave_layer->alpha_acceleration = -250.0f;
                wave_layer->radius = 200.0f;
                wave_layer->height = 0;
                wave_layer->color = 0x70FFFFFF;
                wave_layer->velocity = size;
                wave_layer->acceleration = end_size;
                wave_layer++;
                wave_layer->alpha_speed = -400.0f;
                wave_layer->alpha_acceleration = -250.0f;
                wave_layer->radius = 0.0f;
                wave_layer->height = 0;
                wave_layer->color = 0;
                size.x = size.y = 500.0f;
                end_size.x = end_size.y = 1000.0f;
                wave_layer->velocity = size;
                wave_layer->acceleration = end_size;
                wave_settings.position = position;
                wave_settings.position.y = -15.0f;
                wave_settings.segment_count = 0x24;
                wave_settings.texture_region = -1;
                wave_settings.end_mode = 0;
                wave_settings.end_limit = 0;
                (s32) battle_create_multi_wave(&wave_settings, 1, 0);
                u8 side = ((BattleActor*)this->target)->battle_get_side((BattleActor*)attacker);
                s32 level = read_level(((BattleActor*)attacker)->record);
                s32 skill = absolute(((BattleActor*)attacker)->get_ability_mastery(0x1D));
                skill *= 5;
                s32 flatten_bonus = skill * 4;
                BattleCharacterManager* targets = g_battle->app->characters;

                for (s32 index = 0; index < 0xB; index++)
                {
                    BattleActor* target = (BattleActor*)(targets->actors)[index];

                    if (target != 0 && side == target->battle_get_side((BattleActor*)attacker) && !target->battle_actor_is_down() &&
                        !is_out_of_battle((const BattleObjectB84*)target) && is_actor_in_range(&position, (BattleActor*)((s32)target), 400.0f))
                    {
                        FieldVec4A foot = target->position;

                        BattleStage* stage = g_battle->app->stage_holder->stage;

                        if (g_battle->ground_y <= foot.y)
                        {
                            float height;
                            stage->battle_sample_ground_height(&foot, (Battle265660Object3*)&height);

                            if (!(foot.y < height - 30.0f))
                            {
                                FieldVec4A point = foot;
                                float push = 0.3f * target->get_height();
                                point.y -= ee_min_tied(push, 35.0f);
                                float x = position.x - point.x;
                                float z = position.z - point.z;
                                float inverse = ee_rsqrt(1.0f, x * x + z * z);
                                x *= inverse;
                                z *= inverse;
                                float reach = 1.15f * target->get_radius();
                                point.x += x * reach;
                                point.z += z * reach;
                                ((BattleActor*)attacker)->battle_apply_attack_hit(target, &point, attack_kind, attack_index, &position, (s32)(192.0f * power_rate),
                                                        0, 0);
                                s32 hp_damage = target->last_hp_damage;
                                s32 mp_damage = target->last_mp_damage;
                                bool is_flattened = false;

                                if (side == 1)
                                {
                                    if (!target->battle_actor_is_down() && target->is_actor_invincible() == 0 &&
                                        (hp_damage > 0 || mp_damage > 0) &&
                                        (!is_status_immune((const BattleObjectB84*)target) || (u32)((u8)func_0010CF80() & 0xFF) < 0x30) &&
                                        target->radius < 100.0f)
                                    {
                                        u32 flatten_chance = flatten_bonus;
                                        s32 target_level = read_level(target->record);

                                        if (target_level < level)
                                        {
                                            flatten_chance += 150;
                                        }
                                        else
                                        {
                                            flatten_chance -= (target_level - level) * 10;
                                        }

                                        if (((u8)func_0010CF80() & 0xFF) < flatten_chance)
                                        {
                                            is_flattened = true;
                                        }
                                    }
                                }
                                else if (!target->battle_actor_is_down() && target->is_actor_invincible() == 0 &&
                                         (hp_damage > 0 || mp_damage > 0))
                                {
                                    is_flattened = true;
                                }

                                if (is_flattened)
                                {
                                    FieldVec4A impulse;
                                    clear_vector((LibVector4*)&impulse);
                                    impulse.w = 1.0f;
                                    impulse.y = -30.0f;
                                    knock_back_actor((Battle2928D0Object2*)target, (Battle2928D0Object3*)&impulse, 1, 1);
                                }
                            }
                        }
                    }
                }

                void* field_modifiers = (void*)g_battle->app->stage_holder->stage->field_modifier;
                Battle384190Object7* modifier = new (0) Battle384190Object7Made;

                if (modifier != 0)
                {
                    position.y -= 50.0f;
                    modifier->unk10 = position;
                    modifier->unk20 = 400.0f;
                    modifier->unk24 = 200.0f;
                    modifier->unk28 = 50.0f;
                    modifier->unk2c = 80.0f;
                    modifier->unk54 = 2;
                    modifier->unk60 = 2.0f;
                    modifier->unk64 = 28.0f;
                    modifier->unk68 = 0.62831855f;
                    modifier->unk6c = 30.0f;
                    add_field_modifier((Battle3B1590Object2*)field_modifiers, (BattleFieldModifier*)modifier);
                }
            }
            else
            {
                state = 2;
                this->timer = 0.0f;
            }
        }
        else
        {
            u8 side = ((BattleActor*)this->target)->battle_get_side((BattleActor*)attacker);
            float* timer = (hit_timers);
            BattleCharacterManager* targets = g_battle->app->characters;

            for (s32 index = 0; index < 0xB; timer++, index++)
            {
                BattleActor* target = (BattleActor*)(targets->actors)[index];

                if (target != 0 && side == target->battle_get_side((BattleActor*)attacker) && *timer <= 0.0f &&
                    !target->battle_actor_is_down() && !is_out_of_battle((const BattleObjectB84*)target) &&
                    battle_point_near_actor((Battle3ACC50Object*)&position, (BattleActor*)((s32)target), 140.0f))
                {
                    const FieldVec4A& foot = target->position;
                    FieldVec4A point = foot;
                    float height = 0.8f * target->get_height();
                    point.y -= height;
                    float x = position.x - point.x;
                    float z = position.z - point.z;
                    float inverse = ee_rsqrt(1.0f, x * x + z * z);
                    x *= inverse;
                    z *= inverse;
                    float reach = 1.15f * target->get_radius();
                    point.x += x * reach;
                    point.z += z * reach;
                    ((BattleActor*)attacker)->battle_apply_attack_hit(target, &point, attack_kind, attack_index, &position, (s32)(256.0f * power_rate), 0, 0);
                    *timer = 100000.0f;
                }
            }
        }

        break;
    }
    case 2:
        if (!(time < 30.0f))
        {
            this->timer = 0.0f;
            state = 3;
            set_model_render_mode((u8)2);
        }

        break;
    case 3:
    {
        float progress = 0.06666667f * time;

        if (!(progress < 1.0f))
        {
            progress = 1.0f;
            is_finished = 1;
        }

        FieldVec4A scale;
        scale.x = 1.0f - progress;
        scale.y = 1.0f + progress;
        scale.z = 1.0f - progress;
        model_scale = scale;
        FieldVec4A color(1.0f, 1.0f, 1.0f, 1.0f - progress);
        battle_effect_body_set_color((Battle270810Object6*)this, &color);
        break;
    }
    }
}

/**
 * @brief Load the weight 500 above its target.
 * @param model_data Model file.
 * @param animation_data Animation file.
 * @param shape_data Hit shape file, or zero.
 * @param owns_shape_data Nonzero if the effect frees the hit shape.
 * @return One if the effect was loaded, zero otherwise.
 */
s32 BattlePressEffect::load_press(void* model_data, s32 animation_data, s32 shape_data, s32 owns_shape_data)
{
    if (!(load_effect((Battle3B31B0Object2*)this, model_data, animation_data, shape_data, owns_shape_data) & 0xFF))
    {
        return 0;
    }

    FieldVec4A position = ((BattleActor*)target)->position;
    position.y = -500.0f;
    this->position = position;
    return 1;
}

/** @brief Destroy the object. */
BattlePressEffect::~BattlePressEffect()
{
}

void battle_set_part_frame(BattlePartSet* object, float value);

/**
 * @brief Let the bunny hop on with every round of its animation, drop it to lower ground and fade it out after 148 ticks.
 */
void BattlePressBunny::update()
{
    FieldVec4A landing_position;
    FieldVec4A position;
    FieldVec4A color;

    if (!!has_missing_bits(g_battle->status->pause_flags, effect_pause_mask) || g_battle->status->phase >= 9)
    {
        return;
    }

    func_003B2750((Battle3B2750Object11*)this);
    advance_body_motion(this, 0, 0, 1.5f);
    void* parts = part_set.parts;
    float frame = battle_get_part_frame((BattlePartSet*)parts);

    if (!(frame < 74.0f))
    {
        battle_set_part_frame((BattlePartSet*)parts, 0.0f);
        has_moved = 0;
        this->position = next_position;
    }
    else if (has_moved == 0 && !(frame < 55.0f))
    {
        has_moved = 1;
        vu0_move_along_xyz(&landing_position, &this->position, (u8*)&direction, 251.30603f);
        float ground = get_ground_height(&landing_position);

        if (!(ground <= landing_position.y))
        {
            is_falling = 1;
            ground_y = ground;
            float fall_speed = 0.05263158f * (ground - landing_position.y);
            fall_speed = ee_max(fall_speed, 10.0f);
            this->fall_speed = fall_speed;
        }
        else
        {
            landing_position.y = ground;
        }

        next_position = landing_position;
    }

    if (is_falling != 0)
    {
        position = this->position;
        position.y += this->fall_speed * g_frame_ticks;

        if (!(position.y < ground_y))
        {
            is_falling = 0;
            position.y = ground_y;
        }

        this->position = position;
        next_position.y = position.y;
    }

    timer += g_frame_ticks;

    if (is_fading == 0)
    {
        if (!(timer < 148.0f))
        {
            is_fading = 1;
            timer = 0.0f;
            set_model_render_mode(2);
        }
    }
    else
    {
        float opacity = 1.0f - 0.02027027f * timer;
        opacity = ee_max(opacity, 0.0f);
        FieldVec4A* color_factor = (FieldVec4A*)&scale;
        color = (*color_factor);
        color.w = opacity;
        battle_effect_body_set_color((Battle270810Object6*)this, &color);

        if (opacity <= 0.0f)
        {
            is_finished = 1;
        }
    }
}

/**
 * @brief Load the bunny at 1.15 times its size.
 * @param model_data Model file.
 * @param animation_data Animation file.
 * @param shape_data Hit shape file, or zero.
 * @param owns_shape_data Nonzero if the effect frees the hit shape.
 * @return One if the effect was loaded, zero otherwise.
 */
s32 BattleEffectBody::load_press_bunny(void* model_data, s32 animation_data, s32 shape_data, s32 owns_shape_data)
{
    FieldVec4A scale;

    if (load_effect((Battle3B31B0Object2*)this, model_data, animation_data, shape_data, owns_shape_data) == 0)
    {
        return 0;
    }

    scale.x = 1.15f;
    scale.w = 1.0f;
    scale.y = 1.15f;
    scale.z = 1.15f;
    model_scale = scale;
    return 1;
}

/** @brief Destroy the object. */
BattlePressBunny::~BattlePressBunny()
{
}
