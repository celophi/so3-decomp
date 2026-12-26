#ifndef SO3_OVERLAYS_3454_00_BATTLE_PACKETS_H
#define SO3_OVERLAYS_3454_00_BATTLE_PACKETS_H

#include "types.h"
#include "overlays/lib/clip_region.h"
#include "overlays/lib/transitions.h"

class BattleActor;
struct Battle20EB20Object7;

class LibImageCapture;
struct Battle1F8560Display;

/** Transform owner with one packet buffer that is told when its transfer has finished, with vtable D_15C080 in main data. */
class BattleStencilClear : public LibTransformOwner, public DmaSubmission
{
public:
    /** @brief Allocate the packet. */
    BattleStencilClear();

    virtual ~BattleStencilClear();

    /** @brief Queue the packet for its transfer. */
    virtual void render();

    /** @brief Draw in bucket zero. */
    virtual void set_default_draw_bucket();

    /**
     * @brief Return a bounding sphere large enough to never be culled.
     * @return Bounding sphere.
     */
    virtual const LibVector4* get_bounding_sphere();

    /**
     * @brief Build the packet that clears the depth of the drawing area, when the frame buffer has changed.
     * @param matrix Object matrix; unused.
     * @param context Caller context; unused.
     */
    virtual void build_packet(const void* matrix, void* context);

    /**
     * @brief Start the transfer of the packet.
     * @param channel DMA channel; unused.
     */
    virtual void submit_dma(u32 channel);

    /**
     * @brief Finish the packet.
     * @param channel DMA channel; unused.
     */
    virtual void complete_dma(u32 channel);

    Battle1F8560Display* display;
    LibPacketBuffer* packet;
    u32 packet_size;
    u32 packet_address;
    u8 unka4[0x4];
    s64 frame;
};

/** Transform owner that builds its packet in one of two buffers, with vtable D_15C350 in main data. */
class BattleScreenPass : public LibTransformOwner
{
public:
    /** @brief Take the drawing area of the battle and start without packets. */
    BattleScreenPass();

    /** @brief Delete both packet buffers, then destroy the object. */
    virtual ~BattleScreenPass();

    virtual void build_packet(const void* matrix, void* context);

    /** @brief Nothing to do here. */
    virtual void begin_packet(ResidentPacket* packet);

    /** @brief Nothing to do here. */
    virtual void end_packet(ResidentPacket* packet);

    LibPacketBuffer* packets[2];
    s32 viewport_left;
    s32 viewport_top;
    s32 viewport_right;
    s32 viewport_bottom;
    float area_scale_x;
    float area_scale_y;
    float viewport_width;
    float viewport_height;
    float opacity;
    u8 is_first_packet_ready;
    u8 is_second_packet_ready;
    u8 is_packet_ready;
    u8 fill_index;
    u8 packet_index;
    u8 unkc1[0xF];
};

/** Packet object that starts its transfer itself, with vtable D_15C3D0 in main data. */
class BattleScreenDmaPass : public BattleScreenPass, public DmaSubmission
{
public:
    BattleScreenDmaPass()
    {
        build_pass = 0;
    }

    virtual ~BattleScreenDmaPass()
    {
    }

    /** @brief Queue the packet for its transfer. */
    virtual void render();

    virtual void begin_packet(ResidentPacket* packet);

    virtual void end_packet(ResidentPacket* packet);

    /**
     * @brief Finish the packet.
     * @param channel DMA channel; unused.
     */
    virtual void complete_dma(u32 channel);

    /**
     * @brief Start the transfer of the packet built last.
     * @param channel DMA channel; unused.
     */
    virtual void submit_dma(u32 channel);

    s32 packet_sizes[2];
    s32 packet_addresses[2];
};

/** Packet object that is told when its transfer has finished, with vtable D_15C470 in main data. */
class BattleScreenCallbackPass : public BattleScreenPass, public LibDmaCallbacks
{
public:
    BattleScreenCallbackPass();

    // TODO: this second constructor is a guess; the game has one copy out of line and inlines it in most derived classes.
    /**
     * @brief Construct the base of a packet object.
     * @param pass Pass that builds the packet.
     */
    BattleScreenCallbackPass(u8 pass)
    {
        build_pass = pass;
    }

    virtual ~BattleScreenCallbackPass()
    {
    }

    /** @brief Submit the packet built last. */
    virtual void render();

