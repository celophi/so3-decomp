#include "overlays/3454-00/magic/blood_scylla_object.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_damage.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/effects/change_clut_object.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/spark_object.h"
#include "overlays/3454-00/battle_spark_settings.h"

class BattleActor;

struct BattlePartSet;

class Battle3925E0Object5;

/**
 * @brief Make the sparks that fly from the targets to a point 200 units above the effect.
 */
void BattleBloodScyllaEffect::create_blood_scylla_sparks()
{
    BattleSparkEmitter* sparks = new (0) BattleSparkEmitter;

    if (sparks != 0)
    {
        BattleSparkSettings settings;
        sparks->set_default_settings(&settings);
        settings.position = position;
        settings.position.y -= 200.0f;
        drain_position = settings.position;
        settings.position_range.y = -0.5f;
        settings.emission_flags = 0x40;
        settings.emission_rate = 1.0f;
        settings.primitive = 3;
        settings.start_radius = 0.0f;
        settings.image_file = g_battle->app->effect_textures->get_texture();
        settings.image_index = 0xB;
        settings.velocity.x = 10.0f;
        settings.velocity.y = 0.2f;
        settings.velocity.z = 30.0f;
        settings.spin_speed.x = 0.008726646f;
        settings.spin_speed.y = 0.0034906585f;
        settings.spin_speed.z = 0.43633232f;
        settings.alpha_speed = 50.0f;
        settings.alpha_acceleration = 200.0f;
        settings.width = 3.0f;
        settings.height = 3.0f;
        settings.trail_kind = 3;
        settings.trail_step = 1.0f;
        settings.spark_count = 30;
        settings.trail_length = 1;
        settings.tail_line.start_color.x = 128.0f;
        settings.tail_line.start_color.y = 128.0f;
        settings.tail_line.start_color.z = 64.0f;
        settings.tail_line.start_color.w = 96.0f;
        settings.tail_line.end_color.x = 128.0f;
        settings.tail_line.end_color.y = 128.0f;
        settings.tail_line.end_color.z = 64.0f;
        settings.tail_line.end_color.w = 0.0f;
        settings.tail_line.start_width = 3.0f;
        settings.tail_line.end_width = 2.0f;
        settings.tail_line.point_count = 20;
        settings.tail_line.has_opacity = 1;
        settings.tail_line.scales_with_distance = 0;
        settings.tail_line.pause_mask = 0;
        settings.has_tail_lines = 1;
        settings.flies_to_target = 1;

        if (sparks->create_model(&settings) == 0)
        {
            delete sparks;

            sparks = 0;
            FlushCache(0);
        }
    }

    this->sparks = (Battle392CD0Object*)sparks;
}

struct Battle3925E0Object9
{
    BattleActor* unk00;
    float unk04;
};

struct Battle3925E0Object7
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x20];
    u8 unk90[352];
    u8 unk1f0[180];
    u8 unk2a4;
    u8 unk2a5[0x8F];
    s32 unk334;
    void* unk338;
    u8 unk33c[0x1C];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0x8];
    float unk368;
    u8 unk36c;
    u8 unk36d[0x23];
    s32 unk390;
    float unk394;
    u8 unk398[0xC8];
    u8 unk460[16];
    BattleSparkEmitter* unk470;
    Battle3925E0Object9 unk474[8];
    s32 unk4b4;
    s32 unk4b8;
    s32 unk4bc;
    s32 unk4c0;
    s32 unk4c4;
};

class Battle3925E0Object5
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

    virtual void func_slot8C();

    virtual void func_slot90();

    virtual void func_slot94();

    virtual void func_slot98();

    virtual void func_slot9C();

    virtual void func_slotA0();

    virtual void func_slotA4();

    virtual void func_slotA8();

    virtual void func_slotAC();

    virtual void func_slotB0();

    virtual void func_slotB4();

    virtual void func_slotB8();

    virtual void func_slotBC();

    virtual void func_slotC0();

    virtual void func_slotC4();

    virtual void func_slotC8();

    virtual void func_slotCC();

    virtual void func_slotD0();

    virtual void func_slotD4();

    virtual void func_slotD8();

    virtual void func_slotDC();

    virtual void func_slotE0();

    virtual void func_slotE4();

    virtual void func_slotE8();

    virtual void func_slotEC();

    virtual void func_slotF0();

    virtual void func_slotF4();

    virtual void func_slotF8();

    virtual void func_slotFC(s32 value0);

    u8 unk04[0xB2C];
    FieldVec4A unkb30;
    u8 unkb40[0x40];
    FieldVec4A unkb80;
    s32 unkb90;
    u8 unkb94[0x1C];
    s32 unkbb0;
    s32 unkbb4;
    s32 unkbb8;
};

