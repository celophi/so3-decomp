#include "include_asm.h"
#include "overlays/boot/title_menu.h"
#include "overlays/1067-00/ray_sphere_vu0.h"
#include "overlays/1067-00/segment_closest_vu0.h"
#include "overlays/1067-00/tangent_vu0.h"
#include "overlays/1067-00/hp_mp_gauge.h"
#include "overlays/1067-00/WarpEffect.h"
#include "overlays/1067-00/PhysicSimulationCharacter.h"
#include "overlays/1067-00/field_delta.h"
#include "overlays/1067-00/BlockEffect.h"
#include "overlays/1067-00/target_shapes.h"
#include "main/resident_data.h"
#include "vu0.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/camera_context.h"
#include "main/utility.h"
#include "overlays/1067-00/field_class_154E20_inlines.h"
#include "overlays/1067-00/FldScenario.h"
#include "overlays/1067-00/corner_boxes.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/1067-00/field_transition.h"
#include "overlays/lib/counted_list.h"
#include "overlays/lib/transform.h"
#include "overlays/1067-00/field_random.h"
#include "overlays/1067-00/plane_intersect_vu0.h"
#include "overlays/1067-00/project_triangle_vu0.h"
#include "overlays/lib/model.h"
#include "overlays/lib/scene.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "sdk/main/libc_0013C6D0.h"
#include "overlays/1067-00/point_velocity_vu0.h"
#include "overlays/1067-00/triangle_plane_vu0.h"
#include "ee.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/model_entries.h"
#include "overlays/1067-00/segment_clamp_vu0.h"
#include "overlays/lib/matrix_vu0.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/lib/shape.h"
#include "overlays/lib/shape_vu0.h"
#include "overlays/lib/transform_inlines.h"
#include "overlays/1067-00/rigid_step_vu0.h"
#include "overlays/1067-00/triangle_overlap_vu0.h"
#include "overlays/1067-00/segment_midpoint_vu0.h"
#include "overlays/1067-00/contact_impulse_vu0.h"
#include "overlays/1067-00/rigid_integrate_vu0.h"
#include "overlays/lib/quaternion_vu0.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/1067-00/WhiteBreath.h"
#include "overlays/1067-00/NPCCharacter.h"
#include "overlays/lib/image_model.h"
#include "overlays/lib/clip_region.h"
#include "overlays/lib/grid_frame_vu0.h"
#include "overlays/1067-00/menu_screen.h"
#include "main/main.h"
#include "overlays/1067-00/field_packet.h"
#include "overlays/lib/render_channels.h"
#include "sdk/main/libgraph_0012EAC8.h"
#include "sdk/main/libkernl_00121940.h"
#include "overlays/lib/render_buffer.h"
#include "overlays/lib/lib.h"
#include "overlays/lib/renderer.h"
#include "overlays/lib/camera.h"
#include "gs.h"
#include "overlays/lib/color_fade.h"
#include "overlays/1067-00/menu_runtime.h"
#include "overlays/1067-00/skill_status.h"
#include "overlays/lib/panel.h"
#include "overlays/lib/text_widget.h"
#include "main/heap.h"
#include "overlays/lib/tooltip_frame.h"
#include "overlays/1067-00/screen_drawer.h"
#include "overlays/1067-00/screen_transitions.h"
#include "overlays/lib/character_record.h"
#include "overlays/lib/experience_table.h"
#include "overlays/lib/label_widgets.h"
#include "overlays/1067-00/cbasefile.h"
#include "overlays/1067-00/menu_resources.h"
#include "sdk/main/libc_guess_00137290.h"
#include "overlays/1067-00/menu_manager.h"
#include "overlays/1070-00/debug_build.h"
#include "overlays/1070-00/debug_setting.h"
#include "overlays/1070-00/map_reload.h"
#include "overlays/1067-00/input_state.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "overlays/lib/dma_callbacks_inlines.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/lib/system_settings.h"
#include "overlays/1067-00/script_field_commands.h"
#include "overlays/1067-00/HeroCharacter.h"
#include "sdk/main/libc_guess_0013CD50.h"
#include "overlays/1067-00/field_sounds.h"
#include "overlays/1067-00/height_map_object.h"
#include "overlays/1067-00/ReadFileData.h"
#include "overlays/1067-00/field_archive.h"
#include "overlays/1067-00/ReadBGMData.h"
#include "overlays/1067-00/MapManager.h"
#include "main/archive.h"
#include "main/resource_queue.h"
#include "main/entry_table.h"
#include "main/system.h"
#include "main/release_queue.h"
#include "main/packet.h"
#include "overlays/lib/transitions.h"
#include "types.h"
#include "overlays/1067-00/CharacterManager.h"
#include "overlays/1067-00/field_context.h"

extern const char g_host0_so3_image_text[];
extern const char g_numbers_format_7[];
extern const char g_numbers_format_8[];
extern const char g_fld_reserve_text[];
extern const char g_debug_cpp_name[];
extern const char D_335CC0[];
extern const char g_numbers_format_9[];
extern const char D_335CD0[];
extern const char D_335CD8[];

extern const char g_numbers_format_10[];
extern const char g_x_text[];
extern const char g_pause_text[];
extern const char g_main_mem_text[];
extern const char g_part_mem_text[];
extern const char g_class_mem_text[];
extern const char g_vram_text[];
extern const char g_core_speed_text[];
extern const char g_rendering_speed_text[];
extern const char g_gs_speed_text[];
extern const char g_total_speed_text[];
extern const char g_storage_text[];
extern const char g_count_text[];
extern const char g_sound_text[];
extern const char g_camera_text[];
extern const char g_target_text[];
extern const char g_roll_text[];
extern const char g_zoom_text[];
extern const char g_view_text[];
extern const char g_landscape_object_name_text[];
extern const char D_335DB8[];
extern const char D_335DC0[];
extern const char g_se_format[];
extern const char g_storage_status_text[];
extern const char g_storage_mode_text[];
extern const char g_read_sync_text[];
extern const char g_q_reading_sound_text[];
extern const char g_q_active_text[];
extern const char g_numbers_format_11[];
extern const char g_memory_map_text[];
extern const char g_obj_data_base_text[];
extern const char g_btl_com_text[];
extern const char g_fld_part_class_text[];
extern const char g_fld_part_text[];
extern const char g_ranking_text[];
extern const char g_btl_camp_text[];
extern const char g_sce_com_text[];
extern const char g_fld_class_class_text[];
extern const char g_fld_class_text[];
extern const char g_map_data_text[];
extern const char g_map_anim_data_text[];
extern const char g_map_sce_data_text[];
extern const char g_read_map_text[];
extern const char g_read_btl_text[];
extern const char g_read_pack_text[];
extern const char g_read_bgm_text[];
extern const char g_cdcomp_format[];
extern const char g_cd_format[];
extern const char g_information_config_text[];
extern const char D_335F38[];
extern const char g_reset_scenario_ok_text[];
extern const char g_push_red_key_text[];
extern const char g_warning_text[];
extern const char g_scenario_high_speed_text[];
extern const char g_movie_recording_text[];
extern const char g_creator_high_speed_text[];
extern const char g_size_text[];