    /**
     * @brief Finish the packet.
     * @param value Notification value; unused.
     */
    virtual void on_packet_complete(u32 value);
};

/** Packet object with vtable D_15BF60 in main data. */
class BattleVersusResult : public BattleScreenCallbackPass
{
public:
    /** @brief Set up the packets and the values that the object draws. */
    BattleVersusResult();

    virtual ~BattleVersusResult();

    virtual void update();

    /** @brief Draw in bucket 9. */
    virtual void set_default_draw_bucket();

    u8 step;
    u8 texture_step;
    s8 texture_retry_count;
    u8 pade3[0x5];
    void* texture_allocation;
    u8 padec[0x4];
    s64 sprite_tag;
    s64 unkf8;
    s32 result_kind;
    s32 image_index;
    float offset_x;
    float offset_y;
    float scale_x;
    float scale_y;
    float slide_x;
    u32 second_color;
    u8 is_closing;
    u8 is_texture_ready;
    u8 shows_winner;
    u8 pad123[0xD];
};

/** Packet object with vtable D_15BFF0 in main data. */
class BattleVersusStart : public BattleScreenCallbackPass
{
public:
    BattleVersusStart() : BattleScreenCallbackPass(1)
    {
        type_id = 0x4016;
        step = 0;
        unke1 = 0;
        unke2 = 0;
        unke3 = 0;
        opacity = 0.0f;
        is_closing = 0;
    }

    virtual ~BattleVersusStart();

    virtual void update();

    /** @brief Draw in bucket 9. */
    virtual void set_default_draw_bucket();

    u8 step;
    u8 unke1;
    u8 unke2;
    u8 unke3;
    u8 unke4[0x4];
    u8 sprite_tag[20];
    s32 offset_x;
    float offset_y;
    float scale;
    u8 elapsed[0x4];
    u8 is_closing;
};

/** Packet object with vtable D_15C1A0 in main data. */
class BattleVersusTimer : public BattleScreenCallbackPass
{
public:
    /** @brief Set up the packets and the values that the object draws. */
    BattleVersusTimer();

    virtual ~BattleVersusTimer();

    virtual void update();

    /** @brief Draw in bucket 9. */
    virtual void set_default_draw_bucket();

    u8 step;
    s8 unke1;
    s8 unke2;
    s8 unke3;
    u8 pade4[0x4];
    u8 sprite_tag[16];
    u8 shaded_quad_tag[16];
    float x;
    float y;
    float slide_x;
    s8 has_ticked;
    u8 unk115[0xB];
};

/** Packet object with vtable D_15C230 in main data. */
class BattleHitCounter : public BattleScreenCallbackPass
{
public:
    /** @brief Set up the packets and the values that the object draws. */
    BattleHitCounter();

    virtual ~BattleHitCounter();

    virtual void update();

    /** @brief Draw in bucket 6. */
    virtual void set_default_draw_bucket();

    u8 step;
    s8 unke1;
    s8 unke2;
    s8 unke3;
    float x;
    float y;
    float slide_x;
    u8 padf0[0x4];
    float digit_scale;
    u8 padf8[0x4];
    float time_left;
    u8 pad100[0x20];
    s32 hit_count;
    s32 previous_hit_count;
    u8 pad128[0x8];
    u8 sprite_tag[16];
    u8 shaded_quad_tag[16];
    s8 is_closing;
    u8 has_flashed[0x3];
    s8 keeps_longer;
    u8 unk155[0xB];
};

/** Packet object with vtable D_15C2C0 in main data. */
class BattleCooldownIcons : public BattleScreenCallbackPass
{
public:
    /** @brief Set up the packets and the values that the object draws. */
    BattleCooldownIcons();

    virtual ~BattleCooldownIcons();

    virtual void update();

    /** @brief Draw in bucket 9. */
    virtual void set_default_draw_bucket();

    u8 unke0;
    u8 pade1[0x17];
    float slide_x;
    float slide_y;
    float overlay_opacity;
    float pulse_time;
    float times_left[3];
    s32 pulse_step;
    s32 blink_frames;
    u8 is_closing;
    u8 unk11d[0x3];
};

/** Packet object with vtable D_15C5A0 in main data. */
class BattleRadar : public BattleScreenCallbackPass
{
public:
    /** @brief Set up the packets and the values that the object draws. */
    BattleRadar();

    virtual ~BattleRadar();

    virtual void update();

