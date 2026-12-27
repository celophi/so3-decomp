#include "overlays/3253-00/skills/aiming_device_object.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3253-00/effects/base_polygon_object.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/lib/scene.h"

/** @brief Find the beam model and the two nodes that give its direction. */
void BattleAimingDeviceEffect::on_model_created()
{
    void* model_scene = model;
    beam_model = (LibOrientedTransform*)lib_find_renderable_entry((LibEntryManager*)model_scene, g_infrared_text);
    beam_start_node = (LibTransform*)lib_find_named_entry((LibEntryManager*)model_scene, g_root_point_dummy_text);
    beam_end_node = (LibTransform*)lib_find_named_entry((LibEntryManager*)model_scene, g_tip_point_dummy_text);
}

struct Battle2D5020Object3
{
    u8 unk00[0x10];
};

/** @brief Update the aiming beam: scale it so that it ends at the first thing in its way. */
void BattleAimingDeviceEffect::update()
{
    FieldVec4A beam_start;
    FieldVec4A beam_end;
    FieldVec4A direction;
    Battle2D5020Object3 hit;
    FieldVec4A beam_scale;

    if (has_missing_bits(g_battle->status->pause_flags, effect_pause_mask) || g_battle->status->phase >= 9)
    {
        return;
    }

    LibTransform* node = beam_start_node;

    if (!node->matrix_ready)
    {
        node->update_transform_matrix();
    }

    beam_start.x = node->transform.m[0][3];
    beam_start.y = node->transform.m[1][3];
    beam_start.z = node->transform.m[2][3];
    beam_start.w = 1.0f;
    node = beam_end_node;

    if (!node->matrix_ready)
    {
        node->update_transform_matrix();
    }

    beam_end.x = node->transform.m[0][3];
    beam_end.y = node->transform.m[1][3];
    beam_end.z = node->transform.m[2][3];
    beam_end.w = 1.0f;
    FieldVec4A* out = &direction;
    vu0_load_bounds_vf1_vf2(&beam_end, &beam_start);
    vu0_link_subtract_start();
    vu0_store_grid_frame_vector(out);
    lib_normalize_vector3((float*)&direction);
    float max_length = this->max_length;
    float length = cast_battle_ray(&beam_start, &direction, &hit, 1, attacker, 1, max_length, 150.0f);

    if (length < 0.0f)
    {
        length = this->max_length;
    }

    beam_scale.x = 0.0057142857f * length;
    beam_scale.y = 1.0f;
    beam_scale.z = 1.0f;
    beam_scale.w = 1.0f;
    (beam_model)->set_scale_vector((const LibVector4*)&beam_scale);
    BattleEffect::update();
}

/**
 * @brief Load the aiming beam like any other effect.
 * @param effect Aiming beam.
 * @param model_data Model file.
 * @param animation_data Animation file, or zero.
 * @param shape_data Hit shape file, or zero.
 * @param owns_shape_data Nonzero to free the shape file with the effect.
 * @return Whether loading worked.
 */
s32 load_aiming_device(void* effect, s32 model_data, s32 animation_data, s32 shape_data, s32 owns_shape_data)
{
    return load_effect((Battle3B31B0Object2*)effect, (void*)model_data, animation_data, shape_data, owns_shape_data) != 0;
}

/** @brief Destroy the object. */
BattleAimingDeviceEffect::~BattleAimingDeviceEffect()
{
}
