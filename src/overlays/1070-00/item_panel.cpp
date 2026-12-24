#include "include_asm.h"
#include "overlays/1070-00/text_002E55F0.h"
#include "overlays/1070-00/text_002649B0.h"
#include "overlays/1070-00/text_001E2B40.h"
#include "overlays/1067-00/list_window.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/1067-00/resource_widgets.h"
#include "overlays/1067-00/text_transform.h"
#include "vu0.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/lib/matrix_vu0.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/1067-00/buffer_slots.h"
#include "overlays/1067-00/script_object.h"
#include "main/resident_data.h"
#include "overlays/lib/scene_objects.h"
#include "overlays/lib/renderer.h"
#include "overlays/lib/model.h"
#include "overlays/1067-00/field_delta.h"
#include "overlays/lib/animation.h"
#include "overlays/lib/camera_context.h"
#include "main/sound.h"
#include "overlays/1067-00/field_frame.h"
#include "overlays/1067-00/animated_actor.h"
#include "overlays/1067-00/player_actor.h"
#include "overlays/1067-00/window_base.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/lib/panel.h"
#include "overlays/1067-00/menu_runtime.h"
#include "overlays/1067-00/menu_manager.h"
#include "overlays/1067-00/menu_windows.h"
#include "overlays/lib/color_fade.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/cequip/cequip.h"
#include "overlays/cstatus/text.h"
#include "overlays/cskill/text.h"
#include "overlays/citem/citem.h"
#include "overlays/cconfig/config_controller.h"
#include "overlays/cmc/cmc.h"
#include "overlays/ctactics/ctactics.h"
#include "overlays/cshop/cshop.h"
#include "overlays/citemcreation/item_creation_state.h"
#include "overlays/1067-00/input_state.h"
#include "overlays/1067-00/text_marker.h"
#include "overlays/lib/indicators.h"
#include "overlays/lib/marker.h"
#include "overlays/lib/moving_widget.h"
#include "overlays/lib/text_widget.h"
#include "overlays/1067-00/path_motion.h"
#include "overlays/lib/vector.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/lib/model_entries.h"
#include "overlays/1067-00/event_actor.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/1067-00/height_map_object.h"
#include "overlays/1067-00/field_message_windows.h"
#include "overlays/lib/draw_widget.h"
#include "overlays/1067-00/field_random.h"
#include "overlays/lib/render_buffer.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/lib/string_label.h"
#include "overlays/lib/render_channels.h"
#include "overlays/lib/transitions.h"
#include "overlays/lib/clip_region.h"
#include "overlays/lib/tooltip_frame.h"
#include "gs.h"
#include "overlays/1067-00/status_damage.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/1067-00/script_sound_commands.h"
#include "main/entry_table.h"
#include "main/system.h"
#include "overlays/lib/character_record.h"
#include "overlays/lib/game_state.h"
#include "overlays/lib/resource_widget_inlines.h"
#include "overlays/1067-00/resource_buffer_loader.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/1067-00/shutdown_sequence.h"
#include "overlays/lib/depth_of_field.h"
#include "main/sound_set.h"
#include "main/utility.h"
#include "overlays/1067-00/row_containers.h"
#include "overlays/lib/widget_aggregate.h"
#include "overlays/1067-00/field_packet.h"
#include "overlays/lib/list_indicator_inlines.h"
#include "overlays/1067-00/music_loader.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/1067-00/resource_loader_list.h"
#include "overlays/1067-00/field_sounds.h"
#include "sdk/main/libkernl_00121940.h"

static const float PANEL_RESUME_DELAY = 10.0f;

/**
 * @brief Return resident state entry 4.
 * @return Entry 4.
 */
static inline FieldRuntimeValues* resident_entry4()
{
    return reinterpret_cast<FieldRuntimeValues*>(resident_find_entry(resident_get_entry_table(resident_get_system()), 4));
}

void func_001FDB60(void);

void func_001FD9E0(void* object);

void func_4D7EB0(void* object);

