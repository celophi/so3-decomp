#include "include_asm.h"
#include "main/resident_data.h"
#include "overlays/1067-00/text_002AE9E0.h"
#include "overlays/1067-00/text_00202240.h"
#include "overlays/1067-00/text_001F9B70.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/lib/battle_setup.h"
#include "overlays/lib/ui_object.h"
#include "overlays/lib/disc_effects.h"
#include "overlays/lib/game_state.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/lib/image_animation.h"
#include "overlays/lib/item_allocation.h"
#include "overlays/lib/lib.h"
#include "overlays/lib/save_data.h"
#include "overlays/lib/tracks.h"
#include "overlays/1067-00/text_001DED80.h"
#include "overlays/1067-00/text_0029E9E0.h"
#include "overlays/lib/emission_vu0.h"
#include "overlays/lib/object_registry.h"
#include "overlays/lib/render_buffer.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/1067-00/text_0028E530.h"
#include "overlays/1067-00/field_loader_state.h"

#include "overlays/1067-00/text_0021FB80.h"
#include "overlays/1067-00/text_00207AF0.h"
#include "overlays/1067-00/text_002D8410.h"
#include "overlays/1067-00/text_002CEAF0.h"
#include "overlays/1067-00/text_002764D0.h"
#include "overlays/1067-00/field_runtime.h"
#include "clamp.h"
#include "vu0.h"

#include "overlays/1067-00/text_0020E4B0.h"
#include "overlays/1067-00/text_0023DC90.h"
#include "overlays/1067-00/text_0024C4B0.h"
#include "overlays/1067-00/text_002541F0.h"
#include "overlays/1067-00/text_00257750.h"
#include "overlays/1067-00/text_0026EE10.h"
#include "overlays/1067-00/text_0027E520.h"
#include "overlays/1067-00/text_002F9C90.h"
#include "sdk/main/libc_guess_0013C948.h"

#include "overlays/1067-00/text_00272360.h"
#include "overlays/lib/shadow_caster.h"
#include "main/packet.h"
#include "sdk/main/libc_guess_00137290.h"
#include "sdk/main/libgraph_0012EAC8.h"
#include "overlays/1067-00/text_0021DB80.h"

#include "overlays/1067-00/text_00291B80.h"
#include "overlays/1067-00/text_002D3BD0.h"
#include "ee.h"
#include "main/sound_set.h"

/** Display interfaces retained by the field display/list manager. */
struct FieldDisplaySlot
{
    u8 unk00[0xAF];
    u8 unkaf;
};

struct FieldDisplayManagerState
{
    u8 unk00[0x4084];
    void* light_list;
    u8 unk4088[0x3DC];
    FieldDisplaySlot* unk4464;
    FieldDisplaySlot* unk4468;
};

extern "C"
{
    extern char g_field_default_name_fayt[];

    extern char g_field_default_name_sophia[];

    extern char g_field_default_name_maria[];

    extern char g_field_default_name_cliff[];

    extern char g_field_default_name_nel[];

    extern char g_field_default_name_albel[];

    extern char g_field_default_name_roger[];

    extern char g_field_default_name_peppita[];

    extern char g_field_default_name_adray[];

    extern char g_field_default_name_mirage[];
}

/** Field variables, flags and character names retained in resource four. */
struct FieldRuntimeState
{
    static void* operator new(u32 size);

    /**
     * @brief Release storage through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);

    /** @brief Clear runtime values and restore the default character names. */
    FieldRuntimeState()
    {
        memset_guess(unk588, 0, sizeof(unk588));
        memset_guess(unkC588, 0, sizeof(unkC588));
        memset_guess(unk04, 0, sizeof(unk04));
        memset_guess(unkC688, 0, sizeof(unkC688));
        field_clear_flags_5000(reinterpret_cast<FieldRuntimeValues*>(this));
        memset_guess(variables, 0, sizeof(variables));
        unkC7A0 = 0;
        unkC7E6 = 0;
        unkC7A4 = 0;
        unkC7E0 = 0x7FFF;
        unkC7E2 = 100;
        unkC7E4 = 100;
        memset_guess(character_names, 0, sizeof(character_names));
        strcpy_guess(character_names[0], g_field_default_name_fayt);
        strcpy_guess(character_names[1], g_field_default_name_sophia);
        strcpy_guess(character_names[2], g_field_default_name_maria);
        strcpy_guess(character_names[3], g_field_default_name_cliff);
        strcpy_guess(character_names[4], g_field_default_name_nel);
        strcpy_guess(character_names[5], g_field_default_name_albel);
        strcpy_guess(character_names[6], g_field_default_name_roger);
        strcpy_guess(character_names[7], g_field_default_name_peppita);
        strcpy_guess(character_names[8], g_field_default_name_adray);
        strcpy_guess(character_names[9], g_field_default_name_mirage);
        memset_guess(unkC7E8, 0, sizeof(unkC7E8));
        memset_guess(unkCF90, 0, sizeof(unkCF90));
        ResidentCheckedRecord* record = reinterpret_cast<ResidentCheckedRecord*>(resident_find_entry(resident_get_entry_table(resident_get_system()), 1));

        if (record != 0)
        {
            field_set_checked_fol(record, 0);
        }
    }

    u32 unk00;
    u8 unk04[0x180];
    u8 flags_5000[4];
    u32 variables[256];
    u8 unk588[0xC000];
    u8 unkC588[0x100];
    u8 unkC688[0x28];
    char character_names[10][24];
    u32 unkC7A0;
    u32 unkC7A4;
    u8 unkC7A8[8];
    FieldVec4B unkC7B0;
    FieldVec4B unkC7C0;
    FieldVec4B unkC7D0;
    s16 unkC7E0;
    s16 unkC7E2;
    s16 unkC7E4;
    u8 unkC7E6;
    u8 unkC7E7;
    u8 unkC7E8[0x7A8];
    u8 unkCF90[0xAC8];
    u8 unkDA58[0x88];
};

extern "C"
{
    extern u32 D_001B659C;

    extern u32 D_001B65A8;

    extern u32 D_001B65B4;

    extern ResidentHeap* D_001B6698;

    extern LibListObject* g_image_registry;

    extern u8 g_scheduler[];

    extern u8 D_36FA80[];

    extern u8 D_3E6880[];

    extern char g_field_default_camera_name[];

}

template <class T>
static inline void field_release_context_object(T*& object);

template <class T>
static inline void field_detach_release_context_object(T*& object);

template <class T>
static inline void field_release_slot_object(T*& object);

static inline void field_delete_render_buffer(LibDrawBuffer*& buffer);

static inline void field_apply_time_step(ResidentContext* context, float step);

/** Prefix of either embedded motion state retained by the context owner. */
struct FieldContextMotion
{
    u8 unk00[8];
    FieldClass15B900* list;
};

/** Partial view of the context's FieldClass152410 and its embedded motion states. */
struct FieldContextOwner14
{
    u8 unk00[0x30];
    FieldContextMotion motion;
    u8 unk3c[0x214];
    FieldContextMotion other_motion;
    u8 unk25c[0xB0];
    FieldListObject* unk30c;
    FieldListObject* unk310;
};

/** Partial view of the FieldClass156B50 retained by the context. */
struct FieldContextOwner20
{
    u8 unk00[0x34];
    u8 unk34_0_3 : 4;
    u8 unk34_4 : 1;
    u8 unk34_5_7 : 3;
};

extern "C" FieldTrackPool<FieldClass159130>* g_vector_curve_track_pool;
extern "C" FieldTrackPool<FieldClass159390>* g_vector_track_pool;

extern "C" void func_002B9090(FieldClass1595D0* track);

extern "C" void func_002B87A0(FieldClass159780* track);

extern "C" void func_002B91F0(FieldTrackPool<FieldClass159130>* pool, FieldClass159130* track);

extern "C" void func_002B91A0(FieldTrackPool<FieldClass159390>* pool, FieldClass159390* track);

extern "C" u8 D_001B6518;

extern "C" u8 D_001B65B0;

extern "C" u32 D_001B61B4;

extern "C" u32 D_001B65AC;

extern "C" u32 D_001B651C;

extern "C" u32 D_001B6548;

extern "C" u8 D_001B6510;

extern "C" u8 D_001B65A0;

extern "C" ResidentDmaQueue* D_001B6610;



extern "C" FieldTrackPool<FieldClass177F70>* g_float_track_pool;

extern "C" FieldTrackPool<FieldClass177C70>* g_float_curve_track_pool;

extern "C" FieldTrackPool<FieldClass177BE0>* g_float_quaternion_track_pool;

extern "C" FieldTrackPool<FieldClass174440>* g_quaternion_curve_track_pool;

extern "C" FieldTrackPool<FieldClass1730F0>* g_quaternion_track_pool;

/** Partial receiver with a float at offset 0x4C. */
struct FieldFloat4CAE9E0
{
    u8 pad[0x4C];
    float value;
};

/**
 * @brief Emit entries through the primary linked emitter.
 * @param position Position transformed when the position flag is set.
 * @param first_offset First offset, transformed when its flag is set.
 * @param second_offset Second offset, transformed when its flag is set.
 * @param color_scale Color multiplier used when its flag is set.
 */
void FieldClass157AF0::emit_primary_entries(const LibVector4* position, const LibVector4* first_offset, const LibVector4* second_offset,
                                            const LibVector4* color_scale)
{
    LibVector4 transformed_position;
    LibVector4 transformed_first;
    LibVector4 transformed_second;
    LibVector4 saved_state[2];
    const LibVector4* position_arg;
    const LibVector4* first_offset_arg;
    const LibVector4* second_offset_arg;
    const LibVector4* color_arg;
    u8 flags = primary_emission_flags;

    if (flags & FIELD_EMISSION_POSITION)
    {
        vu0_transform_emission_point(transform_rows, position, &transformed_position);
        position_arg = &transformed_position;
    }
    else
    {
        position_arg = 0;
    }

    if (flags & FIELD_EMISSION_FIRST_OFFSET)
    {
        vu0_transform_emission_direction(transform_rows, first_offset, &transformed_first);
        first_offset_arg = &transformed_first;
    }
    else
    {
        first_offset_arg = 0;
    }

    if (flags & FIELD_EMISSION_SECOND_OFFSET)
    {
        vu0_transform_emission_direction(transform_rows, second_offset, &transformed_second);
        second_offset_arg = &transformed_second;
    }
    else
    {
        second_offset_arg = 0;
    }

    if (flags & FIELD_EMISSION_COLOR_SCALE)
    {
        color_arg = color_scale;
    }
    else
    {
        color_arg = 0;
    }

    vu0_save_emission_state(saved_state);
    primary_emitter->emit_entries(primary_emission_count, position_arg, first_offset_arg, second_offset_arg, color_arg,
                                         0, 0, 0, 0, 0, 0);
    vu0_reset_emission_state();
    vu0_set_emission_delta(g_frame_seconds);
    vu0_restore_emission_state(saved_state);
}

/**
 * @brief Emit entries through the secondary linked emitter.
 * @param position Position transformed when the position flag is set.
 * @param first_offset First offset, transformed when its flag is set. Its fourth component receives the grid value after emission.
 * @param second_offset Second offset, transformed when its flag is set.
 * @param color_scale Color multiplier used when its flag is set.
 */
void FieldClass157AF0::emit_secondary_entries(const LibVector4* position, LibVector4* first_offset, const LibVector4* second_offset,
                                              const LibVector4* color_scale)
{
    if (secondary_emitter != 0)
    {
        LibVector4 transformed_position;
        LibVector4 transformed_first;
        LibVector4 transformed_second;
        LibVector4 saved_state[2];
        const LibVector4* position_arg;
        const LibVector4* first_offset_arg;
        const LibVector4* second_offset_arg;
        const LibVector4* color_arg;
        u8 flags = secondary_emission_flags;

        if (flags & FIELD_EMISSION_POSITION)
        {
            vu0_transform_emission_point(transform_rows, position, &transformed_position);
            position_arg = &transformed_position;
        }
        else
        {
            position_arg = 0;
        }

        if (flags & FIELD_EMISSION_FIRST_OFFSET)
        {
            vu0_transform_emission_direction(transform_rows, first_offset, &transformed_first);
            first_offset_arg = &transformed_first;
            float scale = secondary_emission_scale;
            transformed_first.x *= scale;
            transformed_first.y *= scale;
            transformed_first.z *= scale;
        }
        else
        {
            first_offset_arg = 0;
        }

        if (flags & FIELD_EMISSION_SECOND_OFFSET)
        {
            vu0_transform_emission_direction(transform_rows, second_offset, &transformed_second);
            second_offset_arg = &transformed_second;
        }
        else
        {
            second_offset_arg = 0;
        }

        if (flags & FIELD_EMISSION_COLOR_SCALE)
        {
            color_arg = color_scale;
        }
        else
        {
            color_arg = 0;
        }

        vu0_save_emission_state(saved_state);
        secondary_emitter->emit_entries(secondary_emission_count, position_arg, first_offset_arg, second_offset_arg, color_arg,
                                               0, 0, 0, 0, 0, 0);
        vu0_reset_emission_state();
        vu0_set_emission_delta(g_frame_seconds);
        vu0_restore_emission_state(saved_state);
        first_offset->w = unk3C;
    }
}

/**
 * @brief Emit entries through the primary linked emitter.
 * @param position Position transformed when the position flag is set.
 * @param first_offset First offset, transformed when its flag is set.
 * @param second_offset Second offset, transformed when its flag is set.
 * @param color_scale Color multiplier used when its flag is set.
 */
void FieldClass157E30::emit_primary_entries(const LibVector4* position, const LibVector4* first_offset, const LibVector4* second_offset,
                                            const LibVector4* color_scale)
{
    LibVector4 transformed_position;
    LibVector4 transformed_first;
    LibVector4 transformed_second;
    LibVector4 saved_state[2];
    const LibVector4* position_arg;
    const LibVector4* first_offset_arg;
    const LibVector4* second_offset_arg;
    const LibVector4* color_arg;
    u8 flags = primary_emission_flags;

    if (flags & FIELD_EMISSION_POSITION)
    {
        vu0_transform_emission_point(transform_rows, position, &transformed_position);
        position_arg = &transformed_position;
    }
    else
    {
        position_arg = 0;
    }

    if (flags & FIELD_EMISSION_FIRST_OFFSET)
    {
        vu0_transform_emission_direction(transform_rows, first_offset, &transformed_first);
        first_offset_arg = &transformed_first;
    }
    else
    {
        first_offset_arg = 0;
    }

    if (flags & FIELD_EMISSION_SECOND_OFFSET)
    {
        vu0_transform_emission_direction(transform_rows, second_offset, &transformed_second);
        second_offset_arg = &transformed_second;
    }
    else
    {
        second_offset_arg = 0;
    }

    if (flags & FIELD_EMISSION_COLOR_SCALE)
    {
        color_arg = color_scale;
    }
    else
    {
        color_arg = 0;
    }

    vu0_save_emission_state(saved_state);
    primary_emitter->emit_entries(primary_emission_count, position_arg, first_offset_arg, second_offset_arg, color_arg,
                                         0, 0, 0, 0, 0, 0);
    vu0_reset_emission_state();
    vu0_set_emission_delta(g_frame_seconds);
    vu0_restore_emission_state(saved_state);
}

/**
 * @brief Emit entries through the secondary linked emitter.
 * @param position Position transformed when the position flag is set.
 * @param first_offset First offset, transformed when its flag is set. Its fourth component receives the grid value after emission.
 * @param second_offset Second offset, transformed when its flag is set.
 * @param color_scale Color multiplier used when its flag is set.
 */
void FieldClass157E30::emit_secondary_entries(const LibVector4* position, LibVector4* first_offset, const LibVector4* second_offset,
                                              const LibVector4* color_scale)
{
    if (secondary_emitter != 0)
    {
        LibVector4 transformed_position;
        LibVector4 transformed_first;
        LibVector4 transformed_second;
        LibVector4 saved_state[2];
        const LibVector4* position_arg;
        const LibVector4* first_offset_arg;
        const LibVector4* second_offset_arg;
        const LibVector4* color_arg;
        u8 flags = secondary_emission_flags;

        if (flags & FIELD_EMISSION_POSITION)
        {
            vu0_transform_emission_point(transform_rows, position, &transformed_position);
            position_arg = &transformed_position;
        }
        else
        {
            position_arg = 0;
        }

        if (flags & FIELD_EMISSION_FIRST_OFFSET)
        {
            vu0_transform_emission_direction(transform_rows, first_offset, &transformed_first);
            first_offset_arg = &transformed_first;
            float scale = secondary_emission_scale;
            transformed_first.x *= scale;
            transformed_first.y *= scale;
            transformed_first.z *= scale;
        }
        else
        {
            first_offset_arg = 0;
        }

        if (flags & FIELD_EMISSION_SECOND_OFFSET)
        {
            vu0_transform_emission_direction(transform_rows, second_offset, &transformed_second);
            second_offset_arg = &transformed_second;
        }
        else
        {
            second_offset_arg = 0;
        }

        if (flags & FIELD_EMISSION_COLOR_SCALE)
        {
            color_arg = color_scale;
        }
        else
        {
            color_arg = 0;
        }

        vu0_save_emission_state(saved_state);
        secondary_emitter->emit_entries(secondary_emission_count, position_arg, first_offset_arg, second_offset_arg, color_arg,
                                               0, 0, 0, 0, 0, 0);
        vu0_reset_emission_state();
        vu0_set_emission_delta(g_frame_seconds);
        vu0_restore_emission_state(saved_state);
        first_offset->w = unk3C;
    }
}

/**
 * @brief Emit entries through the primary linked emitter.
 * @param position Position transformed when the position flag is set.
 * @param first_offset First offset, transformed when its flag is set.
 * @param second_offset Second offset, transformed when its flag is set.
 * @param color_scale Color multiplier used when its flag is set.
 */
void FieldClass158170::emit_primary_entries(const LibVector4* position, const LibVector4* first_offset, const LibVector4* second_offset,
                                            const LibVector4* color_scale)
{
    LibVector4 transformed_position;
    LibVector4 transformed_first;
    LibVector4 transformed_second;
    LibVector4 saved_state[2];
    const LibVector4* position_arg;
    const LibVector4* first_offset_arg;
    const LibVector4* second_offset_arg;
    const LibVector4* color_arg;
    u8 flags = primary_emission_flags;

    if (flags & FIELD_EMISSION_POSITION)
    {
        vu0_transform_emission_point(transform_rows, position, &transformed_position);
        position_arg = &transformed_position;
    }
    else
    {
        position_arg = 0;
    }

    if (flags & FIELD_EMISSION_FIRST_OFFSET)
    {
        vu0_transform_emission_direction(transform_rows, first_offset, &transformed_first);
        first_offset_arg = &transformed_first;
    }
    else
    {
        first_offset_arg = 0;
    }

    if (flags & FIELD_EMISSION_SECOND_OFFSET)
    {
        vu0_transform_emission_direction(transform_rows, second_offset, &transformed_second);
        second_offset_arg = &transformed_second;
    }
    else
    {
        second_offset_arg = 0;
    }

    if (flags & FIELD_EMISSION_COLOR_SCALE)
    {
        color_arg = color_scale;
    }
    else
    {
        color_arg = 0;
    }

    vu0_save_emission_state(saved_state);
    primary_emitter->emit_entries(primary_emission_count, position_arg, first_offset_arg, second_offset_arg, color_arg,
                                         0, 0, 0, 0, 0, 0);
    vu0_reset_emission_state();
    vu0_set_emission_delta(g_frame_seconds);
    vu0_restore_emission_state(saved_state);
}

/**
 * @brief Emit entries through the secondary linked emitter.
 * @param position Position transformed when the position flag is set.
 * @param first_offset First offset, transformed when its flag is set. Its fourth component receives the grid value after emission.
 * @param second_offset Second offset, transformed when its flag is set.
 * @param color_scale Color multiplier used when its flag is set.
 */