    /** @brief Draw in bucket 9. */
    virtual void set_default_draw_bucket();

    s32 step;
    s32 start_time;
    s32 unke8;
    s32 unkec;
    float glow_phase;
    float map_width;
    float map_height;
    float stage_width;
    float stage_depth;
    float stage_min_x;
    float stage_max_z;
    float slide;
    float unk110;
    float right_offset;
    float unk118;
    BattleActor* highlighted_actor;
    s8 highlighted_sides;
    s8 is_closing;
    u8 pad122[0xE];
};

/** Packet object with vtable D_15C630 in main data. */
class BattleDistancePanel : public BattleScreenCallbackPass
{
public:
    /** @brief Set up the packets and the values that the object draws. */
#ifdef SO3_BATTLE_3253
    BattleDistancePanel();
#else
    BattleDistancePanel(s32 index);
#endif

    virtual ~BattleDistancePanel();

    virtual void update();

    /** @brief Draw in bucket 9. */
    virtual void set_default_draw_bucket();

#ifdef SO3_BATTLE_3253
    u8 step;
    u8 unke1;
    u8 start_time;
    u8 unke3;
#else
    s8 step;
    s8 unke1;
    s8 start_time;
    s8 unke3;
#endif
    s32 characters;
    s32 kernel;
    float slide_x;
#ifdef SO3_BATTLE_3253
    float slide_y;
#else
    float slide_y;
#endif
    float slide_speed;
    s32 unkf8;
    float x;
    float y;
    u8 pad104[0x4];
    u8 shaded_quad_tag[16];
    u8 sprite_tag[16];
#ifndef SO3_BATTLE_3253
    s8 player;
#endif
    s8 distance_state;
#ifdef SO3_BATTLE_3253
    u8 is_closing;
#else
    s8 is_closing;
#endif
#ifdef SO3_BATTLE_3253
    u8 unk12b[0x6];
#else
    u8 unk12b[0x5];
#endif
};

/** Packet object with vtable D_15C6C0 in main data. */
class BattleGameOver : public BattleScreenCallbackPass
{
public:
    /** @brief Set up the packets and the values that the object draws. */
    BattleGameOver();

    virtual ~BattleGameOver();

    virtual void update();

    /** @brief Draw in bucket 9. */
    virtual void set_default_draw_bucket();

    s8 step;
    s8 unke1;
    s8 unke2;
    s8 start_time;
    u8 pade4[0x4];
    s64 sprite_tag;
    s64 unkf0;
    float x;
    float y;
    float image_opacity;
    float text_opacity;
    u8 pad108[0x20];
    s32 voice;
    u8 is_ready;
    u8 is_texture_loaded[0x3];
};

/** Packet object with vtable D_15C750 in main data. */
class BattleBonusGauge : public BattleScreenCallbackPass
{
public:
    /** @brief Set up the packets and the values that the object draws. */
    BattleBonusGauge();

    virtual ~BattleBonusGauge();

    virtual void update();

    /** @brief Draw in bucket 6. */
    virtual void set_default_draw_bucket();

    u8 step[0x2418];
    s64 shaded_quad_tag;
    s64 unk2500;
    u8 flat_quad_tag[0x10];
    s64 sprite_tag;
    s64 unk2520;
    u8 full_glow[0x8];
    s32 blink_frames;
    u8 shown_amount[0xC];
    float rate_time;
    float rate_interval;
    u8 bar_phase[0x4];
    float empty_rate_phase;
    u8 bar_x[0x18];
    float slide_x;
    u8 slide_speed[0x4];
    float rate_x;
    float rate_y;
    float break_message_x;
    float break_message_y;
    float break_message_slide;
    u8 break_message_speed[0x4];
    float break_message_opacity;
    u8 break_message_time[0x4];
    float break_message_phase;
    u8 close_delay[0xC];
};

/** Packet object with vtable D_15C7E0 in main data. */
class BattleTargetSelector : public BattleScreenCallbackPass
{
public:
    /** @brief Set up the packets and the values that the object draws. */
    BattleTargetSelector(s32 index);

#ifdef SO3_BATTLE_3253
    /** @brief Set up the packets and the values that the object draws. */
    BattleTargetSelector();
#endif

    virtual ~BattleTargetSelector();

    virtual void update();

    /** @brief Draw in bucket 9. */
    virtual void set_default_draw_bucket();

