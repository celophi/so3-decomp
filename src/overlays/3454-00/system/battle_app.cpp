#include "overlays/3454-00/battle_occlusion_fader.h"
#include "overlays/3454-00/battle_resident_entries.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_packets.h"
#include "overlays/3454-00/battle_tail_line_grid.h"
#include "overlays/3454-00/battle_tutorial.h"
#include "overlays/3454-00/characters/actor_path.h"
#include "overlays/3454-00/characters/item_ball.h"
#include "overlays/3454-00/characters/noise_filter.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/interface/battle_interface_input.h"
#include "overlays/3454-00/battle_camera.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3454-00/interface/field_forward_read.h"
#include "overlays/3454-00/magic/item_effect_base.h"
#include "overlays/3454-00/system/battle_setup.h"
#include "overlays/3454-00/system/inline_methods.h"
#include "overlays/3454-00/battle_setup.h"
#include "overlays/3454-00/battle_data.h"
#include "overlays/3454-00/battle_script.h"

extern BootTrackPool<BootPooledFloatCurveTrack>* g_float_curve_track_pool;
extern BootTrackPool<BootPooledFloatQuaternionTrack>* g_float_quaternion_track_pool;
extern BootTrackPool<BootPooledFloatTrack>* g_float_track_pool;
extern s32 g_particle_grid_ground;
extern BootTrackPool<BootPooledQuaternionCurveTrack>* g_quaternion_curve_track_pool;
extern BootTrackPool<BootPooledQuaternionTrack>* g_quaternion_track_pool;
extern s32 g_shadow_caster_ground;
extern BootTrackPool<BootPooledSlerpQuaternionTrack>* g_slerp_quaternion_track_pool;
extern BootTrackPool<BootPooledVectorCurveTrack>* g_vector_curve_track_pool;
extern BootTrackPool<BootPooledVectorTrack>* g_vector_track_pool;

struct WordSetterOwnertext_001DD3C0
{
    u8 unk00[0x70];
    u32 unk70;
};

struct WordGetterOwnertext_001DD3C0
{
    u8 unk00[0xD58];
    u32 unkd58;
};

/** Partial receiver with three aligned quadword slots and a ready byte at 0x50. */
struct QuadwordSetterOwnertext_001DD3C0
{
    u8 unk00[0x20];
    unsigned __int128 slots[3];
    u8 ready;
};

struct BattleChecksumState
{
    u8 pad00[0x70];
    s16 unk70;
    s16 unk72;
    s16 unk74;
    s16 unk76;
    s16 unk78;
    s16 unk7A;
    s16 unk7C;
    s16 unk7E;
    s16 unk80;
    u8 pad82[0x22];
    u32 checksumA4;
    u32 checksumA8;
    u32 checksumAC;
    u32 checksumB0;
};

struct BattleCheckedWordState
{
    u8 pad00[0x34];
    u32 unk34;
    u32 unk38;
    u32 unk3c;
    u32 unk40;
    u32 unk44;
    u32 unk48;
    u32 unk4c;
    u32 unk50;
    u32 unk54;
    u32 unk58;
    u32 unk5c;
    u32 unk60;
    u8 pad64[0x30];
    u32 unk94;
    u32 unk98;
    u32 unk9c;
    u32 unka0;
    u8 pada4[4];
    u32 unka8;
};

/**
 * @brief Report the default list kind of the pads, which is the update list.
 * @return Always zero.
 */
s32 BattlePads::get_default_list_kind()
{
    return 0;
}

class Battle1DD410Object
{
public:
    virtual void func_slot08(s32 value0);
};

/**
 * @brief Delete a list object through its virtual destructor.
 * @param self Object, or null.
 */
void delete_list_object(Battle1DD410Object* self)
{
    if (self != 0)
    {
        self->func_slot08(1);
    }
}

struct Battle1DD440Object
{
    s32 unk00;
};

/**
 * @brief Take a list object out of its list and destroy it.
 * @param self Object, or null.
 * @param should_free Free the storage when positive.
 * @return The object.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* destroy_list_object(Battle1DD440Object* self, s16 should_free)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15BE60;
        lib_object_detach_owner(self);

        if (self != 0)
        {
            self->unk00 = (s32)D_15BE50;

            if (self != 0)
            {
                self->unk00 = (s32)D_15BE40;
            }
        }

        if (should_free > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

/**
 * @brief Draw nothing; the version for list objects that have nothing to draw.
 * @param object Object; unused.
 */
