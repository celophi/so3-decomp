#include "include_asm.h"
#include "overlays/1070-00/text_002C55D0.h"
#include "overlays/1070-00/text_002D55D0.h"
#include "overlays/1070-00/text_001E2B40.h"
#include "overlays/1070-00/text_00244310.h"
#include "overlays/lib/vector.h"
#include "overlays/1067-00/triangle_overlap_vu0.h"
#include "sdk/main/libc_guess_00137290.h"
#include "overlays/1067-00/rigid_body.h"
#include "overlays/1067-00/shutdown_sequence.h"
#include "overlays/1067-00/field_context.h"
#include "main/resident_data.h"
#include "main/object.h"
#include "overlays/lib/model_entries.h"
#include "overlays/1067-00/point_velocity_vu0.h"
#include "overlays/1067-00/menu_runtime.h"
#include "overlays/1067-00/script_sound_commands.h"
#include "overlays/1067-00/corner_boxes.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/1067-00/field_transition.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/lib/counted_list.h"
#include "vu0.h"
#include "overlays/lib/transform.h"
#include "overlays/1067-00/field_random.h"
#include "overlays/1067-00/plane_intersect_vu0.h"
#include "overlays/1067-00/project_triangle_vu0.h"
#include "overlays/lib/model.h"
#include "overlays/lib/scene.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/lib/vector_inlines.h"
#include "sdk/main/libc_0013C6D0.h"
#include "overlays/1067-00/triangle_plane_vu0.h"
#include "ee.h"
#include "overlays/1067-00/ray_sphere_vu0.h"
#include "overlays/1067-00/segment_closest_vu0.h"
#include "overlays/lib/quaternion.h"
#include "overlays/1067-00/tangent_vu0.h"
#include "overlays/1067-00/field_delta.h"
#include "overlays/1067-00/segment_clamp_vu0.h"
#include "overlays/lib/matrix_vu0.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/lib/shape.h"
#include "overlays/lib/shape_vu0.h"
#include "overlays/lib/transform_inlines.h"
#include "overlays/1067-00/rigid_step_vu0.h"
#include "overlays/1067-00/segment_midpoint_vu0.h"
#include "overlays/1067-00/contact_impulse_vu0.h"
#include "overlays/1067-00/rigid_integrate_vu0.h"
#include "overlays/lib/quaternion_vu0.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/1067-00/named_actor.h"
#include "overlays/1067-00/height_map_object.h"
#include "overlays/1067-00/item_panel.h"
#include "sdk/main/libc_0013CA60.h"
#include "overlays/lib/light_random.h"
#include "main/entry_table.h"
#include "sdk/main/libc_guess_0013CD50.h"
#include "overlays/lib/animation.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/1067-00/field_sounds_inlines.h"
#include "overlays/1067-00/script_field_commands.h"
#include "overlays/1067-00/particle_effects.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/1067-00/menu_camera.h"
#include "overlays/1067-00/status_camera.h"
#include "overlays/1067-00/transform_list.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/lib/battle_setup.h"
#include "overlays/lib/game_state.h"
#include "overlays/lib/lib.h"
#include "overlays/lib/save_data.h"
#include "overlays/1067-00/field_loader_storage.h"
#include "clamp.h"
#include "sdk/main/libc_guess_0013C948.h"
#include "main/packet.h"
#include "main/dma_queue.h"
#include "main/sound_set.h"
#include "overlays/1067-00/player_actor.h"
#include "overlays/1067-00/battle_resource_preloader.h"
#include "overlays/1067-00/curve_tracks.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/lib/tracks.h"
#include "overlays/lib/quaternion_track.h"
#include "overlays/1067-00/window_base.h"
#include "overlays/1067-00/screen_transitions.h"
#include "overlays/lib/camera.h"
#include "overlays/lib/quaternion_inlines.h"
#include "overlays/lib/light_list.h"
#include "overlays/1067-00/field_light.h"
#include "overlays/lib/transitions.h"
#include "overlays/lib/color_fade.h"
#include "overlays/1067-00/field_frame.h"
#include "overlays/lib/item_allocation.h"
#include "overlays/1067-00/menu_manager.h"
#include "overlays/lib/render_buffer.h"
#include "overlays/lib/shadow_caster.h"
#include "sdk/main/libgraph_0012EAC8.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/1067-00/paired_actors.h"
#include "overlays/1067-00/enemy_actor.h"
#include "overlays/1067-00/glow_effects.h"
#include "main/utility.h"
#include "overlays/1067-00/field_class_154E20_inlines.h"
#include "overlays/1067-00/named_actor_inlines.h"
#include "overlays/lib/grid_frame_vu0.h"
#include "overlays/1067-00/fountain_effect.h"
#include "overlays/lib/camera_context.h"
#include "overlays/1067-00/hit_effects.h"
#include "overlays/1067-00/grid_effect.h"
#include "overlays/1067-00/script_message_window.h"
#include "overlays/1067-00/script_party_commands.h"
#include "overlays/lib/renderer.h"
#include "overlays/1067-00/field_message_windows.h"
#include "overlays/1067-00/list_window.h"
#include "overlays/1067-00/vector_curve.h"

/** 32-byte keyframe of FieldSlerpQuaternionTrackBase: a key and a value at offset 0x10. */
struct FieldSlerpQuaternionKey
{
    /** @brief Leave the keyframe uninitialized. */
    FieldSlerpQuaternionKey();

    float key;
    FieldVec4B value;
};


extern void* D_001B6620;

void func_121E80(void* owner, void* object);

void func_002CFA20(void* object);

void func_002CE8E0(void* object);

void func_4815A0(void);

void func_481620(void);

extern void* D_001B66A0;

extern void* D_001B6694;

void func_002D7D00(void* object);

void func_002D7EA0(void* context, void* object);

void func_002D70E0(void* object);

void func_002D7E50(void* context, void* object);

void func_137F40(void* object, s32 start, s32 size);

extern void* g_quaternion_curve_track_pool;

void func_4F4840(void* object);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_context", func_002CD9E0);

s32 func_002CDA70(void* object)
{
    return 9;
}

