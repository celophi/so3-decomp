class LibDisplay;

#include "overlays/3454-00/battle_occlusion_fader.h"
#include "overlays/3454-00/battle_packets.h"
#include "overlays/3454-00/battle_resident_entries.h"
#include "overlays/3454-00/battle_setup.h"
#include "overlays/3454-00/battle_tail_line_grid.h"
#include "overlays/3454-00/battle_tutorial.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3253-00/characters/actor_path.h"
#include "overlays/3253-00/characters/item_ball.h"
#include "overlays/3253-00/characters/noise_filter.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/interface/battle_interface_input.h"
#include "overlays/3454-00/battle_camera.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3253-00/interface/field_forward_read.h"
#include "overlays/3253-00/magic/item_effect_base.h"
#include "overlays/3253-00/system/battle_setup.h"
#include "overlays/3253-00/system/debug_main.h"
#include "overlays/3253-00/system/debug_memory.h"
#include "overlays/3253-00/system/inline_methods.h"
#include "main/heap.h"
#include "main/resource_queue.h"
#include "overlays/3454-00/battle_script.h"

extern const char D_3DCB80[][8];
extern const u16 D_3DCBC0[];
extern const char D_3DF3F0[];
extern const char D_3DF400[];
extern const char D_3DF408[];
extern const char D_3DF410[];
extern const char D_3DF420[];
extern const char D_3DF430[];
extern const char D_3DF438[];
extern const char D_3DF440[];
extern const char D_3DF448[];
extern const char D_3DF450[];
extern const char D_3DF458[];
extern const char D_3DF468[];
extern const char D_3DF470[];
extern const char D_3DF478[];
extern const char D_3DF480[];
extern const char D_3DF490[];
extern const char D_3DF4B0[];
extern const char D_3DF4D0[];
extern const char D_3DF500[];
extern const char D_3DF520[];
extern const char D_3DF540[];
extern const char D_3DF578[];
extern const char D_3DF5B0[];
extern const char D_3DF610[];
extern const char D_3DF640[];
extern const char D_3DF680[];
extern const char D_3DF6C0[];
extern const char D_3DF6F0[];
extern const char D_3DF700[];
extern const char D_3DF720[];
extern const char D_3DF760[];
extern const char D_3DF780[];
extern const char D_3DF7C0[];
extern const char D_3DF7F0[];
extern const char D_3DF800[];
extern const char D_3DF820[];
extern const char D_3DF850[];
extern const char D_3DF880[];
extern const char D_3DF8B0[];
extern const char D_3DF8C0[];
extern const char D_3DF8F0[];
extern const char D_3DF920[];
extern const char D_3DF950[];
extern const char D_3E08C0[];
extern u8 D_3D9D80[];
extern s32 D_1B65EC;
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

void func_00115CF0(BattleKeyListener* listener);

void func_001158F0(LibDisplay* display);

u8 func_004602B0(FieldRuntime* runtime);

void func_00432140(const char* path, s32 width, s32 height, s32 index, LibDisplay* display, s32 arg5, s32 arg6, s32 arg7, u64 address);

void func_00432AC0(LibDisplay* display, const char* path, s32 columns, s32 rows, u32 address);

void func_00433170(LibDisplay* display, s32 index, u32 address);

void func_004D91E0(FieldPacketDrawer* text, u32 color, s32 width, s32 height);

void func_004D9590(FieldPacketDrawer* text, const char* string);

void func_004D9980(FieldPacketDrawer* text, u16 x, u16 y);

void func_004EACA0(LibRenderer* renderer);

void func_004F19D0(LibCamera* camera, const FieldVec4B* offset);

struct WordSetterOwnertext_001DD3C0
{
    u8 unk00[0x70];
    u32 unk70;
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
        self->unk00 = (s32)D_157610;
        lib_object_detach_owner(self);