void render_list_object(void* object)
{
}

/**
 * @brief Allow or forbid a pad to vibrate.
 * @param port Pad port.
 * @param is_enabled Whether it may vibrate.
 */
void BattlePads::set_vibration_enabled(s32 port, s32 is_enabled)
{
    resident_pad_set_vibration_enabled(g_input_system, port, is_enabled);
}

/**
 * @brief Fade one motor of a pad from one strength to another.
 * @param index Pad.
 * @param motor_index Motor.
 * @param start_level Strength at the start, limited to 0 to 255.
 * @param end_level Strength at the end, limited to 0 to 255.
 * @param duration Duration.
 * @return The pad's new vibration number.
 */
u32 BattlePads::start_pad_motor_fade(s32 index, s32 motor_index, s32 start_level, s32 end_level, s32 duration)
{
    BattlePad* pad = &pads[index];
    BattlePadMotor* motor = &pad->motors[motor_index];

    if (start_level > 0xFF)
    {
        start_level = 0xFF;
    }
    else if (start_level < 0)
    {
        start_level = 0;
    }

    if (end_level > 0xFF)
    {
        end_level = 0xFF;
    }
    else if (end_level < 0)
    {
        end_level = 0;
    }

    motor->level = start_level;
    motor->start_level = start_level;
    motor->end_level = end_level;
    motor->elapsed = 0;
    motor->duration = duration;
    return pad->vibration_id = (pad->vibration_id + 1) & 0x7FFFFFFF;
}

/**
 * @brief Advance a motor by a step and work out its level.
 * @param motor Motor.
 * @param step Elapsed frames.
 */
static inline void advance_motor(BattlePadMotor* motor, s32 step)
{
    if (motor->elapsed < motor->duration)
    {
        s16 duration = motor->duration;
        s16 elapsed = motor->elapsed + step;

        if (elapsed >= duration)
        {
            elapsed = duration;
        }

        motor->level = motor->start_level + elapsed * (motor->end_level - motor->start_level) / duration;
        motor->elapsed = elapsed;
        motor->duration = duration;
    }
}

/** @brief Read both pads and advance their motors. The motors stop while the battle is paused, and after six seconds. */
void BattlePads::update()
{
    BattlePad* pad = pads;
    s32 step = (s16)(s32)g_battle->frame_ticks;
    bool stopped = false;
    u8 flags = g_battle->status->pause_flags;

    if (flags & 0xB)
    {
        stopped = true;
    }

    if (!(flags & 8))
    {
        g_field_runtime->read_pads();
    }

    for (s32 slot = 0; slot < 2; slot++, pad++)
    {
        s16 levels[2];
        pad->held = resident_pad_get_held(g_input_system, slot);
        pad->held_since_clear = resident_pad_get_held_since_clear(g_input_system, slot);
        pad->pressed = resident_pad_get_pressed(g_input_system, slot);
        pad->repeated = resident_pad_get_repeated(g_input_system, slot);
        resident_pad_get_sticks(g_input_system, slot, &pad->right_x, &pad->right_y, &pad->left_x, &pad->left_y);
        resident_pad_clear_latched(g_input_system, slot);

        if (stopped)
        {
            levels[0] = 0;
            levels[1] = 0;
        }
        else
        {
            BattlePadMotor* motor = pad->motors;

            for (s32 i = 0; i < 2; i++, motor++)
            {
                advance_motor(motor, step);
                levels[i] = motor->level;
            }

            if (levels[0] > 0)
            {
                levels[0] = 1;
            }
            else
            {
                levels[0] = 0;
            }

            if (levels[0] > 0 || levels[1] > 0)
            {
                pad->vibration_time += (s16)step;

                if (pad->vibration_time >= 360)
                {
                    for (s32 i = 0; i < 2; i++)
                    {
                        levels[i] = 0;
                        pad->motors[i].level = 0;
                        pad->motors[i].start_level = 0;
                        pad->motors[i].end_level = 0;
                    }
                }
            }
            else
            {
                pad->vibration_time = 0;
            }
        }

        resident_pad_set_vibration(g_input_system, slot, levels[0], levels[1]);
    }
}

/** @brief Stop the vibration of both pads. */
BattlePads::~BattlePads()
{
    for (s32 port = 0; port < PAD_COUNT; port++)
    {
        resident_pad_set_vibration(g_input_system, port, 0, 0);
    }
}