/** Partial callback interface with a method at offset 0x10. */
class FieldCallbackDispatch10Local
{
public:
    virtual void slot08();

    virtual void slot0c();

    virtual void callback();
};

/** Dropped item that hops, spins and fades out, with vtable D_15B090 in main data. */
class FieldItemDrop : public FieldObject
{
public:
    FieldItemDrop();

    /** @brief Destroy the object. */
    virtual ~FieldItemDrop();

    /** @brief Fade, spin and drop the object, releasing it once it has faded out. */
    virtual void update();

    /**
     * @brief Run the base release handler, detach the object, then release it.
     * @param value Release mode; the release ring passes zero.
     */
    virtual void unload(s32 value);

    /** @brief Push the object's transform. */
    virtual void apply_motion();

    float life;
    float spin_angle;
    float fall_speed;
    float bounce_speed;
    float ground_y;
    u8 spins_forward : 1;
    u8 ground_recorded : 1;
    u8 unkb4_2_7 : 6;
    u8 unkb5[0xB];
};

FieldItemDrop::~FieldItemDrop()
{
}

void func_002E9AF0(void* object)
{
    func_001FD9E0(object);
    func_4D7EB0(object);
    ((FieldCallbackDispatch10Local*)object)->callback();
}

void func_002E9B30(void)
{
    func_001FDB60();
}

void FieldItemDrop::update()
{
    if (!ground_recorded)
    {
        ground_y = position.y;
        ground_recorded = 1;
    }

    life -= g_frame_ticks;

    if (life <= 0.0f)
    {
        float width = (life + 16.0f) / 16.0f;
        scale.z = width;
        scale.x = width;

        if (width <= 0.0f)
        {
            lib_object_detach_owner(this);
            release();
            return;
        }

        scale_changed = 1;
    }

    float dt = g_frame_ticks;
    float speed = spins_forward ? 0.05f : -0.05f;
    spin_angle += speed * dt;
    LibVector4 direction;
    LibVector4 angles;
    LibVector4 target_rotation;
    direction.x = -lib_sine_degree9(spin_angle);
    direction.y = 0.0f;
    direction.z = lib_cosine_degree9(spin_angle);
    angles.x = 0.0f;
    angles.y = 0.0f;
    angles.z = 0.0f;
    angles.w = 1.0f;
    lib_direction_angles_xz(&angles, &direction, 0.0f);
    lib_quaternion_from_euler(reinterpret_cast<FieldVec4B*>(&target_rotation), &angles.x);
    lib_quaternion_slerp_async(reinterpret_cast<FieldVec4B*>(&rotation), reinterpret_cast<FieldVec4B*>(&rotation),
                               reinterpret_cast<FieldVec4B*>(&target_rotation), 1.0f);
    position.y += fall_speed * g_frame_ticks;
    fall_speed += 0.5f * g_frame_ticks;

    if (!(position.y <= ground_y))
    {
        position.y = ground_y;
        bounce_speed = fall_speed = 0.5f * bounce_speed;
    }

    FieldObject::update();
}

FieldItemDrop::FieldItemDrop()
{
    type_flags |= FIELD_TYPE_ITEM_DROP;
    object_id = 0x7FFFFFFF;
    life = 285.0f;
    spin_angle = 0.0f;
    fall_speed = -10.0f;
    bounce_speed = -10.0f;
    spins_forward = field_random() & 1;
    ground_recorded = 0;
    resource_key = 0xF900;
    load_resource(0xF900);

    for (LibModel* entry = static_cast<LibModel*>(lib_find_renderable_entry(static_cast<LibEntryManager*>(scene), 0)); entry != 0;
         entry = static_cast<LibModel*>(lib_find_next_renderable_entry(static_cast<LibEntryManager*>(scene), entry)))
    {
        if (entry->type_id == 0x100)
        {
            entry->draw_flags |= LIB_DRAW_BUCKET_7;
        }
    }
}

