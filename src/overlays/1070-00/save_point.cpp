#include "include_asm.h"
#include "angle.h"
#include "overlays/1070-00/debug_build.h"
#include "main/resident_data.h"
#include "main/sound.h"
#include "overlays/1067-00/field_delta.h"
#include "overlays/1067-00/field_frame.h"
#include "overlays/1067-00/HeroCharacter.h"
#include "overlays/1067-00/save_point.h"
#include "overlays/1067-00/FldScenario.h"
#include "overlays/1067-00/DummyCharacter.h"
#include "overlays/lib/animation.h"
#include "overlays/lib/camera_context.h"
#include "overlays/lib/model.h"
#include "overlays/lib/scene_objects.h"
#include "overlays/lib/vector_inlines.h"

#define SAVE_DISTANCE 90.0f
#define APPROACH_SOUND 0xB

#define METAL_ALPHA_STEP 0.075f
#define METAL_SPREAD_LIMIT 30.0f
#define METAL_SPREAD_STEP 1.5f
#define METAL_CLOSED_OFFSET 5.0f

#define PITCHING_RAISED_OFFSET -130.0f
#define PITCHING_STEP 8.0f
#define BOB_HEIGHT 10.0f
#define BOB_PERIOD_TICKS 100.0f

extern const char g_metal00_text[];
extern const char g_metal01_text[];
extern const char g_dummy_pitching_text[];

/** @brief Destroy the object. */
FieldSavePoint::~FieldSavePoint()
{
}

/**
 * @brief Unload the actor and forget the models found in its scene.
 * @param value Release mode; the release ring passes zero.
 */
void FieldSavePoint::unload(s32 value)
{
    FieldAnimatedActor::unload(value);
    pitching_model = 0;
    metal01_model = 0;
    metal00_model = 0;
}

/**
 * @brief Test the actor's flags.
 * @param actor Actor to test.
 * @param mask Flags to test.
 * @return One when any flag in the mask is set, otherwise zero.
 */
static inline u8 actor_test_flags(FieldAnimatedActor* actor, u32 mask)
{
    return (actor->actor_flags & mask) ? 1 : 0;
}

/**
 * @brief Store a model's color modulation and recompute its combined color factor.
 * @param model Model to tint.
 * @param modulation Color modulation to store.
 */
static inline void set_model_color_modulation(LibColorModel* model, const LibVector4* modulation)
{
    copy_vector(&model->color_modulation, modulation);
    vu0_multiply_xyzw(&model->combined_color_factor, &model->base_color_factor, &model->color_modulation);
}

/**
 * @brief Find a color model in a scene.
 * @param scene Scene to search.
 * @param name Model name.
 * @return The model, or null.
 */
static inline LibColorModel* find_color_model(LibScene* scene, const char* name)
{
    return static_cast<LibColorModel*>(lib_find_named_entry(static_cast<LibEntryManager*>(scene), name));
}

/** @brief Put a save point that just loaded on the ground, or start its motion once that is loaded. */
inline void FieldSavePoint::settle()
{
    if (motions_pending)
    {
        if (!FieldAnimatedActor::load_next_animations() && !actor_test_flags(this, ACTOR_FLAG_FLYING))
        {
            position.y = query_ground_height();
        }
        else
        {
            FieldMotionList* list = motion_list;
            list->loop_count = MOTION_LOOPS_FOREVER;
            list->callback = 0;
        }
    }
}

/** @brief Look the two metal models up in the scene. */
inline void FieldSavePoint::find_metal_models()
{
    if (!metal00_model && scene)
    {
        metal00_model = find_color_model(scene, g_metal00_text);
    }

    if (!metal01_model && scene)
    {
        metal01_model = find_color_model(scene, g_metal01_text);
    }
}

/**
 * @brief Make the metal parts solid and spread them while the player is close, and undo it otherwise.
 * @param near Whether the player is close.
 */
inline void FieldSavePoint::step_metal(bool near)
{
    if (near)
    {
        if (metal_alpha < 1.0f)
        {
            metal_alpha += METAL_ALPHA_STEP * field_frame_ticks();
        }

        if (metal_spread < METAL_SPREAD_LIMIT)
        {
            metal_spread += METAL_SPREAD_STEP * field_frame_ticks();
        }
    }
    else
    {
        if (metal_alpha > SAVE_POINT_ALPHA_AWAY)
        {
            metal_alpha -= METAL_ALPHA_STEP * field_frame_ticks();
        }

        if (metal_spread > 0.0f)
        {
            metal_spread -= METAL_SPREAD_STEP * field_frame_ticks();
        }
    }
}

