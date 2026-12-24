#include "include_asm.h"
#include "overlays/1070-00/text_001F2BB0.h"
#include "overlays/1070-00/text_00284BF0.h"
#include "overlays/lib/render_channels.h"
#include "main/resident_data.h"
#include "overlays/1067-00/camera_motion.h"
#include "overlays/lib/heap_probe.h"
#include "vu0.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/1067-00/script_object.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/look_at_transform.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/lib/save_data.h"
#include "angle.h"
#include "overlays/1067-00/field_settings.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/1067-00/menu_windows.h"
#include "types.h"
#include "overlays/1067-00/menu_manager.h"
#include "overlays/1067-00/menu_runtime.h"
#include "overlays/1067-00/named_actor.h"
#include "overlays/1067-00/field_save.h"
#include "overlays/1067-00/field_duration.h"
#include "overlays/lib/panel.h"
#include "overlays/lib/string_label.h"
#include "overlays/1067-00/grid_marker.h"
#include "main/system.h"
#include "main/object.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/lib/text_widget.h"
#include "overlays/1067-00/text_marker.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/lib/draw_widget.h"
#include "overlays/lib/label_widgets.h"
#include "overlays/lib/resource_widget_inlines.h"
#include "overlays/lib/list_indicator_inlines.h"
#include "overlays/lib/message_window_inlines.h"
#include "overlays/lib/movement_widget_inlines.h"
#include "main/sound.h"
#include "overlays/lib/character_record.h"
#include "overlays/lib/experience_table.h"
#include "overlays/1067-00/hp_mp_gauge.h"
#include "overlays/lib/item_allocation.h"
#include "overlays/1067-00/selection_widgets.h"
#include "overlays/lib/character.h"
#include "overlays/lib/marker.h"
#include "overlays/1067-00/field_object.h"
#include "overlays/lib/vector.h"
#include "overlays/lib/model.h"
#include "overlays/lib/scene_objects.h"
#include "overlays/1067-00/scene_particles.h"
#include "overlays/1067-00/delayed_link_list.h"
#include "overlays/1067-00/height_map_object.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/renderer.h"
#include "overlays/lib/scene.h"
#include "overlays/lib/light_list.h"
#include "main/decode.h"
#include "main/heap.h"
#include "sdk/main/libkernl_00121940.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/1067-00/camera_commands.h"
#include "overlays/1067-00/field_frame.h"
#include "overlays/1067-00/event_actor.h"
#include "overlays/1067-00/resource_channel.h"
#include "overlays/lib/message_window.h"
#include "overlays/1067-00/field_message_windows.h"
#include "overlays/lib/animation.h"
#include "overlays/lib/quaternion_inlines.h"
#include "main/entry_table.h"
#include "main/utility.h"
#include "overlays/1067-00/grid_effect.h"
#include "overlays/1067-00/player_actor.h"
#include "overlays/1067-00/object_lists.h"
#include "overlays/1067-00/battle_resource_preloader.h"
#include "overlays/1067-00/enemy_actor.h"
#include "overlays/1067-00/resource_loader_list.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/1067-00/shape_channel.h"
#include "overlays/1067-00/field_delta.h"
#include "clamp.h"
#include "sdk/main/libc_guess_00137290.h"
#include "overlays/lib/tracks.h"
#include "overlays/lib/quaternion_track.h"
#include "overlays/1067-00/particle_effects.h"
#include "overlays/1070-00/debug_build.h"

extern const char D_334510[];

extern const char D_334530[];

/**
 * @brief Return the field camera.
 * @return The field context's camera.
 */
static inline FieldCamera* field_camera()
{
    return g_field_context_ref->context->camera;
}

extern void* D_001B6620;

extern FieldContextRef* D_001B64B0;

void func_121E80(void* owner, void* object);

void func_001FEC40(FieldFloatTransitions70* object, float target, float duration);

/** Partial receiver containing the two float inputs at offsets 0x1C and 0x20. */
struct FieldFloatPair1C
{
    u8 unk00[0x1C];
    float first;
    float second;
};

/** @brief Destroy the command and detach its inherited node. */
FieldZoomCurveCommand::~FieldZoomCurveCommand()
{
}

void func_001FAC00(void* object)
{
    func_4D7EB0(object);
    func_121E80(D_001B6620, object);
}

/**
 * @brief Rebuild the camera's zoom curve from the borrowed points, framed by (0, 0) and (1, 1), and start easing the
 * zoom along it.
 * @return Always one.
 */