void func_002E9E80(FieldWordState20* object)
{
    object->unk20 = 0;
}

/**
 * @brief Pick a random reward from a 0xFFFF-terminated list of flag and message pairs.
 * @param pairs First pair; left at the terminator.
 * @param flag Receives the reward's game flag.
 * @param message Receives the reward's text key.
 * @return Always one.
 */
static inline s32 pick_pair(u16*& pairs, u32* flag, s32* message)
{
    u16* start = pairs;
    s32 count = 0;

    while (*pairs != 0xFFFF)
    {
        pairs += 2;
        count++;
    }

    u16* pair = start + (field_random() % count) * 2;
    *flag = pair[0];
    *message = pair[1];
    return 1;
}

s32 FieldItemPanel::pick_reward(u32* flag, s32* message, s32 level)
{
    u16* entry = table;

    if (entry == 0)
    {
        return 0;
    }

    if (*entry != 0xFFFF)
    {
        do
        {
            if (level < *entry)
            {
                entry++;
                return pick_pair(entry, flag, message);
            }

            u16* group = entry;

            while (*entry != 0xFFFF)
            {
                entry++;
            }

            entry++;

            if (*entry == 0xFFFF)
            {
                group++;
                return pick_pair(group, flag, message);
            }
        } while (*entry != 0xFFFF);
    }

    return 0;
}

void FieldItemPanel::load_level_table()
{
    table = static_cast<u16*>(g_field_context_ref->context->archives->find_entry_data('ITEM', 0, 0));
}

void func_002EA0E0(FieldFlagOwner4C* object)
{
    if (object->unk4c != 0)
    {
        object->unk4c->unk4d_4 = 1;
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/item_panel", func_002EA110);

/**
 * @brief Destroy the panel's model and draw buffer and delay its next update.
 * @param object Panel.
 */
static inline void release_retained(FieldItemPanel* object)
{
    if (object->model != 0)
    {
        object->model->destroy();
        object->model = 0;
    }

    if (!object->buffer_attached)
    {
        delete object->draw_buffer;
        object->draw_buffer = 0;
    }

    object->draw_buffer = 0;
    object->buffer_attached = 0;
    object->resume_delay = PANEL_RESUME_DELAY;
}

void FieldItemPanel::release_retained_objects()
{
    release_retained(this);
}

void FieldItemPanel::on_map_load(s32 flag)
{
    if (flag != 0 && !unk55_0)
    {
        resident_entry4()->fixed.chain_timer = 0.0f;
    }

    unk55_0 = flag;
    previous_map_index = map_index;
    map_index = g_field_context_ref->context->loader->map_index;
    resume_delay = PANEL_RESUME_DELAY;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/item_panel", func_002EA320);

void FieldItemPanel::step_timer()
{
    float* timer = &resident_entry4()->fixed.chain_timer;

    if (*timer > 1.0f)
    {
        *timer -= 3.0f;

        if (*timer < 1.0f)
        {
            *timer = 1.0f;
        }
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/item_panel", func_002EA480);

static const float PANEL_HIDDEN_X = -140.0f;

enum FieldDropChainFlag
{
    DROP_CHAIN_ACTIVE = 0x1
};

/**
 * @brief End the drop chain, forget the recent maps and hide the panel.
 * @param object Panel.
 */
static inline void reset_entry_timer(FieldItemPanel* object)
{
    FieldRuntimeValues* entry = resident_entry4();
    entry->fixed.chain_timer = 0.0f;
    entry->fixed.drop_count = 0;
    s32 flags = entry->flags[9];
    flags &= ~DROP_CHAIN_ACTIVE;
    entry->flags[9] = flags;
    object->slide_x = PANEL_HIDDEN_X;
    memset(entry->fixed.recent_maps, 0, sizeof(entry->fixed.recent_maps));
}

void FieldItemPanel::reset_timer()
{
    reset_entry_timer(this);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/item_panel", func_002EB7D0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/item_panel", func_002EB8C0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/item_panel", func_002EBA20);