/** @brief Start with no buttons held; every button passes the masks. */
BattlePads::BattlePads()
{
    memset(pads, 0, sizeof(pads));
    pads[0].button_mask = -1;
    pads[1].button_mask = -1;
}

/** @brief Fill the video memory behind the frame buffers with zeros, 256 KiB at a time. */
void BattleApp::clear_video_memory()
{
    const s32 block_size = 0x40000;
    GsLoadImage upload;
    resident_sync_gs_path(g_input_system, 0, 0);
    s32 pixels = allocate_low_block(block_size, 0x80);
    FlushCache(0);

    if (pixels != 0)
    {
        if (g_display != 0)
        {
            memset((void*)pixels, 0, block_size);
            s32 block_count = (g_display->vram_free_page >> 5) + 1;

            for (s32 block = 0; block < block_count; block++)
            {
                sceGsSetDefLoadImage(&upload, (s16)(block * 0x10000 / 64), 4, 1, 0, 0, 0x100, 0x100);
                FlushCache(0);
                sceGsExecLoadImage(&upload, (void*)pixels);
                resident_sync_gs_path(g_input_system, 0, 0);
            }
        }

        free((void*)pixels);
    }
}

/**
 * @brief Empty a renderer's draw lists.
 * @param renderer Renderer.
 */
static inline void reset_queue(LibRenderer* renderer)
{
    renderer->list_counts[0] = 0;
    renderer->list_counts[1] = 0;
    renderer->visible_count = 0;
}

/**
 * @brief Take a list object out of its list, delete it and clear the pointer to it.
 * @param object Pointer to the object, or to null.
 */
template <class T> static inline void release_object(T*& object)
{
    if (object != 0)
    {
        lib_object_detach_owner(object);
        object->destroy();
        object = 0;
    }
}

/** @brief Create the display again, with two 640x224 frame buffers. */
static inline void create_display()
{
    g_display = new (0) LibDisplay;
    FlushCache(0);

    if (g_display != 0)
    {
        g_display->initialize(2);
        g_display->vram_base_page = 0;
        g_display->set_scale(1, 1.0f, 1.0f, -1);
        g_display->configure_buffers(0, 640, 224, 2, 0x31);
        g_display->configure_display(0, 640, 224);
        g_display->set_clear_color(0, 0, 0, 0x7F);
        g_display->set_output(0, 0);
        g_display->refresh_scaled_packets();
    }
}

/**
 * @brief Take the battle apart: delete every manager, copy the party's records back, free the memory and start the
 *        next program. A tutorial or versus battle keeps the party as it was before.
 */
