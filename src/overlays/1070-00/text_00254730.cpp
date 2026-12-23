#include "include_asm.h"
#include "overlays/1070-00/text_00254730.h"
#include "overlays/1067-00/corner_boxes.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/1067-00/height_map_object.h"
#include "overlays/1067-00/field_map.h"
#include "overlays/1067-00/animation_entries.h"
#include "vu0.h"
#include "overlays/1067-00/idle_command_list.h"
#include "overlays/1067-00/event_actor.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/quaternion_inlines.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/1067-00/model_actor.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/1067-00/field_transition.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/lib/image_header.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/lib/panel.h"
#include "main/resident_data.h"
#include "overlays/1067-00/field_packet.h"
#include "overlays/lib/transitions.h"
#include "overlays/lib/label_widgets.h"
#include "overlays/lib/message_window.h"
#include "overlays/lib/display_manager.h"
#include "overlays/lib/light_list.h"
#include "overlays/lib/camera.h"
#include "overlays/lib/scene.h"
#include "overlays/lib/animation.h"
#include "main/entry_table.h"
#include "overlays/1067-00/field_frame.h"
#include "overlays/1067-00/field_delta.h"
#include "overlays/lib/character.h"
#include "overlays/lib/save_data.h"
#include "main/system.h"
#include "overlays/lib/matrix_vu0.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/1067-00/field_message_windows.h"
#include "overlays/lib/model.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "angle.h"
#include "overlays/lib/color_fade.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "overlays/lib/resource_widget_inlines.h"
#include "overlays/lib/display_manager_inlines.h"
#include "overlays/1067-00/keyed_animation.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/1067-00/map_shapes.h"
#include "overlays/1067-00/door_state.h"
#include "overlays/1067-00/scene_particles.h"
#include "overlays/lib/shape.h"
#include "sdk/main/libc_0013CA60.h"
#include "sdk/main/libc_0013C6D0.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/lib/light.h"
#include "overlays/1067-00/map_object_inlines.h"
#include "main/decode.h"
#include "overlays/1067-00/retained_field.h"
#include "overlays/1067-00/animation_channels.h"
#include "overlays/1067-00/curve_tracks.h"
#include "overlays/lib/tracks.h"
#include "overlays/1067-00/particle_effects.h"
#include "overlays/1067-00/script_sound_commands.h"
#include "overlays/1067-00/sprite_grid_effect.h"
#include "main/utility.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/1067-00/segment_clamp_vu0.h"
#include "overlays/1067-00/field_random.h"
#include "main/object_list.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/image_model.h"
#include "main/main.h"
#include "overlays/1067-00/field_class_154E20_inlines.h"
#include "overlays/1067-00/grid_frame.h"
#include "overlays/1067-00/field_sounds_inlines.h"
#include "overlays/lib/grid_frame_vu0.h"
#include "ee.h"
#include "overlays/1067-00/battle_start.h"
#include "overlays/1067-00/battle_resource_preloader.h"
#include "overlays/1067-00/shutdown_sequence.h"
#include "main/sound.h"
#include "main/sound_set.h"
#include "main/heap.h"
#include "main/resource_queue.h"
#include "sdk/main/libc_guess_00137290.h"
#include "overlays/lib/depth_of_field.h"
#include "overlays/lib/link_system.h"
#include "overlays/lib/renderer.h"
#include "overlays/1067-00/field_loader_storage.h"
#include "overlays/1067-00/player_actor.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/1067-00/event_shapes.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/1067-00/menu_camera.h"
#include "overlays/1067-00/field_archive.h"
#include "overlays/lib/render_channels.h"
#include "sdk/main/libc_guess_0013C948.h"
#include "sdk/main/libc_guess_0013CD50.h"
#include "sdk/main/libkernl_00121940.h"
#include "overlays/1067-00/follow_camera.h"

/**
 * @brief Put the actor back in its walking state: pick its idle key table and loop its idle animation with no
 * callback.
 * @param list Command list whose actor to reset.
 */
static inline void field_restart_idle(FieldIdleCommandList* list)
{
    list->actor->set_move_state(0);
    FieldAnimatedActor* actor = list->actor;
    actor->key_table = actor->uses_alternate_idle ? g_alternate_key_table : g_default_key_table;
    actor = list->actor;
    FieldMotionList* restart = actor->motion_list;
    restart->set_parameters(actor->motion_set | ((actor->uses_alternate_idle ? MOTION_ALTERNATE_IDLE : 0) << 16), MOTION_FLAG_8 | MOTION_REPEAT, 0.0f, 0.0f, 0.0f, 1.0f, -1.0f);
    restart->loop_count = -1;
    restart->callback = 0;
}

void func_43ACC0(void* object);

void func_4DB530(void* context, u32 first, u32 second);

void func_4EABF0(void* object);

extern void* g_vector_track_pool;

void func_121E80(void* owner, void* object);

extern void* D_001B6620;

/** Partial callback interface with a method at vtable offset 0x10. */
class FieldCallbackDispatch10
{
public:
    virtual void slot00();

    virtual void slot04();

    virtual void callback();
};

/** Minimal observed prefix containing the predicate word at offset 0x0C. */
struct FieldWordPredicate0C
{
    u8 unk00[0xC];
    u32 unk0c;
};

/** Minimal observed input prefix containing a float at offset 0x04. */
struct FieldScalar04
{
    u8 unk00[4];
    float unk04;
};

/** Observed 28-byte record containing the advancement flag. */
struct FieldAdvanceRecord1C
{
    u8 unk00[0x16];
    u8 unk16_0 : 1;
    u8 unk16_1_7 : 7;
    u8 unk17[5];
};

/** Observed queue prefix containing the update flag, state, limit and index. */
struct FieldAdvanceQueue34
{
    u8 unk00[0x15];
    u8 unk15;
    u8 unk16[6];
    FieldAdvanceRecord1C* unk1c;
    u8 unk20[0x11];
    u8 unk31;
    u8 unk32;
    u8 unk33;
    union
    {
        u8 raw;
        struct
        {
            u8 bit0 : 1;
            u8 bits1_7 : 7;
        } bits;
    } unk34;
};