/**
 * @brief Raise the middle part while the player is close, lower it otherwise, and advance its bobbing.
 * @param near Whether the player is close.
 */
inline void FieldSavePoint::step_pitching(bool near)
{
    if (near)
    {
        if (pitching_offset > PITCHING_RAISED_OFFSET)
        {
            pitching_offset -= PITCHING_STEP * field_frame_ticks();

            if (pitching_offset < PITCHING_RAISED_OFFSET)
            {
                pitching_offset = PITCHING_RAISED_OFFSET;
            }
        }
    }
    else if (pitching_offset < 0.0f)
    {
        pitching_offset += PITCHING_STEP * field_frame_ticks();

        if (pitching_offset > 0.0f)
        {
            pitching_offset = 0.0f;
        }
    }

    bob_phase += TWO_PI / BOB_PERIOD_TICKS * field_frame_ticks();

    if (bob_phase > TWO_PI)
    {
        bob_phase = 0.0f;
    }
}

/**
 * @brief Play the sound once when the player comes close, and again only after the middle part is back down.
 * @param near Whether the player is close.
 */
inline void FieldSavePoint::play_approach_sound(bool near)
{
    if (near && !approach_sound_played)
    {
        approach_sound_played = 1;
        resident_sound_play(g_sound, APPROACH_SOUND, 0, 0, RESIDENT_SOUND_VOLUME_FULL, RESIDENT_SOUND_PAN_CENTRE, 0);
    }

    if (approach_sound_played && pitching_offset >= 0.0f)
    {
        approach_sound_played = false;
    }
}

/** @brief Open up while the player is close, close again otherwise, and tell the field whether they can save. */
void FieldSavePoint::update()
{
    if (g_field_context_ref->context->state_flags.menu_open || field_event_skip_prompt_open(g_field_context_ref))
    {
        return;
    }

    if (!is_active())
    {
        settle();
        FieldObject::update();
        return;
    }

    FieldAnimatedActor::update();

    if (!scene)
    {
        return;
    }

    FieldMotionNode* node = motion_list->current;

    if (node && node->animation)
    {
        lib_animation_apply_frame(node->animation, animation_frame, 0);
        animation_frame += field_frame_ticks();
    }

    bool near = false;
    FieldObject* player = g_field_context_ref->context->player;
    FieldDelta delta = field_delta(player->position, position);

    if (field_length(delta) < SAVE_DISTANCE)
    {
        near = true;
    }

    find_metal_models();
    step_metal(near);

    if (metal00_model && metal01_model)
    {
        FieldVec4A vector(1.0f, 1.0f, 1.0f, metal_alpha);
        set_model_color_modulation(metal00_model, reinterpret_cast<const LibVector4*>(&vector));
        set_model_color_modulation(metal01_model, reinterpret_cast<const LibVector4*>(&vector));
        vector = *reinterpret_cast<const FieldVec4A*>(&metal00_model->translation);
        vector.y = -metal_spread - METAL_CLOSED_OFFSET;
        metal00_model->set_translation_vector(reinterpret_cast<const LibVector4*>(&vector));
        vector = *reinterpret_cast<const FieldVec4A*>(&metal01_model->translation);
        vector.y = metal_spread + METAL_CLOSED_OFFSET;
        metal01_model->set_translation_vector(reinterpret_cast<const LibVector4*>(&vector));
    }

    if (!pitching_model)
    {
        if (scene)
        {
            pitching_model = find_color_model(scene, g_dummy_pitching_text);
        }
    }
    else
    {
        step_pitching(near);
        FieldVec4A pitching_position = *reinterpret_cast<const FieldVec4A*>(&pitching_model->translation);
        pitching_position.y = pitching_offset + (-BOB_HEIGHT + BOB_HEIGHT * lib_sine_degree9(bob_phase));
        pitching_model->set_translation_vector(reinterpret_cast<const LibVector4*>(&pitching_position));
    }

    play_approach_sound(near);
    g_field_context_ref->context->near_save_point = near;
}