static inline float get_unit(float value, float length)
{
    return value * (1.0f / length);
}

static inline float get_height(const BattleActor* target)
{
    return target->height;
}

static inline s32 clamp_damage(s32 value)
{
    if (value < 0)
    {
        value = 0;
    }

    return value;
}

/**
 * @brief Drain the actors within 1000 units at random moments and count the HP and MP they lose. At the end the caster gets all of it, with an effect of its
 * own. If the battle ends early the caster gets what was counted so far.
 */
void BattleBloodScyllaEffect::update()
{
    Battle3925E0Object7* self = (Battle3925E0Object7*)this;
    float distance;
    FieldVec4A center;
    FieldVec4A offset;
    FieldVec4A spark_direction;
    FieldVec4A spark_rotation;
    FieldVec4A hit_position;

    if (has_missing_bits(g_battle->status->pause_flags, self->unk2a4) || g_battle->status->phase >= 9)
    {
        return;
    }

    ((BattleEffect*)self)->BattleEffect::update();

    if (g_battle->status->phase >= 6 && self->unk36c != 3)
    {
        self->unk36c = 3;
        void* caster = self->unk338;

        if (!((BattleActor*)caster)->is_down() && !is_out_of_battle((const BattleObjectB84*)caster))
        {
            lose_hp((BattleActor*)caster, -self->unk4c0, 1, 0, 0);
            lose_mp((BattleActor*)caster, -self->unk4c4, 1, 0, 0);
        }
    }

    switch (self->unk36c)
    {
    case 0:
        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < 145.0f))
        {
            self->unk36c = 1;
            ((BattleBloodScyllaEffect*)self)->create_blood_scylla_sparks();
        }

        break;
    case 1:
        center = self->unk60;
        Battle3925E0Object9* entry = self->unk474;
        s32 victim_count = self->unk4b4;

        for (s32 index = 0; index < victim_count; index++)
        {
            entry->unk04 -= g_frame_ticks;

            if (entry->unk04 <= 0.0f && (battle_random() & 0xFF) <= 0x13)
            {
                entry->unk04 = 30.0f;
                BattleActor* target = entry->unk00;

                if (!target->is_down() && !is_out_of_battle((const BattleObjectB84*)target))
                {
                    offset = target->position;
                    offset.x -= center.x;
                    offset.z -= center.z;
                    distance = offset.x * offset.x + offset.z * offset.z;
                    distance = ee_sqrt(distance);

                    if (distance - target->radius <= 1000.0f)
                    {
                        const FieldVec4A* position = &target->position;
                        spark_direction = *position;
                        spark_direction.y -= 0.5f * get_height(target);
                        vu0_subtract_xyz(&spark_direction, &spark_direction, self->unk460);
                        clear_vector((LibVector4*)&spark_rotation);
                        spark_rotation.w = 1.0f;
                        BattleSparkEmitter* sparks = self->unk470;

                        if (sparks != 0)
                        {
                            Battle3925E0Object5* spark_model = (Battle3925E0Object5*)sparks->model;
                            spark_model->unkb30 = spark_direction;
                            spark_model->unkb90 = 0;
                            spark_model->unkb80 = spark_rotation;
                            spark_model->unkbb0 = 0;
                            spark_model->unkbb4 = 0x989680;
                            spark_model->unkbb8 = 0x989680;
                            ((Battle3925E0Object5*)sparks->model)->func_slotFC((s32)spark_model);
                        }

                        hit_position = target->position;
                        hit_position.y -= 0.5f * get_height(target);
                        float direction_x = center.x - hit_position.x;
                        float direction_z = center.z - hit_position.z;
                        float inverse_distance = 1.0f / distance;
                        float radius = target->radius;
                        direction_x *= inverse_distance;
                        direction_z *= inverse_distance;
                        hit_position.x += direction_x * radius;
                        hit_position.z += direction_z * radius;
                        battle_apply_attack_hit(self->unk338, target, &hit_position, self->unk358, self->unk35c, &center, (s32)(self->unk394 * self->unk390), 0,
                                                0);
                        s32 hp_damage = target->last_hp_damage;

                        if (hp_damage < 0)
                        {
                            hp_damage = 0;
                        }

                        self->unk4c0 += hp_damage;
                        s32 mp_damage = target->last_mp_damage;

                        if (mp_damage < 0)
                        {
                            mp_damage = 0;
                        }

                        self->unk4c4 += mp_damage;
                    }
                }
            }

            entry++;
        }

        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < 240.0f))
        {
            self->unk36c = 2;
        }

        break;
    case 2:
        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < 340.0f))
        {
            self->unk36c = 3;
            void* living_caster = self->unk338;

            if (!((BattleActor*)living_caster)->is_down() && !is_out_of_battle((const BattleObjectB84*)living_caster))
            {
                lose_hp((BattleActor*)living_caster, -self->unk4c0, 1, 0, 0);
                lose_mp((BattleActor*)living_caster, -self->unk4c4, 1, 0, 0);
                void* effect_position = &self->unk60;
                void* rotation = self->unk90;
                BattleEffectSettings settings;
                settings.data = 0;
                settings.model_entry = self->unk4b8;
                settings.animation_entry = self->unk4bc;
                settings.position = (FieldVec4A*)effect_position;
                settings.rotation = (FieldVec4A*)rotation;
                settings.attacker = (BattleActor*)self->unk338;
                settings.target = (BattleActor*)self->unk334;
                BattleEffect* cure_effect = create_effect_from_settings(&settings);

                if (cure_effect != 0)
                {
                    cure_effect->follows_owner_position = 1;
                    cure_effect->follows_owner_rotation = 0;
                    cure_effect->follows_owner_direction = 0;
                }
            }
        }

        break;
    default:
        BattleSparkEmitter* remaining_sparks = self->unk470;
        bool are_sparks_done = false;

        if (remaining_sparks != 0)
        {
            if (remaining_sparks->has_live_cells() == 0)
            {
                delete self->unk470;

                self->unk470 = 0;
                are_sparks_done = true;
            }
        }
        else
        {
            are_sparks_done = 1;
        }

        if (battle_part_is_finished((BattlePartSet*)self->unk1f0) && are_sparks_done)
        {
            ((BattleBloodScyllaEffect*)self)->release_effect_with_children();
        }

        break;
    }

    self->unk368 += g_frame_ticks;
}

