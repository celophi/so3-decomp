#include "include_asm.h"
#include "vu0.h"
#include "overlays/lib/label_widgets.h"
#include "overlays/1067-00/text_001DD3C0.h"
#include "overlays/lib/message_window.h"
#include "overlays/1067-00/field_message_windows.h"
#include "overlays/1067-00/text_002764D0.h"
#include "overlays/1067-00/field_class_1539D0.h"
#include "overlays/1067-00/text_00200710.h"
#include "overlays/lib/renderer.h"
#include "overlays/lib/animation.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/quaternion_inlines.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/1067-00/text_0020E4B0.h"
#include "main/entry_table.h"
#include "overlays/1067-00/text_0022B490.h"
#include "overlays/1067-00/text_00212560.h"
#include "overlays/lib/save_data.h"
#include "main/utility.h"
#include "clamp.h"

extern "C" void func_002CB1D0(FieldClass15AC40* actor, const FieldVec4A* position, float strength);

extern "C" void func_0027F3E0(void* effects, const FieldVec4B* origin, const FieldVec4B* direction, s32 count);

extern "C" s32 func_002789F0(FieldClass154D20* channel, void* resource);

/** "COVER", the name of the scene entry the actor turns. */
extern "C" const char D_31AAA8[];

extern "C" s32 func_461FA0(LibMessageWindow* window, u32 source, s32 key, u32 mode, float x, float y, float width,
                           float height, bool flag);

/**
 * @brief Test the field's message hold flag.
 * @param object Field context object holding the flag.
 * @return True when a window holds it.
 */
static inline bool message_hold_taken(const ResidentContextObject38* object)
{
    return object->unk4c8_0;
}

/** @brief Destroy the window base; its members are destroyed by out-of-line calls. */
inline LibMessageWindow::~LibMessageWindow()
{
}

/** @brief Destroy the list item. */
inline ItemCreationClass1746A0::~ItemCreationClass1746A0()
{
}

// TODO: The game calls the member destructors here instead of inlining them, which only an inline depth of one
// reproduces; I don't know what the original did here.
#pragma push
#pragma inline_depth(1)
/** @brief Destroy the window. */
FieldClass1537F0::~FieldClass1537F0()
{
}
#pragma pop

/** @brief Cut the text short the first time the field asks for it, then run the window's states. */
void FieldClass1537F0::func_00412C40()
{
    if (g_field_context_ref->context->unkde_2)
    {
        if (!cut)
        {
            cut = true;

            if (unkab && state >= 3)
            {
                text.unk3d = 0;
                state = 7;
                mode &= ~0x80000;
                mode |= 0x80000000;
            }
        }
    }

    LibMessageWindow::func_00412C40();
}

/**
 * @brief Build the transform's packet.
 * @param matrix Packet matrix.
 * @param context Packet context.
 */
void FieldClass1537F0::build_packet(const void* matrix, void* context)
{
    LibCallbackTransform::build_packet(matrix, context);
}

/** @brief Destroy the window, then tell the receiver it closed. */
void FieldClass1537F0::func_004619B0()
{
    destroy();

    if (receiver)
    {
        receiver->func_001DDB30((void*)2);
    }
}

/** @brief Rise into place, cut the text short the first time the field asks for it, then run the window's states. */
void FieldClass1538D0::func_00412C40()
{
    if (!(rise <= 0.0f))
    {
        y -= rise;
        rise -= 1.5f;

        if (rise < 0.0f)
        {
            rise = 0.0f;
        }

        LibVector4 position;
        copy_vector(&position, &translation);
        set_position(position.x, y);
    }

    if (g_field_context_ref->context->unkde_2)
    {
        cut_requested = true;

        if (!cut)
        {
            cut = true;

            if (unkab && state >= 3)
            {
                text.unk3d = 0;
                state = 7;
                mode &= ~0x80000;
                mode |= 0x80000000;
            }
        }
    }

    LibMessageWindow::func_00412C40();
}

/**
 * @brief Build the transform's packet.
 * @param matrix Packet matrix.
 * @param context Packet context.
 */