/** Minimal observed prefix containing a word at offset 0x18. */
struct FieldWord18
{
    u8 unk00[0x18];
    u32 unk18;
};

/** Minimal observed prefix containing a word at offset 0x3B4. */
struct FieldWord3B4
{
    u8 unk00[0x3B4];
    u32 unk3b4;
};

/** Minimal observed prefix containing the byte at offset 0x60. */
struct FieldByte60
{
    u8 unk00[0x60];
    u8 unk60;
};

/** Minimal observed prefix whose flag byte is at offset 0x20. */
typedef struct FieldClearFlag20
{
    u8 unk00[0x20];
    u8 unk20_0 : 1;
    u8 unk20_1_7 : 7;
} FieldClearFlag20;

/** Minimal observed prefix whose flag byte is at offset 0x39. */
typedef struct FieldSetFlag39
{
    u8 unk00[0x39];
    u8 unk39_0 : 1;
    u8 unk39_1 : 1;
    u8 unk39_2_7 : 6;
} FieldSetFlag39;

/** Minimal observed prefix whose flag byte is at offset 0x04. */
typedef struct FieldSetFlag04
{
    u8 unk00[4];
    u8 unk04_0 : 1;
    u8 unk04_1_7 : 7;
} FieldSetFlag04;

/** Minimal observed prefix whose flag byte is at offset 0x20. */
typedef struct FieldSetFlag20
{
    u8 unk00[0x20];
    u8 unk20_0 : 1;
    u8 unk20_1_7 : 7;
} FieldSetFlag20;

/** Partial receiver with a flag byte and six separately observed word slots. */
typedef struct FieldWordReset20
{
    u8 unk00[0x20];
    u8 unk20_0 : 1;
    u8 unk20_1_7 : 7;
    u8 unk21[0x11B];
    u32 unk13c;
    u8 unk140[0xC];
    u32 unk14c;
    u8 unk150[0xC];
    u32 unk15c;
    u8 unk160[0xC];
    u32 unk16c;
    u8 unk170[0xC];
    u32 unk17c;
    u8 unk180[0xC];
    u32 unk18c;
} FieldWordReset20;

/** Partial list element with a signed key and signed state byte. */
typedef struct FieldKeyedStateElementE4
{
    FieldResourceListNode link;
    u8 unk0c[0xD8];
    s16 unke4;
    u8 unke6[0x17];
    s8 unkfd;
} FieldKeyedStateElementE4;

/** Partial keyed list element containing the word returned by the lookup. */
struct FieldKeyedWordElement28
{
    FieldResourceListNode link;
    u8 unk0c[8];
    u32 unk14;
    u8 unk18[0x10];
    u32 unk28;
};

/** Partial record with a relative next offset and a trailing word discriminator. */
typedef struct FieldRelativeRecord18
{
    u32 unk00;
    u8 unk04[8];
    u32 unk0c;
    u8 unk10[8];
    u32 unk18;
} FieldRelativeRecord18;

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00254730);

/**
 * @brief Ask every listed context resource loader to remove itself.
 * @return True when every context resource loader was queued for removal.
 */
bool remove_context_loaders()
{
    FieldResourceLoaderList* manager = g_field_context_ref->context->loader_list;
    FieldListLinks* current;
    FieldListLinks* node = manager->list_head()->next;
    bool result = true;

    for (;;)
    {
        current = node;

        if (null_node(node) || static_cast<void*>(&static_cast<LibUpdateList&>(*manager)) == node)
        {
            break;
        }

        node = node->next;

        if (static_cast<FieldResourceLoadTask*>(current)->get_load_kind() == FIELD_LOAD_KIND_CONTEXT &&
            !static_cast<FieldResourceLoadTask*>(current)->request_removal())
        {
            result = false;
        }
    }

    return result;
}

extern void* g_particle_grid_ground;

extern void* g_shadow_caster_ground;

extern LibShadowGround* g_floor_query;

extern FieldLinkGround* g_link_ground;

/** @brief Stop the loader, release its buffers and worker thread, and clear the global ground hooks. */
FieldLoader::~FieldLoader()
{
    release_resource_buffers(this, 0, 0);
    delete[] buffers;
    buffers = 0;
    delete thread;
    thread = 0;
    g_link_ground = 0;
    g_floor_query = 0;
    g_shadow_caster_ground = 0;
    g_particle_grid_ground = 0;
    g_particle_step_ground = 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00255180);

bool func_002553D0(void* object, const void* input, float* zero_output, float* small_output)
{
    const FieldScalar04* state = (const FieldScalar04*)input;

    if (!(state->unk04 <= 0.0f))
    {
        *zero_output = 0.0f;
        *small_output = 0.05f;
        return true;
    }

    return false;
}

s32 func_00255410(void* object)
{
    return 16;
}

s32 func_00255420(void* object)
{
    return 4;
}

/**
 * @brief Initialize the receiver, then pass it to the shared owner.
 * @param object Receiver to initialize and process.
 */
void func_00255430(void* object)
{
    func_4D7EB0(object);
    func_121E80(D_001B6620, object);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00255460);

void func_002556A0(FieldRecordQueue* object)
{
    advance_record_queue(object);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00255770);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00255880);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00255D20);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00255FB0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_002560D0);

void func_00256140(void* object)
{
    FieldByteFlags34* state = (FieldByteFlags34*)object;

    state->unk34_0 = 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00256160);

void func_002563A0(void* object)
{
    FieldAdvanceQueue34* state = (FieldAdvanceQueue34*)object;

    advance_record_queue(state);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00256470);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00256580);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00256A20);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00256CB0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00256DD0);

void func_00256E40(void* object)
{
    FieldByteFlags34* state = (FieldByteFlags34*)object;

    state->unk34_0 = 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00256E60);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00256F20);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00257000);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00257100);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00257110);

s32 func_00257120(void* object)
{
    return 9;
}

/**
 * @brief Initialize the receiver, then pass it to the shared owner.
 * @param object Receiver to initialize and process.
 */