struct Battle392BE0Object
{
    s32 unk00;
    s32 unk04;
};

static inline s32 collect_side(BattleBloodScyllaEffect* self, bool state)
{
    Battle392BE0Object* entry = (Battle392BE0Object*)&self->victims;
    s32 count = 0;
    s32 i;
    BattleCharacterManager* target2 = g_battle->app->characters;

    for (i = 0; i < 11; i++)
    {
        void* actor = (target2->actors)[i];

        if (actor != 0 && state == (battle_get_side((BattleActor*)actor, self->attacker) & 0xFF))
        {
            entry->unk00 = (s32)actor;
            count++;
            entry->unk04 = 0;
            entry++;
        }
    }

    return count;
}

/**
 * @brief Load the effect and list the actors of one side as its victims.
 * @param model_data Model file.
 * @param animation_data Animation file.
 * @param shape_data Hit shape file, or zero.
 * @param owns_shape_data Whether the effect frees the hit shape.
 * @return One if the effect was loaded, zero otherwise.
 */
s32 BattleBloodScyllaEffect::load_blood_scylla(void* model_data, s32 animation_data, s32 shape_data, s32 owns_shape_data)
{
    if (!(load_effect((Battle3B31B0Object2*)this, model_data, animation_data, shape_data, owns_shape_data) & 0xFF))
    {
        return 0;
    }

    victim_count = collect_side(this, (battle_get_side((BattleActor*)attacker, attacker) & 0xFF) == 0);
    return 1;
}

struct Battle392CD0ObjectBase
{
    u8 unk00[0xC];
};

class Battle392CD0Object : public Battle392CD0ObjectBase
{
public:
    virtual void func_slot08(s32 value0);
};

/** @brief Delete the sparks that the effect still has. */
BattleBloodScyllaEffect::~BattleBloodScyllaEffect()
{
    Battle392CD0Object* target = sparks;

    if (target != 0)
    {
        target->func_slot08(1);
    }

    sparks = 0;
}