void BattleApp::end()
{
    s32 heap_allocations[4];
    resident_sound_stop_all(g_sound, 0);
    release_object(occlusion_fader);
    BattleStatus* status = g_battle->status;
    g_renderer->set_next_list(0);
    characters->set_next_list(0);
    g_update_list->lib_list_release_node_buffer();
    release_object(disc_error);
    release_object(tutorial);
    release_object(pads);

    BattleItemEffectPlayer* effect_player = item_effects;

    if (effect_player != 0)
    {
        effect_player->release_item_effect_data();
        operator delete(effect_player);
    }

    item_effects = 0;

    for (s32 pass = 0; pass < 2; pass++)
    {
        resident_drain_release_queues(g_resident_release_queues);
    }

    bool keeps_party_changes = true;

    if (g_battle->unk2c_bits.is_tutorial || g_battle->unk2c_bits.is_versus)
    {
        LibProtectedValues* bonus_values = g_battle->get_bonus_values();
        memcpy(bonus_values->record(), saved_bonus_values, sizeof(LibProtectedRecord));
        operator delete(saved_bonus_values);
        saved_bonus_values = 0;
        get_loader_storage()->battle_setup.func_003F4DE0();
        keeps_party_changes = false;
    }

    for (s32 layer = 0; layer < LAYER_COUNT; layer++)
    {
        g_field_runtime->remove_display_object(layers[layer]);

        if (layers[layer] != 0)
        {
            layers[layer]->destroy();
            layers[layer] = 0;
        }
    }

    operator delete(character_names);
    character_names = 0;
    delete g_field_runtime;
    g_field_runtime = 0;
    release_object(sequencers);
    resident_input_attach_display(g_input_system, display, 0);
    g_display_manager->set_display_effect(0, 0, 0, 0, 2, 0xFFFFFF);
    g_renderer->blur_pass->enabled = 0;
    g_renderer->glow_pass->enabled = 0;
    lib_object_detach_owner(camera->camera);
    release_object(camera);
    g_display_manager->current_display = 0;
    delete hit_marks;
    hit_marks = 0;
    delete tail_lines;
    tail_lines = 0;
    delete effect_textures;
    effect_textures = 0;
    operator delete(status->common_models);
    status->common_models = 0;
    operator delete(status->random_padding);
    status->random_padding = 0;
    operator delete(status->image_table);
    status->image_table = 0;
    operator delete(status->face_image_table);
    status->face_image_table = 0;
    operator delete(status->versus_image_table);
    status->versus_image_table = 0;
    operator delete(status->common_file_allocation);
    status->common_file_allocation = 0;
    delete effects;
    effects = 0;

    if ((s32)g_texture_cache != EE_SCRATCHPAD)
    {
        operator delete(g_texture_cache);
    }

    g_texture_cache = 0;
    release_object(actor_limiter);
    delete characters;
    characters = 0;
    delete stage_holder;
    stage_holder = 0;
    hand_over_field_files((Battle251450Object3*)field_file_reader);

    for (s32 pass = 0; pass < 2; pass++)
    {
        resident_drain_release_queues(g_resident_release_queues);
    }

    delete g_display;
    g_display = 0;
    void* previous_heap = resident_exchange_allocation_heap(0);
    create_display();
    resident_exchange_allocation_heap(previous_heap);
    g_field_allocation_heap = 0;

    if (field_heap != 0)
    {
        resident_heap_delete_children(field_heap);
    }

    FieldSavedState* saved_field = get_saved_field();

    if (saved_field->battle_heap_block != 0)
    {
        operator delete((void*)saved_field->battle_heap_block);
        saved_field->battle_heap_block = 0;
    }

    if (status->field_heap_allocation != 0)
    {
        free((void*)status->field_heap_allocation);
        status->field_heap_allocation = 0;
    }

    clear_video_memory();

    LibCharacterRecord* record = g_battle->party_records;
    LibCharacterEquipment* equipment = g_battle->party_equipment;

    for (s32 member = 0; member < MEMBER_COUNT; member++)
    {
        if (party_records[member] != 0 && party_equipment[member] != 0)
        {
            if (keeps_party_changes)
            {
                memcpy(record, party_records[member], sizeof(*record));
                memcpy(equipment, party_equipment[member], sizeof(*equipment));
            }

            operator delete(party_records[member]);
            party_records[member] = 0;
            operator delete(party_equipment[member]);
            party_equipment[member] = 0;
        }

        record++;
        equipment++;
    }

    for (s32 enemy = 0; enemy < ENEMY_COUNT; enemy++)
    {
        operator delete(enemy_records[enemy]);
        enemy_records[enemy] = 0;
    }

    release_object(field_file_reader);
    release_object(file_reader);
    release_float_track_pool(g_float_track_pool);
    release_vector_track_pool(g_vector_track_pool);
    release_slerp_quaternion_track_pool(g_slerp_quaternion_track_pool);
    release_float_curve_track_pool(g_float_curve_track_pool);
    release_vector_curve_track_pool(g_vector_curve_track_pool);
    release_float_quaternion_track_pool(g_float_quaternion_track_pool);
    release_quaternion_curve_track_pool(g_quaternion_curve_track_pool);
    release_packed_quaternion_track_pool(g_quaternion_track_pool);
    u8 outcome = status->unk07_bits.outcome;

    if (g_battle->unk2c_bits.bit6 && outcome == 2)
    {
        outcome = 1;
    }

    s32* allocations = heap_allocations;
    heap_allocations[0] = status->packet_heap_allocations[0];
    heap_allocations[1] = status->packet_heap_allocations[1];
    heap_allocations[2] = status->packet_heap_allocations[2];
    heap_allocations[3] = status->packet_heap_allocations[3];
    operator delete(g_battle);
    g_battle = 0;
    operator delete(status_allocation);
    status_allocation = 0;
    FlushCache(0);

    for (s32 pass = 0; pass < 10; pass++)
    {
        resident_drain_release_queues(g_resident_release_queues);
    }

    reset_queue(g_renderer);
    FlushCache(0);
    release_object(decompressor);
    delete g_display;
    g_display = 0;
    g_payload_heap = 0;
    g_override_packet_heap = 0;
    resident_exchange_allocation_heap(0);
    create_display();
    delete packet_heap;
    packet_heap = 0;

    for (s32 i = 0; i < 4; i++)
    {
        if (allocations[i] != 0)
        {
            free((void*)allocations[i]);
        }
    }

    s32 next_program = pass_files_to_next_program(outcome);

    for (s32 pass = 0; pass < 3; pass++)
    {
        resident_drain_release_queues(g_resident_release_queues);
    }

    delete unkc4;
    unkc4 = 0;
    operator delete(unk104);
    unk104 = 0;
    operator delete[](trial_blocks);
    trial_blocks = 0;

    if (unk1e4_bits.bit1)
    {
        ((LibProtectedValues*)resident_find_entry(resident_get_entry_table(resident_get_system()), 7))->reset();
    }

    g_link_ground = 0;
    D_1B65AC = 0;
    g_shadow_caster_ground = 0;
    g_particle_step_ground = 0;
    g_particle_grid_ground = 0;
    g_sound->positional_gain = saved_positional_gain;
    g_renderer->unk40ce = 1;
    g_renderer->unk40cc = 0;
    g_single_payload_lists = 0;
    delete g_display;
    g_display = 0;
    resident_system_switch_program(resident_get_system(), (ResidentResourceHeader*)next_program, 1);
}

