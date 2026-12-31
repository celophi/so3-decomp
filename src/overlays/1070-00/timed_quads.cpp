#include "include_asm.h"
#include "vu0.h"
#include "ee.h"
#include "overlays/1067-00/scene_particles.h"
#include "overlays/1067-00/delayed_link_list.h"
#include "overlays/lib/model.h"
#include "main/resident_data.h"
#include "overlays/lib/emission_vu0.h"
#include "overlays/lib/grid_frame_vu0.h"
#include "overlays/lib/particle_grid.h"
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
#include "overlays/1067-00/FldSavedState.h"
#include "overlays/1067-00/NPCCharacter.h"
#include "overlays/1067-00/height_map_object.h"
#include "overlays/1067-00/FldScenario.h"
#include "overlays/1067-00/script_sound_commands.h"
#include "main/decode_stream.h"
#include "overlays/1067-00/field_archive.h"
#include "overlays/lib/renderer.h"
#include "main/system.h"
#include "main/utility.h"
#include "main/heap.h"
#include "overlays/1067-00/menu_camera.h"
#include "overlays/1067-00/HeroCharacter.h"
#include "overlays/1067-00/door_state.h"
#include "overlays/1067-00/packet_drawer.h"
#include "overlays/1067-00/ReadMapData.h"
#include "overlays/1067-00/ReadFileData.h"
#include "overlays/1067-00/script_field_commands_inlines.h"
#include "overlays/1070-00/debug_build.h"
#include "types.h"
#include "align.h"
#include "overlays/lib/counted_list.h"
#include "overlays/1067-00/CharacterManager.h"
#include "overlays/1067-00/ParticleManager.h"

extern const char g_foot_mark_bump_map_cpp_name[];

/**
 * @brief Delete a rendering buffer and clear its owning pointer.
 * @param buffer Owned rendering buffer, or null.
 */
static inline void field_delete_render_buffer(LibDrawBuffer*& buffer)
{
    delete buffer;
    buffer = 0;
}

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

/**
 * @brief Accept any actor and source for quad generation.
 * @param actor Actor supplying the vertices; unused.
 * @param source Source record associated with the actor; unused.
 * @return Always one.
 */
s32 FieldTimedQuadController::accepts_source(const void* actor, const void* source)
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

/** @brief Set the low flag bit on the attached transform when present. */
void FieldTimedQuadController::set_attached_flag()
{
    LibTransform* target = attached_object;

    if (target != 0)
    {
        target->draw_flags |= 1;
    }
}

