#include "include_asm.h"
#include "overlays/1070-00/text_002A4F10.h"
#include "overlays/lib/particle_history.h"
#include "vu0.h"
#include "ee.h"
#include "overlays/lib/grid_cells.h"
#include "overlays/1067-00/scene_particles.h"
#include "overlays/1067-00/delayed_link_list.h"
#include "overlays/lib/model.h"
#include "overlays/lib/row_fill.h"
#include "main/resident_data.h"
#include "overlays/lib/emission_vu0.h"
#include "overlays/lib/grid_frame_vu0.h"
#include "overlays/lib/grid_frame.h"
#include "overlays/lib/particle_grid.h"
#include "overlays/lib/particle_step.h"
#include "overlays/lib/particle_step_vu0.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/vector.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/lights.h"
#include "overlays/1067-00/timed_quads.h"
#include "overlays/lib/model_entries.h"
#include "overlays/lib/image_model.h"
#include "overlays/1067-00/foot_placement.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/lib/render_buffer.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/1067-00/retained_field.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/1067-00/height_map_object.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/1067-00/script_sound_commands.h"
#include "main/decode_stream.h"
#include "overlays/1067-00/field_archive.h"
#include "overlays/lib/renderer.h"
#include "main/system.h"
#include "main/utility.h"
#include "main/heap.h"
#include "overlays/1067-00/menu_camera.h"
#include "overlays/1067-00/player_actor.h"
#include "overlays/1067-00/door_state.h"
#include "overlays/1067-00/packet_drawer.h"
#include "overlays/1067-00/context_resource_loader.h"
#include "overlays/1067-00/resource_loader_list.h"
#include "overlays/1067-00/script_field_commands_inlines.h"
#include "overlays/1070-00/debug_build.h"

extern const char D_335920[];

/**
 * @brief Delete a rendering buffer and clear its owning pointer.
 * @param buffer Owned rendering buffer, or null.
 */
static inline void field_delete_render_buffer(LibDrawBuffer*& buffer)
{
    delete buffer;
    buffer = 0;
}

/** Partial state object with bit zero of a halfword at offset 0x6C. */
struct FieldFlagWord6C
{
    u8 unk00[0x6C];
    u16 unk6c;
};

/** Partial receiver containing a pointer to the state object at offset 0x1B4. */
struct FieldChildState1B4
{
    u8 unk00[0x1B4];
    FieldFlagWord6C* child;
};

/** @brief Release the timed quad records. */
FieldTimedQuadController::~FieldTimedQuadController()
{
    for (s32 i = 0; i < RECORD_COUNT; i++)
    {
        if (records[i] != 0)
        {
            delete records[i];
            records[i] = 0;
        }
    }
}

s32 func_002B3640(void* object)
{
    return 1;
}

/** @brief Detach and queue the controller, releasing its rendering resources. */
void FieldTimedQuadController::release()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
    field_release_slot_object(attached_object);

    if (!renderer_external)
    {
        field_delete_render_buffer(renderer);
    }

    renderer = 0;
    renderer_external = 0;
}

/** @brief Release all records and resources, then unset the texture and count. */
void FieldTimedQuadController::release_resources()
{
    for (s32 i = 0; i < RECORD_COUNT; i++)
    {
        if (records[i] != 0)
        {
            delete records[i];
            records[i] = 0;
        }
    }

    field_release_slot_object(attached_object);

    if (!renderer_external)
    {
        field_delete_render_buffer(renderer);
    }

    renderer = 0;
    renderer_external = 0;
    texture_index = -1;
    record_count = 0;
}

void func_002B3800(void* receiver)
{
    FieldChildState1B4* object = (FieldChildState1B4*)receiver;

    if (object->child != 0)
    {
        object->child->unk6c |= 1;
    }
}

void func_002B3820(void* receiver)
{
    FieldChildState1B4* object = (FieldChildState1B4*)receiver;

    if (object->child != 0)
    {
        object->child->unk6c &= 0xFFFE;
    }
}

/**
 * @brief Offset a point by a vector.
 * @param point Point to offset.
 * @param offset Offset to add to x, y and z.
 * @return Offset point.
 */
static inline FieldVec4B offset_point(const FieldVec4B& point, const FieldVec4A& offset)
{
    FieldVec4B result(point);
    result.x += offset.x;
    result.y += offset.y;
    result.z += offset.z;
    return result;
}

/**
 * @brief Copy a quad corner.
 * @param destination Corner to fill.
 * @param source Corner to copy.
 */
static inline void copy_corner(FieldVec4A* destination, const FieldVec4A* source)
{
    *destination = *source;
}

/**
 * @brief Return the planted foot position.
 * @param foot Foot placement record.
 * @return Foot position.
 */