void FieldClass158170::emit_secondary_entries(const LibVector4* position, LibVector4* first_offset, const LibVector4* second_offset,
                                              const LibVector4* color_scale)
{
    if (secondary_emitter != 0)
    {
        LibVector4 transformed_position;
        LibVector4 transformed_first;
        LibVector4 transformed_second;
        LibVector4 saved_state[2];
        const LibVector4* position_arg;
        const LibVector4* first_offset_arg;
        const LibVector4* second_offset_arg;
        const LibVector4* color_arg;
        u8 flags = secondary_emission_flags;

        if (flags & FIELD_EMISSION_POSITION)
        {
            vu0_transform_emission_point(transform_rows, position, &transformed_position);
            position_arg = &transformed_position;
        }
        else
        {
            position_arg = 0;
        }

        if (flags & FIELD_EMISSION_FIRST_OFFSET)
        {
            vu0_transform_emission_direction(transform_rows, first_offset, &transformed_first);
            first_offset_arg = &transformed_first;
            float scale = secondary_emission_scale;
            transformed_first.x *= scale;
            transformed_first.y *= scale;
            transformed_first.z *= scale;
        }
        else
        {
            first_offset_arg = 0;
        }

        if (flags & FIELD_EMISSION_SECOND_OFFSET)
        {
            vu0_transform_emission_direction(transform_rows, second_offset, &transformed_second);
            second_offset_arg = &transformed_second;
        }
        else
        {
            second_offset_arg = 0;
        }

        if (flags & FIELD_EMISSION_COLOR_SCALE)
        {
            color_arg = color_scale;
        }
        else
        {
            color_arg = 0;
        }

        vu0_save_emission_state(saved_state);
        secondary_emitter->emit_entries(secondary_emission_count, position_arg, first_offset_arg, second_offset_arg, color_arg,
                                               0, 0, 0, 0, 0, 0);
        vu0_reset_emission_state();
        vu0_set_emission_delta(g_frame_seconds);
        vu0_restore_emission_state(saved_state);
        first_offset->w = unk3C;
    }
}

FieldClass158DD0::FieldClass158DD0()
{
    unk04 = 0;
    unk14 = 0;
    unk18 = 0;
    unk1C = 0;
    unk20 = 0;
    unk24 = 0;
}

FieldClass158DD0::~FieldClass158DD0()
{
    delete[] unk18;
    delete unk1C;
    delete[] unk24;
}

float func_002AF510(FieldObject154D50* object)
{
    return 1.0f;
}

float func_002AF520(FieldObject154D50* object)
{
    return 1.0f;
}

float func_002AF530(FieldObject154D50* object)
{
    return 1.0f;
}

float func_002AF540(FieldObject154D50* object)
{
    return 1.0f;
}

/**
 * @brief Copy another grid's size and reallocate this grid to match.
 * @param object Grid to resize.
 * @param other Grid whose size is copied.
 */
extern "C" void func_002AF550(FieldClass158DD0* object, const FieldClass158DD0* other)
{
    object->unk0C = other->unk0C;
    object->unk10 = other->unk10;
    object->resize(object->unk0C, object->unk10);
}

float func_002AF590(FieldObject154D50* object)
{
    return 1.0f;
}

/**
 * @brief Update a scalar after a delay and report when its update timer expires.
 * @param state Timers, increment, and active-update flag.
 * @param value Scalar receiving the saved increment on each active call.
 * @return True when the active-update timer has expired.
 */
bool field_update_timed_value(FieldTimedValueState* state, float* value)
{
    if (state->updating)
    {
        state->update_remaining -= g_frame_ticks;

        if (state->update_remaining <= 0.0f)
        {
            return true;
        }

        *value += state->value_step;
    }

    if (!(state->delay_remaining <= 0.0f))
    {
        state->delay_remaining -= g_frame_ticks;

        if (state->delay_remaining <= 0.0f)
        {
            state->updating = 1;

            if (state->update_remaining != 0.0f)
            {
                state->value_step = *value / state->update_remaining;
            }
            else
            {
                state->update_remaining = 0.0f;
            }
        }
    }

    return false;
}

/**
 * @brief Detach and release an object, then clear the stored pointer.
 * @param object Stored intrusive object pointer.
 */
template <class T>
static inline void field_release_slot_object(T*& object)
{
    if (object != 0)
    {
        lib_object_detach_owner(object);
        object->destroy();
        object = 0;
    }
}

/**
 * @brief Release an object through its native Field node prefix and clear its pointer.
 * @param object Object to release.
 */
template <class T>
static inline void field_release_context_object(T*& object)
{
    if (object != 0)
    {
        reinterpret_cast<FieldListObject*>(object)->func_001DD7B0();
        object = 0;
    }
}

/**
 * @brief Detach and release an object through its native Field node prefix.
 * @param object Object to detach and release.
 */
template <class T>
static inline void field_detach_release_context_object(T*& object)
{
    if (object != 0)
    {
        lib_object_detach_owner(object);
        reinterpret_cast<FieldListObject*>(object)->func_001DD7B0();
        object = 0;
    }
}

/**
 * @brief Detach and release every occupied object slot.
 * @param owner Slot owner.
 */
void field_clear_object_slots(FieldObjectSlotOwner* owner)
{
    for (s32 i = 0; i < FieldObjectSlotOwner::SLOT_COUNT; i++)
    {
        if (owner->objects[i] != 0)
        {
            field_release_slot_object(owner->objects[i]);
            owner->pending_removal[i] = 0;
        }
    }
}

/**
 * @brief Register every occupied object slot with the Lib object list.
 * @param owner Slot owner.
 */
void field_register_object_slots(FieldObjectSlotOwner* owner)
{
    for (s32 i = 0; i < FieldObjectSlotOwner::SLOT_COUNT; i++)
    {
        if (owner->objects[i] != 0)
        {
            LibUpdateList& list = lib_object_list_00507c40;
            list.append_node(owner->objects[i], LibUpdateList::DEFAULT_NODE_KIND);
        }
    }
}

/**
 * @brief Detach every occupied object slot from its current list.
 *
 * Keep the stored pointers and removal flags for later registration.
 * @param owner Slot owner.
 */
void field_detach_object_slots(FieldObjectSlotOwner* owner)
{
    for (s32 i = 0; i < FieldObjectSlotOwner::SLOT_COUNT; i++)
    {
        if (owner->objects[i] != 0)
        {
            lib_object_detach_owner(owner->objects[i]);
        }
    }
}

/**
 * @brief Mark the first slot containing an object for deferred release.
 *
 * Marking a slot does not detach or release its object.
 * @param owner Slot owner.
 * @param object Object to mark.
 */
void field_request_object_slot_removal(FieldObjectSlotOwner* owner, LibListObject* object)
{
    for (s32 i = 0; i < FieldObjectSlotOwner::SLOT_COUNT; i++)
    {
        if (owner->objects[i] == object)
        {
            owner->pending_removal[i] = 1;
            break;
        }
    }
}

/**
 * @brief Store and register an object in the first vacant slot.
 *
 * A full owner leaves the object with the caller.
 * @param owner Slot owner.
 * @param object Object to store and register.
 * @return True if a vacant slot was found; false when all slots are occupied.
 */
bool field_add_object_slot(FieldObjectSlotOwner* owner, LibListObject* object)
{
    for (s32 i = 0; i < FieldObjectSlotOwner::SLOT_COUNT; i++)
    {
        if (owner->objects[i] == 0)
        {
            owner->objects[i] = object;
            LibUpdateList& list = lib_object_list_00507c40;
            list.append_node(object, LibUpdateList::DEFAULT_NODE_KIND);
            owner->pending_removal[i] = 0;
            return true;
        }
    }

    return false;
}

/** @brief Detach and release occupied slots marked for removal. */
void FieldObjectSlotOwner::update()
{
    for (s32 i = 0; i < SLOT_COUNT; i++)
    {
        if (pending_removal[i] != 0 && objects[i] != 0)
        {
            field_release_slot_object(objects[i]);
            pending_removal[i] = 0;
        }
    }
}

/** @brief Release every stored object and destroy the intrusive owner base. */
FieldObjectSlotOwner::~FieldObjectSlotOwner()
{
    for (s32 i = 0; i < SLOT_COUNT; i++)
    {
        field_release_slot_object(objects[i]);
    }
}

/** @brief Initialize the intrusive base and clear all slots and removal flags. */
FieldObjectSlotOwner::FieldObjectSlotOwner()
{
    for (s32 i = 0; i < SLOT_COUNT; i++)
    {
        objects[i] = 0;
        pending_removal[i] = 0;
    }
}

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
void FieldTimedQuadController::func_001DD7B0()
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
void FieldTimedQuadController::func_00272220()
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
void FieldTimedQuadController::func_00272130()
{
    LibTransform* target = attached_object;

    if (target != 0)
    {
        target->draw_flags |= 1;
    }
}

/** @brief Clear the low flag bit on the attached transform when present. */
void FieldTimedQuadController::func_002721A0()
{
    LibTransform* target = attached_object;

    if (target != 0)
    {
        target->draw_flags &= 0xFFFE;
    }
}

/**
 * @brief Test whether an object is hidden from foot shadows.
 * @param object Object to test.
 * @return 1 when either hide bit is set, otherwise 0.
 */