void FieldClass1538D0::build_packet(const void* matrix, void* context)
{
    LibCallbackTransform::build_packet(matrix, context);
}

/**
 * @brief Set the window up below its resting place, play its opening sound and load its text.
 * @param receiver Receiver told when the window closes.
 * @param source Resource source word.
 * @param key Text resource key.
 * @param play_sound Nonzero to play an opening sound.
 * @param sound_type Opening sound: 0 and 1 are plain chimes, 2 and 0x7F are kept until the window closes.
 * @param hold Nonzero to take the field's message hold flag while the window is open.
 */
void FieldClass1538D0::init(FieldClass1DD400* receiver, u32 source, s32 key, u32 play_sound, s8 sound_type, u32 hold)
{
    unk1085_0 = hold;

    if (unk1085_0)
    {
        ResidentContextObject38* object = g_field_context_ref->context->unk38;

        if (!message_hold_taken(object))
        {
            object->unk4c8_0 = 1;
        }
        else
        {
            unk1085_0 = 0;
        }
    }

    if (play_sound)
    {
        unk1084 = sound_type;

        switch (sound_type)
        {
        case 0:
            resident_sound_play(g_sound, 6, 0, 0, 0x7F, 0x40, 0);
            break;
        case 1:
            resident_sound_play(g_sound, 7, 0, 0, 0x7F, 0x40, 0);
            break;
        case 2:
            sound = resident_sound_play(g_sound, 0x26C, 0, 0, 0x7F, 0x40, 0);
            unk1085_3 = 1;
            break;
        case 0x7F:
            sound = resident_sound_play(g_sound, 0x269, 0, 0, 0x7F, 0x40, 0);
            unk1085_3 = 1;
            break;
        default:
            resident_sound_play(g_sound, 6, 0, 0, 0x7F, 0x40, 0);
            break;
        }
    }

    this->receiver = receiver;

    if (unk1085_3)
    {
        ResidentContextObject58* music = g_field_context_ref->context->unk58;

        if (music->unk1b4 >= 0)
        {
            resident_sound_flush_command_18(g_sound);
        }

        music->unk1b8 = music->unk1b4;
        func_0027CB50(reinterpret_cast<FieldClass1557B0*>(g_field_context_ref->context->unk58), -1, 0, 0);
    }

    y = 296.0f;
    rise = 16.0f;
    text.unk524 = text.unk52c = 0.001f;
    text.pad_index = 0;
    func_461FA0(this, source, key, 0, 48.0f, 296.0f, 544.0f, 60.0f, false);
}

/** @brief Destroy the window, tell the receiver how it closed and stop its sounds. */
void FieldClass1538D0::func_004619B0()
{
    if (unk1085_0)
    {
        g_field_context_ref->context->unk38->unk4c8_0 = 0;
    }

    destroy();

    if (receiver)
    {
        receiver->func_001DDB30((void*)cut_requested);
    }

    if (sound >= 0)
    {
        resident_sound_stop(g_sound, sound, 0);
    }

    if (unk1085_3)
    {
        ResidentContextObject58* music = g_field_context_ref->context->unk58;

        if (music->unk1b8 >= 0)
        {
            music->music_stopped = 0;
            music->unk1ea_2 = 1;
            music->unk1c4 = 60;
        }
        else
        {
            func_0027CB50(reinterpret_cast<FieldClass1557B0*>(music), -1, 60, 0);
        }
    }
}

/**
 * @brief Set the owner's state to 8, 7 or 9 for result 0, 1 or 2.
 * @param arg Result code.
 */
void FieldClass1539B0::func_001DDB30(void* arg)
{
    switch ((s32)arg)
    {
    case 0:
        owner->state = 8;
        break;
    case 1:
        owner->state = 7;
        break;
    case 2:
        owner->state = 9;
        break;
    }
}

/**
 * @brief Set the owner's state to 5, then delete this callback.
 * @param arg Unused.
 */
void FieldClass1539C0::func_001DDB30(void* arg)
{
    owner->state = 5;
    delete this;
}

/**
 * @brief Take an optional position, then reset the saved position and the two motion vectors.
 * @param value New position, or null to keep the current one.
 */
