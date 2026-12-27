#include "overlays/3253-00/magic/blood_scylla_object.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3454-00/battle_spark_settings.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_damage.h"
#include "overlays/3253-00/characters/character_element.h"
#include "overlays/3253-00/characters/character_element3.h"
#include "overlays/3253-00/effects/base_polygon_object.h"
#include "overlays/3253-00/effects/change_clut_object.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/spark_object.h"

class BattleActor;

struct BattleMotionPlayer;

class Battle3925E0Object5;

/**
 * @brief Show the effect that gives the caster what was drained. It follows the caster and ends by itself.
 */
void BattleBloodScyllaEffect::create_blood_scylla_cure()
{
    FieldVec4A position;
    FieldVec4A rotation;
    BattleEffect* effect = new (370, g_blood_scylla_object_cpp_name) BattleEffect;

    if (effect != 0)
    {
        BattleActorBody* caster = (BattleActorBody*)attacker;
        effect->set_actors(caster, caster);
        position = caster->position;
        effect->position = position;
        rotation = *(FieldVec4A*)&caster->rotation;
        *(FieldVec4A*)&effect->rotation = rotation;
        effect->unk458[0] = 0;
        effect->ends_itself = 1;
        effect->waits_for_particles = 1;
        effect->follows_owner_position = 1;
        effect->follows_owner_rotation = 0;
        bool has_failed = true;

        if (effect->load((void*)cure_model_data, cure_animation_data, 0, 0) & 0xFF)
        {
            s32 slot = g_battle->app->effects->add(effect, 1, 2);

            if (slot >= 0)
            {
                effect->pool = 2;
                effect->slot = slot;
                effect->end_mode = 3;
                has_failed = false;
                effect->end_limit = 0;
            }
        }

        if (has_failed)
        {
            delete effect;
            effect = 0;
            FlushCache(0);
        }

        if (effect == 0)
        {
            battle_show_debug_text(new (408, g_blood_scylla_object_cpp_name) BattleDebugText, g_blood_scylla_cure_effect_text);
        }
    }
}

/**
 * @brief Make the sparks that fly from the targets to a point 200 units above the effect.
 */
void BattleBloodScyllaEffect::create_blood_scylla_sparks()
{
    BattleSparkEmitter* sparks = new (305, g_blood_scylla_object_cpp_name) BattleSparkEmitter;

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

    if (sparks == 0)
    {
        battle_show_debug_text(new (354, g_blood_scylla_object_cpp_name) BattleDebugText, g_blood_scylla_object_particle_text);
    }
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
    u8 unk398[0xB8];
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

/**
 * @brief Read the height of an actor.
 * @param target Actor to read.
 * @return Height.
 */
static inline float get_height(const BattleActor* target)
{
    return target->height;
}

/**
 * @brief Turn a negative loss into zero.
 * @param value HP or MP that an actor lost.
 * @return Loss, at least zero.
 */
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
            lose_hp((BattleActor*)caster, -self->unk4c0, 1);
            lose_mp((BattleActor*)caster, -self->unk4c4, 1);
        }
    }

    switch (self->unk36c)
    {
    case 0:
        if (!(((BattleEffectBody*)self)->motion_player.get_frame() < 145.0f))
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
                        battle_apply_attack_hit(self->unk338, target, &hit_position, self->unk358, self->unk35c, &center, 0x100, 0, 0);
                        self->unk4c0 += clamp_damage(target->last_hp_damage);
                        self->unk4c4 += clamp_damage(target->last_mp_damage);
                    }
                }
            }

            entry++;
        }

        if (!(((BattleEffectBody*)self)->motion_player.get_frame() < 240.0f))
        {
            self->unk36c = 2;
        }

        break;
    case 2:
        if (!(((BattleEffectBody*)self)->motion_player.get_frame() < 340.0f))
        {
            self->unk36c = 3;
            void* living_caster = self->unk338;

            if (!((BattleActor*)living_caster)->is_down() && !is_out_of_battle((const BattleObjectB84*)living_caster))
            {
                lose_hp((BattleActor*)living_caster, -self->unk4c0, 1);
                lose_mp((BattleActor*)living_caster, -self->unk4c4, 1);
                create_blood_scylla_cure();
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

        if (((BattleEffectBody*)self)->motion_player.is_finished() && are_sparks_done)
        {
            static_cast<BattleEffectOwner&>(*this).release();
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

/**
 * @brief List the actors of one side as victims of the effect.
 * @param self Effect to work on.
 * @param is_enemy Side to list.
 * @return Number of victims.
 */
static inline s32 list_victims(BattleBloodScyllaEffect* self, bool is_enemy)
{
    Battle392BE0Object* entry = (Battle392BE0Object*)&self->victims;
    s32 count = 0;
    s32 i;
    BattleCharacterManager* actors = g_battle->app->characters;

    for (i = 0; i < 11; i++)
    {
        BattleActor* actor = actors->actors[i];

        if (actor != 0 && is_enemy == actor->is_enemy)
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

    victim_count = list_victims(this, ((BattleActor*)attacker)->is_enemy == 0);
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