s32 FieldZoomCurveCommand::execute()
{
    FieldCamera* camera = field_camera();
    s32 count = point_count + 2;
    FieldEasedValue* curve = camera->motion.zoom_curve;
    FieldTimingPoint* point;
    s32 i;
    FieldCameraMotion* zoom_motion = &camera->motion;
    curve->FieldComponentCurve::count = 0;
    delete[] curve->FieldComponentCurve::points;
    curve->FieldComponentCurve::points = 0;
    curve->FieldComponentCurve::points = new (37, D_334530) FieldVec4B[count];

    if (!curve->FieldComponentCurve::points)
    {
        func_115C20(40, D_334510, 0xA11E, 0, 0, 0, 0);
    }

    (&curve->curve())->add_point(0.0f, 0.0f);
    point = points;

    for (i = 0; i < point_count; i++)
    {
        (&curve->curve())->add_point(point->position, point->value);
        point++;
    }

    (&curve->curve())->add_point(1.0f, 1.0f);
    (&curve->curve())->build_spline();
    curve->start(zoom_motion->zoom, zoom, duration);
    return 1;
}

FieldVector1FAD90::FieldVector1FAD90()
{
}

/**
 * @brief Initialize the shared float transition from the receiver's pair.
 * @param object Receiver containing the target and duration floats.
 * @return One after initializing the transition.
 */
s32 func_001FADA0(const FieldFloatPair1C* object)
{
    func_001FE6D0(
        (FieldFloatTransitions70*)((u8*)D_001B64B0->context->unk14 + 0x30),
        object->first,
        object->second);
    return 1;
}

/**
 * @brief Initialize a shared float transition from the receiver's reversed pair.
 * @param object Receiver containing duration and target floats.
 * @return One after initializing the transition.
 */
s32 func_001FADE0(const FieldFloatPair1C* object)
{
    func_001FEBE0(
        (FieldFloatTransitions70*)((u8*)D_001B64B0->context->unk14 + 0x30),
        object->second,
        object->first);
    return 1;
}

/**
 * @brief Ease the camera offset to a new length at its current elevation angle: the ground distance and the height
 * get the length's cosine and sine parts. Puts the camera back in its default mode.
 * @return Always one.
 */
s32 FieldSetOffsetLengthCommand::execute()
{
    FieldCamera* camera = g_field_context_ref->context->camera;
    FieldCameraMotion* motion = &camera->motion;
    float angle = atan2f(motion->offset.y, motion->offset.z);
    float distance = length * lib_cosine(angle);
    float height = length * lib_sine_degree9(angle);
    motion->set_distance_target(distance, duration);
    static_cast<FieldTransformMotion*>(motion)->set_height_target(height, duration);
    camera->mode = 0;
    return 1;
}

/**
 * @brief Wait until the list's motion has finished moving.
 * @return Zero while it is busy (checking again next frame), otherwise one.
 */
s32 FieldWaitMotionCommand::execute()
{
    if (static_cast<FieldMotionCommandList*>(owner)->motion->is_busy())
    {
        static_cast<FieldMotionCommandList*>(owner)->delay = 1.0f;
        return 0;
    }

    return 1;
}

/**
 * @brief Ease the camera's ground distance to the target and put the camera back in its default mode.
 * @return Always one.
 */
s32 FieldSetDistanceCommand::execute()
{
    FieldCamera* camera = field_camera();
    camera->motion.set_distance_target(distance, duration);
    camera->mode = 0;
    return 1;
}

/**
 * @brief Ease the list motion's height to the target and put the camera back in its default mode.
 * @return Always one.
 */
s32 FieldSetHeightCommand::execute()
{
    static_cast<FieldMotionCommandList*>(owner)->motion->set_height_target(height, duration);
    field_camera()->mode = 0;
    return 1;
}

void func_001FAFC0(void* object)
{
}

/**
 * @brief Initialize the shared float transition through the alternate helper.
 * @param object Receiver containing duration and target floats.
 * @return One after initializing the transition.
 */
s32 func_001FAFD0(const FieldFloatPair1C* object)
{
    func_001FEC40(
        (FieldFloatTransitions70*)((u8*)D_001B64B0->context->unk14 + 0x30),
        object->second,
        object->first);
    return 1;
}

/**
 * @brief Turn the camera's yaw by the angle and put the camera back in its default mode.
 * @return Always one.
 */
s32 FieldTurnYawCommand::execute()
{
    FieldCamera* camera = field_camera();
    turn_yaw(&camera->motion, angle, duration);
    camera->mode = 0;
    return 1;
}

/**
 * @brief Wait for an event, then hold the list for the stored number of frames.
 * @return One once an event runs, otherwise zero.
 */
s32 FieldEventDelayCommand::execute()
{
    if (!g_field_context_ref->context->script->event_active)
    {
        return 0;
    }

    static_cast<FieldMotionCommandList*>(owner)->delay = (float)delay_frames;
    return 1;
}

