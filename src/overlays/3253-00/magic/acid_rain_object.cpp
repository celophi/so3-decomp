#include "overlays/3253-00/magic/acid_rain_object.h"
#include "overlays/3253-00/magic/magic_common.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3253-00/characters/character_element.h"
#include "overlays/3253-00/characters/character_element3.h"
#include "overlays/3253-00/effects/base_polygon_object.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/effect_owner.h"
#include "overlays/3253-00/effects/root_particle_object.h"
#include "overlays/3253-00/interface/effect_manager.h"

class Battle394120Object7;
struct Battle394120Object8;

/**
 * @brief Stop the particles and go to the last step, in which the light of the rain goes out.
 * @param effect Effect to work on.
 */
void fade_out_acid_rain(void* effect)
{
    stop_effect_emitters((u8*)effect + 0xD0);
    ((u8*)effect)[0x1AC] = 2;
}

struct Battle394120Object4
{
    u8 unk00[0x60];
    u8 unk60[112];
    u8 unkd0[20];
    u8 unke4;
    u8 unke5[0x8F];
    BattleActor* unk174;
    void* unk178;
    u8 unk17c[0x1C];
    s32 unk198;
    s32 unk19c;
    u8 unk1a0[0x8];
    float unk1a8;
    u8 unk1ac;
    u8 unk1ad[0x24];
    s8 unk1dd;
    u8 unk1de[0x3E];
    BattleActor* unk220[11];
    s32 unk24c;
    Battle394120Object7* unk250;
    u8 unk254[0x4];
    Battle394120Object8* unk258;
    float unk25c;
};

struct Battle394120Object8
{
    u8 unk00[0x22C];
    float unk22c;
};

struct Battle394120Object2
{
    u8 unk00[0x78];
    BattleActor* unk78[1];
};

class Battle394120Object7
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

    virtual void func_slot5C(s32 value0, s32 value1);
};

/**
 * @brief Read the height of an actor.
 * @param target Actor to read.
 * @return Height.
 */
static inline float height_of(const BattleActor* target)
{
    return target->height;
}

/**
 * @brief Let the rain fall for 150 ticks. Smoke rises at random from the actors within 750 units on the side of the target, and each of them takes the spell
 * once. The light of the rain comes up at the start and goes out at the end.
 */
void BattleAcidRainEffect::update()
{
    if (!has_missing_bits(g_battle->status->pause_flags, unk2a4))
    {
        BattleModelEffect::update();
        Battle394120Object4* self = (Battle394120Object4*)this;
        u8 step = self->unk1ac;
        float time = self->unk1a8;

        switch (step)
        {
        case 0:
            float light_strength = self->unk25c;
            float rising_strength = 0.033333335f * (light_strength * time);
            rising_strength = ee_max(rising_strength, light_strength);
            Battle394120Object8* target = self->unk258;
            target->unk22c = rising_strength;

            if (!(time < 30.0f))
            {
                self->unk1ac = 1;
            }

            break;
        case 1:
            s32 hit_count = self->unk24c;
            s32 has_smoke = self->unk250 != 0;
            BattleActor* chosen = self->unk174;
            u8 target_side = chosen->is_enemy;
            Battle394120Object2* manager = (Battle394120Object2*)chosen->owner;

            if (manager != 0)
            {
                float random_x = 1.0f - 2.0f * battle_random_fraction();
                float random_z = 1.0f - 2.0f * battle_random_fraction();

                for (s32 index = 0; index < 0xB; index++)
                {
                    bool is_first_hit = 1;
                    BattleActor* target = manager->unk78[index];
                    s32 hit_index = 0;

                    while (hit_index < hit_count)
                    {
                        if (self->unk220[hit_index] == target)
                        {
                            is_first_hit = 0;
                            break;
                        }

                        hit_index++;
                    }

                    if (target != 0 && !battle_actor_is_down(target) && !is_out_of_battle((const BattleObjectB84*)target) &&
                        target_side == get_actor_side(target))
                    {
                        FieldVec4A* position = &target->position;
                        vu0_load_bounds_vf1_vf2(position, self->unk60);
                        vu0_sub_xyz_vf24_vf1_vf2_mul_xyz_vf24_vf24_vf24();
                        vu0_link_ones_vf25();
                        vu0_link_sum_start_vf24();
                        vu0_link_sum_finish_vf24();
                        vu0_link_sqrt_vf24();
                        vu0_link_wait_q();
                        vu0_addq_x_vf24_vf0_q();

                        if (vu0_read_vf24_x() <= 750.0f && has_smoke != 0)
                        {
                            if ((battle_random() & 0xFF) <= 0x55)
                            {
                                FieldVec4A smoke_position = *position;
                                float reach = 1.5f * (float)target->radius;
                                smoke_position.x += random_x * reach;
                                smoke_position.z += random_z * reach;
                                smoke_position.y -= 0.75f * height_of(target);
                                self->unk250->func_slot5C((s32)&smoke_position, 1);

                                if (is_first_hit)
                                {
                                    battle_apply_attack_hit(self->unk178, target, &smoke_position, self->unk198, self->unk19c, 0, 0x100, 0, 0);
                                    self->unk220[hit_count] = target;
                                    self->unk24c++;
                                }
                            }
                        }
                    }
                }
            }

            if (!(time < 150.0f))
            {
                time = 0.0f;
                self->unk1ac = 2;
                stop_effect_emitters(self->unkd0);
            }

            break;
        case 2:
            float falling_strength = self->unk25c * (1.0f - 0.008333334f * time);
            float new_strength = falling_strength;
            new_strength = ee_min(new_strength, 0.0f);
            self->unk258->unk22c = new_strength;

            if (!(time < 120.0f))
            {
                self->unk1dd = 1;
                self->unk1ac++;
            }

            break;
        default:
            self->unk1dd = 1;
            break;
        }

        time += D_1B66B4;
        self->unk1a8 = time;
    }
}