/** One row of the information config screen. */
struct FieldDebugOption
{
    const char* name;
    s8 kind;
};

extern const char* D_328E00[][2];
extern const FieldDebugOption g_hz3_text[];
extern const u64 D_4FC550[];
extern s32 D_001B65EC;
extern u32 g_image_registry;

char* resident_format_decimal(char* buffer, s32 value, s32 width, s32 pad);

void func_004F33D0(LibDisplay* display, float* scale_x, float* scale_y);

s32 func_004F4050(LibVramAllocator* allocator);

s32 func_0011F220(ResidentArchive* archive);

s32 func_0011B530(ResidentArchive* archive);

ResidentResourceRequest* func_00103990(ResidentResourceQueue* queue, ResidentResourceRequest* previous, s32 file_key, u32 buffer,
                                       u32 tag, s32 byte_count, s32 request_kind);

void func_00432AC0(LibDisplay* display, const char* path, s32 columns, s32 rows, u32 address);

void func_00433170(LibDisplay* display, s32 index, u32 address);

void func_00432140(const char* path, s32 width, s32 height, s32 index, LibDisplay* display, s32 arg5, s32 arg6, s32 arg7, u64 address);

void func_004F19D0(LibCamera* camera, const FieldVec4B* offset);

void func_004F4890(LibDisplay* display, s32 field);

enum
{
    FIELD_DEBUG_WARNING_LIMIT = 32,
    FIELD_DEBUG_WARNING_NAME_SIZE = 24,
    FIELD_DEBUG_CAPTURE_ARMED = 10000,
    FIELD_DEBUG_CAPTURE_READY = 10002,
    FIELD_DEBUG_CAPTURE_DONE = 10003,
    FIELD_DEBUG_JITTER_FRAMES = 16,
    FIELD_DEBUG_SLOW_FRAME = 0x106,
    FIELD_DEBUG_ROWS = 24,
    FIELD_DEBUG_ARCHIVE_ROWS = 26,
    FIELD_DEBUG_LAST_PAGE = 16
};

#define FIELD_DEBUG_WHITE 0x80FFFFFF
#define FIELD_DEBUG_GRAY 0x80808080
#define FIELD_DEBUG_RED 0x804040FF

/** Values of FieldDebugWarning::kind. */
enum
{
    FIELD_DEBUG_WARNING_NUMBERED,
    FIELD_DEBUG_WARNING_NAMED
};

/** Writes the frame buffer to the host: one frame, or sixteen jittered ones that make up a large picture. */
class FieldDebugCaptureTask : public FieldListObject
{
public:
    FieldDebugCaptureTask()
    {
        jittered = 0;
        kind = 0x10;
    }

    virtual ~FieldDebugCaptureTask()
    {
    }

    /**
     * @brief Report this object's default list kind.
     * @return Zero for the jittered capture, otherwise 0x10.
     */
    virtual s32 get_default_list_kind();

    /** @brief Detach the task and queue its release. */
    virtual void release();

    /** @brief Capture this frame when the debug state is ready for it. */
    virtual void update();

    /**
     * @brief Choose between the single and the jittered capture.
     * @param enable True for the jittered capture.
     */
    void set_jittered(bool enable)
    {
        jittered = enable;

        if (jittered)
        {
            kind = 0;
        }
        else
        {
            kind = 0x10;
        }
    }

    s16 kind;
    u8 jittered : 1;
    u8 unk16_1_7 : 7;
    u8 unk17;
};

/** A line of the debug screen's warning list. */
class FieldDebugWarning : public LibListObject
{
public:
    FieldDebugWarning()
    {
        kind = FIELD_DEBUG_WARNING_NUMBERED;
        warning = 0;
    }

    virtual ~FieldDebugWarning()
    {
    }

    /**
     * @brief Write the warning's text.
     * @param buffer Buffer that receives the text.
     */
    virtual void format(char* buffer) = 0;

    s32 kind;
    u32 warning;
};

/** Warning with a name. */
class FieldDebugNamedWarning : public FieldDebugWarning
{
public:
    FieldDebugNamedWarning()
    {
        name[0] = 0;
        kind = FIELD_DEBUG_WARNING_NAMED;
    }

    virtual ~FieldDebugNamedWarning()
    {
    }

    virtual void format(char* buffer);

    char name[FIELD_DEBUG_WARNING_NAME_SIZE];
};

/** Warning with two numbers. */
class FieldDebugNumberedWarning : public FieldDebugWarning
{
public:
    FieldDebugNumberedWarning()
    {
        second = 0;
        first = 0;
        kind = FIELD_DEBUG_WARNING_NUMBERED;
    }

    virtual ~FieldDebugNumberedWarning()
    {
    }

    virtual void format(char* buffer);

    u32 first;
    u32 second;
};

/**
 * @brief Run the field at one step per frame.
 * @param context Field context.
 */
static inline void field_use_fixed_step(ResidentContext* context)
{
    g_frame_ticks = 1.0f;
    g_frame_seconds = 1.0f / 60.0f;
    context->time_step = 1.0f;
    context->unkA0 = 5.0f;
    context->state_flags.time_step_hold_active = 0;
    g_field_runtime->rate = g_frame_ticks;
}

void FieldDebugCaptureTask::release()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

s32 FieldDebugCaptureTask::get_default_list_kind()
{
    return kind;
}

void FieldDebugCaptureTask::update()
{
    if (jittered)
    {
        s32 frame = g_field_context_ref->context->debug_state->capture_frame;
        LibCamera* camera = g_field_context_ref->context->camera->active_camera;
        frame++;

        if (camera)
        {
            if (frame >= 0)
            {
                func_00433170(g_display, frame, 0x4500000);
            }

            s32 next = frame + 1;

            if (next > FIELD_DEBUG_JITTER_FRAMES)
            {
                frame = -2;
                func_00432AC0(g_display, g_host0_so3_image_text, 4, 4, 0x4500000);
                release();
            }
            else if (next < FIELD_DEBUG_JITTER_FRAMES)
            {
                FieldVec4B offset(0.0f, 0.0f, 0.0f, 0.0f);
                offset.x = 0.25f * (next & 3);
                offset.y = 0.25f * (next >> 2);
                func_004F19D0(camera, &offset);
            }
        }

        g_field_context_ref->context->debug_state->capture_frame = frame;
    }
    else if (g_field_context_ref->context->debug_state->capture_frame >= FIELD_DEBUG_CAPTURE_READY)
    {
        func_004F4890(g_display, g_field_context_ref->context->render_count & 1);
        func_00432140(g_host0_so3_image_text, 640, 224, g_field_context_ref->context->vblank_count, g_display, 1, 0, 0, 0x3000000);
        release();
        g_field_context_ref->context->debug_state->capture_frame = FIELD_DEBUG_CAPTURE_DONE;
    }
}