void func_00257130(void* object)
{
    func_4D7EB0(object);
    func_121E80(D_001B6620, object);
}

/**
 * @brief Sum the sizes of the two battle program resources, each rounded up to a 2,048-byte boundary.
 * @return Combined aligned size.
 */
u32 sum_aligned_resource_sizes()
{
    return ((resident_get_resource_size(g_resource_archive, FIELD_BATTLE_RESOURCE_MAIN) + 0x7FF) & ~0x7FF)
        + ((resident_get_resource_size(g_resource_archive, FIELD_BATTLE_RESOURCE_DATA) + 0x7FF) & ~0x7FF);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_002571B0);

void func_00258310(void* object)
{
    FieldSetFlag04* state = (FieldSetFlag04*)object;

    state->unk04_0 = 1;
}

void func_00258330(void* object)
{
    FieldSetFlag39* state = (FieldSetFlag39*)object;

    state->unk39_1 = 1;
}

/** @brief Destroy the battle start. */
FieldBattleStart::~FieldBattleStart()
{
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_002583F0);

FieldBoundingSphere::~FieldBoundingSphere()
{
}

void func_002589F0(void* object, u32 value)
{
    FieldWord18* state = (FieldWord18*)object;

    state->unk18 = value;
}

void func_00258A00(void* object)
{
    FieldClearFlag20* state = (FieldClearFlag20*)object;

    state->unk20_0 = 0;
}

void FieldBoundingSphere::apply_transform(const LibMatrix44Value* matrix)
{
    if (transformed)
    {
        return;
    }

    lib_transform_vector(matrix, &center, &world_center);
    transformed = 1;
}

/**
 * @brief Move a centre by an offset.
 * @param center Centre to move.
 * @param offset Offset to add.
 */
static inline void add_center(FieldVec4B& center, const FieldVec4A& offset)
{
    center += offset;
}

/**
 * @brief Reset one ring point of the sphere to (0, 0, 0, 1).
 * @param object Sphere whose point is reset.
 * @param n Receives the point's index.
 * @param ring Ring index.
 * @param i Point index in the ring.
 * @return A copy of the point.
 */
static inline FieldVec4B reset_ring_point(FieldBoundingSphere* object, s32& n, s32 ring, s32 i)
{
    FieldVec4A origin(0.0f, 0.0f, 0.0f, 1.0f);
    n = ring * 8 + i + 1;
    return object->dome_points[n] = origin;
}

/**
 * @brief Store the scaled radius and, with a matrix, build the dome points and put the centre at the matrix
 * translation plus the record's centre; without one, use the record's centre.
 * @param source Shape record; its first extent is the radius.
 * @param matrix Optional placement matrix.
 * @param scale Radius scale.
 */
void FieldBoundingSphere::build_from_record(FieldShapeRecord* source, const LibMatrix44Value* matrix, float scale)
{
    source_record = source;
    radius = scale * source->half_x;

    if (matrix)
    {
        float radius = source->half_x;
        float pitch = 0.3926991f;
        dome_points[0].set(FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f));
        dome_points[0].y += radius;

        for (s32 ring = 0; ring < 3; ring++, pitch += 0.3926991f)
        {
            float yaw = 0.0f;
            float height = radius * lib_cosine(pitch);
            float width = radius * lib_sine_degree9(pitch);

            for (s32 i = 0; i < 8; i++)
            {
                s32 n;

                reset_ring_point(this, n, ring, i);
                dome_points[n].y += height;
                dome_points[n].x += width * lib_cosine(yaw);
                dome_points[n].z += width * lib_sine_degree9(yaw);
                yaw += 0.7853982f;
            }
        }

        center.x = matrix->m[0][3];
        center.y = matrix->m[1][3];
        center.z = matrix->m[2][3];
        center.w = 1.0f;
        const FieldVec4A* offset = &source->centre;
        add_center(center, *offset);
    }
    else
    {
        center.set(source->centre);
        center.w = 1.0f;
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", face_plane__16FieldBoundingBoxFi);

void FieldBoundingBox::apply_transform(const LibMatrix44Value* matrix)
{
    s32 i;

    if (transformed)
    {
        return;
    }

    vu0_load_matrix(matrix);

    for (i = 0; i < 8; i++)
    {
        lib_transform_vector_loaded(&corners[i], &world_corners[i]);
    }

    lib_transform_vector_loaded(&center, &world_center);
    transformed = 1;
}

void FieldBoundingBox::build_from_record(FieldShapeRecord* source, const LibMatrix44Value* matrix, float scale)
{
    const FieldVec4A* record_center = &source->centre;
    source_record = source;

    for (s32 i = 0; i < 8; i++)
    {
        corners[i] = *record_center;
        corners[i].w = 1.0f;
    }

    corners[0].x += source->half_x;
    corners[0].y -= source->half_y;
    corners[0].z += source->half_z;
    corners[1].x += source->half_x;
    corners[1].y -= source->half_y;
    corners[1].z -= source->half_z;
    corners[2].x += source->half_x;
    corners[2].y += source->half_y;
    corners[2].z += source->half_z;
    corners[3].x += source->half_x;
    corners[3].y += source->half_y;
    corners[3].z -= source->half_z;
    corners[4].x -= source->half_x;
    corners[4].y -= source->half_y;
    corners[4].z += source->half_z;
    corners[5].x -= source->half_x;
    corners[5].y -= source->half_y;
    corners[5].z -= source->half_z;
    corners[6].x -= source->half_x;
    corners[6].y += source->half_y;
    corners[6].z += source->half_z;
    corners[7].x -= source->half_x;
    corners[7].y += source->half_y;
    corners[7].z -= source->half_z;
    center = *record_center;

    if (matrix)
    {
        vu0_load_matrix(matrix);

        for (s32 i = 0; i < 8; i++)
        {
            lib_transform_vector_loaded(&corners[i], &corners[i]);
        }
    }
}

void func_002590D0(void* object)
{
    FieldSetFlag20* state = (FieldSetFlag20*)object;

    state->unk20_0 = 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_002590F0);

FieldBoundingBox::~FieldBoundingBox()
{
}

void func_00259220(void* object)
{
    FieldWordReset20* state = (FieldWordReset20*)object;

    state->unk20_0 = 0;
    state->unk13c = 0;
    state->unk14c = 0;
    state->unk15c = 0;
    state->unk16c = 0;
    state->unk17c = 0;
    state->unk18c = 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00259260);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_002592B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00259450);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00259600);