/** @brief Clear the low flag bit on the attached transform when present. */
void FieldTimedQuadController::clear_attached_flag()
{
    LibTransform* target = attached_object;

    if (target != 0)
    {
        target->draw_flags &= 0xFFFE;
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
 * @brief Add a footprint quad under the first foot an actor has just lifted, with the alpha from the actor's footprint flags.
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

        u8 alpha = actor->footprint_flags >> 24;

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
            records[i] = new (147, g_foot_mark_bump_map_cpp_name) FieldTimedQuad;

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

/** Model drawn in bucket 4, with vtables D_158EF0 and D_158FA4 in main data. */
class FieldFootprintModel : public LibModel
{
public:
    virtual ~FieldFootprintModel();

    /** @brief Draw in bucket 4. */
    virtual void set_default_draw_bucket();
};

/** Packed texture coordinates of two opposite corners, u in the low half and v in the high half. */
struct FieldQuadTexcoords
{
    u32 first;
    u32 second;
};

extern const u32 g_footprint_texcoords[];

/**
 * @brief Fill draw settings with the defaults for lit triangle strips.
 * @param settings Settings to fill.
 */
static inline void init_quad_settings(LibDrawSettings* settings)
{
    settings->prim = GS_PRIM_TRIANGLE_STRIP | GS_PRIM_IIP;
    settings->texture_index = 0;
    settings->blend_mode = LIB_BLEND_NONE;
    settings->palette = 0;
    settings->double_sided = 0;
    settings->lighting = LIB_LIGHTING_DIFFUSE;
    settings->light_power_log2 = 1;
    settings->ambient_scale = 1.0f;
    settings->diffuse_scale = 1.0f;
    settings->half_vector_scale = 0.5f;
    settings->emitter_source = 0;
    settings->vertex_steps[0] = 0;
    settings->vertex_steps[1] = 0;
    settings->vertex_steps[2] = 0;
    settings->vertex_steps[3] = 0;
    settings->bump_depth = 0.0f;
}

/**
 * @brief Append one vertex to a draw buffer.
 * @param buffer Draw buffer.
 * @param position Vertex position.
 * @param normal Vertex normal.
 * @param texcoord Packed texture coordinates.
 * @param color Vertex color.
 */
static inline void add_quad_vertex(LibDrawBuffer* buffer, const FieldVec4A& position, const FieldVec4A& normal, u32 texcoord, u32 color)
{
    *buffer->positions = position;
    buffer->positions++;
    *buffer->normals = normal;
    buffer->normals++;
    *buffer->texcoords++ = texcoord;
    *buffer->colors++ = color;
    buffer->vertex_count++;
}

/**
 * @brief Get how long a quad fades once its hold is over.
 * @param record Quad record.
 * @return The quad's starting alpha, which drops by one per tick.
 */
static inline float fade_length(const FieldTimedQuad* record)
{
    return (u32)record->base_alpha;
}

/**
 * @brief Check whether a quad has finished fading.
 * @param record Quad record.
 * @return Whether the record can be released.
 */
static inline bool is_expired(const FieldTimedQuad* record)
{
    float remaining = record->hold_remaining;
    return remaining < -1.0f * fade_length(record);
}

/**
 * @brief Give the controller's model a bounding sphere large enough to never be culled.
 * @param controller Controller owning the model.
 */
static inline void set_bounds(FieldTimedQuadController* controller)
{
    LibVector4 sphere;
    set_vector(&sphere, 0.0f, 0.0f, 0.0f, 100000.0f);
    copy_vector(&static_cast<LibModel*>(controller->attached_object)->bounding_sphere, &sphere);
}

/**
 * @brief Set a model's alpha bit and mark its header dirty, unless the renderer's extra pass is on.
 * @param model Model to change.
 * @param enabled New flag state.
 */
static inline void set_model_alpha_bit(LibModel* model, u8 enabled)
{
    if (!g_renderer_extra_enabled)
    {
        model->sets_alpha_bit = enabled;
        model->header_dirty = enabled;
    }
}

/**
 * @brief Create the rendering resources on the first update, then age the quads and draw the ones that are left.
 *
 * A quad fades once its hold is over and is released when its alpha runs out.
 */
void FieldTimedQuadController::update()
{
    if (!started)
    {
        renderer = new (35, g_foot_mark_bump_map_cpp_name) LibDrawBuffer;

        if (renderer && renderer->allocate_storage(2, 0x88B8, 8, 8))
        {
            void* data = g_field_context_ref->context->archives->find_entry_data(LIB_IMAGE_SET_CHUNK_MAGIC, 3, 0);

            if (data)
            {
                texture_index = lib_draw_buffer_add_texture(renderer, reinterpret_cast<LibImageResource*>(align_128(data)));
            }

            attached_object = new (41, g_foot_mark_bump_map_cpp_name) FieldFootprintModel;

            if (attached_object)
            {
                set_bounds(this);
                static_cast<LibModel*>(attached_object)->light_mask = 1;
                set_model_alpha_bit(static_cast<LibModel*>(attached_object), 1);
            }
        }

        started = 1;
    }

    if (texture_index == -1)
    {
        return;
    }

    for (s32 i = 0; i < RECORD_COUNT; i++)
    {
        if (records[i])
        {
            records[i]->hold_remaining -= g_frame_ticks;

            if (is_expired(records[i]))
            {
                delete records[i];
                records[i] = 0;
                record_count--;
            }
        }
    }

    if (!record_count)
    {
        return;
    }

    LibDrawBuffer* buffer = renderer;
    lib_draw_buffer_begin(buffer, 1, 1);
    LibDrawSettings settings;
    init_quad_settings(&settings);
    settings.prim |= GS_PRIM_TME | GS_PRIM_ABE;
    settings.blend_mode = LIB_BLEND_SUBTRACT;
    settings.lighting = LIB_LIGHTING_DIFFUSE;
    settings.double_sided = 1;
    settings.bump_depth = 0.05f;
    settings.vertex_steps[0] = LIB_VERTEX_STEP_BUMP;
    settings.texture_index = texture_index;
    lib_draw_buffer_apply_settings(buffer, &settings);
    const FieldQuadTexcoords* texcoords = reinterpret_cast<const FieldQuadTexcoords*>(g_footprint_texcoords);
    u32 first = texcoords->first;
    u32 second = texcoords->second;

    for (s32 i = 0; i < RECORD_COUNT; i++)
    {
        FieldTimedQuad* record = records[i];

        if (record)
        {
            u32 color = 0xFFFFFF;

            if (record->hold_remaining >= 0.0f)
            {
                color |= record->base_alpha << 24;
            }
            else
            {
                color |= (record->base_alpha + (s32)record->hold_remaining) << 24;
            }

            u32 texcoord0;
            u32 texcoord1;
            u32 texcoord2;
            u32 texcoord3;

            if (record->side)
            {
                texcoord0 = first;
                texcoord1 = (first & 0xFFFF) | (second & 0xFFFF0000);
                texcoord2 = (second & 0xFFFF) | (first & 0xFFFF0000);
                texcoord3 = second;
            }
            else
            {
                texcoord0 = (second & 0xFFFF) | (first & 0xFFFF0000);
                texcoord1 = second;
                texcoord2 = first;
                texcoord3 = (first & 0xFFFF) | (second & 0xFFFF0000);
            }

            lib_draw_buffer_begin_primitive(buffer, 4);
            add_quad_vertex(buffer, reinterpret_cast<const FieldVec4A&>(record->vertices[0]), FieldVec4A(0.0f, -1.0f, 0.0f, 1.0f), texcoord0, color);
            add_quad_vertex(buffer, reinterpret_cast<const FieldVec4A&>(record->vertices[1]), FieldVec4A(0.0f, -1.0f, 0.0f, 1.0f), texcoord1, color);
            add_quad_vertex(buffer, reinterpret_cast<const FieldVec4A&>(record->vertices[2]), FieldVec4A(0.0f, -1.0f, 0.0f, 1.0f), texcoord2, color);
            add_quad_vertex(buffer, reinterpret_cast<const FieldVec4A&>(record->vertices[3]), FieldVec4A(0.0f, -1.0f, 0.0f, 1.0f), texcoord3, color);
            lib_draw_buffer_start_batch(buffer);
        }
    }

    lib_draw_buffer_end(buffer, 1, 50000.0f, 1);

    if (!renderer_external)
    {
        static_cast<LibRenderer*>(g_renderer)->insert_node_after(g_renderer, attached_object, -1);
        static_cast<LibModel*>(attached_object)->attach_draw_buffer(renderer);
        renderer_external = 1;
    }

    LibModel* model = static_cast<LibModel*>(attached_object);

    model->invalidate();
}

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

/** @brief Destroy the model. */
FieldFootprintModel::~FieldFootprintModel()
{
}