static inline s32 is_hidden(const FieldClass152430* object)
{
    if (object->unk204 & 0x80200)
    {
        return 1;
    }

    return 0;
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
 * @brief Copy a quad corner.
 * @param destination Corner to fill.
 * @param source Corner to copy.
 */
static inline void copy_corner(FieldVec4A* destination, const FieldVec4A* source)
{
    *destination = *source;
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
 * @brief Add a shadow quad under the first planted foot of an actor.
 * @param controller Quad controller receiving the quad.
 * @param object Actor casting the shadow.
 * @param height Height added to each corner.
 */
extern "C" void func_002AFDD0(FieldTimedQuadController* controller, FieldClass152430* object, float height)
{
    if (!controller->unk1C_0 || !(object->unk78 & 8))
    {
        return;
    }

    FieldClass152F00* actor = static_cast<FieldClass152F00*>(object);

    u8 hidden = is_hidden(object);

    if (hidden)
    {
        return;
    }

    for (s32 side = 0; side < 2; side++)
    {
        FieldFootPlacement* foot = static_cast<FieldFootPlacement*>(side == 0 ? actor->unk57c : actor->unk580);

        if (!foot || !foot->unkac_0)
        {
            continue;
        }

        if (!controller->accepts_source(actor, foot))
        {
            continue;
        }

        LibMatrix44Value matrix;
        vu0_start_microprogram_720_vf5(&actor->unk30);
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
            func_004336E0(&corner, &corner);
            reinterpret_cast<FieldVec4B&>(vertices[i]) = offset_point(base, corner);
        }

        u8 alpha = actor->unk208 >> 24;

        if (!alpha)
        {
            alpha = 0x40;
        }

        controller->add_quad(vertices, side, alpha);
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
            records[i] = new (0) FieldTimedQuad;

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
class FieldClass158EF0 : public LibModel
{
public:
    virtual ~FieldClass158EF0();

    /** @brief Draw in bucket 4. */
    virtual void set_default_draw_bucket();
};

/** Packed texture coordinates of two opposite corners, u in the low half and v in the high half. */
struct FieldQuadTexcoords
{
    u32 first;
    u32 second;
};

extern "C" const u32 D_30E9B4[];

extern "C" void lib_draw_buffer_end(LibDrawBuffer* buffer, u8 mode, float distance, s32 flag);

/**
 * @brief Fill draw settings with the defaults for a triangle strip.
 * @param settings Settings to fill.
 */
static inline void init_quad_settings(LibDrawSettings* settings)
{
    settings->prim = 0xC;
    settings->texture_index = 0;
    settings->blend_mode = 0;
    settings->unk04 = 0;
    settings->unk05 = 0;
    settings->unk06 = 1;
    settings->unk07 = 1;
    settings->unk08 = 1.0f;
    settings->unk0C = 1.0f;
    settings->unk10 = 0.5f;
    settings->unk18 = 0;
    settings->unk19 = 0;
    settings->unk1A = 0;
    settings->unk1B = 0;
    settings->unk1C = 0;
    settings->unk14 = 0.0f;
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
 * @brief Set both low flags of a model's offset 0x59D unless D_001B6550 is set.
 * @param model Model to change.
 * @param enabled New flag state.
 */
static inline void set_model_flag(LibModel* model, u8 enabled)
{
    if (!D_001B6550)
    {
        model->unk59d_1 = enabled;
        model->unk59d_0 = enabled;
    }
}

// TODO: Only matches at optimization level 4; I don't know what the rest of the file does differently.
#pragma push
#pragma optimization_level 4
/**
 * @brief Create the rendering resources on the first update, then age the quads and draw the ones that are left.
 *
 * A quad fades once its hold is over and is released when its alpha runs out.
 */
void FieldTimedQuadController::update()
{
    if (!unk1C_0)
    {
        renderer = new (0) LibDrawBuffer;

        if (renderer && renderer->allocate_storage(2, 0x88B8, 8, 8))
        {
            void* data = func_00201EA0(g_field_context_ref->context->unk2c, 0x50534946, 3, 0);

            if (data)
            {
                texture_index = lib_draw_buffer_add_texture(renderer, reinterpret_cast<LibImageResource*>(((u32)data + 0x7F) & ~0x7F));
            }

            attached_object = new (0) FieldClass158EF0;

            if (attached_object)
            {
                set_bounds(this);
                static_cast<LibModel*>(attached_object)->light_mask = 1;
                set_model_flag(static_cast<LibModel*>(attached_object), 1);
            }
        }

        unk1C_0 = 1;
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
    settings.prim |= 0x50;
    settings.blend_mode = 3;
    settings.unk06 = 1;
    settings.unk05 = 1;
    settings.unk14 = 0.05f;
    settings.unk19 = 0x20;
    settings.texture_index = texture_index;
    lib_draw_buffer_apply_settings(buffer, &settings);
    const FieldQuadTexcoords* texcoords = reinterpret_cast<const FieldQuadTexcoords*>(D_30E9B4);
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

    if (model->unk793 < 4)
    {
        model->unk793++;
    }

    model->unk795 = 1;

    for (s32 i = 0; i < 0x20; i++)
    {
        model->unk728[i] = 0;
    }

    model->unk797_1 = 1;
}
#pragma pop

/** @brief Initialize the quad pool and rendering state. */
FieldTimedQuadController::FieldTimedQuadController()
{
    unk18 = 5;
    memset_guess(records, 0, sizeof(records));
    texture_index = -1;
    record_count = 0;
    renderer = 0;
    attached_object = 0;
    renderer_external = 0;
}

/** @brief Destroy the model. */
FieldClass158EF0::~FieldClass158EF0()
{
}

/** @brief Draw in bucket 4. */
void FieldClass158EF0::set_default_draw_bucket()
{
    draw_bucket = 4;
}

/** @brief Destroy the shutdown sequence. */
FieldShutdownSequence::~FieldShutdownSequence()
{
}

/**
 * @brief Report this object's default list kind.
 * @return Always 9.
 */
s32 FieldShutdownSequence::get_default_list_kind()
{
    return 9;
}

/** @brief Run the next stage, then request exit and remove the node after stage three. */
void FieldShutdownSequence::update()
{
    field_run_shutdown_stage(g_field_context_ref->context, stage);
    stage++;

    if (stage >= 4)
    {
        g_field_context_ref->context->exit_requested = 1;
        g_program_running = 0;
        lib_object_detach_owner(this);
        func_001DD7B0();
    }
}

bool func_002B0BC0(FieldFlagOwner2B0BC0* object)
{
    FieldFlagTarget2B0BC0* target = object->target;

    if (target == 0)
    {
        return false;
    }

    return target->first || target->second;
}

/** Object whose display context sizes the VRAM fill. */
struct FieldVramClearOwner
{
    u8 unk00[0xC];
    ResidentDisplayContext* display;
};

extern "C" GsLoadImage D_32B790;

/**
 * @brief Fill the used VRAM with one byte value, one 256x256 32-bit block per 0x40 pages, waiting for each upload.
 * @param owner Object whose display context sizes the area.
 * @param value Byte to fill with.
 */
extern "C" void func_002B0C00(FieldVramClearOwner* owner, u8 value)
{
    sceGsSyncPath(0, 0);
    ResidentDisplayContext* display = owner->display;
    s32 half_height = display->viewport_height / 2;
    s32 half_width = display->viewport_width / 2;
    s32 size = (half_width + half_width) * (half_height + half_height) * 8 + 0x118000;
    u8* pixels = static_cast<u8*>(memalign(0x80, 0x40000));

    if (pixels)
    {
        memset_guess(pixels, value, 0x40000);
        s32 count = size / 0x40000 + 1;

        for (s32 i = 0; i < count; i++)
        {
            sceGsSetDefLoadImage(&D_32B790, (i * 0x10000) / 64, 4, 1, 0, 0, 0x100, 0x100);
            FlushCache(0);
            sceGsExecLoadImage(&D_32B790, pixels);
            sceGsSyncPath(0, 0);
        }

        lib_upload_default_palette();
        delete[] pixels;
    }
}

extern "C" void func_004DD310(LibCameraContext* display, s32 index, u8 red, u8 green, u8 blue, u8 alpha);

extern LibCamera* g_scene_camera;
extern LibDebugListener* g_display_callbacks;

/**
 * @brief Rebuild the field display at 640x224, then the texture cache, the field runtime and the scene camera's
 *        screen bounds, and fill the VRAM.
 * @param context Resident context that keeps the display.
 * @param flag Nonzero for the full-height scale, the given clear colour and a smaller texture cache.
 * @param address Clear colour as 0xAABBGGRR; its low byte also fills the VRAM.
 */
extern "C" void func_002B0D80(ResidentContext* context, s32 flag, u32 address)
{
    delete context->unk0c;
    context->unk0c = 0;

    if (g_texture_cache != reinterpret_cast<LibTextureCache*>(EE_SCRATCHPAD))
    {
        ::operator delete(g_texture_cache);
    }

    g_texture_cache = 0;
    delete g_screen_text;
    g_screen_text = 0;
    func_00433AA0();
    context->unk0c = new (0) LibCameraContext;
    context->unk0c->initialize(2);
    context->unk0c->vram_base_page = 0;

    if (flag)
    {
        context->unk0c->set_scale(1, 1.0f, 2.0f, -1);
    }
    else
    {
        context->unk0c->set_scale(1, 0.9f, 1.8f, -1);
    }

    context->unk0c->configure_screen(0, 1, 0, 0, 1, 0, 1, 1, 640, 224);
    context->unk0c->configure_screen(1, 1, 0, 0, 1, 1, 0, 1, 640, 224);
    context->unk0c->configure_screen(2, 0, 0, 0, 0, 0, 0, 0, 640, 224);
    context->unk0c->configure_screen(3, 0, 0, 0, 0, 0, 0, 0, 640, 224);

    if (flag)
    {
        u32 blue = (address >> 16) & 0xFF;
        u32 green = (address >> 8) & 0xFF;
        u32 red = address & 0xFF;
        func_004DD310(context->unk0c, 0, red, green, blue, 0x7F);
        func_004DD310(context->unk0c, 1, red, green, blue, 0x7F);
    }
    else
    {
        func_004DD310(context->unk0c, 0, 0, 0, 0, 0x7F);
        func_004DD310(context->unk0c, 1, 0, 0, 0, 0x7F);
    }

    context->unk0c->configure_buffers(GS_PSMCT32, 640, 224, GS_DEPTH_TEST_GEQUAL, GS_PSMZ24);
    context->unk0c->configure_display(GS_PSMCT24, 640, 224);
    LibDisplayArea* area = &context->unk0c->display_area;
    context->unk0c->set_screen_view(0, 0, 0, area->width, area->height);
    context->unk0c->set_screen_view(1, 0, 0, area->width, area->height);

    if (flag)
    {
        context->unk0c->set_clear_color(address, address >> 8, address >> 16, 0x7F);
    }
    else
    {
        context->unk0c->set_clear_color(0, 0, 0, 0x7F);
    }

    context->unk0c->refresh_scaled_packets();
    s32 size = flag ? 0x20000 : 0x3D000;
    g_display = context->unk0c;
    LibCameraContext* display = context->unk0c;
    LibRenderer* renderer = static_cast<LibRenderer*>(g_renderer);
    renderer->set_display(display);
    g_display_manager->effect_display = context->unk0c;
    g_display_callbacks->display = context->unk0c;
    resident_input_attach_display(g_input_system, context->unk0c, 1);
    lib_vram_reset(g_vram_allocator, context->unk0c->vram_free_page);
    g_texture_cache = new (0) LibTextureCache(size, 0x20);
    FieldClass1516A0* script = reinterpret_cast<FieldClass1516A0*>(context->unk38);

    if (script && static_cast<s32>(script->unk550) > 0)
    {
        lib_release_resource_slot(g_field_runtime, script->unk550);
        script->unk550 = 0;
    }

    delete g_field_runtime;
    g_field_runtime = 0;
    g_field_runtime = new (0) FieldRuntime(640.0f, 480.0f, 0, 0, 1.8f);
    g_field_runtime->rate = g_frame_ticks;
    script = reinterpret_cast<FieldClass1516A0*>(context->unk38);

    if (script)
    {
        if (script->script_data && static_cast<s32>(script->unk550) <= 0)
        {
            u32 offset = static_cast<u32*>(script->script_data)[1];

            if (offset)
            {
                script->unk550 = lib_load_resource_slot(g_field_runtime, static_cast<u8*>(script->script_data) + offset);
            }
            else if (script->unk59d_3 && script->unk54c)
            {
                script->unk550 = lib_load_resource_slot(g_field_runtime, script->unk54c);
            }
        }

        g_field_runtime->character_names =
            static_cast<FieldCharacterNames*>(reinterpret_cast<FieldClass1516A0*>(context->unk38));
    }

    g_display_manager->set_display_effect(context->unk0c, false, true, false, 2, 0xFFFFFF);

    if (context->unk14)
    {
        func_00225790(context->unk14, static_cast<u8*>(context->unk14) + 0x35D, 0);
    }

    s32 half_height = context->unk0c->display_area.height / 2;
    s32 half_width = context->unk0c->display_area.width / 2;
    LibCamera* camera = g_scene_camera;
    camera->screen_min.x = GS_COORDINATE_CENTRE - half_width;
    camera->screen_min.y = GS_COORDINATE_CENTRE - half_height;
    camera->screen_min.z = 100.0f;
    camera->screen_min.w = 1.0f;
    camera->screen_max.x = GS_COORDINATE_CENTRE + half_width;
    camera->screen_max.y = GS_COORDINATE_CENTRE + half_height;
    camera->screen_max.z = 1800.0f;
    camera->screen_max.w = 1.0f;
    g_scene_camera->pixel_aspect = (1.3333334f * (1.0714285f * (float)context->unk0c->display_area.height)) /
                                   (float)context->unk0c->display_area.width;
    g_scene_camera->set_depth_range(0xFFFF96, 0xFFFFFA);
    lib_set_color_fade_area(LibScreenRect(0, 0, 640, 224), 0xFFFFFA);
    FieldVramClearOwner* owner = reinterpret_cast<FieldVramClearOwner*>(context);

    if (!flag)
    {
        func_002B0C00(owner, 0);
    }
    else
    {
        func_002B0C00(owner, address);
    }

    for (; resident_input_wait_vblank(g_input_system, 0) == 0;)
    {
    }
}

/**
 * @brief Set display alpha blending, creating or removing its update node as needed.
 *
 * Zero detaches the node and queues its removal. The display blend flag and
 * alpha reset when the queued node is destroyed.
 * @param context Field context retaining the blend node.
 * @param alpha Nonzero alpha enables blending; zero requests removal.
 */
extern "C" void field_set_display_blend(ResidentContext* context, float alpha)
{
    if (alpha == 0.0f)
    {
        if (context->display_blend_node != 0)
        {
            lib_object_detach_owner(context->display_blend_node);
            context->display_blend_node->func_001DD7B0();
            context->display_blend_node = 0;
        }
    }
    else
    {
        if (context->display_blend_node == 0)
        {
            context->display_blend_node = new (0) FieldDisplayBlendNode;
            g_update_list->append_node(context->display_blend_node, -1);
        }

        context->display_blend_node->alpha = alpha;
        LibCameraContext* state = g_display;
        state->blend_enabled = 1;
        state->blend_alpha = alpha;
    }
}

/** @brief Detach the node and add it to the resident release queue. */
void FieldDisplayBlendNode::func_001DD7B0()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

/**
 * @brief Release the current update callback and retain its replacement.
 * @param context Field context owning the callback.
 * @param callback Replacement callback, or null.
 */
void field_set_update_callback(ResidentContext* context, FieldClass150C10* callback)
{
    if (context->update_callback != 0)
    {
        context->update_callback->func_001FC370();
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
        FieldClass150F90* object = 0;

        if (context->unk08 != 0)
        {
            object = context->unk08->current_object;
        }

        if (!g_field_context_ref->context->unkde_1 && object != 0 && object->func_00204420())
        {
            if (context->unk08 != 0 && context->unk08->unkf5_5)
            {
                context->unkdd.time_step_hold_active = true;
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
    else if (context->unkdd.time_step_hold_active)
    {
        context->time_step_hold -= 1.0f;

        if (context->time_step_hold <= 0.0f)
        {
            context->unkdd.time_step_hold_active = 0;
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

/**
 * @brief Run field rendering and object updates, then finish shutdown after exit.
 * @param context Field context retaining update, display, and timing state.
 */
void field_run_update_loop(ResidentContext* context)
{
    TIMER0_MODE = 0x83;

    for (; resident_input_wait_vblank(g_input_system, 0) == 0;)
    {
    }

    g_display->set_output(true, false);
    g_program_running = 1;

    for (; !context->exit_requested;)
    {
        if (!context->skip_render)
        {
            g_display->flip(context->render_count, g_packet_queue);
        }
        else
        {
            context->skip_render = 0;
        }

        context->render_count++;

        if (g_screen_text != 0)
        {
            resident_packet_submit(g_screen_text->packet, 0);
            func_4D76C0(g_screen_text, 16, 16);
        }

        lib_begin_frame_packet();
        func_4D4BE0(g_renderer);
        g_update_list->update_nodes();
        context->update_count++;

        if (context->update_callback != 0)
        {
            context->update_callback->func_001FC020();
        }

        resident_drain_release_queues(g_resident_release_queues);
        resident_get_system();
        s32 overrun = 0;
        void* first_attachment = 0;
        void* second_attachment = 0;

        if (context->unk38 != 0)
        {
            first_attachment = context->unk38->unk5cc;
            second_attachment = context->unk38->unk5d0;
        }

        if (context->wait_skip_count > 0 || first_attachment != 0 || second_attachment != 0)
        {
            if (context->wait_skip_count > 0)
            {
                context->wait_skip_count--;
            }

            if (first_attachment != 0 || second_attachment != 0)
            {
                overrun = 1;
            }
            else
            {
                overrun = 0;
            }

            context->display_field = g_display->wait_for_field(context->render_count);
            resident_input_take_vblank_count(g_input_system);
        }
        else
        {
            s32 remaining = context->time_step_level;
            context->display_field = g_display->wait_for_field(context->render_count);

            for (s32 retries = 5; retries >= 0; retries--)
            {
                remaining -= resident_input_take_vblank_count(g_input_system);

                if (remaining <= 0)
                {
                    break;
                }

                context->display_field = resident_input_wait_vblank(g_input_system, 0);
            }

            if (remaining < 0)
            {
                overrun = -remaining;
            }
        }

        field_adjust_time_step(context, overrun);
        TIMER0_COUNT = 0;
    }

    field_run_shutdown_stage(context, 4);
    func_00433AA0();

    if (context->unkdd.unk4)
    {
        resident_system_switch_program(resident_get_system(), (ResidentResourceHeader*)context->unk7c, 1);
    }

    if (context->unkdd.unk5)
    {
        resident_system_switch_program(resident_get_system(), (ResidentResourceHeader*)context->unk80, 1);
    }
}

/**
 * @brief Initialize the field context and run its update loop.
 * @param context Field context to initialize and run.
 */
void field_initialize_and_run(ResidentContext* context)
{
    field_initialize_context(context);
    field_run_update_loop(context);
}

/**
 * @brief Release field objects, resources and heaps for one shutdown stage.
 * @param context Field context owning the retained objects.
 * @param stage Shutdown stage; stages zero, one, three and four perform work.
 */
extern "C" void field_run_shutdown_stage(ResidentContext* context, s32 stage)
{
    u8 full_release = context->unkdd.unk5;

    switch (stage)
    {
    case 0:
        func_00428B90(1);
        func_004288C0(1);
        D_001B6518 = 0;
        D_001B65B0 = 0;
        resident_sound_free_read_ahead(g_sound);
        static_cast<FieldContextOwner20*>(context->unk20)->unk34_4 = 1;

        if (context->unk1c != 0)
        {
            static_cast<FieldListObject*>(context->unk1c)->func_001DD7B0();
        }

        lib_object_detach_owner(context->object_slots);
        field_detach_object_slots(context->object_slots);
        lib_object_detach_owner(context->unk64);
        reinterpret_cast<FieldClass15B0E0*>(context->unk64)->func_002D2170();
        func_002D9730(static_cast<FieldListObject*>(context->unk28));
        lib_object_detach_owner(context->unk28);
        func_0027C020(context->unk58);
        lib_object_detach_owner(context->unk58);
        lib_object_detach_owner(context->unk34);
        lib_object_detach_owner(context->unk14);
        static_cast<FieldContextOwner14*>(context->unk14)->motion.list->func_002DDA70();
        static_cast<FieldContextOwner14*>(context->unk14)->other_motion.list->func_002DDA70();
        lib_object_detach_owner(context->unk54);
        func_001DEF00(reinterpret_cast<FieldFlaggedListObject*>(context->unk04));
        lib_object_detach_owner(&static_cast<FieldListObject&>(*static_cast<FieldClass14FE30*>(context->unk04)));
        lib_object_detach_owner(context->unk4c);
        field_detach_release_context_object(context->display_blend_node);
        lib_object_detach_owner(context->unk08);

        if (full_release)
        {
            if (context->unk5c != 0)
            {
                ::operator delete(context->unk5c);
                context->unk5c = 0;
            }

            void* directory = resident_get_entry_table(resident_get_system());
            void* storage = reinterpret_cast<void*>(resident_find_entry(directory, 6));
            resident_remove_entry(directory, 6);
            FieldClass152F00::operator delete(storage);
            storage = reinterpret_cast<void*>(resident_find_entry(directory, 4));
            resident_remove_entry(directory, 4);
            FieldClass152F00::operator delete(storage);
            FieldClass150DB0* resource = reinterpret_cast<FieldClass150DB0*>(resident_find_entry(directory, 5));

            if (resource != 0)
            {
                resident_remove_entry(directory, 5);
                delete resource;
            }

            LibBufferOwner* buffers = reinterpret_cast<LibBufferOwner*>(resident_find_entry(directory, 7));

            if (buffers != 0)
            {
                resident_remove_entry(directory, 7);
                delete buffers;
            }

            func_0040AF80();
            lib_release_shared_font();
            func_003EF8A0();
            func_001DEF70(reinterpret_cast<FieldClass150060*>(context->unk04), 0);

            if (context->unk04 != 0)
            {
                static_cast<FieldClass14FE30*>(context->unk04)->func_001DD7B0();
                context->unk04 = 0;
            }

            static_cast<FieldClass1502A0&>(*context->unk4c).func_001DD730();
            field_release_context_object(context->unk4c);
            field_release_context_object(context->unk34);
            field_release_context_object(context->unk54);
            field_release_context_object(context->unk64);
            delete context->unk74;
            context->unk74 = 0;

            if (context->unk24 != 0)
            {
                static_cast<ResidentListObject*>(context->unk24)->destroy();
                context->unk24 = 0;
            }

            field_detach_release_context_object(context->unk28);
            field_release_context_object(context->unk58);
            delete static_cast<FieldClass1505F0*>(context->unk3c);
            context->unk3c = 0;
            field_release_context_object(context->object_slots);
            delete context->unk68;
            context->unk68 = 0;
        }

        break;

    case 1:
        field_detach_release_context_object(context->unk30);
        field_detach_release_context_object(context->unk38);
        field_release_slot_object(context->unk48);
        field_detach_release_context_object(context->unk44);
        field_detach_release_context_object(context->unk2c);
        field_release_context_object(context->unk08);
        break;

    case 3:
        {
            FieldContextOwner14* owner = static_cast<FieldContextOwner14*>(context->unk14);
            field_release_context_object(owner->unk30c);
            field_release_context_object(owner->unk310);
            func_00209640((FieldMotionF0*)&owner->motion);

            if (full_release)
            {
                field_release_context_object(context->unk14);
            }
        }

        break;

    case 4:
        field_detach_release_context_object(context->input);
        field_detach_release_context_object(context->unk20);
        resident_sync_gs_path(resident_system_get_input(resident_get_system()), 0, 0);
        func_004DBEE0(g_packet_queue, 0);

        ResidentDmaQueue* dma_queue = D_001B6610;

        for (; dma_queue->busy != 0;)
        {
        }

        D_001B61B4 = 0;
        D_001B65AC = 0;
        D_001B651C = 0;
        D_001B654C = 0;
        D_001B6548 = 0;
        g_display_manager->current_display = 0;
        field_detach_release_context_object(context->unk40);
        delete g_field_runtime;
        g_field_runtime = 0;
        func_002B4620(g_float_track_pool);
        func_002B4C50(g_vector_track_pool);
        func_002B51F0(reinterpret_cast<FieldTrackPool<FieldClass177EE0>*>(g_slerp_quaternion_track_pool));
        func_002B56D0(g_float_curve_track_pool);
        func_002B5C80(g_vector_curve_track_pool);
        func_002B6180(g_float_quaternion_track_pool);
        func_002B6680(g_quaternion_curve_track_pool);
        func_002B6BA0(g_quaternion_track_pool);

        if (!g_field_context_ref->context->unkdd.unk4)
        {
            resident_input_attach_display(g_input_system, context->unk0c, 0);
        }

        delete g_field_context_ref;
        g_field_context_ref = 0;
        delete context->unk0c;
        context->unk0c = 0;
        delete g_screen_text;
        g_screen_text = 0;

        if (full_release)
        {
            if (g_texture_cache != reinterpret_cast<LibTextureCache*>(EE_SCRATCHPAD))
            {
                ::operator delete(g_texture_cache);
            }

            g_texture_cache = 0;
            func_003EF860();
            func_0040B1F0();
        }

        delete context->unk78;
        context->unk78 = 0;
        resident_drain_release_queues(g_resident_release_queues);
        delete static_cast<ResidentHeap*>(context->unk70);
        context->unk70 = 0;
        resident_exchange_allocation_heap(0);

        if (full_release)
        {
            lib_shutdown();
        }

        resident_drain_release_queues(g_resident_release_queues);

        if (full_release)
        {
            delete static_cast<ResidentHeap*>(context->unk6c);
            context->unk6c = 0;
            g_sound->unk0c = 0;
            resident_sound_stop_all(g_sound, 0);
        }

        ResidentCheckedRecord* resource =
            reinterpret_cast<ResidentCheckedRecord*>(resident_find_entry(resident_get_entry_table(resident_get_system()), 1));
        resource->unk25_4_5 = 0;
        g_program_running = 1;
        D_001B6510 = 0;
        D_001B65A0 = 0;
        break;
    }
}

/** @brief Release the listed objects and destroy the inherited list. */
FieldClass159010::~FieldClass159010()
{
    func_001DD730();
}

/** @brief Clear the retained resource selection and reset the loader. */
inline FieldContextResourceLoader::FieldContextResourceLoader()
{
    resource_index = 0;

    unk40 = 0;

    load_kind = 1;

    reset_requests();
}

/**
 * @brief Initialize field objects, runtime resources and pending restore requests.
 * @param context Field context to initialize.
 */
extern "C" void field_initialize_context(ResidentContext* context)
{
    func_004DBEE0(g_packet_queue, 0);
    g_program_running = 0;
    D_001B6434 = 0;
    context->unkdd.unk4 = 0;
    context->unkdd.unk5 = 0;
    context->unkdd.unk6 = 0;
    context->unkdd.time_step_hold_active = 0;
    context->exit_requested = 0;
    context->unkdd.unk7 = 0;
    context->unkde_1 = 0;
    context->unkde_2 = 0;
    context->unkde_3 = 0;
    context->unkde_5 = 0;
    context->skip_render = 0;
    context->unkde_7 = 0;
    context->unkdf_0 = 1;
    context->unkde_4 = 0;
    context->unkdf_1 = 0;
    context->unkdd.unk2 = 0;
    context->unkdd.unk1 = 0;
    context->unkdd.unk0 = 0;
    context->unkdf_2 = 0;
    context->render_count = 0;
    context->update_count = 0;
    context->wait_skip_count = 5;
    context->unkA0 = 5.0f;
    context->time_step_hold = 0.0f;
    context->time_scale = 1.0f;
    context->time_step = 1.0f;
    context->unkd0 = 0;
    context->time_step_level = 1;
    context->update_callback = 0;
    context->display_blend_node = 0;
    context->unk14 = 0;
    context->unk5c = 0;
    context->unk6c = 0;
    context->unk0c = 0;
    context->unk38 = 0;
    g_field_context_ref = 0;
    context->unk70 = 0;
    context->unk74 = 0;
    context->unk78 = 0;
    context->unk64 = 0;
    context->unk68 = 0;
    context->unk24 = 0;
    context->unk1c = 0;
    context->unk20 = 0;
    context->unk28 = 0;
    context->unkdc = 1;
    context->unkb0.unk02 = -1;
    context->unkb0.unk00 = -1;
    context->unka8 = -1;
    context->unkaa = 0;
    g_frame_ticks = 1.0f;
    g_frame_seconds = 1.0f / 60.0f;
    func_002B4620(g_float_track_pool);
    func_002B4C50(g_vector_track_pool);
    func_002B51F0(reinterpret_cast<FieldTrackPool<FieldClass177EE0>*>(g_slerp_quaternion_track_pool));
    func_002B56D0(g_float_curve_track_pool);
    func_002B5C80(g_vector_curve_track_pool);
    func_002B6180(g_float_quaternion_track_pool);
    func_002B6680(g_quaternion_curve_track_pool);
    func_002B6BA0(g_quaternion_track_pool);
    D_001B65A8 = 0;
    D_001B65A0 = 0;
    D_001B659C = 0;
    delete static_cast<ResidentHeap*>(g_field_allocation_heap);
    g_field_allocation_heap = 0;

    if (g_texture_cache != reinterpret_cast<LibTextureCache*>(EE_SCRATCHPAD))
    {
        ::operator delete(g_texture_cache);
    }

    g_texture_cache = 0;
    delete g_screen_text;
    g_screen_text = 0;
    delete g_field_runtime;
    g_field_runtime = 0;
    lib_object_detach_owner(g_image_registry);

    if (g_image_registry != 0)
    {
        g_image_registry->destroy();
        g_image_registry = 0;
    }

    func_00433AA0();
    resident_exchange_allocation_heap(0);
    resident_thread_set_running(g_scheduler, 1);
    void* directory = resident_get_entry_table(resident_get_system());
    FieldClass150DB0* saved = reinterpret_cast<FieldClass150DB0*>(resident_find_entry(directory, 5));
    ResidentCheckedRecord* checked = reinterpret_cast<ResidentCheckedRecord*>(resident_find_entry(directory, 1));

    if (saved == 0)
    {
        resident_input_reset_seconds(g_input_system);
        context->unk6c = ::new (0) ResidentHeap;
        resident_heap_create_memory(static_cast<ResidentHeap*>(context->unk6c), 0x40C00);
        void* previous_heap = resident_exchange_allocation_heap(context->unk6c);
        LibBufferOwner* buffers = ::new (0) LibBufferOwner;
        func_0040AFA0();
        resident_store_entry(directory, buffers, 7);
        LibCharacterRecord* output = reinterpret_cast<LibCharacterRecord*>(resident_find_entry(directory, 2));
        LibCharacterEquipment* input = reinterpret_cast<LibCharacterEquipment*>(resident_find_entry(directory, 3));
        func_004076D0(&output[0], &input[0], 1);
        func_004076D0(&output[1], &input[1], 0);
        func_004076D0(&output[2], &input[2], 0);
        func_004076D0(&output[3], &input[3], 0);
        func_004076D0(&output[4], &input[4], 0);
        func_004076D0(&output[5], &input[5], 0);
        func_004076D0(&output[6], &input[6], 0);
        func_004076D0(&output[7], &input[7], 0);
        context->unk74 = ::new (0) ResidentHeap;
        func_0040B250();
        func_00291B80();
        resident_exchange_allocation_heap(previous_heap);
    }
    else
    {
        context->unk6c = saved->context6c;
        context->unk74 = saved->context74;
    }

    D_001B6698 = static_cast<ResidentHeap*>(context->unk6c);
    void* previous_heap = resident_exchange_allocation_heap(context->unk6c);
    LibClass178B10* temporary = ::new (0) LibClass178B10(768);
    g_image_registry = temporary;
    g_update_list->append_node(temporary, -1);
    resident_exchange_allocation_heap(previous_heap);

    if (saved == 0)
    {
        FieldRuntimeState* state = new FieldRuntimeState;
        resident_store_entry(directory, state, 4);
    }

    D_001B65B0 = 1;
    D_001B65B4 = 2;
    previous_heap = resident_exchange_allocation_heap(context->unk6c);
    context->unk70 = ::new (0) ResidentHeap;
    resident_exchange_allocation_heap(previous_heap);
    resident_heap_create_memory(static_cast<ResidentHeap*>(context->unk70), 0x600000);
    resident_exchange_allocation_heap(context->unk70);
    s32 unused_space = D_3E6880 - D_36FA80;

    if (unused_space > 0x800)
    {
        context->unk78 = ::new (0) ResidentHeap;
        resident_heap_set_range(context->unk78, reinterpret_cast<void*>(reinterpret_cast<u32>(D_36FA80) + 0x200), unused_space - 0x800);
    }

    func_002B41A0(g_float_track_pool, 900);
    func_002B5390(g_float_curve_track_pool, 901);
    func_002B6310(g_quaternion_curve_track_pool, 902);
    func_002B47C0(g_vector_track_pool, 2300);
    func_002B4DF0(reinterpret_cast<FieldTrackPool<FieldClass177EE0>*>(g_slerp_quaternion_track_pool), 2801);
    func_002B5870(g_vector_curve_track_pool, 4702);
    func_002B5E20(g_float_quaternion_track_pool, 3703);
    func_002B6820(g_quaternion_track_pool, 2201);
    func_002B0D80(context, 0, 0x7F000000);
    D_001B6510 = 0;
    D_001B6518 = 0;
    FieldDisplayManagerState* display = static_cast<FieldDisplayManagerState*>(g_renderer);
    display->light_list = g_light_list;
    g_light_list->manager = g_display_manager;
    static_cast<FieldDisplayManagerState*>(g_renderer)->unk4464->unkaf = 0;
    static_cast<FieldDisplayManagerState*>(g_renderer)->unk4468->unkaf = 0;
    FieldDisplaySlot* slot = static_cast<FieldDisplayManagerState*>(g_renderer)->unk4464;

    if (slot != 0)
    {
        slot->unkaf = 1;
    }

    slot = static_cast<FieldDisplayManagerState*>(g_renderer)->unk4468;

    if (slot != 0)
    {
        slot->unkaf = 1;
    }

    func_0045F5E0();

    if (saved == 0)
    {
        FieldLoaderState* state = new FieldLoaderState;
        resident_store_entry(directory, state, 6);
    }

    FieldInputState* input = ::new (0) FieldInputState;
    context->input = reinterpret_cast<ResidentContextInput10*>(input);
    reinterpret_cast<FieldInputState*>(context->input)->clear(1);
    g_update_list->append_node(context->input, -1);
    ResidentContextRef* reference = ::new (0) ResidentContextRef;

    if (reference != 0)
    {
        reference->context = context;
        reference->unk04 = reinterpret_cast<ResidentCheckedRecord*>(resident_find_entry(resident_get_entry_table(resident_get_system()), 1));
    }

    g_field_context_ref = reference;
    context->unk2c = reinterpret_cast<FieldResourceList14*>(::new (0) FieldClass150E10);
    g_update_list->append_node(context->unk2c, -1);
    context->unk30 = ::new (0) FieldResourceLoaderList;
    g_update_list->append_node(context->unk30, -1);
    context->unk08 = reinterpret_cast<ResidentContext08*>(::new (0) FieldClass153CD0);
    g_update_list->append_node(context->unk08, -1);

    if (saved == 0)
    {
        context->unk14 = new FieldClass152410;
    }
    else
    {
        context->unk14 = saved->context14;
    }

    g_update_list->append_node(context->unk14, -1);
    FieldClass1516A0* script = ::new (0) FieldClass1516A0;
    context->unk38 = reinterpret_cast<ResidentContextObject38*>(script);

    if (saved != 0)
    {
        FieldClass150DC0* destination = reinterpret_cast<FieldClass150DC0*>(context->unk38);
        FieldClass150DC0* source = &saved->script;
        *destination = *source;
        reinterpret_cast<FieldClass150DC0*>(context->unk38)->owner = 0;
    }

    g_update_list->append_node(context->unk38, -1);
    g_field_runtime->character_names = static_cast<FieldCharacterNames*>(reinterpret_cast<FieldClass1516A0*>(context->unk38));

    if (saved == 0)
    {
        context->unk64 = reinterpret_cast<ResidentContextObject64*>(new FieldClass15B0E0);
    }
    else
    {
        context->unk64 = saved->context64;
    }

    g_update_list->append_node(context->unk64, -1);

    if (saved == 0)
    {
        context->unk04 = new FieldClass14FE30;
    }
    else
    {
        context->unk04 = saved->context04;
    }

    g_update_list->append_node(static_cast<FieldListObject*>(static_cast<FieldClass14FE30*>(context->unk04)), -1);
    context->unk44 = reinterpret_cast<ResidentContextObject52*>(::new (0) FieldClass1537C0);
    FieldClass1537C0* camera_controller = reinterpret_cast<FieldClass1537C0*>(context->unk44);
    camera_controller->unk51_0 = 0;
    camera_controller->unk20 = 10.0f;
    camera_controller->unk34 = 0;
    camera_controller->unk3c = 0;
    camera_controller->unk51_2 = 0;
    g_update_list->append_node(context->unk44, -1);

    if (saved == 0)
    {
        context->unk4c = new FieldClass154CC0;
    }
    else
    {
        context->unk4c = saved->context4c;
    }

    g_update_list->append_node(context->unk4c, -1);

    if (saved == 0)
    {
        context->unk3c = new FieldClass1505F0;
    }
    else
    {
        context->unk3c = saved->context3c;
    }

    if (saved == 0)
    {
        context->unk34 = new FieldClass1522C0;
    }
    else
    {
        context->unk34 = saved->context34;
    }

    g_update_list->append_node(context->unk34, -1);

    if (saved == 0)
    {
        context->unk58 = reinterpret_cast<ResidentContextObject58*>(new FieldClass1557B0);
    }
    else
    {
        context->unk58 = static_cast<ResidentContextObject58*>(saved->context58);
    }

    g_update_list->append_node(context->unk58, -1);
    context->unk48 = ::new (0) FieldClass1534B0;
    static_cast<LibUpdateList*>(g_renderer)->append_node(context->unk48, -1);
    context->unk40 = ::new (0) FieldClass153590;
    g_update_list->append_node(context->unk40, -1);
    context->unk20 = ::new (0) FieldClass156B50;
    g_update_list->append_node(context->unk20, -1);

    if (saved == 0)
    {
        context->object_slots = new FieldObjectSlotOwner;
    }
    else
    {
        context->object_slots = saved->object_slots;
    }

    g_update_list->append_node(context->object_slots, -1);

    if (saved == 0)
    {
        previous_heap = resident_exchange_allocation_heap(context->unk6c);
        context->unk24 = ::new (0) ResidentSoundBankSet;
        resident_exchange_allocation_heap(previous_heap);
    }
    else
    {
        context->unk24 = saved->context24;
    }

    reinterpret_cast<FieldClass1516A0*>(context->unk38)->refresh_field_character_state();
    s32 extra_budget = resident_sound_bank_set_get_pick_cost(static_cast<ResidentSoundBankSet*>(context->unk24));

    if (extra_budget > 0)
    {
        resident_sound_bank_set_pick_variants(static_cast<ResidentSoundBankSet*>(context->unk24), extra_budget + 300);
    }

    if (saved == 0)
    {
        context->unk54 = new FieldClass154E90;
    }
    else
    {
        context->unk54 = saved->context54;
    }

    g_update_list->append_node(context->unk54, -1);

    if (saved == 0)
    {
        context->unk28 = new FieldClass15B800;
    }
    else
    {
        context->unk28 = saved->context28;
    }

    func_002D9F80(static_cast<FieldState2D9F80*>(context->unk28));
    g_update_list->append_node(context->unk28, -1);

    if (saved == 0)
    {
        context->unk68 = new FieldClass159010;
    }
    else
    {
        context->unk68 = saved->context68;
    }

    FieldVec4A initial;
    initial.x = 0.0f;
    initial.y = -320.0f;
    initial.z = 160.0f;
    static_cast<FieldClass152410*>(context->unk14)->unk30.unk10 = initial;
    func_002263B0(static_cast<FieldClass152410*>(context->unk14));

    if (saved == 0)
    {
        context->unk18 = new FieldClass152350;
        static_cast<FieldClass152350*>(context->unk18)->unk74 = 0;
        static_cast<LibUpdateList*>(static_cast<FieldClass14FE30*>(context->unk04))->append_node(context->unk18, -1);
    }
    else
    {
        context->unk18 = func_001DEE30(reinterpret_cast<FieldFlaggedListObject*>(context->unk04), 0, 0x10);
        func_00204DC0(context->unk18);
    }

    if (saved == 0)
    {
        func_0020F230(reinterpret_cast<FieldClass1516A0*>(context->unk38), 0, 0x80000000, 0, 0, 0, 0, 30.0f, 0.0f, 0.0f);
        void* created = 0;

        s32 mode = checked->unk25_4_5;

        switch (static_cast<u8>(mode))
        {
        case 0:
        {
            FieldClass15BBB0* camera = ::new (0) FieldClass15BBB0;

            FieldVec4A origin(0.0f, 0.0f, 0.0f, 0.0f);
            camera->unk9c0 = 0x57;
            camera->unk9d0 = origin;
            camera->unk9e0 = 0;
            camera->unk9e4 = 0;
            camera->unk9e8 = 0;
            strcpy_guess(camera->name, g_field_default_camera_name);
            camera->unk9fd_0 = 1;
            camera->unk9ca = 0;
            static_cast<LibUpdateList*>(g_renderer)->append_node(camera, -1);
            break;
        }
        case 1:
            func_00254230(g_field_context_ref->context->unk44, 7, 2, 0.0f);
            break;
        case 2:
            created = func_00258C90(context->unk08, 0, 1, 1);
            break;
        }

        if (created != 0)
        {
            static_cast<ResidentContextObject52*>(created)->unk40 = 0x4000;
        }
    }
    else
    {
        func_0020F230(reinterpret_cast<FieldClass1516A0*>(context->unk38), 0, 0x80000000, 0x80000000, 0, 0, 0, 0.0f, 0.0f, 0.0f);
        FieldLoaderState* state = reinterpret_cast<FieldLoaderState*>(resident_find_entry(directory, 6));

        switch (state->state)
        {
        case 3:
            state->state = 2;
        case 2:
        {
            FieldContextResourceLoader* loader = new FieldContextResourceLoader;

            if (loader->unk30_0)
            {
                if (loader->requests != 0)
                {
                    delete[] loader->requests;
                }

                loader->requests = new (0) FieldSceneResourceRequest[3];
            }
            else
            {
                previous_heap = resident_exchange_allocation_heap(g_field_context_ref->context->unk6c);

                if (loader->requests != 0)
                {
                    delete[] loader->requests;
                }

                loader->requests = new (0) FieldSceneResourceRequest[3];
                resident_exchange_allocation_heap(previous_heap);
            }

            loader->request_capacity = 3;
            u8 kinds = 0;
            s32 command_count = state->command_count;

            for (s32 i = 0; i < command_count; i++)
            {
                FieldLoaderCommand* command = &state->commands[i];
                field_append_loaded_resource(loader, command->buffer_address, command->kind, command->option & 1);

                switch (command->kind)
                {
                case 1:
                    kinds |= 1;
                    break;
                case 0:
                    kinds |= 2;
                    break;
                case 2:
                    kinds |= 4;
                    break;
                }
            }

            const u32 present_kinds = kinds;
            s32 added = 0;

            if (!(present_kinds & 2) && (s32)resident_get_resource_size(g_resource_archive, D_303CB0[saved->resource_index].file_key) > 0x800)
            {
                field_append_file_request(loader, D_303CB0[saved->resource_index].file_key, 0);
                added++;
            }

            if (!(present_kinds & 1))
            {
                FieldSceneResourceRequest* record = field_append_file_request(loader, D_303CB0[saved->resource_index].file_key + 1, 1);
                added++;
                record->byte_capacity = (D_303CB0[saved->resource_index].byte_count + 0x7FF) & ~0x7FF;
            }

            if (!(present_kinds & 4))
            {
                field_append_file_request(loader, func_002D4B30(saved->resource_index, 0), 2);
                added++;
            }

            loader->completion_callback = static_cast<FieldClass1DD400*>(reinterpret_cast<FieldClass153CD0*>(context->unk08));
            loader->resource_index = saved->resource_index;
            loader->load_auxiliary = 1;

            if (added != 0)
            {
                static_cast<LibUpdateList&>(*static_cast<FieldResourceLoaderList*>(context->unk30)).append_node(loader, -1);
                return;
            }

            loader->request_state = 1;
            loader->func_001DDB30(0);
            loader->advance_requests();
            loader->finish_requests();
            break;
        }
        }
    }
}

/**
 * @brief Store clamped Fol and refresh its checksum when the saved record is valid.
 * @param record Checked resident record.
 * @param fol Fol value to store, limited to zero through 99,999,999.
 */
extern "C" void field_set_checked_fol(ResidentCheckedRecord* record, s32 fol)
{
    u16 checksum = record->checksum;
    const u8* end = reinterpret_cast<const u8*>(&record->checksum);
    const u8* data = record->unk26;

    if (checksum == lib_compute_checksum(record->checksum_seed, data, end - data))
    {
        fol += 40597;
        fol = clamp(fol, 40597, 100040596);
        fol -= 40597;
        record->encoded_fol = fol ^ 0x7CE3C7F7;
        record->checksum_seed = resident_next_random_word();
        end = reinterpret_cast<const u8*>(&record->checksum);
        data = record->unk26;
        record->checksum = lib_compute_checksum(record->checksum_seed, data, end - data);
    }
}

/**
 * @brief Clear the 32 runtime flags addressed by script keys starting at 0x5000.
 * @param values Runtime resource section containing the flags.
 */
extern "C" void field_clear_flags_5000(FieldRuntimeValues* values)
{
    memset_guess(values->flags_5000, 0, sizeof(values->flags_5000));
}

/** @brief Disable display blending and restore the default alpha. */
FieldDisplayBlendNode::~FieldDisplayBlendNode()
{
    LibCameraContext* state = g_display;
    state->blend_enabled = 0;
    state->blend_alpha = 0.5f;
}

/**
 * @brief Report this object's default list kind.
 * @return Always 14.
 */
s32 FieldDisplayBlendNode::get_default_list_kind()
{
    return 14;
}

/** @brief Rebuild the display drawing commands. */
void FieldDisplayBlendNode::update()
{
    g_display->refresh_scaled_packets();
}

/**
 * @brief Append an already loaded resource when a request slot remains.
 * @param loader Resource loader.
 * @param buffer_address Address of the resource buffer.
 * @param kind Resource kind stored in the request.
 * @param release_buffer Low bit selects whether to free the buffer on release.
 */
extern "C" void field_append_loaded_resource(FieldContextResourceLoader* loader, u32 buffer_address, u8 kind, u32 release_buffer)
{
    if (loader->request_count < loader->request_capacity)
    {
        loader->requests[loader->request_count].reset_request();
        FieldSceneResourceRequest* record = &loader->requests[loader->request_count];
        record->buffer_base = buffer_address;
        record->unk08_0 = 1;
        loader->requests[loader->request_count].unk16_1 = release_buffer;
        loader->requests[loader->request_count].unk16_0 = 1;
        loader->requests[loader->request_count].slot_index = loader->request_count;
        loader->requests[loader->request_count].kind = kind;
        loader->request_count++;
    }
}

#include "overlays/lib/vector_inlines.h"

/** 32-byte keyframe of FieldClass159810: a key and a value at offset 0x10. */
struct FieldTrackKey159810
{
    /** @brief Leave the keyframe uninitialized. */
    FieldTrackKey159810();

    float key;
    FieldVec4B value;
};

/** Partial 48-byte keyframe of FieldClass1598A0 with its key first. */
struct FieldTrackKey1598A0
{
    /** @brief Leave the keyframe uninitialized. */
    FieldTrackKey1598A0();

    float key;
    u8 unk04[0xC];
    FieldVec4B value;
    u8 unk20[0x10];
};

/** Partial 32-byte keyframe of FieldClass159660 with its key first. */
struct FieldTrackKey159660
{
    /** @brief Leave the keyframe uninitialized. */
    FieldTrackKey159660();

    float key;
    u8 unk04[0xC];
    FieldVec4B value;
};

/** 8-byte packed keyframe of FieldClass159540: three halfword values and a halfword key. */
struct FieldTrackKey159540
{
    /**
     * @brief Copy the values and key.
     * @param entry Entry to copy.
     * @return This entry.
     */
    FieldTrackKey159540& operator=(const FieldTrackKey159540& entry)
    {
        unk00[0] = entry.unk00[0];
        unk00[1] = entry.unk00[1];
        unk00[2] = entry.unk00[2];
        key = entry.key;
        return *this;
    }

    s16 unk00[3];
    s16 key;
};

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
 * @brief Return a FieldClass1595D0 keyframe.
 * @param object Sequence receiver.
 * @param index Entry index.
 * @return Entry.
 */
static inline const FieldTrackKey1595D0* entry_1595D0(const FieldSequenceState40* object, s32 index)
{
    return &static_cast<const FieldTrackKey1595D0*>(object->unk04)[index];
}

/**
 * @brief Return a FieldClass159780 keyframe.
 * @param object Sequence receiver.
 * @param index Entry index.
 * @return Entry.
 */
static inline const FieldTrackKey159780* entry_159780(const FieldSequenceState20* object, s32 index)
{
    return &static_cast<const FieldTrackKey159780*>(object->unk04)[index];
}

/**
 * @brief Return a FieldClass159810 keyframe.
 * @param object Sequence receiver.
 * @param index Entry index.
 * @return Entry.
 */
static inline const FieldTrackKey159810* entry_159810(const FieldSequenceState30* object, s32 index)
{
    return &static_cast<const FieldTrackKey159810*>(object->unk04)[index];
}

/**
 * @brief Return a FieldClass1598A0 keyframe.
 * @param object Sequence receiver.
 * @param index Entry index.
 * @return Entry.
 */
static inline const FieldTrackKey1598A0* entry_1598A0(const FieldSequenceState40* object, s32 index)
{
    return &static_cast<const FieldTrackKey1598A0*>(object->unk04)[index];
}

/**
 * @brief Return a FieldClass159660 keyframe.
 * @param object Sequence receiver.
 * @param index Entry index.
 * @return Entry.
 */
static inline const FieldTrackKey159660* entry_159660(const FieldSequenceState30* object, s32 index)
{
    return &static_cast<const FieldTrackKey159660*>(object->unk04)[index];
}

/**
 * @brief Return a FieldClass159540 keyframe.
 * @param object Sequence receiver.
 * @param index Entry index.
 * @return Entry.
 */
static inline const FieldTrackKey159540* entry_159540(const FieldSequenceState10* object, s32 index)
{
    return &static_cast<const FieldTrackKey159540*>(object->unk04)[index];
}

/**
 * @brief Return a FieldClass159540 keyframe's key.
 * @param object Sequence receiver.
 * @param index Entry index.
 * @return Key as a float.
 */
static inline float key_159540(const FieldSequenceState10* object, s32 index)
{
    return entry_159540(object, index)->key;
}

/**
 * @brief Return a FieldClass1596F0 keyframe.
 * @param object Sequence receiver.
 * @param index Entry index.
 * @return Entry.
 */
static inline const FieldTrackKey1596F0* entry_1596F0(const FieldSequenceState10* object, s32 index)
{
    return &static_cast<const FieldTrackKey1596F0*>(object->unk04)[index];
}

/**
 * @brief Allocate the pool's tracks, mark them pooled and clear the used bitmap.
 * @param pool Pool to fill.
 * @param count Number of tracks.
 * @return One on success, or zero when the tracks could not be allocated.
 */
extern "C" s32 func_002B41A0(FieldTrackPool<FieldClass177F70>* pool, s32 count)
{
    s32 index;
    s32 words;
    s32 word;
    pool->items = new (0) FieldClass177F70[count];

    if (pool->items == 0)
    {
        return 0;
    }

    for (index = 0; index < count; index++)
    {
        pool->items[index].state.pooled = true;
    }

    if (!pool->external)
    {
        delete[] pool->used;
    }

    pool->capacity = count;
    pool->words = (u32)(count + 63) >> 6;
    pool->used = new (0) u64[pool->words];
    pool->external = false;
    pool->count = count;
    pool->unk04 = 0;
    words = pool->words;

    for (word = 0; word < words; word++)
    {
        pool->used[word] = 0;
    }

    return 1;
}

FieldClass177F70::~FieldClass177F70()
{
}

/** @brief Construct the track. */
FieldClass177F70::FieldClass177F70()
{
}



/**
 * @brief Release every track in the pool and its storage.
 * @param pool Pool to clear.
 */
extern "C" void func_002B4620(FieldTrackPool<FieldClass177F70>* pool)
{
    s32 count = pool->count;
    s32 index;

    for (index = 0; index < count; index++)
    {
        pool->items[index].state.pooled = false;
    }

    delete[] pool->items;

    if (!pool->external)
    {
        delete[] pool->used;
        pool->used = 0;
    }

    pool->items = 0;
    pool->count = 0;
}

/**
 * @brief Allocate the pool's tracks, mark them pooled and clear the used bitmap.
 * @param pool Pool to fill.
 * @param count Number of tracks.
 * @return One on success, or zero when the tracks could not be allocated.
 */
extern "C" s32 func_002B47C0(FieldTrackPool<FieldClass159390>* pool, s32 count)
{
    s32 index;
    s32 words;
    s32 word;
    pool->items = new (0) FieldClass159390[count];

    if (pool->items == 0)
    {
        return 0;
    }

    for (index = 0; index < count; index++)
    {
        pool->items[index].state.pooled = true;
    }

    if (!pool->external)
    {
        delete[] pool->used;
    }

    pool->capacity = count;
    pool->words = (u32)(count + 63) >> 6;
    pool->used = new (0) u64[pool->words];
    pool->external = false;
    pool->count = count;
    pool->unk04 = 0;
    words = pool->words;

    for (word = 0; word < words; word++)
    {
        pool->used[word] = 0;
    }

    return 1;
}

FieldClass159390::~FieldClass159390()
{
}

/** @brief Construct the track. */
FieldClass159390::FieldClass159390()
{
}



/**
 * @brief Release every track in the pool and its storage.
 * @param pool Pool to clear.
 */
extern "C" void func_002B4C50(FieldTrackPool<FieldClass159390>* pool)
{
    s32 count = pool->count;
    s32 index;

    for (index = 0; index < count; index++)
    {
        pool->items[index].state.pooled = false;
    }

    delete[] pool->items;

    if (!pool->external)
    {
        delete[] pool->used;
        pool->used = 0;
    }

    pool->items = 0;
    pool->count = 0;
}

/**
 * @brief Allocate the pool's tracks, mark them pooled and clear the used bitmap.
 * @param pool Pool to fill.
 * @param count Number of tracks.
 * @return One on success, or zero when the tracks could not be allocated.
 */
extern "C" s32 func_002B4DF0(FieldTrackPool<FieldClass177EE0>* pool, s32 count)
{
    s32 index;
    s32 words;
    s32 word;
    pool->items = new (0) FieldClass177EE0[count];

    if (pool->items == 0)
    {
        return 0;
    }

    for (index = 0; index < count; index++)
    {
        pool->items[index].state.pooled = true;
    }

    if (!pool->external)
    {
        delete[] pool->used;
    }

    pool->capacity = count;
    pool->words = (u32)(count + 63) >> 6;
    pool->used = new (0) u64[pool->words];
    pool->external = false;
    pool->count = count;
    pool->unk04 = 0;
    words = pool->words;

    for (word = 0; word < words; word++)
    {
        pool->used[word] = 0;
    }

    return 1;
}

FieldClass177EE0::~FieldClass177EE0()
{
}

/** @brief Construct the track. */
FieldClass177EE0::FieldClass177EE0()
{
}


/**
 * @brief Release every track in the pool and its storage.
 * @param pool Pool to clear.
 */
extern "C" void func_002B51F0(FieldTrackPool<FieldClass177EE0>* pool)
{
    s32 count = pool->count;
    s32 index;

    for (index = 0; index < count; index++)
    {
        pool->items[index].state.pooled = false;
    }

    delete[] pool->items;

    if (!pool->external)
    {
        delete[] pool->used;
        pool->used = 0;
    }

    pool->items = 0;
    pool->count = 0;
}

/**
 * @brief Allocate the pool's tracks, mark them pooled and clear the used bitmap.
 * @param pool Pool to fill.
 * @param count Number of tracks.
 * @return One on success, or zero when the tracks could not be allocated.
 */
extern "C" s32 func_002B5390(FieldTrackPool<FieldClass177C70>* pool, s32 count)
{
    s32 index;
    s32 words;
    s32 word;
    pool->items = new (0) FieldClass177C70[count];

    if (pool->items == 0)
    {
        return 0;
    }

    for (index = 0; index < count; index++)
    {
        pool->items[index].unk2b_2 = true;
    }

    if (!pool->external)
    {
        delete[] pool->used;
    }

    pool->capacity = count;
    pool->words = (u32)(count + 63) >> 6;
    pool->used = new (0) u64[pool->words];
    pool->external = false;
    pool->count = count;
    pool->unk04 = 0;
    words = pool->words;

    for (word = 0; word < words; word++)
    {
        pool->used[word] = 0;
    }

    return 1;
}

/** @brief Construct the keyframe object. */
FieldClass177C70::FieldClass177C70()
{
}

/**
 * @brief Release every track in the pool and its storage.
 * @param pool Pool to clear.
 */
extern "C" void func_002B56D0(FieldTrackPool<FieldClass177C70>* pool)
{
    s32 count = pool->count;
    s32 index;

    for (index = 0; index < count; index++)
    {
        pool->items[index].unk2b_2 = false;
    }

    delete[] pool->items;

    if (!pool->external)
    {
        delete[] pool->used;
        pool->used = 0;
    }

    pool->items = 0;
    pool->count = 0;
}

/**
 * @brief Allocate the pool's tracks, mark them pooled and clear the used bitmap.
 * @param pool Pool to fill.
 * @param count Number of tracks.
 * @return One on success, or zero when the tracks could not be allocated.
 */
extern "C" s32 func_002B5870(FieldTrackPool<FieldClass159130>* pool, s32 count)
{
    s32 index;
    s32 words;
    s32 word;
    pool->items = new (0) FieldClass159130[count];

    if (pool->items == 0)
    {
        return 0;
    }

    for (index = 0; index < count; index++)
    {
        pool->items[index].state.pooled = true;
    }

    if (!pool->external)
    {
        delete[] pool->used;
    }

    pool->capacity = count;
    pool->words = (u32)(count + 63) >> 6;
    pool->used = new (0) u64[pool->words];
    pool->external = false;
    pool->count = count;
    pool->unk04 = 0;
    words = pool->words;

    for (word = 0; word < words; word++)
    {
        pool->used[word] = 0;
    }

    return 1;
}

FieldClass159130::~FieldClass159130()
{
}

/** @brief Construct the track. */
FieldClass159130::FieldClass159130()
{
}


/**
 * @brief Release every track in the pool and its storage.
 * @param pool Pool to clear.
 */
extern "C" void func_002B5C80(FieldTrackPool<FieldClass159130>* pool)
{
    s32 count = pool->count;
    s32 index;

    for (index = 0; index < count; index++)
    {
        pool->items[index].state.pooled = false;
    }

    delete[] pool->items;

    if (!pool->external)
    {
        delete[] pool->used;
        pool->used = 0;
    }

    pool->items = 0;
    pool->count = 0;
}

/**
 * @brief Allocate the pool's tracks, mark them pooled and clear the used bitmap.
 * @param pool Pool to fill.
 * @param count Number of tracks.
 * @return One on success, or zero when the tracks could not be allocated.
 */
extern "C" s32 func_002B5E20(FieldTrackPool<FieldClass177BE0>* pool, s32 count)
{
    s32 index;
    s32 words;
    s32 word;
    pool->items = new (0) FieldClass177BE0[count];

    if (pool->items == 0)
    {
        return 0;
    }

    for (index = 0; index < count; index++)
    {
        pool->items[index].state.pooled = true;
    }

    if (!pool->external)
    {
        delete[] pool->used;
    }

    pool->capacity = count;
    pool->words = (u32)(count + 63) >> 6;
    pool->used = new (0) u64[pool->words];
    pool->external = false;
    pool->count = count;
    pool->unk04 = 0;
    words = pool->words;

    for (word = 0; word < words; word++)
    {
        pool->used[word] = 0;
    }

    return 1;
}

FieldClass177BE0::~FieldClass177BE0()
{
}

FieldClass177BE0::FieldClass177BE0()
{
}

/**
 * @brief Release every track in the pool and its storage.
 * @param pool Pool to clear.
 */
extern "C" void func_002B6180(FieldTrackPool<FieldClass177BE0>* pool)
{
    s32 count = pool->count;
    s32 index;

    for (index = 0; index < count; index++)
    {
        pool->items[index].state.pooled = false;
    }

    delete[] pool->items;

    if (!pool->external)
    {
        delete[] pool->used;
        pool->used = 0;
    }

    pool->items = 0;
    pool->count = 0;
}

/**
 * @brief Allocate the pool's tracks, mark them pooled and clear the used bitmap.
 * @param pool Pool to fill.
 * @param count Number of tracks.
 * @return One on success, or zero when the tracks could not be allocated.
 */
extern "C" s32 func_002B6310(FieldTrackPool<FieldClass174440>* pool, s32 count)
{
    s32 index;
    s32 words;
    s32 word;
    pool->items = new (0) FieldClass174440[count];

    if (pool->items == 0)
    {
        return 0;
    }

    for (index = 0; index < count; index++)
    {
        pool->items[index].state.pooled = true;
    }

    if (!pool->external)
    {
        delete[] pool->used;
    }

    pool->capacity = count;
    pool->words = (u32)(count + 63) >> 6;
    pool->used = new (0) u64[pool->words];
    pool->external = false;
    pool->count = count;
    pool->unk04 = 0;
    words = pool->words;

    for (word = 0; word < words; word++)
    {
        pool->used[word] = 0;
    }

    return 1;
}

FieldClass174440::~FieldClass174440()
{
}

FieldClass174440::FieldClass174440()
{
}

/**
 * @brief Release every track in the pool and its storage.
 * @param pool Pool to clear.
 */
extern "C" void func_002B6680(FieldTrackPool<FieldClass174440>* pool)
{
    s32 count = pool->count;
    s32 index;

    for (index = 0; index < count; index++)
    {
        pool->items[index].state.pooled = false;
    }

    delete[] pool->items;

    if (!pool->external)
    {
        delete[] pool->used;
        pool->used = 0;
    }

    pool->items = 0;
    pool->count = 0;
}

/**
 * @brief Allocate the pool's tracks, mark them pooled and clear the used bitmap.
 * @param pool Pool to fill.
 * @param count Number of tracks.
 * @return One on success, or zero when the tracks could not be allocated.
 */
extern "C" s32 func_002B6820(FieldTrackPool<FieldClass1730F0>* pool, s32 count)
{
    s32 index;
    s32 words;
    s32 word;
    pool->items = new (0) FieldClass1730F0[count];

    if (pool->items == 0)
    {
        return 0;
    }

    for (index = 0; index < count; index++)
    {
        pool->items[index].state.pooled = true;
    }

    if (!pool->external)
    {
        delete[] pool->used;
    }

    pool->capacity = count;
    pool->words = (u32)(count + 63) >> 6;
    pool->used = new (0) u64[pool->words];
    pool->external = false;
    pool->count = count;
    pool->unk04 = 0;
    words = pool->words;

    for (word = 0; word < words; word++)
    {
        pool->used[word] = 0;
    }

    return 1;
}

FieldClass1730F0::~FieldClass1730F0()
{
}

FieldClass1730F0::FieldClass1730F0()
{
}

/**
 * @brief Release every track in the pool and its storage.
 * @param pool Pool to clear.
 */
extern "C" void func_002B6BA0(FieldTrackPool<FieldClass1730F0>* pool)
{
    s32 count = pool->count;
    s32 index;

    for (index = 0; index < count; index++)
    {
        pool->items[index].state.pooled = false;
    }

    delete[] pool->items;

    if (!pool->external)
    {
        delete[] pool->used;
        pool->used = 0;
    }

    pool->items = 0;
    pool->count = 0;
}

/**
 * @brief Evaluate the segment at a key.
 * @param key Evaluation key.
 * @return Evaluated vector.
 */
FieldVec4B FieldClass159080::func_slot0c(float key)
{
    return func_4B1640(this, key);
}

void FieldClass159130::func_001DF230()
{
    if (this != 0)
    {
        if (state.pooled)
        {
            func_slot94();
        }
        else
        {
            delete this;
        }
    }
}

void FieldClass159130::func_slot94()
{
    func_002B9090(this);
    func_002B91F0(g_vector_curve_track_pool, this);
}

float FieldClass1591D0::func_002B6DF0(float key)
{
    return func_4B16C0(this, key);
}

void FieldClass159390::func_001DF230()
{
    if (this != 0)
    {
        if (state.pooled)
        {
            func_slot84();
        }
        else
        {
            delete this;
        }
    }
}

void FieldClass159390::func_slot84()
{
    func_002B87A0(this);
    func_002B91A0(g_vector_track_pool, this);
}

void FieldClass159300::func_002B83C0()
{
    unk90 = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    FieldClass159780::func_002B83C0();
}

/**
 * @brief Evaluate the track at a key and cache the value and its change per second.
 * @param key Evaluation key.
 * @return Evaluated vector.
 */
FieldVec4A FieldClass159300::func_slot80(float key)
{
    s32 lower;
    s32 upper;
    float wrapped_key;
    u8 extrapolate;

    if (!unk04 || !state.key_count)
    {
        return FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    }

    if (state.search_index >= state.key_capacity)
    {
        state.search_index = 0;
    }

    if (state.key_count == 1 && (!(key < static_cast<FieldTrackKey159780*>(unk04)[0].value.w) || state.before_mode != 6))
    {
        return *reinterpret_cast<FieldVec4A*>(&static_cast<FieldTrackKey159780*>(unk04)[0].value);
    }

    if (key < static_cast<FieldTrackKey159780*>(unk04)[0].value.w && state.before_mode == 6)
    {
        upper = 0;
        wrapped_key = key;
        lower = -1;
    }
    else
    {
        wrapped_key = func_002B8110(key);

        if (state.before_mode == 0 && state.cycle_count < 0)
        {
            return *reinterpret_cast<FieldVec4A*>(&static_cast<FieldTrackKey159780*>(unk04)[0].value);
        }

        if (state.after_mode == 0 && state.cycle_count > 0)
        {
            return *reinterpret_cast<FieldVec4A*>(&static_cast<FieldTrackKey159780*>(unk04)[state.key_count - 1].value);
        }

        extrapolate = func_002B81F0(wrapped_key, &lower, &upper);

        if (extrapolate)
        {
            wrapped_key = key;
        }
    }

    if (state.segment_lower != lower || state.segment_upper != upper)
    {
        state.segment_lower = lower;
        state.segment_upper = upper;
        FieldVec4B* first = lower >= 0 ? &static_cast<FieldTrackKey159780*>(unk04)[lower].value : &unk10;
        history.func_002B7E00();
        history.func_002B7560(first->w, reinterpret_cast<const FieldVec4A*>(first));
        s32 last = state.key_count - 1;
        s32 upper_index = upper;

        if (upper_index == last && ((!(key < static_cast<FieldTrackKey159780*>(unk04)[0].value.w) && state.after_mode == 2) ||
            (key < static_cast<FieldTrackKey159780*>(unk04)[0].value.w && state.before_mode == 2)))
        {
            FieldTrackKey159780* entries = static_cast<FieldTrackKey159780*>(unk04);
            FieldTrackKey159780* second = entries + upper_index;
            history.func_002B7560(second->value.w, reinterpret_cast<const FieldVec4A*>(&entries[0].value));
        }
        else if (lower < upper_index)
        {
            FieldTrackKey159780* second = static_cast<FieldTrackKey159780*>(unk04) + upper_index;
            history.func_002B7560(second->value.w, reinterpret_cast<const FieldVec4A*>(&second->value));
        }
        else
        {
            FieldTrackKey159780* second = static_cast<FieldTrackKey159780*>(unk04) + last;
            history.func_002B7560(second->value.w, reinterpret_cast<const FieldVec4A*>(&static_cast<FieldTrackKey159780*>(unk04)[upper_index].value));
        }
    }

    FieldVec4B result = history.func_slot0c(wrapped_key);

    if ((state.before_mode == 5 && state.cycle_count < 0) || (state.after_mode == 5 && state.cycle_count > 0))
    {
        FieldVec4B delta = track_vector_difference(static_cast<FieldTrackKey159780*>(unk04)[state.key_count - 1].value, static_cast<FieldTrackKey159780*>(unk04)[0].value);
        result += track_vector_scaled((float)state.cycle_count, delta);
    }

    unkA0 = track_vector_scaled(1.0f / g_frame_ticks, track_vector_difference(result, unk90));
    unk90 = result;
    return *reinterpret_cast<FieldVec4A*>(&result);
}

void FieldClass159300::func_002B73D0(FieldVec4B* output) const
{
    if (unk04 != 0)
    {
        *output = sequence_difference(static_cast<const FieldTrackKey159780*>(unk04)[state.key_count - 1].value, static_cast<const FieldTrackKey159780*>(unk04)[0].value);
    }
}

void func_002B7440(FieldSequenceVectorA0* object, FieldVec4B* output)
{
    *output = object->unkA0;
}

void FieldClass1594B0::func_002B8860()
{
    unk48 = 0;
    FieldClass1596F0::func_002B8860();
}

void func_002B7480(FieldSampleOwner2B7480* object, float* output)
{
    float* values = object->values;

    if (values != 0)
    {
        *output = values[2 * object->index - 1] - values[1];
    }
}

extern "C" void func_002B74B0(const FieldFloat4CAE9E0* object, float* output)
{
    *output = object->value;
}

FieldClass1599C0::FieldClass1599C0()
{
    unk00 = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
}

FieldClass1599A0::FieldClass1599A0()
{
    unk00 = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
}

/**
 * @brief Store a value and key in the two-entry history and count it, up to two.
 * @param key Key to store.
 * @param value Value to store.
 */
void FieldClass1599A0::func_002B7560(float key, const FieldVec4A* value)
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

FieldClass159980::FieldClass159980()
{
    unk00 = 0;
}

s32 FieldClass159270::func_002B9900(const FieldVec4A* value, float key)
{
    if (unk04 == 0)
    {
        return 0;
    }

    if (state.key_count >= state.key_capacity)
    {
        return 0;
    }

    static_cast<FieldTrackKey159780*>(unk04)[state.key_count].value = *value;
    static_cast<FieldTrackKey159780*>(unk04)[state.key_count].value.w = key;
    state.span = key - static_cast<FieldTrackKey159780*>(unk04)[0].value.w;
    state.segment_lower = -1;
    state.segment_upper = -1;
    state.key_count++;
    return 1;
}

s32 FieldClass159270::func_002B98C0(s32 index, float key, const FieldVec4A* value)
{
    if (unk04 == 0)
    {
        return 0;
    }

    if (index >= state.key_capacity)
    {
        return 0;
    }

    static_cast<FieldTrackKey159780*>(unk04)[index].value = *value;
    static_cast<FieldTrackKey159780*>(unk04)[index].value.w = key;

    if (index == state.key_count - 1)
    {
        state.span = key - static_cast<FieldTrackKey159780*>(unk04)[0].value.w;
    }

    state.segment_lower = -1;
    state.segment_upper = -1;
    return 1;
}

s32 FieldClass159270::func_001DF2E0(s32 index, float* key, FieldVec4B* value, FieldVec4B* first, FieldVec4B* second) const
{
    if (unk04 == 0)
    {
        return 0;
    }

    if (index >= state.key_capacity)
    {
        return 0;
    }

    if (key)
    {
        *key = static_cast<FieldTrackKey159780*>(unk04)[index].value.w;
    }

    if (value)
    {
        *value = static_cast<const FieldTrackKey159780*>(unk04)[index].value;
    }

    return 1;
}

void FieldClass159090::func_002B8C50()
{
    unkB0 = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    FieldClass1595D0::func_002B8C50();
}

s32 FieldClass159090::func_002B7810(const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key)
{
    if (unk04 == 0)
    {
        return 0;
    }

    if (state.key_count >= state.key_capacity)
    {
        return 0;
    }

    static_cast<FieldTrackKey1595D0*>(unk04)[state.key_count].value = *value;
    static_cast<FieldTrackKey1595D0*>(unk04)[state.key_count].in_tangent = *first;
    static_cast<FieldTrackKey1595D0*>(unk04)[state.key_count].out_tangent = *second;
    static_cast<FieldTrackKey1595D0*>(unk04)[state.key_count].value.w = key;
    state.span = key - static_cast<FieldTrackKey1595D0*>(unk04)[0].value.w;
    state.key_count++;
    return 1;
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

s32 FieldClass159090::func_002BB970(const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key)
{
    FieldVec4A zero_first;
    FieldVec4A zero_second;
    second = track_vector(second, &zero_second);
    first = track_vector(first, &zero_first);
    return func_002B7810(value, first, second, key);
}

s32 FieldClass159090::func_002B7960(s32 index, float key, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second)
{
    if (unk04 == 0)
    {
        return 0;
    }

    if (index >= state.key_capacity)
    {
        return 0;
    }

    static_cast<FieldTrackKey1595D0*>(unk04)[index].value = *value;
    static_cast<FieldTrackKey1595D0*>(unk04)[index].in_tangent = *first;
    static_cast<FieldTrackKey1595D0*>(unk04)[index].out_tangent = *second;
    static_cast<FieldTrackKey1595D0*>(unk04)[index].value.w = key;

    if (index == state.key_count - 1)
    {
        state.span = key - static_cast<FieldTrackKey1595D0*>(unk04)[0].value.w;
    }

    return 1;
}

s32 FieldClass159090::func_002BB9A0(s32 index, float key, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second)
{
    FieldVec4A zero_first;
    FieldVec4A zero_second;
    second = track_vector(second, &zero_second);
    first = track_vector(first, &zero_first);
    return func_002B7960(index, key, value, first, second);
}

s32 FieldClass159090::func_002BB9D0(s32 index, float key, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second)
{
    FieldVec4A zero_first;
    FieldVec4A zero_second;
    second = track_vector(second, &zero_second);
    first = track_vector(first, &zero_first);
    return func_002B9F50(index, key, value, first, second);
}

void FieldClass159090::func_002BBA00(const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key)
{
    FieldVec4A zero_first;
    FieldVec4A zero_second;
    second = track_vector(second, &zero_second);
    first = track_vector(first, &zero_first);
    func_002B9EC0(value, first, second, key);
}

s32 FieldClass159090::func_001DF2E0(s32 index, float* key, FieldVec4B* value, FieldVec4B* first, FieldVec4B* second) const
{
    if (unk04 == 0)
    {
        return 0;
    }

    if (index >= state.key_capacity)
    {
        return 0;
    }

    if (key)
    {
        *key = static_cast<const FieldTrackKey1595D0*>(unk04)[index].value.w;
    }

    if (value)
    {
        *value = static_cast<const FieldTrackKey1595D0*>(unk04)[index].value;
    }

    if (first)
    {
        *first = static_cast<const FieldTrackKey1595D0*>(unk04)[index].in_tangent;
    }

    if (second)
    {
        *second = static_cast<const FieldTrackKey1595D0*>(unk04)[index].out_tangent;
    }

    return 1;
}

void FieldClass159090::func_001DF300()
{
    FieldVec4A zero(0.0f, 0.0f, 0.0f, 0.0f);
    func_002BBA00(&zero, &zero, &zero, 0.0f);
}

void func_002B7C80(FieldSequenceVectorC0* object, FieldVec4B* output)
{
    *output = object->unkC0;
}

/**
 * @brief Return the difference between the endpoint vectors.
 * @param object Sequence receiver.
 * @param output Receives the difference; unchanged when there are no entries.
 */
extern "C" void func_002B7CA0(const FieldSequenceState40* object, FieldVec4B* output)
{
    if (object->unk04 != 0)
    {
        *output = sequence_difference(entry_1595D0(object, object->state.key_count - 1)->value, entry_1595D0(object, 0)->value);
    }
}

FieldClass159970::FieldClass159970()
{
}

FieldClass159960::FieldClass159960()
{
}

FieldClass159950::FieldClass159950()
{
    func_002B7DA0();
}

void FieldClass159950::func_002B7DA0()
{
    sample_count = 0;
    next_index = 0;
    unk14 = 0;
    unk18 = 0;
}

FieldClass159940::FieldClass159940()
{
    func_002B7E00();
}

void FieldClass159940::func_002B7E00()
{
    sample_count = 0;
    next_index = 0;
    unk14 = 0;
    unk18 = 0;
}

FieldClass159930::FieldClass159930()
{
    func_002B7E60();
}

void FieldClass159930::func_002B7E60()
{
    sample_count = 0;
    next_index = 0;
    unk08 = 0;
    unk0c = 0;
}

extern "C" void func_002B7EF0(FieldClass1598A0* track);

FieldClass1598A0::~FieldClass1598A0()
{
    func_002B7EF0(this);
}

/**
 * @brief Release owned keyframe storage and clear the keyframe pointer.
 * @param track Track whose storage is released; external storage is left alone.
 */
extern "C" void func_002B7EF0(FieldClass1598A0* track)
{
    if (!track->state.external_keys)
    {
        delete[] static_cast<FieldTrackKey1598A0*>(track->unk04);
    }

    track->unk04 = 0;
}

/** @brief Release the track storage. */
FieldClass159810::~FieldClass159810()
{
    // TODO: the key release lives in another unit and is typed for Lib's slerp track, which this class mirrors.
    func_001E9390(reinterpret_cast<LibClass173180*>(this));
}

void FieldClass159810::func_002B7FB0(s32 mode)
{
    state.before_mode = mode;
    state.extends_segment = state.before_mode == 4 || state.after_mode == 4;
}

void FieldClass159810::func_002B8010(s32 mode)
{
    state.after_mode = mode;
    state.extends_segment = state.before_mode == 4 || state.after_mode == 4;
}

s32 func_002B8070(FieldSequenceState30* object)
{
    return object->state.cycle_count;
}

s16 func_002B8080(FieldSequenceState30* object)
{
    return object->state.key_count;
}

void func_002B8090(FieldResetWords00* object)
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
void FieldClass159810::func_002B80B0(float key, FieldVec4B* output) const
{
    *output = func_slot80(key);
}

void* func_002B8100(FieldSequenceState30* object)
{
    return object->unk04;
}

/**
 * @brief Wrap a key into the key span and record how many spans it was past the first key.
 * @param key Key to wrap.
 * @return Wrapped key, reflected on odd cycles in ping-pong mode.
 */
float FieldClass159780::func_002B8110(float key)
{
    FieldTrackKey159780* keys = static_cast<FieldTrackKey159780*>(unk04);
    float first = keys[0].value.w;
    float quotient = (key - first) / state.span;

    if (key < first)
    {
        quotient -= 1.0f;
    }

    state.cycle_count = quotient;

    if (state.cycle_count)
    {
        float result = key - (float)state.cycle_count * state.span;

        if ((state.before_mode == 3 && state.cycle_count < 0) || (state.after_mode == 3 && state.cycle_count > 0))
        {
            s32 last_index = state.key_count - 1;
            FieldTrackKey159780* last_entry = static_cast<FieldTrackKey159780*>(unk04) + last_index;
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
u8 FieldClass159780::func_002B81F0(float key, s32* lower, s32* upper)
{
    s32 index;
    s32 count;
    s32 next;

    if (state.extends_segment)
    {
        if (state.before_mode == 4 && state.cycle_count < 0)
        {
            *lower = 0;
            *upper = 1;
            state.search_index = 0;
            return 1;
        }

        if (state.after_mode == 4 && state.cycle_count > 0)
        {
            *lower = state.key_count - 2;
            *upper = state.key_count - 1;
            state.search_index = state.key_count - 2;
            return 1;
        }
    }

    index = state.search_index;
    count = state.key_count;

    while (index > 0 && key < static_cast<FieldTrackKey159780*>(unk04)[index].value.w)
    {
        index--;
    }

    index = clamp_low(index, 0);

    while ((next = index + 1) < count && !(key < static_cast<FieldTrackKey159780*>(unk04)[next].value.w))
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

extern "C" void func_002B87A0(FieldClass159780* track);

FieldClass159780::~FieldClass159780()
{
    func_002B87A0(this);
}

void FieldClass159780::func_002B83C0()
{
    unk04 = 0;
    state.before_mode = 1;
    state.after_mode = 1;
    state.key_capacity = 0;
    state.key_count = 0;
    state.search_index = -1;
    state.cycle_count = 0;
    state.segment_lower = -1;
    state.segment_upper = -1;
    state.extends_segment = 0;
    state.external_keys = 0;
}

/**
 * @brief Bind an external keyframe array.
 * @param object Sequence receiver.
 * @param count Keyframe count.
 * @param entries External keyframe storage.
 */
extern "C" void func_002B8450(FieldSequenceState20* object, s32 count, void* entries)
{
    object->state.external_keys = 1;
    object->unk04 = entries;
    object->state.key_capacity = count;
    object->state.key_count = count;
    object->state.span = entry_159780(object, count - 1)->value.w - entry_159780(object, 0)->value.w;
}

void func_002B84A0(FieldSequenceState20* object, u8 mode)
{
    object->state.before_mode = mode;
    object->state.extends_segment = object->state.before_mode == 4 || object->state.after_mode == 4;
}

void func_002B8500(FieldSequenceState20* object, u8 mode)
{
    object->state.after_mode = mode;
    object->state.extends_segment = object->state.before_mode == 4 || object->state.after_mode == 4;
}

s32 func_002B8560(FieldSequenceState20* object)
{
    return object->state.cycle_count;
}

s16 func_002B8570(FieldSequenceState20* object)
{
    return object->state.key_count;
}

s16 func_002B8580(FieldSequenceState20* object)
{
    return object->state.key_capacity;
}

/**
 * @brief Test whether the track contains the supplied key.
 * @param object Sequence receiver.
 * @param key Key to find.
 * @return One when the key exists, otherwise zero.
 */
extern "C" s32 func_002B8590(const FieldSequenceState20* object, float key)
{
    s16 count = object->state.key_count;
    s32 index;

    for (index = 0; index < count; index++)
    {
        if (key == entry_159780(object, index)->value.w)
        {
            return 1;
        }
    }

    return 0;
}

void func_002B85E0(FieldResetWords00* object)
{
    object->words[0] = 0;
    object->words[1] = 0;
    object->words[2] = 0;
    object->words[3] = 0;
}

/**
 * @brief Return the span between the first and last keys.
 * @param object Sequence receiver.
 * @return Last key minus first key, or zero with fewer than two entries.
 */
extern "C" float func_002B8600(const FieldSequenceState20* object)
{
    if (object->state.key_count < 2)
    {
        return 0.0f;
    }

    return entry_159780(object, object->state.key_count - 1)->value.w - entry_159780(object, 0)->value.w;
}

/**
 * @brief Return the value of the first keyframe at exactly a key.
 * @param key Key to find.
 * @return Keyframe value, or a zero vector when no key matches.
 */
FieldVec4A FieldClass159780::func_002B8650(float key)
{
    s32 index;

    for (index = 0; index < state.key_count; index++)
    {
        if (key == static_cast<FieldTrackKey159780*>(unk04)[index].value.w)
        {
            const FieldTrackKey159780* entry = static_cast<const FieldTrackKey159780*>(unk04) + index;
            return *reinterpret_cast<const FieldVec4A*>(&entry->value);
        }
    }

    return FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
}

/**
 * @brief Evaluate the track at a key.
 * @param key Evaluation key.
 * @param output Receives the evaluated vector.
 */
void FieldClass159780::func_002B86B0(float key, FieldVec4B* output)
{
    *output = func_slot80(key);
}

/**
 * @brief Wrap a key into the stored key range.
 * @param object Sequence receiver.
 * @param key Key to wrap.
 * @return The key less a whole number of key spans.
 */
extern "C" float func_002B8700(const FieldSequenceState20* object, float key)
{
    float first = entry_159780(object, 0)->value.w;
    float range = entry_159780(object, object->state.key_count - 1)->value.w - first;
    float position = (key - first) / range;
    s32 spans;

    if (position < 0.0f)
    {
        position -= 1.0f;
    }

    spans = (s32)position;

    if (spans != 0)
    {
        return key - spans * range;
    }

    return key;
}

void* func_002B8790(FieldSequenceState20* object)
{
    return object->unk04;
}

/**
 * @brief Release owned keyframe storage and clear the keyframe pointer.
 * @param track Track whose storage is released; external storage is left alone.
 */
extern "C" void func_002B87A0(FieldClass159780* track)
{
    if (!track->state.external_keys)
    {
        delete[] static_cast<FieldTrackKey159780*>(track->unk04);
    }

    track->unk04 = 0;
}

extern "C" void func_002B8AD0(FieldClass1596F0* track);

FieldClass1596F0::~FieldClass1596F0()
{
    func_002B8AD0(this);
}

void FieldClass1596F0::func_002B8860()
{
    unk04 = 0;
    state.before_mode = 1;
    state.after_mode = 1;
    state.key_capacity = 0;
    state.key_count = 0;
    state.search_index = -1;
    state.cycle_count = 0;
    state.segment_lower = -1;
    state.segment_upper = -1;
    state.extends_segment = 0;
    state.external_keys = 0;
}

/**
 * @brief Allocate storage for the requested keyframe count.
 * @param object Sequence receiver.
 * @param count Requested keyframe count.
 */
extern "C" void func_002B88F0(FieldSequenceState10* object, s32 count)
{
    object->state.external_keys = 0;
    delete[] static_cast<FieldTrackKey1596F0*>(object->unk04);
    object->unk04 = new (0) FieldTrackKey1596F0[count];
    object->state.key_capacity = count;

    if (!object->unk04)
    {
        object->state.key_capacity = 0;
    }
}

void func_002B8990(FieldSequenceState10* object, u8 mode)
{
    object->state.before_mode = mode;
    object->state.extends_segment = object->state.before_mode == 4 || object->state.after_mode == 4;
}

void func_002B89F0(FieldSequenceState10* object, u8 mode)
{
    object->state.after_mode = mode;
    object->state.extends_segment = object->state.before_mode == 4 || object->state.after_mode == 4;
}

s32 func_002B8A50(FieldSequenceState10* object)
{
    return object->state.cycle_count;
}

s16 func_002B8A60(FieldSequenceState10* object)
{
    return object->state.key_count;
}

s16 func_002B8A70(FieldSequenceState10* object)
{
    return object->state.key_capacity;
}

extern "C" float func_002B8A80(FieldSequenceState10* object)
{
    return 0.0f;
}

/**
 * @brief Evaluate the track at a key.
 * @param key Evaluation key.
 * @param output Receives the evaluated value.
 */
void FieldClass1596F0::func_002B8A90(float key, float* output)
{
    *output = func_slot80(key);
}

void* func_002B8AC0(FieldSequenceState10* object)
{
    return object->unk04;
}

/**
 * @brief Release owned keyframe storage and clear the keyframe pointer.
 * @param track Track whose storage is released; external storage is left alone.
 */
extern "C" void func_002B8AD0(FieldClass1596F0* track)
{
    if (!track->state.external_keys)
    {
        delete[] static_cast<FieldTrackKey1596F0*>(track->unk04);
    }

    track->unk04 = 0;
}

extern "C" void func_002B8B90(FieldClass159660* track);

FieldClass159660::~FieldClass159660()
{
    func_002B8B90(this);
}

/**
 * @brief Release owned keyframe storage and clear the keyframe pointer.
 * @param track Track whose storage is released; external storage is left alone.
 */
extern "C" void func_002B8B90(FieldClass159660* track)
{
    if (!track->state.external_keys)
    {
        delete[] static_cast<FieldTrackKey159660*>(track->unk04);
    }

    track->unk04 = 0;
}

FieldClass1595D0::~FieldClass1595D0()
{
    func_002B9090(this);
}

void FieldClass1595D0::func_002B8C50()
{
    unk04 = 0;
    state.before_mode = 1;
    state.after_mode = 1;
    state.key_capacity = 0;
    state.key_count = 0;
    state.search_index = -1;
    state.cycle_count = 0;
    state.segment_lower = -1;
    state.segment_upper = -1;
    state.extends_segment = 0;
    state.external_keys = 0;
}

/**
 * @brief Bind an external keyframe array.
 * @param object Sequence receiver.
 * @param count Keyframe count.
 * @param entries External keyframe storage.
 */
extern "C" void func_002B8CE0(FieldSequenceState40* object, s32 count, void* entries)
{
    object->state.external_keys = 1;
    object->unk04 = entries;
    object->state.key_capacity = count;
    object->state.key_count = count;
    object->state.span = entry_1595D0(object, count - 1)->value.w - entry_1595D0(object, 0)->value.w;
}

void func_002B8D30(FieldSequenceState40* object, u8 mode)
{
    object->state.before_mode = mode;
    object->state.extends_segment = object->state.before_mode == 4 || object->state.after_mode == 4;
}

void func_002B8D90(FieldSequenceState40* object, u8 mode)
{
    object->state.after_mode = mode;
    object->state.extends_segment = object->state.before_mode == 4 || object->state.after_mode == 4;
}

s32 func_002B8DF0(FieldSequenceState40* object)
{
    return object->state.cycle_count;
}

s16 func_002B8E00(FieldSequenceState40* object)
{
    return object->state.key_count;
}

s16 func_002B8E10(FieldSequenceState40* object)
{
    return object->state.key_capacity;
}

s32 func_002B8E20(void* object)
{
    return 0;
}

s32 func_002B8E30(void* object)
{
    return 0;
}

s32 func_002B8E40(void* object)
{
    return 0;
}

void func_002B8E50(void* object)
{
}

/**
 * @brief Test whether the track contains the supplied key.
 * @param object Sequence receiver.
 * @param key Key to find.
 * @return One when the key exists, otherwise zero.
 */
extern "C" s32 func_002B8E60(const FieldSequenceState40* object, float key)
{
    s16 count = object->state.key_count;
    s32 index;

    for (index = 0; index < count; index++)
    {
        if (key == entry_1595D0(object, index)->value.w)
        {
            return 1;
        }
    }

    return 0;
}

void func_002B8EB0(FieldResetWords00* object)
{
    object->words[0] = 0;
    object->words[1] = 0;
    object->words[2] = 0;
    object->words[3] = 0;
}

/**
 * @brief Return the span between the first and last keys.
 * @param object Sequence receiver.
 * @return Last key minus first key, or zero with fewer than two entries.
 */
extern "C" float func_002B8ED0(const FieldSequenceState40* object)
{
    if (object->state.key_count < 2)
    {
        return 0.0f;
    }

    return entry_1595D0(object, object->state.key_count - 1)->value.w - entry_1595D0(object, 0)->value.w;
}

/**
 * @brief Return the value of the first keyframe at exactly a key.
 * @param key Key to find.
 * @return Keyframe value, or a zero vector when no key matches.
 */
FieldVec4A FieldClass1595D0::func_002B8F20(float key)
{
    s32 index;

    for (index = 0; index < state.key_count; index++)
    {
        if (key == static_cast<const FieldTrackKey1595D0*>(unk04)[index].value.w)
        {
            const FieldTrackKey1595D0* entry = static_cast<const FieldTrackKey1595D0*>(unk04) + index;
            return *reinterpret_cast<const FieldVec4A*>(&entry->value);
        }
    }

    return FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
}

/**
 * @brief Evaluate the track at a key.
 * @param key Evaluation key.
 * @param output Receives the evaluated vector.
 */
void FieldClass1595D0::func_002B8F90(float key, FieldVec4B* output)
{
    *output = func_slot80(key);
}

/**
 * @brief Wrap a key into the stored key range.
 * @param object Sequence receiver.
 * @param key Key to wrap.
 * @return The key less a whole number of key spans.
 */
extern "C" float func_002B8FE0(const FieldSequenceState40* object, float key)
{
    float first = entry_1595D0(object, 0)->value.w;
    float range = entry_1595D0(object, object->state.key_count - 1)->value.w - first;
    float position = (key - first) / range;
    s32 spans;

    if (position < 0.0f)
    {
        position -= 1.0f;
    }

    spans = (s32)position;

    if (spans != 0)
    {
        return key - spans * range;
    }

    return key;
}

void* func_002B9080(FieldSequenceState40* object)
{
    return object->unk04;
}

/**
 * @brief Release owned keyframe storage and clear the keyframe pointer.
 * @param track Track whose storage is released; external storage is left alone.
 */
extern "C" void func_002B9090(FieldClass1595D0* track)
{
    if (!track->state.external_keys)
    {
        delete[] static_cast<FieldTrackKey1595D0*>(track->unk04);
    }

    track->unk04 = 0;
}

extern "C" void func_002B9150(FieldClass159540* track);

FieldClass159540::~FieldClass159540()
{
    func_002B9150(this);
}

/**
 * @brief Release owned keyframe storage and clear the keyframe pointer.
 * @param track Track whose storage is released; external storage is left alone.
 */
extern "C" void func_002B9150(FieldClass159540* track)
{
    if (!track->state.external_keys)
    {
        delete[] static_cast<FieldTrackKey159540*>(track->unk04);
    }

    track->unk04 = 0;
}

/**
 * @brief Mark a track's pool slot as free.
 * @param pool Pool that owns the track.
 * @param track Track to release.
 */
extern "C" void func_002B91A0(FieldTrackPool<FieldClass159390>* pool, FieldClass159390* track)
{
    u32 index = ((u32)track - (u32)pool->items) / ((u32)&pool->items[1] - (u32)pool->items);
    pool->used[index >> 6] &= ~((u64)1 << (index & 0x3F));
}

/**
 * @brief Mark a track's pool slot as free.
 * @param pool Pool that owns the track.
 * @param track Track to release.
 */
extern "C" void func_002B91F0(FieldTrackPool<FieldClass159130>* pool, FieldClass159130* track)
{
    u32 index = ((u32)track - (u32)pool->items) / ((u32)&pool->items[1] - (u32)pool->items);
    pool->used[index >> 6] &= ~((u64)1 << (index & 0x3F));
}

FieldClass159540::FieldClass159540()
{
    state.pooled = false;
    func_002BBA30();
}

/** @brief Clear the pooled flag and reset the keyframe state. */
FieldClass150090::FieldClass150090()
{
    unk2b_2 = false;
    func_001DFAE0();
}

/**
 * @brief Allocate storage for the requested keyframe count.
 * @param object Sequence receiver.
 * @param count Requested keyframe count.
 */
extern "C" void func_002B9320(FieldSequenceState40* object, s32 count)
{
    object->state.external_keys = 0;
    delete[] static_cast<FieldTrackKey1595D0*>(object->unk04);
    object->unk04 = new (0) FieldTrackKey1595D0[count];
    object->state.key_capacity = count;

    if (!object->unk04)
    {
        object->state.key_capacity = 0;
    }
}


FieldClass1595D0::FieldClass1595D0()
{
    state.pooled = false;
    func_002B8C50();
}

FieldClass159660::FieldClass159660()
{
    state.pooled = false;
    func_002BB620();
}

/**
 * @brief Wrap a key into the stored key range.
 * @param object Sequence receiver.
 * @param key Key to wrap.
 * @return The key less a whole number of key spans.
 */
extern "C" float func_002B94C0(const FieldSequenceState10* object, float key)
{
    float first = entry_1596F0(object, 0)->key;
    float range = entry_1596F0(object, object->state.key_count - 1)->key - first;
    float position = (key - first) / range;
    s32 spans;

    if (position < 0.0f)
    {
        position -= 1.0f;
    }

    spans = (s32)position;

    if (spans != 0)
    {
        return key - spans * range;
    }

    return key;
}

/**
 * @brief Return the value of the first keyframe at exactly a key.
 * @param key Key to find.
 * @return Keyframe value, or zero when no key matches.
 */
float FieldClass1596F0::func_002B9550(float key)
{
    s32 index;

    for (index = 0; index < state.key_count; index++)
    {
        if (key == unk04[index].key)
        {
            FieldTrackKey1596F0* entry = unk04 + index;
            return entry->value;
        }
    }

    return 0.0f;
}

/**
 * @brief Return the span between the first and last keys.
 * @param object Sequence receiver.
 * @return Last key minus first key, or zero with fewer than two entries.
 */
extern "C" float func_002B95B0(const FieldSequenceState10* object)
{
    if (object->state.key_count < 2)
    {
        return 0.0f;
    }

    return entry_1596F0(object, object->state.key_count - 1)->key - entry_1596F0(object, 0)->key;
}

/**
 * @brief Test whether the track contains the supplied key.
 * @param object Sequence receiver.
 * @param key Key to find.
 * @return One when the key exists, otherwise zero.
 */
extern "C" s32 func_002B9600(const FieldSequenceState10* object, float key)
{
    s16 count = object->state.key_count;
    s32 index;

    for (index = 0; index < count; index++)
    {
        if (key == entry_1596F0(object, index)->key)
        {
            return 1;
        }
    }

    return 0;
}

/** @brief Forward a keyframe with a key to slot 0x74. */
extern "C" void func_002B9650(FieldClass1596F0* object, const float* value, float key)
{
    object->func_002B9680(value, key);
}

void func_002B9680(void* object)
{
}

/** @brief Forward an indexed keyframe insertion to slot 0x70. */
extern "C" s32 func_002B9690(FieldClass1596F0* object, s32 index, float key, const float* value)
{
    return object->func_002B96C0(index, key, value);
}

s32 func_002B96C0(void* object)
{
    return 0;
}

/** @brief Forward an indexed keyframe replacement to slot 0x6C. */
extern "C" s32 func_002B96D0(FieldClass1596F0* object, s32 index, float key, const float* value)
{
    return object->func_002B9700(index, key, value);
}

s32 func_002B9700(void* object)
{
    return 0;
}

/** @brief Forward a keyframe with a key to slot 0x68. */
extern "C" s32 func_002B9710(FieldClass1596F0* object, const float* value, float key)
{
    return object->func_002B9740(value, key);
}

s32 func_002B9740(void* object)
{
    return 0;
}

/**
 * @brief Bind an external keyframe array.
 * @param object Sequence receiver.
 * @param count Keyframe count.
 * @param entries External keyframe storage.
 */
extern "C" void func_002B9750(FieldSequenceState10* object, s32 count, void* entries)
{
    object->state.external_keys = 1;
    object->unk04 = entries;
    object->state.key_capacity = count;
    object->state.key_count = count;
    object->state.span = entry_1596F0(object, count - 1)->key - entry_1596F0(object, 0)->key;
}

FieldClass1596F0::FieldClass1596F0()
{
    state.pooled = false;
    func_002B8860();
}

/** @brief Forward a vector set with a key to slot 0x74. */
extern "C" void func_002B9810(FieldClass159780* object, const FieldVec4A* value, float key)
{
    object->func_002B9840(value, key);
}

void func_002B9840(void* object)
{
}

/** @brief Forward an indexed vector insertion to slot 0x70. */
extern "C" s32 func_002B9850(FieldClass159780* object, s32 index, float key, const FieldVec4A* value)
{
    return object->func_002B9880(index, key, value);
}

s32 func_002B9880(void* object)
{
    return 0;
}

/** @brief Forward an indexed vector replacement to slot 0x6C. */
extern "C" s32 func_002B9890(FieldClass159780* object, s32 index, float key, const FieldVec4A* value)
{
    return object->func_002B98C0(index, key, value);
}

s32 func_002B98C0(void* object)
{
    return 0;
}

/** @brief Forward a vector set with a key to slot 0x68. */
extern "C" s32 func_002B98D0(FieldClass159780* object, const FieldVec4A* value, float key)
{
    return object->func_002B9900(value, key);
}

s32 func_002B9900(void* object)
{
    return 0;
}

/**
 * @brief Allocate storage for the requested keyframe count.
 * @param object Sequence receiver.
 * @param count Requested keyframe count.
 */
extern "C" void func_002B9910(FieldSequenceState20* object, s32 count)
{
    object->state.external_keys = 0;
    delete[] static_cast<FieldTrackKey159780*>(object->unk04);
    object->unk04 = new (0) FieldTrackKey159780[count];
    object->state.key_capacity = count;

    if (!object->unk04)
    {
        object->state.key_capacity = 0;
    }
}


FieldClass159780::FieldClass159780()
{
    state.pooled = false;
    func_002B83C0();
}

/**
 * @brief Wrap a key into the stored key range.
 * @param object Sequence receiver.
 * @param key Key to wrap.
 * @return The key less a whole number of key spans.
 */
extern "C" float func_002B9A40(const FieldSequenceState30* object, float key)
{
    float first = entry_159810(object, 0)->key;
    float range = entry_159810(object, object->state.key_count - 1)->key - first;
    float position = (key - first) / range;
    s32 spans;

    if (position < 0.0f)
    {
        position -= 1.0f;
    }

    spans = (s32)position;

    if (spans != 0)
    {
        return key - spans * range;
    }

    return key;
}

/**
 * @brief Return the value of the first keyframe at exactly a key.
 * @param key Key to find.
 * @return Keyframe value, or a zero vector when no key matches.
 */
FieldVec4A FieldClass159810::func_002B9AD0(float key)
{
    s32 index;

    for (index = 0; index < state.key_count; index++)
    {
        if (key == static_cast<const FieldTrackKey159810*>(unk04)[index].key)
        {
            const FieldTrackKey159810* entry = static_cast<const FieldTrackKey159810*>(unk04) + index;
            return *reinterpret_cast<const FieldVec4A*>(&entry->value);
        }
    }

    return FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
}

/**
 * @brief Return the span between the first and last keys.
 * @param object Sequence receiver.
 * @return Last key minus first key, or zero with fewer than two entries.
 */
extern "C" float func_002B9B30(const FieldSequenceState30* object)
{
    if (object->state.key_count < 2)
    {
        return 0.0f;
    }

    return entry_159810(object, object->state.key_count - 1)->key - entry_159810(object, 0)->key;
}

/**
 * @brief Test whether the track contains the supplied key.
 * @param object Sequence receiver.
 * @param key Key to find.
 * @return One when the key exists, otherwise zero.
 */
extern "C" s32 func_002B9B80(const FieldSequenceState30* object, float key)
{
    s16 count = object->state.key_count;
    s32 index;

    for (index = 0; index < count; index++)
    {
        if (key == entry_159810(object, index)->key)
        {
            return 1;
        }
    }

    return 0;
}

/** @brief Forward a vector set with a key to slot 0x74. */
extern "C" void func_002B9BD0(FieldClass159810* object, const FieldVec4A* value, float key)
{
    object->func_002B9C00(value, key);
}

void func_002B9C00(void* object)
{
}

/** @brief Forward an indexed vector insertion to slot 0x70. */
extern "C" s32 func_002B9C10(FieldClass159810* object, s32 index, float key, const FieldVec4A* value)
{
    return object->func_002B9C40(index, key, value);
}

s32 func_002B9C40(void* object)
{
    return 0;
}

/** @brief Forward an indexed vector replacement to slot 0x6C. */
extern "C" s32 func_002B9C50(FieldClass159810* object, s32 index, float key, const FieldVec4A* value)
{
    return object->func_002B9C80(index, key, value);
}

s32 func_002B9C80(void* object)
{
    return 0;
}

/** @brief Forward a vector set with a key to slot 0x68. */
extern "C" s32 func_002B9C90(FieldClass159810* object, const FieldVec4A* value, float key)
{
    return object->func_002B9CC0(value, key);
}

s32 func_002B9CC0(void* object)
{
    return 0;
}

/**
 * @brief Bind an external keyframe array.
 * @param object Sequence receiver.
 * @param count Keyframe count.
 * @param entries External keyframe storage.
 */
extern "C" void func_002B9CD0(FieldSequenceState30* object, s32 count, void* entries)
{
    object->state.external_keys = 1;
    object->unk04 = entries;
    object->state.key_capacity = count;
    object->state.key_count = count;
    object->state.span = entry_159810(object, count - 1)->key - entry_159810(object, 0)->key;
}

/**
 * @brief Allocate storage for the requested keyframe count.
 * @param object Sequence receiver.
 * @param count Requested keyframe count.
 */
extern "C" void func_002B9D20(FieldSequenceState30* object, s32 count)
{
    object->state.external_keys = 0;
    delete[] static_cast<FieldTrackKey159810*>(object->unk04);
    object->unk04 = new (0) FieldTrackKey159810[count];
    object->state.key_capacity = count;

    if (!object->unk04)
    {
        object->state.key_capacity = 0;
    }
}

FieldTrackKey159810::FieldTrackKey159810()
{
}

FieldClass159810::FieldClass159810()
{
    state.pooled = false;
    func_001E94F0();
}

FieldClass1598A0::FieldClass1598A0()
{
    state.pooled = false;
    func_002BAE90();
}

void FieldClass159090::func_002B9EC0(const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key)
{
    func_002B8D30(6);
    single_key.value = *value;
    single_key.in_tangent = *first;
    single_key.out_tangent = *second;
    single_key.value.w = key;
}

s32 FieldClass159090::func_002B9F50(s32 index, float key, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second)
{
    s32 count;
    s32 i;

    if (unk04 == 0)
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
        static_cast<FieldTrackKey1595D0*>(unk04)[i] = static_cast<FieldTrackKey1595D0*>(unk04)[i - 1];
    }

    static_cast<FieldTrackKey1595D0*>(unk04)[index].value = *value;
    static_cast<FieldTrackKey1595D0*>(unk04)[index].in_tangent = *first;
    static_cast<FieldTrackKey1595D0*>(unk04)[index].out_tangent = *second;
    static_cast<FieldTrackKey1595D0*>(unk04)[index].value.w = key;

    if (index == state.key_count - 1)
    {
        state.span = key - static_cast<FieldTrackKey1595D0*>(unk04)[0].value.w;
    }

    state.key_count++;
    return 1;
}

void FieldClass159420::func_002B9680(const float* value, float key)
{
    func_002B8990(6);
    single_key.value = *value;
    single_key.key = key;
}

s32 FieldClass159420::func_001DF2E0(s32 index, float* key, float* value, float* first, float* second) const
{
    if (unk04 == 0)
    {
        return 0;
    }

    if (index >= state.key_capacity)
    {
        return 0;
    }

    if (key)
    {
        *key = unk04[index].key;
    }

    if (value)
    {
        const FieldTrackKey1596F0* entries = unk04;
        *value = entries[index].value;
    }

    return 1;
}

s32 FieldClass159420::func_002B96C0(s32 index, float key, const float* value)
{
    s32 count;
    s32 i;

    if (unk04 == 0)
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
        unk04[i] = unk04[i - 1];
    }

    FieldTrackKey1596F0* entries = unk04;
    entries[index].value = *value;
    unk04[index].key = key;

    if (index == state.key_count - 1)
    {
        state.span = key - unk04[0].key;
    }

    state.segment_lower = -1;
    state.segment_upper = -1;
    state.key_count++;
    return 1;
}

s32 FieldClass159420::func_002B9700(s32 index, float key, const float* value)
{
    if (unk04 == 0)
    {
        return 0;
    }

    if (index >= state.key_capacity)
    {
        return 0;
    }

    FieldTrackKey1596F0* entries = unk04;
    entries[index].value = *value;
    unk04[index].key = key;

    if (index == state.key_count - 1)
    {
        state.span = key - unk04[0].key;
    }

    state.segment_lower = -1;
    state.segment_upper = -1;
    return 1;
}

s32 FieldClass159420::func_002B9740(const float* value, float key)
{
    if (unk04 == 0)
    {
        return 0;
    }

    if (state.key_count >= state.key_capacity)
    {
        return 0;
    }

    FieldTrackKey1596F0* entries = unk04;
    entries[state.key_count].value = *value;
    unk04[state.key_count].key = key;
    state.span = key - unk04[0].key;
    state.segment_lower = -1;
    state.segment_upper = -1;
    state.key_count++;
    return 1;
}

void FieldClass159270::func_002B9840(const FieldVec4A* value, float key)
{
    func_002B84A0(6);
    unk10 = *value;
    unk10.w = key;
}

s32 FieldClass159270::func_002B9880(s32 index, float key, const FieldVec4A* value)
{
    s32 count;
    s32 i;

    if (unk04 == 0)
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
        static_cast<FieldTrackKey159780*>(unk04)[i] = static_cast<FieldTrackKey159780*>(unk04)[i - 1];
    }

    static_cast<FieldTrackKey159780*>(unk04)[index].value = *value;
    static_cast<FieldTrackKey159780*>(unk04)[index].value.w = key;

    if (index == state.key_count - 1)
    {
        state.span = key - static_cast<FieldTrackKey159780*>(unk04)[0].value.w;
    }

    state.segment_lower = -1;
    state.segment_upper = -1;
    state.key_count++;
    return 1;
}

void FieldClass1591E0::func_002B9C00(const FieldVec4A* value, float key)
{
    func_002B7FB0(6);
    unk20 = *value;
    unk10 = key;
}

s32 FieldClass1591E0::func_001DF2E0(s32 index, float* key, FieldVec4B* value, FieldVec4B* first, FieldVec4B* second) const
{
    if (unk04 == 0)
    {
        return 0;
    }

    if (index >= state.key_capacity)
    {
        return 0;
    }

    if (key)
    {
        *key = static_cast<const FieldTrackKey159810*>(unk04)[index].key;
    }

    if (value)
    {
        *value = static_cast<const FieldTrackKey159810*>(unk04)[index].value;
    }

    return 1;
}

s32 FieldClass1591E0::func_002B9C40(s32 index, float key, const FieldVec4A* value)
{
    s32 count;
    s32 i;

    if (unk04 == 0)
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
        static_cast<FieldTrackKey159810*>(unk04)[i] = static_cast<FieldTrackKey159810*>(unk04)[i - 1];
    }

    static_cast<FieldTrackKey159810*>(unk04)[index].value = *value;
    static_cast<FieldTrackKey159810*>(unk04)[index].key = key;

    if (index == state.key_count - 1)
    {
        state.span = key - static_cast<FieldTrackKey159810*>(unk04)[0].key;
    }

    state.segment_lower = -1;
    state.segment_upper = -1;
    state.key_count++;
    return 1;
}

s32 FieldClass1591E0::func_002B9C80(s32 index, float key, const FieldVec4A* value)
{
    if (unk04 == 0)
    {
        return 0;
    }

    if (index >= state.key_capacity)
    {
        return 0;
    }

    static_cast<FieldTrackKey159810*>(unk04)[index].value = *value;
    static_cast<FieldTrackKey159810*>(unk04)[index].key = key;

    if (index == state.key_count - 1)
    {
        state.span = key - static_cast<FieldTrackKey159810*>(unk04)[0].key;
    }

    state.segment_lower = -1;
    state.segment_upper = -1;
    return 1;
}

s32 FieldClass1591E0::func_002B9CC0(const FieldVec4A* value, float key)
{
    if (unk04 == 0)
    {
        return 0;
    }

    if (state.key_count >= state.key_capacity)
    {
        return 0;
    }

    static_cast<FieldTrackKey159810*>(unk04)[state.key_count].value = *value;
    static_cast<FieldTrackKey159810*>(unk04)[state.key_count].key = key;
    state.span = key - static_cast<FieldTrackKey159810*>(unk04)[0].key;
    state.segment_lower = -1;
    state.segment_upper = -1;
    state.key_count++;
    return 1;
}

void FieldClass1594B0::func_001DF300()
{
    float zero = 0.0f;
    func_002B9680(&zero, 0.0f);
    func_002B8990(1);
}

/**
 * @brief Evaluate the track at a key and cache the value and its change per second.
 * @param key Evaluation key.
 * @return Evaluated value.
 */
float FieldClass1594B0::func_slot80(float key)
{
    s32 lower;
    s32 upper;
    float wrapped_key;
    float result;
    u8 extrapolate;

    if (!unk04 || !state.key_count)
    {
        return 0.0f;
    }

    if (state.search_index >= state.key_capacity)
    {
        state.search_index = 0;
    }

    if (state.key_count == 1 && (!(key < unk04[0].key) || state.before_mode != 6))
    {
        return unk04[0].value;
    }

    if (key < unk04[0].key && state.before_mode == 6)
    {
        upper = 0;
        wrapped_key = key;
        lower = -1;
    }
    else
    {
        wrapped_key = func_002BB3E0(key);

        if (state.before_mode == 0 && state.cycle_count < 0)
        {
            return unk04[0].value;
        }

        if (state.after_mode == 0 && state.cycle_count > 0)
        {
            return unk04[state.key_count - 1].value;
        }

        extrapolate = func_002BB4C0(wrapped_key, &lower, &upper);

        if (extrapolate)
        {
            wrapped_key = key;
        }
    }

    if (state.segment_lower != lower || state.segment_upper != upper)
    {
        state.segment_lower = lower;
        state.segment_upper = upper;
        FieldTrackKey1596F0* first = lower >= 0 ? unk04 + lower : &single_key;
        history.sample_count = 0;
        history.next_index = 0;
        history.unk08 = 0;
        history.unk0c = 0;
        history.func_slot14(first->key, first->value);
        s32 last = state.key_count - 1;
        // Keep a separate index for the upper key to preserve register allocation.
        s32 upper_index = upper;

        if (upper_index == last && ((!(key < unk04[0].key) && state.after_mode == 2) ||
            (key < unk04[0].key && state.before_mode == 2)))
        {
            FieldTrackKey1596F0* entries = unk04;
            history.func_slot14(entries[upper_index].key, entries[0].value);
        }
        else if (lower < upper_index)
        {
            FieldTrackKey1596F0* second = unk04 + upper_index;
            history.func_slot14(second->key, second->value);
        }
        else
        {
            history.func_slot14(unk04[last].key, unk04[upper_index].value);
        }
    }

    result = history.func_slot0c(wrapped_key);

    if ((state.before_mode == 5 && state.cycle_count < 0) ||
        (state.after_mode == 5 && state.cycle_count > 0))
    {
        float delta = unk04[state.key_count - 1].value - unk04[0].value;
        result += delta * state.cycle_count;
    }

    unk4c = (result - unk48) / g_frame_ticks;
    unk48 = result;
    return result;
}

void FieldClass159300::func_001DF300()
{
    FieldVec4A zero(0.0f, 0.0f, 0.0f, 0.0f);
    func_002B9840(&zero, 0.0f);
    func_002B84A0(1);
}

void func_002BAC40(FieldSequenceState10* object, u8 mode)
{
    object->state.before_mode = mode;
    object->state.extends_segment = object->state.before_mode == 4 || object->state.after_mode == 4;
}

void FieldClass159660::func_002BACA0(s32 mode)
{
    state.before_mode = mode;
    state.extends_segment = state.before_mode == 4 || state.after_mode == 4;
}

void func_002BAD00(FieldSequenceState40* object, u8 mode)
{
    object->state.before_mode = mode;
    object->state.extends_segment = object->state.before_mode == 4 || object->state.after_mode == 4;
}

/**
 * @brief Store a value and key in the two-entry history and count it, up to two.
 * @param key Key to store.
 * @param value Value to store.
 */
void FieldClass1599C0::func_002BAD60(float key, const FieldVec4A* value)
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
void FieldClass159980::func_002BADE0(const float* value, float key)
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

void FieldClass159950::func_002BAE60()
{
}

void FieldClass159940::func_002BAE70()
{
}

void FieldClass159930::func_002BAE80()
{
}

void func_002BAE90(FieldSequenceState40* object)
{
    object->unk04 = 0;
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
 * @brief Allocate storage for the requested keyframe count.
 * @param object Sequence receiver.
 * @param count Requested keyframe count.
 */
extern "C" void func_002BAF20(FieldSequenceState40* object, s32 count)
{
    object->state.external_keys = 0;
    delete[] static_cast<FieldTrackKey1598A0*>(object->unk04);
    object->unk04 = new (0) FieldTrackKey1598A0[count];
    object->state.key_capacity = count;

    if (!object->unk04)
    {
        object->state.key_capacity = 0;
    }
}

/**
 * @brief Bind an external keyframe array.
 * @param object Sequence receiver.
 * @param count Keyframe count.
 * @param entries External keyframe storage.
 */
extern "C" void func_002BAFD0(FieldSequenceState40* object, s32 count, void* entries)
{
    object->state.external_keys = 1;
    object->unk04 = entries;
    object->state.key_capacity = count;
    object->state.key_count = count;
    object->state.span = entry_1598A0(object, count - 1)->key - entry_1598A0(object, 0)->key;
}

void func_002BB020(FieldSequenceState40* object, u8 mode)
{
    object->state.after_mode = mode;
    object->state.extends_segment = object->state.before_mode == 4 || object->state.after_mode == 4;
}

s32 func_002BB080(FieldSequenceState40* object)
{
    return object->state.cycle_count;
}

s16 func_002BB090(FieldSequenceState40* object)
{
    return object->state.key_count;
}

s16 func_002BB0A0(FieldSequenceState40* object)
{
    return object->state.key_capacity;
}

s32 func_002BB0B0(void* object)
{
    return 0;
}

/** @brief Forward a vector set with a key to slot 0x68. */
extern "C" s32 func_002BB0C0(FieldClass1598A0* object, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key)
{
    return object->func_002BB0B0(value, first, second, key);
}

s32 func_002BB0F0(void* object)
{
    return 0;
}

/** @brief Forward an indexed vector replacement to slot 0x6C. */
extern "C" s32 func_002BB100(FieldClass1598A0* object, s32 index, float key, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second)
{
    return object->func_002BB0F0(index, key, value, first, second);
}

s32 func_002BB130(void* object)
{
    return 0;
}

/** @brief Forward an indexed vector insertion to slot 0x70. */
extern "C" s32 func_002BB140(FieldClass1598A0* object, s32 index, float key, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second)
{
    return object->func_002BB130(index, key, value, first, second);
}

void func_002BB170(void* object)
{
}

/** @brief Forward a vector set with a key to slot 0x74. */
extern "C" void func_002BB180(FieldClass1598A0* object, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key)
{
    object->func_002BB170(value, first, second, key);
}

/**
 * @brief Test whether the track contains the supplied key.
 * @param object Sequence receiver.
 * @param key Key to find.
 * @return One when the key exists, otherwise zero.
 */
extern "C" s32 func_002BB1B0(const FieldSequenceState40* object, float key)
{
    s16 count = object->state.key_count;
    s32 index;

    for (index = 0; index < count; index++)
    {
        if (key == entry_1598A0(object, index)->key)
        {
            return 1;
        }
    }

    return 0;
}

void func_002BB200(FieldResetWords00* object)
{
    object->words[0] = 0;
    object->words[1] = 0;
    object->words[2] = 0;
    object->words[3] = 0;
}

/**
 * @brief Return the span between the first and last keys.
 * @param object Sequence receiver.
 * @return Last key minus first key, or zero with fewer than two entries.
 */
extern "C" float func_002BB220(const FieldSequenceState40* object)
{
    if (object->state.key_count < 2)
    {
        return 0.0f;
    }

    return entry_1598A0(object, object->state.key_count - 1)->key - entry_1598A0(object, 0)->key;
}

/**
 * @brief Return the value of the first keyframe at exactly a key.
 * @param key Key to find.
 * @return Keyframe value, or a zero vector when no key matches.
 */
FieldVec4A FieldClass1598A0::func_002BB270(float key)
{
    s32 index;

    for (index = 0; index < state.key_count; index++)
    {
        if (key == static_cast<const FieldTrackKey1598A0*>(unk04)[index].key)
        {
            const FieldTrackKey1598A0* entry = static_cast<const FieldTrackKey1598A0*>(unk04) + index;
            return *reinterpret_cast<const FieldVec4A*>(&entry->value);
        }
    }

    return FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
}

/**
 * @brief Evaluate the track at a key.
 * @param key Evaluation key.
 * @param output Receives the evaluated vector.
 */
void FieldClass1598A0::func_002BB2E0(float key, FieldVec4B* output) const
{
    *output = func_slot80(key);
}

/**
 * @brief Wrap a key into the stored key range.
 * @param object Sequence receiver.
 * @param key Key to wrap.
 * @return The key less a whole number of key spans.
 */
extern "C" float func_002BB330(const FieldSequenceState40* object, float key)
{
    float first = entry_1598A0(object, 0)->key;
    float range = entry_1598A0(object, object->state.key_count - 1)->key - first;
    float position = (key - first) / range;
    s32 spans;

    if (position < 0.0f)
    {
        position -= 1.0f;
    }

    spans = (s32)position;

    if (spans != 0)
    {
        return key - spans * range;
    }

    return key;
}

void* func_002BB3D0(FieldSequenceState40* object)
{
    return object->unk04;
}

/**
 * @brief Wrap a key into the key span and record how many spans it was past the first key.
 * @param key Key to wrap.
 * @return Wrapped key, reflected on odd cycles in ping-pong mode.
 */
float FieldClass1596F0::func_002BB3E0(float key)
{
    float first = unk04[0].key;
    float quotient = (key - first) / state.span;

    if (key < first)
    {
        quotient -= 1.0f;
    }

    state.cycle_count = quotient;

    if (state.cycle_count)
    {
        float result = key - (float)state.cycle_count * state.span;

        if ((state.before_mode == 3 && state.cycle_count < 0) || (state.after_mode == 3 && state.cycle_count > 0))
        {
            s32 last_index = state.key_count - 1;
            FieldTrackKey1596F0* last_entry = unk04 + last_index;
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
 * @brief Find the keys around a key, starting from the cached search index.
 * @param key Key to place.
 * @param lower Receives the lower key index.
 * @param upper Receives the upper key index.
 * @return One when an end mode extends the first or last segment, otherwise zero.
 */
u8 FieldClass1596F0::func_002BB4C0(float key, s32* lower, s32* upper)
{
    s32 index;
    s32 count;
    s32 next;

    if (state.extends_segment)
    {
        if (state.before_mode == 4 && state.cycle_count < 0)
        {
            *lower = 0;
            *upper = 1;
            state.search_index = 0;
            return 1;
        }

        if (state.after_mode == 4 && state.cycle_count > 0)
        {
            *lower = state.key_count - 2;
            *upper = state.key_count - 1;
            state.search_index = state.key_count - 2;
            return 1;
        }
    }

    index = state.search_index;
    count = state.key_count;

    while (index > 0 && key < unk04[index].key)
    {
        index--;
    }

    index = clamp_low(index, 0);

    while ((next = index + 1) < count && !(key < unk04[next].key))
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

extern "C" void func_002BB620(LibSlerpQuaternionTrackBase* object)
{
    object->key_array = 0;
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
 * @brief Allocate storage for the requested keyframe count.
 * @param object Sequence receiver.
 * @param count Requested keyframe count.
 */
extern "C" void func_002BB6B0(FieldSequenceState30* object, s32 count)
{
    object->state.external_keys = 0;
    delete[] static_cast<FieldTrackKey159660*>(object->unk04);
    object->unk04 = new (0) FieldTrackKey159660[count];
    object->state.key_capacity = count;

    if (!object->unk04)
    {
        object->state.key_capacity = 0;
    }
}

void FieldClass159660::func_002BB760(s32 mode)
{
    state.after_mode = mode;
    state.extends_segment = state.before_mode == 4 || state.after_mode == 4;
}

s32 func_002BB7C0(FieldSequenceState30* object)
{
    return object->state.cycle_count;
}

s16 func_002BB7D0(FieldSequenceState30* object)
{
    return object->state.key_count;
}

s16 func_002BB7E0(FieldSequenceState30* object)
{
    return object->state.key_capacity;
}

s32 func_002BB7F0(void* object)
{
    return 0;
}

/** @brief Forward a vector set with a key to slot 0x68. */
extern "C" s32 func_002BB800(FieldClass159660* object, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key)
{
    return object->func_002BB7F0(value, first, second, key);
}

s32 func_002BB830(void* object)
{
    return 0;
}

/** @brief Forward an indexed vector replacement to slot 0x6C. */
extern "C" s32 func_002BB840(FieldClass159660* object, s32 index, float key, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second)
{
    return object->func_002BB830(index, key, value, first, second);
}

s32 func_002BB870(void* object)
{
    return 0;
}

/** @brief Forward an indexed vector insertion to slot 0x70. */
extern "C" s32 func_002BB880(FieldClass159660* object, s32 index, float key, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second)
{
    return object->func_002BB870(index, key, value, first, second);
}

void func_002BB8B0(void* object)
{
}

/** @brief Forward a vector set with a key to slot 0x74. */
extern "C" void func_002BB8C0(FieldClass159660* object, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key)
{
    object->func_002BB8B0(value, first, second, key);
}

void func_002BB8F0(FieldResetWords00* object)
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
void FieldClass159660::func_002BB910(float key, FieldVec4B* output) const
{
    *output = func_slot80(key);
}

void* func_002BB960(FieldSequenceState30* object)
{
    return object->unk04;
}

/** @brief Forward a vector set with a key to slot 0x68. */
extern "C" s32 func_002BB970(FieldClass1595D0* object, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key)
{
    return object->func_002B8E20(value, first, second, key);
}

/** @brief Forward an indexed vector set with a key to slot 0x6C. */
extern "C" s32 func_002BB9A0(FieldClass1595D0* object, s32 index, float key, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second)
{
    return object->func_002B8E30(index, key, value, first, second);
}

/** @brief Forward an indexed vector set with a key to slot 0x70. */
extern "C" s32 func_002BB9D0(FieldClass1595D0* object, s32 index, float key, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second)
{
    return object->func_002B8E40(index, key, value, first, second);
}

/** @brief Forward a vector set with a key to slot 0x74. */
extern "C" void func_002BBA00(FieldClass1595D0* object, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key)
{
    object->func_002B8E50(value, first, second, key);
}

void func_002BBA30(FieldSequenceState10* object)
{
    object->unk04 = 0;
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
 * @brief Allocate storage for the requested keyframe count.
 * @param object Sequence receiver.
 * @param count Requested keyframe count.
 */
extern "C" void func_002BBAC0(FieldSequenceState10* object, s32 count)
{
    object->state.external_keys = 0;
    delete[] static_cast<FieldTrackKey159540*>(object->unk04);
    object->unk04 = new (0) FieldTrackKey159540[count];
    object->state.key_capacity = count;

    if (!object->unk04)
    {
        object->state.key_capacity = 0;
    }
}

/**
 * @brief Bind an external keyframe array.
 * @param object Sequence receiver.
 * @param count Keyframe count.
 * @param entries External keyframe storage.
 */
extern "C" void func_002BBB60(FieldSequenceState10* object, s32 count, void* entries)
{
    object->state.external_keys = 1;
    object->unk04 = entries;
    object->state.key_capacity = count;
    object->state.key_count = count;
    object->state.span = key_159540(object, count - 1) - key_159540(object, 0);
}

void func_002BBBC0(FieldSequenceState10* object, u8 mode)
{
    object->state.after_mode = mode;
    object->state.extends_segment = object->state.before_mode == 4 || object->state.after_mode == 4;
}

s32 func_002BBC20(FieldSequenceState10* object)
{
    return object->state.cycle_count;
}

s16 func_002BBC30(FieldSequenceState10* object)
{
    return object->state.key_count;
}

s16 func_002BBC40(FieldSequenceState10* object)
{
    return object->state.key_capacity;
}

s32 func_002BBC50(void* object)
{
    return 0;
}

/** @brief Forward a vector set with a key to slot 0x68. */
extern "C" s32 func_002BBC60(FieldClass159540* object, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key)
{
    return object->func_002BBC50(value, first, second, key);
}

s32 func_002BBC90(void* object)
{
    return 0;
}

/** @brief Forward an indexed vector replacement to slot 0x6C. */
extern "C" s32 func_002BBCA0(FieldClass159540* object, s32 index, float key, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second)
{
    return object->func_002BBC90(index, key, value, first, second);
}

s32 func_002BBCD0(void* object)
{
    return 0;
}

/** @brief Forward an indexed vector insertion to slot 0x70. */
extern "C" s32 func_002BBCE0(FieldClass159540* object, s32 index, float key, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second)
{
    return object->func_002BBCD0(index, key, value, first, second);
}

void func_002BBD10(void* object)
{
}

/** @brief Forward a vector set with a key to slot 0x74. */
extern "C" void func_002BBD20(FieldClass159540* object, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key)
{
    object->func_002BBD10(value, first, second, key);
}

/**
 * @brief Test whether the track contains the supplied key.
 * @param object Sequence receiver.
 * @param key Key to find.
 * @return One when the key exists, otherwise zero.
 */
extern "C" s32 func_002BBD50(const FieldSequenceState10* object, float key)
{
    s16 count = object->state.key_count;
    s32 index;

    for (index = 0; index < count; index++)
    {
        if (key == key_159540(object, index))
        {
            return 1;
        }
    }

    return 0;
}

void func_002BBDB0(FieldResetWords00* object)
{
    object->words[0] = 0;
    object->words[1] = 0;
    object->words[2] = 0;
    object->words[3] = 0;
}

/**
 * @brief Return the span between the first and last keys.
 * @param object Sequence receiver.
 * @return Last key minus first key, or zero with fewer than two entries.
 */
extern "C" float func_002BBDD0(const FieldSequenceState10* object)
{
    if (object->state.key_count < 2)
    {
        return 0.0f;
    }

    return key_159540(object, object->state.key_count - 1) - key_159540(object, 0);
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
 * @brief FieldClass159540's func_002BBE30 slot: return the value of the keyframe with the supplied key.
 * @param out Receives the keyframe value, or zero when the key is absent.
 * @param track Track to search.
 * @param key Key to find.
 */
extern "C" void func_002BBE30(FieldVec4A* out, const FieldClass159540* track, float key)
{
    s32 index;

    for (index = 0; index < track->state.key_count; index++)
    {
        const FieldTrackKey159540* entry = static_cast<const FieldTrackKey159540*>(track->unk04) + index;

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

/**
 * @brief Evaluate the track at a key.
 * @param key Evaluation key.
 * @param output Receives the evaluated vector.
 */
void FieldClass159540::func_002BBF20(float key, FieldVec4B* output) const
{
    *output = func_slot80(key);
}

/**
 * @brief Wrap a key into the stored key range.
 * @param object Sequence receiver.
 * @param key Key to wrap.
 * @return The key less a whole number of key spans.
 */
extern "C" float func_002BBF70(const FieldSequenceState10* object, float key)
{
    float first = key_159540(object, 0);
    float range = key_159540(object, object->state.key_count - 1) - first;
    float position = (key - first) / range;
    s32 spans;

    if (position < 0.0f)
    {
        position -= 1.0f;
    }

    spans = (s32)position;

    if (spans != 0)
    {
        return key - spans * range;
    }

    return key;
}

void* func_002BC010(FieldSequenceState10* object)
{
    return object->unk04;
}

/**
 * @brief Wrap a key into the stored key range.
 * @param object Sequence receiver.
 * @param key Key to wrap.
 * @return The key less a whole number of key spans.
 */
extern "C" float func_002BC020(const FieldSequenceState30* object, float key)
{
    float first = entry_159660(object, 0)->key;
    float range = entry_159660(object, object->state.key_count - 1)->key - first;
    float position = (key - first) / range;
    s32 spans;

    if (position < 0.0f)
    {
        position -= 1.0f;
    }

    spans = (s32)position;

    if (spans != 0)
    {
        return key - spans * range;
    }

    return key;
}

/**
 * @brief Return the value of the first keyframe at exactly a key.
 * @param key Key to find.
 * @return Keyframe value, or a zero vector when no key matches.
 */
FieldVec4A FieldClass159660::func_002BC0B0(float key)
{
    s32 index;

    for (index = 0; index < state.key_count; index++)
    {
        if (key == static_cast<const FieldTrackKey159660*>(unk04)[index].key)
        {
            const FieldTrackKey159660* entry = static_cast<const FieldTrackKey159660*>(unk04) + index;
            return *reinterpret_cast<const FieldVec4A*>(&entry->value);
        }
    }

    return FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
}

/**
 * @brief Return the span between the first and last keys.
 * @param object Sequence receiver.
 * @return Last key minus first key, or zero with fewer than two entries.
 */
extern "C" float func_002BC110(const FieldSequenceState30* object)
{
    if (object->state.key_count < 2)
    {
        return 0.0f;
    }

    return entry_159660(object, object->state.key_count - 1)->key - entry_159660(object, 0)->key;
}

/**
 * @brief Test whether the track contains the supplied key.
 * @param object Sequence receiver.
 * @param key Key to find.
 * @return One when the key exists, otherwise zero.
 */
extern "C" s32 func_002BC160(const FieldSequenceState30* object, float key)
{
    s16 count = object->state.key_count;
    s32 index;

    for (index = 0; index < count; index++)
    {
        if (key == entry_159660(object, index)->key)
        {
            return 1;
        }
    }

    return 0;
}

/**
 * @brief Bind an external keyframe array.
 * @param object Sequence receiver.
 * @param count Keyframe count.
 * @param entries External keyframe storage.
 */
extern "C" void func_002BC1B0(FieldSequenceState30* object, s32 count, void* entries)
{
    object->state.external_keys = 1;
    object->unk04 = entries;
    object->state.key_capacity = count;
    object->state.key_count = count;
    object->state.span = entry_159660(object, count - 1)->key - entry_159660(object, 0)->key;
}

FieldTrackKey159660::FieldTrackKey159660()
{
}

FieldTrackKey1598A0::FieldTrackKey1598A0()
{
}

/**
 * @brief Report the transform kind.
 * @return Fourteen.
 */
s32 FieldClass1599E0::get_default_list_kind()
{
    return 14;
}

/** @brief Leave the default update state unchanged. */
void FieldClass1599E0::render()
{
}

/** @brief Queue the receiver for release. */
void FieldClass1599E0::destroy()
{
    resident_enqueue_object(g_resident_release_queues, this);
}

/**
 * @brief Run the default transform update hook.
 * @param first First state value.
 * @param second Second state value.
 * @param third Third state value.
 */
void FieldClass1599E0::func_0044B100(bool first, bool second, bool third)
{
}

/**
 * @brief Run the default DMA completion hook.
 * @param value Notification value.
 */
void FieldClass1599E0::on_packet_complete(u32 value)
{
}

// TODO: This destructor inlines LibCallbackTransform's but not LibClass172000's, and other units keep
// LibCallbackTransform's out of line, so it's only inline here, with the depth held to one level.
inline LibCallbackTransform::~LibCallbackTransform()
{
}

#pragma push
#pragma inline_depth(1)

/** @brief Destroy the transform and notification bases. */
FieldClass1599E0::~FieldClass1599E0()
{
}
#pragma pop

/** @brief Construct the transform with its words cleared. */
FieldClass1599E0::FieldClass1599E0()
{
    unkb0 = unkb4 = unkb8 = 0;
    unkb4 = 0;
    unkb8 = 0;
}

/**
 * @brief Allocate the packet storage.
 * @param size Packet size in quadwords.
 * @return One when the packet was allocated, otherwise zero.
 */
s32 FieldClass159A70::func_002BC370(s32 size)
{
    if (size < 0)
    {
        return 0;
    }

    unk08 = new (0) FieldClass1525F0(size);

    if (!unk08)
    {
        return 0;
    }

    return 1;
}

FieldClass159A70::~FieldClass159A70()
{
    if (unk08 != 0)
    {
        delete unk08;
        unk08 = 0;
    }
}

FieldClass159A70::FieldClass159A70()
{
    unk00 = 0;
    unk1c = 0;
    unk20 = 0;
    unk24 = 0;
    unk28 = 0;
    unk18 = 0;
    unk16 = 0;
    unk14 = 0;
    unk04 = 0;
    unk08 = 0;
    unk0c = 96.0f;
    unk10 = 5.0f;
}

void FieldClass159A70::func_002BC4F0(u32 first, u32 depth, float value)
{
}