    s8 is_active;
    u8 pade1[0x7];
    s64 shaded_quad_tag;
    s64 unkf0;
    u8 padf8[0x10];
    s64 sprite_tag;
    s64 unk110;
    u8 pad118[0x18];
    s32 selectable_targets[11];
    Battle20EB20Object7* self_target;
    LibListObject* name_text;
    LibListObject* hint_text;
    s32 range_marker;
    s32 chosen_targets;
    u8 pad170[0x28];
    s32 chosen_count;
    s32 mode_flags;
    s32 allowed_flags;
    s32 mode_index;
    u8 mode_count[0x4];
    s32 target_count;
    s32 selected_index;
    u8 cursor_count[0x4];
    float name_width;
    float name_slide_x;
    float unk1c0;
#ifdef SO3_BATTLE_3253
    u8 marker_radius[0x1A];
#else
    u8 marker_radius[0x1C];
#endif
    u8 result;
    u8 selection_kind[0x1];
    u8 selected_side;
    u8 needs_new_target[0x1];
    u8 selects_all;
    u8 is_mode_fixed[0x1];
    u8 steps_forward;
    u8 skips_single_side;
    u8 selects_self;
#ifdef SO3_BATTLE_3253
    u8 has_no_target[0x109];
#else
    u8 has_no_target[0xF7];
#endif
};

/** Packet object with vtable D_15C110 in main data. */
class BattleNoticePanel : public BattleScreenCallbackPass
{
public:
    /** @brief Set up the packets and the values that the object draws. */
    BattleNoticePanel();

    virtual ~BattleNoticePanel();

    virtual void update();

    /** @brief Draw in bucket 9. */
    virtual void set_default_draw_bucket();

    u8 unke0[0x18C];
    LibListObject* text;
    u8 shaded_quad_tag[0x40];
};

/** Packet object with vtable D_15C500 in main data. */
class BattleMemberPanels : public BattleScreenDmaPass
{
public:
    /** @brief Set up the packets and the values that the object draws. */
    BattleMemberPanels();

    virtual ~BattleMemberPanels();

    virtual void update();

    /** @brief Draw in bucket 9. */
    virtual void set_default_draw_bucket();

    u8 unkf0[0x14];
    s8 is_closing;
#ifdef SO3_BATTLE_3253
    u8 unk105[0x15B];
#else
    u8 unk105[0x16B];
#endif
};

/** Drawing area of the display. */
struct Battle3DB590Area
{
    u8 unk00[0xC];
    s16 width;
    s16 height;
    s16 pixel_format;
};

struct Battle3DB590Display
{
    u8 unk00[0x3C60];
    Battle3DB590Area area;
};

/** Object that copies a part of the display, scaled to 64 by 96 pixels, into a buffer, with vtable D_170CA0 in main data. */
class BattleScreenCapture : public LibTransformOwner, public LibDmaCallbacks
{
public:
    /**
     * @brief Allocate the packet, the pixels and the capture, and register this object and the capture for drawing.
     * @param display Display to copy from.
     * @param delay Frames to wait before the copy.
     */
    BattleScreenCapture(Battle3DB590Display* display, s32 delay);

    /** @brief Delete the packet and the buffer, then destroy the object. */
    virtual ~BattleScreenCapture();

    /** @brief Take the owned object off its list and destroy it, then queue this one for release. */
    virtual void destroy();

    virtual void render();

    /** @brief Draw in bucket 10. */
    virtual void set_default_draw_bucket();

    virtual void build_packet(const void* matrix, void* context);

    /**
     * @brief Finish the packet.
     * @param value Notification value; unused.
     */
    virtual void on_packet_complete(u32 value);

    Battle3DB590Display* display;
    LibPacketBuffer* packet;
    u8 unk9c[0xC];
    s64 unka8;
    s32 left;
    s32 top;
    s32 right;
    s32 bottom;
    s32 delay;
    s32 width;
    s32 height;
    LibImageCapture* capture;
    u8* pixels;
    u8 unkd4[0xC];
    FieldVec4A position;
    u8 follows_position;
    u8 unkf1[0x3];
    u32 address;
};

/** List object with 56 requests that is told when a packet has finished, with vtable D_15EA00 in main data. */
class BattleDataReadManager : public LibListObject, public LibDmaCallbacks
{
public:
    /**
     * @brief Construct the object without requests.
     * @param buffers Buffers the requests use.
     */
    BattleDataReadManager(struct BattleDecompressor* buffers);

