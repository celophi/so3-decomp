#include "overlays/3253-00/system/battle_app.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3253-00/characters/item_ball.h"
#include "overlays/3253-00/characters/noise_filter.h"
#include "overlays/3253-00/interface/battle_interface_input.h"
#include "overlays/3253-00/interface/camera_modes.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/interface/field_forward_read.h"
#include "overlays/3253-00/magic/item_effect_base.h"
#include "overlays/3253-00/system/battle_setup.h"
#include "overlays/3253-00/system/debug_main.h"
#include "overlays/3253-00/system/debug_memory.h"
#include "overlays/3253-00/system/inline_methods.h"
#include "overlays/3253-00/system/system_init.h"
#include "main/heap.h"
#include "main/resource_queue.h"

struct Battle1DDA10Object;
struct Battle1DDB40Object11;
class Battle1DDB40Object13;
class Battle1DDB40Object15;
class Battle1DDB40Object16;
class Battle1DDB40Object17;
class Battle1DDB40Object18;
class Battle1DDB40Object19;
class Battle1DDB40Object2;
class Battle1DDB40Object20;
class Battle1DDB40Object21;
class Battle1DDB40Object24;
class Battle1DDB40Object25;
class Battle1DDB40Object27;
class Battle1DDB40Object29;
struct Battle1DDB40Object32;
struct Battle1DDB40Object33;
class Battle1DDB40Object6;
class Battle1DDB40Object7;
class Battle1DDB40Object8;
struct Battle1DEA00Object14;
class Battle1DEA00Object5;
struct Battle1DF0A0Object;
struct Battle1DF2F0Object;
struct Battle1DF340Object;
struct Battle1DF530Object;
struct Battle1DF580Object6;
struct Battle1E0E20Object3;
struct Battle220A60Object2;
struct Battle24F580Object2;
struct Battle251450Object3;
struct Battle3779B0Object;

extern u8 D_15BC50[];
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
extern s8 D_1B6430;
extern s8 D_1B6568;
extern s32 D_1B65AC;
extern s32 D_1B65EC;
extern s32 D_1B6650;
extern void* D_1B6668;
extern Battle1DDA10Object* D_1B667C;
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

s32 func_00100E10(u32 size, s32 line, const char* file);

void func_00114A40(ResidentHeap* heap);

void func_00115CF0(BattleKeyListener* listener);

void func_001158F0(LibDisplay* display);

void func_00101390(s32 value0, s32 value1, s32 value2);

s32 func_00103AF0(s32 value0, s32 value1, s32 value2, s32 value3, s32 value4, u8 value5);

s32 func_0010D570(s32 value0);

void func_0010F5E0(s32 value0, s32 value1, float value2, float value3);

void func_00111270(s32 value0, s32 value1);

void func_00120D20(s32 value0, s32 value1, s32 value2);

s32 func_00120E60(s32 value0);

void func_00121DB0(s32 value0);

void func_00125FD0(void* object0, s32 value1);

void func_003F4DE0(void* object0);

u8 func_004602B0(FieldRuntime* runtime);

s32 func_004614D0(s32 value0, u16 value1, u16 value2, float value3, float value4, float value5);

void func_004D7F50(void* object0);

void func_004D7FA0(void* object0, s32 value1);

void func_004D90B0(void* object0, s16 value1);

void func_004DAC90();

void func_004F4840(void* object0);

void func_004F4890(void* object0, s32 value1);

void func_004F50C0(void* object0, s32 value1, void* object2);

void func_004F70F0(void* object0, s16 value1, s16 value2, s16 value3, s16 value4, s16 value5);

void func_004F7C20(void* object0, s16 value1, s16 value2, s16 value3);

void func_004F8210(void* object0, s32 value1);

void func_004F8430(s32 value0, s32 value1, s32 value2, float value3, float value4);

s32 func_00219900(BootTrackPool<BootPooledFloatTrack>* pool);

s32 func_00219FB0(BootTrackPool<BootPooledVectorTrack>* pool);

s32 func_0021A670(BootTrackPool<BootPooledSlerpQuaternionTrack>* pool);

s32 func_0021ACA0(BootTrackPool<BootPooledFloatCurveTrack>* pool);

s32 func_0021B2E0(BootTrackPool<BootPooledVectorCurveTrack>* pool);

s32 func_0021B920(BootTrackPool<BootPooledFloatQuaternionTrack>* pool);

s32 func_0021BEA0(BootTrackPool<BootPooledQuaternionCurveTrack>* pool);

s32 func_0021C440(BootTrackPool<BootPooledQuaternionTrack>* pool);

void func_00432140(const char* path, s32 width, s32 height, s32 index, LibDisplay* display, s32 arg5, s32 arg6, s32 arg7, u64 address);

void func_00432AC0(LibDisplay* display, const char* path, s32 columns, s32 rows, u32 address);

void func_00433170(LibDisplay* display, s32 index, u32 address);

void func_004D91E0(FieldPacketDrawer* text, u32 color, s32 width, s32 height);

void func_004D9360(FieldPacketDrawer* text, s32 width, s32 height);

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
 * @param pads Battle pads; unused.
 * @param port Pad port.
 * @param is_enabled Whether it may vibrate.
 */
void set_pad_vibration_enabled(s32 pads, s32 port, s32 is_enabled)
{
    resident_pad_set_vibration_enabled(g_input_system, port, is_enabled);
}

/**
 * @brief Fade one motor of a pad from one strength to another.
 * @param self Battle pads.
 * @param index Pad.
 * @param motor_index Motor.
 * @param start_level Strength at the start, limited to 0 to 255.
 * @param end_level Strength at the end, limited to 0 to 255.
 * @param duration Duration.
 * @return The pad's new vibration number.
 */
