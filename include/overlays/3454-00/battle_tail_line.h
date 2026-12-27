#ifndef SO3_OVERLAYS_3454_00_BATTLE_TAIL_LINE_H
#define SO3_OVERLAYS_3454_00_BATTLE_TAIL_LINE_H

#include "types.h"
#include "overlays/3454-00/battle_allocation.h"
#include "overlays/3454-00/battle_model_vector.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_vu0.h"
#include "overlays/lib/image_model.h"
#include "overlays/lib/model.h"

class BattleSparkTiledGrid;

/** What a tail line follows and how the line looks, with vtable D_16BB00 in main data. */
class BattleTailLineSource
{
public:
    FieldVec4A start_color;
    FieldVec4A end_color;
    float start_width;
    float end_width;
    s32 point_count;
    u8 has_opacity;
    u8 scales_with_distance;
    u8 pause_mask;
    u8 unk2f[0x1];
    BattleModelVector* delayed_positions;
    s32 delay;
    s32 delay_index;
    float width_scale;
    float opacity;

    /** @brief Start without a delay, with a fully visible line of normal width. */
    BattleTailLineSource()
    {
        has_opacity = 0;
        scales_with_distance = 0;
        pause_mask = 0;
        delay = 0;
        width_scale = 1.0f;
        opacity = 1.0f;
        delayed_positions = 0;
    }

    /** @brief Free the ring of delayed positions. */
    virtual ~BattleTailLineSource()
    {
        delete[] delayed_positions;
        delayed_positions = 0;
    }

    virtual const FieldVec4A* get_position() = 0;

    virtual float get_opacity() = 0;

    /**
     * @brief Let the line follow its goal a number of frames late.
     * @param frames Number of frames.
     * @return Whether there was memory for the positions in between.
     */
    bool set_delay(s32 frames)
    {
        s32 count = frames + 1;
        delay = frames;
        delay_index = 0;
        BattleModelVector* positions = BATTLE_NEW(91, g_taillineobject_h_name) BattleModelVector[count];

        if (positions != 0)
        {
            delayed_positions = positions;

            for (s32 i = 0; i < count; i++, positions++)
            {
                *positions = *get_position();
            }

            return true;
        }

        return false;
    }
};

/** Source of a tail line that follows a node of a model, with vtable D_16BAE0 in main data. */
class BattleObjectTailSource : public BattleTailLineSource
{
public:
    LibTransform* node;
    u8 unk54[0xC];
    FieldVec4A position;

    virtual ~BattleObjectTailSource()
    {
    }

    /**
     * @brief Get where the node is.
     * @return The position.
     */
    virtual const FieldVec4A* get_position()
    {
        if (!node->matrix_ready)
        {
            node->update_transform_matrix();
        }

        const LibTransform* moved_node = node;
        position.x = moved_node->transform.m[0][3];
        position.y = moved_node->transform.m[1][3];
        position.z = moved_node->transform.m[2][3];
        position.w = 1.0f;
        return &position;
    }

    /**
     * @brief Keep the line fully visible.
     * @return Always one.
     */
    virtual float get_opacity()
    {
        return 1.0f;
    }
};

/** Source of a tail line that follows a flying effect, with vtable D_16CB10 in main data. */
class BattleFlightTailSource : public BattleTailLineSource
{
public:
    BattleModelObject* flight;
    u8 unk54[0xC];

    virtual ~BattleFlightTailSource()
    {
    }

    /**
     * @brief Get where the flight is.
     * @return The position.
     */
    virtual const FieldVec4A* get_position()
    {
        return &flight->position;
    }

    /**
     * @brief Get how opaque the flight is.
     * @return Opacity.
     */
    virtual float get_opacity()
    {
        return flight->color.w;
    }
};

/** Source of a tail line that follows a particle of an emitter, with vtable D_16CB30 in main data. */
class BattleCellTailSource : public BattleTailLineSource
{
public:
    LibParticleCell* cell;
    LibImageModel* model;
    u8 unk58[0x8];
    FieldVec4A position;

    virtual ~BattleCellTailSource()
    {
    }

    /**
     * @brief Work out where the particle is.
     * @return The position.
     */
    virtual const FieldVec4A* get_position()
    {
        const LibVector4* origin = &model->translation;
        vu0_add_xyz(&position, origin, &cell->position);
        return &position;
    }

    /**
     * @brief Get how opaque the particle is.
     * @return Opacity, 1 for full.
     */
    virtual float get_opacity()
    {
        return 0.0078125f * cell->color.w;
    }
};

/** Source of a tail line that follows the sphere of a magic charge, with vtable D_16D650 in main data. */
class BattleChargeTailSource : public BattleTailLineSource
{
public:
    LibModel* sphere;
    u8 unk54[0xC];

    virtual ~BattleChargeTailSource()
    {
    }

    /**
     * @brief Get where the sphere is.
     * @return The position.
     */
    virtual const FieldVec4A* get_position()
    {
        return (const FieldVec4A*)&sphere->translation;
    }

    /**
     * @brief Get how opaque the sphere is.
     * @return Opacity.
     */
    virtual float get_opacity()
    {
        return sphere->color_modulation.w;
    }
};

/** Source of a tail line that follows a spark, with vtable D_16D690 in main data. */
class BattleSparkTailSource : public BattleTailLineSource
{
public:
    BattleSparkTiledGrid* grid;
    LibImageModel* model;
    s32 cell_index;
    u8 unk5c[0x4];
    FieldVec4A position;

    virtual ~BattleSparkTailSource()
    {
    }

    virtual const FieldVec4A* get_position();

    virtual float get_opacity();
};

#endif