/** @brief Destroy the stage holder. */
BattleStageHolder::~BattleStageHolder()
{
}

/** @brief Destroy the character manager. */
BattleCharacterManager::~BattleCharacterManager()
{
}

/**
 * @brief Set the list that runs after this one.
 * @param object Command list.
 * @param next_list Next list, or zero.
 */
void set_next_command_list(void* object, u32 next_list)
{
    WordSetterOwnertext_001DD3C0* list = (WordSetterOwnertext_001DD3C0*)object;
    list->unk70 = next_list;
}

/**
 * @brief Run the battle's frames until its phase says that it is over. While the battle is paused, the range of
 *        positional sounds shrinks.
 */
void BattleApp::run_frames()
{
    do
    {
        s32 pause_flags = g_battle->get_status()->requested_pause_flags;
        g_battle->status->pause_flags = pause_flags;
        float range = sound_range;

        if (pause_flags & 0x2B)
        {
            float lowest_range;
            float range_step;
            unk1e4_bits.has_reduced_sound_range = 1;

            if (g_battle->unk2c_bits.is_versus)
            {
                lowest_range = 1200.0f;
                range_step = 300.0f;
            }
            else
            {
                lowest_range = 220.0f;
                range_step = 100.0f;
            }

            range -= range_step * g_battle->frame_ticks;

            if (range <= lowest_range)
            {
                range = lowest_range;
            }
        }
        else
        {
            float highest_range;
            float range_step;
            unk1e4_bits.has_reduced_sound_range = 0;

            if (g_battle->unk2c_bits.is_versus)
            {
                highest_range = 6500.0f;
                range_step = 900.0f;
            }
            else
            {
                highest_range = 2000.0f;
                range_step = 400.0f;
            }

            range += range_step * g_battle->frame_ticks;

            if (!(range < highest_range))
            {
                range = highest_range;
            }
        }

        if (range != sound_range)
        {
            resident_sound_set_listener(g_sound, camera->camera, 515.0f, range);
            sound_range = range;
        }

        s32 frame = frame_count;
        display->flip(frame, g_packet_queue);
        frame_count++;
        lib_begin_frame_packet();
        g_renderer->begin_frame();
        LibCamera* scene_camera = (LibCamera*)g_display_manager->current_display;

        if (scene_camera != 0)
        {
            vu0_multiply_matrix_output_first(&screen_matrix, &scene_camera->projection_matrix, &scene_camera->view_matrix);
            ee_transpose_matrix(&screen_matrix, &screen_matrix);
        }

        g_update_list->update_nodes();
        FlushCache(0);
        resident_drain_release_queues(g_resident_release_queues);
        s32 next_frame = frame_count;
        display->wait_for_field(next_frame);
        TIMER0_COUNT = 0;
        float frame_time = resident_input_take_vblank_count(g_input_system);

        if (!(frame_time <= 4.0f))
        {
            frame_time = 4.0f;
        }

        g_battle->frame_ticks = frame_time;
        frame_time *= g_battle->status->time_scale;
        g_battle->frame_step = frame_time;
        g_frame_ticks = frame_time;
        g_frame_seconds = frame_time / 60.0f;
        g_field_runtime->rate = frame_time;
    } while (g_battle->status->phase != 10);
}