u32 start_pad_motor_fade(BattlePads* self, s32 index, s32 motor_index, s32 start_level, s32 end_level, s32 duration)
{
    BattlePad* pad = &self->pads[index];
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

struct Battle1DD800Object
{
    s32 unk00;
};

/**
 * @brief Stop the vibration of both pads, then destroy the battle pads.
 * @param self Battle pads, or null.
 * @param should_free Free the storage when positive.
 * @return The object.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* destroy_battle_pads(Battle1DD800Object* self, s16 should_free)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15BC50;

        for (s32 port = 0; port < 2; port++)
        {
            resident_pad_set_vibration(g_input_system, port, 0, 0);
        }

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
        }

        if (should_free > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle1DD8D0Object
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    u8 unk0c[0x2];
    s8 unk0e;
    s8 unk0f;
    s32 unk10;
    u8 unk14[16];
    s32 unk24;
    u8 unk28[0x40];
    s32 unk68;
};

/**
 * @brief Construct the battle pads with no buttons held; every button passes the masks.
 * @param self Storage.
 * @return The object.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* construct_battle_pads(Battle1DD8D0Object* self)
{
    self->unk00 = (s32)D_1575F0;
    self->unk00 = (s32)D_157600;
    self->unk04 = 0;
    self->unk08 = 0;
    self->unk00 = (s32)D_157610;
    self->unk0e = 0;
    self->unk0f = 0;
    self->unk10 = 0;
    self->unk00 = (s32)D_15BC50;
    memset(self->unk14, 0, 0x88);
    self->unk24 = -1;
    self->unk68 = -1;
    return self;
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
 * @param app Battle app; unused.
 * @return Size in bytes.
 */
s32 measure_largest_free_block(void* app)
{
    s32 size = 0x2000000;
    s32 step = 0x1000000;

    do
    {
        s32 block = malloc_guess(size);

        if (block != 0)
        {
            func_00137038(block);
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
 * @param app Battle app.
 */
void draw_debug_values(BattleData_18* app)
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

    if ((ResidentHeap*)g_field_allocation_heap != 0 && app->kernel != 0)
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

    if (app->packet_heap != 0 && app->kernel != 0)
    {
        fixed_heap_rest = ((ResidentHeap*)app->packet_heap)->get_usage(&fixed_free_size, &fixed_used_size);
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
    s32 heap_rest = measure_largest_free_block(app);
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
    sprintf(line, D_3DF438, app->draw_scanlines);
    func_004D9590(g_screen_text, line);
    func_004D9980(g_screen_text, percent_x, draw_line);
    sprintf(line, D_3DF440, scanline_percentage(app->draw_scanlines));
    func_004D9590(g_screen_text, line);
    func_004D9980(g_screen_text, middle, core_line);
    func_004D9590(g_screen_text, D_3DF458);
    func_004D9590(g_screen_text, D_3DF400);
    char frame_number[0x10];
    func_004D9590(g_screen_text, resident_format_decimal(frame_number, app->frame_count, 0, ' '));
    func_004D9590(g_screen_text, D_3DF408);

    for (s32 pool = 0; pool < 8; pool++)
    {
        func_004D9980(g_screen_text, scale_x * (pool % 4 * 90 + 165), scale_y * (pool / 4 * 16 + 40) / 2.0f);

        switch (pool)
        {
        case 0:
            percent = app->track_pool_sizes[0];

            if (percent > 0)
            {
                rest = percent - func_00219900(g_float_track_pool);
                percent = rest * 100 / percent;
            }
            else
            {
                rest = 0;
                percent = 0;
            }

            break;
        case 1:
            percent = app->track_pool_sizes[1];

            if (percent > 0)
            {
                rest = percent - func_00219FB0(g_vector_track_pool);
                percent = rest * 100 / percent;
            }
            else
            {
                rest = 0;
                percent = 0;
            }

            break;
        case 2:
            percent = app->track_pool_sizes[2];

            if (percent > 0)
            {
                rest = percent - func_0021A670(g_slerp_quaternion_track_pool);
                percent = rest * 100 / percent;
            }
            else
            {
                rest = 0;
                percent = 0;
            }

            break;
        case 3:
            percent = app->track_pool_sizes[3];

            if (percent > 0)
            {
                rest = percent - func_0021ACA0(g_float_curve_track_pool);
                percent = rest * 100 / percent;
            }
            else
            {
                rest = 0;
                percent = 0;
            }

            break;
        case 4:
            percent = app->track_pool_sizes[4];

            if (percent > 0)
            {
                rest = percent - func_0021B2E0(g_vector_curve_track_pool);
                percent = rest * 100 / percent;
            }
            else
            {
                rest = 0;
                percent = 0;
            }

            break;
        case 5:
            percent = app->track_pool_sizes[5];

            if (percent > 0)
            {
                rest = percent - func_0021B920(g_float_quaternion_track_pool);
                percent = rest * 100 / percent;
            }
            else
            {
                rest = 0;
                percent = 0;
            }

            break;
        case 6:
            percent = app->track_pool_sizes[6];

            if (percent > 0)
            {
                rest = percent - func_0021BEA0(g_quaternion_curve_track_pool);
                percent = rest * 100 / percent;
            }
            else
            {
                rest = 0;
                percent = 0;
            }

            break;
        case 7:
            percent = app->track_pool_sizes[7];

            if (percent > 0)
            {
                rest = percent - func_0021C440(g_quaternion_track_pool);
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
    ResidentResourceRequest* request = (ResidentResourceRequest*)func_00103AF0(D_1B6614, 0, 0, 0, -1, 0);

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

    if (app->typed_keys != 0 && app->typed_keys->key_count > 0)
    {
        func_004D91E0(g_screen_text, 0x80808080, 16, 16);

        for (s32 index = 0; index < 64; index++)
        {
            char key_line[0x80];
            func_004D9980(g_screen_text, index / 16 * 48 + 8, scale_y * (index % 16 * 15 + 96) / 2.0f);
            sprintf(key_line, D_3DF480, app->typed_keys->keys[index]);
            func_004D9590(g_screen_text, key_line);
        }
    }

    func_004D9980(g_screen_text, 8, 80.0f * scale_y / 2.0f);

    if ((u32)app->frame_count % 60 <= 44)
    {
        if (app->unk1e4 & 1)
        {
            func_004D91E0(g_screen_text, 0x80308080, 16, 16);
            func_004D9590(g_screen_text, D_3DF490);
        }

        if (app->has_reshuffled_characters)
        {
            func_004D91E0(g_screen_text, 0x80408060, 16, 16);
            func_004D9590(g_screen_text, D_3DF4B0);
        }

        if (app->is_file_buffer_purged)
        {
            func_004D91E0(g_screen_text, 0x80404080, 16, 16);
            char warning[0x80];
            sprintf(warning, D_3DF4D0, app->purged_buffer_address);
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
            if (app->physique_modifiers[slot] != 0)
            {
                func_004D91E0(g_screen_text, 0x80404080, 16, 16);
                char warning[0x80];
                sprintf(warning, D_3DF540, app->physique_modifiers[slot], app->physique_character_ids[slot]);
                func_004D9590(g_screen_text, warning);
            }
        }
    }

    if (g_battle->bonus_values != 0)
    {
        char bonus_line[0x40];
        sprintf(bonus_line, D_3DF578, func_00410A60(g_battle->bonus_values));
        func_004D91E0(g_screen_text, 0x80808080, 18, 18);
        func_004D9590(g_screen_text, bonus_line);
    }

    func_004D91E0(g_screen_text, 0x80808080, 16, 16);
    func_0013DAA0(0);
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
 * @param app Battle app.
 */
void update_screen_capture(BattleData_18* app)
{
    BattleStatus* status;
    s32 is_pressed;

    if (app->unk203 && (status = g_battle->status)->phase <= 8)
    {
        if (app->is_step_button_held)
        {
            if ((status->pause_flags & 1) && app->freeze_phase == 0 &&
                (held_buttons(g_battle->pads, 0) & 0x8000) && !app->is_capturing)
            {
                app->is_capturing = 1;
                app->captured_frames = 0;
            }
            else if ((held_buttons(g_battle->pads, 1) & 0x8000) || app->freeze_phase > 0)
            {
                if (app->freeze_phase == 0)
                {
                    get_battle_status(g_battle)->requested_pause_flags |= 9;
                    app->shows_debug_texts = 0;
                    app->unk1f1 = 0;
                    app->unk1f2 = 0;
                    app->unk1f3 = 0;
                    app->freeze_phase++;
                }
                else if (app->freeze_phase == 1)
                {
                    app->freeze_phase++;
                }
                else if (app->freeze_phase == 2)
                {
                    app->freeze_phase++;
                    app->captured_frames = 0;
                }
                else
                {
                    app->is_capturing = 1;
                }
            }

            if (app->is_capturing)
            {
                if (app->captured_frames != 0)
                {
                    func_00433170((LibDisplay*)app->display, app->captured_frames - 1, 0x3000000);
                }

                if (app->captured_frames >= 16)
                {
                    func_00432AC0((LibDisplay*)app->display, D_3DF5B0, 4, 4, 0x3000000);
                    app->is_capturing = 0;
                    app->captured_frames = 0;
                    FieldVec4B offset(0.0f, 0.0f, 0.0f, 1.0f);
                    func_004F19D0((LibCamera*)app->camera->camera, &offset);

                    if (app->freeze_phase > 0)
                    {
                        get_battle_status(g_battle)->requested_pause_flags &= ~9;
                        app->freeze_phase = 0;
                    }
                }
            }
        }
        else if ((is_pressed = read_held_buttons(g_battle->pads, 0) & 0x8000) ||
                 (held_buttons(g_battle->pads, 1) & 0x8000) || app->freeze_phase > 0)
        {
            bool saves_picture = false;

            if ((status->pause_flags & 1) && app->freeze_phase == 0 &&
                is_pressed)
            {
                saves_picture = true;
            }
            else if ((held_buttons(g_battle->pads, 1) & 0x8000) || app->freeze_phase > 0)
            {
                if (app->freeze_phase == 0)
                {
                    get_battle_status(g_battle)->requested_pause_flags |= 9;
                    app->shows_debug_texts = 0;
                    app->unk1f1 = 0;
                    app->unk1f2 = 0;
                    app->unk1f3 = 0;
                    app->freeze_phase++;
                }
                else if (app->freeze_phase == 1)
                {
                    app->freeze_phase++;
                }
                else if (app->freeze_phase == 2)
                {
                    app->freeze_phase++;
                }
                else
                {
                    get_battle_status(g_battle)->requested_pause_flags &= ~9;
                    app->freeze_phase = 0;
                    saves_picture = true;
                }
            }

            if (saves_picture)
            {
                func_00432140(D_3DF5B0, 640, 224, app->capture_buffer, (LibDisplay*)app->display, 1, 0, 0, 0x3000000);
            }
        }

        if (held_buttons(g_battle->pads, 1) & 4)
        {
            app->is_step_button_held = 1;
        }
        else
        {
            app->is_step_button_held = 0;
        }
    }
}

struct Battle1DDA10Object
{
    u8 unk0[0x12E0];
    u16 unk12e0;
    u8 unk12e2[0x298A];
    s16 unk3c6c;
    s16 unk3c6e;
    u8 unk3c70[0x8];
    u32 unk3c78;
};

struct Battle1DDA10Object2
{
    u8 unk00[0x60];
};

/**
 * @brief Fill the video memory behind the frame buffers with zeros, 256 KiB at a time.
 * @param self Battle app that allocates the zeros.
 * TODO: My guess is that this only covers the display's own buffers, from the count it reads there.
 */
void clear_video_memory(void* self)
{
    Battle1DDA10Object2 load_image;
    func_00120D20(D_1B661C, 0, 0);
    s32 pixels = allocate_low_block((Battle1DF530Object*)self, 0x40000, 0x80);
    func_0013DAA0(0);

    if (pixels == 0)
    {
        func_115C20(1621, D_3DF5C8, 0xC, 0, 0, 0, 0);
        func_001158F0(g_display);
    }
    else
    {
        if (D_1B667C != 0)
        {
            memset((void*)pixels, 0, 0x40000);
            s32 page_count = (D_1B667C->unk3c78 >> 5) + 1;

            for (s32 page = 0; page < page_count; page++)
            {
                s32 address = (page * 0x10000) >> 6;

                if (page * 0x10000 < 0)
                {
                    s32 rounded_address = page * 0x10000;
                    rounded_address += 0x3F;
                    address = rounded_address >> 6;
                }

                func_00125CA8(&load_image, (s16)address, 4, 1, 0, 0, 0x100, 0x100);
                func_0013DAA0(0);
                func_00125FD0(&load_image, pixels);
                func_00120D20(D_1B661C, 0, 0);
            }
        }

        free_battle_block(pixels, 1643, D_3DF5C8);
    }
}

struct Battle1DDB40Object
{
    u8 unk00[0x34C];
    float unk34c;
};

struct Battle1DDB40Object30Bits1e4
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 6;
};

struct Battle1DDB40Object30
{
    u8 unk00[0x14];
    s32 unk14;
    u8 unk18[0x4];
    s32 unk1c[3];
    s32 unk28[3];
    s32 unk34[10];
    void* unk5c;
    Battle1DDB40Object27* unk60;
    Battle1DDB40Object25* unk64;
    u8 unk68[0x4];
    Battle1DDB40Object21* unk6c;
    Battle1DDB40Object20* unk70;
    Battle1DDB40Object19* unk74;
    Battle1DDB40Object15* unk78;
    Battle1DDB40Object2* unk7c;
    u8 unk80[0x2C];
    ResidentHeap* particle_heap;
    BattleEffectManager* unkb4;
    Battle1DDB40Object13* unkb8;
    u8 unkbc[0x4];
    Battle1DDB40Object17* unkc0;
    Battle1DDB40Object29* unkc4;
    Battle1DDB40Object11* unkc8[3];
    void* unkd4;
    Battle1DDB40Object6* unkd8;
    void* unkdc;
    ResidentHeap* packet_heap;
    Battle1DDB40Object18* unke4;
    Battle1DDB40Object16* unke8;
    u8 unkec[0x8];
    Battle1DDB40Object8* unkf8;
    Battle1DDB40Object24* unkfc;
    u8 unkf8_new[0x4];
    void* unk104;
    Battle1DDB40Object7* unk108;
    void* unk10c;
    u8 unk108_new[0x4];
    s32 unk114;
    u8 unk118[0xC4];
    float unk1d4;
    u8 unk1d8[0x4];
    union
    {
        u8 unk1e4;
        Battle1DDB40Object30Bits1e4 unk1e4_bits;
    };
    BattleDebugMain* unk1e0;
    u8 unk1e4_new[0x8];
    void* unk1ec;
    u8 unk1f0[0x8];
    void* unk1f8;
    u8 unk1fc[0x140];
    void* unk33c[32];
    void* unk3bc[32];
    void* unk43c[32];
    u8 unk4bc[0x18];
    BattleTypedKeys* typed_keys;
};

class Battle1DDB40Object2
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

struct Battle1DDB40Object3Bits2c
{
    u8 bit0 : 2;
    u8 bit2 : 1;
    u8 bit3 : 3;
    u8 bit6 : 1;
    u8 bit7 : 1;
};

struct Battle1DDB40Object3
{
    u8 unk00[0x8];
    Battle1DDB40Object32* unk08;
    Battle1DDB40Object33* unk0c;
    BattleData_10* unk10;
    u8 unk14[0x18];
    union
    {
        u8 unk2c;
        Battle1DDB40Object3Bits2c unk2c_bits;
    };
};

class Battle1DDB40Object20
{
public:
    u8 unk00[0x10];

    virtual void func_slot08(s32 value0);

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();

    virtual void func_slot24();

    virtual void func_slot28();

    virtual void func_slot2C();

    virtual void func_slot30(s32 value0);
};

class Battle1DDB40Object6
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

class Battle1DDB40Object7
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

class Battle1DDB40Object8
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

struct Battle1DDB40Object11Base
{
    u8 unk00[0x20];
};

struct Battle1DDB40Object11Base20
{
    u8 unk20[1];
};

struct Battle1DDB40Object11 : public Battle1DDB40Object11Base, public Battle1DDB40Object11Base20
{
};

class Battle1DDB40Object12
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

class Battle1DDB40Object13
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

struct Battle1DDB40Object14
{
    u8 unk00[0x90];
    s32 unk90;
};

class Battle1DDB40Object15
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    u8 unk04[0x3C];
    void* unk40;
};

class Battle1DDB40Object16
{
public:
    u8 unk00[0xC];

    virtual void func_slot08(s32 value0);
};

class Battle1DDB40Object17
{
public:
    u8 unk00[0xC];

    virtual void func_slot08(s32 value0);
};

class Battle1DDB40Object18
{
public:
    u8 unk00[0x10];

    virtual void func_slot08(s32 value0);
};

class Battle1DDB40Object19
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

class Battle1DDB40Object21
{
public:
    u8 unk00[0x10];

    virtual void func_slot08(s32 value0);
};

struct Battle1DDB40Object22
{
    u8 unk00[0x3C7C];
    s32 unk3c7c;
};

struct Battle1DDB40Object23
{
    u8 unk00[0x8B8];
    s32 unk8b8;
};

struct Battle1DDB40Object36
{
    u8 unk00[0xC4];
};

struct Battle1DDB40Object32
{
    Battle1DDB40Object36 unk00[1];
};

struct Battle1DDB40Object37
{
    u8 unk00[0x114];
};

struct Battle1DDB40Object33
{
    Battle1DDB40Object37 unk00[1];
};

class Battle1DDB40Object24
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

class Battle1DDB40Object25
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

struct Battle1DDB40Object26
{
    s32 unk00[1];
};

struct Battle1DDB40Object31
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
};

class Battle1DDB40Object27
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

class Battle1DDB40Object29
{
public:
    u8 unk00[0x54];

    virtual void func_slot08(s32 value0);
};

s32 func_00100E70(u32 size, s32 line, const char* file);

void func_004F6F40(void* object0, u8 value1, u8 value2, u8 value3, u8 value4);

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
 * @brief Take the battle apart: delete every manager, copy the party's records back, free the memory and start the
 *        next program. A tutorial or versus battle keeps the party as it was before.
 * @param self Battle app.
 */
void end_battle(Battle1DDB40Object30* self)
{
    Battle1DDB40Object31 heap_allocations;
    BattleDebugMain* debug_main = self->unk1e0;

    if (debug_main != 0)
    {
        func_004D7EB0(debug_main);
        self->unk1e0->destroy();
        self->unk1e0 = 0;
    }

    func_00100D60(self->unk1f8);
    self->unk1f8 = 0;
    D_1B65EC = 0;

    for (s32 slot = 0; slot < 32; slot++)
    {
        func_00100D60(self->unk3bc[slot]);
        self->unk3bc[slot] = 0;
        func_00100D60(self->unk43c[slot]);
        self->unk43c[slot] = 0;
        func_00100D60(self->unk33c[slot]);
        self->unk33c[slot] = 0;
    }

    func_00111270((s32)(*(Battle1DDB40Object**)&D_1B6624), 0);
    Battle1DDB40Object2* occlusion_fader = self->unk7c;

    if (occlusion_fader != 0)
    {
        func_004D7EB0(occlusion_fader);
        self->unk7c->func_slot10();
        self->unk7c = 0;
    }

    BattleStatus* status = g_battle->status;
    ((LibRenderer*)g_renderer)->set_next_list(0);
    self->unk70->func_slot30(0);
    func_004D7F50(g_update_list);
    Battle1DDB40Object6* disc_error = self->unkd8;

    if (disc_error != 0)
    {
        func_004D7EB0(disc_error);
        self->unkd8->func_slot10();
        self->unkd8 = 0;
    }

    Battle1DDB40Object7* tutorial = self->unk108;

    if (tutorial != 0)
    {
        func_004D7EB0(tutorial);
        self->unk108->func_slot10();
        self->unk108 = 0;
    }

    Battle1DDB40Object8* pads = self->unkf8;

    if (pads != 0)
    {
        func_004D7EB0(pads);
        self->unkf8->func_slot10();
        self->unkf8 = 0;
    }

    void* item_effects = (void*)self->unk114;

    if (item_effects != 0)
    {
        release_item_effect_data((Battle3779B0Object*)item_effects);
        func_00100D60(item_effects);
    }

    self->unk114 = 0;

    for (s32 pass = 0; pass < 2; pass++)
    {
        func_00121DB0(D_1B6620);
    }

    if (g_battle->tutorial_resource != 0)
    {
        printf(D_3DF610);
        func_00100D60((void*)g_battle->tutorial_resource);
    }

    if (((Battle1DDB40Object3*)g_battle)->unk2c_bits.bit2 != 0)
    {
        BattleData_10* saved_values = ((Battle1DDB40Object3*)g_battle)->unk10;
        memcpy((void*)(saved_values->unk00 + (saved_values->unk04 ^ 0x67E3)), self->unk10c, 0x18);
        func_00100D60(self->unk10c);
        self->unk10c = 0;
        func_003F4DE0((void*)(func_00101720(func_00101570(func_0010E3B0()), 6) + 4));
    }

    for (s32 layer = 0; layer < 3; layer++)
    {
        g_field_runtime->remove_display_object((LibTransformOwner*)(Battle1DDB40Object11Base20*)self->unkc8[layer]);
        Battle1DDB40Object11* layer_container = self->unkc8[layer];

        if (layer_container != 0)
        {
            ((Battle1DDB40Object12*)layer_container->unk20)->func_slot10();
            self->unkc8[layer] = 0;
        }
    }

    func_00100D60(self->unkd4);
    self->unkd4 = 0;

    delete g_field_runtime;

    g_field_runtime = (FieldRuntime*)0;
    Battle1DDB40Object13* sequencers = self->unkb8;

    if (sequencers != 0)
    {
        func_004D7EB0(sequencers);
        self->unkb8->func_slot10();
        self->unkb8 = 0;
    }

    resident_input_attach_display((ResidentInputSystem*)D_1B661C, (void*)self->unk14, 0);
    func_004DD4E0((*(Battle1DDB40Object14**)&D_1B6654), 0, 0, 0, 0, 2, 0xFFFFFF);
    ((LibRenderer*)g_renderer)->blur_pass->enabled = 0;
    ((LibRenderer*)g_renderer)->glow_pass->enabled = 0;
    func_004D7EB0(self->unk78->unk40);
    Battle1DDB40Object15* camera = self->unk78;

    if (camera != 0)
    {
        func_004D7EB0(camera);
        self->unk78->func_slot10();
        self->unk78 = 0;
    }

    (*(Battle1DDB40Object14**)&D_1B6654)->unk90 = 0;

    if ((s32)D_1B6668 != 0x70000000)
    {
        func_00100D60(D_1B6668);
    }

    D_1B6668 = 0;
    Battle1DDB40Object16* hit_marks = self->unke8;

    if (hit_marks != 0)
    {
        hit_marks->func_slot08(1);
    }

    self->unke8 = 0;
    Battle1DDB40Object17* tail_lines = self->unkc0;

    if (tail_lines != 0)
    {
        tail_lines->func_slot08(1);
    }

    self->unkc0 = 0;
    Battle1DDB40Object18* clut_changer = self->unke4;

    if (clut_changer != 0)
    {
        clut_changer->func_slot08(1);
    }

    self->unke4 = 0;
    func_00100D60(status->common_models);
    status->common_models = 0;
    func_00100D60(status->versus_image_table);
    status->versus_image_table = 0;
    func_00100D60(status->image_table);
    status->image_table = 0;
    func_00100D60(status->face_image_table);
    status->face_image_table = 0;
    func_00100D60(status->common_file_allocation);
    status->common_file_allocation = 0;
    destroy_effect_manager(self->unkb4, 1);
    self->unkb4 = 0;

    func_00100D60(self->unk1ec);
    self->unk1ec = 0;
    Battle1DDB40Object19* actor_limiter = self->unk74;

    if (actor_limiter != 0)
    {
        func_004D7EB0(actor_limiter);
        self->unk74->func_slot10();
        self->unk74 = 0;
    }

    Battle1DDB40Object20* characters = self->unk70;

    if (characters != 0)
    {
        characters->func_slot08(1);
    }

    self->unk70 = 0;
    Battle1DDB40Object21* stage_holder = self->unk6c;

    if (stage_holder != 0)
    {
        stage_holder->func_slot08(1);
    }

    self->unk6c = 0;
    hand_over_field_files((Battle251450Object3*)self->unkfc);

    for (s32 pass2 = 0; pass2 < 2; pass2++)
    {
        func_00121DB0(D_1B6620);
    }

    delete g_display;
    g_display = 0;
    s32 previous_heap = func_00100CA0(0);
    g_display = new (1307, D_3DF5C8) LibDisplay;
    func_0013DAA0(0);

    if (g_display != 0)
    {
        func_004F8210(g_display, 2);
        ((Battle1DDB40Object22*)g_display)->unk3c7c = 0;
        func_004F8430((s32)g_display, 1, -1, 1.0f, 1.0f);
        func_004F70F0(g_display, 0, 640, 0xE0, 2, 0x31);
        func_004F7C20(g_display, 0, 640, 0xE0);
        func_004F6F40(g_display, 0, 0, 0, 0x7F);
        func_004F4740(g_display, 0, 0);
        func_004F4840(g_display);
    }

    func_00100CA0(previous_heap);
    D_1B66B0 = 0;
    ResidentHeap* particle_heap = self->particle_heap;

    if (particle_heap != 0)
    {
        s32 particle_free_size;
        s32 particle_used_size;
        particle_heap->get_usage(&particle_free_size, &particle_used_size);

        if (particle_used_size > 0)
        {
            printf(D_3DF640, particle_used_size);
            self->particle_heap->report_used_blocks();
        }

        func_00114A40(self->particle_heap);
    }

    Battle1DDB40Object23* field_resources = (Battle1DDB40Object23*)func_00101720(func_00101570(func_0010E3B0()), 5);
    void* field_buffer = (void*)field_resources->unk8b8;

    if (field_buffer != 0)
    {
        func_00100D60(field_buffer);
        field_resources->unk8b8 = 0;
    }

    s32 field_heap_allocation = status->field_heap_allocation;

    if (field_heap_allocation != 0)
    {
        free_battle_block(field_heap_allocation, 1354, D_3DF5C8);
        status->field_heap_allocation = 0;
    }

    clear_video_memory(self);

    Battle1DDB40Object36* party_records = ((Battle1DDB40Object3*)g_battle)->unk08->unk00;
    Battle1DDB40Object37* party_equipment = ((Battle1DDB40Object3*)g_battle)->unk0c->unk00;

    for (s32 member = 0; member < 3; member++)
    {
        s32 record = self->unk1c[member];

        if (record != 0 && self->unk28[member] != 0)
        {
            if (g_battle->status->tutorial_id <= -1 || ((Battle1DDB40Object3*)g_battle)->unk2c_bits.bit2 == 0)
            {
                memcpy(party_records, (void*)record, 0xC4);
                memcpy(party_equipment, (void*)self->unk28[member], 0x114);
            }

            func_00100D60((void*)self->unk1c[member]);
            self->unk1c[member] = 0;
            func_00100D60((void*)self->unk28[member]);
            self->unk28[member] = 0;
        }

        party_records++;
        party_equipment++;
    }

    for (s32 enemy = 0; enemy < 8; enemy++)
    {
        func_00100D60((void*)self->unk34[enemy]);
        self->unk34[enemy] = 0;
    }

    Battle1DDB40Object24* field_file_reader = self->unkfc;

    if (field_file_reader != 0)
    {
        func_004D7EB0(field_file_reader);
        self->unkfc->func_slot10();
        self->unkfc = 0;
    }

    Battle1DDB40Object25* file_reader = self->unk64;

    if (file_reader != 0)
    {
        func_004D7EB0(file_reader);
        self->unk64->func_slot10();
        self->unk64 = 0;
    }

    for (s32 pool = 0; pool < 8; pool++)
    {
        s32 used_count;

        switch (pool)
        {
        case 0:
            used_count = func_00219900(g_float_track_pool);
            break;
        case 1:
            used_count = func_00219FB0(g_vector_track_pool);
            break;
        case 2:
            used_count = func_0021A670(g_slerp_quaternion_track_pool);
            break;
        case 3:
            used_count = func_0021ACA0(g_float_curve_track_pool);
            break;
        case 4:
            used_count = func_0021B2E0(g_vector_curve_track_pool);
            break;
        case 5:
            used_count = func_0021B920(g_float_quaternion_track_pool);
            break;
        case 6:
            used_count = func_0021BEA0(g_quaternion_curve_track_pool);
            break;
        case 7:
            used_count = func_0021C440(g_quaternion_track_pool);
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
    u8 outcome = status->unk07 & 7;

    Battle1DDB40Object26* heap_allocation_list = (Battle1DDB40Object26*)&heap_allocations;
    heap_allocations.unk00 = status->packet_heap_allocations;
    heap_allocations.unk04 = status->unke4;
    heap_allocations.unk08 = status->unke8;
    heap_allocations.unk0c = status->unkec;
    func_00100D60(((Battle1DDB40Object3*)g_battle));
    ((Battle1DDB40Object3*)g_battle) = 0;
    func_00100D60(self->unk5c);
    self->unk5c = 0;
    func_0013DAA0(0);

    for (s32 pass3 = 0; pass3 < 10; pass3++)
    {
        func_00121DB0(D_1B6620);
    }

    reset_queue(((LibRenderer*)g_renderer));
    func_0013DAA0(0);
    Battle1DDB40Object27* decompressor = self->unk60;

    if (decompressor != 0)
    {
        func_004D7EB0(decompressor);
        self->unk60->func_slot10();
        self->unk60 = 0;
    }

    delete g_display;
    g_display = 0;
    g_payload_heap = 0;
    g_override_packet_heap = 0;
    func_00100CA0(0);
    g_display = new (1479, D_3DF5C8) LibDisplay;
    func_0013DAA0(0);

    if (g_display != 0)
    {
        func_004F8210(g_display, 2);
        ((Battle1DDB40Object22*)g_display)->unk3c7c = 0;
        func_004F8430((s32)g_display, 1, -1, 1.0f, 1.0f);
        func_004F70F0(g_display, 0, 640, 0xE0, 2, 0x31);
        func_004F7C20(g_display, 0, 640, 0xE0);
        func_004F6F40(g_display, 0, 0, 0, 0x7F);
        func_004F4740(g_display, 0, 0);
        func_004F4840(g_display);
    }

    ResidentHeap* packet_heap = self->packet_heap;

    if (packet_heap != 0)
    {
        s32 packet_free_size;
        s32 packet_used_size;
        packet_heap->get_usage(&packet_free_size, &packet_used_size);

        if (packet_used_size > 0)
        {
            printf(D_3DF6C0, packet_used_size);
            self->packet_heap->report_used_blocks();
        }
    }

    delete self->packet_heap;
    self->packet_heap = 0;

    for (s32 heap_index = 0; heap_index < 4; heap_index++)
    {
        s32 heap_allocation = heap_allocation_list->unk00[heap_index];

        if (heap_allocation != 0)
        {
            free_battle_block(heap_allocation, 1512, D_3DF5C8);
        }
    }

    s32 next_program = pass_files_to_next_program((Battle1DF580Object6*)self, outcome);

    delete g_screen_text;
    g_screen_text = 0;
    func_00115CF0(0);

    if (self->typed_keys != 0)
    {
        func_00100D60(self->typed_keys);
    }

    printf(D_3DF6F0);
    printf(D_3DF700);
    printf(D_3DF720);
    printf(D_3DF760, measure_largest_free_block(self));
    printf(D_3DF720);

    if (next_program == 0)
    {
        printf(D_3DF780);
    }

    for (s32 pass4 = 0; pass4 < 3; pass4++)
    {
        func_00121DB0(D_1B6620);
    }

    Battle1DDB40Object29* last_member = self->unkc4;

    if (last_member != 0)
    {
        last_member->func_slot08(1);
    }

    self->unkc4 = 0;
    func_00100D60(self->unk104);
    self->unk104 = 0;
    func_00100CB0(self->unkdc);
    self->unkdc = 0;

    if (self->unk1e4_bits.bit1 != 0)
    {
        func_00410B20((void*)func_00101720(func_00101570(func_0010E3B0()), 7));
    }

    g_link_ground = 0;
    D_1B65C4 = 0;
    g_shadow_caster_ground = 0;
    D_1B65AC = 0;
    g_particle_grid_ground = 0;
    (*(Battle1DDB40Object**)&D_1B6624)->unk34c = self->unk1d4;
    ((LibRenderer*)g_renderer)->unk40ce = 1;
    ((LibRenderer*)g_renderer)->unk40cc = 0;
    g_single_payload_lists = 0;

    delete g_display;
    g_display = 0;
    func_00101390(func_0010E3B0(), next_program, 1);
}

struct Battle1DE5F0Object
{
    u8 unk00[0x10];
    s32 unk10;
};

/**
 * @brief Destroy an update list.
 * @param self List, or null.
 * @param should_free Free the storage when positive.
 * @return The object.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* destroy_update_list(Battle1DE5F0Object* self, s16 should_free)
{
    if (self != 0)
    {
        self->unk10 = (s32)D_157590;
        func_004D90B0((void*)self, (s16)0);

        if (should_free > 0)
        {
            operator delete(self);
        }
    }

    return self;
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
/** @brief Destroy the command list. */
FieldActorCommandList::~FieldActorCommandList()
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

struct Battle1DE6C0ObjectBits2c
{
    u8 bit0 : 7;
    u8 bit7 : 1;
};

struct Battle1DE6C0Object
{
    u8 unk00[0x2C];
    union
    {
        u8 unk2c;
        Battle1DE6C0ObjectBits2c unk2c_bits;
    };
    u8 unk2d[0x27];
    float unk54;
    float unk58;
    u8 unk5c[0xC];
    BattleStatus* unk68;

    BattleStatus* get_unk68() const
    {
        return unk68;
    }
};

struct Battle1DE6C0Object5Bits1e4
{
    u8 bit0 : 2;
    u8 bit2 : 1;
    u8 bit3 : 5;
};

struct Battle1DE6C0Object5
{
    u8 unk00[0x4];
    s32 unk04;
    u8 unk08[0xC];
    void* unk14;
    u8 unk18[0x60];
    BattleCamera* unk78;
    u8 unk7c[0xA4];
    u8 unk120[176];
    float unk1d0;
    u8 unk1d4[0x8];
    union
    {
        u8 unk1e4;
        Battle1DE6C0Object5Bits1e4 unk1e4_bits;
    };
};

struct Battle1DE6C0Object2
{
    u8 unk00[0x90];
    s32 unk90;
};

/**
 * @brief Run the battle's frames until its phase says that it is over. While the battle is paused, the range of
 *        positional sounds shrinks.
 * @param self Battle app.
 */
void run_battle_loop(Battle1DE6C0Object5* self)
{
    s32 pause_flags;
    float sound_range;
    s32 scene_camera;
    s32 frame2;
    float frame_time;
    float frame_step;

    do
    {
        pause_flags = ((Battle1DE6C0Object*)g_battle)->get_unk68()->requested_pause_flags;
        ((Battle1DE6C0Object*)g_battle)->unk68->pause_flags = pause_flags;
        sound_range = self->unk1d0;

        if (pause_flags & 0x2B)
        {
            self->unk1e4_bits.bit2 = 1;
            float ticks = ((Battle1DE6C0Object*)g_battle)->unk58;
            sound_range -= 100.0f * ticks;

            if (sound_range <= 220.0f)
            {
                sound_range = 220.0f;
            }
        }
        else
        {
            self->unk1e4_bits.bit2 = 0;
            float ticks = ((Battle1DE6C0Object*)g_battle)->unk58;
            sound_range += 400.0f * ticks;

            if (!(sound_range < 2000.0f))
            {
                sound_range = 2000.0f;
            }
        }

        if (sound_range != self->unk1d0)
        {
            func_0010F5E0(D_1B6624, (s32)self->unk78->camera, 515.0f, sound_range);
            self->unk1d0 = sound_range;
        }

        ((BattleData_18*)self)->capture_buffer = resident_input_wait_vblank((ResidentInputSystem*)D_1B661C, -1);
        s32 frame = self->unk04;
        func_004F50C0(self->unk14, frame, D_1B6608);
        self->unk04++;
        func_004DAC90();

        if (((BattleData_18*)self)->shows_debug_texts)
        {
            draw_debug_values((BattleData_18*)self);
        }

        for (s32 pass = 0; pass < 550; pass++)
        {
            func_0013DAA0(0);
        }

        if (g_battle->pads->pads[1].held & g_battle->pads->pads[1].button_mask & 2)
        {
            for (s32 pass = 0; pass < 4400; pass++)
            {
                func_0013DAA0(0);
            }
        }

        ((LibRenderer*)g_renderer)->begin_frame();

        if (((BattleData_18*)self)->unk203 && ((BattleData_18*)self)->is_step_button_held && ((BattleData_18*)self)->is_capturing)
        {
            ((BattleData_18*)self)->captured_frames++;
            FieldVec4B offset(0.25f * (((BattleData_18*)self)->captured_frames & 3), 0.25f * (((BattleData_18*)self)->captured_frames / 4), 0.0f, 1.0f);
            func_004F19D0((LibCamera*)self->unk78->camera, &offset);
        }

        scene_camera = (*(Battle1DE6C0Object2**)&D_1B6654)->unk90;

        if (scene_camera != 0)
        {
            vu0_multiply_matrix_output_first(self->unk120, (void*)(scene_camera + 0x300), (void*)(scene_camera + 0x2C0));
            ee_transpose_matrix(self->unk120, self->unk120);
        }

        g_update_list->update_nodes();
        func_0013DAA0(0);
        func_004EACA0((LibRenderer*)g_renderer);
        func_00121DB0(D_1B6620);
        ((BattleData_18*)self)->draw_scanlines = *(s32*)0x10000000;
        resident_packet_submit(g_screen_text->packet, 0);
        func_004D9360(g_screen_text, 16, 16);
        func_001158F0((LibDisplay*)self->unk14);
        frame2 = self->unk04;
        func_004F4890(self->unk14, frame2);
        *(s32*)0x10000000 = 0;
        frame_time = func_00120E60(D_1B661C);

        if (!(frame_time <= 4.0f))
        {
            frame_time = 4.0f;
        }

        ((Battle1DE6C0Object*)g_battle)->unk58 = frame_time;
        frame_time *= ((Battle1DE6C0Object*)g_battle)->unk68->time_scale;
        frame_step = frame_time;
        ((Battle1DE6C0Object*)g_battle)->unk54 = frame_step;
        D_1B66B4 = frame_step;
        D_1B66BC = frame_step / 60.0f;
        g_field_runtime->rate = frame_step;
        update_screen_capture((BattleData_18*)self);
    } while (((Battle1DE6C0Object*)g_battle)->unk68->phase != 10);
}

struct Battle1DEA00Object12
{
    u8 unk00[0x8];
    s32 unk08;
    u8 unk0c[0x8];
    void* unk14;
    u8 unk18[0x44];
    s32 unk5c;
    u8 unk60[0x18];
    BattleCamera* unk78;
    u8 unk7c[0x54];
    Battle1DEA00Object5* unkd4;
    u8 unkd8[0x4];
    s32 unkdc;
    u8 unke0[0x14];
    s32 unkf8;
    u8 unkfc[0xE0];
    float unk1d4;
    u8 unk1d8[0x8];
    BattleDebugMain* debug_main;
    u8 unk1e4[0x1E];
    u8 unk202;
    u8 unk203[0x2D1];
    BattleTypedKeys* typed_keys;
    u8 unk4d8[0x8];
};

struct Battle1DEA00Object
{
    u8 unk00[0x34C];
    float unk34c;
};

struct Battle1DEA00Object3Bits7
{
    u8 bit0 : 3;
    u8 bit3 : 5;
};

struct Battle1DEA00Object3Bits8
{
    u8 bit0 : 1;
    u8 bit1 : 7;
};

struct Battle1DEA00Object3
{
    u8 unk00[0x1];
    s8 unk01;
    u8 unk02[0x5];
    union
    {
        u8 unk07;
        Battle1DEA00Object3Bits7 unk07_bits;
    };
    union
    {
        u8 unk08;
        Battle1DEA00Object3Bits8 unk08_bits;
    };
    u8 unk09[0x8F];
    float unka4;
    float unka8;
};

struct Battle1DEA00Object4
{
    u8 unk00[0x4];
    Battle1DEA00Object14* unk04;
    u8 unk08[0x60];
    Battle1DEA00Object3* unk68;
};

class Battle1DEA00Base15BDA8
{
public:
    /** @brief Construct the object. */
    Battle1DEA00Base15BDA8()
    {
    }

    virtual ~Battle1DEA00Base15BDA8();
};

class Battle1DEA00Object5 : public Battle1DEA00Base15BDA8
{
public:
    /** @brief Construct the object. */
    Battle1DEA00Object5()
    {
    }

    u8 unk04[0x8];

    virtual ~Battle1DEA00Object5();
};

struct Battle1DEA00Object6
{
    u8 unk00[0x5E8];
    Battle1DEA00Object5* unk5e8;
    float unk5ec;
};

struct Battle1DEA00Object14Bits24
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 6;
};

struct Battle1DEA00Object14
{
    u8 unk00[0x23];
    union
    {
        u8 unk24;
        Battle1DEA00Object14Bits24 unk24_bits;
    };
};

struct Battle1DEA00Object16
{
    u8 unk00[0xDC];
    u32 options;
};

struct Battle1DEA00Object15
{
    u8 unk00[0x780];
    Battle1DEA00Object16* debug_state;
};

class Battle1DEA00Object8
{
public:
    u8 unk00[0x10];

    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();

    virtual void func_slot24(s32 value0, s32 value1);

    u8 unk14[0x7C];
    s32 unk90;
};

struct Battle1DEA00Object10
{
    u8 unk00[0x360];
    Battle1DEA00Object8* unk360;
};

/**
 * @brief Clear the battle app, create the pads, the battle state, the field runtime and the camera, and queue the
 *        object that does the rest of the setup. Also create the debug menu and the debug text.
 * @param self Battle app.
 */
void set_up_battle_app(Battle1DEA00Object12* self)
{
    func_0013DAA0(0);
    func_00100CA0(0);
    g_hidden_actor_count = 0;
    g_payload_heap = 0;
    g_override_packet_heap = 0;
    D_1B6568 = 0;
    D_1B66B0 = 0;
    memset(self, 0, sizeof(Battle1DEA00Object12));
    func_00121DB0(D_1B6620);
    probe_largest_free_block();
    s32 program_size = (s32)D_10000 + 0x1000;
    s32 program_end = (s32)D_51E080 + program_size;
    self->unk08 = 0x2000000 - (program_end + 0x1000);
    printf(D_3DF7C0);
    printf(D_3DF7F0);
    printf(D_3DF720);
    printf(D_3DF800, measure_largest_free_block(self));
    printf(D_3DF720);
    printf(D_3DF820, *(s32*)(func_00101720(func_00101570(func_0010E3B0()), 5) + 0x880));
    D_1B66BC = 1.0f / 60.0f;
    D_1B66B4 = 1.0f;
    self->unk1d4 = (*(Battle1DEA00Object**)&D_1B6624)->unk34c;
    (*(Battle1DEA00Object**)&D_1B6624)->unk34c = 0.707f;
    self->unk14 = (void*)(*(s32*)&D_1B667C);
    resident_input_attach_display((ResidentInputSystem*)D_1B661C, self->unk14, 1);
    probe_block(0x6000);
    Battle1DEA00Object3* status = (Battle1DEA00Object3*)func_00100E10(func_0010D570(0x20) * 0x10 + 0x518, 696, D_3DF5C8);
    memset(status, 0, 0x108);
    func_0013DAA0(0);
    self->unk5c = (s32)status;
    void* pads = (void*)func_00100E70(0x9C, 755, D_3DF5C8);

    if (pads != 0)
    {
        pads = construct_battle_pads((Battle1DD8D0Object*)pads);
    }

    self->unkf8 = (s32)pads;
    Battle1DEA00Object4* battle = (Battle1DEA00Object4*)func_00100E70(0x78, 757, D_3DF5C8);

    if (battle != 0)
    {
        battle = (Battle1DEA00Object4*)(s32)construct_battle_data((BattleState*)battle);
    }

    ((Battle1DEA00Object4*)g_battle) = battle;
    self->unkd4 = new (759, D_3DF5C8) Battle1DEA00Object5;
    u16 texture_width;
    u16 texture_height;

    if (*((u8*)func_0010E3B0() + 0x14C04) != 0)
    {
        texture_width = 0x100;
        texture_height = 0x48;
    }
    else
    {
        texture_width = 0;
        texture_height = 0;
    }

    Battle1DEA00Object6* runtime = (Battle1DEA00Object6*)func_00100E70(0x604, 770, D_3DF5C8);

    if (runtime != 0)
    {
        runtime = (Battle1DEA00Object6*)func_004614D0((s32)runtime, texture_width, texture_height, 640.0f, 448.0f, 1.8f);
    }

    g_field_runtime = (FieldRuntime*)runtime;
    self->unkdc = func_00100E10(0x8000, 774, D_3DF5C8);
    func_004D7FA0(g_update_list, 0x3FDE);
    func_0013DAA0(0);
    init_battle_data((Battle220A60Object2*)((Battle1DEA00Object4*)g_battle), (BattleData_18*)self);
    ((Battle1DEA00Object4*)g_battle)->unk68 = status;
    g_field_runtime->character_names = (FieldCharacterNames*)self->unkd4;
    g_field_runtime->rate = D_1B66B4;
    g_update_list->append_node((void*)self->unkf8, -1);

    if (((Battle1DEA00Object4*)g_battle)->unk04->unk24_bits.bit1 != 0)
    {
        set_pad_vibration_enabled(self->unkf8, 0, 1);
        set_pad_vibration_enabled(self->unkf8, 1, 0);
    }
    else
    {
        set_pad_vibration_enabled(self->unkf8, 0, 0);
        set_pad_vibration_enabled(self->unkf8, 1, 0);
    }

    probe_block(0x6000);
    self->debug_main = new (803, D_3DF5C8) BattleDebugMain;
    g_update_list->append_node(self->debug_main, -1);
    probe_block(0x6000);
    g_screen_text = new (809, D_3DF5C8) FieldPacketDrawer(0x2000);
    g_screen_text->depth = 0xFFFFFF;
    g_screen_text->unk18 = 1;
    FieldPacketDrawer* text = g_screen_text;
    text->shared_font = 1;
    text->font_image = D_3D9D80;
    g_screen_text->load_font();
    self->typed_keys = 0;
    Battle1DEA00Object15* game_state = (Battle1DEA00Object15*)(func_00101720(func_00101570(func_0010E3B0()), 6) + 4);

    if ((game_state->debug_state->options & 0x80000000) || (resident_pad_get_held((ResidentInputSystem*)D_1B661C, 0) & 0x1000))
    {
        self->typed_keys = new (822, D_3DF5C8) BattleTypedKeys;
        self->typed_keys->next_key = 0;
        self->typed_keys->key_count = 0;

        for (s32 i = 0; i < 64; i++)
        {
            self->typed_keys->keys[i] = 0;
        }

        func_00115CF0(self->typed_keys);
    }

    if (game_state->debug_state->options & 0x80000000)
    {
        self->unk202 = 1;
    }

    if (*((u8*)func_00101720(func_00101570(func_0010E3B0()), 1) + 0x124) != 0)
    {
        status->unk08_bits.bit0 = 1;
    }
    else
    {
        status->unk08_bits.bit0 = 0;
    }

    status->unka8 = 50.0f;
    status->unka4 = 1.0f;
    status->unk01 = 0;
    status->unk07_bits.bit0 = 3;
    func_004DD4E0((*(Battle1DEA00Object8**)&D_1B6654), 0, 0, 0, 0, 2, 0xFFFFFF);
    ((LibRenderer*)g_renderer)->manager = (LibDisplayManager*)(*(Battle1DEA00Object8**)&D_1B6654);
    ((LibRenderer*)g_renderer)->light_list = (LibLightList*)(*(Battle1DEA00Object10**)&D_1B6650);
    (*(Battle1DEA00Object10**)&D_1B6650)->unk360 = (*(Battle1DEA00Object8**)&D_1B6654);
    probe_block(0x6000);
    BattleCamera* camera = (BattleCamera*)func_00100E70(0x260, 879, D_3DF5C8);

    if (camera != 0)
    {
        camera = (BattleCamera*)(s32)construct_battle_camera((Battle24F580Object2*)camera, self->unk14);
    }

    self->unk78 = camera;
    BattleCamera* stored_camera = self->unk78;
    stored_camera->unkf |= 4;
    g_update_list->append_node(self->unk78, -1);
    (*(Battle1DEA00Object8**)&D_1B6654)->func_slot24((s32)self->unk78->camera, -1);
    (*(Battle1DEA00Object8**)&D_1B6654)->unk90 = (s32)self->unk78->camera;
    func_0010F5E0((s32)(*(Battle1DEA00Object**)&D_1B6624), (s32)self->unk78->camera, 650.0f, 1450.0f);
    probe_block(0x6000);
    void* system_setup = (void*)func_00100E70(0x40, 892, D_3DF5C8);

    if (system_setup != 0)
    {
        system_setup = construct_system_setup((Battle1E0E20Object3*)system_setup, (s32)self);
    }

    func_0013DAA0(0);
    g_update_list->append_node(system_setup, -1);
    D_1B6430 = 1;
    reset_noise_filter_count();
    clear_ball_table();
    *(s32*)0x10000010 = 0x83;
    *(s32*)0x10000000 = 0;
}

/**
 * @brief Run the whole battle: set it up, run its frames and take it apart again.
 * @param self Battle app.
 */
void run_battle(void* self)
{
    set_up_battle_app((Battle1DEA00Object12*)self);
    run_battle_loop((Battle1DE6C0Object5*)self);
    end_battle((Battle1DDB40Object30*)self);
}

struct Battle1DF0A0Object2
{
    u8 unk00[0x8];
    u32 unk08;
};

struct Battle1DF0A0Object
{
    s32 unk00[1];
};

/**
 * @brief Get how many trial blocks an allocation may use; large sizes get fewer.
 * @param self Object that holds the heap size.
 * @param size Block size.
 * @return Number of blocks.
 */
static inline s32 block_limit(const Battle1DF0A0Object2* self, u32 size)
{
    if (((self->unk08 >> 9) + 0x7F & ~0x7F) < size)
    {
        return 0x200;
    }

    return 0x2000;
}

/**
 * @brief Allocate a block at the highest address: take as many blocks as fit, keep the highest and free the rest.
 *        The largest free block is held back during the search.
 * @param self Battle app; holds the heap size.
 * @param size Size in bytes, raised to a minimum.
 * @param alignment Alignment in bytes.
 * @param trial_blocks Table for the trial blocks.
 * @return The block, or zero.
 */
s32 find_high_block(Battle1DF0A0Object2* self, u32 size, s32 alignment, Battle1DF0A0Object* trial_blocks)
{
    u32* blocks = (u32*)trial_blocks;
    u32 smallest_size = (self->unk08 >> 0xD) + 0x7F & ~0x7F;

    if (size < smallest_size)
    {
        size = smallest_size;
    }

    s32 largest_size = self->unk08;
    s32 step = largest_size >> 1;

    while (step > 0x80)
    {
        s32 probe = (s32)memalign(0x100, largest_size);

        if (probe != 0)
        {
            func_00137038(probe);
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
    func_0013DAA0(0);

    if (reserved_block == 0)
    {
        return 0;
    }

    s32 block_count;
    s32 trial_limit = block_limit(self, size);
    u32* next_block = blocks;
    block_count = 0;

    if (0 < trial_limit)
    {
        do
        {
            *next_block = (s32)memalign(alignment, size);

            if (*next_block == 0)
            {
                break;
            }

            block_count++;
            next_block++;
        } while (block_count < trial_limit);
    }

    if (block_count == 0)
    {
        func_00137038(reserved_block);
        return 0;
    }

    func_0013DAA0(0);
    s32 best_index = 0;
    u32 highest_address = 0;
    u32* block_entry = blocks;

    for (s32 index = 0; index < block_count; index++, block_entry++)
    {
        if (highest_address < *block_entry)
        {
            highest_address = *block_entry;
            best_index = index;
        }
    }

    s32 chosen_block = blocks[best_index];
    blocks[best_index] = reserved_block;

    for (s32 index2 = 0; index2 < block_count; index2++, blocks++)
    {
        func_00137038(*blocks);
    }

    func_0013DAA0(0);
    probe_block(0x6000);
    printf(D_3DF850, size, chosen_block, chosen_block + size + 0x10);
    return chosen_block;
}

struct Battle1DF2F0Object
{
    u8 unk00[0x8];
    u32 unk08;
    u8 unk0c[0xCC];
    Battle1DF0A0Object* unkdc;
};

struct Battle1DF2F0Object2
{
    u8 unk00[0x800];
};

/**
 * @brief Allocate a block at the highest address that fits, with a table on the stack for a large size.
 * @param self Battle app.
 * @param size Size in bytes.
 * @param alignment Alignment.
 * @return The block, or zero.
 */
s32 allocate_high_block(Battle1DF2F0Object* self, u32 size, s32 alignment)
{
    Battle1DF2F0Object2 trials;

    if (((self->unk08 >> 9) + 0x7F & ~0x7F) < size)
    {
        return find_high_block((Battle1DF0A0Object2*)self, size, alignment, (Battle1DF0A0Object*)&trials);
    }

    return find_high_block((Battle1DF0A0Object2*)self, size, alignment, self->unkdc);
}

struct Battle1DF340Object
{
    s32 unk00[1];
};

struct Battle1DF340Object2
{
    u32 unk00;
    u8 unk04[0x4];
    u32 unk08;
};

/**
 * @brief Allocate a block at the lowest address: take as many blocks as fit, keep the lowest and free the rest.
 * @param self Battle app; holds the heap size.
 * @param size Size in bytes, raised to a minimum.
 * @param alignment Alignment in bytes.
 * @param trial_blocks Table for the trial blocks.
 * @return The block, or zero.
 */
s32 find_low_block(Battle1DF340Object2* self, u32 size, s32 alignment, Battle1DF340Object* trial_blocks)
{
    u32 wanted_size = size;
    u32* blocks = (u32*)trial_blocks;
    s32 block_count;
    probe_block(0x6000);
    u32 smallest_size = (self->unk08 >> 0xD) + 0x7F & ~0x7F;

    if (wanted_size < smallest_size)
    {
        wanted_size = smallest_size;
    }

    s32 block_limit = ((self->unk08 >> 9) + 0x7F & ~0x7F) < wanted_size ? 0x200 : 0x2000;

    u32* next_block = blocks;
    block_count = 0;

    if (0 < block_limit)
    {

        do
        {
            *next_block = (s32)memalign(alignment, wanted_size);

            if (*next_block == 0)
            {
                break;
            }

            block_count++;
            next_block++;
        } while (block_count < block_limit);
    }

    if (block_count == 0)
    {
        return 0;
    }

    FlushCache(0);
    s32 best_index = 0;
    u32 lowest_address = -1;

    u32* block_entry = blocks;

    for (s32 index = 0; index < block_count; index++, block_entry++)
    {
        if (*block_entry < lowest_address)
        {
            lowest_address = *block_entry;
            best_index = index;
        }
    }

    s32 chosen_block = blocks[best_index];

    for (s32 index2 = 0; index2 < block_count; index2++)
    {
        if (index2 != best_index)
        {
            free((void*)(blocks[index2]));
        }
    }

    FlushCache(0);
    probe_block(0x6000);
    printf(D_3DF880, wanted_size, chosen_block, chosen_block + wanted_size + 0x10);
    return chosen_block;
}

struct Battle1DF530Object
{
    u8 unk00[0x8];
    u32 unk08;
    u8 unk0c[0xCC];
    Battle1DF340Object* unkdc;
};

struct Battle1DF530Object2
{
    u8 unk00[0x800];
};

/**
 * @brief Allocate a block at the lowest address that fits, with a table on the stack for a large size.
 * @param self Battle app.
 * @param size Size in bytes.
 * @param alignment Alignment.
 * @return The block, or zero.
 */
s32 allocate_low_block(Battle1DF530Object* self, u32 size, s32 alignment)
{
    Battle1DF530Object2 trials;

    if (((self->unk08 >> 9) + 0x7F & ~0x7F) < size)
    {
        return find_low_block((Battle1DF340Object2*)self, size, alignment, (Battle1DF340Object*)&trials);
    }

    return find_low_block((Battle1DF340Object2*)self, size, alignment, self->unkdc);
}

struct Battle1DF580Entry
{
    void* data;
    u32 size;
    u8 kind;
    u8 flags;
    u8 unk0a[0x2];
};

struct Battle1DF580Object6
{
    u8 unk00[0x160];
    Battle1DF580Entry entries[9];
    s32 count;
};

struct Battle1DF580Slot
{
    void* data;
    u8 kind;
    u8 flag : 1;
    u8 unk05 : 7;
    u8 unk06[0x2];
};

struct Battle1DF580Object4
{
    u8 unk00[0x78C];
    Battle1DF580Slot slots[520];
    u8 unk17cc[0x6];
    u8 count;
    u8 unk17d3[0x1];
    s8 outcome;
    u8 unk17d5[0x5];
};

/**
 * @brief Pass the files that were read during the result screen to the next program. Each is first moved to low
 *        memory; all but the first then go to high memory and into the list of loaded files.
 * @param self Battle app.
 * @param outcome Outcome of the battle, stored with the list.
 * @return The first file, which is the program to start.
 */
s32 pass_files_to_next_program(Battle1DF580Object6* self, u8 outcome)
{
    s32 copies[9];
    s32 count = self->count;
    s32 index3;
    s32 block;
    Battle1DF580Entry* entry;
    Battle1DF580Entry* original = self->entries;

    if (memcmp(self->entries[0].data, D_3DF8B0, 3) != 0)
    {
        func_115C20(183, D_3DF5C8, 0x186D6, 0, 0, 0, 0);
        func_001158F0(g_display);
    }

    for (s32 file = 0; file < self->count; file++, original++)
    {
        if (file == 0)
        {
            printf(D_3DF8C0, original->data, (u32)original->data + original->size);
        }
        else
        {
            printf(D_3DF8F0, original->data, (u32)original->data + original->size);
        }
    }

    original = self->entries;
    probe_largest_free_block();

    for (s32 index = 0; index < count; index++, original++)
    {
        copies[index] = allocate_low_block((Battle1DF530Object*)self, original->size, 0x80);

        if (copies[index] != 0)
        {
            memcpy((void*)copies[index], original->data, original->size);
        }
    }

    entry = self->entries;

    for (index3 = 0; index3 < count; index3++, entry++)
    {
        if (copies[index3] != 0)
        {
            block = (s32)entry->data;
            free_battle_block(block, 217, D_3DF5C8);
        }
    }

    Battle1DF580Object4* loaded_files;
    void* data;
    entry = self->entries;
    loaded_files = (Battle1DF580Object4*)func_00101720(func_00101570(func_0010E3B0()), 6);
    entry++;

    for (index3 = 1; index3 < count; index3++, entry++)
    {
        if (copies[index3] != 0)
        {
            probe_largest_free_block();
            data = (void*)allocate_high_block((Battle1DF2F0Object*)self, entry->size, 0x80);
            memcpy(data, (void*)copies[index3], entry->size);
        }
        else
        {
            data = entry->data;
        }

        u8 kind = entry->kind;
        u8 flag = entry->flags;
        loaded_files->slots[loaded_files->count].data = data;
        loaded_files->slots[loaded_files->count].flag = flag;
        loaded_files->slots[loaded_files->count].kind = kind;
        loaded_files->count++;
        printf(D_3DF920, data, (u32)data + entry->size);
    }

    for (s32 j = 1; j < count; j++)
    {
        if (copies[j] != 0)
        {
            free_battle_block(copies[j], 244, D_3DF5C8);
        }
    }

    void* program = (void*)copies[0];
    printf(D_3DF950, program, (u32)program + self->entries[0].size);

    if (memcmp(program, D_3DF8B0, 3) != 0)
    {
        func_115C20(259, D_3DF5C8, 0x186D6, 0, 0, 0, 0);
        func_001158F0(g_display);
    }

    loaded_files->outcome = outcome;
    return (s32)program;
}