/**
 * @brief Query a height entry's grid at a point inside its band.
 * @param point Point to query.
 * @param height Receives the grid height.
 * @param range Margin added to the band; zero skips the band test.
 * @return True with the height written, false outside the band or the grid.
 */
bool FieldHeightEntry::query_height(const FieldVec4A* point, float* height, s16 range)
{
    if (range)
    {
        if (top + range < point->y)
        {
            return false;
        }

        if (bottom - range > point->y)
        {
            return false;
        }
    }

    float ground = lib_height_grid_sample(grid, reinterpret_cast<const LibVector4*>(point));

    if (grid->out_of_range)
    {
        return false;
    }

    *height = ground;
    return true;
}

/**
 * @brief Point a height entry at a grid and work out its band: the heights of the grid's highest and lowest cells,
 *        holes skipped, in world space.
 * @param grid Grid transform.
 */
void FieldHeightEntry::bind_grid(LibHeightGridTransform* grid)
{
    this->grid = grid;
    s16 highest = -0x7FFE;
    s16 lowest = 0x7FFE;
    LibHeightGrid* cells = grid->grid;
    s32 count = cells->stride * cells->rows;
    s16* heights = cells->heights;

    for (s32 i = 0; i < count; i++, heights++)
    {
        s16 height = *heights;

        if (height != LIB_HEIGHT_GRID_HOLE)
        {
            if (highest < height)
            {
                highest = height;
            }

            if (height < lowest)
            {
                lowest = height;
            }
        }
    }

    if (!grid->matrix_ready)
    {
        grid->update_transform_matrix();
    }

    LibVector4 translation;
    LibVector4 scales;
    translation.x = grid->base_transform.m[0][3];
    translation.y = grid->base_transform.m[1][3];
    translation.z = grid->base_transform.m[2][3];
    translation.w = 1.0f;
    vu0_start_microprogram_7f0_rows(&grid->transform);
    vu0_wait_microprogram();
    vu0_read_vf6(&scales);
    top = translation.y + highest * scales.y;
    bottom = translation.y + lowest * scales.y;
}

/** Light flicker with vtable D_154BB0 in main data: eases the light's intensity towards random targets. */
class FieldLightFlicker : public FieldListObject
{
public:
    /** @brief Start with the widest flicker range. */
    FieldLightFlicker()
    {
        range = 40;
    }

    /** @brief Destroy the object. */
    virtual ~FieldLightFlicker();

    /**
     * @brief Report this flicker's default list kind.
     * @return Always 4.
     */
    virtual s32 get_default_list_kind();

    /** @brief Detach the object and add it to the resident release queue. */
    virtual void release();

    /** @brief Step the intensity, and pick a new random target and duration when the current one runs out. */
    virtual void update();

    LibLight* light;
    float base;
    float intensity;
    float target;
    float step;
    float timer;
    float scale;
    s32 range;
};


/** @brief Step the intensity, and pick a new random target and duration when the current one runs out. */
void FieldLightFlicker::update()
{
    timer -= g_frame_ticks;
    intensity += step;
    light->color.w = intensity;

    if (timer <= 0.0f)
    {
        intensity = target;
        timer = resident_random_range(4, 20);
        target = base + scale * (0.01f * resident_random_range(-range, range));
        step = (target - intensity) / timer;
    }
}

/**
 * @brief Turn on the light flag of every type-0x100 model in the object's entry table that isn't already set up.
 */
