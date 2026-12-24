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
#include "overlays/1070-00/debug_build.h"

extern const char D_334FA8[];

void func_121E80(void* owner, void* object);

extern void* D_001B6620;

static const float HEIGHT_CELL_SIZE = 1000.0f;

/** Down ray for the shape height test: a start point and a direction. */
struct FieldHeightRay
{
    FieldVec4A start;
    FieldVec4A direction;
};

/**
 * @brief Find a point's cell in a grid of 1000-unit cells.
 * @param columns Cells per row.
 * @param x Distance from the grid's left edge.
 * @param z Distance from the grid's near edge.
 * @return Cell index.
 */
static inline s16 field_cell_index(s8 columns, float x, float z)
{
    return (s8)(s32)(x / HEIGHT_CELL_SIZE) + columns * (s8)(s32)(z / HEIGHT_CELL_SIZE);
}

/** Partial callback interface with a method at vtable offset 0x10. */
class FieldCallbackDispatch10
{
public:
    virtual void slot00();

    virtual void slot04();

    virtual void callback();
};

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/height_map_object", func_00259260);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/height_map_object", func_002592B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/height_map_object", func_00259450);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/height_map_object", func_00259600);

// TODO: FieldMapObject::collect_heights inlines this but it keeps its out-of-line copy; only auto-inlining does that here.
#pragma push
#pragma auto_inline on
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
#pragma pop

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/height_map_object", func_00259AC0);

extern const char g_random_light_prefix[];

/**
 * @brief Attach a random flicker to each light entry named RNDLIGHT.
 * @param actor Actor whose scene is searched.
 */
void add_light_flickers(FieldMapObject* actor)
{
    char name[32];

    if (!actor->scene)
    {
        return;
    }

    s32 count = actor->scene->header->count;

    for (s32 i = 0; i < count; i++)
    {
        if (actor->scene->entries[i].metadata->kind != 2)
        {
            continue;
        }

        lib_copy_entry_name(actor->scene, i, name);

        if (lib_compare_bounded_strings(name, g_random_light_prefix, 8) != 0)
        {
            continue;
        }

        FieldLightFlicker* flicker = new (783, D_334FA8) FieldLightFlicker;
        flicker->light = static_cast<LibLight*>(actor->scene->entries[i].handle);
        flicker->intensity = flicker->base = flicker->light->color.w;
        flicker->scale = flicker->base;
        flicker->timer = resident_random_range(4, 20);
        flicker->target = flicker->base + flicker->scale * (0.01f * resident_random_range(-flicker->range, flicker->range));
        flicker->step = (flicker->target - flicker->intensity) / flicker->timer;

        switch (name[8])
        {
        case '0':
            flicker->range = 40;
            break;
        case '1':
            flicker->range = 20;
            break;
        }

        actor->light_flickers.append_node(flicker, -1);
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/height_map_object", func_00259DC0);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/height_map_object", func_00259F10);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/height_map_object", func_0025A0C0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/height_map_object", func_0025A230);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/height_map_object", func_0025A410);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/height_map_object", func_0025A830);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/height_map_object", func_0025A9A0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/height_map_object", func_0025AA30);

s32 shape_hit_contact_points(LibVector4* points);

/**
 * @brief Collect the ground heights under a point: from the height entries of the point's grid cell (or every entry
 *        when there is no cell grid), then from the shape lists when asked to.
 * @param point Point to test; without a cell grid its w is set to one.
 * @param heights Receives up to eight heights.
 * @param range Margin added to each entry's band; zero skips the band test.
 * @param use_shapes Nonzero to also cast a ray down through the shape lists.
 * @return How many heights were stored.
 */
s32 FieldMapObject::collect_heights(const FieldVec4A* point, float* heights, s16 range, bool use_shapes)
{
    s32 count = 0;
    float height;

    if (height_entries)
    {
        if (cell_masks)
        {
            if (point->x < cell_bounds.min_x || !(point->x < cell_bounds.max_x))
            {
                goto shapes;
            }

            if (point->z < cell_bounds.min_z || !(point->z < cell_bounds.max_z))
            {
                goto shapes;
            }

            u32 mask = cell_masks[field_cell_index(cell_columns, point->x - cell_bounds.min_x,
                                                           point->z - cell_bounds.min_z)];

            if (mask)
            {
                for (s32 i = 0; i < 32 && count < 8; i++)
                {
                    if (mask & (1 << i))
                    {
                        if (height_entries[i].query_height(point, &height, range))
                        {
                            heights[count++] = height;
                        }
                    }
                }
            }
        }
        else
        {
            const_cast<FieldVec4A*>(point)->w = 1.0f;

            for (s32 i = 0; i < height_entry_count && count < 8; i++)
            {
                if (height_entries[i].query_height(point, &height, range))
                {
                    heights[count++] = height;
                }
            }
        }
    }

shapes:
    if (shape_heights && shape_channel && use_shapes)
    {
        FieldHeightRay ray;
        FieldVec4A down(0.0f, -1.0f, 0.0f, 1.0f);
        FieldVec4A start = *point;
        start.y += 100.0f;
        ray.start = start;
        ray.direction = down;

        for (s32 i = 0; i < 2; i++)
        {
            u8 hit;

            if (i == 0)
            {
                if (!shape_channel->data)
                {
                    continue;
                }

                hit = collision_hits_ray(shape_channel, &ray);
            }
            else
            {
                hit = static_cast<FieldMapShapeChannel*>(shape_channel)->test_with_borrowed_attributes(&ray);
            }

            if (!hit)
            {
                continue;
            }

            LibVector4 points[2];
            s32 found = shape_hit_contact_points(points);

            if (!found)
            {
                continue;
            }

            if (found == 1)
            {
                heights[count++] = points[0].y;
            }
            else
            {
                heights[count++] = points[0].y < points[1].y ? points[0].y : points[1].y;
            }
        }
    }

    return count;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/height_map_object", func_0025B0F0);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/height_map_object", func_0025B370);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/height_map_object", func_0025BBF0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/height_map_object", func_0025BDD0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/height_map_object", func_0025BE50);

/** @brief Start with no data, white colour modulation and every flag clear, and mark the type as a map object. */
FieldMapObject::FieldMapObject()
{
    height_entries = 0;
    scene = 0;
    map_data = 0;
    script_data = 0;
    animation_data = 0;
    animations = 0;
    door_settings = 0;
    keeps_map_data = 0;
    height_entry_count = 0;
    map_flags = 0;
    reinterpret_cast<FieldVec4B&>(color_modulation) = FieldVec4B(1.0f, 1.0f, 1.0f, 1.0f);
    shape_heights = 0;
    show_scene_pending = 0;
    script_buffers_taken = 0;
    cell_masks = 0;
    map_effect = 0;
    type_flags |= FIELD_TYPE_MAP_OBJECT;
}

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/height_map_object", func_0025C2D0);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/height_map_object", func_0025C3A0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/height_map_object", func_0025C3B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/height_map_object", func_0025C3C0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/height_map_object", func_0025C3D0);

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