    virtual ~BattleDataReadManager();

    /** @brief Move the requests on, one file at a time. */
    virtual void update();

    /**
     * @brief Clear the flag at 0x64A.
     * @param value Notification value; unused.
     */
    virtual void on_packet_complete(u32 value);

    u8 requests[0x620];
    struct BattleDecompressor* decompressor;
    s32 next_serial;
    s32 resource_request_id;
    s32 current_request;
    u8 request_kind;
    u8 is_paused;
    u8 is_reading;
#ifdef SO3_BATTLE_3253
    u8 request_count;
    u8 has_failed;
#endif
};

/** One entry of BattleWordPopups. */
struct BattleWordPopup
{
    BattleWordPopup()
    {
    }

    u8 unk00[0x40];
};

/** Packet object with vtable D_15E690 in main data. */
class BattleWordPopups : public BattleScreenCallbackPass
{
public:
    BattleWordPopups();

    virtual ~BattleWordPopups();

    virtual void update();

    /** @brief Draw in bucket 6. */
    virtual void set_default_draw_bucket();

    GsGifTag sprite_tag;
#ifdef SO3_BATTLE_3253
    BattleWordPopup popups[32];
#else
    BattleWordPopup popups[18];
    s32 random_color;
#endif
};

/** Packet object with vtable D_15E720 in main data. */
class BattleBonusAnnouncement : public BattleScreenCallbackPass
{
public:
    /** @brief Set up the packets and the values that the object draws. */
    BattleBonusAnnouncement();

    virtual ~BattleBonusAnnouncement();

    virtual void update();

    /** @brief Draw in bucket 10. */
    virtual void set_default_draw_bucket();

    u8 step;
    u8 unke1;
    u8 slide_step;
    u8 unke3;
    u8 unke4[0x4];
    s32 bonus_count;
    u8 unkec[0x4];
    s64 unkf0;
    s64 unkf8;
    u8 pad100[0x10];
    float left;
    float top;
    float slide_offset;
    u8 pad11c[0x8];
    float unk124;
    u8 unk128[0x4];
    float timer;
    s32 confirm_buttons;
    LibListObject* bonus_labels[4];
    LibListObject* prompt_label;
    u8 unk148[0x4];
    float pulse;
    float unk150;
    float unk154[8];
    float unk174[8];
    LibListObject* screen_fade;
};

/** Packet object with vtable D_15E7B0 in main data. */
class BattleEncounterBanner : public BattleScreenCallbackPass
{
public:
    /** @brief Set up the packets and the values that the object draws. */
    BattleEncounterBanner();

    virtual ~BattleEncounterBanner();

    virtual void update();

    /** @brief Draw in bucket 9. */
    virtual void set_default_draw_bucket();

    u8 step;
    u8 unke1;
    u8 unke2;
    u8 unke3;
    u8 unke4[0x2C];
    float line_opacity;
    u8 unk114[0x4];
    u8 is_finished;
    u8 is_counted;
    u8 image_index;
};

/** One entry of BattleDamageNumbers. */
struct BattleDamageNumber
{
    u8 step;
    u8 unk01[0x7F];
};

/** Packet object with vtable D_15E910 in main data. */
class BattleDamageNumbers : public BattleScreenCallbackPass
{
public:
    /** @brief Set up the packets and the values that the object draws. */
    BattleDamageNumbers();

    virtual ~BattleDamageNumbers();

    virtual void update();

    /** @brief Draw in bucket 6. */
    virtual void set_default_draw_bucket();

#ifdef SO3_BATTLE_3253
    BattleDamageNumber numbers[0x30];
#else
    BattleDamageNumber numbers[0x40];
#endif
    GsGifTag sprite_tag;
    s32 active_count;
};

/** Packet object with vtable D_15EAA0 in main data. */
class BattleDirectionArrows : public BattleScreenCallbackPass
{
public:
    /** @brief Set up the packets and the values that the object draws. */
    BattleDirectionArrows();

    virtual ~BattleDirectionArrows();

    virtual void update();

    /** @brief Draw in bucket 9. */
    virtual void set_default_draw_bucket();

