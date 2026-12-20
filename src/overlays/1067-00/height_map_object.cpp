#include "include_asm.h"
#include "vu0.h"
#include "overlays/1067-00/height_map_object.h"
#include "overlays/1067-00/map_shapes.h"
#include "overlays/1067-00/door_state.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/1067-00/animation_entries.h"
#include "overlays/1067-00/scene_particles.h"
#include "main/resident_data.h"
#include "overlays/lib/shape.h"
#include "sdk/main/libc_0013CA60.h"
#include "sdk/main/libc_0013C6D0.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/lib/model.h"
#include "overlays/lib/scene.h"
#include "overlays/lib/light.h"
#include "overlays/1067-00/field_delta.h"
#include "overlays/1067-00/map_object_inlines.h"
#include "main/decode.h"
#include "overlays/1067-00/script_object.h"

/** Width and depth of a cell in a map object's height cell grid. */
static const float HEIGHT_CELL_SIZE = 1000.0f;

/** Delayed release with vtable D_154BF0 in main data: releases its target after a number of frames. */
class FieldDelayedRelease : public FieldListObject
{
public:
    /** @brief Start with no target and no delay. */
    FieldDelayedRelease()
    {
        target = 0;
        delay = 0.0f;
    }

    /** @brief Destroy the object. */
    virtual ~FieldDelayedRelease();

    /**
     * @brief Report this object's default list kind.
     * @return Always 9.
     */
    virtual s32 get_default_list_kind();

    /** @brief Count the delay down, then release the target and this object. */
    virtual void update();

    FieldListObject* target;
    float delay;
};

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

FieldLightFlicker::~FieldLightFlicker()
{
}

/** @brief Detach the object and add it to the resident release queue. */
void FieldLightFlicker::release()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

/**
 * @brief Report this flicker's default list kind.
 * @return Always 4.
 */
s32 FieldLightFlicker::get_default_list_kind()
{
    return 4;
}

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

    float ground = func_004E7250(grid, reinterpret_cast<const LibVector4*>(point));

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
    LibEntryManager* table = static_cast<LibEntryManager*>(scene);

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

/**
 * @brief Hand the scene over to a fader that releases it in two frames, restore the camera, then run the base reset.
 * @param value Release mode; the release ring passes zero.
 */
void FieldMapObject::unload(s32 value)
{
    if (scene)
    {
        FieldDelayedRelease* fader = new (0) FieldDelayedRelease;
        fader->target = static_cast<FieldListObject*>(scene);
        fader->delay = 2.0f;
        g_update_list->append_node(fader, -1);
        scene = 0;
    }

    g_field_context_ref->context->camera->reattach_motion_states();
    FieldShapedObject::unload(value);
}

/**
 * @brief Unload the object and release its animation list, doors, light flickers, height entries and cell grid.
 */