void FieldObject::enable_model_lights()
{
    LibEntryManager* table = scene;

    if (!table)
    {
        return;
    }

    for (LibModel* model = static_cast<LibModel*>(lib_find_renderable_entry(table, 0)); model != 0;
         model = static_cast<LibModel*>(lib_find_next_renderable_entry(table, model)))
    {
        if (model->type_id == 0x100 && !model->has_destination_alpha_blend() && !g_renderer_extra_enabled)
        {
            model->sets_alpha_bit = 1;
            model->header_dirty = 1;
        }
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00259AC0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00259BA0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00259DC0);

s32 is_map_animation_playing(const FieldKeyedFlagOwnerD8* object, u32 key)
{
    FieldResourceListNode* node;
    FieldKeyedFlagList14* list = object->unkd8;
    FieldResourceListNode* sentinel = &list->unk14;
    node = sentinel;

    for (;;)
    {
        node = node->next;

        if (node == 0 || sentinel == node)
        {
            break;
        }

        FieldKeyedFlagElement28* element = (FieldKeyedFlagElement28*)node;

        if (key == element->unk28)
        {
            return element->unk2c_0;
        }
    }

    return 0;
}

u32 find_map_animation(const FieldKeyedFlagOwnerD8* object, u32 key)
{
    FieldResourceListNode* node;
    FieldKeyedFlagList14* list = object->unkd8;
    FieldResourceListNode* sentinel = &list->unk14;
    node = sentinel;

    for (;;)
    {
        node = node->next;

        if (node == 0 || sentinel == node)
        {
            break;
        }

        const FieldKeyedWordElement28* element = (const FieldKeyedWordElement28*)node;

        if (key == element->unk28)
        {
            return element->unk14;
        }
    }

    return 0;
}

void start_map_animation(FieldKeyedFlagOwnerD8* object, u32 key, s32 value)
{
    FieldResourceListNode* sentinel = &object->unkd8->unk14;
    FieldResourceListNode* node = sentinel;

    for (;;)
    {
        node = node->next;

        if (node == 0 || sentinel == node)
        {
            break;
        }

        FieldKeyedFlagElement28* element = (FieldKeyedFlagElement28*)node;

        if (key == element->unk28)
        {
            func_001E7020(element, value);
            break;
        }
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00259F10);

/**
 * @brief Find the map object's door with a name.
 * @param object Map object.
 * @param name Door name, compared up to 16 characters.
 * @return The door, or null.
 */
FieldDoor* find_door_by_name(FieldMapObject* object, const char* name)
{
    FieldListLinks* node = reinterpret_cast<FieldListLinks*>(&object->doors.sentinel);

    for (;;)
    {
        node = node->next;

        if (!node || reinterpret_cast<FieldListLinks*>(&object->doors.sentinel) == node)
        {
            break;
        }

        FieldDoor* element = static_cast<FieldDoor*>(node);

        if (!strncmp(element->name, name, 0x10))
        {
            return element;
        }
    }

    return 0;
}

s32 func_0025A040(const FieldKeyedFlagOwnerD8* object, s32 key)
{
    const FieldResourceListNode* node = &object->unkdc;
    const FieldResourceListNode* sentinel = node;

    for (;;)
    {
        node = node->next;
        bool absent = !node;

        if (absent || sentinel == node)
        {
            break;
        }

        const FieldKeyedStateElementE4* element = (const FieldKeyedStateElementE4*)node;

        if (key == element->unke4)
        {
            bool active;

            if (element->unkfd <= 0 || element->unkfd >= 6)
            {
                active = false;
            }
            else
            {
                active = true;
            }

            if (active)
            {
                return 1;
            }
        }
    }

    return 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_0025A0C0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_0025A230);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_0025A410);

FieldDoor::~FieldDoor()
{
}

/**
 * @brief Remove the first added shape entry whose record has the identifier from the map's shape channel.
 * @param map Map object.
 * @param id Record identifier.
 */
void remove_shape_by_key(FieldMapObject* map, u16 id)
{
    FieldMapShapeChannel* channel = static_cast<FieldMapShapeChannel*>(map->shape_channel);

    if (!channel)
    {
        return;
    }

    FieldListLinks* node = reinterpret_cast<FieldListLinks*>(channel->sentinel.next);

    for (;;)
    {
        FieldListLinks* current = node;

        if (!current || channel->list_head() == current)
        {
            break;
        }

        node = node->next;

        if (static_cast<FieldShapeEntry*>(current)->record.info.id == id)
        {
            channel->delete_shape_node(static_cast<FieldListObject*>(current));
            break;
        }
    }
}

void FieldMapObject::bind_shape_channel()
{
    FieldMapShapeChannel* object = static_cast<FieldMapShapeChannel*>(shape_channel);
    FieldMapAnimationList* context;
    bind_shape_resource(object, shape_data);
    bind_shape_transforms(object, static_cast<LibScene*>(scene));
    context = animations;

    if (context->animation != 0)
    {
        object->create_shape_nodes_with_animation(context);
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_0025A830);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_0025A9A0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_0025AA30);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", collect_heights__14FieldMapObjectFPC10FieldVec4APfsb);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_0025B0F0);

/** @brief Show the scene once it is loaded and the object is active, then update the object, doors and light flickers. */
void FieldMapObject::update()
{
    if (show_scene_pending && is_active())
    {
        show_scene_pending = false;
        lib_scene_set_hidden(scene, false);
    }

    FieldShapedObject::update();
    doors.update_nodes();
    light_flickers.update_nodes();
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_0025B370);

FieldFloatRecord16* func_0025BB50(FieldFloatRecord16* object)
{
    object->unk00 = object->unk04 = object->unk08 = object->unk0c = 0.0f;
    return object;
}

void func_0025BB70(FieldMirroredFlags* object, u32 value)
{
    object->unk1dc = value;
    object->unk1f6_1 = (value & 0x2) != 0;
}

void func_0025BBA0(FieldMirroredFlags* object, void* data, u32 flags)
{
    object->unk1f6_0 = 0;
    object->unk1d0 = data;
    object->unk1dc = flags;
    object->unk1f6_1 = (flags & 0x2) != 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_0025BBF0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_0025BDD0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_0025BE50);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", __ct__14FieldMapObjectFv);

/** Field list object that owns an allocation, with vtable D_154BD0 in main data. */
class FieldDelayedAllocationRelease : public FieldListObject
{
public:
    /** @brief Start without an allocation. */
    FieldDelayedAllocationRelease()
    {
        allocation = 0;
    }

    virtual ~FieldDelayedAllocationRelease();

    /** @brief Detach the object, then delete it through its virtual handler. */
    virtual void update();

    void* allocation;
};


/** @brief Queue the owned allocation for release, then destroy the object. */
FieldDelayedAllocationRelease::~FieldDelayedAllocationRelease()
{
    if (allocation)
    {
        resident_queue_allocation_release(g_resident_release_queues, allocation);
    }
}

/**
 * @brief Initialize the object, then invoke its callback at vtable offset 0x10.
 * @param object Receiver to initialize and dispatch.
 */
void func_0025C290(FieldCallbackDispatch10* object)
{
    func_4D7EB0(object);
    object->callback();
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_0025C2D0);

/**
 * @brief Initialize the receiver, then pass it to the shared owner.
 * @param object Receiver to initialize and process.
 */
void func_0025C360(void* object)
{
    func_4D7EB0(object);
    func_121E80(D_001B6620, object);
}

s32 func_0025C390(void* object)
{
    return 4;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_0025C3A0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_0025C3B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_0025C3C0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_0025C3D0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_0025C3E0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_0025C4C0);

void func_0025C580(void* object)
{
    func_43ACC0((u8*)object + 0x20);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", on_closed__24FieldMapCompletionWindowFv);

/**
 * @brief Test whether the map only shows the cells the player has explored.
 * @return One when the map image is loaded and flagged FIELD_MAP_IMAGE_EXPLORED_CELLS.
 */
s32 FieldMapWindow::shows_explored_cells()
{
    FieldMapImage* image = map_image;

    if (image == 0)
    {
        return 0;
    }

    if (image->flags & FIELD_MAP_IMAGE_EXPLORED_CELLS)
    {
        return 1;
    }

    return 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_0025C650);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_0025C700);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_0025CE20);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_0025DDD0);