void FieldClass1539D0::func_00205710(const FieldVec4A* value)
{
    if (value)
    {
        unk20 = *value;
    }

    unk170 = unk20;
    unk180 = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    unk190 = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
}

/**
 * @brief Run the grandparent handler, then save the position and direction once.
 * @param arg0 Passed to the base handler.
 * @param arg1 Passed to the base handler.
 * @param arg2 Passed to the base handler.
 * @param value Passed to the base handler.
 */
void FieldClass1539D0::func_002485B0(void* arg0, void* arg1, void* arg2, float value)
{
    FieldClass153330::func_002485B0(arg0, arg1, arg2, value);

    if (!unk591_2)
    {
        unk591_2 = 1;
        unk480 = unk20;
        unk490 = unk30;
    }
}

/**
 * @brief Measure the length of a vector's first three components.
 * @param vector Vector to measure.
 * @return The length.
 */
static inline float vector_length(const FieldVec4A* vector)
{
    FieldVec4A length;

    vu0_length_xyz(&length, vector);
    return length.x;
}

/**
 * @brief Unless bit 4 at offset 0x4B5 is set, start a grid effect for a strong enough hit.
 * @param position Hit position.
 * @param vector Hit vector.
 */
void FieldClass1539D0::func_0023D390(const FieldVec4A* position, const FieldVec4A* vector)
{
    if (!unk4b5_4)
    {
        float strength = vector_length(vector);
        func_002CB1D0(this, position, strength);

        if (g_field_class_1563c0)
        {
            s32 count = (s32)(strength / 200000.0f);

            if (count == 0 && !(strength <= 75000.0f))
            {
                count = 1;
            }

            if (count > 0)
            {
                FieldVec4B direction = *reinterpret_cast<const FieldVec4B*>(vector);
                direction.w = 1.0f;
                func_004CF640(&direction.x);

                FieldVec4B offset = *reinterpret_cast<const FieldVec4B*>(position) - reinterpret_cast<const FieldVec4B&>(unk44c[0x14]);
                offset.w = 1.0f;
                func_004CF640(&offset.x);

                direction += offset;
                direction.y = 0.0f;

                offset.set(*reinterpret_cast<const FieldVec4B*>(position));
                offset.y -= 12.0f;

                if (count > 6)
                {
                    count = 6;
                }

                func_0027F3E0(g_field_class_1563c0, &offset, &direction, count);
            }
        }
    }
}

/** @brief Create the channel, then bind its resource and scene. */
void FieldClass1539D0::func_0020BE50()
{
    if (func_0020BF00())
    {
        FieldClass154D20* channel = unkA8;

        if (func_002789F0(channel, unkB0))
        {
            func_0045B110(channel, static_cast<LibScene*>(unk7c));
        }
    }
}

/**
 * @brief Allocate the resource channel.
 * @return Always one.
 */
s32 FieldClass1539D0::func_0020BF00()
{
    unkA8 = new (0) FieldClass155560;
    return 1;
}

/**
 * @brief Load the script's text resource slot unless it is already loaded.
 * @param script Script that owns the slot.
 */
static inline void load_text_slot(FieldClass1516A0* script)
{
    if ((s32)script->unk550 > 0)
    {
        return;
    }

    u32* data = static_cast<u32*>(script->script_data);

    if (data[1])
    {
        script->unk550 = lib_load_resource_slot(g_field_runtime, reinterpret_cast<u8*>(data) + data[1]);
    }
    else if (script->unk59d_3 && script->unk54c)
    {
        script->unk550 = lib_load_resource_slot(g_field_runtime, script->unk54c);
    }
}

/**
 * @brief Return the field script's text resource slot, loading it first when it isn't loaded yet.
 * @return Resource slot.
 */
static inline u32 field_script_text_source()
{
    FieldClass1516A0* script = reinterpret_cast<FieldClass1516A0*>(g_field_context_ref->context->unk38);

    if ((s32)script->unk550 <= 0 && script->script_data)
    {
        load_text_slot(script);
    }

    return script->unk550;
}

/**
 * @brief Set the value and callback the player reports when its animation finishes.
 * @param player Animation player.
 * @param callback Object to notify.
 * @param value Value to report.
 */
