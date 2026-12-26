#include "overlays/3454-00/magic/acid_rain_object.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3454-00/battle_root_particle.h"

/**
 * @brief Stop the particles and go to the last step, in which the light of the rain goes out.
 * @param effect Effect to work on.
 */
void fade_out_acid_rain(void* effect)
{
    stop_effect_emitters((u8*)effect + 0xD0);
    ((u8*)effect)[0x1AC] = 2;
}

struct Battle394120Object8
{
    u8 unk00[0x22C];
    float unk22c;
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
    BattleAcidRainEffect* self = (BattleAcidRainEffect*)this;

    if (!has_missing_bits(g_battle->status->pause_flags, self->effect_pause_mask))
    {
        ((BattleModelEffect*)self)->BattleModelEffect::update();
        u8 step = self->state;
        float time = self->timer;

        switch (step)
        {
        case 0:
            float light_strength = self->light_strength;
            float rising_strength = 0.033333335f * (light_strength * time);
            rising_strength = ee_max(rising_strength, light_strength);
            Battle394120Object8* target = (Battle394120Object8*)self->light;
            target->unk22c = rising_strength;

            if (!(time < 30.0f))
            {
                self->state = 1;
            }

            break;
        case 1:
            s32 hit_count = self->hit_count;
            s32 has_smoke = (Battle394120Object7*)self->smoke != 0;
            s32 target_side = battle_get_side((BattleActor*)self->target, self->attacker) & 0xFF;
            BattleCharacterManager* manager = (BattleCharacterManager*)((BattleActor*)self->target)->owner;

            if (manager != 0)
            {
                float random_x = 1.0f - 2.0f * battle_random_fraction();
                float random_z = 1.0f - 2.0f * battle_random_fraction();

                for (s32 index = 0; index < 0xB; index++)
                {
                    bool is_first_hit = 1;
                    BattleActor* target = manager->actors[index];
                    s32 hit_index = 0;

                    while (hit_index < hit_count)
                    {
                        if (self->hit_actors[hit_index] == target)
                        {
                            is_first_hit = 0;
                            break;
                        }

                        hit_index++;
                    }

                    if (target != 0 && !target->is_down() && !is_out_of_battle((const BattleObjectB84*)target) &&
                        (target_side & 0xFF) == (battle_get_side(target, self->attacker) & 0xFF))
                    {
                        FieldVec4A* position = &target->position;
                        vu0_load_bounds_vf1_vf2(position, &self->position);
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
                                ((Battle394120Object7*)self->smoke)->func_slot5C((s32)&smoke_position, 1);

                                if (is_first_hit)
                                {
                                    battle_apply_attack_hit(self->attacker, target, &smoke_position, self->attack_kind, self->attack_index, 0, 0x100, 0, 0);
                                    self->hit_actors[hit_count] = target;
                                    self->hit_count++;
                                }
                            }
                        }
                    }
                }
            }

            if (!(time < 150.0f))
            {
                time = 0.0f;
                self->state = 2;
                stop_effect_emitters(&self->pool);
            }

            break;
        case 2:
            float falling_strength = self->light_strength * (1.0f - 0.008333334f * time);
            float new_strength = falling_strength;
            new_strength = ee_min(new_strength, 0.0f);
            ((Battle394120Object8*)self->light)->unk22c = new_strength;

            if (!(time < 120.0f))
            {
                self->is_finished = 1;
                self->state++;
            }

            break;
        default:
            self->is_finished = 1;
            break;
        }

        time += g_frame_ticks;
        self->timer = time;
    }
}

extern u8 D_3E41F0[];

/**
 * @brief Load the effect on the ground below its target, make the smoke for its hits and turn its light off.
 * @param model_data Model file.
 * @param shape_data Hit shape file, or zero.
 * @param owns_shape_data Whether the effect frees the hit shape.
 * @return One if the effect was loaded, zero otherwise.
 */
u8 BattleAcidRainEffect::load(void* model_data, s32 shape_data, s32 owns_shape_data)
{
    // TODO: The order of the registers only matches with this copy and a new in two steps; I haven't worked out what the original did.
    BattleRootParticle* smoke;
    BattleAcidRainEffect* self = (BattleAcidRainEffect*)(void*)this;

    if (load_model_effect((Battle3B3C00Object2*)self, model_data, shape_data, owns_shape_data) == 0)
    {
        return 0;
    }

    smoke = (BattleRootParticle*)operator new(sizeof(BattleRootParticle), 0);

    if (smoke != 0)
    {
        smoke = (BattleRootParticle*)construct_root_particle(smoke);
    }

    if (smoke != 0)
    {
        bool has_failed = true;

        if (smoke->load((void*)self->smoke_data, 0, 0) & 0xFF)
        {
            s32 slot = g_battle->app->effects->add(smoke, 1, 0);

            if (slot >= 0)
            {
                self->smoke = smoke;
                has_failed = false;
                smoke->pool = 0;
                smoke->slot = slot;
            }
        }

        if (has_failed)
        {
            smoke->destroy();
            FlushCache(0);
        }
    }

    FieldVec4A position = ((BattleActor*)self->target)->position;
    position.y = get_ground_height(&position);
    self->position = position;
    self->light = (LibLight*)self->model->lib_find_light_entry((const char*)D_3E41F0);
    self->light_strength = self->light->color.w;
    self->light->color.w = 0.0f;
    return 1;
}