/**
 * @brief Wait for an event, then start the list motion along its track.
 * @return One once an event runs, otherwise zero.
 */
s32 FieldStartMotionTrackCommand::execute()
{
    if (!g_field_context_ref->context->script->event_active)
    {
        return 0;
    }

    static_cast<FieldMotionCommandList*>(owner)->motion->start_interpolation();
    return 1;
}

/**
 * @brief Append a keyed node holding three vectors to the track, taking the vectors by reference.
 * @param track Track to append to.
 * @param first First vector.
 * @param second Second vector.
 * @param third Third vector.
 * @param key Node key.
 */
static inline void append_track_key(FieldMotionTrack* track, const FieldVec4A& first, const FieldVec4A& second,
                                    const FieldVec4A& third, float key)
{
    track->append(&first, &second, &third, key);
}

/**
 * Script record of one camera track key: its whole-number key and the three points FieldSetMotionTrackCommand appends
 * under it.
 */
struct FieldCameraTrackKeyRecord
{
    u32 key;
    float first[3];
    float second[3];
    float third[3];
};

/**
 * @brief Rebuild the owner's track from the retained records, then apply the second buffer.
 * @return One when complete, zero while the field holds its messages back or the owner has no track.
 */
s32 FieldSetMotionTrackCommand::execute()
{
    FieldCameraTrackKeyRecord* record;
    s32 i;

    if (!g_field_context_ref->context->script->event_active)
    {
        return 0;
    }

    field_camera()->mode = 1;
    FieldCameraMotionTrack* track = static_cast<FieldMotionCommandList*>(owner)->motion->track;
    track->clear();

    if (track)
    {
        record = static_cast<FieldCameraTrackKeyRecord*>(records);

        for (i = 0; i < record_count; i++)
        {
            float key = record->key;
            FieldVec4A first;
            first = FieldVec4A(record->first[0], record->first[1], record->first[2], 1.0f);
            FieldVec4A second;
            second = FieldVec4A(record->second[0], record->second[1], record->second[2], 1.0f);
            FieldVec4A third;
            third = FieldVec4A(record->third[0], record->third[1], record->third[2], 1.0f);
            append_track_key(track, first, second, third, key);
            record++;
        }

        if (timing_pairs)
        {
            track->set_timing(timing_pairs, timing_pair_count, timing_first, timing_second);
        }

        return 1;
    }

    static_cast<FieldMotionCommandList*>(owner)->delay = 1.0f;
    return 0;
}

/**
 * @brief Apply the retained motion vector when resident state is ready.
 * @return Always one.
 */
s32 FieldSetTargetPositionCommand::execute()
{
    if (!g_field_context_ref->context->script->event_active)
    {
        return 1;
    }

    FieldCamera* camera = field_camera();
    camera->mode = 1;
    FieldTransformMotion* motion = static_cast<FieldMotionCommandList*>(owner)->motion;
    motion->target_position = position;

    if (motion->kind == 1)
    {
        motion->motion_flags &= ~CAMERA_FOLLOWING_TARGET;
    }

    if (!(options & 1))
    {
        motion->current_position = position;
        resident_sound_set_listener(g_sound, camera->active_camera, 75.0f, 1000.0f);
        camera->view_dirty = 1;
    }

    return 1;
}

/** @brief Destroy the command node. */
FieldSetNearFogCommand::~FieldSetNearFogCommand()
{
}

/** @brief Destroy the command node. */
FieldSetZoomCommand::~FieldSetZoomCommand()
{
}

/** @brief Destroy the command node. */
FieldSetOffsetLengthCommand::~FieldSetOffsetLengthCommand()
{
}

/** @brief Destroy the command node. */
FieldWaitMotionCommand::~FieldWaitMotionCommand()
{
}

/** @brief Destroy the command node. */
FieldSetDistanceCommand::~FieldSetDistanceCommand()
{
}

/** @brief Destroy the command node. */
FieldSetHeightCommand::~FieldSetHeightCommand()
{
}

/** @brief Destroy the command node. */
FieldSetRollCommand::~FieldSetRollCommand()
{
}

/** @brief Destroy the command and detach its inherited node. */
FieldTurnYawCommand::~FieldTurnYawCommand()
{
}

/** @brief Destroy the timer command and its inherited node. */
FieldEventDelayCommand::~FieldEventDelayCommand()
{
}

/** @brief Destroy the command and its inherited node. */
FieldStartMotionTrackCommand::~FieldStartMotionTrackCommand()
{
}

/** @brief Destroy the keys command and its inherited node. */
FieldSetMotionTrackCommand::~FieldSetMotionTrackCommand()
{
}

/** @brief Destroy the vector command and its inherited node. */
FieldSetTargetPositionCommand::~FieldSetTargetPositionCommand()
{
}