/**
 * @brief Add the warning that a packet has no room for three more quadwords.
 * @param object Object that was drawing.
 */
void debug_warn_no_packet_memory(void* object)
{
    debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_NO_PACKET_MEMORY, 3, reinterpret_cast<u32>(object));
}

void FieldDebugNamedWarning::format(char* buffer)
{
    sprintf(buffer, g_numbers_format_7, warning, name);
}

void FieldDebugNumberedWarning::format(char* buffer)
{
    sprintf(buffer, g_numbers_format_8, warning, first, second);
}

void FieldDebugState::remove_watch(s32 id)
{
    for (s32 i = 0; i < FIELD_DEBUG_WATCH_COUNT; i++)
    {
        if (watches[i].id == id)
        {
            strcpy(watches[i].name, g_fld_reserve_text);
            watches[i].value = 0;
            break;
        }
    }
}

/**
 * @brief Put a value in the first free watch slot.
 * @param state Debug state.
 * @param name Label, cut to 16 characters.
 * @param value Value to copy into the slot.
 * @param size Size of the value in bytes.
 * @return The slot's id, or -1 when every slot is taken.
 */
static inline s32 fill_watch(FieldDebugState* state, const char* name, const void* value, s8 size)
{
    for (s32 i = 0; i < FIELD_DEBUG_WATCH_COUNT; i++)
    {
        if (lib_compare_bounded_strings(state->watches[i].name, g_fld_reserve_text, FIELD_DEBUG_WATCH_NAME_SIZE) == 0)
        {
            strncpy(state->watches[i].name, name, FIELD_DEBUG_WATCH_NAME_SIZE);
            state->watches[i].value = 0;
            memcpy(&state->watches[i].value, value, size);
            return state->watches[i].id;
        }
    }

    return -1;
}

s32 FieldDebugState::add_watch(const char* name, const void* value, s8 size)
{
    return fill_watch(this, name, value, size);
}

u8 FieldDebugState::is_fast_forwarding() const
{
    FieldDisplayScript* script = g_field_context_ref->context->script;

    if (!script)
    {
        return false;
    }

    if (script->event_active)
    {
        return fast_forward;
    }

    return false;
}

/**
 * @brief Test for the end of an unlinked list.
 * @param node List node.
 * @return True without a node.
 */
static inline bool field_node_missing(const FieldListLinks* node)
{
    return !node;
}

// TODO: The warning constructors only inline all the way down with a deeper limit.
#pragma push
#pragma inline_depth(6)
void debug_warn_named(FieldDebugState* state, u32 warning, const char* name)
{
    if (static_cast<s32>(state->warnings.node_count) >= FIELD_DEBUG_WARNING_LIMIT)
    {
        return;
    }

    FieldListLinks* node = state->warnings.list_head();

    while (true)
    {
        node = node->next;

        if (field_node_missing(node) || state->warnings.list_head() == node)
        {
            break;
        }

        FieldDebugNamedWarning* record = reinterpret_cast<FieldDebugNamedWarning*>(node);

        if (record->kind == FIELD_DEBUG_WARNING_NAMED && warning == record->warning &&
            lib_compare_bounded_strings(name, record->name, FIELD_DEBUG_WARNING_NAME_SIZE - 1) == 0)
        {
            return;
        }
    }

    FieldDebugNamedWarning* record = new (1190, g_debug_cpp_name) FieldDebugNamedWarning;

    if (!record)
    {
        debug_report_error(1192, g_debug_cpp_name, 0xA0B3, 0, 0, 0, 0);
        return;
    }

    record->warning = warning;
    memcpy(record->name, name, FIELD_DEBUG_WARNING_NAME_SIZE);
    record->name[FIELD_DEBUG_WARNING_NAME_SIZE - 1] = 0;
    state->warnings.append_node(record, LibUpdateList::DEFAULT_NODE_KIND);
}

void debug_warn(FieldDebugState* state, u32 warning, u32 first, u32 second)
{
    if (static_cast<s32>(state->warnings.node_count) >= FIELD_DEBUG_WARNING_LIMIT)
    {
        return;
    }

    FieldListLinks* node = state->warnings.list_head();

    while (true)
    {
        node = node->next;

        if (field_node_missing(node) || state->warnings.list_head() == node)
        {
            break;
        }

        FieldDebugNumberedWarning* record = reinterpret_cast<FieldDebugNumberedWarning*>(node);

        if (record->kind == FIELD_DEBUG_WARNING_NUMBERED && warning == record->warning && first == record->first && second == record->second)
        {
            return;
        }
    }

    FieldDebugNumberedWarning* record = new (1162, g_debug_cpp_name) FieldDebugNumberedWarning;

    if (!record)
    {
        debug_report_error(1164, g_debug_cpp_name, 0xA0B3, 0, 0, 0, 0);
        return;
    }

    record->warning = warning;
    record->first = first;
    record->second = second;
    state->warnings.append_node(record, LibUpdateList::DEFAULT_NODE_KIND);
}

#pragma pop

void FieldDebugState::on_packet_complete(u32 value)
{
    lib_finish_packet(this);
}

void FieldDebugState::render()
{
    dma_pending = 1;
    resident_packet_submit(packet, static_cast<LibDmaCallbacks*>(this));
    resident_packet_submit(text->packet, 0);
}

void FieldDebugState::print_vector(const char* name, const float* vector, s32 exact)
{
    char buffer[32];

    text->print(name);
    text->print(D_335CC0);

    if (exact)
    {
        sprintf(buffer, g_numbers_format_9, vector[0]);
        text->print(buffer);
    }
    else
    {
        text->print(resident_format_decimal(buffer, vector[0], 0, ' '));
    }

    text->print(D_335CD0);

    if (exact)
    {
        sprintf(buffer, g_numbers_format_9, vector[1]);
        text->print(buffer);
    }
    else
    {
        text->print(resident_format_decimal(buffer, vector[1], 0, ' '));
    }

    text->print(D_335CD0);

    if (exact)
    {
        sprintf(buffer, g_numbers_format_9, vector[2]);
        text->print(buffer);
    }
    else
    {
        text->print(resident_format_decimal(buffer, vector[2], 0, ' '));
    }

    text->print(D_335CD8);
}