/**
 * @brief Exchange two values.
 * @param first First value.
 * @param second Second value.
 */
static inline void swap(s32& first, s32& second)
{
    s32 value = first;
    first = second;
    second = value;
}

/**
 * @brief Clear the app, create the pads, the battle state, the field runtime and the camera, and queue the object
 *        that does the rest of the setup. The first objects are created in a random order.
 */
void BattleApp::set_up()
{
    enum
    {
        STEP_PADS,
        STEP_STATE,
        STEP_CHARACTER_NAMES,
        STEP_FIELD_RUNTIME,
        STEP_TRIAL_BLOCKS = 5,
        STEP_NODE_BUFFER,
        STEP_COUNT = 8
    };

    s32 order[STEP_COUNT];
    FlushCache(0);
    resident_exchange_allocation_heap(0);
    g_hidden_actor_count = 0;
    g_payload_heap = 0;
    g_override_packet_heap = 0;
    g_physics_substeps = 0;
    g_field_allocation_heap = 0;
    memset(this, 0, sizeof(*this));
    resident_drain_release_queues(g_resident_release_queues);
    probe_largest_free_block();
    s32 program_size = (s32)D_10000 + 0x1000;
    s32 program_end = (s32)D_50CE00 + program_size;
    heap_size = 0x2000000 - (program_end + 0x1000);
    g_frame_seconds = 1.0f / 60.0f;
    g_frame_ticks = 1.0f;
    saved_positional_gain = g_sound->positional_gain;
    g_sound->positional_gain = 0.707f;
    display = g_display;
    resident_input_attach_display(g_input_system, display, 1);
    probe_block(0x6000);
    BattleStatus* status;
    s32 shuffle;
    s32* creation_order;
    creation_order = order;
    shuffle = 0;
    order[7] = 7;
    order[6] = STEP_NODE_BUFFER;
    order[5] = STEP_TRIAL_BLOCKS;
    order[4] = 4;
    order[3] = STEP_FIELD_RUNTIME;
    order[2] = STEP_CHARACTER_NAMES;
    order[1] = STEP_STATE;
    order[0] = STEP_PADS;

    for (; shuffle < 74; shuffle++)
    {
        s32 other;

        if (shuffle & 1)
        {
            other = (s32)resident_random_below(STEP_COUNT);
        }
        else
        {
            other = battle_random() & (STEP_COUNT - 1);
        }

        swap(order[2], order[other]);
    }

    s32 allocation = (s32)operator new[]((s32)resident_random_below(0x20) * 0x10 + 0x528, 0);
    status = (BattleStatus*)(allocation + (s32)resident_random_below(0x40) * 0x10);
    memset(status, 0, sizeof(*status));
    FlushCache(0);
    status_allocation = (void*)allocation;

    for (s32 step = 0; step < STEP_COUNT; step++)
    {
        switch (creation_order[step])
        {
        case STEP_PADS:
            pads = new (0) BattlePads;
            break;
        case STEP_STATE:
            g_battle = new (0) BattleState;
            break;
        case STEP_CHARACTER_NAMES:
            character_names = new (0) BattleCharacterNames;
            break;
        case STEP_FIELD_RUNTIME:
            u16 texture_width;
            u16 texture_height;

            if (resident_get_system()->progressive)
            {
                texture_width = 0x100;
                texture_height = 0x60;
            }
            else
            {
                texture_width = 0;
                texture_height = 0;
            }

            g_field_runtime = new (0) FieldRuntime(640.0f, 448.0f, texture_width, texture_height, 1.8f);
            break;
        case STEP_TRIAL_BLOCKS:
            trial_blocks = (u32*)operator new[]((((step + resident_next_random_word()) & 0xF) + 0x2000) * 4, 0);
            break;
        case STEP_NODE_BUFFER:
            g_update_list->lib_list_allocate_node_buffer(12000);
            break;
        }
    }

    FlushCache(0);
    g_battle->init(this);
    g_battle->status = status;
    g_field_runtime->character_names = character_names;
    g_field_runtime->rate = g_frame_ticks;
    g_update_list->append_node(pads, -1);

    if (g_battle->settings->vibration != 0)
    {
        pads->set_vibration_enabled(0, 1);
        pads->set_vibration_enabled(1, 1);
    }
    else
    {
        pads->set_vibration_enabled(0, 0);
        pads->set_vibration_enabled(1, 0);
    }

    if (((LibSystemSettings*)resident_find_entry(resident_get_entry_table(resident_get_system()), 1))->widescreen != 0)
    {
        status->unk08_bits.is_widescreen = 1;
    }
    else
    {
        status->unk08_bits.is_widescreen = 0;
    }

    status->end_fade_time = 50.0f;
    status->time_scale = 1.0f;
    status->phase = 0;
    status->unk07_bits.outcome = 3;
    g_display_manager->set_display_effect(0, 0, 0, 0, 2, 0xFFFFFF);
    g_renderer->manager = g_display_manager;
    g_renderer->light_list = g_light_list;
    g_light_list->manager = g_display_manager;
    probe_block(0x6000);
    camera = new (0) BattleCamera(display);
    camera->object_kind |= 4;
    g_update_list->append_node(camera, -1);
    g_display_manager->append_node(camera->camera, -1);
    g_display_manager->current_display = camera->camera;
    resident_sound_set_listener(g_sound, camera->camera, 515.0f, 2000.0f);
    sound_volume = RESIDENT_SOUND_VOLUME_SCALE_FULL;
    unk1dc = sound_volume;
    resident_sound_set_volume_scale(g_sound, sound_volume);
    probe_block(0x6000);
    BattleSystemSetup* system_setup = new (0) BattleSystemSetup(this);
    FlushCache(0);
    g_update_list->append_node(system_setup, -1);
    reset_noise_filter_count();
    clear_ball_table();
    TIMER0_MODE = 0x83;
    TIMER0_COUNT = 0;
}