static inline const FieldVec4B& planted_position(const FieldFootPlacement* foot)
{
    return foot->foot_position;
}

/**
 * @brief Test whether an actor leaves no footprints.
 * @param object Actor to test.
 * @return 1 when it is on an edge or has its foot effects off, otherwise 0.
 */
static inline s32 is_hidden(const FieldActor* object)
{
    if (object->actor_flags & (ACTOR_FLAG_ON_EDGE | ACTOR_FLAG_NO_FOOT_EFFECTS))
    {
        return 1;
    }

    return 0;
}

/**
 * @brief Add a footprint quad under the first foot an actor has just lifted, faded by the actor's tint alpha.
 * @param object Actor leaving the footprint.
 * @param height Height added to each corner.
 */
void FieldTimedQuadController::add_footprint(FieldActor* object, float height)
{
    if (!started || !(object->type_flags & FIELD_TYPE_CHARACTER))
    {
        return;
    }

    FieldCharacterActor* actor = static_cast<FieldCharacterActor*>(object);

    u8 hidden = is_hidden(object);

    if (hidden)
    {
        return;
    }

    for (s32 side = 0; side < 2; side++)
    {
        FieldFootPlacement* foot = side == 0 ? actor->left_foot : actor->right_foot;

        if (!foot || !foot->just_lifted)
        {
            continue;
        }

        if (!accepts_source(actor, foot))
        {
            continue;
        }

        LibMatrix44Value matrix;
        vu0_start_microprogram_720_vf5(&actor->rotation);
        matrix_row_vector(matrix, 3).x = 0.0f;
        matrix_row_vector(matrix, 3).y = 0.0f;
        matrix_row_vector(matrix, 3).z = 0.0f;
        matrix_row_vector(matrix, 3).w = 1.0f;
        vu0_wait_microprogram();
        vu0_store_rows_vf8_vf10(&matrix);
        vu0_load_matrix(&matrix);
        FieldVec4B base = planted_position(foot);
        base.y = foot->ground_height;
        FieldVector4 vertices[4];

        for (s32 i = 0; i < 4; i++)
        {
            FieldVec4A corner;

            switch (i)
            {
            case 0:
                copy_corner(&corner, &FieldVec4A(-9.0f, -2.0f, 20.0f, 1.0f));
                break;
            case 1:
                copy_corner(&corner, &FieldVec4A(-9.0f, -2.0f, -20.0f, 1.0f));
                break;
            case 2:
                copy_corner(&corner, &FieldVec4A(9.0f, -2.0f, 20.0f, 1.0f));
                break;
            case 3:
                copy_corner(&corner, &FieldVec4A(9.0f, -2.0f, -20.0f, 1.0f));
                break;
            }

            corner.y += height;
            lib_transform_vector_loaded(&corner, &corner);
            reinterpret_cast<FieldVec4B&>(vertices[i]) = offset_point(base, corner);
        }

        u8 alpha = actor->tint_flags >> 24;

        if (!alpha)
        {
            alpha = 0x40;
        }

        add_quad(vertices, side, alpha);
        return;
    }
}

/**
 * @brief Add a timed quad in the first free record slot.
 *
 * Leave the count unchanged when the pool is full or allocation fails.
 * @param vertices Four aligned vertices to copy.
 * @param side Low bit selects the quad's texture orientation.
 * @param alpha Initial alpha for the hold and fade intervals.
 */
void FieldTimedQuadController::add_quad(const FieldVector4* vertices, u8 side, u8 alpha)
{
    FieldTimedQuad* record = 0;

    for (s32 i = 0; i < RECORD_COUNT; i++)
    {
        if (records[i] == 0)
        {
            records[i] = new (147, D_335920) FieldTimedQuad;

            if (records[i] == 0)
            {
                return;
            }

            record = records[i];
            break;
        }
    }

    if (record != 0)
    {
        record->side = side;
        record->base_alpha = alpha;

        for (s32 i = 0; i < 4; i++)
        {
            record->vertices[i] = vertices[i];
        }

        record_count++;
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/timed_quads", func_002B3C90);

/** @brief Initialize the quad pool and rendering state. */
FieldTimedQuadController::FieldTimedQuadController()
{
    unk18 = 5;
    memset(records, 0, sizeof(records));
    texture_index = -1;
    record_count = 0;
    renderer = 0;
    attached_object = 0;
    renderer_external = 0;
}

/** Model drawn in bucket 4, with vtables D_158EF0 and D_158FA4 in main data. */
class FieldFootprintModel : public LibModel
{
public:
    virtual ~FieldFootprintModel();

    /** @brief Draw in bucket 4. */
    virtual void set_default_draw_bucket();
};

/** @brief Destroy the model. */
FieldFootprintModel::~FieldFootprintModel()
{
}