inline void FieldDebugState::print_value(const char* name, s32 value)
{
    char buffer[16];

    text->print(name);
    text->print(D_335CC0);
    text->print(resident_format_decimal(buffer, value, 0, ' '));
    text->print(D_335CD8);
}

inline void FieldDebugState::print_pair(const char* name, s32 first, s32 second)
{
    char buffer[16];

    text->print(name);
    text->print(D_335CC0);
    text->print(resident_format_decimal(buffer, first, 0, ' '));
    text->print(D_335CD0);
    text->print(resident_format_decimal(buffer, second, 0, ' '));
    text->print(D_335CD8);
}

inline void FieldDebugState::print_address(const char* name, u32 address)
{
    char buffer[16];

    text->print(name);
    text->print(g_x_text);
    sprintf(buffer, g_numbers_format_10, address);
    text->print(buffer);
    text->print(D_335CD8);
}

inline void FieldDebugState::print_resource(const char* name, u32 kind, u32 address)
{
    char buffer[16];

    text->print(name);
    text->print(D_335CC0);
    *reinterpret_cast<u32*>(buffer) = kind;
    buffer[4] = 0;
    text->print(buffer);
    text->print(D_335CD0);
    sprintf(buffer, g_numbers_format_10, address);
    text->print(buffer);
    text->print(D_335CD8);
}

/**
 * @brief Start writing a packet from the top, past the room for its header.
 * @param packet Packet to rewind.
 */
static inline void rewind_packet(LibPacketBuffer* packet)
{
    packet->unk08 = packet->unk00 + 0x40;
    packet->unk0c = packet->unk08;
}

/**
 * @brief Get a vector's components.
 * @param vector Vector.
 * @return Its x, followed by y, z and w.
 */
static inline const float* vector_components(const FieldVec4B& vector)
{
    return &vector.x;
}

/**
 * @brief Draw a filled rectangle.
 * @param packet Packet to write to.
 * @param rect Rectangle in screen pixels.
 * @param depth Depth value.
 * @param color Packed colour.
 */
static inline void fill_rect(LibPacketBuffer* packet, LibScreenRect rect, s32 depth, u32 color)
{
    resident_packet_add_rectangle(packet, rect.x, rect.y, rect.width, rect.height, depth, color);
}

/**
 * @brief Pack the sound list's state for the debug screen.
 * @param sounds Sound list.
 * @return Flag bits, with the upload state in the top byte.
 */
static inline u32 field_sound_state(FieldSoundList* sounds)
{
    u32 state = 0;
    bool waiting = false;

    for (s32 i = 0; i < FIELD_VOICE_REQUEST_COUNT; i++)
    {
        if (sounds->requests[i].queued)
        {
            waiting = true;
            break;
        }
    }

    state |= sounds->music_switch_pending ? 1 : 0;
    state |= sounds->music_stopped ? 2 : 0;
    state |= sounds->fade_queued ? 4 : 0;
    state |= waiting ? 8 : 0;
    state |= sounds->music_level_duration > 0.0f ? 0x10 : 0;
    state |= sounds->reverb_changed ? 0x20 : 0;
    state |= sounds->upload_state << 24;
    return state;
}

/**
 * @brief Get the queue's sound reading flag.
 * @param queue Resource queue.
 * @return Nonzero while it reads for the sound system.
 */
static inline u8 queue_reading_sound(const ResidentResourceQueue* queue)
{
    return queue->reading_sound;
}

/**
 * @brief Get the queue's status.
 * @param queue Resource queue.
 * @return Nonzero while a request is active.
 */
static inline u8 queue_status(const ResidentResourceQueue* queue)
{
    return queue->status;
}

