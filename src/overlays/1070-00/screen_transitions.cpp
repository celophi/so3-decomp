#include "include_asm.h"
#include "overlays/1070-00/text_00234310.h"
#include "overlays/1070-00/text_00284BF0.h"
#include "overlays/1067-00/grid_effect.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/lib/grid_emitter.h"
#include "main/resident_data.h"
#include "overlays/lib/renderer.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/1067-00/follow_camera.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/1067-00/buffer_slots.h"
#include "overlays/1067-00/field_frame.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/lib/vector_inlines.h"
#include "vu0.h"
#include "overlays/1067-00/script_windows.h"
#include "overlays/1067-00/field_settings.h"
#include "overlays/lib/indicators.h"
#include "overlays/lib/marker.h"
#include "overlays/lib/string_label.h"
#include "overlays/lib/camera_context.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/lib/moving_widget_inlines.h"
#include "overlays/lib/widget_aggregate_inlines.h"
#include "overlays/lib/message_window_inlines.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "overlays/lib/marker_widget_inlines.h"
#include "overlays/lib/selection_box_inlines.h"
#include "overlays/lib/movement_widget_inlines.h"
#include "overlays/lib/string_label_inlines.h"
#include "overlays/lib/resource_widget_inlines.h"
#include "overlays/lib/label_widgets.h"
#include "overlays/lib/message_window.h"
#include "overlays/1067-00/event_shapes.h"
#include "overlays/lib/save_data.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "angle.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/1067-00/screen_transitions.h"
#include "ee.h"
#include "overlays/lib/image_capture.h"
#include "overlays/1067-00/field_packet.h"
#include "overlays/lib/clip_region.h"
#include "overlays/lib/transitions.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/lib/color_fade.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/1067-00/menu_camera.h"
#include "overlays/1067-00/script_party_commands.h"
#include "overlays/1067-00/event_actor.h"
#include "overlays/1067-00/status_damage.h"
#include "main/utility.h"
#include "overlays/lib/character_record.h"
#include "overlays/lib/code_widgets.h"
#include "overlays/lib/game_state.h"
#include "overlays/lib/item_allocation.h"
#include "overlays/lib/character.h"
#include "overlays/1067-00/script_field_commands.h"
#include "overlays/1067-00/field_transition.h"
#include "overlays/1067-00/height_map_object.h"
#include "overlays/1067-00/idle_command_list.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/1067-00/field_shapes.h"
#include "overlays/lib/link_system.h"
#include "overlays/lib/light_list.h"
#include "overlays/lib/scene.h"
#include "overlays/lib/model.h"
#include "main/sound.h"
#include "overlays/1067-00/field_loader_storage.h"
#include "overlays/1067-00/named_actor_inlines.h"
#include "overlays/lib/depth_of_field.h"
#include "sdk/main/libc_guess_0013C948.h"
#include "main/entry_table.h"
#include "main/system.h"
#include "sdk/main/libc_guess_0013CD50.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/1067-00/camera_motion.h"
#include "overlays/1067-00/player_actor.h"
#include "overlays/1067-00/script_inventor_commands.h"
#include "overlays/1067-00/named_actor.h"
#include "overlays/lib/sound_effects.h"
#include "overlays/lib/system_settings.h"
#include "overlays/1067-00/field_script.h"
#include "overlays/1067-00/paired_actors.h"
#include "overlays/lib/panel.h"
#include "overlays/lib/movie_player.h"

extern FieldContextRef* D_001B64B0;

void func_123020(void* owner, void* object);

/** Partial receiver with a flag and owner pointer used by func_0023D5F0. */
struct FieldOptionalOwnerC4
{
    u8 unk00[0x64];
    u8 unk64;
    u8 unk65[0x5F];
    void* owner;
};

/** Partial receiver with the table index byte at offset 0xF1. */
struct FieldSlotIndexF1
{
    u8 unk00[0xF1];
    u8 unkf1;
};

void func_4EABF0(void);

/** Minimal observed prefix containing the two byte fields copied here. */
struct FieldByteCopyF0
{
    u8 unk00[0x60];
    u8 unk60;
    u8 unk61[0x8F];
    u8 unkf0;
};

/** Minimal observed prefix containing the two byte fields copied here. */
struct FieldByteCopy94
{
    u8 unk00[0x60];
    u8 unk60;
    u8 unk61[0x33];
    u8 unk94;
};

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/screen_transitions", func_0023C410);

s32 func_0023C4E0(void* object)
{
    return 3;
}