    GsGifTag arrow_tag;
    GsGifTag label_tag;
    s32 color_time1;
    s32 color_time2;
    s32 color_time3;
    s32 color_time4;
    u8 is_color_falling1;
    u8 is_color_falling2;
    u8 is_color_falling3;
    u8 is_color_falling4;
    u8 blink_step;
    u8 blink_time;
    s16 label_brightness;
    u8 is_hidden;
    u8 unk119[0x3];
    u8 arrows[60];
};

/** Packet object with vtable D_15EB30 in main data. */
class BattleTargetCursor : public BattleScreenCallbackPass
{
public:
    /** @brief Set up the packets and the values that the object draws. */
    BattleTargetCursor();

    virtual ~BattleTargetCursor();

    virtual void update();

    /** @brief Draw in bucket 6. */
    virtual void set_default_draw_bucket();

    u8 cursor_step;
    u8 gauge_step;
    u8 unke2;
    u8 unke3;
    s32 owner;
    s32 target;
    u8 unkec[0x34];
    GsGifTag unk120;
    GsGifTag unk130;
    GsGifTag unk140;
    u8 unk150[0x4];
    s32 gauge_blink_time;
#ifndef SO3_BATTLE_3253
    s32 player_index;
#endif
    s32 color_time1;
    s32 color_time2;
    s32 color_time3;
    s32 color_time4;
    u8 is_color_falling1;
    u8 is_color_falling2;
    u8 is_color_falling3;
    u8 is_color_falling4;
    u8 unk170[0x4];
    s32 pulse;
    s32 unk178;
    s32 unk17c;
    s32 cursor_opacity;
    s32 gauge_opacity;
    u8 hides_gauge;
};

/** Packet object with vtable D_15EBC0 in main data. */
class BattleActorMarker : public BattleScreenCallbackPass
{
public:
    /** @brief Set up the packets and the values that the object draws. */
    BattleActorMarker();

    virtual ~BattleActorMarker();

    virtual void update();

    /** @brief Draw in bucket 9. */
    virtual void set_default_draw_bucket();

    u8 step;
    u8 timer;
    u8 unke2;
    u8 unke3;
    u8 unke4[0xC];
    GsGifTag sprite_tag;
    GsGifTag strip_tag;
    GsGifTag image_tag;
    s32 color_time1;
    s32 color_time2;
    s32 color_time3;
    s32 color_time4;
    u8 is_color_falling1;
    u8 is_color_falling2;
    u8 is_color_falling3;
    u8 is_color_falling4;
    u8 unk134[0x1C];
};

/** Packet object with vtable D_15EC50 in main data. */
class BattleTechniqueName : public BattleScreenCallbackPass
{
public:
    /** @brief Set up the packets and the values that the object draws. */
    BattleTechniqueName();

    virtual ~BattleTechniqueName();

    virtual void update();

    /** @brief Draw in bucket 7. */
    virtual void set_default_draw_bucket();

    u8 step;
    u8 unke1;
    u8 unke2;
    u8 unke3;
    u8 unke4[0x4];
    GsGifTag unke8;
    GsGifTag unkf8;
    u8 unk108[0x4];
    LibListObject* label;
    u8 unk110[0x8];
    float text_width;
    s32 shown_time;
    float slide_offset;
    u8 unk124[0x4];
    u8 closes_after_name;
    u8 is_finished;
};

/** Object that draws a flat colour over the screen for a time, with vtable D_15E880 in main data. */
class BattleScreenFade : public BattleScreenCallbackPass
{
public:
    /** @brief Start without a colour, drawn in bucket 10. */
    BattleScreenFade();

    // TODO: this second constructor is a guess; the game has one copy out of line and inlines it in most functions.
    /** @brief Start without a color, drawn in bucket 10. */
    BattleScreenFade(u8 bucket)
    {
        bottom = 0;
        right = 0;
        top = 0;
        left = 0;
        draw_bucket_index = bucket;
        type_id = 0x4001;
    }

    virtual ~BattleScreenFade();

    /**
     * @brief Report the list kind of the object.
     * @return Four.
     */
    virtual s32 get_default_list_kind();

    virtual void update();

    /** @brief Draw in the bucket chosen when the object was started. */
    virtual void set_default_draw_bucket();

    u8 settings[0x24];
    s32 left;
    s32 top;
    s32 right;
    s32 bottom;
    u8 unk114[0xC];
    u8 step;
    u8 unk121;
    u8 unk122;
    u8 unk123;
    u8 pause_kind;
    u8 draw_bucket_index;
    u8 is_closing : 1;
};

#endif