void FieldDebugState::build_packet(const void* matrix, void* context)
{
    packet_built = 0;
    dma_pending = 0;

    const ResidentContext* field = g_field_context_ref->context;

    if (field->state_flags.battle_starting || field->map_reloading || field->unkde_3 || field->state_flags.menu_open ||
        field->state_flags.menu_active)
    {
        return;
    }

    if (start_delay > 0.0f)
    {
        return;
    }

    s32 row;
    s32 index;
    float scale_x;
    float scale_y;
    s32 free_size;
    s32 used_size;

    rewind_packet(packet);
    packet->is_blended = 1;
    resident_packet_set_alpha_2(packet, D_4FC550[0]);
    text->begin(16, 16);
    func_004F33D0(g_display, &scale_x, &scale_y);

    if (paused)
    {
        if (capture_frame < -1)
        {
            text->set_style(FIELD_DEBUG_WHITE, 20, 20);
            text->set_position(32, 32);
            text->print(g_pause_text);
        }
    }
    else
    {
        switch (options_locked)
        {
        case FIELD_DEBUG_SCREEN_NONE:
            if (g_field_context_ref->context->state_flags.menu_active)
            {
                break;
            }

            if (options & FIELD_DEBUG_MEMORY)
            {
                main_memory_free = lib_largest_free_block();
                print_value(g_main_mem_text, main_memory_free);

                if (g_field_context_ref->context->field_heap)
                {
                    g_field_context_ref->context->field_heap->get_usage(&free_size, &used_size);
                    particle_memory_free = free_size;
                    print_value(g_part_mem_text, particle_memory_free);
                }

                if (g_field_context_ref->context->resident_heap)
                {
                    g_field_context_ref->context->resident_heap->get_usage(&free_size, &used_size);
                    print_value(g_class_mem_text, free_size);
                }

                print_value(g_vram_text, func_004F4050(g_vram_allocator));
            }

            if (options & FIELD_DEBUG_SPEED)
            {
                if (g_field_context_ref->context->state_flags.time_step_hold_active)
                {
                    text->set_style(FIELD_DEBUG_RED, -1, -1);
                }

                print_pair(g_core_speed_text, drawer_time, drawer_time_peak);
                print_pair(g_rendering_speed_text, renderer_time, renderer_time_peak);
                print_pair(g_gs_speed_text, update_time, update_time_peak);
                text->set_style(FIELD_DEBUG_WHITE, -1, -1);

                if (slow_frame_hold >= 0)
                {
                    text->set_style(FIELD_DEBUG_RED, -1, -1);
                }

                print_pair(g_total_speed_text, total_time, total_time_peak);
                text->set_style(FIELD_DEBUG_WHITE, -1, -1);
                print_value(g_storage_text, g_resource_archive->disc_thread.unk60);
            }

            if (options & FIELD_DEBUG_ETC)
            {
                print_value(g_count_text, g_field_context_ref->context->update_count);

                if (g_field_context_ref->context->sounds)
                {
                    print_vector(g_sound_text,
                                 vector_components(FieldVec4B(field_sound_state(g_field_context_ref->context->sounds),
                                                              static_cast<s32>(g_field_context_ref->context->sounds->node_count), 0.0f, 1.0f)),
                                 0);
                }

                D_001B65EC = 1;
            }
            else
            {
                D_001B65EC = 0;
            }

            if (options & FIELD_DEBUG_CAMERA)
            {
                FieldCamera* camera = g_field_context_ref->context->camera;
                FieldCameraMotion* motion = &camera->motion;
                print_vector(g_camera_text, &motion->current_position.x, 1);
                print_vector(g_target_text, &camera->focus.current_position.x, 1);
                print_value(g_roll_text, 180.0f * motion->roll / 3.1415927f);
                print_value(g_zoom_text, 20.0f * motion->zoom);
                print_value(g_view_text, 180.0f * g_field_context_ref->context->camera->active_camera->horizontal_fov / 3.1415927f);
            }

            if (options & FIELD_DEBUG_LANDSCAPE_NAME)
            {
                char names[10][17];
                FieldLoader* loader = g_field_context_ref->context->loader;

                if (loader && loader->current_object)
                {
                    s32 count = reinterpret_cast<FieldMapObject*>(loader->current_object)
                                    ->collect_ground_names(&g_field_context_ref->context->player->position, names, 10);
                    text->print(g_landscape_object_name_text);

                    for (s32 i = 0; i < count; i++)
                    {
                        text->print(names[i]);

                        if (i & 1)
                        {
                            text->print(D_335DB8);
                        }
                        else
                        {
                            text->print(D_335DC0);
                        }
                    }
                }
            }

            if (options & FIELD_DEBUG_SOUND_LIST)
            {
                char line[128];
                FieldSoundList* sounds = g_field_context_ref->context->sounds;
                FieldListLinks* node = sounds->list_head();
                s32 y = 8;

                while (true)
                {
                    node = node->next;

                    if (sounds->list_head() == node)
                    {
                        break;
                    }

                    FieldSound* sound = static_cast<FieldSound*>(node);
                    text->set_position(256, y);
                    sprintf(line, g_se_format, sound->kind_flags, sound->sound);
                    y += 16;
                    text->print(line);
                }
            }

            if (options & FIELD_DEBUG_STORAGE)
            {
                char name[16];
                float x = 192.0f;
                row = 0;
                text->set_position(x, 16);
                print_value(g_storage_status_text, g_resource_archive->disc_thread.unk60);
                print_value(g_storage_mode_text, g_resource_archive->disc_thread.unk50);
                print_value(g_read_sync_text, g_resource_archive->read_busy);
                print_value(g_q_reading_sound_text, queue_reading_sound(g_resource_queue));
                print_value(g_q_active_text, queue_status(g_resource_queue));
                ResidentResourceRequest* request = 0;

                while (true)
                {
                    request = func_00103990(g_resource_queue, request, 0, 0, 0, -1, 0);

                    if (!request)
                    {
                        break;
                    }

                    sprintf(name, g_numbers_format_11, request->file_key);
                    print_pair(name, request->request_kind, request->state);
                    row++;

                    if (row >= FIELD_DEBUG_ROWS)
                    {
                        x += 192.0f;
                        text->set_position(x, 16);
                        row = 0;
                    }
                }
            }

            if (g_field_context_ref->context->input->held[1] & 0x100)
            {
                if (g_field_context_ref->context->input->repeated[0] & 0x10)
                {
                    memory_page--;

                    if (memory_page < 0)
                    {
                        memory_page = 0;
                    }
                }

                if (g_field_context_ref->context->input->repeated[0] & 0x40)
                {
                    memory_page++;

                    if (memory_page > FIELD_DEBUG_LAST_PAGE)
                    {
                        memory_page = FIELD_DEBUG_LAST_PAGE;
                    }
                }

                float x = 192.0f;
                row = 0;
                ResidentEntryTable* table = resident_get_entry_table(resident_get_system());
                text->set_position(x, 16);
                print_value(g_memory_map_text, memory_page);

                switch (memory_page)
                {
                case 0:
                {
                    print_address(g_obj_data_base_text, g_image_registry);
                    print_address(g_btl_com_text, resident_find_entry(table, RESIDENT_ENTRY_BONUS_VALUES));
                    print_address(g_fld_part_class_text, reinterpret_cast<u32>(g_field_context_ref->context->field_heap));
                    print_address(g_fld_part_text, reinterpret_cast<u32>(g_field_context_ref->context->field_heap->memory));
                    print_address(g_ranking_text, resident_find_entry(table, RESIDENT_ENTRY_RANKING));
                    print_address(g_btl_camp_text, resident_find_entry(table, RESIDENT_ENTRY_BATTLE_MENU_POSITIONS));
                    print_address(g_sce_com_text, resident_find_entry(table, RESIDENT_ENTRY_RUNTIME_VALUES));
                    print_address(g_fld_class_class_text, reinterpret_cast<u32>(g_field_context_ref->context->resident_heap));
                    print_address(g_fld_class_text, reinterpret_cast<u32>(g_field_context_ref->context->resident_heap->memory));
                    index = 9;
                    s32 i;
                    FieldMapObject** object = reinterpret_cast<FieldMapObject**>(g_field_context_ref->context->loader->map_objects);

                    for (i = 0; i < static_cast<u8>(g_field_context_ref->context->loader->map_object_count); i++, object++)
                    {
                        if (*object)
                        {
                            print_address(g_map_data_text, (*object)->map_data);
                            print_address(g_map_anim_data_text, reinterpret_cast<u32>((*object)->animation_data));
                            print_address(g_map_sce_data_text, (*object)->script_data);
                            index += 3;
                        }
                    }

                    break;
                }
                case 1:
                {
                    FieldResourceLoaderList* loaders = g_field_context_ref->context->loader_list;
                    FieldListLinks* node = reinterpret_cast<FieldListLinks*>(&loaders->sentinel);

                    while (true)
                    {
                        node = node->next;

                        if (reinterpret_cast<FieldListLinks*>(&loaders->sentinel) == node)
                        {
                            break;
                        }

                        switch (static_cast<FieldResourceLoadTask*>(node)->get_load_kind())
                        {
                        case FIELD_LOAD_KIND_CONTEXT:
                        {
                            FieldSceneResourceLoader* loader = static_cast<FieldSceneResourceLoader*>(node);

                            for (s32 i = 0; i < loader->request_count; i++)
                            {
                                u32 buffer = loader->requests[i].buffer_base;

                                if (buffer)
                                {
                                    print_address(g_read_map_text, buffer);
                                }
                            }

                            break;
                        }
                        case FIELD_LOAD_KIND_BATTLE:
                        {
                            FieldSceneResourceLoader* loader = static_cast<FieldSceneResourceLoader*>(node);

                            for (s32 i = 0; i < loader->request_count; i++)
                            {
                                u32 buffer = loader->requests[i].buffer_base;

                                if (buffer)
                                {
                                    print_address(g_read_btl_text, buffer);
                                }
                            }

                            break;
                        }
                        case FIELD_LOAD_KIND_SCRIPT:
                        {
                            FieldSceneResourceLoader* loader = static_cast<FieldSceneResourceLoader*>(node);

                            for (s32 i = 0; i < loader->request_count; i++)
                            {
                                u32 buffer = loader->requests[i].buffer_base;

                                if (buffer)
                                {
                                    print_address(g_read_pack_text, buffer);
                                }
                            }

                            break;
                        }
                        case FIELD_LOAD_KIND_MUSIC:
                        {
                            FieldResourceLoader* loader = static_cast<FieldResourceLoader*>(node);

                            for (s32 i = 0; i < loader->request_count; i++)
                            {
                                u32 buffer = loader->requests[i].buffer_base;

                                if (buffer)
                                {
                                    print_address(g_read_bgm_text, buffer);
                                }
                            }

                            break;
                        }
                        }

                        row++;

                        if (row >= FIELD_DEBUG_ROWS)
                        {
                            x += 192.0f;
                            text->set_position(x, 16);
                            row = 0;
                        }
                    }

                    break;
                }
                default:
                {
                    char name[16];
                    index = (memory_page - 2) * FIELD_DEBUG_ARCHIVE_ROWS;
                    FieldArchiveList* archives = g_field_context_ref->context->archives;
                    FieldListLinks* node = reinterpret_cast<FieldListLinks*>(&archives->sentinel);

                    while (true)
                    {
                        node = node->next;

                        if (reinterpret_cast<FieldListLinks*>(&archives->sentinel) == node)
                        {
                            break;
                        }

                        FieldArchiveLoader* loader = static_cast<FieldArchiveLoader*>(node);

                        if (index > 0)
                        {
                            index--;
                            continue;
                        }

                        if (loader->started)
                        {
                            sprintf(name, g_cdcomp_format, row + (memory_page - 2) * FIELD_DEBUG_ARCHIVE_ROWS);
                            print_resource(name, loader->kind, reinterpret_cast<u32>(loader->data()));
                        }
                        else
                        {
                            sprintf(name, g_cd_format, row + (memory_page - 2) * FIELD_DEBUG_ARCHIVE_ROWS);
                            print_resource(name, loader->kind, reinterpret_cast<u32>(loader->data()));
                        }

                        row++;

                        if (row >= FIELD_DEBUG_ARCHIVE_ROWS)
                        {
                            break;
                        }
                    }

                    break;
                }
                }
            }

            break;
        case FIELD_DEBUG_SCREEN_CONFIG:
        {
            fill_rect(packet, LibScreenRect(184, -16, 414, 44.0f + 206.0f * scale_y), g_screen_overlay_depth - 8, 0x50000000);
            text->set_position(232, 8);
            text->print(g_information_config_text);
            s32 y = -16.0f + 20.0f * scale_y;

            u32 option = 1;

            for (s32 i = 0; i < FIELD_DEBUG_OPTION_COUNT; i++)
            {
                text->set_position(204, y);
                text->print(g_hz3_text[i].name);
                text->set_position(366, y);

                const char** labels = D_328E00[g_hz3_text[i].kind];

                if (options & option)
                {
                    text->print(labels[0]);
                }
                else
                {
                    text->print(labels[1]);
                }

                y = y + 8.0f * scale_y;
                option <<= 1;
            }

            text->set_position(192, -16.0f + (22.0f + 7.6f * config_row) * scale_y);
            text->print(D_335F38);

            if (g_field_context_ref->context->input->repeated[0] & 0x10)
            {
                config_row--;

                if (config_row < 0)
                {
                    config_row += FIELD_DEBUG_OPTION_COUNT;
                }
            }

            if (g_field_context_ref->context->input->repeated[0] & 0x40)
            {
                config_row++;

                if (config_row >= FIELD_DEBUG_OPTION_COUNT)
                {
                    config_row -= FIELD_DEBUG_OPTION_COUNT;
                }
            }

            if (g_field_context_ref->context->input->pressed[0] & 0x3000)
            {
                options ^= 1 << config_row;

                switch (config_row)
                {
                case 12:
                    g_field_context_ref->context->player->set_visible(!(options & FIELD_DEBUG_NO_HERO), 1);
                    break;
                case 16:
                    shadow_mode_changed = 1;
                    break;
                case 17:
                    if (options & FIELD_DEBUG_STENCIL)
                    {
                        FieldObject* object = g_field_context_ref->context->loader->current_object;

                        if (object)
                        {
                            object->enable_model_lights();
                        }
                    }

                    break;
                case 21:
                {
                    LibSystemSettings* settings =
                        reinterpret_cast<LibSystemSettings*>(resident_find_entry(resident_get_entry_table(resident_get_system()), RESIDENT_ENTRY_SYSTEM_SETTINGS));

                    if (options & FIELD_DEBUG_WIDE_TV)
                    {
                        settings->widescreen = 1;
                    }
                    else
                    {
                        settings->widescreen = 0;
                    }

                    g_field_context_ref->context->camera->set_pixel_aspect(0);
                    g_field_context_ref->context->camera->fit_screen_bounds();
                    break;
                }
                case 24:
                    if (options & FIELD_DEBUG_READ_ERROR)
                    {
                        g_resource_archive->disc_thread.unk62 = 2;
                    }
                    else
                    {
                        g_resource_archive->disc_thread.unk62 = 0;
                    }

                    break;
                }
            }

            break;
        }
        case FIELD_DEBUG_SCREEN_RESOURCE:
            if (resource_task && resource_task->finished)
            {
                if (resource_task)
                {
                    resource_task->release();
                    resource_task = 0;
                }

                options_locked++;
            }

            break;
        case FIELD_DEBUG_SCREEN_RESET:
            fill_rect(packet, LibScreenRect(224, 68, 404, 132), g_screen_overlay_depth - 8, 0x50000000);
            text->set_position(240, 80);
            text->print(g_reset_scenario_ok_text);

            if ((g_field_context_ref->context->update_count & 63) < 32)
            {
                text->set_style(0x80303030, -1, -1);
            }
            else
            {
                text->set_style(FIELD_DEBUG_GRAY, -1, -1);
            }

            text->set_position(252, 104);
            text->print(g_push_red_key_text);
            break;
        }

        if ((options & FIELD_DEBUG_WARNING) && warnings.node_count)
        {
            char line[256];
            text->set_style(FIELD_DEBUG_GRAY, -1, -1);
            text->set_position(400, 8);
            text->print(g_warning_text);
            s32 y = 24;
            FieldListLinks* node = warnings.list_head();

            while (true)
            {
                node = node->next;

                if (field_node_missing(node) || warnings.list_head() == node)
                {
                    break;
                }

                reinterpret_cast<FieldDebugWarning*>(node)->format(line);
                text->set_position(400, y);
                text->print(line);
                y = y + 8.0f * scale_y;
            }
        }

        if (fast_forward)
        {
            text->set_style(FIELD_DEBUG_WHITE, 18, 18);
            text->set_position(16, 378);
            text->print(g_scenario_high_speed_text);
        }

        if (movie_recording)
        {
            text->set_style(FIELD_DEBUG_WHITE, 18, 18);
            text->set_position(16, 360);
            text->print(g_movie_recording_text);
        }

        FieldStatusPanel* status = g_field_context_ref->context->status_panel;

        if (status && status->creation_fast_forward)
        {
            text->set_style(FIELD_DEBUG_WHITE, 18, 18);
            text->set_position(16, 342);
            text->print(g_creator_high_speed_text);
        }

        if (options & FIELD_DEBUG_READ_CHECK)
        {
            if (func_0011F220(g_resource_archive) > 480)
            {
                resident_packet_add_rectangle(packet, 8, 8, 16, 16, g_screen_overlay_depth - 8, 0x800000FF);
            }
            else if (g_resource_archive->read_busy)
            {
                resident_packet_add_rectangle(packet, 8, 8, 16, 16, g_screen_overlay_depth - 8, 0x80FFA000);
                ResidentResourceRequest* request =
                    reinterpret_cast<ResidentResourceRequest*>(resident_find_resource_request(g_resource_queue, 0, 0, 0, -1, 0));

                if (request)
                {
                    s32 byte_count = request->byte_count;
                    s32 key = request->file_key;
                    s32 size = byte_count;

                    if (key == 0)
                    {
                        size = 0x800;
                    }

                    if (byte_count == 0)
                    {
                        size = resident_get_resource_size(g_resource_archive, key);
                    }

                    if (size)
                    {
                        text->set_position(24, 6);
                        text->set_style(FIELD_DEBUG_WHITE, 16, 16);
                        print_value(g_size_text, func_0011B530(g_resource_archive) * 100 / size);
                    }
                }
            }
        }
    }

    text->set_position(16, 16);
    packet_built = 1;
}