struct Battle394640Object2;
struct Battle394640Object4;

extern u8 D_3E93A8[];

class Battle394640Object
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

    virtual u8 func_slot50(s32 value0, s32 value1, s32 value2);

    u8 unk04[0xCC];
    s32 unkd0;
    s32 unkd4;
};

struct Battle394640Object3
{
    u8 unk00[0x50];
    s32 unk50;
    u8 unk54[0xC];
    FieldVec4A unk60;
    u8 unk70[0x104];
    Battle394640Object4* unk174;
    u8 unk178[0xC8];
    Battle394640Object* unk250;
    s32 unk254;
    Battle394640Object2* unk258;
    float unk25c;
};

struct Battle394640Object4
{
    u8 unk00[0x60];
    FieldVec4A unk60;
};

struct Battle394640Object2
{
    u8 unk00[0x22C];
    float unk22c;
};

/**
 * @brief Load the effect on the ground below its target, make the smoke for its hits and turn its light off.
 * @param effect Effect to work on.
 * @param model_data Model file.
 * @param shape_data Hit shape file, or zero.
 * @param owns_shape_data Whether the effect frees the hit shape.
 * @return One if the effect was loaded, zero otherwise.
 */
s32 load_acid_rain(void* effect, void* model_data, s32 shape_data, s32 owns_shape_data)
{
    Battle394640Object3* self = (Battle394640Object3*)effect;

    if (load_model_effect((Battle3B3C00Object2*)self, model_data, shape_data, owns_shape_data) == 0)
    {
        return 0;
    }

    Battle394640Object* smoke = (Battle394640Object*)operator new(0x220, 98, D_3E9370);

    if (smoke != 0)
    {
        smoke = (Battle394640Object*)func_003977C0((Battle39DE90Object*)smoke);
    }

    if (smoke != 0)
    {
        bool has_failed = true;

        if (smoke->func_slot50(self->unk254, 0, 0) & 0xFF)
        {
            s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, smoke, 1, 0);

            if (slot >= 0)
            {
                self->unk250 = smoke;
                has_failed = 0;
                smoke->unkd0 = 0;
                smoke->unkd4 = slot;
            }
        }

        if (has_failed)
        {
            smoke->func_slot10();
            smoke = 0;
            FlushCache(0);
        }
    }

    if (smoke == 0)
    {
        battle_show_debug_text(new (116, D_3E9370) BattleDebugText, D_3E9390);
    }

    FieldVec4A position = self->unk174->unk60;
    position.y = get_ground_height(&position);
    self->unk60 = position;
    self->unk258 = (Battle394640Object2*)func_004A0FC0(self->unk50, D_3E93A8);
    self->unk25c = self->unk258->unk22c;
    self->unk258->unk22c = 0.0f;
    return 1;
}