#define MAP_UNITS_PER_PIXEL 19.53125f

/**
 * @brief Read an image header's height.
 * @param header Image header.
 * @return Height in pixels.
 */
static inline s16 header_height(const FieldMapImage* header)
{
    return header->height;
}

/**
 * @brief Read an image header's width.
 * @param header Image header.
 * @return Width in pixels.
 */
static inline s16 header_width(const FieldMapImage* header)
{
    return header->width;
}

/**
 * @brief Fit a requested view rectangle to the image: centre the image when it is smaller than the view, otherwise
 * scroll it to the image's origin plus its offset, clamped to the image.
 * @param x Requested left edge.
 * @param y Requested top edge.
 * @param width Requested width.
 * @param height Requested height.
 */
void FieldMapWindow::fit_view(s32 x, s32 y, s32 width, s32 height)
{
    s32 view_x = x;
    s32 view_y = y;
    s32 view_width = width;
    s32 view_height = height;
    s32 image_width = header_width(map_image);

    if (image_width < width)
    {
        view_x += (width - image_width) / 2;
        view_width = map_image->width;
    }

    s32 image_height = header_height(map_image);

    if (image_height < height)
    {
        view_y += (height - image_height) / 2;
        view_height = map_image->height;
    }

    s32 scroll_x;

    if (image_width < width)
    {
        scroll_x = 0;
    }
    else
    {
        scroll_x = map_image->origin_x + focus.x / MAP_UNITS_PER_PIXEL - width / 2.0f;

        if (scroll_x < 0)
        {
            scroll_x = 0;
        }

        if (scroll_x + width >= image_width)
        {
            scroll_x = image_width - width;
        }
    }

    s32 scroll_y;

    if (image_height < height)
    {
        scroll_y = 0;
    }
    else
    {
        scroll_y = map_image->origin_y + -focus.z / MAP_UNITS_PER_PIXEL - height / 2.0f;

        if (scroll_y < 0)
        {
            scroll_y = 0;
        }

        if (scroll_y + height >= image_height)
        {
            scroll_y = image_height - height;
        }
    }

    this->view_x = view_x;
    this->view_y = view_y;
    this->view_width = view_width;
    this->view_height = view_height;
    this->scroll_x = scroll_x;
    this->scroll_y = scroll_y;
    request_x = x;
    request_y = y;
    request_width = width;
    request_height = height;
}

/** Lookup values read from the receiver's referenced state. */
struct FieldLookupState11C
{
    u8 unk00[0x11C];
    struct
    {
        u8 unk00[0x24];
        u32 first;
        u32 second;
    }* values;
};

/**
 * @brief Register the receiver's lookup state and refresh the receiver.
 * @param object Receiver containing the lookup state at offset 0x11C.
 */
void func_0025E9A0(FieldLookupState11C* object)
{
    func_4DB530(g_vector_track_pool, object->values->first, object->values->second);
    func_4EABF0(object);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_0025E9E0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_0025EB20);

/**
 * @brief Build the map's line colour with the fade as its alpha.
 * @param map Map with the fade and the colour mode.
 * @param highlighted Nonzero for the highlighted colour.
 * @return Packed colour; undefined for the hidden layout.
 */
static inline u32 map_colour(const FieldMapWindow* map, s32 highlighted)
{
    u32 colour;

    switch (map->drawn_layout)
    {
    case FIELD_MAP_LAYOUT_CORNER:
        if (highlighted)
        {
            colour = (s32)(64.0f * map->fade / 128.0f) << 24 | 0xFFFF60;
        }
        else
        {
            colour = (s32)(64.0f * map->fade / 128.0f) << 24 | 0x808030;
        }

        break;
    case FIELD_MAP_LAYOUT_FULL:
        if (highlighted)
        {
            colour = (s32)(40.0f * map->fade / 128.0f) << 24 | 0xFFFF60;
        }
        else
        {
            colour = (s32)(40.0f * map->fade / 128.0f) << 24 | 0x808030;
        }

        break;
    }

    return colour;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", update_fade_colour__14FieldMapWindowFi);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_0025FDC0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00260140);

/** Receiver that only records that it was notified; the map completion window cuts its text short once it is. */
class FieldNotifiedFlag : public FieldCallback
{
public:
    /** @brief Start not notified. */
    FieldNotifiedFlag();

    /**
     * @brief Record the notification.
     * @param argument Unused.
     */
    virtual void on_notify(void* argument);

    u8 notified : 1;
    u8 unk04_1 : 7;
};


/** @brief Start not notified. */
FieldNotifiedFlag::FieldNotifiedFlag()
{
    notified = 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00260CA0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00260D40);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_002610C0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_002611C0);

void func_00261470(void* object)
{
    FieldSetFlag04* state = (FieldSetFlag04*)object;

    state->unk04_0 = 1;
}

s32 func_00261490(void* object)
{
    return 3;
}

void func_002614A0(void* object)
{
    FieldByte60* state = (FieldByte60*)object;

    state->unk60 = 9;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_002614B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_002614C0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_002614D0);

#pragma push
#pragma optimization_level 4
#pragma inline_depth(5)
/** @brief Destroy the command node. */
FieldStartAnimationCommand::~FieldStartAnimationCommand()
{
}
#pragma pop

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00261590);

/**
 * @brief After the wait frames, take over the finished animation's root rotation or translation when asked, then run
 * the queued commands until the last one's animation ends.
 */
void FieldIdleCommandList::update_nodes()
{
    if (wait_frames != 0)
    {
        wait_frames--;
    }
    else
    {
        if (root_rotation_pending)
        {
            root_rotation_pending = 0;
            apply_root_rotation();
        }

        if (root_translation_pending)
        {
            FieldVec4A position = *reinterpret_cast<const FieldVec4A*>(&actor->motion_list->current->animation_target->translation);
            position.y = 0.0f;
            lib_transform_vector(static_cast<LibTransformOwner*>(actor->transform)->get_transform_matrix(), &position, &position);
            actor->set_position(&position);
            root_translation_pending = 0;
        }
    }

    if (running)
    {
        FieldCommandList::update_nodes();
        FieldMotionList* animation = actor->motion_list;

        if (animation && animation->current && animation->current->loop_count < 0 && animation->current->flags.completed)
        {
            if (use_root_rotation)
            {
                root_rotation_pending = 1;
            }

            if (node_count == 0)
            {
                running = 0;
            }
        }
    }
}