void FieldMapObject::reset_and_release()
{
    unload(0);
    is_unloaded = 0;

    if (animations)
    {
        lib_object_detach_owner(animations);
        animations->release();
        animations = 0;
    }

    doors.release_nodes();
    light_flickers.release_nodes();
    delete[] height_entries;
    height_entries = 0;
    delete[] cell_masks;
    cell_masks = 0;
}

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

    s32 count = static_cast<LibEntryManager*>(actor->scene)->header->count;

    for (s32 i = 0; i < count; i++)
    {
        if (static_cast<LibEntryManager*>(actor->scene)->entries[i].metadata->kind != 2)
        {
            continue;
        }

        lib_copy_entry_name(static_cast<LibEntryManager*>(actor->scene), i, name);

        if (lib_compare_bounded_strings(name, g_random_light_prefix, 8) != 0)
        {
            continue;
        }

        FieldLightFlicker* flicker = new (0) FieldLightFlicker;
        flicker->light = static_cast<LibLight*>(static_cast<LibEntryManager*>(actor->scene)->entries[i].handle);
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

/**
 * @brief Give a map object its shape resource (its ATRM block) through FieldShapedObject's handler.
 * @param object Map object.
 * @param resource Shape resource.
 * @param first Unused.
 * @param second Unused.
 */
void set_map_shape_resource(void* object, void* resource, s32 first, s32 second)
{
    static_cast<FieldShapedObject*>(object)->FieldShapedObject::set_shape_resource(resource);
}

/**
 * @brief Test whether the animation with a key is playing.
 * @param key Animation key.
 * @return One while it plays, or zero when it doesn't or no animation has the key.
 */
s32 FieldMapObject::is_animation_playing(u32 key)
{
    FieldListLinks* node;
    FieldListLinks* head = animations->list_head();

    for (node = head; ; )
    {
        node = node->next;

        if (node == 0 || head == node)
        {
            break;
        }

        FieldKeyedAnimationEntry* entry = static_cast<FieldKeyedAnimationEntry*>(node);

        if (key == entry->key)
        {
            return entry->playing;
        }
    }

    return 0;
}

/**
 * @brief Find the animation with a key.
 * @param key Animation key.
 * @return The animation, or null when no entry has the key.
 */
LibAnimation* FieldMapObject::find_animation(u32 key)
{
    FieldListLinks* node;
    FieldListLinks* head = animations->list_head();

    for (node = head; ; )
    {
        node = node->next;

        if (node == 0 || head == node)
        {
            break;
        }

        FieldKeyedAnimationEntry* entry = static_cast<FieldKeyedAnimationEntry*>(node);

        if (key == entry->key)
        {
            return entry->animation;
        }
    }

    return 0;
}

/**
 * @brief Start the animation with a key from the beginning.
 * @param key Animation key.
 * @param value Integer the entry stores as a float.
 */
void FieldMapObject::start_animation(u32 key, s32 value)
{
    FieldListLinks* node;
    FieldListLinks* head = animations->list_head();

    for (node = head; ; )
    {
        node = node->next;

        if (node == 0 || head == node)
        {
            break;
        }

        FieldKeyedAnimationEntry* entry = static_cast<FieldKeyedAnimationEntry*>(node);

        if (key == entry->key)
        {
            entry->restart(value);
            break;
        }
    }
}

/**
 * @brief Add a keyed animation entry to the map's animation list, when it has one.
 * @param data Animation resource.
 * @param key Key the entry is looked up by.
 */
void FieldMapObject::add_animation(void* data, u32 key)
{
    if (animations)
    {
        animations->append_node(new (0) FieldKeyedAnimationEntry(data, key), -1);
    }
}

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

/**
 * @brief Test whether an actor is still going through one of the map object's doors: a door it drives whose state
 *        is 1 to 5.
 * @param context Map object.
 * @param selector Object ID of the actor.
 * @return One when such a door exists, otherwise zero.
 */
s32 is_actor_using_door(void* context, s32 selector)
{
    const FieldMapObject* object = static_cast<const FieldMapObject*>(context);
    const FieldListLinks* node = reinterpret_cast<const FieldListLinks*>(&object->doors.sentinel);
    const FieldListLinks* sentinel = node;

    for (;;)
    {
        node = node->next;
        bool absent = !node;

        if (absent || sentinel == node)
        {
            break;
        }

        const FieldDoor* element = static_cast<const FieldDoor*>(node);

        if (selector == static_cast<s16>(element->key))
        {
            bool active;

            if (element->state <= 0 || element->state >= 6)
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

// TODO: Guessed shape. The game reads left.x before right.x and leaves two dead copies, like FieldVec4B's
// subtract() called from operator-=; those read right.x first, so these stand-ins keep x in a local.
/**
 * @brief Subtract the first three components of a vector in place.
 * @param left Vector to update.
 * @param right Vector to subtract.
 * @return A copy of the updated vector.
 */
static inline FieldVec4B field_subtract_xyz(FieldVec4B& left, const FieldVec4B& right)
{
    float x = left.x;
    left.x = x - right.x;
    left.y -= right.y;
    left.z -= right.z;
    return left;
}

/**
 * @brief Subtract the first three components of a vector in place.
 * @param left Vector to update.
 * @param right Vector to subtract.
 * @return A copy of the updated vector.
 */
static inline FieldVec4B field_subtract_assign(FieldVec4B& left, const FieldVec4B& right)
{
    field_subtract_xyz(left, right);
    return left;
}

/**
 * @brief Close at once the first driven door within 200 units of an actor.
 * @param context Map object.
 * @param selector Object ID of the actor.
 * @param value Close sound passed to fade_out.
 * @return Always 0.
 */
s32 close_door_near_actor(void* context, s32 selector, u32 value)
{
    FieldMapObject* object = static_cast<FieldMapObject*>(context);
    FieldCharacterActor* actor = static_cast<FieldCharacterActor*>(
        g_field_context_ref->context->object_manager->find_object_by_id(selector, 8));

    if (!actor->head_entry)
    {
        return 0;
    }

    FieldListLinks* node = reinterpret_cast<FieldListLinks*>(&object->doors.sentinel);

    for (;;)
    {
        node = node->next;

        if (!node)
        {
            break;
        }

        bool end;

        if (reinterpret_cast<FieldListLinks*>(&object->doors.sentinel) == node)
        {
            end = true;
        }
        else
        {
            end = false;
        }

        if (end)
        {
            break;
        }

        FieldDoor* element = static_cast<FieldDoor*>(node);

        if (static_cast<s16>(element->key) == -1)
        {
            continue;
        }

        FieldVec4B delta(actor->position);
        field_subtract_assign(delta, element->center);

        if (field_vector_length(reinterpret_cast<const FieldVec4A&>(delta)) <= 200.0f)
        {
            close_door(element, value, 0.0f);
            return 0;
        }
    }

    return 0;
}

/**
 * @brief Have an actor drive the nearest free door within 300 units.
 * @param context Map object.
 * @param selector Object ID of the actor.
 * @param value Value passed to start_actor_drive.
 * @return 1 when a door is started; otherwise 0.
 */
s32 drive_nearest_door(void* context, s32 selector, u32 value)
{
    FieldCharacterActor* actor = static_cast<FieldCharacterActor*>(
        g_field_context_ref->context->object_manager->find_object_by_id(selector, 8));

    if (!actor->head_entry)
    {
        return 0;
    }

    FieldVec4A nearest_delta;
    float nearest_distance = 3.4028235e38f;
    FieldMapObject* object = static_cast<FieldMapObject*>(context);
    FieldListLinks* node = reinterpret_cast<FieldListLinks*>(&object->doors.sentinel);
    FieldDoor* nearest = 0;

    for (;;)
    {
        node = node->next;

        if (!node)
        {
            break;
        }

        bool end;

        if (reinterpret_cast<FieldListLinks*>(&object->doors.sentinel) == node)
        {
            end = true;
        }
        else
        {
            end = false;
        }

        if (end)
        {
            break;
        }

        FieldDoor* element = static_cast<FieldDoor*>(node);

        if (static_cast<s16>(element->key) != -1)
        {
            continue;
        }

        setup_door_geometry(element);
        FieldVec4B delta(actor->position);
        field_subtract_assign(delta, element->center);
        float distance = field_vector_length(reinterpret_cast<const FieldVec4A&>(delta));

        if (distance <= 300.0f && nearest_distance > distance)
        {
            nearest_distance = distance;
            nearest = element;
            nearest_delta = reinterpret_cast<const FieldVec4A&>(delta);
        }
    }

    if (nearest)
    {
        open_door_for_actor(nearest, &nearest_delta, actor, selector, value);
        return 1;
    }

    return 0;
}

extern const char g_door_normal_prefix[];
extern const char g_door_slide_prefix[];
extern const char g_door_auto_prefix[];

/** Per-door setting matched by name: the door's starting frame and state. */
struct FieldDoorSetting
{
    float frame;
    char name[0x11];
    s8 state;
    u8 unk16[2];
};

/**
 * @brief Create a door state for each door node, apply its named settings, then free the settings table.
 */
void FieldMapObject::create_door_states()
{
    char name[32];

    for (void* node = lib_find_renderable_entry(static_cast<LibEntryManager*>(scene), 0); node != 0;
         node = lib_find_next_renderable_entry(static_cast<LibEntryManager*>(scene), node))
    {
        lib_copy_handle_entry_name(static_cast<LibEntryManager*>(scene), node, name);
        bool door = false;

        if (lib_compare_bounded_strings(name, g_door_normal_prefix, 10) == 0)
        {
            door = true;
        }
        else if (lib_compare_bounded_strings(name, g_door_slide_prefix, 9) == 0)
        {
            door = true;
        }
        else if (lib_compare_bounded_strings(name, g_door_auto_prefix, 8) == 0)
        {
            door = true;
        }

        if (!door)
        {
            continue;
        }

        FieldDoor* object = new (0) FieldDoor;

        if (bind_door_node(object, node, static_cast<LibEntryManager*>(scene), animations->animation))
        {
            doors.append_node(object, -1);

            if (door_settings)
            {
                for (s32 i = 0; i < 16; i++)
                {
                    if (strcmp(name, reinterpret_cast<FieldDoorSetting*>(door_settings)[i].name) == 0)
                    {
                        object->frame = reinterpret_cast<FieldDoorSetting*>(door_settings)[i].frame;
                        object->state = reinterpret_cast<FieldDoorSetting*>(door_settings)[i].state;
                        break;
                    }
                }
            }
        }
        else
        {
            delete object;
        }
    }

    delete[] reinterpret_cast<FieldDoorSetting*>(door_settings);
    door_settings = 0;
}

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

/**
 * @brief Bind the shape channel to the shape data and scene, then create its shape nodes with the map's animation
 *        when it has one.
 */
void FieldMapObject::bind_shape_channel()
{
    FieldMapShapeChannel* channel = static_cast<FieldMapShapeChannel*>(shape_channel);
    FieldMapAnimationList* animation_list;
    bind_shape_resource(channel, shape_data);
    bind_shape_transforms(channel, static_cast<LibScene*>(scene));
    animation_list = animations;

    if (animation_list->animation != 0)
    {
        channel->create_shape_nodes_with_animation(animation_list);
    }
}

/**
 * @brief Create the map shape channel unless the object has one.
 * @return Always 1.
 */
s32 FieldMapObject::allocate_shape_channel()
{
    if (shape_channel)
    {
        return 1;
    }

    shape_channel = new (0) FieldMapShapeChannel;
    return 1;
}

/**
 * @brief Set the colour modulation of every renderable entry, then remember it.
 * @param color Colour modulation.
 */
void FieldMapObject::set_colour_modulation(const LibVector4* color)
{
    for (LibColorModel* entry =
             static_cast<LibColorModel*>(lib_find_renderable_entry(static_cast<LibEntryManager*>(scene), 0));
         entry != 0;
         entry = static_cast<LibColorModel*>(
             lib_find_next_renderable_entry(static_cast<LibEntryManager*>(scene), entry)))
    {
        copy_vector(&entry->color_modulation, color);
        entry->update_combined_color_factor();
    }

    copy_vector(reinterpret_cast<LibVector4*>(&color_modulation), color);
}

s32 func_0045DCC0(LibVector4* points);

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

/** Down ray for the shape height test: a start point and a direction. */
struct FieldHeightRay
{
    FieldVec4A start;
    FieldVec4A direction;
};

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
            s32 found = func_0045DCC0(points);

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

/**
 * @brief Under the field heap, re-add the animation list, replay the map animation and recreate the doors, bind the
 *        shapes and character shadows, and add the light flickers.
 */
void FieldMapObject::restore_visibility()
{
    void* heap = resident_exchange_allocation_heap(g_field_context_ref->context->resident_heap);

    if (animations)
    {
        g_update_list->append_node(animations, -1);
    }

    if (animation_data)
    {
        animations->load_and_play_animation(animation_data, scene);
        create_door_states();
    }

    if (shape_data)
    {
        bind_shape_channel();
    }

    if (shape_channel)
    {
        g_field_context_ref->context->object_manager->create_character_shadows();
    }

    add_light_flickers(this);
    resident_exchange_allocation_heap(heap);
}

/** @brief Show the scene once it is loaded and the object is active, then update the object, doors and light flickers. */
void FieldMapObject::update()
{
    if (show_scene_pending && is_active())
    {
        show_scene_pending = false;
        lib_scene_set_hidden(static_cast<LibEntryManager*>(scene), false);
    }

    FieldShapedObject::update();
    doors.update_nodes();
    light_flickers.update_nodes();
}

extern u8 g_single_payload_lists;
extern const char g_map_object_root_name[];

void func_00472570(LibEntryManager* manager, s32 check);

void* func_00472C90(const LibEntryManager* manager, void* handle);

void* func_004731A0(const LibEntryManager* manager);

/** Partial height grid flags. */
struct FieldHeightGridFlags
{
    u8 unk00[0x50];
    u8 unk50;
    u8 unk51;
    u8 unk52[0xF];
    u8 unk61;
};

/**
 * @brief Set a bit in every cell mask of a rectangle of the object's cell grid.
 * @param object Object that owns the grid.
 * @param x_start First column.
 * @param z First row.
 * @param x_end Column past the last one.
 * @param z_end Row past the last one.
 * @param bit Bit to set.
 */
static inline void field_mark_cells(FieldMapObject* object, s32 x_start, s32 z, s32 x_end, s32 z_end, u32 bit)
{
    for (; z < z_end; z++)
    {
        for (s32 x = x_start; x < x_end; x++)
        {
            object->cell_masks[x + z * object->cell_columns] |= bit;
        }
    }
}

/**
 * @brief Load the object's scene, then build its height entries and the cell grid that says which entries cover
 *        each 1000-unit cell.
 */
void FieldMapObject::load_scene_and_heights()
{
    g_single_payload_lists = 0;

    if (!build_scene_objects(0, 1))
    {
        g_single_payload_lists = g_field_context_ref->context->single_payload_lists != 0;
        return;
    }

    g_single_payload_lists = g_field_context_ref->context->single_payload_lists != 0;
    func_00472570(static_cast<LibEntryManager*>(scene), 0);

    if (map_flags & 8)
    {
        func_004724A0(static_cast<LibEntryManager*>(scene));
    }

    transform = lib_find_transform_entry(static_cast<LibEntryManager*>(scene), g_map_object_root_name);
    set_shadow_alpha_write(1);
    lib_scene_set_hidden(static_cast<LibEntryManager*>(scene), 1);
    s32 count = static_cast<LibEntryManager*>(scene)->header->count;

    for (s32 i = 0; i < count; i++)
    {

        if (static_cast<LibEntryManager*>(scene)->entries[i].metadata->kind == 8)
        {
            LibModel* model = static_cast<LibModel*>(static_cast<LibEntryManager*>(scene)->entries[i].handle);
            LibModelEntryList* children = &model->children;

            if (children)
            {
                children->unk88 = 2;
            }

            model->draw_flags &= ~1;
        }
    }

    LibHeightGridTransform* grid = static_cast<LibHeightGridTransform*>(func_004731A0(static_cast<LibEntryManager*>(scene)));
    height_entry_count = 0;

    while (grid)
    {
        height_entry_count++;
        grid = static_cast<LibHeightGridTransform*>(func_00472C90(static_cast<LibEntryManager*>(scene), grid));
    }

    if (height_entry_count)
    {
        height_entries = new (0) FieldHeightEntry[height_entry_count];
        grid = static_cast<LibHeightGridTransform*>(func_004731A0(static_cast<LibEntryManager*>(scene)));
        s32 found = 0;
        FieldHeightBounds total;
        total.min_x = 3.4028235e38f;
        total.min_z = 3.4028235e38f;
        total.max_x = -3.4028235e38f;
        total.max_z = -3.4028235e38f;
        FieldHeightBounds* bounds = new (0) FieldHeightBounds[height_entry_count];

        while (grid)
        {
            height_entries[found].bind_grid(grid);
            s32* extent = &grid->grid->min_x;
            grid->update_transform_matrix();
            LibVector4 corner;
            FieldHeightBounds box;
            corner.x = extent[0];
            corner.y = 0.0f;
            corner.z = extent[1];
            corner.w = 1.0f;
            vu0_dot_matrix_rows(grid->get_transform_matrix(), &corner, &corner);
            box.min_x = corner.x;
            box.min_z = corner.z;
            corner.x = extent[2];
            corner.y = 0.0f;
            corner.z = extent[3];
            corner.w = 1.0f;
            vu0_dot_matrix_rows(grid->get_transform_matrix(), &corner, &corner);
            box.max_x = corner.x;
            box.max_z = corner.z;

            if (!(box.min_x <= box.max_x))
            {
                float swap = box.min_x;
                box.min_x = box.max_x;
                box.max_x = swap;
            }

            if (!(box.min_z <= box.max_z))
            {
                float swap = box.min_z;
                box.min_z = box.max_z;
                box.max_z = swap;
            }

            if (!(total.min_x <= box.min_x))
            {
                total.min_x = box.min_x;
            }

            if (!(total.min_z <= box.min_z))
            {
                total.min_z = box.min_z;
            }

            if (total.max_x < box.max_x)
            {
                total.max_x = box.max_x;
            }

            if (total.max_z < box.max_z)
            {
                total.max_z = box.max_z;
            }

            bounds[found] = box;
            reinterpret_cast<FieldHeightGridFlags*>(grid)->unk50 = 1;
            reinterpret_cast<FieldHeightGridFlags*>(grid)->unk61 = 0;
            reinterpret_cast<FieldHeightGridFlags*>(grid)->unk51 = 0;
            found++;
            grid = static_cast<LibHeightGridTransform*>(func_00472C90(static_cast<LibEntryManager*>(scene), grid));
        }

        if (height_entry_count <= 32)
        {
            cell_bounds = total;
            cell_columns = (HEIGHT_CELL_SIZE + (total.max_x - total.min_x) - 1.0f) / HEIGHT_CELL_SIZE;
            cell_rows = (HEIGHT_CELL_SIZE + (total.max_z - total.min_z) - 1.0f) / HEIGHT_CELL_SIZE;

            if (!cell_columns)
            {
                cell_columns = 1;
            }

            if (!cell_rows)
            {
                cell_rows = 1;
            }

            cell_masks = new (0) u32[cell_columns * cell_rows];

            if (cell_masks)
            {
                memset_guess(cell_masks, 0, cell_columns * sizeof(u32) * cell_rows);

                for (s32 j = 0; j < found; j++)
                {
                    FieldHeightBounds* box = &bounds[j];
                    s32 x_start = (box->min_x - total.min_x) / HEIGHT_CELL_SIZE;
                    s32 z = (box->min_z - total.min_z) / HEIGHT_CELL_SIZE;
                    s32 x_end = 1.0f + (box->max_x - total.min_x) / HEIGHT_CELL_SIZE;
                    s32 z_end = 1.0f + (box->max_z - total.min_z) / HEIGHT_CELL_SIZE;

                    if (cell_columns < x_end)
                    {
                        x_end = cell_columns;
                    }

                    if (cell_rows < z_end)
                    {
                        z_end = cell_rows;
                    }

                    field_mark_cells(this, x_start, z, x_end, z_end, 1 << j);
                }
            }
        }

        delete[] bounds;
    }

    show_scene_pending = 1;
    is_loaded = 1;
}

/**
 * @brief Set a map object's map flags.
 * @param object Map object.
 * @param flags Map flags, MAP_FLAG_ bits.
 */
void set_map_flags(FieldMapObject* object, u32 flags)
{
    object->map_flags = flags;
    object->shape_heights = (flags & MAP_FLAG_SHAPE_HEIGHTS) != 0;
}

/**
 * @brief Give a map object its map data (its MAP block), which it then releases itself, and its map flags.
 * @param object Map object.
 * @param map_data Map data buffer.
 * @param flags Map flags, MAP_FLAG_ bits.
 */
void set_map_data(FieldMapObject* object, u32 map_data, u32 flags)
{
    object->keeps_map_data = 0;
    object->map_data = map_data;
    object->map_flags = flags;
    object->shape_heights = (flags & MAP_FLAG_SHAPE_HEIGHTS) != 0;
}

/**
 * @brief Create the object's scene from its data, hand its script data to the field script unless asked not to, and
 * create the animation list when the channel is created.
 * @param object Object to set up.
 * @param mode Mode passed to the field script.
 * @param skip_script Nonzero to leave the field script alone.
 */
void setup_map_object(FieldMapObject* object, s32 mode, s32 skip_script)
{
    object->scene = new (0) FieldScene;
    lib_scene_use_data(static_cast<LibScene*>(object->scene), (u8*)RESIDENT_ALIGN_RESOURCE(object->map_data));
    object->load_scene_and_heights();

    if (!skip_script)
    {
        g_field_context_ref->context->script
            ->load_script((void*)RESIDENT_ALIGN_RESOURCE(object->script_data),
                            (void*)RESIDENT_ALIGN_RESOURCE(object->script_messages), mode);
    }

    if (!object->allocate_shape_channel())
    {
        return;
    }

    object->shape_data = (void*)RESIDENT_ALIGN_RESOURCE(object->shape_resource);
    object->animations = new (0) FieldMapAnimationList;

    // TODO: This check does nothing, but the game reads the list back here; I think code after it was removed.
    if (!object->animations)
    {
        return;
    }
}

/** @brief Release the animation list and the base object, then put the camera's motion states back. */
void FieldMapObject::release()
{
    if (animations != 0)
    {
        lib_object_detach_owner(animations);
        animations->release();
        animations = 0;
    }

    FieldObject::release();
    g_field_context_ref->context->camera->reattach_motion_states();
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

/**
 * @brief Release the doors, light flickers, height data, buffers and scene, and hand the map data to a release object
 *        unless it is kept.
 */
FieldMapObject::~FieldMapObject()
{
    doors.release_nodes();
    light_flickers.release_nodes();
    delete[] height_entries;
    height_entries = 0;
    delete[] cell_masks;
    cell_masks = 0;
    delete static_cast<u8*>(shape_resource);
    shape_resource = 0;

    if (!script_buffers_taken)
    {
        delete[] reinterpret_cast<u8*>(script_data);
        script_data = 0;
        delete reinterpret_cast<u8*>(script_messages);
        script_messages = 0;
    }

    delete[] static_cast<u8*>(animation_data);
    animation_data = 0;

    if (scene)
    {
        static_cast<LibEntryManager*>(scene)->destroy();
        scene = 0;
    }

    delete[] reinterpret_cast<u8*>(door_settings);
    door_settings = 0;

    if (!keeps_map_data && map_data)
    {
        FieldDelayedAllocationRelease* release = new (0) FieldDelayedAllocationRelease;
        release->allocation = reinterpret_cast<void*>(map_data);
        g_update_list->append_node(release, -1);
        map_data = 0;
    }
}

/** @brief Start with no data, white colour modulation and every flag clear, and mark the type as a map object. */
FieldMapObject::FieldMapObject()
{
    height_entries = 0;
    scene = 0;
    map_data = 0;
    script_data = 0;
    script_messages = 0;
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
    type_flags |= FIELD_TYPE_MAP_OBJECT;
}

/** @brief Queue the owned allocation for release, then destroy the object. */
FieldDelayedAllocationRelease::~FieldDelayedAllocationRelease()
{
    if (allocation)
    {
        resident_queue_allocation_release(g_resident_release_queues, allocation);
    }
}

/** @brief Detach the object, then delete it through its virtual handler. */
void FieldDelayedAllocationRelease::update()
{
    lib_object_detach_owner(this);
    release();
}

/** @brief Destroy the object. */
FieldDelayedRelease::~FieldDelayedRelease()
{
}

/** @brief Count the delay down, then release the target and this object. */
void FieldDelayedRelease::update()
{
    if (!(delay <= 0.0f))
    {
        delay -= 1.0f;
    }
    else
    {
        if (target)
        {
            target->release();
        }

        lib_object_detach_owner(this);
        release();
    }
}

/**
 * @brief Report this object's default list kind.
 * @return Always 9.
 */
s32 FieldDelayedRelease::get_default_list_kind()
{
    return 9;
}