/** @brief Run the next shutdown stage; after the last one, ask the field to exit and release the sequence. */
void FieldShutdownSequence::update()
{
    field_run_shutdown_stage(g_field_context_ref->context, stage);
    stage++;

    if (stage >= 4)
    {
        g_field_context_ref->context->state_flags.exit_requested = 1;
        g_program_running = 0;
        lib_object_detach_owner(this);
        release();
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_context", func_002CDB10);

bool ResidentContext::is_disc_notice_shown()
{
    FieldDiscNotice* notice = disc_notice;

    if (notice == 0)
    {
        return false;
    }

    return notice->read_notice_shown || notice->flag_notice_shown;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_context", func_002CDBA0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_context", rebuild_field_display__FP15ResidentContextiUi);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_context", func_002CE4F0);

/**
 * @brief Initialize the receiver, then pass it to the shared owner.
 * @param object Receiver to initialize and process.
 */
void func_002CE640(void* object)
{
    func_4D7EB0(object);
    func_121E80(D_001B6620, object);
}

/**
 * @brief Release the current update callback and retain its replacement.
 * @param context Field context owning the callback.
 * @param callback Replacement callback, or null.
 */
void field_set_update_callback(ResidentContext* context, FieldMapChange* callback)
{
    if (context->update_callback != 0)
    {
        context->update_callback->release_map_change();
        context->update_callback = 0;
    }

    context->update_callback = callback;
}

/**
 * @brief Recalculate the scaled field increments and the runtime update rate.
 * @param context Field context retaining the step and its multiplier.
 * @param step New unscaled increment; ordered values at or below zero retain the current one.
 */
static inline void field_apply_time_step(ResidentContext* context, float step)
{
    if (!(step <= 0.0f))
    {
        context->time_step = step;
    }

    float scaled_step = context->time_step * context->time_scale;
    g_frame_ticks = scaled_step;
    g_frame_seconds = scaled_step / 60.0f;

    if (g_field_runtime != 0)
    {
        g_field_runtime->rate = scaled_step;
    }
}

/**
 * @brief Recalculate the scaled field increments and the runtime update rate.
 * @param context Field context retaining the step and its multiplier.
 * @param step New unscaled increment; ordered values at or below zero retain the current one.
 */
void field_update_time_step(ResidentContext* context, float step)
{
    field_apply_time_step(context, step);
}

/**
 * @brief Adjust the update interval after an overrun and retain it briefly.
 * @param context Field context and timing state.
 * @param overrun Positive overrun measure; nonpositive values advance or release the hold.
 */
void field_adjust_time_step(ResidentContext* context, s32 overrun)
{
    if (overrun > 0)
    {
        FieldObject* object = 0;

        if (context->loader != 0)
        {
            object = context->loader->current_object;
        }

        if (!g_field_context_ref->context->is_suspended && object != 0 && object->is_active())
        {
            if (context->loader != 0 && context->loader->map_ready)
            {
                context->state_flags.time_step_hold_active = true;
                context->time_step_hold = 5.0f;
                s32 level = overrun + 1;

                if (level > 3)
                {
                    level = 3;
                }

                context->time_step_level = level;
                field_apply_time_step(context, (float)level);
            }
        }
    }
    else if (context->state_flags.time_step_hold_active)
    {
        context->time_step_hold -= 1.0f;

        if (context->time_step_hold <= 0.0f)
        {
            context->state_flags.time_step_hold_active = 0;
            context->time_step_hold = 0.0f;
        }
    }
    else
    {
        context->time_step_level = 1;
        context->unkA0 = 5.0f;
        field_apply_time_step(context, 1.0f);
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_context", func_002CE8E0);

void func_002CEEB0(void* object)
{
    func_002CFA20(object);
    func_002CE8E0(object);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_context", field_run_shutdown_stage__FP15ResidentContexti);

/** @brief Release the listed objects and destroy the inherited list. */
FieldOccluderList::~FieldOccluderList()
{
    release_nodes();
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_context", func_002CFA20);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_context", func_002D1AB0);

void field_clear_flags_5000(void* object)
{
    func_137F40((u8*)object + 0x184, 0, 4);
}

/** @brief Disable display blending and restore the default alpha. */
FieldDisplayBlendNode::~FieldDisplayBlendNode()
{
    LibDisplay* state = g_display;
    state->blend_enabled = 0;
    state->blend_alpha = 0.5f;
}

s32 func_002D1C40(void* object)
{
    return 14;
}

void func_002D1C50(void)
{
    func_4F4840(g_quaternion_curve_track_pool);
}

void func_002D1C70(FieldRecordQueue* object, u32 value, u8 kind, u8 flag)
{
    if (object->unk31 < object->unk24)
    {
        FieldRecord1C* record = &object->unk1c[object->unk31];
        record->unk0c = -1;
        record->unk04 = 0;
        record->unk10 = 0;
        record->unk16_0 = 0;
        record->unk16_1 = 1;
        record->unk08_0 = 0;
        record->unk16_2 = 0;
        record->unk14 = 0;
        record->unk15 = 0;
        record = &object->unk1c[object->unk31];
        record->unk04 = value;
        record->unk08_0 = 1;
        object->unk1c[object->unk31].unk16_1 = flag;
        object->unk1c[object->unk31].unk16_0 = 1;
        object->unk1c[object->unk31].unk14 = object->unk31;
        object->unk1c[object->unk31].unk15 = kind;
        object->unk31++;
    }
}

s32 func_002D1DE0(const FieldBitCountState* object)
{
    s32 limit = object->unk00;
    s32 count = 0;

    for (s32 index = 0; index < limit; index++)
    {
        if ((object->unk14[(u32)index >> 6] >> ((u32)index & 0x3F)) & 1)
        {
            count++;
        }
    }

    return count;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_context", func_002D1E40);

FieldPooledFloatTrack::~FieldPooledFloatTrack()
{
}

/** @brief Construct the track. */
FieldPooledFloatTrack::FieldPooledFloatTrack()
{
}

/**
 * @brief Release every track in the pool and its storage.
 * @param pool Pool to clear.
 */
void field_float_track_pool_clear(LibTrackPool<FieldPooledFloatTrack>* pool)
{
    pool->release();
}

s32 func_002D2490(const FieldBitCountState* object)
{
    s32 limit = object->unk00;
    s32 count = 0;

    for (s32 index = 0; index < limit; index++)
    {
        if ((object->unk14[(u32)index >> 6] >> ((u32)index & 0x3F)) & 1)
        {
            count++;
        }
    }

    return count;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_context", func_002D24F0);

FieldPooledVectorTrack::~FieldPooledVectorTrack()
{
}

/** @brief Construct the track. */
FieldPooledVectorTrack::FieldPooledVectorTrack()
{
}

/**
 * @brief Release every track in the pool and its storage.
 * @param pool Pool to clear.
 */
void field_vector_track_pool_clear(LibTrackPool<FieldPooledVectorTrack>* pool)
{
    pool->release();
}

s32 func_002D2B50(const FieldBitCountState* object)
{
    s32 limit = object->unk00;
    s32 count = 0;

    for (s32 index = 0; index < limit; index++)
    {
        if ((object->unk14[(u32)index >> 6] >> ((u32)index & 0x3F)) & 1)
        {
            count++;
        }
    }

    return count;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_context", func_002D2BB0);

FieldPooledSlerpQuaternionTrack::~FieldPooledSlerpQuaternionTrack()
{
}

/** @brief Construct the track. */
FieldPooledSlerpQuaternionTrack::FieldPooledSlerpQuaternionTrack()
{
}

/**
 * @brief Release every track in the pool and its storage.
 * @param pool Pool to clear.
 */
void field_slerp_quaternion_track_pool_clear(LibTrackPool<FieldPooledSlerpQuaternionTrack>* pool)
{
    pool->release();
}

s32 func_002D3180(const FieldBitCountState* object)
{
    s32 limit = object->unk00;
    s32 count = 0;

    for (s32 index = 0; index < limit; index++)
    {
        if ((object->unk14[(u32)index >> 6] >> ((u32)index & 0x3F)) & 1)
        {
            count++;
        }
    }

    return count;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_context", func_002D31E0);

/** @brief Construct the keyframe object. */
FieldPooledHermiteTrack::FieldPooledHermiteTrack()
{
}

/**
 * @brief Release every track in the pool and its storage.
 * @param pool Pool to clear.
 */
void field_hermite_track_pool_clear(LibTrackPool<FieldPooledHermiteTrack>* pool)
{
    s32 count = pool->count;
    s32 index;

    for (index = 0; index < count; index++)
    {
        pool->items[index].pooled = false;
    }

    delete[] pool->items;

    if (!pool->slots.borrowed)
    {
        delete[] pool->slots.bits;
        pool->slots.bits = 0;
    }

    pool->items = 0;
    pool->count = 0;
}

s32 func_002D36F0(const FieldBitCountState* object)
{
    s32 limit = object->unk00;
    s32 count = 0;

    for (s32 index = 0; index < limit; index++)
    {
        if ((object->unk14[(u32)index >> 6] >> ((u32)index & 0x3F)) & 1)
        {
            count++;
        }
    }

    return count;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_context", func_002D3750);

FieldPooledHermiteVectorTrack::~FieldPooledHermiteVectorTrack()
{
}

/** @brief Construct the track. */
FieldPooledHermiteVectorTrack::FieldPooledHermiteVectorTrack()
{
}

/**
 * @brief Release every track in the pool and its storage.
 * @param pool Pool to clear.
 */
void field_hermite_vector_track_pool_clear(LibTrackPool<FieldPooledHermiteVectorTrack>* pool)
{
    pool->release();
}

s32 func_002D3D30(const FieldBitCountState* object)
{
    s32 limit = object->unk00;
    s32 count = 0;

    for (s32 index = 0; index < limit; index++)
    {
        if ((object->unk14[(u32)index >> 6] >> ((u32)index & 0x3F)) & 1)
        {
            count++;
        }
    }

    return count;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_context", func_002D3D90);

FieldPooledFloatQuaternionTrack::~FieldPooledFloatQuaternionTrack()
{
}

extern u8 D_17BB30[];

extern u8 D_17ACD0[];

extern u8 D_179540[];

struct FieldPrimaryVTableState
{
    void* vtable;
};

void* func_002D40E0(void* object)
{
    FieldPrimaryVTableState* state = (FieldPrimaryVTableState*)object;
    func_002D8130(object);
    state->vtable = D_17BB30;
    return object;
}

/**
 * @brief Release every track in the pool and its storage.
 * @param pool Pool to clear.
 */
void field_float_quaternion_track_pool_clear(LibTrackPool<FieldPooledFloatQuaternionTrack>* pool)
{
    pool->release();
}

s32 func_002D42B0(const FieldBitCountState* object)
{
    s32 limit = object->unk00;
    s32 count = 0;

    for (s32 index = 0; index < limit; index++)
    {
        if ((object->unk14[(u32)index >> 6] >> ((u32)index & 0x3F)) & 1)
        {
            count++;
        }
    }

    return count;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_context", func_002D4310);

FieldPooledQuaternionCurveTrack::~FieldPooledQuaternionCurveTrack()
{
}

void* func_002D4670(void* object)
{
    FieldPrimaryVTableState* state = (FieldPrimaryVTableState*)object;
    func_002D8B70(object);
    state->vtable = D_17ACD0;
    return object;
}

/**
 * @brief Release every track in the pool and its storage.
 * @param pool Pool to clear.
 */
void field_quaternion_curve_track_pool_clear(LibTrackPool<FieldPooledQuaternionCurveTrack>* pool)
{
    pool->release();
}

s32 func_002D4850(const FieldBitCountState* object)
{
    s32 limit = object->unk00;
    s32 count = 0;

    for (s32 index = 0; index < limit; index++)
    {
        if ((object->unk14[(u32)index >> 6] >> ((u32)index & 0x3F)) & 1)
        {
            count++;
        }
    }

    return count;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_context", func_002D48B0);

FieldPooledPackedQuaternionTrack::~FieldPooledPackedQuaternionTrack()
{
}

void* func_002D4C20(void* object)
{
    FieldPrimaryVTableState* state = (FieldPrimaryVTableState*)object;
    func_002D7EF0(object);
    state->vtable = D_179540;
    return object;
}

/**
 * @brief Release every track in the pool and its storage.
 * @param pool Pool to clear.
 */
void field_packed_quaternion_track_pool_clear(LibTrackPool<FieldPooledPackedQuaternionTrack>* pool)
{
    pool->release();
}

void func_002D4E00(void)
{
    func_4815A0();
}

void FieldPooledHermiteVectorTrack::release_track()
{
    if (this != 0)
    {
        if (state.pooled)
        {
            return_to_pool();
        }
        else
        {
            delete this;
        }
    }
}

/**
 * @brief Clear the receiver state, then update it through the shared context.
 * @param object Receiver to update.
 */
void func_002D4E80(void* object)
{
    func_002D7D00(object);
    func_002D7EA0(D_001B66A0, object);
}

void func_002D4EB0(void)
{
    func_481620();
}

void FieldPooledVectorTrack::release_track()
{
    if (this != 0)
    {
        if (state.pooled)
        {
            return_to_pool();
        }
        else
        {
            delete this;
        }
    }
}

/**
 * @brief Reset receiver state, then update it through the shared context.
 * @param object Receiver to update.
 */
void func_002D4F30(void* object)
{
    func_002D70E0(object);
    func_002D7E50(D_001B6694, object);
}

struct ResetVector90_002C55D0 { u8 pad[0x90]; FieldVec4B value; };

void func_002D4F60(void* object)
{
    ((ResetVector90_002C55D0*)object)->value = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    func_002D6D10((FieldSequenceState20*)object);
}

/**
 * @brief Scale all four components of a vector.
 * @param scale Factor to multiply by.
 * @param vector Vector to scale.
 * @return The scaled vector.
 */
static inline FieldVec4B track_vector_scaled(float scale, const FieldVec4B& vector)
{
    FieldVec4B value(vector);
    return value *= scale;
}

/**
 * @brief Subtract the first three components of one vector from another.
 * @param left Vector to subtract from.
 * @param right Vector to subtract.
 * @return left minus right, keeping left's fourth component.
 */
static inline FieldVec4B track_vector_difference(const FieldVec4B& left, const FieldVec4B& right)
{
    FieldVec4B value(left);
    value.x -= right.x;
    value.y -= right.y;
    value.z -= right.z;
    return value;
}

/**
 * @brief Evaluate the track at a key and cache the value and its change per second.
 * @param key Evaluation key.
 * @return Evaluated vector.
 */
FieldVec4A FieldVectorTrack::evaluate(float key)
{
    s32 lower;
    s32 upper;
    float wrapped_key;
    u8 extrapolate;

    if (!keys || !state.key_count)
    {
        return FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    }

    if (state.search_index >= state.key_capacity)
    {
        state.search_index = 0;
    }

    if (state.key_count == 1 && (!(key < static_cast<FieldVectorKey*>(keys)[0].value.w) || state.before_mode != LIB_TRACK_END_USE_PRE_START_KEY))
    {
        return *reinterpret_cast<FieldVec4A*>(&static_cast<FieldVectorKey*>(keys)[0].value);
    }

    if (key < static_cast<FieldVectorKey*>(keys)[0].value.w && state.before_mode == LIB_TRACK_END_USE_PRE_START_KEY)
    {
        upper = 0;
        wrapped_key = key;
        lower = -1;
    }
    else
    {
        wrapped_key = fold_key(key);

        if (state.before_mode == LIB_TRACK_END_HOLD && state.cycle_count < 0)
        {
            return *reinterpret_cast<FieldVec4A*>(&static_cast<FieldVectorKey*>(keys)[0].value);
        }

        if (state.after_mode == LIB_TRACK_END_HOLD && state.cycle_count > 0)
        {
            return *reinterpret_cast<FieldVec4A*>(&static_cast<FieldVectorKey*>(keys)[state.key_count - 1].value);
        }

        extrapolate = find_segment(wrapped_key, &lower, &upper);

        if (extrapolate)
        {
            wrapped_key = key;
        }
    }

    if (state.segment_lower != lower || state.segment_upper != upper)
    {
        state.segment_lower = lower;
        state.segment_upper = upper;
        FieldVec4B* first = lower >= 0 ? &static_cast<FieldVectorKey*>(keys)[lower].value : &single_key;
        history.clear_samples();
        history.push_sample(first->w, reinterpret_cast<const FieldVec4A*>(first));
        s32 last = state.key_count - 1;
        s32 upper_index = upper;

        if (upper_index == last && ((!(key < static_cast<FieldVectorKey*>(keys)[0].value.w) && state.after_mode == LIB_TRACK_END_CYCLE_TO_FIRST) ||
            (key < static_cast<FieldVectorKey*>(keys)[0].value.w && state.before_mode == LIB_TRACK_END_CYCLE_TO_FIRST)))
        {
            FieldVectorKey* entries = static_cast<FieldVectorKey*>(keys);
            FieldVectorKey* second = entries + upper_index;
            history.push_sample(second->value.w, reinterpret_cast<const FieldVec4A*>(&entries[0].value));
        }
        else if (lower < upper_index)
        {
            FieldVectorKey* second = static_cast<FieldVectorKey*>(keys) + upper_index;
            history.push_sample(second->value.w, reinterpret_cast<const FieldVec4A*>(&second->value));
        }
        else
        {
            FieldVectorKey* second = static_cast<FieldVectorKey*>(keys) + last;
            history.push_sample(second->value.w, reinterpret_cast<const FieldVec4A*>(&static_cast<FieldVectorKey*>(keys)[upper_index].value));
        }
    }

    FieldVec4B result = history.sample(wrapped_key);

    if ((state.before_mode == LIB_TRACK_END_OFFSET_CYCLE && state.cycle_count < 0) || (state.after_mode == LIB_TRACK_END_OFFSET_CYCLE && state.cycle_count > 0))
    {
        FieldVec4B delta = track_vector_difference(static_cast<FieldVectorKey*>(keys)[state.key_count - 1].value, static_cast<FieldVectorKey*>(keys)[0].value);
        result += track_vector_scaled((float)state.cycle_count, delta);
    }

    rate = track_vector_scaled(1.0f / g_frame_ticks, track_vector_difference(result, last_value));
    last_value = result;
    return *reinterpret_cast<FieldVec4A*>(&result);
}

/**
 * @brief Subtract the first three components.
 * @param left Vector to subtract from.
 * @param right Vector to subtract.
 * @return Difference, keeping the left vector's fourth component.
 */
static inline FieldVec4A sequence_difference(const FieldVec4B& left, const FieldVec4B& right)
{
    FieldVec4A value;
    *(unsigned __int128*)&value = *(const unsigned __int128*)&left;
    value.x -= right.x;
    value.y -= right.y;
    value.z -= right.z;
    return value;
}

void FieldVectorTrack::get_total_change(FieldVec4B* output) const
{
    if (keys != 0)
    {
        *output = sequence_difference(static_cast<const FieldVectorKey*>(keys)[state.key_count - 1].value, static_cast<const FieldVectorKey*>(keys)[0].value);
    }
}

void func_002D5500(const void* object, void* result)
{
    *(FieldVec4B*)result = *(const FieldVec4A*)((const u8*)object + 0xA0);
}

void func_002D5520(void* object)
{
    *(u32*)((u8*)object + 0x48) = 0;
    func_002D71E0((FieldSequenceState10*)object);
}

void func_002D5540(void* object, float* result)
{
    float* values = *(float**)((u8*)object + 4);

    if (values != 0)
    {
        s16 count = *(s16*)((u8*)object + 0x18);
        *result = values[count * 2 - 1] - values[1];
    }
}

void func_002D5570(const FieldFloat4C* object, float* result)
{
    *result = object->unk4c;
}

FieldQuaternionHistory::FieldQuaternionHistory()
{
    unk00 = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
}

/**
 * @brief Return a vector, or a zeroed fallback when it is missing.
 * @param vector Optional vector.
 * @param zero Storage for the zero vector.
 * @return The vector, or zero after clearing it.
 */
static inline const FieldVec4A* track_vector(const FieldVec4A* vector, FieldVec4A* zero)
{
    if (!vector)
    {
        zero->x = 0.0f;
        zero->y = 0.0f;
        zero->z = 0.0f;
        zero->w = 0.0f;
        return zero;
    }

    return vector;
}

extern u8 D_1752C0[];

/** Partial callback interface with methods at offsets 0x64 through 0x70. */
class FieldCallbackDispatch70
{
public:
    virtual void slot8();

    virtual void slotc();

    virtual void slot10();

    virtual void slot14();

    virtual void slot18();

    virtual void slot1c();

    virtual void slot20();

    virtual void slot24();

    virtual void slot28();

    virtual void slot2c();

    virtual void slot30();

    virtual void slot34();

    virtual void slot38();

    virtual void slot3c();

    virtual void slot40();

    virtual void slot44();

    virtual void slot48();

    virtual void slot4c();

    virtual void slot50();

    virtual void slot54();

    virtual void slot58();

    virtual void slot5c();

    virtual void slot60();

    virtual void slot64();

    virtual void slot68();

    virtual void slot6c();

    virtual void slot70();

    virtual void slot74();

    virtual void slot78();

    virtual float slot7c();
};

extern u8 D_1752A0[];

extern u8 D_1752B0[];

extern u8 D_175290[];

extern u8 D_175280[];

extern u8 D_175270[];

void func_121E80(void* owner, void* object);

typedef struct PackedModePair
{
    u8 lowMode : 4;
    u8 highMode : 4;
    u8 hasModeFour : 1;
    u8 unk01_1_7 : 7;
} PackedModePair;

typedef struct PackedModesOwner
{
    u8 unk00[0x22];
    PackedModePair at22;
    u8 unk24[0x1E];
    PackedModePair at42;
    u8 unk44[0xE];
    PackedModePair at52;
} PackedModesOwner;

typedef struct FloatKeyScanEntry_text_002D55D0_08
{
    float key00;
    u8 unk04[0x4];
} FloatKeyScanEntry_text_002D55D0_08;

typedef struct FloatKeyScanOwner_text_002D55D0_08
{
    u8 unk00[0x4];
    FloatKeyScanEntry_text_002D55D0_08* entries;
    u8 unk08[0x10];
    s16 count18;
    u8 unk1a[0xE];
    s16 count28;
    u8 unk2a[0xE];
    s16 count38;
    u8 unk3a[0xE];
    s16 count48;
} FloatKeyScanOwner_text_002D55D0_08;

typedef struct FloatKeyScanEntry_text_002D55D0_10
{
    float key00;
    u8 unk04[0x8];
    float key0c;
} FloatKeyScanEntry_text_002D55D0_10;

typedef struct FloatKeyScanOwner_text_002D55D0_10
{
    u8 unk00[0x4];
    FloatKeyScanEntry_text_002D55D0_10* entries;
    u8 unk08[0x10];
    s16 count18;
    u8 unk1a[0xE];
    s16 count28;
    u8 unk2a[0xE];
    s16 count38;
    u8 unk3a[0xE];
    s16 count48;
} FloatKeyScanOwner_text_002D55D0_10;

typedef struct FloatKeyScanEntry_text_002D55D0_20
{
    float key00;
    u8 unk04[0x8];
    float key0c;
    u8 unk10[0x10];
} FloatKeyScanEntry_text_002D55D0_20;

typedef struct FloatKeyScanOwner_text_002D55D0_20
{
    u8 unk00[0x4];
    FloatKeyScanEntry_text_002D55D0_20* entries;
    u8 unk08[0x10];
    s16 count18;
    u8 unk1a[0xE];
    s16 count28;
    u8 unk2a[0xE];
    s16 count38;
    u8 unk3a[0xE];
    s16 count48;
} FloatKeyScanOwner_text_002D55D0_20;

typedef struct FloatKeyScanEntry_text_002D55D0_30
{
    float key00;
    u8 unk04[0x8];
    float key0c;
    u8 unk10[0x20];
} FloatKeyScanEntry_text_002D55D0_30;

typedef struct FloatKeyScanOwner_text_002D55D0_30
{
    u8 unk00[0x4];
    FloatKeyScanEntry_text_002D55D0_30* entries;
    u8 unk08[0x10];
    s16 count18;
    u8 unk1a[0xE];
    s16 count28;
    u8 unk2a[0xE];
    s16 count38;
    u8 unk3a[0xE];
    s16 count48;
} FloatKeyScanOwner_text_002D55D0_30;

FieldVectorHistory::FieldVectorHistory()
{
    unk00 = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
}

/**
 * @brief Store a value and key in the two-entry history and count it, up to two.
 * @param key Key to store.
 * @param value Value to store.
 */
void FieldVectorHistory::push_sample(float key, const FieldVec4A* value)
{
    values[next_index] = *value;
    keys[next_index] = key;

    if (++next_index >= 2)
    {
        next_index = 0;
    }

    if (++sample_count > 2)
    {
        sample_count = 2;
    }
}

/**
 * @brief Initialize the secondary receiver pointer and return the object.
 * @param object Receiver to initialize.
 * @return The initialized receiver.
 */
FieldPointerAt10* func_002D56A0(FieldPointerAt10* object)
{
    func_002D66B0(object);
    object->unk10 = D_1752C0;
    *(void**)object = 0;
    return object;
}

s32 FieldVectorKeyTrack::append_key_impl(const FieldVec4A* value, float key)
{
    if (keys == 0)
    {
        return 0;
    }

    if (state.key_count >= state.key_capacity)
    {
        return 0;
    }

    static_cast<FieldVectorKey*>(keys)[state.key_count].value = *value;
    static_cast<FieldVectorKey*>(keys)[state.key_count].value.w = key;
    state.span = key - static_cast<FieldVectorKey*>(keys)[0].value.w;
    state.segment_lower = -1;
    state.segment_upper = -1;
    state.key_count++;
    return 1;
}

s32 FieldVectorKeyTrack::set_key_impl(s32 index, float key, const FieldVec4A* value)
{
    if (keys == 0)
    {
        return 0;
    }

    if (index >= state.key_capacity)
    {
        return 0;
    }

    static_cast<FieldVectorKey*>(keys)[index].value = *value;
    static_cast<FieldVectorKey*>(keys)[index].value.w = key;

    if (index == state.key_count - 1)
    {
        state.span = key - static_cast<FieldVectorKey*>(keys)[0].value.w;
    }

    state.segment_lower = -1;
    state.segment_upper = -1;
    return 1;
}

s32 FieldVectorKeyTrack::read_key(s32 index, float* key, FieldVec4B* value, FieldVec4B* first, FieldVec4B* second) const
{
    if (keys == 0)
    {
        return 0;
    }

    if (index >= state.key_capacity)
    {
        return 0;
    }

    if (key)
    {
        *key = static_cast<FieldVectorKey*>(keys)[index].value.w;
    }

    if (value)
    {
        *value = static_cast<const FieldVectorKey*>(keys)[index].value;
    }

    return 1;
}

/** Receiver field initialized by func_002D5890 before resetting its sequence. */
struct FieldSequenceResetReceiver
{
    u8 unk00[0xB0];
    FieldVec4B value;
};

/**
 * @brief Clear the receiver's vector and reset its sequence state.
 * @param object Receiver whose vector and sequence state are reset.
 */
void func_002D5890(FieldSequenceResetReceiver* object)
{
    object->value = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    func_002D78D0((FieldSequenceState40*)object);
}

/**
 * @brief Add the first three components of two vectors.
 * @param left First vector.
 * @param right Vector to add.
 * @return left plus right, keeping left's fourth component.
 */
static inline FieldVec4B sum(const FieldVec4B& left, const FieldVec4B& right)
{
    FieldVec4B value(left);
    value.x += right.x;
    value.y += right.y;
    value.z += right.z;
    return value;
}

/**
 * @brief Return a keyframe's key.
 * @param entry Keyframe.
 * @return The key, stored in the value's fourth component.
 */
static inline float key_of(const FieldHermiteVectorKey* entry)
{
    return entry->value.w;
}

/**
 * @brief Return a track's last keyframe.
 * @param track Track with at least one keyframe.
 * @return The last keyframe.
 */
static inline FieldHermiteVectorKey& last_entry(FieldHermiteVectorTrackBase* track)
{
    return static_cast<FieldHermiteVectorKey*>(track->keys)[track->state.key_count - 1];
}

/**
 * @brief Scale all four components of a vector.
 * @param scale Factor to multiply by.
 * @param vector Vector to scale.
 * @return The scaled vector.
 */
static inline FieldVec4B scaled(float scale, const FieldVec4B& vector)
{
    FieldVec4B value(vector);
    return value *= scale;
}

/**
 * @brief Subtract the first three components of one vector from another.
 * @param left Vector to subtract from.
 * @param right Vector to subtract.
 * @return left minus right, keeping left's fourth component.
 */
static inline FieldVec4B difference(const FieldVec4B& left, const FieldVec4B& right)
{
    FieldVec4B value(left);
    value.x -= right.x;
    value.y -= right.y;
    value.z -= right.z;
    return value;
}

// TODO: the file this function came from was built with other compiler settings than the rest of this unit.
#pragma push
#pragma inline_depth(5)
/**
 * @brief Evaluate the track at a key, extrapolating past either end, and cache the value and its change per frame.
 * @param key Evaluation key.
 * @return Evaluated vector.
 */
FieldVec4A FieldHermiteVectorTrack::evaluate(float key)
{
    s32 lower;
    s32 upper;
    float wrapped_key;
    u8 extrapolate;
    FieldVec4B result;

    if (!keys || !state.key_count)
    {
        return FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    }

    if (state.search_index >= state.key_capacity)
    {
        state.search_index = 0;
    }

    if (state.key_count == 1 && (!(key < static_cast<FieldHermiteVectorKey*>(keys)[0].value.w) || state.before_mode != LIB_TRACK_END_USE_PRE_START_KEY))
    {
        return *reinterpret_cast<FieldVec4A*>(&static_cast<FieldHermiteVectorKey*>(keys)[0].value);
    }

    extrapolate = 0;

    if (key < static_cast<FieldHermiteVectorKey*>(keys)[0].value.w && state.before_mode == LIB_TRACK_END_USE_PRE_START_KEY)
    {
        upper = 0;
        wrapped_key = key;
        lower = -1;
    }
    else
    {
        wrapped_key = update_cycle_count(key);

        if (state.cycle_count)
        {
            if (state.before_mode == LIB_TRACK_END_HOLD && state.cycle_count < 0)
            {
                return *reinterpret_cast<FieldVec4A*>(&static_cast<FieldHermiteVectorKey*>(keys)[0].value);
            }

            if (state.after_mode == LIB_TRACK_END_HOLD && state.cycle_count > 0)
            {
                return *reinterpret_cast<FieldVec4A*>(&static_cast<FieldHermiteVectorKey*>(keys)[state.key_count - 1].value);
            }
        }

        extrapolate = find_surrounding_keys(wrapped_key, &lower, &upper);

        if (extrapolate)
        {
            wrapped_key = key;
        }
    }

    if (!extrapolate)
    {
        if (state.segment_lower != lower || state.segment_upper != upper)
        {
            state.segment_lower = lower;
            state.segment_upper = upper;
            FieldHermiteVectorKey* first = lower >= 0 ? static_cast<FieldHermiteVectorKey*>(keys) + lower : &single_key;
            s32 last = state.key_count - 1;

            if (upper == last && ((!(key < static_cast<FieldHermiteVectorKey*>(keys)[0].value.w) && state.after_mode == LIB_TRACK_END_CYCLE_TO_FIRST) ||
                                  (key < static_cast<FieldHermiteVectorKey*>(keys)[0].value.w && state.before_mode == LIB_TRACK_END_CYCLE_TO_FIRST)))
            {
                FieldHermiteVectorKey* entries = static_cast<FieldHermiteVectorKey*>(keys);
                FieldHermiteVectorKey* second = entries + upper;
                segment.set_segment(first->value.w, second->value.w, reinterpret_cast<const FieldVec4A*>(&first->value),
                                      reinterpret_cast<const FieldVec4A*>(&first->out_tangent), reinterpret_cast<const FieldVec4A*>(&entries[0].value),
                                      reinterpret_cast<const FieldVec4A*>(&entries[0].in_tangent));
            }
            else if (lower < upper)
            {
                FieldHermiteVectorKey* second = static_cast<FieldHermiteVectorKey*>(keys) + upper;
                segment.set_segment(first->value.w, second->value.w, reinterpret_cast<const FieldVec4A*>(&first->value),
                                      reinterpret_cast<const FieldVec4A*>(&first->out_tangent), reinterpret_cast<const FieldVec4A*>(&second->value),
                                      reinterpret_cast<const FieldVec4A*>(&second->in_tangent));
            }
            else
            {
                FieldHermiteVectorKey* second = static_cast<FieldHermiteVectorKey*>(keys) + last;
                segment.set_segment(first->value.w, second->value.w, reinterpret_cast<const FieldVec4A*>(&first->value),
                                      reinterpret_cast<const FieldVec4A*>(&first->out_tangent), reinterpret_cast<const FieldVec4A*>(&second->value),
                                      reinterpret_cast<const FieldVec4A*>(&second->in_tangent));
            }
        }

        result = lib_vector_segment_interpolate(&segment, wrapped_key);

        if (state.cycle_count && ((state.before_mode == LIB_TRACK_END_OFFSET_CYCLE && state.cycle_count < 0) ||
            (state.after_mode == LIB_TRACK_END_OFFSET_CYCLE && state.cycle_count > 0)))
        {
            FieldVec4B delta =
                difference(static_cast<FieldHermiteVectorKey*>(keys)[state.key_count - 1].value, static_cast<FieldHermiteVectorKey*>(keys)[0].value);
            result += scaled((float)state.cycle_count, delta);
        }
    }
    else
    {
        FieldVec4B slope;

        if (wrapped_key < key)
        {
            slope = scaled(1.0f / (last_entry(this).value.w - key_of(static_cast<FieldHermiteVectorKey*>(keys) + (state.key_count - 2))),
                           static_cast<FieldHermiteVectorKey*>(keys)[state.key_count - 1].in_tangent);
            result = sum(static_cast<FieldHermiteVectorKey*>(keys)[state.key_count - 1].value, scaled(key - last_entry(this).value.w, slope));
        }
        else
        {
            slope = scaled(1.0f / (key_of(static_cast<FieldHermiteVectorKey*>(keys) + 1) - key_of(static_cast<FieldHermiteVectorKey*>(keys))),
                           static_cast<FieldHermiteVectorKey*>(keys)[0].out_tangent);
            result = sum(static_cast<FieldHermiteVectorKey*>(keys)[0].value, scaled(key - static_cast<FieldHermiteVectorKey*>(keys)[0].value.w, slope));
        }
    }

    rate = scaled(g_inverse_frame_ticks, difference(result, last_value));
    last_value = result;
    return *reinterpret_cast<FieldVec4A*>(&result);
}
#pragma pop

/**
 * @brief Append a keyframe.
 * @param value Keyframe value.
 * @param in_tangent Tangent arriving at the key.
 * @param out_tangent Tangent leaving the key.
 * @param key Sort key.
 * @return Nonzero when the keyframe was stored.
 */
bool LibVectorCurveTrack::append_curve_key(const FieldVec4A* value, const FieldVec4A* in_tangent, const FieldVec4A* out_tangent, float key)
{
    if (key_array == 0)
    {
        return 0;
    }

    if (state.key_count >= state.key_capacity)
    {
        return 0;
    }

    static_cast<LibVectorCurveTrackKey*>(key_array)[state.key_count].value = *value;
    static_cast<LibVectorCurveTrackKey*>(key_array)[state.key_count].in_tangent = *in_tangent;
    static_cast<LibVectorCurveTrackKey*>(key_array)[state.key_count].out_tangent = *out_tangent;
    static_cast<LibVectorCurveTrackKey*>(key_array)[state.key_count].value.w = key;
    state.span = key - static_cast<LibVectorCurveTrackKey*>(key_array)[0].value.w;
    state.key_count++;
    return 1;
}

void FieldHermiteVectorTrack::add_key(const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key)
{
    FieldVec4A zero_first;
    FieldVec4A zero_second;
    second = track_vector(second, &zero_second);
    first = track_vector(first, &zero_first);
    add_tangent_key(value, first, second, key);
}

/**
 * @brief Replace an indexed keyframe.
 * @param index Keyframe index.
 * @param key Sort key.
 * @param value Keyframe value.
 * @param in_tangent Tangent arriving at the key.
 * @param out_tangent Tangent leaving the key.
 * @return Nonzero when the keyframe was stored.
 */
bool LibVectorCurveTrack::replace_curve_key(s32 index, float key, const FieldVec4A* value, const FieldVec4A* in_tangent, const FieldVec4A* out_tangent)
{
    if (key_array == 0)
    {
        return 0;
    }

    if (index >= state.key_capacity)
    {
        return 0;
    }

    static_cast<LibVectorCurveTrackKey*>(key_array)[index].value = *value;
    static_cast<LibVectorCurveTrackKey*>(key_array)[index].in_tangent = *in_tangent;
    static_cast<LibVectorCurveTrackKey*>(key_array)[index].out_tangent = *out_tangent;
    static_cast<LibVectorCurveTrackKey*>(key_array)[index].value.w = key;

    if (index == state.key_count - 1)
    {
        state.span = key - static_cast<LibVectorCurveTrackKey*>(key_array)[0].value.w;
    }

    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_context", func_002D6240);

s32 FieldHermiteVectorTrack::set_key(s32 index, float key, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second)
{
    FieldVec4A zero_first;
    FieldVec4A zero_second;
    second = track_vector(second, &zero_second);
    first = track_vector(first, &zero_first);
    return set_tangent_key(index, key, value, first, second);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_context", func_002D6320);

/**
 * @brief Read an indexed keyframe.
 * @param index Keyframe index.
 * @param key Receives the sort key.
 * @param value Receives the value.
 * @param first Receives the first auxiliary vector.
 * @param second Receives the second auxiliary vector.
 * @return One when the index is within the capacity, otherwise zero.
 */
s32 LibVectorCurveTrack::read_key(s32 index, float* key, void* value, void* first, void* second) const
{
    if (key_array == 0)
    {
        return 0;
    }

    if (index >= state.key_capacity)
    {
        return 0;
    }

    if (key)
    {
        *key = static_cast<const LibVectorCurveTrackKey*>(key_array)[index].value.w;
    }

    if (value)
    {
        *static_cast<FieldVec4B*>(value) = static_cast<const LibVectorCurveTrackKey*>(key_array)[index].value;
    }

    if (first)
    {
        *static_cast<FieldVec4B*>(first) = static_cast<const LibVectorCurveTrackKey*>(key_array)[index].in_tangent;
    }

    if (second)
    {
        *static_cast<FieldVec4B*>(second) = static_cast<const LibVectorCurveTrackKey*>(key_array)[index].out_tangent;
    }

    return 1;
}

/** @brief Reset to a single zero keyframe at key zero. */
void LibVectorCurveTrack::reset_keys()
{
    FieldVec4A zero(0.0f, 0.0f, 0.0f, 0.0f);
    set_single_key(&zero, &zero, &zero, 0.0f);
}

void func_002D64B0(const void* object, void* result)
{
    *(FieldVec4B*)result = *(const FieldVec4A*)((const u8*)object + 0xC0);
}

/**
 * @brief Return a FieldHermiteVectorTrackBase keyframe.
 * @param object Track.
 * @param index Entry index.
 * @return Entry.
 */
static inline const FieldHermiteVectorKey* track_entry(const FieldHermiteVectorTrackBase* object, s32 index)
{
    return &static_cast<const FieldHermiteVectorKey*>(object->keys)[index];
}

/**
 * @brief Return the difference between the endpoint vectors.
 * @param output Receives the difference; unchanged when there are no entries.
 */
void FieldHermiteVectorTrackBase::get_total_change(FieldVec4B* output) const
{
    if (keys != 0)
    {
        *output = sequence_difference(track_entry(this, state.key_count - 1)->value, track_entry(this, 0)->value);
    }
}

FieldPointerAt4C* func_002D6550(FieldPointerAt4C* object)
{
    object->unk4c = D_1752B0;
    return object;
}

/**
 * @brief Set the segment from the keys, values and tangents at its two ends.
 * @param from_key Key the segment starts at.
 * @param to_key Key the segment ends at.
 * @param from_value Value at the start key.
 * @param from_tangent Tangent at the start key.
 * @param to_value Value at the end key.
 * @param to_tangent Tangent at the end key.
 */
void FieldHermiteVectorSegment::set_segment(float from_key, float to_key, const FieldVec4A* from_value, const FieldVec4A* from_tangent,
                                            const FieldVec4A* to_value, const FieldVec4A* to_tangent)
{
    start_value = *from_value;
    start_key = from_key;
    start_tangent = *from_tangent;
    end_value = *to_value;
    end_key = to_key;
    end_tangent = *to_tangent;
    key_span = to_key - from_key;

    if (key_span == 0.0f)
    {
        key_span = 1.0f;
    }
}

FieldPointerAt1C* func_002D65D0(FieldPointerAt1C* object)
{
    object->unk1c = D_1752A0;
    return object;
}

FieldPointerAt1C* func_002D65F0(FieldPointerAt1C* object)
{
    object->unk1c = D_175290;
    func_002D6630((FieldResetState10*)object);
    return object;
}

void func_002D6630(FieldResetState10* object)
{
    object->unk10 = 0;
    object->unk12 = 0;
    object->unk14 = 0;
    object->unk18 = 0;
}

FieldPointerAt1C* func_002D6650(FieldPointerAt1C* object)
{
    object->unk1c = D_175280;
    func_002D6690((FieldResetState10*)object);
    return object;
}

void func_002D6690(FieldResetState10* object)
{
    object->unk10 = 0;
    object->unk12 = 0;
    object->unk14 = 0;
    object->unk18 = 0;
}

FieldPointerAt10* func_002D66B0(FieldPointerAt10* object)
{
    object->unk10 = D_175270;
    func_002D66F0((FieldResetState04*)object);
    return object;
}

void func_002D66F0(FieldResetState04* object)
{
    object->unk04 = 0;
    object->unk06 = 0;
    object->unk08 = 0;
    object->unk0c = 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_context", func_002D6710);

/** 48-byte keyframe of FieldQuaternionCurveTrackBase: a key, a rotation and its control rotation. */
struct FieldQuaternionCurveKey
{
    /** @brief Leave the keyframe uninitialized. */
    FieldQuaternionCurveKey();

    float key;
    FieldVec4B value;
    FieldVec4B control;
};

/**
 * @brief Release owned keyframe storage and clear the keyframe pointer.
 */
void FieldQuaternionCurveTrackBase::free_keys()
{
    if (!state.external_keys)
    {
        delete[] static_cast<FieldQuaternionCurveKey*>(keys);
    }

    keys = 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_context", func_002D6810);

/** Set the low packed mode at 0x42 and record whether either mode equals four. */
void func_002D68C0(void* object, u8 mode)
{
    PackedModesOwner* receiver = static_cast<PackedModesOwner*>(object);
    receiver->at42.lowMode = mode;
    receiver->at42.hasModeFour = receiver->at42.lowMode == 4 || receiver->at42.highMode == 4;
}

/** Set the high packed mode at 0x42 and record whether either mode equals four. */
void func_002D6920(void* object, u8 mode)
{
    PackedModesOwner* receiver = static_cast<PackedModesOwner*>(object);
    receiver->at42.highMode = mode;
    receiver->at42.hasModeFour = receiver->at42.lowMode == 4 || receiver->at42.highMode == 4;
}

u32 func_002D6980(const FieldWordAt30* object)
{
    return object->unk30;
}

s16 func_002D6990(const FieldSignedHalfAt38* object)
{
    return object->unk38;
}

void func_002D69A0(FieldWords002D69A0* object)
{
    object->words[0] = 0;
    object->words[1] = 0;
    object->words[2] = 0;
    object->words[3] = 0;
}

/**
 * @brief Evaluate the track at a key.
 * @param key Evaluation key.
 * @param output Receives the evaluated vector.
 */
void FieldPackedQuaternionTrackBase::evaluate_to(float key, FieldVec4B* output) const
{
    *output = evaluate(key);
}

void* func_002D6A10(const FieldPointerAt04* object)
{
    return object->unk04;
}

/**
 * @brief Wrap a key into the key span and record how many spans it was past the first key.
 * @param key Key to wrap.
 * @return Wrapped key, reflected on odd cycles in ping-pong mode.
 */
float LibVectorTrackBase::update_cycle_count(float key)
{
    float first = key_array[0].value.w;
    float quotient = (key - first) / state.span;

    if (key < first)
    {
        quotient -= 1.0f;
    }

    state.cycle_count = quotient;

    if (state.cycle_count)
    {
        float result = key - (float)state.cycle_count * state.span;

        if ((state.before_mode == LIB_TRACK_END_PING_PONG && state.cycle_count < 0) || (state.after_mode == LIB_TRACK_END_PING_PONG && state.cycle_count > 0))
        {
            s32 last_index = state.key_count - 1;
            LibVectorTrackKey* last_entry = key_array + last_index;
            float last = last_entry->value.w;

            if (state.cycle_count & 1)
            {
                result = first + (last - result);
            }
        }

        return result;
    }

    return key;
}

/**
 * @brief Find the keys around a key, starting from the cached search index.
 * @param key Key to place.
 * @param lower Receives the lower key index.
 * @param upper Receives the upper key index.
 * @return One when an end mode extends the first or last segment, otherwise zero.
 */
u8 LibVectorTrackBase::find_surrounding_keys(float key, s32* lower, s32* upper)
{
    s32 index;
    s32 count;
    s32 next;

    if (state.extends_segment)
    {
        if (state.before_mode == LIB_TRACK_END_EXTEND_SEGMENT && state.cycle_count < 0)
        {
            *lower = 0;
            *upper = 1;
            state.search_index = 0;
            return 1;
        }

        if (state.after_mode == LIB_TRACK_END_EXTEND_SEGMENT && state.cycle_count > 0)
        {
            *lower = state.key_count - 2;
            *upper = state.key_count - 1;
            state.search_index = state.key_count - 2;
            return 1;
        }
    }

    index = state.search_index;
    count = state.key_count;

    while (index > 0 && key < static_cast<LibVectorTrackKey*>(key_array)[index].value.w)
    {
        index--;
    }

    index = clamp_low(index, 0);

    while ((next = index + 1) < count && !(key < static_cast<LibVectorTrackKey*>(key_array)[next].value.w))
    {
        index++;
    }

    if (index >= count - 1)
    {
        *lower = count - 2;
        *upper = count - 1;
    }
    else
    {
        *lower = index;
        *upper = index + 1;
    }

    state.search_index = index;
    return 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_context", func_002D6C60);

void func_002D6D10(FieldSequenceState20* object)
{
    object->keys = 0;
    object->state.before_mode = 1;
    object->state.after_mode = 1;
    object->state.key_capacity = 0;
    object->state.key_count = 0;
    object->state.search_index = -1;
    object->state.cycle_count = 0;
    object->state.segment_lower = -1;
    object->state.segment_upper = -1;
    object->state.extends_segment = 0;
    object->state.external_keys = 0;
}

/**
 * @brief Bind an external keyframe array and cache its first-to-last key span.
 * @param count Keyframe count.
 * @param keys External keyframe storage.
 */
void LibVectorTrackBase::bind_keys(s32 count, void* keys)
{
    s32 last_index = count - 1;
    LibVectorTrackKey* last;
    state.external_keys = 1;
    key_array = static_cast<LibVectorTrackKey*>(keys);
    state.key_capacity = count;
    state.key_count = count;
    last = key_array + last_index;
    state.span = last->value.w - key_array[0].value.w;
}

void func_002D6DF0(FieldSequenceState20* object, u8 mode)
{
    object->state.before_mode = mode;
    object->state.extends_segment = object->state.before_mode == LIB_TRACK_END_EXTEND_SEGMENT || object->state.after_mode == LIB_TRACK_END_EXTEND_SEGMENT;
}

void func_002D6E50(FieldSequenceState20* object, u8 mode)
{
    object->state.after_mode = mode;
    object->state.extends_segment = object->state.before_mode == LIB_TRACK_END_EXTEND_SEGMENT || object->state.after_mode == LIB_TRACK_END_EXTEND_SEGMENT;
}

s32 func_002D6EB0(const FieldSequenceState20* object)
{
    return object->state.cycle_count;
}

s16 func_002D6EC0(const FieldSequenceState20* object)
{
    return object->state.key_count;
}

/** Find a key in the receiver's fixed-size entry array. */
/** Find a key in the receiver's fixed-size entry array. */
s32 func_002D6ED0(void* object, float key)
{
    FloatKeyScanOwner_text_002D55D0_10* receiver = static_cast<FloatKeyScanOwner_text_002D55D0_10*>(object);
    s16 count = receiver->count28;
    s32 index;

    for (index = 0; index < count; index++)
    {
        if (key == receiver->entries[index].key0c)
        {
            return 1;
        }
    }

    return 0;
}

void func_002D6F20(FieldWords002D6F20* object)
{
    object->words[0] = 0;
    object->words[1] = 0;
    object->words[2] = 0;
    object->words[3] = 0;
}

float func_002D6F40(const FieldFloatValueSequence28* object)
{
    if (object->count < 2)
    {
        return 0.0f;
    }

    s32 lastIndex = object->count - 1;
    const FieldFloatValueEntryC16* last = object->entries + lastIndex;
    return last->value - object->entries[0].value;
}

/**
 * @brief Return the value of the first keyframe at exactly a key.
 * @param key Key to find.
 * @return Keyframe value, or a zero vector when no key matches.
 */
FieldVec4A LibVectorTrackBase::find_key_value(float key)
{
    s32 index;

    for (index = 0; index < state.key_count; index++)
    {
        if (key == key_array[index].value.w)
        {
            LibVectorTrackKey* entry = key_array + index;
            return *reinterpret_cast<const FieldVec4A*>(entry);
        }
    }

    return FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_context", func_002D6FF0);

/**
 * @brief Wrap a key by the first-to-last key span.
 * @param key Key to wrap.
 * @return Key with the whole spans it is past the first key removed.
 */
float LibVectorTrackBase::wrap_key(float key) const
{
    LibVectorTrackKey* last = key_array + (state.key_count - 1);
    float first = key_array[0].value.w;
    float span = last->value.w - first;
    float position = (key - first) / span;
    s32 cycles;

    if (position < 0.0f)
    {
        position -= 1.0f;
    }

    cycles = (s32)position;

    if (cycles != 0)
    {
        return key - cycles * span;
    }

    return key;
}

void* func_002D70D0(const FieldSequenceState10* object)
{
    return object->keys;
}

/** @brief Delete the key storage unless it is external, and clear the key pointer. */
void LibVectorTrackBase::free_keys()
{
    if (!state.external_keys)
    {
        delete[] key_array;
    }

    key_array = 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_context", func_002D7130);

void func_002D71E0(FieldSequenceState10* object)
{
    object->keys = 0;
    object->state.before_mode = 1;
    object->state.after_mode = 1;
    object->state.key_capacity = 0;
    object->state.key_count = 0;
    object->state.search_index = -1;
    object->state.cycle_count = 0;
    object->state.segment_lower = -1;
    object->state.segment_upper = -1;
    object->state.extends_segment = 0;
    object->state.external_keys = 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_context", func_002D7270);

void func_002D7340(FieldSequenceState10* object, u8 mode)
{
    object->state.before_mode = mode;
    object->state.extends_segment = object->state.before_mode == LIB_TRACK_END_EXTEND_SEGMENT || object->state.after_mode == LIB_TRACK_END_EXTEND_SEGMENT;
}

void func_002D73A0(FieldSequenceState10* object, u8 mode)
{
    object->state.after_mode = mode;
    object->state.extends_segment = object->state.before_mode == LIB_TRACK_END_EXTEND_SEGMENT || object->state.after_mode == LIB_TRACK_END_EXTEND_SEGMENT;
}

s32 func_002D7400(const FieldSequenceState10* object)
{
    return object->state.cycle_count;
}

s16 func_002D7410(const FieldSequenceState10* object)
{
    return object->state.key_count;
}

float func_002D7420(void* object)
{
    return 0.0f;
}

/**
 * @brief Store the receiver's virtual float result in the supplied output.
 * @param object Receiver with the float callback at vtable offset 0x7C.
 * @param output Destination for the returned float.
 */
void func_002D7430(void* object, float* output)
{
    *output = ((FieldCallbackDispatch70*)object)->slot7c();
}

void* func_002D7460(const FieldPointerAt04* object)
{
    return object->unk04;
}

/**
 * @brief Release owned keyframe storage and clear the keyframe pointer.
 */
void FieldFloatTrackBase::free_keys()
{
    if (!state.external_keys)
    {
        delete[] static_cast<FieldFloatKey*>(keys);
    }

    keys = 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_context", func_002D74C0);

/** 32-byte keyframe of FieldFloatQuaternionTrackBase: a key, two extra values and a rotation quaternion at offset 0x10. */
struct FieldFloatQuaternionKey
{
    /** @brief Leave the keyframe uninitialized. */
    FieldFloatQuaternionKey();

    float key;
    float first;
    float second;
    FieldVec4B value;
};

/**
 * @brief Release owned keyframe storage and clear the keyframe pointer.
 */
void FieldFloatQuaternionTrackBase::free_keys()
{
    if (!state.external_keys)
    {
        delete[] static_cast<FieldFloatQuaternionKey*>(keys);
    }

    keys = 0;
}

/**
 * @brief Normalize a key across the cached span and store its signed period count.
 * @param key Key whose period count is representable as a signed 32-bit integer.
 * @return Normalized key, with odd-period reflection selected by the control fields.
 */
float LibVectorCurveTrackBase::update_cycle_count(float key)
{
    float first = static_cast<LibVectorCurveTrackKey*>(key_array)[0].value.w;
    float quotient = (key - first) / state.span;

    if (key < first)
    {
        quotient -= 1.0f;
    }

    state.cycle_count = quotient;

    if (state.cycle_count)
    {
        float result = key - (float)state.cycle_count * state.span;

        if ((state.before_mode == LIB_TRACK_END_PING_PONG && state.cycle_count < 0) || (state.after_mode == LIB_TRACK_END_PING_PONG && state.cycle_count > 0))
        {
            s32 last_index = state.key_count - 1;
            LibVectorCurveTrackKey* last_entry = static_cast<LibVectorCurveTrackKey*>(key_array) + last_index;
            float last = last_entry->value.w;

            if (state.cycle_count & 1)
            {
                result = first + (last - result);
            }
        }

        return result;
    }

    return key;
}

/**
 * @brief Find the entries around a key, starting from the cached cursor.
 * @param key Key to place.
 * @param lower Receives the lower entry index.
 * @param upper Receives the upper entry index.
 * @return One when the active end mode extends the first or last segment, otherwise zero.
 */
u8 LibVectorCurveTrackBase::find_surrounding_keys(float key, s32* lower, s32* upper)
{
    s32 index;
    s32 count;
    s32 next;

    if (state.extends_segment)
    {
        if (state.before_mode == LIB_TRACK_END_EXTEND_SEGMENT && state.cycle_count < 0)
        {
            *lower = 0;
            *upper = 1;
            state.search_index = 0;
            return 1;
        }

        if (state.after_mode == LIB_TRACK_END_EXTEND_SEGMENT && state.cycle_count > 0)
        {
            *lower = state.key_count - 2;
            *upper = state.key_count - 1;
            state.search_index = state.key_count - 2;
            return 1;
        }
    }

    index = state.search_index;
    count = state.key_count;

    while (index > 0 && key < static_cast<LibVectorCurveTrackKey*>(key_array)[index].value.w)
    {
        index--;
    }

    index = clamp_low(index, 0);

    while ((next = index + 1) < count && !(key < static_cast<LibVectorCurveTrackKey*>(key_array)[next].value.w))
    {
        index++;
    }

    if (index >= count - 1)
    {
        *lower = count - 2;
        *upper = count - 1;
    }
    else
    {
        *lower = index;
        *upper = index + 1;
    }

    state.search_index = index;
    return 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_context", func_002D7820);

void func_002D78D0(FieldSequenceState40* object)
{
    object->keys = 0;
    object->state.before_mode = 1;
    object->state.after_mode = 1;
    object->state.key_capacity = 0;
    object->state.key_count = 0;
    object->state.search_index = -1;
    object->state.cycle_count = 0;
    object->state.segment_lower = -1;
    object->state.segment_upper = -1;
    object->state.extends_segment = 0;
    object->state.external_keys = 0;
}

/**
 * @brief Bind external 48-byte records and cache their first-to-last key span.
 * @param count Positive entry count representable in the receiver count fields.
 * @param keys External storage containing the specified number of entries.
 */
void LibVectorCurveTrackBase::bind_keys(s32 count, void* keys)
{
    s32 last_index = count - 1;
    LibVectorCurveTrackKey* last;
    state.external_keys = 1;
    key_array = static_cast<LibVectorCurveTrackKey*>(keys);
    state.key_capacity = count;
    state.key_count = count;
    last = static_cast<LibVectorCurveTrackKey*>(key_array) + last_index;
    state.span = last->value.w - static_cast<LibVectorCurveTrackKey*>(key_array)[0].value.w;
}

void func_002D79B0(FieldSequenceState40* object, u8 mode)
{
    object->state.before_mode = mode;
    object->state.extends_segment = object->state.before_mode == LIB_TRACK_END_EXTEND_SEGMENT || object->state.after_mode == LIB_TRACK_END_EXTEND_SEGMENT;
}

void func_002D7A10(FieldSequenceState40* object, u8 mode)
{
    object->state.after_mode = mode;
    object->state.extends_segment = object->state.before_mode == LIB_TRACK_END_EXTEND_SEGMENT || object->state.after_mode == LIB_TRACK_END_EXTEND_SEGMENT;
}

s32 func_002D7A70(const FieldSequenceState40* object)
{
    return object->state.cycle_count;
}

s16 func_002D7A80(const FieldSequenceState40* object)
{
    return object->state.key_count;
}

s32 func_002D7A90(void* object)
{
    return 0;
}

s32 func_002D7AA0(void* object)
{
    return 0;
}

s32 func_002D7AB0(void* object)
{
    return 0;
}

void func_002D7AC0(void* object)
{
}

/** Find a key in the receiver's fixed-size entry array. */
/** Find a key in the receiver's fixed-size entry array. */
s32 func_002D7AD0(void* object, float key)
{
    FloatKeyScanOwner_text_002D55D0_30* receiver = static_cast<FloatKeyScanOwner_text_002D55D0_30*>(object);
    s16 count = receiver->count48;
    s32 index;

    for (index = 0; index < count; index++)
    {
        if (key == receiver->entries[index].key0c)
        {
            return 1;
        }
    }

    return 0;
}

void func_002D7B20(FieldWords002D7B20* object)
{
    object->words[0] = 0;
    object->words[1] = 0;
    object->words[2] = 0;
    object->words[3] = 0;
}

float func_002D7B40(const FieldFloatValueSequence48* object)
{
    if (object->count < 2)
    {
        return 0.0f;
    }

    s32 lastIndex = object->count - 1;
    const FieldFloatValueEntry48* last = object->entries + lastIndex;
    return last->value - object->entries[0].value;
}

/**
 * @brief Read the vector value associated with the first exactly equal key.
 * @param key Key to find.
 * @return Associated value, or a zero vector when no key matches.
 */
FieldVec4A LibVectorCurveTrackBase::find_key_value(float key)
{
    s32 index;

    for (index = 0; index < state.key_count; index++)
    {
        if (key == static_cast<LibVectorCurveTrackKey*>(key_array)[index].value.w)
        {
            LibVectorCurveTrackKey* entry = static_cast<LibVectorCurveTrackKey*>(key_array) + index;
            return *reinterpret_cast<const FieldVec4A*>(entry);
        }
    }

    return FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_context", func_002D7C00);

/**
 * @brief Adjust a scalar key by whole spans determined from the endpoint records.
 * @param key Scalar key whose normalized span quotient must fit in a signed word.
 * @return Key minus the computed number of endpoint spans, or the key for zero spans.
 */
float LibVectorCurveTrackBase::wrap_key(float key) const
{
    s32 last_index = state.key_count - 1;
    LibVectorCurveTrackKey* entries = static_cast<LibVectorCurveTrackKey*>(key_array);
    LibVectorCurveTrackKey* last = entries + last_index;
    float first = entries[0].value.w;
    float span = last->value.w - first;
    float quotient = (key - first) / span;
    s32 periods;

    if (quotient < 0.0f)
    {
        quotient -= 1.0f;
    }

    periods = quotient;

    if (periods != 0)
    {
        return key - (float)periods * span;
    }

    return key;
}

void* func_002D7CF0(const FieldPointerAt04* object)
{
    return object->unk04;
}

/**
 * @brief Release owned keyframe storage and clear the keyframe pointer.
 */
void FieldHermiteVectorTrackBase::free_keys()
{
    if (!state.external_keys)
    {
        delete[] static_cast<FieldHermiteVectorKey*>(keys);
    }

    keys = 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_context", func_002D7D50);

/** 8-byte packed keyframe of FieldPackedQuaternionTrackBase: three halfword values and a halfword key. */
struct FieldPackedQuaternionKey
{
    /**
     * @brief Copy the values and key.
     * @param entry Entry to copy.
     * @return This entry.
     */
    FieldPackedQuaternionKey& operator=(const FieldPackedQuaternionKey& entry)
    {
        values[0] = entry.values[0];
        values[1] = entry.values[1];
        values[2] = entry.values[2];
        key = entry.key;
        return *this;
    }

    s16 values[3];
    s16 key;
};

/**
 * @brief Release owned keyframe storage and clear the keyframe pointer.
 */
void FieldPackedQuaternionTrackBase::free_keys()
{
    if (!state.external_keys)
    {
        delete[] static_cast<FieldPackedQuaternionKey*>(keys);
    }

    keys = 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_context", func_002D7E50);

/**
 * @brief Mark a track's pool slot as free.
 * @param pool Pool that owns the track.
 * @param track Track to release.
 */
void field_hermite_vector_track_pool_free(LibTrackPool<FieldPooledHermiteVectorTrack>* pool, FieldPooledHermiteVectorTrack* track)
{
    pool->free(track);
}

FieldPackedQuaternionTrackBase::FieldPackedQuaternionTrackBase()
{
    state.pooled = false;
    reset();
}

/** @brief Clear the pooled flag and reset the keyframe state. */
FieldHermiteTrackBase::FieldHermiteTrackBase()
{
    pooled = false;
    reset();
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_context", func_002D7FD0);

void* func_002D80B0(void* object)
{
    return object;
}

FieldHermiteVectorTrackBase::FieldHermiteVectorTrackBase()
{
    state.pooled = false;
    reset();
}

FieldFloatQuaternionTrackBase::FieldFloatQuaternionTrackBase()
{
    state.pooled = false;
    reset();
}

/**
 * @brief Wrap a key by whole spans between the first and last keys.
 * @param key Key position.
 * @return Wrapped key.
 */
float LibWordTrackBase::wrap_key(float key) const
{
    s32 last_index = state.key_count - 1;
    float first = key_array[0].key;
    float span = key_array[last_index].key - first;
    float position = (key - first) / span;
    s32 cycles;

    if (position < 0.0f)
    {
        position -= 1.0f;
    }

    cycles = (s32)position;

    if (cycles != 0)
    {
        return key - cycles * span;
    }

    return key;
}

/**
 * @brief Read the value associated with the first exactly equal key.
 * @param key Key to find.
 * @return Associated value, or zero when no key matches.
 */
float LibFloatTrackBase::find_key_value(float key)
{
    s32 index;

    for (index = 0; index < state.key_count; index++)
    {
        if (key == key_array[index].key)
        {
            LibFloatTrackKey* entry = key_array + index;
            return entry->value;
        }
    }

    return 0.0f;
}

float func_002D8290(const FieldFloatValueSequence18* object)
{
    if (object->count < 2)
    {
        return 0.0f;
    }

    s32 lastIndex = object->count - 1;
    const FieldFloatValueEntry8* last = object->entries + lastIndex;
    return last->value - object->entries[0].value;
}

/** Find a key in the receiver's fixed-size entry array. */
/** Find a key in the receiver's fixed-size entry array. */
s32 func_002D82E0(void* object, float key)
{
    FloatKeyScanOwner_text_002D55D0_08* receiver = static_cast<FloatKeyScanOwner_text_002D55D0_08*>(object);
    s16 count = receiver->count18;
    s32 index;

    for (index = 0; index < count; index++)
    {
        if (key == receiver->entries[index].key00)
        {
            return 1;
        }
    }

    return 0;
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x70.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_002D8330(void* object)
{
    ((FieldCallbackDispatch70*)object)->slot70();
}

void func_002D8360(void* object)
{
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x6C.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_002D8370(void* object)
{
    ((FieldCallbackDispatch70*)object)->slot6c();
}

s32 func_002D83A0(void* object)
{
    return 0;
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x68.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_002D83B0(void* object)
{
    ((FieldCallbackDispatch70*)object)->slot68();
}

s32 func_002D83E0(void* object)
{
    return 0;
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x64.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_002D83F0(void* object)
{
    ((FieldCallbackDispatch70*)object)->slot64();
}

s32 func_002D8420(void* object)
{
    return 0;
}

void func_002D8430(FieldFloatSequenceState24* object, s32 count, FieldFloatValueEntry8* entries)
{
    object->flags23_1 = 1;
    object->entries = entries;
    object->count1a = count;
    object->count18 = count;
    const FieldFloatValueEntry8* last = object->entries + (count - 1);
    object->range14 = last->value - object->entries[0].value;
}

FieldFloatTrackBase::FieldFloatTrackBase()
{
    state.pooled = false;
    reset();
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x70.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_002D84F0(void* object)
{
    ((FieldCallbackDispatch70*)object)->slot70();
}

void func_002D8520(void* object)
{
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x6C.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_002D8530(void* object)
{
    ((FieldCallbackDispatch70*)object)->slot6c();
}

s32 func_002D8560(void* object)
{
    return 0;
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x68.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_002D8570(void* object)
{
    ((FieldCallbackDispatch70*)object)->slot68();
}

s32 func_002D85A0(void* object)
{
    return 0;
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x64.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_002D85B0(void* object)
{
    ((FieldCallbackDispatch70*)object)->slot64();
}

s32 func_002D85E0(void* object)
{
    return 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_context", func_002D85F0);

void* func_002D86C0(void* object)
{
    return object;
}

FieldVectorTrackBase::FieldVectorTrackBase()
{
    state.pooled = false;
    reset();
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_context", wrap_key__29FieldSlerpQuaternionTrackBaseCFf);

/**
 * @brief Return the value of the first keyframe at exactly a key.
 * @param key Key to find.
 * @return Keyframe value, or a zero vector when no key matches.
 */
FieldVec4A FieldSlerpQuaternionTrackBase::find_value(float key)
{
    s32 index;

    for (index = 0; index < state.key_count; index++)
    {
        if (key == static_cast<const FieldSlerpQuaternionKey*>(keys)[index].key)
        {
            const FieldSlerpQuaternionKey* entry = static_cast<const FieldSlerpQuaternionKey*>(keys) + index;
            return *reinterpret_cast<const FieldVec4A*>(&entry->value);
        }
    }

    return FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
}

float func_002D8830(const FieldFloatValueSequence38* object)
{
    if (object->count < 2)
    {
        return 0.0f;
    }

    s32 lastIndex = object->count - 1;
    const FieldFloatValueEntry32* last = object->entries + lastIndex;
    return last->value - object->entries[0].value;
}

/** Find a key in the receiver's fixed-size entry array. */
/** Find a key in the receiver's fixed-size entry array. */
s32 func_002D8880(void* object, float key)
{
    FloatKeyScanOwner_text_002D55D0_20* receiver = static_cast<FloatKeyScanOwner_text_002D55D0_20*>(object);
    s16 count = receiver->count38;
    s32 index;

    for (index = 0; index < count; index++)
    {
        if (key == receiver->entries[index].key00)
        {
            return 1;
        }
    }

    return 0;
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x70.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_002D88D0(void* object)
{
    ((FieldCallbackDispatch70*)object)->slot70();
}

void func_002D8900(void* object)
{
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x6C.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_002D8910(void* object)
{
    ((FieldCallbackDispatch70*)object)->slot6c();
}

s32 func_002D8940(void* object)
{
    return 0;
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x68.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_002D8950(void* object)
{
    ((FieldCallbackDispatch70*)object)->slot68();
}

s32 func_002D8980(void* object)
{
    return 0;
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x64.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_002D8990(void* object)
{
    ((FieldCallbackDispatch70*)object)->slot64();
}

s32 func_002D89C0(void* object)
{
    return 0;
}

void func_002D89D0(FieldFloatSequenceState44* object, s32 count, FieldFloatValueEntry32* entries)
{
    object->flags43_1 = 1;
    object->entries = entries;
    object->count3a = count;
    object->count38 = count;
    const FieldFloatValueEntry32* last = object->entries + (count - 1);
    object->range34 = last->value - object->entries[0].value;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_context", func_002D8A20);

void* func_002D8AF0(void* object)
{
    return object;
}

FieldSlerpQuaternionTrackBase::FieldSlerpQuaternionTrackBase()
{
    state.pooled = false;
    reset();
}

FieldQuaternionCurveTrackBase::FieldQuaternionCurveTrackBase()
{
    state.pooled = false;
    reset();
}

/**
 * @brief Store a single keyframe in the cached vectors.
 * @param value Keyframe value.
 * @param in_tangent Tangent arriving at the key.
 * @param out_tangent Tangent leaving the key.
 * @param key Key, stored in the value's fourth component.
 */
void LibVectorCurveTrack::set_single_curve_key(const FieldVec4A* value, const FieldVec4A* in_tangent, const FieldVec4A* out_tangent, float key)
{
    set_before_mode(LIB_TRACK_END_USE_PRE_START_KEY);
    single_key.value = *value;
    single_key.in_tangent = *in_tangent;
    single_key.out_tangent = *out_tangent;
    single_key.value.w = key;
}

/**
 * @brief Insert a keyframe at an index.
 * @param index Keyframe index.
 * @param key Sort key.
 * @param value Keyframe value.
 * @param in_tangent Tangent arriving at the key.
 * @param out_tangent Tangent leaving the key.
 * @return Nonzero when the keyframe was stored.
 */
s32 LibVectorCurveTrack::insert_curve_key(s32 index, float key, const FieldVec4A* value, const FieldVec4A* in_tangent, const FieldVec4A* out_tangent)
{
    s32 count;
    s32 i;

    if (key_array == 0)
    {
        return 0;
    }

    count = state.key_count;

    if (index >= count)
    {
        return 0;
    }

    if (count >= state.key_capacity)
    {
        return 0;
    }

    for (i = count; i > index; i--)
    {
        static_cast<LibVectorCurveTrackKey*>(key_array)[i] = static_cast<LibVectorCurveTrackKey*>(key_array)[i - 1];
    }

    static_cast<LibVectorCurveTrackKey*>(key_array)[index].value = *value;
    static_cast<LibVectorCurveTrackKey*>(key_array)[index].in_tangent = *in_tangent;
    static_cast<LibVectorCurveTrackKey*>(key_array)[index].out_tangent = *out_tangent;
    static_cast<LibVectorCurveTrackKey*>(key_array)[index].value.w = key;

    if (index == state.key_count - 1)
    {
        state.span = key - static_cast<LibVectorCurveTrackKey*>(key_array)[0].value.w;
    }

    state.key_count++;
    return 1;
}

void FieldFloatKeyTrack::add_key_impl(const float* value, float key)
{
    set_before_mode(6);
    single_key.value = *value;
    single_key.key = key;
}

s32 FieldFloatKeyTrack::read_key(s32 index, float* key, float* value, float* first, float* second) const
{
    if (keys == 0)
    {
        return 0;
    }

    if (index >= state.key_capacity)
    {
        return 0;
    }

    if (key)
    {
        *key = keys[index].key;
    }

    if (value)
    {
        const FieldFloatKey* entries = keys;
        *value = entries[index].value;
    }

    return 1;
}

s32 FieldFloatKeyTrack::insert_key_impl(s32 index, float key, const float* value)
{
    s32 count;
    s32 i;

    if (keys == 0)
    {
        return 0;
    }

    count = state.key_count;

    if (index >= count)
    {
        return 0;
    }

    if (count >= state.key_capacity)
    {
        return 0;
    }

    for (i = count; i > index; i--)
    {
        keys[i] = keys[i - 1];
    }

    FieldFloatKey* entries = keys;
    entries[index].value = *value;
    keys[index].key = key;

    if (index == state.key_count - 1)
    {
        state.span = key - keys[0].key;
    }

    state.segment_lower = -1;
    state.segment_upper = -1;
    state.key_count++;
    return 1;
}

s32 FieldFloatKeyTrack::set_key_impl(s32 index, float key, const float* value)
{
    if (keys == 0)
    {
        return 0;
    }

    if (index >= state.key_capacity)
    {
        return 0;
    }

    FieldFloatKey* entries = keys;
    entries[index].value = *value;
    keys[index].key = key;

    if (index == state.key_count - 1)
    {
        state.span = key - keys[0].key;
    }

    state.segment_lower = -1;
    state.segment_upper = -1;
    return 1;
}

s32 FieldFloatKeyTrack::append_key_impl(const float* value, float key)
{
    if (keys == 0)
    {
        return 0;
    }

    if (state.key_count >= state.key_capacity)
    {
        return 0;
    }

    FieldFloatKey* entries = keys;
    entries[state.key_count].value = *value;
    keys[state.key_count].key = key;
    state.span = key - keys[0].key;
    state.segment_lower = -1;
    state.segment_upper = -1;
    state.key_count++;
    return 1;
}

void FieldVectorKeyTrack::add_key_impl(const FieldVec4A* value, float key)
{
    set_before_mode(6);
    single_key = *value;
    single_key.w = key;
}

s32 FieldVectorKeyTrack::insert_key_impl(s32 index, float key, const FieldVec4A* value)
{
    s32 count;
    s32 i;

    if (keys == 0)
    {
        return 0;
    }

    count = state.key_count;

    if (index >= count)
    {
        return 0;
    }

    if (count >= state.key_capacity)
    {
        return 0;
    }

    for (i = count; i > index; i--)
    {
        static_cast<FieldVectorKey*>(keys)[i] = static_cast<FieldVectorKey*>(keys)[i - 1];
    }

    static_cast<FieldVectorKey*>(keys)[index].value = *value;
    static_cast<FieldVectorKey*>(keys)[index].value.w = key;

    if (index == state.key_count - 1)
    {
        state.span = key - static_cast<FieldVectorKey*>(keys)[0].value.w;
    }

    state.segment_lower = -1;
    state.segment_upper = -1;
    state.key_count++;
    return 1;
}

void FieldSlerpQuaternionKeyTrack::add_key_impl(const FieldVec4A* value, float key)
{
    set_before_mode(6);
    single_value = *value;
    single_key = key;
}

s32 FieldSlerpQuaternionKeyTrack::read_key(s32 index, float* key, FieldVec4B* value, FieldVec4B* first, FieldVec4B* second) const
{
    if (keys == 0)
    {
        return 0;
    }

    if (index >= state.key_capacity)
    {
        return 0;
    }

    if (key)
    {
        *key = static_cast<const FieldSlerpQuaternionKey*>(keys)[index].key;
    }

    if (value)
    {
        *value = static_cast<const FieldSlerpQuaternionKey*>(keys)[index].value;
    }

    return 1;
}

s32 FieldSlerpQuaternionKeyTrack::insert_key_impl(s32 index, float key, const FieldVec4A* value)
{
    s32 count;
    s32 i;

    if (keys == 0)
    {
        return 0;
    }

    count = state.key_count;

    if (index >= count)
    {
        return 0;
    }

    if (count >= state.key_capacity)
    {
        return 0;
    }

    for (i = count; i > index; i--)
    {
        static_cast<FieldSlerpQuaternionKey*>(keys)[i] = static_cast<FieldSlerpQuaternionKey*>(keys)[i - 1];
    }

    static_cast<FieldSlerpQuaternionKey*>(keys)[index].value = *value;
    static_cast<FieldSlerpQuaternionKey*>(keys)[index].key = key;

    if (index == state.key_count - 1)
    {
        state.span = key - static_cast<FieldSlerpQuaternionKey*>(keys)[0].key;
    }

    state.segment_lower = -1;
    state.segment_upper = -1;
    state.key_count++;
    return 1;
}

s32 FieldSlerpQuaternionKeyTrack::set_key_impl(s32 index, float key, const FieldVec4A* value)
{
    if (keys == 0)
    {
        return 0;
    }

    if (index >= state.key_capacity)
    {
        return 0;
    }

    static_cast<FieldSlerpQuaternionKey*>(keys)[index].value = *value;
    static_cast<FieldSlerpQuaternionKey*>(keys)[index].key = key;

    if (index == state.key_count - 1)
    {
        state.span = key - static_cast<FieldSlerpQuaternionKey*>(keys)[0].key;
    }

    state.segment_lower = -1;
    state.segment_upper = -1;
    return 1;
}

s32 FieldSlerpQuaternionKeyTrack::append_key_impl(const FieldVec4A* value, float key)
{
    if (keys == 0)
    {
        return 0;
    }

    if (state.key_count >= state.key_capacity)
    {
        return 0;
    }

    static_cast<FieldSlerpQuaternionKey*>(keys)[state.key_count].value = *value;
    static_cast<FieldSlerpQuaternionKey*>(keys)[state.key_count].key = key;
    state.span = key - static_cast<FieldSlerpQuaternionKey*>(keys)[0].key;
    state.segment_lower = -1;
    state.segment_upper = -1;
    state.key_count++;
    return 1;
}

void FieldFloatTrack::add_zero_key()
{
    float zero = 0.0f;
    add_key_impl(&zero, 0.0f);
    set_before_mode(1);
}

/**
 * @brief Evaluate the track at a key and cache the value and its change per second.
 * @param key Evaluation key.
 * @return Evaluated value.
 */
float FieldFloatTrack::evaluate(float key)
{
    s32 lower;
    s32 upper;
    float wrapped_key;
    float result;
    u8 extrapolate;

    if (!keys || !state.key_count)
    {
        return 0.0f;
    }

    if (state.search_index >= state.key_capacity)
    {
        state.search_index = 0;
    }

    if (state.key_count == 1 && (!(key < keys[0].key) || state.before_mode != LIB_TRACK_END_USE_PRE_START_KEY))
    {
        return keys[0].value;
    }

    if (key < keys[0].key && state.before_mode == LIB_TRACK_END_USE_PRE_START_KEY)
    {
        upper = 0;
        wrapped_key = key;
        lower = -1;
    }
    else
    {
        wrapped_key = fold_key(key);

        if (state.before_mode == LIB_TRACK_END_HOLD && state.cycle_count < 0)
        {
            return keys[0].value;
        }

        if (state.after_mode == LIB_TRACK_END_HOLD && state.cycle_count > 0)
        {
            return keys[state.key_count - 1].value;
        }

        extrapolate = find_segment(wrapped_key, &lower, &upper);

        if (extrapolate)
        {
            wrapped_key = key;
        }
    }

    if (state.segment_lower != lower || state.segment_upper != upper)
    {
        state.segment_lower = lower;
        state.segment_upper = upper;
        FieldFloatKey* first = lower >= 0 ? keys + lower : &single_key;
        history.sample_count = 0;
        history.next_index = 0;
        history.unk08 = 0;
        history.unk0c = 0;
        history.add_sample(first->key, first->value);
        s32 last = state.key_count - 1;
        // Keep a separate index for the upper key to preserve register allocation.
        s32 upper_index = upper;

        if (upper_index == last && ((!(key < keys[0].key) && state.after_mode == LIB_TRACK_END_CYCLE_TO_FIRST) ||
            (key < keys[0].key && state.before_mode == LIB_TRACK_END_CYCLE_TO_FIRST)))
        {
            FieldFloatKey* entries = keys;
            history.add_sample(entries[upper_index].key, entries[0].value);
        }
        else if (lower < upper_index)
        {
            FieldFloatKey* second = keys + upper_index;
            history.add_sample(second->key, second->value);
        }
        else
        {
            history.add_sample(keys[last].key, keys[upper_index].value);
        }
    }

    result = history.sample(wrapped_key);

    if ((state.before_mode == LIB_TRACK_END_OFFSET_CYCLE && state.cycle_count < 0) ||
        (state.after_mode == LIB_TRACK_END_OFFSET_CYCLE && state.cycle_count > 0))
    {
        float delta = keys[state.key_count - 1].value - keys[0].value;
        result += delta * state.cycle_count;
    }

    rate = (result - last_value) / g_frame_ticks;
    last_value = result;
    return result;
}

void FieldVectorTrack::add_zero_key()
{
    FieldVec4A zero(0.0f, 0.0f, 0.0f, 0.0f);
    add_key_impl(&zero, 0.0f);
    set_before_mode(1);
}

/** Set the low packed mode at 0x22 and record whether either mode equals four. */
void func_002D9960(void* object, u8 mode)
{
    PackedModesOwner* receiver = static_cast<PackedModesOwner*>(object);
    receiver->at22.lowMode = mode;
    receiver->at22.hasModeFour = receiver->at22.lowMode == 4 || receiver->at22.highMode == 4;
}

/** Set the low packed mode at 0x42 and record whether either mode equals four. */
void func_002D99C0(void* object, u8 mode)
{
    PackedModesOwner* receiver = static_cast<PackedModesOwner*>(object);
    receiver->at42.lowMode = mode;
    receiver->at42.hasModeFour = receiver->at42.lowMode == 4 || receiver->at42.highMode == 4;
}

/** Set the low packed mode at 0x52 and record whether either mode equals four. */
void func_002D9A20(void* object, u8 mode)
{
    PackedModesOwner* receiver = static_cast<PackedModesOwner*>(object);
    receiver->at52.lowMode = mode;
    receiver->at52.hasModeFour = receiver->at52.lowMode == 4 || receiver->at52.highMode == 4;
}

/**
 * @brief Store a value and key in the two-entry history and count it, up to two.
 * @param key Key to store.
 * @param value Value to store.
 */
void FieldQuaternionHistory::push_sample(float key, const FieldVec4A* value)
{
    values[next_index] = *value;
    keys[next_index] = key;

    if (++next_index >= 2)
    {
        next_index = 0;
    }

    if (++sample_count > 2)
    {
        sample_count = 2;
    }
}

/**
 * @brief Store a value and key in the two-entry history and count it, up to two.
 * @param value Value to store.
 * @param key Key to store.
 */
void LibLinearFloatHistory::push_sample(const float* value, float key)
{
    values[next_index] = *value;
    keys[next_index] = key;

    if (++next_index >= 2)
    {
        next_index = 0;
    }

    if (++sample_count > 2)
    {
        sample_count = 2;
    }
}

void func_002D9B80(void* object)
{
}

void func_002D9B90(void* object)
{
}

void func_002D9BA0(void* object)
{
}

/**
 * @brief Reset 48-byte record storage, counts, packed controls, and cached indices.
 */
void LibVectorCurveTrackBase::reset_state()
{
    static_cast<LibVectorCurveTrackKey*>(key_array) = 0;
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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_context", func_002D9C40);

/**
 * @brief Bind external 48-byte records and cache their first-to-last key span.
 * @param count Positive entry count representable in the receiver count fields.
 * @param keys External storage containing the specified number of entries.
 */
void LibQuaternionCurveTrackBase::bind_keys(s32 count, void* keys)
{
    s32 last_index = count - 1;
    LibQuaternionCurveTrackKey* last;
    state.external_keys = 1;
    key_array = static_cast<LibQuaternionCurveTrackKey*>(keys);
    state.key_capacity = count;
    state.key_count = count;
    last = key_array + last_index;
    state.span = last->key - key_array[0].key;
}

/** Set the high packed mode at 0x52 and record whether either mode equals four. */
void func_002D9D70(void* object, u8 mode)
{
    PackedModesOwner* receiver = static_cast<PackedModesOwner*>(object);
    receiver->at52.highMode = mode;
    receiver->at52.hasModeFour = receiver->at52.lowMode == 4 || receiver->at52.highMode == 4;
}

s32 func_002D9DD0(const FieldSequenceState40* object)
{
    return object->state.cycle_count;
}

s16 func_002D9DE0(const FieldSequenceState40* object)
{
    return object->state.key_count;
}

s32 func_002D9DF0(void* object)
{
    return 0;
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x64.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_002D9E00(void* object)
{
    ((FieldCallbackDispatch70*)object)->slot64();
}

s32 func_002D9E30(void* object)
{
    return 0;
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x68.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_002D9E40(void* object)
{
    ((FieldCallbackDispatch70*)object)->slot68();
}

s32 func_002D9E70(void* object)
{
    return 0;
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x6C.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_002D9E80(void* object)
{
    ((FieldCallbackDispatch70*)object)->slot6c();
}

void func_002D9EB0(void* object)
{
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x70.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_002D9EC0(void* object)
{
    ((FieldCallbackDispatch70*)object)->slot70();
}

/** Find a key in the receiver's fixed-size entry array. */
/** Find a key in the receiver's fixed-size entry array. */
s32 func_002D9EF0(void* object, float key)
{
    FloatKeyScanOwner_text_002D55D0_30* receiver = static_cast<FloatKeyScanOwner_text_002D55D0_30*>(object);
    s16 count = receiver->count48;
    s32 index;

    for (index = 0; index < count; index++)
    {
        if (key == receiver->entries[index].key00)
        {
            return 1;
        }
    }

    return 0;
}

void func_002D9F40(FieldWords002D9F40* object)
{
    object->words[0] = 0;
    object->words[1] = 0;
    object->words[2] = 0;
    object->words[3] = 0;
}

float func_002D9F60(const FieldFloatFirstSequence48* object)
{
    if (object->count < 2)
    {
        return 0.0f;
    }

    s32 lastIndex = object->count - 1;
    const FieldFloatFirstEntry48* last = object->entries + lastIndex;
    return last->value - object->entries[0].value;
}

/**
 * @brief Read the vector value associated with the first exactly equal key.
 * @param key Key to find.
 * @return Associated value, or a zero vector when no key matches.
 */
FieldVec4A LibQuaternionCurveTrackBase::find_key_value(float key)
{
    s32 index;

    for (index = 0; index < state.key_count; index++)
    {
        if (key == key_array[index].key)
        {
            LibQuaternionCurveTrackKey* entry = key_array + index;
            return *reinterpret_cast<const FieldVec4A*>(&entry->value);
        }
    }

    return FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_context", func_002DA020);

/**
 * @brief Adjust a scalar key by whole spans determined from the endpoint records.
 * @param key Scalar key whose normalized span quotient must fit in a signed word.
 * @return Key minus the computed number of endpoint spans, or the key for zero spans.
 */
float LibQuaternionCurveTrackBase::wrap_key(float key) const
{
    s32 last_index = state.key_count - 1;
    LibQuaternionCurveTrackKey* entries = key_array;
    LibQuaternionCurveTrackKey* last = entries + last_index;
    float first = entries[0].key;
    float span = last->key - first;
    float quotient = (key - first) / span;
    s32 periods;

    if (quotient < 0.0f)
    {
        quotient -= 1.0f;
    }

    periods = quotient;

    if (periods != 0)
    {
        return key - (float)periods * span;
    }

    return key;
}

void* func_002DA110(const FieldPointerAt04* object)
{
    return object->unk04;
}

/**
 * @brief Wrap a key across the span and store its signed cycle count.
 * @param key Key position.
 * @return Wrapped key, reflected on odd ping-pong cycles.
 */
float LibWordTrackBase::update_cycle_count(float key)
{
    float first = key_array[0].key;
    float quotient = (key - first) / state.span;

    if (key < first)
    {
        quotient -= 1.0f;
    }

    state.cycle_count = quotient;

    if (state.cycle_count)
    {
        float result = key - (float)state.cycle_count * state.span;

        if ((state.before_mode == LIB_TRACK_END_PING_PONG && state.cycle_count < 0) ||
            (state.after_mode == LIB_TRACK_END_PING_PONG && state.cycle_count > 0))
        {
            s32 last_index = state.key_count - 1;
            LibWordTrackKey* last_entry = key_array + last_index;
            float last = last_entry->key;

            if (state.cycle_count & 1)
            {
                result = first + (last - result);
            }
        }

        return result;
    }

    return key;
}

/**
 * @brief Find the keys around a position, starting from the cached search index.
 * @param key Key position.
 * @param lower Receives the lower key index.
 * @param upper Receives the upper key index.
 * @return One when an end mode extends the first or last segment, otherwise zero.
 */
u8 LibWordTrackBase::find_surrounding_keys(float key, s32* lower, s32* upper)
{
    s32 index;
    s32 count;
    s32 next;

    if (state.extends_segment)
    {
        if (state.before_mode == LIB_TRACK_END_EXTEND_SEGMENT && state.cycle_count < 0)
        {
            *lower = 0;
            *upper = 1;
            state.search_index = 0;
            return 1;
        }

        if (state.after_mode == LIB_TRACK_END_EXTEND_SEGMENT && state.cycle_count > 0)
        {
            *lower = state.key_count - 2;
            *upper = state.key_count - 1;
            state.search_index = state.key_count - 2;
            return 1;
        }
    }

    index = state.search_index;
    count = state.key_count;

    while (index > 0 && key < key_array[index].key)
    {
        index--;
    }

    index = clamp_low(index, 0);

    while ((next = index + 1) < count && !(key < key_array[next].key))
    {
        index++;
    }

    if (index >= count - 1)
    {
        *lower = count - 2;
        *upper = count - 1;
    }
    else
    {
        *lower = index;
        *upper = index + 1;
    }

    state.search_index = index;
    return 0;
}

/** @brief Reset the sequence: no keys, both end modes cycling, the search indices cleared. */
void FieldFloatQuaternionTrackBase::reset()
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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_context", func_002DA3F0);

/** Set the high packed mode at 0x42 and record whether either mode equals four. */
void func_002DA4C0(void* object, u8 mode)
{
    PackedModesOwner* receiver = static_cast<PackedModesOwner*>(object);
    receiver->at42.highMode = mode;
    receiver->at42.hasModeFour = receiver->at42.lowMode == 4 || receiver->at42.highMode == 4;
}

u32 func_002DA520(const FieldWordAt30* object)
{
    return object->unk30;
}

s16 func_002DA530(const FieldSignedHalfAt38* object)
{
    return object->unk38;
}

s32 func_002DA540(void* object)
{
    return 0;
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x64.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_002DA550(void* object)
{
    ((FieldCallbackDispatch70*)object)->slot64();
}

s32 func_002DA580(void* object)
{
    return 0;
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x68.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_002DA590(void* object)
{
    ((FieldCallbackDispatch70*)object)->slot68();
}

s32 func_002DA5C0(void* object)
{
    return 0;
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x6C.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_002DA5D0(void* object)
{
    ((FieldCallbackDispatch70*)object)->slot6c();
}

void func_002DA600(void* object)
{
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x70.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_002DA610(void* object)
{
    ((FieldCallbackDispatch70*)object)->slot70();
}

void func_002DA640(FieldWords002DA640* object)
{
    object->words[0] = 0;
    object->words[1] = 0;
    object->words[2] = 0;
    object->words[3] = 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_context", func_002DA660);

void* func_002DA6B0(const FieldPointerAt04* object)
{
    return object->unk04;
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x64.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_002DA6C0(void* object)
{
    ((FieldCallbackDispatch70*)object)->slot64();
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x68.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_002DA6F0(void* object)
{
    ((FieldCallbackDispatch70*)object)->slot68();
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x6C.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_002DA720(void* object)
{
    ((FieldCallbackDispatch70*)object)->slot6c();
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x70.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_002DA750(void* object)
{
    ((FieldCallbackDispatch70*)object)->slot70();
}

/** @brief Reset the keys, counts, modes and cached indices. */
void LibWordTrackBase::reset_state()
{
    key_array = 0;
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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_context", func_002DA810);

/**
 * @brief Bind an external keyframe array and cache its first-to-last key span.
 * @param count Keyframe count.
 * @param keys External keyframe storage.
 */
void LibQuaternionTrackBase::bind_keys(s32 count, void* keys)
{
    s32 last_index = count - 1;
    LibQuaternionTrackKey* last;
    state.external_keys = 1;
    key_array = static_cast<LibQuaternionTrackKey*>(keys);
    state.key_capacity = count;
    state.key_count = count;
    last = key_array + last_index;
    state.span = (float)last->key - (float)key_array[0].key;
}

/** Set the high packed mode at 0x22 and record whether either mode equals four. */
void func_002DA940(void* object, u8 mode)
{
    PackedModesOwner* receiver = static_cast<PackedModesOwner*>(object);
    receiver->at22.highMode = mode;
    receiver->at22.hasModeFour = receiver->at22.lowMode == 4 || receiver->at22.highMode == 4;
}

s32 func_002DA9A0(const FieldWordAt10* object)
{
    return object->unk10;
}

s16 func_002DA9B0(const FieldSignedHalfAt18* object)
{
    return object->unk18;
}

s32 func_002DA9C0(void* object)
{
    return 0;
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x64.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_002DA9D0(void* object)
{
    ((FieldCallbackDispatch70*)object)->slot64();
}

s32 func_002DAA00(void* object)
{
    return 0;
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x68.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_002DAA10(void* object)
{
    ((FieldCallbackDispatch70*)object)->slot68();
}

s32 func_002DAA40(void* object)
{
    return 0;
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x6C.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_002DAA50(void* object)
{
    ((FieldCallbackDispatch70*)object)->slot6c();
}

void func_002DAA80(void* object)
{
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x70.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_002DAA90(void* object)
{
    ((FieldCallbackDispatch70*)object)->slot70();
}

/**
 * @brief Test whether the track has a keyframe at a key.
 * @param key Key to find.
 * @return One when a keyframe sits at the key, otherwise zero.
 */
s32 LibQuaternionTrackBase::has_key(float key) const
{
    s16 count = state.key_count;
    s32 index;

    for (index = 0; index < count; index++)
    {
        if (key == key_array[index].key)
        {
            return 1;
        }
    }

    return 0;
}

void func_002DAB20(FieldWords002DAB20* object)
{
    object->words[0] = 0;
    object->words[1] = 0;
    object->words[2] = 0;
    object->words[3] = 0;
}

float func_002DAB40(const FieldSignedValueSequence18* object)
{
    if (object->count < 2)
    {
        return 0.0f;
    }

    s32 lastIndex = object->count - 1;
    const FieldSignedValueEntry8* last = object->entries + lastIndex;
    return (float)last->value - (float)object->entries[0].value;
}

/**
 * @brief Read the result pointer back after the copy, as the game does.
 * @param out Result pointer.
 */
static inline void reread_result(FieldVec4A*& out)
{
    // TODO: The game reads the result pointer back through its address after the copy and never uses it. Every
    // non-volatile form I tried gets optimised away, so I'm not sure yet what the original wrote here.
    FieldVec4A* volatile* slot = &out;
    (void)*slot;
}

/**
 * @brief FieldPackedQuaternionTrackBase's field_packed_track_find_value slot: return the value of the keyframe with the supplied key.
 * @param out Receives the keyframe value, or zero when the key is absent.
 * @param track Track to search.
 * @param key Key to find.
 */
void field_packed_track_find_value(FieldVec4A* out, const FieldPackedQuaternionTrackBase* track, float key)
{
    s32 index;

    for (index = 0; index < track->state.key_count; index++)
    {
        const FieldPackedQuaternionKey* entry = static_cast<const FieldPackedQuaternionKey*>(track->keys) + index;

        if (key == entry->key)
        {
            FieldVec4A value;
            vu0_decode_short_quaternion(entry);
            vu0_store_decoded_quaternion(&value);
            *out = value;
            reread_result(out);
            return;
        }
    }

    FieldVec4A* result = out;
    result->x = 0.0f;
    result->y = 0.0f;
    result->z = 0.0f;
    result->w = 0.0f;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_context", func_002DAC90);

/**
 * @brief Wrap a key by whole spans between the first and last keys.
 * @param key Key position.
 * @return Wrapped key.
 */
float LibQuaternionTrackBase::wrap_key(float key) const
{
    s32 last_index = state.key_count - 1;
    LibQuaternionTrackKey* entries = key_array;
    LibQuaternionTrackKey* last = entries + last_index;
    float first = entries[0].key;
    float span = last->key - first;
    float position = (key - first) / span;
    s32 cycles;

    if (position < 0.0f)
    {
        position -= 1.0f;
    }

    cycles = (s32)position;

    if (cycles != 0)
    {
        return key - cycles * span;
    }

    return key;
}

void* func_002DAD80(const FieldPointerAt04* object)
{
    return object->unk04;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_context", wrap_key__29FieldFloatQuaternionTrackBaseCFf);

/**
 * @brief Return the value of the first keyframe at exactly a key.
 * @param key Key to find.
 * @return Keyframe value, or a zero vector when no key matches.
 */
FieldVec4A FieldFloatQuaternionTrackBase::find_value(float key)
{
    s32 index;

    for (index = 0; index < state.key_count; index++)
    {
        if (key == static_cast<const FieldFloatQuaternionKey*>(keys)[index].key)
        {
            const FieldFloatQuaternionKey* entry = static_cast<const FieldFloatQuaternionKey*>(keys) + index;
            return *reinterpret_cast<const FieldVec4A*>(&entry->value);
        }
    }

    return FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
}

float func_002DAE80(const FieldFloatValueSequence38* object)
{
    if (object->count < 2)
    {
        return 0.0f;
    }

    s32 lastIndex = object->count - 1;
    const FieldFloatValueEntry32* last = object->entries + lastIndex;
    return last->value - object->entries[0].value;
}

/** Find a key in the receiver's fixed-size entry array. */
/** Find a key in the receiver's fixed-size entry array. */
s32 func_002DAED0(void* object, float key)
{
    FloatKeyScanOwner_text_002D55D0_20* receiver = static_cast<FloatKeyScanOwner_text_002D55D0_20*>(object);
    s16 count = receiver->count38;
    s32 index;

    for (index = 0; index < count; index++)
    {
        if (key == receiver->entries[index].key00)
        {
            return 1;
        }
    }

    return 0;
}

void func_002DAF20(FieldFloatSequenceState44* object, s32 count, FieldFloatValueEntry32* entries)
{
    object->flags43_1 = 1;
    object->entries = entries;
    object->count3a = count;
    object->count38 = count;
    const FieldFloatValueEntry32* last = object->entries + (count - 1);
    object->range34 = last->value - object->entries[0].value;
}

void* func_002DAF70(void* object)
{
    return object;
}

void* func_002DAF80(void* object)
{
    return object;
}