void FieldDebugState::update()
{
    if (g_field_context_ref->context->state_flags.battle_starting || g_field_context_ref->context->map_reloading ||
        g_field_context_ref->context->state_flags.menu_open || field_movie_active(g_field_context_ref) ||
        g_field_context_ref->context->state_flags.menu_active)
    {
        return;
    }

    if (start_delay > 0.0f)
    {
        start_delay -= g_frame_ticks;
        return;
    }

    if (shadow_mode_changed)
    {
        shadow_mode_changed = 0;
        schedule_shadow_switch(g_field_context_ref->context->player, (options & FIELD_DEBUG_SHADOW_VOLUME) != 0);
    }

    if (capture_frame >= FIELD_DEBUG_CAPTURE_ARMED && capture_frame <= FIELD_DEBUG_CAPTURE_READY)
    {
        capture_frame++;
    }

    if (capture_frame >= FIELD_DEBUG_CAPTURE_DONE)
    {
        paused = paused_before_capture;

        if (!paused)
        {
            g_field_context_ref->context->time_scale = 1.0f;
            field_update_time_step(g_field_context_ref->context, 0.0f);
            capture_frame = 0;
        }
        else
        {
            capture_frame = -2;
        }
    }

    if (capture_frame >= FIELD_DEBUG_CAPTURE_ARMED)
    {
        return;
    }

    if (g_field_context_ref->context->input->pressed[1] & 8)
    {
        capture_frame = FIELD_DEBUG_CAPTURE_ARMED;
        paused_before_capture = paused;
        stepping = 1;
        FieldDebugCaptureTask* task = new (231, g_debug_cpp_name) FieldDebugCaptureTask;

        if (task)
        {
            g_update_list->append_node(task, LibUpdateList::DEFAULT_NODE_KIND);
        }
    }

    if (stepping)
    {
        paused = 1;
        stepping = 0;
        g_field_context_ref->context->time_scale = 0.0f;
        field_update_time_step(g_field_context_ref->context, 0.0f);
    }
    else
    {
        if (g_field_context_ref->context->input->pressed[1] & 1)
        {
            paused ^= 1;

            if (paused)
            {
                capture_frame = -2;
                g_field_context_ref->context->time_scale = 0.0f;
            }
            else
            {
                g_field_context_ref->context->time_scale = 1.0f;
            }

            field_update_time_step(g_field_context_ref->context, 0.0f);
        }

        if (paused && capture_frame <= -2)
        {
            if (g_field_context_ref->context->input->pressed[1] & 0x1000)
            {
                FieldDebugCaptureTask* task = new (256, g_debug_cpp_name) FieldDebugCaptureTask;
                task->set_jittered(true);

                if (task)
                {
                    g_update_list->append_node(task, LibUpdateList::DEFAULT_NODE_KIND);
                }
            }
            else if (!stepping && (g_field_context_ref->context->input->pressed[1] & 0x2000))
            {
                g_field_context_ref->context->time_scale = 1.0f;
                field_update_time_step(g_field_context_ref->context, 0.0f);
                stepping = 1;
                paused = 0;
            }
        }
    }

    if (g_field_context_ref->context->input->pressed[0] & 4)
    {
        if (fast_forward)
        {
            field_use_fixed_step(g_field_context_ref->context);
        }
        else
        {
            field_use_fixed_step(g_field_context_ref->context);
            field_update_time_step(g_field_context_ref->context, 4.0f);
        }

        fast_forward ^= 1;
    }

    if (fast_forward)
    {
        FieldDisplayScript* script = g_field_context_ref->context->script;

        if (script->event_active)
        {
            s32 i;
            FieldScriptMessageWindow** windows = script->windows;

            for (i = 0; i < 16; i++)
            {
                if (windows[i])
                {
                    windows[i]->cut_text_short();
                }
            }

            field_use_fixed_step(g_field_context_ref->context);
            field_update_time_step(g_field_context_ref->context, 4.0f);
        }
        else
        {
            field_use_fixed_step(g_field_context_ref->context);
        }
    }

    if ((options & FIELD_DEBUG_CHECK_TOTAL) && total_time > FIELD_DEBUG_SLOW_FRAME && slow_frame_hold == -2)
    {
        if (slow_frame_hold < 0)
        {
            g_field_context_ref->context->time_scale = 0.0f;
            field_update_time_step(g_field_context_ref->context, 0.0f);
        }

        slow_frame_hold = 30;
    }

    if (slow_frame_hold > -2)
    {
        slow_frame_hold--;

        if (slow_frame_hold == -1)
        {
            g_field_context_ref->context->time_scale = 1.0f;
            field_update_time_step(g_field_context_ref->context, 0.0f);
        }
    }

    switch (options_locked)
    {
    case FIELD_DEBUG_SCREEN_RESET:
        if (g_field_context_ref->context->input->pressed[0] & 0x2000)
        {
            FieldMapReload* reload = new FieldMapReload;

            if (!reload)
            {
                debug_report_error(374, g_debug_cpp_name, 0xA0B2, 0, 0, 0, 0);
                return;
            }

            g_update_list->append_node(reload, LibUpdateList::DEFAULT_NODE_KIND);
        }

        break;
    }

    if (options_locked != FIELD_DEBUG_SCREEN_RESOURCE && (!setting || (setting && setting->font_ready)) &&
        (g_field_context_ref->context->input->pressed[0] & g_field_context_ref->settings_record->cancel_buttons))
    {
        options_locked = FIELD_DEBUG_SCREEN_NONE;

        if (setting)
        {
            setting_flag = setting->flag;
            close_setting();
        }

        return;
    }

    if (!(g_field_context_ref->context->input->pressed[0] & 1) || g_field_context_ref->context->action_prompt_active)
    {
        return;
    }

    if (options_locked == FIELD_DEBUG_SCREEN_NONE)
    {
        g_field_context_ref->context->script->debug_screen_opened = 1;
    }

    options_locked++;

    switch (options_locked)
    {
    case FIELD_DEBUG_SCREEN_SETTING:
        setting = new (417, g_debug_cpp_name) FieldDebugSetting;

        if (!setting)
        {
            debug_report_error(419, g_debug_cpp_name, 0xA0B1, 0, 0, 0, 0);
            return;
        }

        setting->flag = setting_flag;
        lib_queue_display_object(g_field_runtime, setting);
        break;
    case FIELD_DEBUG_SCREEN_CONFIG:
        if (setting)
        {
            if (setting->font_ready && !setting->closing)
            {
                setting_flag = setting->flag;
                close_setting();
            }
            else
            {
                options_locked--;
            }
        }

        break;
    case FIELD_DEBUG_SCREEN_RESOURCE:
        resource_task = new (439, g_debug_cpp_name) FieldDebugResourceTask;

        if (resource_task)
        {
            g_update_list->append_node(resource_task, LibUpdateList::DEFAULT_NODE_KIND);
        }

        break;
    case FIELD_DEBUG_SCREEN_RESET:
        options_locked--;
        break;
    }

    if (options_locked >= FIELD_DEBUG_SCREEN_COUNT)
    {
        options_locked = FIELD_DEBUG_SCREEN_NONE;
    }

    if (options_locked == FIELD_DEBUG_SCREEN_NONE)
    {
        g_field_context_ref->context->script->debug_screen_closed = 1;
    }
}