/**
 * @brief Restart the actor's idle animation.
 */
void FieldIdleCommandList::restart_idle_animation()
{
    field_restart_idle(this);
}

void func_00261A00(void* object, u32 value)
{
    FieldWord3B4* state = (FieldWord3B4*)object;

    state->unk3b4 = value;
}

#pragma push
#pragma optimization_level 4
/**
 * @brief Take over the current animation's root rotation: combine it, turned a quarter turn about y, with the actor's
 * rotation and face that way.
 */
void FieldIdleCommandList::apply_root_rotation()
{
    FieldVec4B rotation = reinterpret_cast<const FieldVec4B&>(actor->motion_list->current->animation_target->orientation);
    rotation = multiply_rotations(
        multiply_rotations(rotation, FieldVec4B(0.0f, -lib_sine(0.7853982f), 0.0f, lib_cosine(0.7853982f))),
        reinterpret_cast<const FieldVec4B&>(actor->rotation));
    set_rotation_and_facing(actor, reinterpret_cast<const FieldVec4A*>(&rotation), 0.0f);
    actor->facing = FieldVec4A(0.0f);
}
#pragma pop


/**
 * @brief Once the list is empty, finish its commands: restart the actor's idle animation (or let the current one run
 * out), flag the root motion to take over and wait a frame.
 * @param list Command list to refresh.
 */
void refresh_command_list_state(FieldIdleCommandList* list)
{
    if (list->node_count == 0)
    {
        FieldMotionList* animation = list->actor->motion_list;

        if (list->restart_idle)
        {
            field_restart_idle(list);
        }
        else
        {
            animation->loop_count = 1;
            animation->callback = 0;
        }

        if (list->use_root_rotation)
        {
            list->root_rotation_pending = 1;
        }

        if (list->use_root_translation)
        {
            list->root_translation_pending = 1;
        }

        list->wait_frames = 1;
        animation->restart_current(0);

        animation->flags |= MOTION_FLAG_100;
        list->running = 0;
        return;
    }
}

/**
 * @brief Refresh the state, then run the queued commands.
 * @param arg Unused.
 */
void FieldIdleCommandList::on_notify(void* arg)
{
    refresh_command_list_state(this);
    update_nodes();
}

/**
 * @brief Start running the queued commands with the given options.
 * @param list Command list to start.
 * @param flags FieldIdleCommandStartFlags.
 */
void start_queued_commands(FieldIdleCommandList* list, u32 flags)
{
    if (list->node_count != 0)
    {
        list->running = 1;
        list->restart_idle = !(flags & IDLE_START_KEEP_MOTION);
        list->use_root_rotation = (flags & IDLE_START_ROOT_ROTATION) != 0;
        list->use_root_translation = (flags & IDLE_START_ROOT_TRANSLATION) != 0;
        list->actor->set_move_state(MOVE_STATE_SCRIPTED);
        FieldMotionList* animation = list->actor->motion_list;

        if (flags & IDLE_START_MOTION_FLAG_100)
        {
            animation->flags |= MOTION_FLAG_100;
        }
        else
        {
            animation->flags &= ~MOTION_FLAG_100;
        }

        if (flags & IDLE_START_NOTIFY_LIST)
        {
            animation->restart_current(list);
        }
        else
        {
            animation->restart_current(0);

            animation->loop_count = 1;
            animation->callback = 0;

            if (animation->current)
            {
                animation->current->flags.repeat = 0;
            }
        }
    }
}

/** @brief Delete the listed objects and destroy the command list. */
FieldIdleCommandList::~FieldIdleCommandList()
{
    release_nodes();
}

bool func_00261FC0(const void* object)
{
    const FieldWordPredicate0C* state = (const FieldWordPredicate0C*)object;

    return state->unk0c != 0;
}

void* func_00261FD0(const FieldKeyedFloatState98* object)
{
    return object->unk88;
}

s32 func_00262000(const void* source)
{
    const FieldRelativeRecord18* record = (const FieldRelativeRecord18*)source;

    for (;;)
    {
        if (record->unk00 == 0x53414648)
        {
            break;
        }

        record = record->unk0c == 0 ? 0 : (const FieldRelativeRecord18*)((const u8*)record + record->unk0c);

        if (record == 0)
        {
            return 0;
        }
    }

    return record->unk18 == 8;
}

void func_00262060(FieldPointerReset66* object)
{
    object->unk14 = 0;
    object->unk18 = 0;
    object->unk66_1 = 0;
    object->unk10 = 0;
}

/** @brief Move the animation to its last frame and clear the target's pose deltas. */
void FieldMotionNode::jump_to_last_frame()
{
    if (animation)
    {
        frame = animation->length - 1.0f;
        lib_animation_apply_frame(animation, frame, 0);
        LibAnimationTarget* state = animation_target;
        state->has_translation = 0;
        state->has_orientation = 0;
        state->has_scale = 0;
        clear_vector(&state->translation_delta);
        state->translation_delta.w = 1.0f;
        clear_vector(&state->orientation_delta);
        state->orientation_delta.w = 1.0f;
        clear_vector(&state->scale_delta);
        state->scale_delta.w = 1.0f;
        LibVector4 origin;
        origin.x = 0.0f;
        origin.y = 0.0f;
        origin.z = 0.0f;
        origin.w = 1.0f;
        copy_vector(&animation_target->channel_translation, &origin);
        LibVector4 zero;
        zero.x = 0.0f;
        zero.y = 0.0f;
        zero.z = 0.0f;
        zero.w = 0.0f;
        copy_vector(&animation_target->channel_rotation, &zero);
        copy_vector(&animation_target->channel_scale, &origin);
    }
    else
    {
        frame = 0.0f;
    }
}