/** @brief Run the whole battle: set it up, run its frames and take it apart again. */
void BattleApp::run()
{
    set_up();
    run_frames();
    end();
}

/**
 * @brief Get how many trial blocks an allocation may use; large sizes get fewer.
 * @param app Battle app, which holds the heap size.
 * @param size Block size.
 * @return Number of blocks.
 */
static inline s32 block_limit(const BattleApp* app, u32 size)
{
    if (((app->heap_size >> 9) + 0x7F & ~0x7F) < size)
    {
        return BattleApp::SMALL_TRIAL_COUNT;
    }

    return BattleApp::TRIAL_COUNT;
}

/**
 * @brief Allocate a block at the highest address: take as many blocks as fit, keep the highest and free the rest.
 *        The largest free block is held back during the search.
 * @param size Size in bytes, raised to a minimum.
 * @param alignment Alignment in bytes.
 * @param blocks Table for the trial blocks.
 * @return The block, or zero.
 */
s32 BattleApp::find_high_block(u32 size, s32 alignment, u32* blocks)
{
    u32 smallest_size = (heap_size >> 13) + 0x7F & ~0x7F;

    if (size < smallest_size)
    {
        size = smallest_size;
    }

    size += alignment * (s32)resident_random_below(4);
    s32 largest_size = heap_size;
    s32 step = largest_size >> 1;

    while (step > 0x80)
    {
        void* probe = memalign(0x100, largest_size);

        if (probe != 0)
        {
            free(probe);
            largest_size += step;
        }
        else
        {
            largest_size -= step;
            step >>= 1;
        }
    }

    largest_size -= size + 0x4000;

    if (largest_size < 0)
    {
        return 0;
    }

    s32 reserved_block = (s32)memalign(alignment, largest_size);
    FlushCache(0);

    if (reserved_block == 0)
    {
        return 0;
    }

    s32 block_count;
    s32 limit = block_limit(this, size);
    u32* next_block = blocks;

    for (block_count = 0; block_count < limit; block_count++)
    {
        *next_block = (s32)memalign(alignment, size);

        if (*next_block == 0)
        {
            break;
        }

        next_block++;
    }

    if (block_count == 0)
    {
        free((void*)reserved_block);
        return 0;
    }

    FlushCache(0);
    s32 best_index = 0;
    u32 highest_address = 0;
    u32* block = blocks;

    for (s32 i = 0; i < block_count; i++, block++)
    {
        if (highest_address < *block)
        {
            highest_address = *block;
            best_index = i;
        }
    }

    s32 chosen_block = blocks[best_index];
    blocks[best_index] = reserved_block;

    for (s32 i = 0; i < block_count; i++, blocks++)
    {
        free((void*)*blocks);
    }

    FlushCache(0);
    probe_block(0x6000);
    return chosen_block;
}

