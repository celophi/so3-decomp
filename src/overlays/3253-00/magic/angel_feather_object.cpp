#include "overlays/3253-00/magic/angel_feather_object.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3454-00/battle_models.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/effects/base_polygon_object.h"
#include "overlays/3253-00/effects/change_clut_object.h"
#include "overlays/3253-00/effects/effect_owner.h"
#include "overlays/3253-00/effects/multi_wave_object.h"
#include "overlays/3253-00/effects/sphere_object.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/system/battle_setup.h"

struct Battle393750Object;

struct Battle393750Object2
{
    u8 unk00[0x290];
    u8 unk290[212];
    float unk364;
    u8 unk368[0xE8];
    Battle393750Object* unk460;
};

struct Battle393750Object
{
    u8 unk00[0xA52];
    s8 unka56;
};

/**
 * @brief Stop the particles. On the first call also stop the sounds and let the waves of light run out.
 * @param self Effect to work on.
 */
void fade_out_angel_feather(Battle393750Object2* self)
{
    stop_effect_emitters(self->unk290);

    if (self->unk364 == 0.0f)
    {
        ((BattleEffectOwner*)self->unk290)->BattleEffectOwner::fade_out();
        Battle393750Object* waves = self->unk460;

        if (waves != 0)
        {
            waves->unka56 = 1;
            self->unk460 = 0;
        }
    }

    self->unk364 += g_frame_ticks;
}

class BattleActor;
struct BattleIndexedData;

struct BattleIndexedDataBlock;

struct Battle393AA0Object5;
/**
 * @brief Start one more wave of light around the target, as wide as the target.
 * @param self Effect to work on.
 * TODO: My guess is that the two vectors of a ring are its speed and its acceleration.
 */
void start_angel_feather_wave(BattleAngelFeatherEffect* self)
{
    FieldVec4A speed;
    FieldVec4A acceleration;
    void* waves = self->waves;

    if (waves != 0)
    {
        s32 wave_index = find_free_wave((BattleMultiWaveModel*)waves);

        if (wave_index >= 0)
        {
            reset_wave((BattleMultiWaveModel*)waves, wave_index);
            reset_wave((BattleMultiWaveModel*)waves, wave_index);
            BattleWaveRing* inner_ring = reset_wave_ring((BattleMultiWaveModel*)waves, wave_index);
            BattleWaveRing* outer_ring = inner_ring;
            outer_ring = (BattleWaveRing*)((u8*)outer_ring + 0x50);
            float radius = ((BattleActor*)self->target)->radius - 50.0f;
            radius = ee_max(radius, 1.0f);
            inner_ring->alpha_speed = -100.0f;
            inner_ring->alpha_acceleration = -30.0f;
            inner_ring->radius = 30.0f + radius;
            inner_ring->color = 0x20808080;
            outer_ring->alpha_speed = -100.0f;
            outer_ring->alpha_acceleration = -30.0f;
            outer_ring->radius = radius;
            outer_ring->color = 0x20808080;
            clear_vector((LibVector4*)&speed);
            float start_speed = 500.0f;
            speed.y = start_speed;
            clear_vector((LibVector4*)&acceleration);
            speed.x = start_speed;
            acceleration.x = acceleration.y = 200.0f;
            inner_ring->velocity = speed;
            inner_ring->acceleration = acceleration;
            outer_ring->velocity = speed;
            outer_ring->acceleration = acceleration;
            start_wave((BattleMultiWaveModel*)waves, wave_index);
        }
    }
}

struct Battle393910Object2
{
    u8 unk00[0xA52];
    s8 unka56;
};

/**
 * @brief Keep the effect at its target and start a wave of light every 8 ticks. It stops with its animation or when the battle is over, and finishes once its
 * particles are gone.
 */