        if (self != 0)
        {
            self->unk00 = (s32)D_157600;

            if (self != 0)
            {
                self->unk00 = (s32)D_1575F0;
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
        func_004602B0(g_field_runtime);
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

/**
 * @brief Start without a font, with a text packet of the given size.
 * @param quadwords Packet size in quadwords.
 */
inline FieldPacketDrawer::FieldPacketDrawer(s32 quadwords)
    : shared_font(0), font_image(0), packet((FieldGsPacket*)new (38, D_3E08C0) LibPacketBuffer(quadwords))
{
    unk18 = 0;
    depth = 0xFFFF;
}

/**
 * @brief Remember a typed key if it is one of the keys the battle uses.
 * @param key Key code.
 * @return Zero when the key was taken, otherwise one.
 */
s32 BattleTypedKeys::receive_key(s32 key)
{
    for (u32 i = 0; i < 40; i++)
    {
        if (key == D_3DCBC0[i])
        {
            keys[next_key] = key;
            next_key++;
            key_count++;

            if (next_key >= 64)
            {
                next_key = 0;
            }

            return 0;
        }
    }

    return 1;
}

/**
 * @brief Find out how large a block could be allocated now, by trying.
 * @return Size in bytes.
 */
s32 BattleApp::measure_largest_free_block()
{
    s32 size = 0x2000000;
    s32 step = 0x1000000;

    do
    {
        s32 block = malloc_guess(size);

        if (block != 0)
        {
            free((void*)block);
            size += step;
        }
        else
        {
            size -= step;
            step /= 2;
        }
    } while (step > 0x40);

    return size;
}

/**
 * @brief Get how many percent of a frame a number of scanlines is.
 * @param scanlines Number of scanlines.
 * @return Percentage.
 */
static inline s32 scanline_percentage(s32 scanlines)
{
    return scanlines * 100 / 262;
}

/**
 * @brief Write the debug values on the screen: free memory, load of the processors, free tracks, disc accesses, typed
 *        keys and warnings.
 */
void BattleApp::draw_debug_values()
{
    float scale_x = g_battle->area_scale_x;
    float scale_y = g_battle->area_scale_y;
    s32 rest;
    s32 percent;
    s32 build_time = ((LibRenderer*)g_renderer)->packet_ticks;
    s32 core_time = g_frame_drawer->frame_start_line;
    float core_line;
    float count_x;
    float percent_x;
    float middle;
    float first_line;
    float build_line;
    float draw_line;
    float left;
    s32 free_size;
    s32 used_size;
    s32 fixed_free_size;
    s32 fixed_used_size;
    char line[0x80];
    bool is_fixed_heap_missing;
    bool is_particle_heap_missing;
    s32 fixed_heap_rest;

    left = 8.0f * scale_x;
    first_line = 8.0f * scale_y / 2.0f;
    func_004D9980(g_screen_text, left, first_line);

    if ((ResidentHeap*)g_field_allocation_heap != 0 && kernel != 0)
    {
        s32 particle_heap_rest = ((ResidentHeap*)g_field_allocation_heap)->get_usage(&free_size, &used_size);
        char number[0x10];
        func_004D9590(g_screen_text, D_3DF3F0);
        func_004D9590(g_screen_text, D_3DF400);
        func_004D9590(g_screen_text, resident_format_decimal(number, particle_heap_rest, 0, ' '));
        func_004D9590(g_screen_text, D_3DF408);
        is_particle_heap_missing = false;
    }
    else
    {
        is_particle_heap_missing = true;
    }

    if (packet_heap != 0 && kernel != 0)
    {
        fixed_heap_rest = packet_heap->get_usage(&fixed_free_size, &fixed_used_size);
        is_fixed_heap_missing = false;
    }
    else
    {
        is_fixed_heap_missing = true;
        fixed_heap_rest = 0;
    }

    middle = 204.0f * scale_x;
    func_004D9980(g_screen_text, middle, first_line);
    func_004D9590(g_screen_text, D_3DF410);
    func_004D9590(g_screen_text, D_3DF400);
    char fixed_number[0x10];
    func_004D9590(g_screen_text, resident_format_decimal(fixed_number, fixed_heap_rest, 0, ' '));
    func_004D9590(g_screen_text, D_3DF408);
    func_004D9980(g_screen_text, 424.0f * scale_x, first_line);
    func_004D9590(g_screen_text, D_3DF420);
    func_004D9590(g_screen_text, D_3DF400);
    s32 heap_rest = measure_largest_free_block();
    char heap_number[0x10];
    func_004D9590(g_screen_text, resident_format_decimal(heap_number, heap_rest, 0, ' '));
    func_004D9590(g_screen_text, D_3DF408);
    s32 frame_ticks = g_battle->frame_ticks;

    if (frame_ticks > 1)
    {
        if (frame_ticks == 2)
        {
            func_004D91E0(g_screen_text, 0x80106080, -1, -1);
        }
        else
        {
            func_004D91E0(g_screen_text, 0x80404080, -1, -1);
        }
    }

    core_line = 24.0f * scale_y / 2.0f;
    func_004D9980(g_screen_text, left, core_line);
    func_004D9590(g_screen_text, D_3DF430);
    count_x = 60.0f * scale_x;
    func_004D9980(g_screen_text, count_x, core_line);
    sprintf(line, D_3DF438, core_time);
    func_004D9590(g_screen_text, line);
    percent_x = 96.0f * scale_x;
    func_004D9980(g_screen_text, percent_x, core_line);
    sprintf(line, D_3DF440, scanline_percentage(core_time));
    func_004D9590(g_screen_text, line);
    build_line = 40.0f * scale_y / 2.0f;
    func_004D9980(g_screen_text, left, build_line);
    func_004D9590(g_screen_text, D_3DF448);
    func_004D9980(g_screen_text, count_x, build_line);
    sprintf(line, D_3DF438, build_time);
    func_004D9590(g_screen_text, line);
    func_004D9980(g_screen_text, percent_x, build_line);
    sprintf(line, D_3DF440, scanline_percentage(build_time));
    func_004D9590(g_screen_text, line);
    draw_line = 56.0f * scale_y / 2.0f;
    func_004D9980(g_screen_text, left, draw_line);
    func_004D9590(g_screen_text, D_3DF450);
    func_004D9980(g_screen_text, count_x, draw_line);
    sprintf(line, D_3DF438, draw_scanlines);
    func_004D9590(g_screen_text, line);
    func_004D9980(g_screen_text, percent_x, draw_line);
    sprintf(line, D_3DF440, scanline_percentage(draw_scanlines));
    func_004D9590(g_screen_text, line);
    func_004D9980(g_screen_text, middle, core_line);
    func_004D9590(g_screen_text, D_3DF458);
    func_004D9590(g_screen_text, D_3DF400);
    char frame_number[0x10];
    func_004D9590(g_screen_text, resident_format_decimal(frame_number, frame_count, 0, ' '));
    func_004D9590(g_screen_text, D_3DF408);

    for (s32 pool = 0; pool < 8; pool++)
    {
        func_004D9980(g_screen_text, scale_x * (pool % 4 * 90 + 165), scale_y * (pool / 4 * 16 + 40) / 2.0f);

        switch (pool)
        {
        case 0:
            percent = track_pool_sizes[0];

            if (percent > 0)
            {
                rest = percent - count_used_float_tracks(g_float_track_pool);
                percent = rest * 100 / percent;
            }
            else
            {
                rest = 0;
                percent = 0;
            }

            break;
        case 1:
            percent = track_pool_sizes[1];

            if (percent > 0)
            {
                rest = percent - count_used_vector_tracks(g_vector_track_pool);
                percent = rest * 100 / percent;
            }
            else
            {
                rest = 0;
                percent = 0;
            }

            break;
        case 2:
            percent = track_pool_sizes[2];

            if (percent > 0)
            {
                rest = percent - count_used_slerp_quaternion_tracks(g_slerp_quaternion_track_pool);
                percent = rest * 100 / percent;
            }
            else
            {
                rest = 0;
                percent = 0;
            }

            break;
        case 3:
            percent = track_pool_sizes[3];

            if (percent > 0)
            {
                rest = percent - count_used_float_curve_tracks(g_float_curve_track_pool);
                percent = rest * 100 / percent;
            }
            else
            {
                rest = 0;
                percent = 0;
            }

            break;
        case 4:
            percent = track_pool_sizes[4];

            if (percent > 0)
            {
                rest = percent - count_used_vector_curve_tracks(g_vector_curve_track_pool);
                percent = rest * 100 / percent;
            }
            else
            {
                rest = 0;
                percent = 0;
            }

            break;
        case 5:
            percent = track_pool_sizes[5];

            if (percent > 0)
            {
                rest = percent - count_used_float_quaternion_tracks(g_float_quaternion_track_pool);
                percent = rest * 100 / percent;
            }
            else
            {
                rest = 0;
                percent = 0;
            }

            break;
        case 6:
            percent = track_pool_sizes[6];

            if (percent > 0)
            {
                rest = percent - count_used_quaternion_curve_tracks(g_quaternion_curve_track_pool);
                percent = rest * 100 / percent;
            }
            else
            {
                rest = 0;
                percent = 0;
            }

            break;
        case 7:
            percent = track_pool_sizes[7];

            if (percent > 0)
            {
                rest = percent - count_used_packed_quaternion_tracks(g_quaternion_track_pool);
                percent = rest * 100 / percent;
            }
            else
            {
                rest = 0;
                percent = 0;
            }

            break;
        }

        if (percent <= 10)
        {
            func_004D91E0(g_screen_text, 0x80106080, 18, 16);
        }
        else
        {
            func_004D91E0(g_screen_text, 0x80808080, 18, 16);
        }

        sprintf(line, D_3DF468, D_3DCB80[pool], rest);
        func_004D9590(g_screen_text, line);
    }

    func_004D91E0(g_screen_text, 0x80808080, 16, 16);
    ResidentResourceRequest* request = (ResidentResourceRequest*)resident_find_resource_request(g_resource_queue, 0, 0, 0, -1, 0);

    if (request != 0 && request->request_kind == 4)
    {
        func_004D91E0(g_screen_text, 0x80804848, 22, 14);
        func_004D9980(g_screen_text, left, 428.0f * scale_y / 2.0f);
        func_004D9590(g_screen_text, D_3DF470);
    }

    if (g_resource_archive->read_busy)
    {
        func_004D91E0(g_screen_text, 0x80404080, 22, 14);
        func_004D9980(g_screen_text, 48.0f * scale_x, 428.0f * scale_y / 2.0f);
        func_004D9590(g_screen_text, D_3DF478);
    }

    if (typed_keys != 0 && typed_keys->key_count > 0)
    {
        func_004D91E0(g_screen_text, 0x80808080, 16, 16);

        for (s32 index = 0; index < 64; index++)
        {
            char key_line[0x80];
            func_004D9980(g_screen_text, index / 16 * 48 + 8, scale_y * (index % 16 * 15 + 96) / 2.0f);
            sprintf(key_line, D_3DF480, typed_keys->keys[index]);
            func_004D9590(g_screen_text, key_line);
        }
    }

    func_004D9980(g_screen_text, 8, 80.0f * scale_y / 2.0f);

    if ((u32)frame_count % 60 <= 44)
    {
        if (unk1e4 & 1)
        {
            func_004D91E0(g_screen_text, 0x80308080, 16, 16);
            func_004D9590(g_screen_text, D_3DF490);
        }

        if (has_reshuffled_characters)
        {
            func_004D91E0(g_screen_text, 0x80408060, 16, 16);
            func_004D9590(g_screen_text, D_3DF4B0);
        }

        if (is_file_buffer_purged)
        {
            func_004D91E0(g_screen_text, 0x80404080, 16, 16);
            char warning[0x80];
            sprintf(warning, D_3DF4D0, purged_buffer_address);
            func_004D9590(g_screen_text, warning);
        }

        if (is_fixed_heap_missing)
        {
            func_004D91E0(g_screen_text, 0x80404080, 16, 16);
            char warning[0x80];
            sprintf(warning, D_3DF500);
            func_004D9590(g_screen_text, warning);
        }

        if (is_particle_heap_missing)
        {
            func_004D91E0(g_screen_text, 0x80404080, 16, 16);
            char warning[0x80];
            sprintf(warning, D_3DF520);
            func_004D9590(g_screen_text, warning);
        }

        for (s32 slot = 0; slot < 32; slot++)
        {
            if (physique_modifiers[slot] != 0)
            {
                func_004D91E0(g_screen_text, 0x80404080, 16, 16);
                char warning[0x80];
                sprintf(warning, D_3DF540, physique_modifiers[slot], physique_character_ids[slot]);
                func_004D9590(g_screen_text, warning);
            }
        }
    }

    if (g_battle->bonus_values != 0)
    {
        char bonus_line[0x40];
        sprintf(bonus_line, D_3DF578, g_battle->bonus_values->get_large_value());
        func_004D91E0(g_screen_text, 0x80808080, 18, 18);
        func_004D9590(g_screen_text, bonus_line);
    }

    func_004D91E0(g_screen_text, 0x80808080, 16, 16);
    FlushCache(0);
}

/**
 * @brief Return the active held buttons of a pad.
 * @param pads Pads.
 * @param index Pad index.
 * @return Button bits.
 */
static inline s32 held_buttons(const BattlePads* pads, s32 index)
{
    return pads->pads[index].held & pads->pads[index].button_mask;
}

/**
 * @brief Return the battle status.
 * @param battle Battle state.
 * @return Battle status.
 */
static inline BattleStatus* get_battle_status(const BattleState* battle)
{
    return battle->status;
}

/**
 * @brief Return the active held buttons of a pad, reading the mask first.
 * @param pads Pads.
 * @param index Pad index.
 * @return Button bits.
 */
// TODO: My guess is that this and held_buttons were one function; the two calls only match with different read orders.
static inline s32 read_held_buttons(const BattlePads* pads, s32 index)
{
    s32 mask = pads->pads[index].button_mask;
    return pads->pads[index].held & mask;
}

/**
 * @brief Freeze the battle while the select button is held and save pictures of the screen: one picture, or with the
 *        first shoulder button sixteen shifted ones for a smoother picture.
 */
void BattleApp::update_screen_capture()
{
    BattleStatus* status;
    s32 is_pressed;

    if (can_take_snapshots && (status = g_battle->status)->phase <= 8)
    {
        if (is_step_button_held)
        {
            if ((status->pause_flags & 1) && freeze_phase == 0 &&
                (held_buttons(g_battle->pads, 0) & 0x8000) && !is_capturing)
            {
                is_capturing = 1;
                captured_frames = 0;
            }
            else if ((held_buttons(g_battle->pads, 1) & 0x8000) || freeze_phase > 0)
            {
                if (freeze_phase == 0)
                {
                    get_battle_status(g_battle)->requested_pause_flags |= 9;
                    shows_debug_texts = 0;
                    shows_movement_shapes = 0;
                    shows_attack_shapes = 0;
                    shows_extra_shapes = 0;
                    freeze_phase++;
                }
                else if (freeze_phase == 1)
                {
                    freeze_phase++;
                }
                else if (freeze_phase == 2)
                {
                    freeze_phase++;
                    captured_frames = 0;
                }
                else
                {
                    is_capturing = 1;
                }
            }

            if (is_capturing)
            {
                if (captured_frames != 0)
                {
                    func_00433170(display, captured_frames - 1, 0x3000000);
                }

                if (captured_frames >= 16)
                {
                    func_00432AC0(display, D_3DF5B0, 4, 4, 0x3000000);
                    is_capturing = 0;
                    captured_frames = 0;
                    FieldVec4B offset(0.0f, 0.0f, 0.0f, 1.0f);
                    func_004F19D0(camera->camera, &offset);

                    if (freeze_phase > 0)
                    {
                        get_battle_status(g_battle)->requested_pause_flags &= ~9;
                        freeze_phase = 0;
                    }
                }
            }
        }
        else if ((is_pressed = read_held_buttons(g_battle->pads, 0) & 0x8000) ||
                 (held_buttons(g_battle->pads, 1) & 0x8000) || freeze_phase > 0)
        {
            bool saves_picture = false;

            if ((status->pause_flags & 1) && freeze_phase == 0 &&
                is_pressed)
            {
                saves_picture = true;
            }
            else if ((held_buttons(g_battle->pads, 1) & 0x8000) || freeze_phase > 0)
            {
                if (freeze_phase == 0)
                {
                    get_battle_status(g_battle)->requested_pause_flags |= 9;
                    shows_debug_texts = 0;
                    shows_movement_shapes = 0;
                    shows_attack_shapes = 0;
                    shows_extra_shapes = 0;
                    freeze_phase++;
                }
                else if (freeze_phase == 1)
                {
                    freeze_phase++;
                }
                else if (freeze_phase == 2)
                {
                    freeze_phase++;
                }
                else
                {
                    get_battle_status(g_battle)->requested_pause_flags &= ~9;
                    freeze_phase = 0;
                    saves_picture = true;
                }
            }

            if (saves_picture)
            {
                func_00432140(D_3DF5B0, 640, 224, capture_buffer, display, 1, 0, 0, 0x3000000);
            }
        }

        if (held_buttons(g_battle->pads, 1) & 4)
        {
            is_step_button_held = 1;
        }
        else
        {
            is_step_button_held = 0;
        }
    }
}

/** @brief Fill the video memory behind the frame buffers with zeros, 256 KiB at a time. */
void BattleApp::clear_video_memory()
{
    const s32 block_size = 0x40000;
    GsLoadImage upload;
    resident_sync_gs_path(g_input_system, 0, 0);
    s32 pixels = allocate_low_block(block_size, 0x80);
    FlushCache(0);

    if (pixels == 0)
    {
        func_115C20(1621, D_3DF5C8, 0xC, 0, 0, 0, 0);
        func_001158F0(g_display);
    }
    else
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

        free_battle_block(pixels, 1643, D_3DF5C8);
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

/**
 * @brief Create the display again, with two 640x224 frame buffers.
 * @param line Line that asks for it.
 */
static inline void create_display(s32 line)
{
    g_display = new (line, D_3DF5C8) LibDisplay;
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

    if (debug_keys != 0)
    {
        lib_object_detach_owner(debug_keys);
        debug_keys->destroy();
        debug_keys = 0;
    }

    operator delete(unk1f8);
    unk1f8 = 0;
    D_1B65EC = 0;

    for (s32 slot = 0; slot < 32; slot++)
    {
        operator delete(unk3bc[slot]);
        unk3bc[slot] = 0;
        operator delete(unk43c[slot]);
        unk43c[slot] = 0;
        operator delete(unk33c[slot]);
        unk33c[slot] = 0;
    }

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

    if (g_battle->tutorial_resource != 0)
    {
        printf(D_3DF610);
        operator delete((void*)g_battle->tutorial_resource);
    }

    if (g_battle->unk2c_bits.is_tutorial)
    {
        LibProtectedValues* bonus_values = g_battle->get_bonus_values();
        memcpy(bonus_values->record(), saved_bonus_values, sizeof(LibProtectedRecord));
        operator delete(saved_bonus_values);
        saved_bonus_values = 0;
        get_loader_storage()->battle_setup.func_003F4DE0();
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

    if ((s32)g_texture_cache != EE_SCRATCHPAD)
    {
        operator delete(g_texture_cache);
    }

    g_texture_cache = 0;
    delete hit_marks;
    hit_marks = 0;
    delete tail_lines;
    tail_lines = 0;
    delete effect_textures;
    effect_textures = 0;
    operator delete(status->common_models);
    status->common_models = 0;
    operator delete(status->versus_image_table);
    status->versus_image_table = 0;
    operator delete(status->image_table);
    status->image_table = 0;
    operator delete(status->face_image_table);
    status->face_image_table = 0;
    operator delete(status->common_file_allocation);
    status->common_file_allocation = 0;
    delete effects;
    effects = 0;
    operator delete(unk1ec);
    unk1ec = 0;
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
    create_display(1307);
    resident_exchange_allocation_heap(previous_heap);
    g_field_allocation_heap = 0;

    if (field_heap != 0)
    {
        s32 free_size;
        s32 used_size;
        field_heap->get_usage(&free_size, &used_size);

        if (used_size > 0)
        {
            printf(D_3DF640, used_size);
            field_heap->report_used_blocks();
        }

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
        free_battle_block(status->field_heap_allocation, 1354, D_3DF5C8);
        status->field_heap_allocation = 0;
    }

    clear_video_memory();

    LibCharacterRecord* record = g_battle->party_records;
    LibCharacterEquipment* equipment = g_battle->party_equipment;

    for (s32 member = 0; member < MEMBER_COUNT; member++)
    {
        if (party_records[member] != 0 && party_equipment[member] != 0)
        {
            if (g_battle->status->tutorial_id <= -1 || g_battle->unk2c_bits.is_tutorial == 0)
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

    for (s32 pool = 0; pool < 8; pool++)
    {
        s32 used_count;

        switch (pool)
        {
        case 0:
            used_count = count_used_float_tracks(g_float_track_pool);
            break;
        case 1:
            used_count = count_used_vector_tracks(g_vector_track_pool);
            break;
        case 2:
            used_count = count_used_slerp_quaternion_tracks(g_slerp_quaternion_track_pool);
            break;
        case 3:
            used_count = count_used_float_curve_tracks(g_float_curve_track_pool);
            break;
        case 4:
            used_count = count_used_vector_curve_tracks(g_vector_curve_track_pool);
            break;
        case 5:
            used_count = count_used_float_quaternion_tracks(g_float_quaternion_track_pool);
            break;
        case 6:
            used_count = count_used_quaternion_curve_tracks(g_quaternion_curve_track_pool);
            break;
        case 7:
            used_count = count_used_packed_quaternion_tracks(g_quaternion_track_pool);
            break;
        }

        if (used_count > 0)
        {
            printf(D_3DF680, pool, used_count);
        }
    }

    release_float_track_pool(g_float_track_pool);
    release_vector_track_pool(g_vector_track_pool);
    release_slerp_quaternion_track_pool(g_slerp_quaternion_track_pool);
    release_float_curve_track_pool(g_float_curve_track_pool);
    release_vector_curve_track_pool(g_vector_curve_track_pool);
    release_float_quaternion_track_pool(g_float_quaternion_track_pool);
    release_quaternion_curve_track_pool(g_quaternion_curve_track_pool);
    release_packed_quaternion_track_pool(g_quaternion_track_pool);
    u8 outcome = status->unk07_bits.outcome;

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
    create_display(1479);

    if (packet_heap != 0)
    {
        s32 free_size;
        s32 used_size;
        packet_heap->get_usage(&free_size, &used_size);

        if (used_size > 0)
        {
            printf(D_3DF6C0, used_size);
            packet_heap->report_used_blocks();
        }
    }

    delete packet_heap;
    packet_heap = 0;

    for (s32 i = 0; i < 4; i++)
    {
        if (allocations[i] != 0)
        {
            free_battle_block(allocations[i], 1512, D_3DF5C8);
        }
    }

    s32 next_program = pass_files_to_next_program(outcome);
    delete g_screen_text;
    g_screen_text = 0;
    func_00115CF0(0);

    if (typed_keys != 0)
    {
        operator delete(typed_keys);
    }

    printf(D_3DF6F0);
    printf(D_3DF700);
    printf(D_3DF720);
    printf(D_3DF760, measure_largest_free_block());
    printf(D_3DF720);

    if (next_program == 0)
    {
        printf(D_3DF780);
    }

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
    D_1B65C4 = 0;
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

/** @brief Free the font image unless it is shared, then the packet. */
FieldPacketDrawer::~FieldPacketDrawer()
{
    if (!shared_font)
    {
        operator delete(font_image);
    }

    delete packet;
}

/** @brief Free the packet storage unless it is borrowed. */
LibPacketBuffer::~LibPacketBuffer()
{
    if (!unk14)
    {
        operator delete(unk04);
    }
}

#pragma push
#pragma inline_depth(6)
/** @brief Destroy the character manager. */
BattleCharacterManager::~BattleCharacterManager()
{
}
#pragma pop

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
            unk1e4_bits.has_reduced_sound_range = 1;
            float ticks = g_battle->frame_ticks;
            range -= 100.0f * ticks;

            if (range <= 220.0f)
            {
                range = 220.0f;
            }
        }
        else
        {
            unk1e4_bits.has_reduced_sound_range = 0;
            float ticks = g_battle->frame_ticks;
            range += 400.0f * ticks;

            if (!(range < 2000.0f))
            {
                range = 2000.0f;
            }
        }

        if (range != sound_range)
        {
            resident_sound_set_listener(g_sound, camera->camera, 515.0f, range);
            sound_range = range;
        }

        capture_buffer = resident_input_wait_vblank(g_input_system, -1);
        s32 frame = frame_count;
        display->flip(frame, g_packet_queue);
        frame_count++;
        lib_begin_frame_packet();

        if (shows_debug_texts)
        {
            draw_debug_values();
        }

        for (s32 pass = 0; pass < 550; pass++)
        {
            FlushCache(0);
        }

        if (g_battle->pads->pads[1].held & g_battle->pads->pads[1].button_mask & 2)
        {
            for (s32 pass = 0; pass < 4400; pass++)
            {
                FlushCache(0);
            }
        }

        g_renderer->begin_frame();

        if (can_take_snapshots && is_step_button_held && is_capturing)
        {
            captured_frames++;
            FieldVec4B offset(0.25f * (captured_frames & 3), 0.25f * (captured_frames / 4), 0.0f, 1.0f);
            func_004F19D0(camera->camera, &offset);
        }

        LibCamera* scene_camera = (LibCamera*)g_display_manager->current_display;

        if (scene_camera != 0)
        {
            vu0_multiply_matrix_output_first(&screen_matrix, &scene_camera->projection_matrix, &scene_camera->view_matrix);
            ee_transpose_matrix(&screen_matrix, &screen_matrix);
        }

        g_update_list->update_nodes();
        FlushCache(0);
        func_004EACA0(g_renderer);
        resident_drain_release_queues(g_resident_release_queues);
        draw_scanlines = TIMER0_COUNT;
        resident_packet_submit(g_screen_text->packet, 0);
        ((LibScreenText*)g_screen_text)->begin(16, 16);
        func_001158F0(display);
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
        update_screen_capture();
    } while (g_battle->status->phase != 10);
}

/**
 * @brief Clear the app, create the pads, the battle state, the field runtime and the camera, and queue the object
 *        that does the rest of the setup. Also create the debug menu and the debug text.
 */
void BattleApp::set_up()
{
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
    s32 program_end = (s32)D_51E080 + program_size;
    heap_size = 0x2000000 - (program_end + 0x1000);
    printf(D_3DF7C0);
    printf(D_3DF7F0);
    printf(D_3DF720);
    printf(D_3DF800, measure_largest_free_block());
    printf(D_3DF720);
    printf(D_3DF820, *(s32*)((s32)resident_find_entry(resident_get_entry_table(resident_get_system()), 5) + 0x880));
    g_frame_seconds = 1.0f / 60.0f;
    g_frame_ticks = 1.0f;
    saved_positional_gain = g_sound->positional_gain;
    g_sound->positional_gain = 0.707f;
    display = g_display;
    resident_input_attach_display(g_input_system, display, 1);
    probe_block(0x6000);
    BattleStatus* status = (BattleStatus*)operator new[]((s32)resident_random_below(0x20) * 0x10 + 0x518, 696, D_3DF5C8);
    memset(status, 0, sizeof(*status));
    FlushCache(0);
    status_allocation = status;
    pads = new (755, D_3DF5C8) BattlePads;
    g_battle = new (757, D_3DF5C8) BattleState;
    character_names = new (759, D_3DF5C8) BattleCharacterNames;
    u16 texture_width;
    u16 texture_height;

    if (resident_get_system()->progressive)
    {
        texture_width = 0x100;
        texture_height = 0x48;
    }
    else
    {
        texture_width = 0;
        texture_height = 0;
    }

    g_field_runtime = new (770, D_3DF5C8) FieldRuntime(640.0f, 448.0f, texture_width, texture_height, 1.8f);
    trial_blocks = (u32*)operator new[](TRIAL_COUNT * sizeof(u32), 774, D_3DF5C8);
    g_update_list->lib_list_allocate_node_buffer(0x3FDE);
    FlushCache(0);
    g_battle->init(this);
    g_battle->status = status;
    g_field_runtime->character_names = character_names;
    g_field_runtime->rate = g_frame_ticks;
    g_update_list->append_node(pads, -1);

    if (g_battle->settings->vibration != 0)
    {
        pads->set_vibration_enabled(0, 1);
        pads->set_vibration_enabled(1, 0);
    }
    else
    {
        pads->set_vibration_enabled(0, 0);
        pads->set_vibration_enabled(1, 0);
    }

    probe_block(0x6000);
    debug_keys = new (803, D_3DF5C8) BattleDebugKeys;
    g_update_list->append_node(debug_keys, -1);
    probe_block(0x6000);
    g_screen_text = new (809, D_3DF5C8) FieldPacketDrawer(0x2000);
    g_screen_text->depth = 0xFFFFFF;
    g_screen_text->unk18 = 1;
    FieldPacketDrawer* text = g_screen_text;
    text->shared_font = 1;
    text->font_image = D_3D9D80;
    g_screen_text->load_font();
    typed_keys = 0;
    LibBattleSetup* files = &get_loader_storage()->battle_setup;

    if ((files->buffer->unk0DC & 0x80000000) || (resident_pad_get_held(g_input_system, 0) & 0x1000))
    {
        typed_keys = new (822, D_3DF5C8) BattleTypedKeys;
        typed_keys->next_key = 0;
        typed_keys->key_count = 0;

        for (s32 i = 0; i < 64; i++)
        {
            typed_keys->keys[i] = 0;
        }

        func_00115CF0(typed_keys);
    }

    if (files->buffer->unk0DC & 0x80000000)
    {
        unk202 = 1;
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
    camera = new (879, D_3DF5C8) BattleCamera(display);
    camera->object_kind |= 4;
    g_update_list->append_node(camera, -1);
    g_display_manager->append_node(camera->camera, -1);
    g_display_manager->current_display = camera->camera;
    resident_sound_set_listener(g_sound, camera->camera, 650.0f, 1450.0f);
    probe_block(0x6000);
    BattleSystemSetup* system_setup = new (892, D_3DF5C8) BattleSystemSetup(this);
    FlushCache(0);
    g_update_list->append_node(system_setup, -1);
    g_program_running = 1;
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
    printf(D_3DF850, size, chosen_block, chosen_block + size + 0x10);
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

    s32 limit = ((heap_size >> 9) + 0x7F & ~0x7F) < size ? SMALL_TRIAL_COUNT : TRIAL_COUNT;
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
    printf(D_3DF880, size, chosen_block, chosen_block + size + 0x10);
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

    if (memcmp(field_files[0].data, D_3DF8B0, 3) != 0)
    {
        func_115C20(183, D_3DF5C8, 0x186D6, 0, 0, 0, 0);
        func_001158F0(g_display);
    }

    for (s32 i = 0; i < field_file_count; i++, file++)
    {
        if (i == 0)
        {
            printf(D_3DF8C0, file->data, (u32)file->data + file->size);
        }
        else
        {
            printf(D_3DF8F0, file->data, (u32)file->data + file->size);
        }
    }

    file = field_files;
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
            free_battle_block((s32)file->data, 217, D_3DF5C8);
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
        printf(D_3DF920, data, (u32)data + file->size);
    }

    for (s32 j = 1; j < count; j++)
    {
        if (copies[j] != 0)
        {
            free_battle_block(copies[j], 244, D_3DF5C8);
        }
    }

    void* program = (void*)copies[0];
    printf(D_3DF950, program, (u32)program + field_files[0].size);

    if (memcmp(program, D_3DF8B0, 3) != 0)
    {
        func_115C20(259, D_3DF5C8, 0x186D6, 0, 0, 0, 0);
        func_001158F0(g_display);
    }

    loader->battle_result = outcome;
    return (s32)program;
}