void FieldDebugState::destroy()
{
    lib_object_detach_owner(display);

    if (display)
    {
        display->destroy();
        display = 0;
    }

    close_setting();
    LibTransformOwner::destroy();
}

FieldDebugState::~FieldDebugState()
{
    delete text;
    text = 0;
    delete packet;
    packet = 0;
    warnings.release_nodes();
}

void FieldDebugState::set_frame_times(s32 drawer_time, s32 renderer_time, s32 update_time, s32 total_time)
{
    this->drawer_time = drawer_time;
    this->renderer_time = renderer_time;
    this->update_time = update_time;

    if (slow_frame_hold < 0)
    {
        this->total_time = total_time;
    }

    FieldLoader* loader = g_field_context_ref->context->loader;

    if (!loader)
    {
        return;
    }

    FieldObject* object = loader->current_object;

    if (loader->map_ready && object && object->is_active() && !g_field_context_ref->context->is_suspended)
    {
        if (peak_delay > 0.0f)
        {
            peak_delay -= g_frame_ticks;
        }
        else
        {
            if (drawer_time_peak < drawer_time)
            {
                drawer_time_peak = drawer_time;
            }

            if (renderer_time_peak < renderer_time)
            {
                renderer_time_peak = renderer_time;
            }

            if (update_time_peak < update_time)
            {
                update_time_peak = update_time;
            }

            if (total_time_peak < total_time)
            {
                total_time_peak = total_time;
            }
        }
    }
}