void func_0023C4F0(void* object)
{
    FieldByteCopyF0* state = (FieldByteCopyF0*)object;

    state->unk60 = state->unkf0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/screen_transitions", func_0023C500);

void func_0023C5D0(void)
{
    func_4EABF0();
}

/**
 * @brief Clear the context's observed receiver pointer when it matches object.
 * @param object Receiver to compare with the pointer at context offset 0x5B8.
 */
void func_0023C5F0(void* object)
{
    FieldContext38* state = D_001B64B0->context->unk38;

    if (object == state->unk5b8)
    {
        state->unk5b8 = 0;
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/screen_transitions", func_0023C620);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/screen_transitions", func_0023C790);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/screen_transitions", func_0023CDB0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/screen_transitions", func_0023D190);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/screen_transitions", reset__22FieldTextureTransitionFv);

// TODO: the file this function came from was built with other compiler settings than the rest of this unit.
#pragma push
#pragma inline_depth(6)
// TODO: the file this function came from was built with other compiler settings than the rest of this unit.
#pragma push
#pragma inline_depth(6)
#pragma push
#pragma inline_depth(6)
/** @brief Clear the attached objects and the buffer. */
FieldTextureTransition::FieldTextureTransition()
{
    type_id = 0x400A;
    draw_bucket_default = 10;
    LibVector4 origin;
    origin.w = 1.0f;
    origin.x = 0.0f;
    origin.y = 0.0f;
    origin.z = g_screen_overlay_depth;
    set_translation_vector(&origin);
    capture_state = 0;
    buffer = 0;

    for (s32 i = 0; i < 16; i++)
    {
        captures[i] = 0;
    }

    capture_draw_bucket = 8;
    FlushCache(0);
}
#pragma pop
#pragma pop
#pragma pop

bool func_0023D480(const FieldSlotObject* object)
{
    if ((object->unkf3 == 1 || object->unkf3 == 2) && object->unkf2 == 0)
    {
        return true;
    }

    if (!(object->unka4 < object->unka8))
    {
        return false;
    }
    else
    {
        return true;
    }
}

void func_0023D4E0(void)
{
    func_4EABF0();
}

/** GIF A+D packet with the transition's texture, blend, test and depth buffer state. */
struct FieldTransitionStatePacket
{
    GsGifTag tag;
    GsRegisterValue registers[7];
};

/**
 * @brief Add the drawing state packet to the transition's packet: TEXFLUSH, TEXCLUT, TEX1_2, ALPHA_2, TEST_2, TEXA
 * and the display's depth buffer as ZBUF_2.
 */
void FieldColorTransition::add_drawing_state()
{
    FieldTransitionStatePacket* state =
        reinterpret_cast<FieldTransitionStatePacket*>(resident_packet_reserve(packet, 8));

    if (state == 0)
    {
        return;
    }

    state->tag.tag = GIF_TAG_NREG(1) | GIF_TAG_EOP | 7;
    state->tag.registers = 0;
    state->tag.fields.register0 = GIF_REGISTER_AD;
    state->registers[0].data = 1;
    state->registers[0].address = GS_REGISTER_TEXFLUSH;
    state->registers[1].data = 4;
    state->registers[1].address = GS_REGISTER_TEXCLUT;
    state->registers[2].data = 0x61;
    state->registers[2].address = GS_REGISTER_TEX1_2;
    state->registers[3].data = 0x44;
    state->registers[3].address = GS_REGISTER_ALPHA_2;
    state->registers[4].data = 0x5000D;
    state->registers[4].address = GS_REGISTER_TEST_2;
    state->registers[5].data = 0x8000008080ULL;
    state->registers[5].address = GS_REGISTER_TEXA;
    state->registers[6].data = g_display->get_depth_buffer(0);
    state->registers[6].address = GS_REGISTER_ZBUF_2;
    resident_packet_align_cursor(packet, reinterpret_cast<u8*>(state + 1));
}

/**
 * @brief Set the receiver flag and forward its optional adjusted pointer.
 * @param object Receiver containing the flag and helper owner fields.
 */
void func_0023D5F0(FieldOptionalOwnerC4* object)
{
    object->unk64 = 1;
    void* adjusted = object;

    if (object != 0)
    {
        adjusted = (u8*)adjusted + 0x90;
    }

    func_123020(object->owner, adjusted);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/screen_transitions", func_0023D630);

/** Clear the indexed context slot when it still points to this receiver. */
void func_0023DDC0(void* object)
{
    FieldSlotIndexF1* receiver = (FieldSlotIndexF1*)object;
    FieldContext38* state = D_001B64B0->context->unk38;
    u8 index = receiver->unkf1;

    if (object == state->unk598[index])
    {
        state->unk598[index] = 0;
    }
}

/**
 * @brief Blend the colour for the time so far and advance the transition; once it is over, restart a two-way
 * transition or destroy a finished one.
 */
void FieldColorTransition::update()
{
    if (g_field_context_ref->context->state_flags.battle_starting)
    {
        destroy();
        return;
    }

    color = 0;

    if (duration == 0.0)
    {
        color = end_color;
    }
    else
    {
        for (s32 shift = 0; shift < 32; shift += 8)
        {
            s32 from = (start_color >> shift) & 0xFF;
            s32 to = (end_color >> shift) & 0xFF;
            color |= (s32)(from + elapsed * (to - from) / duration) << shift;
        }
    }

    if (elapsed < duration)
    {
        float step = fixed_step ? 1.0f : g_frame_ticks;

        if (start_delay > 0.0f)
        {
            start_delay -= step;
        }
        else
        {
            elapsed += step;
        }
    }
    else if ((mode == TRANSITION_STRIP || mode == TRANSITION_FAN) && !done)
    {
        done = 1;
        elapsed = 0.0f;
        color = start_color;
    }
    else if ((end_color & 0xFF000000) != 0x80000000)
    {
        destroy();
        return;
    }
}

// TODO: the file this function came from was built with other compiler settings than the rest of this unit.
#pragma push
#pragma inline_depth(6)
/**
 * @brief Start the transition.
 * @param from_color Start colour.
 * @param to_color End colour; an alpha of 0x80 keeps the transition on screen once it is over.
 * @param duration Time the transition runs for.
 * @param mode TRANSITION_* shape.
 * @param blend Blend mode index (0 to 2 pick ALPHA_2 entries 2, 7 and 1).
 * @param angle Strip rotation, or the fan centre's horizontal offset.
 * @param offset_y The fan centre's vertical offset.
 * @return Always 1.
 */
s32 FieldColorTransition::start(u32 from_color, u32 to_color, float duration, s8 mode, u32 blend, float angle, float offset_y)
{
    color = from_color;
    this->duration = duration;
    this->mode = mode;
    this->angle = angle;
    this->offset_y = offset_y;
    done = 0;
    elapsed = 0.0f;
    depth = g_screen_overlay_depth - 0x3F;
    draw_bucket_default = 9;
    elapsed = 0.0f;
    blend_mode = blend;
    color = from_color;
    start_color = from_color;
    end_color = to_color;

    if (this->mode == TRANSITION_STRIP)
    {
        this->duration /= 2.0f;
        float corner_angle = 2.3561945f + this->angle;

        for (s32 i = 0; i < 4; i++)
        {
            corners[i].x = (s32)(1.5f * (0.75f * rect.width) * lib_cosine(corner_angle));
            corners[i].y = (s32)(1.5f * (0.75f * rect.height) * -lib_sine(corner_angle));
            corner_angle += 1.5707964f;
        }
    }

    start_delay = 5.0f;
    return 1;
}
#pragma pop

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/screen_transitions", func_0023E220);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/screen_transitions", func_0023E2B0);

// TODO: the file this function came from was built with other compiler settings than the rest of this unit.
#pragma push
#pragma inline_depth(6)
/** @brief Clear the timers and mode, cover the whole screen and allocate the packet. */
void FieldColorTransition::reset()
{
    color = 0;
    elapsed = 0.0f;
    mode = 0;
    draw_bucket_default = 9;
    s32 half_width = g_display->display_area.width / 2;
    s32 half_height = g_display->display_area.height / 2;
    rect.y = 0;
    rect.x = 0;
    rect.width = half_width + half_width;
    rect.height = half_height + half_height;
    depth = g_screen_overlay_depth - 0x3F;
    allocate_packet();
}
#pragma pop

#pragma push
#pragma inline_depth(6)
/** @brief Clear the rectangle and corner points, reset the transition and place it at the screen depth. */
FieldColorTransition::FieldColorTransition()
{
    build_pass = 1;
    draw_flags = 0x400;
    type_id = 0x4004;
    start_delay = 0.0f;
    index = 0;
    reset();
    LibVector4 origin;
    origin.x = 0.0f;
    origin.w = 1.0f;
    origin.y = 0.0f;
    origin.z = g_screen_overlay_depth;
    set_translation_vector(&origin);
    fixed_step = 0;
    FlushCache(0);
}
#pragma pop

/** One 64-pixel strip of a screen capture, allocated from the field heap; vtable 0x152560. */
class FieldScreenStrip : public LibImageCapture
{
public:
    /** @brief Set the capture's type. */
    FieldScreenStrip()
    {
        type_id = 0x400D;
    }

    /**
     * @brief Allocate storage from the field heap.
     * @param size Size in bytes.
     * @return Storage.
     */
    static void* operator new(u32 size);

    /**
     * @brief Release storage through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);

    virtual ~FieldScreenStrip();

    u8 unk210[0x10];
};

/** @brief Destroy the capture. */
FieldScreenStrip::~FieldScreenStrip()
{
}

void func_0023E5D0(void* object)
{
    FieldByteCopy94* state = (FieldByteCopy94*)object;

    state->unk60 = state->unk94;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/screen_transitions", func_0023E5E0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/screen_transitions", func_0023E610);