static inline void field_set_finish(FieldClass1502E0* player, FieldClass1DD400* callback, s32 value)
{
    player->unk94 = value;
    player->unk88 = callback;
}

/**
 * @brief Bind a message window to its receiver and load its text.
 * @param window Window to set up.
 * @param receiver Receiver told when the window closes.
 * @param source Resource source word.
 * @param key Text resource key.
 */
static inline void init_window(FieldClass1537F0* window, FieldClass1DD400* receiver, u32 source, s32 key)
{
    window->receiver = receiver;
    window->text.pad_index = 0;
    func_461FA0(window, source, key, 0, 150.0f, 152.0f, 366.0f, 138.0f, false);
}

/**
 * @brief Scale every component of a vector.
 * @param v Vector to scale.
 * @param s Scale factor.
 * @return The scaled copy.
 */
static inline FieldVec4B scale_vector(const FieldVec4B& v, float s)
{
    FieldVec4B result;
    result.x = v.x * s;
    result.y = v.y * s;
    result.z = v.z * s;
    result.w = v.w * s;
    return result;
}

/**
 * @brief Return the field context's player.
 * @param context Field context.
 * @return The player.
 */
static inline FieldClass150EB0* field_player(const ResidentContext* context)
{
    return static_cast<FieldClass150EB0*>(context->unk18);
}