FieldDebugState::FieldDebugState()
{
    void* previous = resident_exchange_allocation_heap(0);
    display = new (49, g_debug_cpp_name) FieldTransformList(0x9C40);
    resident_exchange_allocation_heap(previous);
    unk98 = 0;
    unk9c = 0;
    void* text_previous = resident_exchange_allocation_heap(0);
    text = new (54, g_debug_cpp_name) LibScreenText(0x1400);
    resident_exchange_allocation_heap(text_previous);
    void* packet_previous = resident_exchange_allocation_heap(0);
    packet = new (55, g_debug_cpp_name) LibPacketBuffer(0x2000);
    resident_exchange_allocation_heap(packet_previous);

    if (!display || !text || !packet)
    {
        debug_report_error(58, g_debug_cpp_name, 0xA03B, 0, 0, 0, 0);
        return;
    }

    text->depth = g_screen_overlay_depth;
    text->set_unk18(1);
    static_cast<LibRenderer*>(g_renderer)->append_node(display, LibUpdateList::DEFAULT_NODE_KIND);
    options_locked = -1;
    options = 0;
    unk130 = 0;
    setting = 0;
    drawer_time = 0;
    renderer_time = 0;
    setting_flag = 0;
    capture_frame = 0;
    start_delay = 5.0f;
    peak_delay = 10.0f;
    slow_frame_hold = -1;
    memory_page = 0;

    for (s32 i = 0; i < FIELD_DEBUG_WATCH_COUNT; i++)
    {
        strcpy(watches[i].name, g_fld_reserve_text);
        watches[i].value = 0;
        watches[i].id = fill_watch(this, watches[i].name, &watches[i].value, sizeof(watches[i].value));
    }

    renderer_time_peak = 0;
    update_time_peak = 0;
    drawer_time_peak = 0;
    total_time_peak = 0;
    peak_delay = 10.0f;
    build_pass = 1;
    draw_flags = 0x400;
    type_id = 0x4003;
    options = FIELD_DEBUG_CAMERA | FIELD_DEBUG_SPEED | FIELD_DEBUG_ETC | (1 << 4) | FIELD_DEBUG_READ_CHECK | FIELD_DEBUG_WARNING;
    options_locked = FIELD_DEBUG_SCREEN_NONE;
    config_row = 0;
    close_setting();
    paused = 0;
    stepping = 0;
    fast_forward = 0;
    movie_recording = 0;
    shadow_mode_changed = 0;
}

s32 FieldDebugState::get_default_list_kind()
{
    return 2;
}

void FieldDebugState::set_default_draw_bucket()
{
    draw_bucket = 10;
}