/**
 * @brief Evaluate the attached channel at the current frame.
 * @return Evaluated value, or zero when no channel is attached.
 */
float FieldMotionNode::evaluate_channel()
{
    if (channel)
    {
        float value;
        channel->evaluate(frame, &value);
        return value;
    }

    return 0.0f;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_002621B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_002623D0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00262AA0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00262CF0);

FieldMotionNode::FieldMotionNode()
{
    animation = 0;
    animation_target = 0;
    callback = 0;
    root_bone = 0;
    largest_mesh = 0;
    channel = 0;
    key = -1;
    frame = 0.0f;
    play_state = 2;
    root_motion.set(FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f));
    unk64 = 0;
    speed = 1.0f;
    end_frame = -1.0f;
    start_frame = 0.0f;
    loop_count = -1;
    flags.repeat = 0;
    flags.owns_animation = 0;
    flags.reverse = 0;
    flags.channels_bound = 0;
    flags.bit4 = 0;
    flags.completed = 0;
    flags.frame_applied = 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00262FC0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_002630E0);

FieldKeyedListElement54* func_00263230(FieldKeyedFloatState98* object, u32 key)
{
    FieldResourceListNode* node = &object->link;

    for (;;)
    {
        node = node->next;

        if (&object->link == node)
        {
            break;
        }

        if (key == ((FieldKeyedListElement54*)node)->unk54)
        {
            return (FieldKeyedListElement54*)node;
        }
    }

    return 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00263280);

void func_00263B20(FieldKeyedFloatState98* object, u32 key, u16 flags, float first, float second, float third, float fourth, float fifth)
{
    object->unkac = 300.0f;
    object->unk98 = key;
    object->unk9c = first;
    object->unka0 = second;
    object->unka8 = third;
    object->unkb0 = fourth;
    object->unkb8 = 2;
    object->unkb4 = (object->unkb4 & ~0xFF) | flags;
    object->unka4 = fifth;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00263B70);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00263CA0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00263D30);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00263E50);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00263EA0);

/**
 * @brief Release the vector channel's owned entry array and clear its array pointer.
 * @param channel Vector channel whose entry array is released.
 */
void free_channel_keys(LibTrackRoot* channel)
{
    LibSlerpQuaternionTrackBase* vector = static_cast<LibSlerpQuaternionTrackBase*>(channel);

    if (!vector->state.external_keys)
    {
        delete[] vector->key_array;
    }

    vector->key_array = 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_002640E0);

/** @brief Reset the sequence: no keys, both end modes cycling, the search indices cleared. */
void FieldSlerpQuaternionTrackBase::reset()
{
    keys = 0;
    state.before_mode = LIB_TRACK_END_CYCLE;
    state.after_mode = LIB_TRACK_END_CYCLE;
    state.key_capacity = 0;
    state.key_count = 0;
    state.search_index = -1;
    state.cycle_count = 0;
    state.segment_lower = -1;
    state.segment_upper = -1;
    state.extends_segment = 0;
    state.external_keys = 0;
}

#pragma push
#pragma inline_depth(6)
/** @brief Destroy the object through its base chain. */
FieldImpactSound::~FieldImpactSound()
{
}
#pragma pop

/** @brief Run the base handler, detach the object and delete it. */
void FieldImpactSound::stop_or_suspend()
{
    FieldPlacedSound::stop_or_suspend();
    lib_object_detach_owner(this);
    release();
}

/** @brief Drop the owner actor's playing hit sound count, then delete this object. */
void FieldImpactSound::release()
{
    if (id != 0)
    {
        FieldNamedActorBase* found = static_cast<FieldNamedActorBase*>(
            g_field_context_ref->context->object_manager->find_object_by_id(owner_id, 0x10000));

        if (found != 0 && found->hit_sound_count > 0)
        {
            found->hit_sound_count--;
        }
    }

    delete this;
}

/**
 * @brief Get a cell's colour.
 * @param cell Cell to read.
 * @return The cell's colour.
 */
static inline FieldVec4A* field_particle_colour(FieldBurstParticle* cell)
{
    return &cell->colour;
}

/**
 * @brief Move the live cells, copy them into an output batch, grow the vf26/vf27 bounds, and once their delay runs
 *        out fade them and retire the transparent ones.
 * @param capacity Output budget, counted in steps of the column count.
 * @param output FieldParticleOutput records.
 * @return Entries used.
 */
s32 FieldBurstParticles::fill_batch(s32 capacity, void* output)
{
    FieldParticleOutput* record = static_cast<FieldParticleOutput*>(output);
    s32 processed = 0;

    while (processed < capacity && cursor < cell_count)
    {
        if (!live_cells->test(cursor))
        {
            cursor++;
            continue;
        }

        FieldBurstParticle* cell = reinterpret_cast<FieldBurstParticle*>(cells + cursor * sizeof(FieldBurstParticle));
        // TODO: Nothing reads this copy, but the target keeps it and its stack slot.
        FieldVec4B previous = cell->position;
        FieldVec4B* velocity = &cell->velocity;
        FieldVec4B* position = &cell->position;
        *position += *velocity * g_frame_seconds;
        record->position.set(cell->position);
        vu0_load_vf1(&record->position);
        FieldVec4A* attributes = &cell->colour;
        record->colour.set(*attributes);
        field_copy_vector(&record->size, FieldVec4B(0.0f, cell->size, cell->size, 0.0f));
        vu0_extend_bounds_vf1();
        record++;
        float delay = cell->delay;
        delay -= 60.0f * g_frame_seconds;
        cell->delay = delay;

        if (delay <= 0.0f)
        {
            field_particle_colour(cell)->w -= 8.0f * (60.0f * g_frame_seconds);

            if (field_particle_colour(cell)->w <= 0.0f)
            {
                live_cells->reset(cursor);
            }
        }

        cursor++;
        processed += columns;
    }

    return processed;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00264680);