// TODO: Only matches at optimization level 4; I don't know what the rest of the file does differently.
#pragma push
#pragma optimization_level 4
/** @brief Run the event's states: open the entry, show its messages, play the player's motion and let the field go. */
void FieldClass1539D0::update()
{
    FieldClass152430::update();
    FieldClass153330::update();

    if (!unk5f5_0)
    {
        return;
    }

    ResidentContext* context = g_field_context_ref->context;
    FieldClass150EB0* player = field_player(context);

    switch (state)
    {
    case 0:
        unk5e8 -= g_frame_ticks;

        if (unk5e8 <= 0.0f)
        {
            state = 1;
            unk4b5_6 = 1;
        }

        break;
    case 1:
    {
        unk5bc += g_frame_ticks / 15.0f;

        if (!(unk5bc <= 1.0f))
        {
            unk5bc = 1.0f;

            if (unk5b4 < 0 || (unk5ac & 0x1A))
            {
                state = 3;
            }
            else
            {
                state = 2;
                unk5e0 = new (0) FieldClass1538D0;
                s8 sound_type = (unk5a8 & 0x80000000) ? 0x7F : (s8)(unk5ac >> 24);
                unk5e0->init(&finish, field_script_text_source(), unk5b4, 1, sound_type, 0);
                static_cast<LibRenderer*>(g_renderer)->append_node(static_cast<LibCallbackTransform*>(unk5e0), -1);
            }
        }

        FieldVec4B turn;
        FieldVec4B orientation;

        lib_quaternion_from_axis_angle(&turn, reinterpret_cast<const LibVector4*>(&FieldVec4A(-1.0f, 0.0f, 0.0f, 1.6493361f)));
        turn = scale_vector(multiply_rotations(turn, unk5d0), 0.5f);
        lib_quaternion_slerp_async(&orientation, &unk5d0, &turn, unk5bc);
        unk5c4->set_orientation(reinterpret_cast<const LibVector4*>(&orientation));
        break;
    }
    case 9:
    {
        unk5bc -= g_frame_ticks / 15.0f;

        if (unk5bc <= 0.0f)
        {
            unk5bc = 0.0f;
            state = 3;
            resident_sound_play(g_sound, 0x193, 0, 0, 0x7F, 0x40, 0);
        }

        FieldVec4B turn;
        FieldVec4B orientation;

        lib_quaternion_from_axis_angle(&turn, reinterpret_cast<const LibVector4*>(&FieldVec4A(-1.0f, 0.0f, 0.0f, 1.6493361f)));
        turn = scale_vector(multiply_rotations(turn, unk5d0), 0.5f);
        lib_quaternion_slerp_async(&orientation, &unk5d0, &turn, unk5bc);
        unk5c4->set_orientation(reinterpret_cast<const LibVector4*>(&orientation));
        break;
    }
    case 8:
        if (unk5ec < 0)
        {
            void* data = func_00201EA0(context->unk2c, 0x535953, 0, 0);

            if (data)
            {
                unk5f0 = lib_load_resource_slot(g_field_runtime, (void*)(((u32)data + 127) & ~127));
                unk5e4 = new (0) FieldClass1537F0;
                init_window(unk5e4, &finish, unk5f0, 0x23);
                static_cast<LibRenderer*>(g_renderer)->append_node(static_cast<LibCallbackTransform*>(unk5e4), -1);
                state = 2;
            }
            else
            {
                state = 3;
            }

            break;
        }

        state = 3;
        // fall through
    case 3:
        if (unk5f5_3)
        {
            player->unk3a0->func_001E8E00(player->unk3ac | 0x3A0000, 7, 0.0f, 0.0f, 0.0f, 1.0f, -1.0f);
            FieldClass1539C0* callback = new (0) FieldClass1539C0;
            callback->owner = this;
            field_set_finish(player->unk3a0, callback, 1);
            state = 4;
        }
        else
        {
            state = 5;
        }

        if (unk5ac & 8)
        {
            reinterpret_cast<FieldClass1516A0*>(g_field_context_ref->context->unk38)->func_0021DC60(unk5b4, (unk5b0 << 8) | 2);
            unk5f5_2 = 1;
        }
        else
        {
            unk5f5_2 = 0;
        }

        unk5e0 = 0;
        break;
    case 5:
        if (unk5f5_3)
        {
            player->func_00202580();
            player->func_00200110(0);
            FieldClass155690* sound = new (0) FieldClass155690;
            func_0027A550(reinterpret_cast<FieldState2A550*>(sound), -1, reinterpret_cast<const FieldSource2A550*>(player), 0, 0x14B, 0x7F, 0, 0);
            reinterpret_cast<FieldClass1557B0*>(g_field_context_ref->context->unk58)->append_node(sound, -1);
        }

        unk5c0 = 5.0f;
        state = 6;
        break;
    case 6:
        if (!(unk5c0 <= 0.0f))
        {
            unk5c0 -= g_frame_ticks;
            break;
        }

        if (!unk5f5_2)
        {
            context->unk38->unk4c8_0 = 0;
        }

        state = 7;
        unk4b5_6 = 0;
        break;
    case 7:
        unk5e0 = 0;
        unk5e4 = 0;

        if (unk5ec < 0)
        {
            if (unk5f0 >= 0)
            {
                lib_release_resource_slot(g_field_runtime, unk5f0);
                unk5f0 = -1;
            }

            unk5bc = 0.0f;

            FieldVec4B turn;
            FieldVec4B orientation;

            lib_quaternion_from_axis_angle(&turn, reinterpret_cast<const LibVector4*>(&FieldVec4A(-1.0f, 0.0f, 0.0f, 1.6493361f)));
            turn = scale_vector(multiply_rotations(turn, unk5d0), 0.5f);
            lib_quaternion_slerp_async(&orientation, &unk5d0, &turn, unk5bc);
            unk5c4->set_orientation(reinterpret_cast<const LibVector4*>(&orientation));
            state = 0;
            unk5f5_0 = 0;
            unk5f5_1 = 0;
        }

        break;
    }
}
#pragma pop

/**
 * @brief Store a new Fol amount, limited to 0 through 99999999, when the record checksum is valid, and reseal it.
 * @param record Checked resident record.
 * @param value Fol to store.
 */
static inline void set_checked_fol(ResidentCheckedRecord* record, s32 value)
{
    u16 checksum = record->checksum;

    if (checksum == lib_compute_checksum(record->checksum_seed, record->unk26, (u8*)&record->checksum - record->unk26))
    {
        value += 40597;
        value = clamp(value, 40597, 100040596);
        value -= 40597;
        record->encoded_fol = value ^ 0x7CE3C7F7;
        record->checksum_seed = resident_next_random_word();
        record->checksum = lib_compute_checksum(record->checksum_seed, record->unk26, (u8*)&record->checksum - record->unk26);
    }
}

