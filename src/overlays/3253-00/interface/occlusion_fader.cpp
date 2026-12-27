#include "overlays/3454-00/battle_occlusion_fader.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/lib/shape.h"

struct Battle2705C0Object6;

void set_model_color_factor(Battle2705C0Object6* self, const FieldVec4A* color, s32 index);

/** @brief Fade out actors that come too close to the camera and fade them in again when they are gone. */
void BattleOcclusionFader::update()
{
    LibMatrix44Value projection;
    LibMatrix44Value view;
    FieldVec4A color;
    FieldVec4A restored_color;
    s32 index;
    BattleState* battle = g_battle;
    s32 phase = battle->status->phase;

    if (phase <= 0 || phase >= 9)
    {
        return;
    }

    BattleCharacterManager* characters = battle->app->characters;
    BattleCamera* camera = battle->get_app()->camera;

    if (camera == 0 || characters == 0)
    {
        return;
    }

    if (g_hidden_actor_count > 0)
    {
        if (camera->filter_step == 0)
        {
            camera->filter_step = 1;
        }
    }
    else if (camera->filter_step == 2)
    {
        camera->filter_step = 3;
    }

    sphere.w = 78.0f * camera->distance_scale;

    if (!(sphere.w <= 170.0f))
    {
        sphere.w = 170.0f;
    }
    else if (sphere.w < 60.0f)
    {
        sphere.w = 60.0f;
    }

    float transform_scale = shape_transform_matrices(camera->camera, &projection, &view);
    g_shape_test_mask = 0xFF;
    g_second_shape_test_mask = 0xFF;
    index = 0;
    float alpha_step = 0.125f * g_battle->get_frame_ticks();

    do
    {
        BattleActor* actor = characters->actors[index];

        if (actor != 0 && actor->object_kind == 0 && actor->is_changing_equipment == 0 && actor->fades_when_blocking_view != 0)
        {
            if (collision_hits_sphere(&actor->ground_shape, (const LibVector4*)&sphere, &projection, transform_scale) != 0)
            {
                color = actor->view_color_factor;
                color.w -= alpha_step;

                if (color.w < 0.0f)
                {
                    color.w = 0.0f;
                }

                set_model_color_factor((Battle2705C0Object6*)actor, &color, 0);
            }
            else
            {
                restored_color = actor->view_color_factor;
                restored_color.w += alpha_step;

                if (!(restored_color.w <= 1.0f))
                {
                    restored_color.w = 1.0f;
                }

                set_model_color_factor((Battle2705C0Object6*)actor, &restored_color, 0);
            }
        }

        index++;
    } while (index < BattleCharacterManager::ACTOR_COUNT);
}

/** @brief Start with an empty sphere at the origin. */
BattleOcclusionFader::BattleOcclusionFader()
{
    clear_vector((LibVector4*)&sphere);
}
