#include "overlays/3253-00/skills/magnetic_field_object.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_models.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_vu0.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_element.h"
#include "overlays/3253-00/characters/character_element2.h"
#include "overlays/3253-00/characters/character_element3.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/effect_owner.h"
#include "overlays/3253-00/effects/multi_wave_object.h"
#include "overlays/3253-00/effects/ring_object.h"
#include "overlays/3253-00/effects/sphere_object.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/skills/skill_checks.h"
#include "overlays/3253-00/skills/skill_rings.h"

class BattleActor;

struct Battle39FE30Object2;
struct Battle39FE80Object2;
struct Battle39FF00Object2;
struct Battle39FF50Object3;
struct Battle3A16D0Object3;
struct ObjAAAA0;

u32 func_0010DA50();

/**
 * @brief Update the magnetic field.
 *
 * At frame 46 it spreads to 550 units and hits every opponent in reach. Until frame 263 it slows the opponents inside down and hits them again at random. Then
 * it fades out.
 *
 * TODO: My guess is that the first of the three helper objects is the visible sphere of the field.
 */
void BattleMagneticFieldEffect::update()
{
    if (!has_missing_bits(g_battle->status->pause_flags, effect_pause_mask))
    {
        BattleEffect::update();

        if (is_finished != 0 || g_battle->status->phase >= 7)
        {
            if (waves != 0)
            {
                waves->ends_when_idle = 1;
                waves = 0;
            }

            if (sphere != 0)
            {
                static_cast<BattleModelSettings&>(*sphere).release();
                sphere = 0;
            }

            if (is_finished != 0)
            {
                static_cast<BattleEffectOwner&>(*this).release();
                return;
            }
        }

        update_effect_shape_lines((BattleEffectOwner*)&pool);

        switch (state)
        {
        case 0:
            if (g_battle->status->phase >= 6)
            {
                state = 3;
            }
            else if (!(battle_get_part_frame(&part_set) < 46.0f))
            {
                state = 1;
                timer = 0.0f;
                has_started = 1;
                FieldVec4A center = position;
                BattleLightMapModel* new_sphere = new (143, D_3E39B0) BattleLightMapModel;

                if (new_sphere != 0)
                {
                    new_sphere->set_translation_vector((const LibVector4*)&center);
                    new_sphere->spot_blend_mode = 2;
                    new_sphere->segment_count = 8;
                    new_sphere->half_size = 55.0f;
                    new_sphere->color = 0x20000000;
                    new_sphere->height = 7.0f;
                    set_shared_texture((BattleBufferedModel*)new_sphere, 20, -1);
                    bool is_added = 0;

                    if (new_sphere->owner_slot08() != 0)
                    {
                        s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, new_sphere, 0, 2);

                        if (slot >= 0)
                        {
                            is_added = 1;
                            new_sphere->pool = 2;
                            new_sphere->slot = slot;
                            sphere = new_sphere;
                        }
                    }

                    if (!is_added)
                    {
                        new_sphere->destroy();
                        new_sphere = 0;
                        FlushCache(0);
                    }
                }

                if (new_sphere == 0)
                {
                    battle_show_debug_text(new (169, D_3E39B0) BattleDebugText, D_3E39D0);
                }

                BattleMultiWaveModel* new_waves = new (172, D_3E39B0) BattleMultiWaveModel;

                if (new_waves != 0)
                {
                    new_waves->segment_count = 24;
                    bool is_added = 0;

                    if (allocate_waves((BattleMultiWaveModel*)new_waves, 2) != 0)
                    {
                        set_shared_texture((BattleBufferedModel*)new_waves, 0x2C, 1);
                        center.y = -15.0f;
                        new_waves->set_translation_vector((const LibVector4*)&center);
                        new_waves->end_mode = 0;
                        new_waves->end_limit = 0.0f;
                        new_waves->follows_ground = 1;

                        if (new_waves->owner_slot08() != 0)
                        {
                            s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, new_waves, 0, 2);

                            if (slot >= 0)
                            {
                                new_waves->pool = 2;
                                new_waves->slot = slot;
                                waves = new_waves;
                                wave_timer = 12.0f;
                                is_added = 1;
                            }
                        }
                    }

                    if (!is_added)
                    {
                        new_waves->destroy();
                        new_waves = 0;
                        FlushCache(0);
                    }
                }

                if (new_waves == 0)
                {
                    battle_show_debug_text(new (200, D_3E39B0) BattleDebugText, D_3E39F0);
                }

                BattleShockWaveModel* rings = new (203, D_3E39B0) BattleShockWaveModel;

                if (rings != 0)
                {
                    set_shared_texture((BattleBufferedModel*)rings, 0x1C, 11);
                    center.y -= 30.0f;
                    rings->set_translation_vector((const LibVector4*)&center);
                    set_skill_ring_shape(rings, 0x80606060, 0x80606060, 120.0f, 20.0f, 0.0f);
                    rings->end_mode = 0;
                    rings->end_limit = 0.0f;
                    BattleWaveMotion* outer_growth = &rings->outer;
                    FieldVec4A ring_speed;
                    clear_vector((LibVector4*)&ring_speed);
                    ring_speed.x = ring_speed.y = 1500.0f;
                    FieldVec4A ring_acceleration;
                    clear_vector((LibVector4*)&ring_acceleration);
                    ring_acceleration.x = ring_acceleration.y = 400.0f;
                    outer_growth->set(ring_speed, ring_acceleration, -200.0f, -350.0f);
                    ring_speed.x = ring_speed.y = 1200.0f;
                    ring_acceleration.x = ring_acceleration.y = 300.0f;
                    BattleWaveMotion* inner_growth = &rings->inner;
                    inner_growth->set(ring_speed, ring_acceleration, -200.0f, -350.0f);
                    bool is_added = 0;

                    if (rings->owner_slot08() != 0)
                    {
                        s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, rings, 0, 2);

                        if (slot >= 0)
                        {
                            is_added = 1;
                            rings->pool = 2;
                            rings->slot = slot;
                        }
                    }

                    if (!is_added)
                    {
                        rings->destroy();
                        rings = 0;
                        FlushCache(0);
                    }
                }

                if (rings == 0)
                {
                    battle_show_debug_text(new (238, D_3E39B0) BattleDebugText, D_3E3A10);
                }

                u8 side = get_side((BattleActor*)target);
                BattleCharacterManager* characters = g_battle->app->characters;

                for (s32 i = 0; i < 11; i++)
                {
                    BattleActor* actor = characters->actors[i];

                    if (actor != 0 && side == get_side(actor) && !battle_actor_is_down(actor) && !is_out_of_battle((const BattleObjectB84*)actor) &&
                        is_actor_in_range(&center, actor, 550.0f))
                    {
                        const FieldVec4A* actor_position = &actor->position;
                        FieldVec4A hit_position = *actor_position;
                        hit_position.y -= 0.5f * get_height(actor);
                        float dx = center.x - hit_position.x;
                        float dz = center.z - hit_position.z;
                        float inverse = ee_rsqrt(1.0f, dx * dx + dz * dz);
                        float radius = actor->radius;
                        dx *= inverse;
                        dz *= inverse;
                        hit_position.x += dx * radius;
                        hit_position.z += dz * radius;
                        battle_apply_attack_hit(attacker, actor, &hit_position, attack_kind, attack_index, &center, power, 0, 0);
                    }
                }
            }

            break;
        case 1:
        {
            BattleLightMapModel* growing_sphere = sphere;

            if (growing_sphere != 0)
            {
                float growth_time = timer + g_frame_ticks;

                if (!(growth_time < 4.0f))
                {
                    state = 2;
                    growth_time = 4.0f;
                }

                timer = growth_time;
                float growth = 0.25f * growth_time;
                growing_sphere->half_size = 550.0f * growth;
                u8 alpha = (u32)(128.0f * growth);
                growing_sphere->color = alpha << 24;
            }
            else
            {
                state = 2;
            }

            break;
        }
        case 2:
        {
            BattleState* battle = g_battle;
            FieldVec4A field_center = position;
            u8 side = get_side((BattleActor*)target);
            BattleCharacterManager* characters = battle->app->characters;

            for (s32 i = 0; i < 11; i++)
            {
                BattleActor* actor = characters->actors[i];

                if (actor != 0 && side == get_side(actor) && !battle_actor_is_down(actor) && !is_out_of_battle((const BattleObjectB84*)actor) &&
                    is_actor_in_range(&field_center, actor, 550.0f))
                {
                    extend_slow_time((ObjAAAA0*)actor, 10.0f);

                    if ((func_0010DA50() & 0xFF) == 0)
                    {
                        const FieldVec4A* actor_position = &actor->position;
                        FieldVec4A hit_position = *actor_position;
                        hit_position.y -= 0.5f * get_height(actor);
                        float dx = field_center.x - hit_position.x;
                        float dz = field_center.z - hit_position.z;
                        float inverse = ee_rsqrt(1.0f, dx * dx + dz * dz);
                        float radius = actor->radius;
                        dx *= inverse;
                        dz *= inverse;
                        hit_position.x += dx * radius;
                        hit_position.z += dz * radius;
                        battle_apply_attack_hit(attacker, actor, &hit_position, attack_kind, attack_index, &field_center, 0x20, 0, 0);
                    }
                }
            }

            if (!(battle_get_part_frame(&part_set) < 263.0f))
            {
                state = 3;
                timer = 0.0f;

                if (waves != 0)
                {
                    waves->ends_when_idle = 1;
                    waves = 0;
                }
            }

            break;
        }
        case 3:
        {
            BattleLightMapModel* fading_sphere = sphere;

            if (fading_sphere != 0)
            {
                float fade_time = timer + g_frame_ticks;

                if (!(fade_time < 37.0f))
                {
                    state = 4;
                    fade_time = 37.0f;
                    static_cast<BattleModelSettings&>(*fading_sphere).release();
                    sphere = 0;
                }

                float fade = 0.027027028f * fade_time;
                timer = fade_time;
                fading_sphere->half_size = 550.0f + 200.0f * fade;
                fade = 1.0f - fade;
                u8 alpha = (u32)(128.0f * fade);
                fading_sphere->color = alpha << 24;
            }
            else if (battle_part_is_finished(&part_set))
            {
                state = 4;
            }

            break;
        }
        default:
            if (!has_live_particles((BattleEffectOwner*)&pool))
            {
                static_cast<BattleEffectOwner&>(*this).release();
            }

            break;
        }

        if (waves != 0)
        {
            wave_timer += g_frame_ticks;

            if (!(wave_timer < 12.0f))
            {
                wave_timer -= 12.0f;
                BattleMultiWaveModel* wave_model = waves;
                s32 wave_index = find_free_wave((BattleMultiWaveModel*)wave_model);

                if (wave_index >= 0)
                {
                    reset_wave((BattleMultiWaveModel*)wave_model, wave_index);
                    BattleWaveRing* outer_ring = reset_wave_ring((BattleMultiWaveModel*)wave_model, wave_index);
                    BattleWaveRing* inner_ring = outer_ring;
                    inner_ring++;
                    outer_ring->alpha_speed = -500.0f;
                    outer_ring->alpha_acceleration = -300.0f;
                    outer_ring->radius = 550.0f;
                    outer_ring->color = 0x40606080;
                    inner_ring->alpha_speed = -500.0f;
                    inner_ring->alpha_acceleration = -300.0f;
                    inner_ring->radius = 250.0f;
                    inner_ring->color = 0x40606080;
                    FieldVec4A wave_speed;
                    clear_vector((LibVector4*)&wave_speed);
                    FieldVec4A wave_acceleration;
                    clear_vector((LibVector4*)&wave_acceleration);
                    wave_speed.x = wave_speed.y = 1000.0f;
                    wave_acceleration.x = wave_acceleration.y = 20000.0f;
                    outer_ring->velocity = wave_speed;
                    outer_ring->acceleration = wave_acceleration;
                    inner_ring->velocity = wave_speed;
                    wave_acceleration.x = wave_acceleration.y = 700.0f;
                    inner_ring->acceleration = wave_acceleration;
                    start_wave((BattleMultiWaveModel*)wave_model, wave_index);
                }
            }
        }
    }
}