/**
 * @brief Finish the actor's event: hold the field, start its countdown and sound, then pay out its Fol reward or run
 * its reward script, and set its event flag.
 * @param actor Event actor.
 * @param short_wait Nonzero waits 20 ticks before finishing.
 */
extern "C" void func_00256C20(FieldClass1539D0* actor, u8 short_wait)
{
    g_field_context_ref->context->unk38->unk4c8_0 = 1;
    actor->unk5bc = 0.0f;
    actor->unk5f5_0 = 1;
    actor->unk5f5_1 = 1;
    actor->unk5f5_3 = short_wait;
    actor->state = 0;

    if (actor->unk5f5_3)
    {
        actor->unk5e8 = 20.0f;
    }
    else
    {
        actor->unk5e8 = 0.0f;
    }

    FieldClass155690* sound = new (0) FieldClass155690;
    func_0027A550(reinterpret_cast<FieldState2A550*>(sound), -1, reinterpret_cast<const FieldSource2A550*>(actor), 0,
                  0x25D, 0x7F, 0, 0);
    reinterpret_cast<FieldClass1557B0*>(g_field_context_ref->context->unk58)->append_node(sound, -1);
    FieldScriptObject151D40* script = reinterpret_cast<FieldScriptObject151D40*>(g_field_context_ref->context->unk38);
    actor->unk5ec = 0;

    if (actor->unk5ac & 0x20)
    {
        ResidentCheckedRecord* record = reinterpret_cast<ResidentCheckedRecord*>(
            resident_find_entry(resident_get_entry_table(resident_get_system()), 1));
        u16 checksum = record->checksum;
        u32 fol;

        if (checksum != lib_compute_checksum(record->checksum_seed, record->unk26,
                                             (u8*)&record->checksum - record->unk26))
        {
            fol = 0;
        }
        else
        {
            fol = record->encoded_fol ^ 0x7CE3C7F7;
        }

        set_checked_fol(record, actor->unk5a8 + fol);
    }
    else if (actor->unk5a8)
    {
        actor->unk5ec = func_00217320(script, actor->unk5a8, 1);
    }

    if (actor->unk5ec >= 0 && actor->unk5b8 >= 0)
    {
        FieldNameSection* section =
            (FieldNameSection*)resident_find_entry(resident_get_entry_table(resident_get_system()), 4);
        s32 index = actor->unk5b8;

        if (index < 0x800)
        {
            section->event_flags[index / 8] |= static_cast<u8>(1 << (index % 8));
        }
    }
}



// TODO: func_00257230 inlines this but it keeps its out-of-line copy, which only auto-inlining gives here; I don't
// know what the original did.
#pragma push
#pragma auto_inline on
/**
 * @brief Test the actor's event flag.
 * @return True when flag 0x10 is set or the event flag at offset 0x5B8 is set.
 */
bool FieldClass1539D0::func_00257060()
{
    if (unk5ac & 0x10)
    {
        return true;
    }

    FieldNameSection* section =
        (FieldNameSection*)resident_find_entry(resident_get_entry_table(resident_get_system()), 4);
    s32 index = unk5b8;
    s32 result;

    if (index >= 0x800)
    {
        result = 0;
    }
    else
    {
        result = (section->event_flags[index / 8] & (1 << (index % 8))) != 0;
    }

    return result != 0;
}
#pragma pop

/**
 * @brief Run the grandparent handler, then reload the actor resource.
 * @return Zero when the grandparent handler fails, otherwise one.
 */
s32 FieldClass1539D0::func_00205140()
{
    if (!FieldClass153330::func_00205140())
    {
        return 0;
    }

    func_00204A10(unk74);
    return 1;
}

/**
 * @brief Run the base reset, then drop the named entry and clear state bit 1.
 * @param value Release mode; the release ring passes zero.
 */
void FieldClass1539D0::func_00204E40(s32 value)
{
    FieldClass153400::func_00204E40(value);
    unk5c4 = 0;
    unk5f5_1 = 0;
}