void BattleAngelFeatherEffect::update()
{
    u8 pause_mask = effect_pause_mask;
    BattleStatus* status = g_battle->status;

    if (has_missing_bits(status->pause_flags, pause_mask) || status->phase >= 9)
    {
        return;
    }

    func_003AD2A0((BattleEffect*)this);
    u8 step = state;

    switch (step)
    {
    case 0:
        if (g_battle->status->phase >= 6)
        {
            state = step + 1;
        }
        else
        {
            advance_body_motion(this, 0, 0, 1.0f);

            if (!(timer < 8.0f))
            {
                start_angel_feather_wave(this);
                timer = 0.0f;
            }

            if (!battle_part_is_finished(&part_set))
            {
                FieldVec4A position = ((BattleActor*)this->target)->position;
                Battle3773A0Object* emitter = (Battle3773A0Object*)get_effect_emitter((u8*)&pool, 0);

                if (emitter != 0)
                {
                    position.y += emitter->unk24;
                }

                this->position = position;
            }
            else
            {
                stop_effect_emitters(&pool);
                state++;
                Battle393910Object2* waves = (Battle393910Object2*)this->waves;

                if (waves != 0)
                {
                    waves->unka56 = 1;
                    this->waves = 0;
                }
            }
        }

        break;
    case 1:
        if (!has_live_particles((BattleEffectOwner*)&pool))
        {
            is_finished = 1;
        }

        break;
    }

    timer += g_frame_ticks;
}

struct Battle393AA0Object2
{
    u8 unk00[0x70];
    FieldVec4A unk70;
    u8 unk80[0x6B];
    s8 unkeb;
    u8 unkec[0x1A4];
    u8 unk290[164];
    Battle393AA0Object5* unk334;
    u8 unk338[0x118];
    BattleBufferedModel* unk460;
};

struct Battle393AA0Object6
{
    u8 unk00[0x1E0];
    s32 unk1e0;
    s32 unk1e4;
};

struct Battle393AA0Object5
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x630];
    float unk698;
};

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Load the effect, scale it to the size of its target and make the object that draws its waves of light.
 * @param self Object to work on.
 * @param model_data Model file.
 * @param animation_data Animation file.
 * @param shape_data Hit shape file, or zero.
 * @param owns_shape_data Whether the effect frees the hit shape.
 * @return One if the effect was loaded, zero otherwise.
 */
s32 load_angel_feather(Battle393AA0Object2* self, void* model_data, s32 animation_data, s32 shape_data, s32 owns_shape_data)
{
    BattleIndexedData common_files;
    LibChunkData image_table;
    FieldVec4A center;
    FieldVec4A scale;

    if (load_effect((Battle3B31B0Object2*)self, model_data, animation_data, shape_data, owns_shape_data) == 0)
    {
        return 0;
    }

    self->unkeb = 0;
    get_target_scale((BattleEffectOwner*)self->unk290, &scale, 2);
    self->unk70 = scale;
    BattleBufferedModel* waves = (BattleBufferedModel*)operator new(0xA60, 91, D_3E92D0);

    if (waves != 0)
    {
        waves = (BattleBufferedModel*)func_0039B6A0((BattleEffectBody*)waves);
    }

    if (waves != 0)
    {
        bool was_added = false;

        if (allocate_waves((BattleMultiWaveModel*)waves, 3) != 0)
        {
            s32 texture = get_effect_texture(g_battle->app->clut_changer);
            set_indexed_data((CachedDescriptorF2520*)&common_files, (BattleIndexedDataBlock*)g_battle->status->common_file);
            (&image_table)->func_00456D60((LibResourceChunkHeader*)battle_get_indexed_entry(&common_files, 3));
            set_effect_texture(waves, texture, ((Battle393AA0Object6*)image_table.data)->unk1e0,
                               ((Battle393AA0Object6*)image_table.data)->unk1e4, 4);
            center = self->unk334->unk60;
            center.y -= 0.5f * self->unk334->unk698;
            waves->set_translation_vector((const LibVector4*)&center);
            waves->unk949 = 1;
            waves->end_mode = 0;
            waves->end_limit = 0.0f;

            if (waves->owner_slot08() != 0)
            {
                s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, waves, 0, 2);

                if (slot >= 0)
                {
                    was_added = true;
                    waves->pool = 2;
                    waves->slot = slot;
                    self->unk460 = waves;
                }
            }
        }

        if (!was_added)
        {
            waves->destroy();
            waves = 0;
            FlushCache(0);
        }
    }

    if (waves == 0)
    {
        battle_show_debug_text(new (133, D_3E92D0) BattleDebugText, D_3E92F0);
    }

    return 1;
}
#pragma pop

/** @brief Destroy the object. */
BattleAngelFeatherEffect::~BattleAngelFeatherEffect()
{
}