/**
 * @brief Allocate a block at the highest address that fits, with a table on the stack for a large size.
 * @param size Size in bytes.
 * @param alignment Alignment.
 * @return The block, or zero.
 */
s32 BattleApp::allocate_high_block(u32 size, s32 alignment)
{
    u32 small_table[SMALL_TRIAL_COUNT];

    if (((heap_size >> 9) + 0x7F & ~0x7F) < size)
    {
        return find_high_block(size, alignment, small_table);
    }

    return find_high_block(size, alignment, trial_blocks);
}

/**
 * @brief Allocate a block at the lowest address: take as many blocks as fit, keep the lowest and free the rest.
 * @param size Size in bytes, raised to a minimum.
 * @param alignment Alignment in bytes.
 * @param blocks Table for the trial blocks.
 * @return The block, or zero.
 */
s32 BattleApp::find_low_block(u32 size, s32 alignment, u32* blocks)
{
    s32 block_count;
    probe_block(0x6000);
    u32 smallest_size = (heap_size >> 13) + 0x7F & ~0x7F;

    if (size < smallest_size)
    {
        size = smallest_size;
    }

    size += alignment * (battle_random() & 3);
    s32 limit = block_limit(this, size);
    u32* next_block = blocks;

    for (block_count = 0; block_count < limit; block_count++)
    {
        *next_block = (s32)memalign(alignment, size);

        if (*next_block == 0)
        {
            break;
        }

        next_block++;
    }

    if (block_count == 0)
    {
        return 0;
    }

    FlushCache(0);
    s32 best_index = 0;
    u32 lowest_address = -1;
    u32* block = blocks;

    for (s32 i = 0; i < block_count; i++, block++)
    {
        if (*block < lowest_address)
        {
            lowest_address = *block;
            best_index = i;
        }
    }

    s32 chosen_block = blocks[best_index];

    for (s32 i = 0; i < block_count; i++)
    {
        if (i != best_index)
        {
            free((void*)blocks[i]);
        }
    }

    FlushCache(0);
    probe_block(0x6000);
    return chosen_block;
}

/**
 * @brief Allocate a block at the lowest address that fits, with a table on the stack for a large size.
 * @param size Size in bytes.
 * @param alignment Alignment.
 * @return The block, or zero.
 */
s32 BattleApp::allocate_low_block(u32 size, s32 alignment)
{
    u32 small_table[SMALL_TRIAL_COUNT];

    if (((heap_size >> 9) + 0x7F & ~0x7F) < size)
    {
        return find_low_block(size, alignment, small_table);
    }

    return find_low_block(size, alignment, trial_blocks);
}

/**
 * @brief Pass the files that were read during the result screen to the next program. Each is first moved to low
 *        memory; all but the first then go to high memory and into the list of loaded files.
 * @param outcome Outcome of the battle, stored with the list.
 * @return The first file, which is the program to start.
 */
s32 BattleApp::pass_files_to_next_program(u8 outcome)
{
    s32 copies[FIELD_FILE_COUNT];
    s32 count = field_file_count;
    BattleFieldFile* file = field_files;
    probe_largest_free_block();

    for (s32 i = 0; i < count; i++, file++)
    {
        copies[i] = allocate_low_block(file->size, 0x80);

        if (copies[i] != 0)
        {
            memcpy((void*)copies[i], file->data, file->size);
        }
    }

    file = field_files;

    for (s32 i = 0; i < count; i++, file++)
    {
        if (copies[i] != 0)
        {
            free(file->data);
        }
    }

    s32 i;
    FieldLoaderStorage* loader;
    void* data;
    file = field_files;
    loader = get_loader_storage();
    file++;

    for (i = 1; i < count; i++, file++)
    {
        if (copies[i] != 0)
        {
            probe_largest_free_block();
            data = (void*)allocate_high_block(file->size, 0x80);
            memcpy(data, (void*)copies[i], file->size);
        }
        else
        {
            data = file->data;
        }

        u8 kind = file->kind;
        u8 option = file->option;
        loader->commands[loader->command_count].buffer_address = (u32)data;
        loader->commands[loader->command_count].option = option;
        loader->commands[loader->command_count].kind = kind;
        loader->command_count++;
    }

    for (s32 j = 1; j < count; j++)
    {
        if (copies[j] != 0)
        {
            free((void*)copies[j]);
        }
    }

    loader->battle_result = outcome;
    return copies[0];
}