/** @brief Run the base update, then take the attached object's draw bytes. */
void FieldClass1539D0::func_00204210()
{
    FieldClass151510::func_00204210();
    u8* group = *reinterpret_cast<u8**>(unkA8);
    func_002485B0(unk80, group + 0x30, group, 0.9f);
    unk58e = static_cast<FieldNameRecord24BE00*>(unk448)->unk08;
    unk58f = static_cast<FieldNameRecord24BE00*>(unk448)->unk09;
}

// TODO: Only level 4 reads the quaternions' components straight off the stack like the game does.
#pragma push
#pragma optimization_level 4
/** @brief Once the event flag is set, turn the named entry from its saved orientation. */
void FieldClass1539D0::func_00257230()
{
    if (func_00257060() && !unk5f5_1)
    {
        FieldVec4B turn;
        FieldVec4B orientation;
        LibVector4 axis;

        axis.x = -1.0f;
        axis.y = 0.0f;
        axis.z = 0.0f;
        axis.w = 1.6493361f;
        lib_quaternion_from_axis_angle(&turn, &axis);
        turn = scale_vector(multiply_rotations(turn, unk5d0), 0.5f);

        lib_quaternion_slerp_async(&orientation, &unk5d0, &turn, 1.0f);
        unk5c4->set_orientation(reinterpret_cast<const LibVector4*>(&orientation));
        unk5f5_1 = 1;
    }
}
#pragma pop

/**
 * @brief Run the base handler, then rebind the scene and find the named entry.
 * @param other Passed to the base handler.
 * @return One when the base handler and the lookup succeed, otherwise zero.
 */
s32 FieldClass1539D0::func_00204480(void* other)
{
    if (!FieldClass151510::func_00204480(other))
    {
        return 0;
    }

    if (unkA8)
    {
        func_0045B110(unkA8, static_cast<LibScene*>(unk7c));
    }

    unk5c4 = static_cast<LibOrientedTransform*>(lib_find_named_entry(static_cast<LibEntryManager*>(unk7c), D_31AAA8));

    if (!unk5c4)
    {
        return 0;
    }

    unk5d0 = reinterpret_cast<const FieldVec4B&>(unk5c4->orientation);
    func_00257230();
    return 1;
}

/**
 * @brief Run the base handler, then find the named entry and take its orientation.
 * @param key Passed to the base handler.
 * @return One when the base handler and the lookup succeed, otherwise zero.
 */
s32 FieldClass1539D0::func_00204A10(s32 key)
{
    if (!FieldClass152430::func_00204A10(key))
    {
        return 0;
    }

    unk5c4 = static_cast<LibOrientedTransform*>(lib_find_named_entry(static_cast<LibEntryManager*>(unk7c), D_31AAA8));

    if (!unk5c4)
    {
        return 0;
    }

    unk5d0 = reinterpret_cast<const FieldVec4B&>(unk5c4->orientation);
    func_00257230();
    return 1;
}

// TODO: The game calls the member destructors here instead of inlining them, which only an inline depth of one
// reproduces; I don't know what the original did here.
#pragma push
#pragma inline_depth(1)
/** @brief Destroy the window. */
FieldClass1538D0::~FieldClass1538D0()
{
}
#pragma pop

/**
 * @brief Test whether an actor has a model and attachment and is not hidden.
 * @param actor Actor to test.
 * @return True when it does.
 */
static inline bool actor_has_model(const FieldClass1539D0* actor)
{
    if (!actor->unk80 || !actor->unk448 || actor->unk8c_5)
    {
        return false;
    }

    return true;
}

/**
 * @brief Test whether the actor can be used.
 * @return True when the base test passes, the actor has a model and attachment, and the named entry exists.
 */
bool FieldClass1539D0::func_00204420()
{
    if (!FieldClass150F90::func_00204420())
    {
        return false;
    }

    if (!actor_has_model(this))
    {
        return false;
    }

    return unk5c4 != 0;
}

/**
 * @brief Run the base handler.
 * @param enable Passed to the base handler.
 * @param update Passed to the base handler.
 */
void FieldClass1539D0::func_00204370(u8 enable, s32 update)
{
    FieldClass150F90::func_00204370(enable, update);
}
