#ifndef SO3_OVERLAYS_3454_00_BATTLE_PACKETS_H
#define SO3_OVERLAYS_3454_00_BATTLE_PACKETS_H

#include "types.h"
#include "overlays/3454-00/battle_data_read_manager.h"
#include "overlays/lib/clip_region.h"
#include "overlays/lib/transitions.h"

struct LibTextWidget;
class BattleActor;
struct Battle20EB20Object7;

class LibImageCapture;
class LibDisplay;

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

    LibDisplay* display;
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
    s8 is_buffer_ready[2];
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

    u8 create_screen_packets(s32 size);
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

    /**
     * @brief Draw one image of the versus result: first plain, then again shifted by six pixels in a second color.
     * @param packet_address Packet to add to.
     * @param offset_x Horizontal offset in pixels.
     */
    void draw_versus_result_image(s32 packet_address, float offset_x);

    /**
     * @brief Create the packets of the versus result and set up their GIF tag.
     * @return One, or zero when a packet cannot be created.
     */
    s32 set_up_versus_result();

    /**
     * @brief Start showing how a versus battle ended.
     * @param result_kind Zero when one side is beaten, one when the time is over.
     */
    void start_versus_result(s32 result_kind);

    u8 step;
    u8 texture_step;
    s8 texture_retry_count;
    u8 pade3[0x1];
    void* unke4;
    void* texture_allocation;
    s32 padec;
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

    s32 set_up_versus_timer();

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

    /**
     * @brief Raise the hit counter and mark the change, except in a versus battle.
     * @param count Hits to add.
     */
    void add_combo_hits(s32 count);

    /**
     * @brief Raise the hit counter, except in a versus battle.
     * @param count Hits to add.
     */
    void add_hits(s32 count);

    u8 step;
    s8 unke1;
    s8 unke2;
    s8 unke3;
    float x;
    float y;
    float slide_x;
    float padf0;
    float digit_scale;
    float padf8;
    float time_left;
    float pad100;
    float unk104;
    s32 unk108;
    s32 unk10c;
    s32 unk110[4];
    s32 hit_count;
    s32 previous_hit_count;
    s32 pad128;
    u8 unk12c[0x4];
    u8 sprite_tag[16];
    u8 shaded_quad_tag[16];
    s8 is_closing;
    u8 has_flashed;
    u8 unk152;
    s8 unk153;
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
    s8 pade1;
    s8 unke2;
    s8 unke3;
    u8 unke4[0x4];
    s64 unke8;
    s64 unkf0;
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

    /** @brief Fill the current packet with the four images of the screen. */
    void draw_game_over_screen();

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
    float pad108;
    float unk10c;
    void* unk110;
    s32 unk114;
    void* unk118;
    s32 unk11c;
    s32 unk120;
    u8 unk124[0x4];
    s32 voice;
    u8 is_ready;
    u8 is_texture_loaded;
    s8 unk12e;
    u8 unk12f[0x1];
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

    /**
     * @brief Draw the bonus rate in percent. Below it stands the count that a victory with a full gauge raises.
     * @param buffer Packet to write to.
     */
    void draw_bonus_rate(s32 buffer);

    /**
     * @brief Draw the glowing message of three images that appears when a full bonus gauge drops.
     * @param buffer Packet to write to.
     * TODO: My guess is that the message says that the bonus was broken.
     */
    void draw_gauge_break_message(s32 buffer);

    u8 step[0x2418];
    s64 shaded_quad_tag;
    s64 unk2500;
    s64 flat_quad_tag;
    s64 unk2510;
    s64 sprite_tag;
    s64 unk2520;
    s32 full_glow[2];
    s32 blink_frames;
    s32 shown_amount[3];
    float rate_time;
    float rate_interval;
    float bar_phase;
    float empty_rate_phase;
    s32 bar_x;
    float unk2554;
    float unk2558;
    float unk255c;
    float unk2560;
    float unk2564;
    float slide_x;
    u8 slide_speed[0x4];
    float rate_x;
    float rate_y;
    float break_message_x;
    float break_message_y;
    float break_message_slide;
    float break_message_speed;
    float break_message_opacity;
    float break_message_time;
    float break_message_phase;
    float close_delay;
    u8 is_closing : 1;

    u8 unk2599[0x7];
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

    /**
     * @brief Draw the bar behind the name of the target. Color and icon show the side of the target.
     * @param buffer Packet to write to.
     */
    void draw_target_name_bar(s32 buffer);

    /** @brief Close the selector once a result is there: store the chosen targets and clear every highlight. */
    void finish_target_selection();

    /** @brief Give all actors that could be chosen their normal colors back. */
    void reset_target_brightness();

    /** @brief Go to the next or previous allowed mode: one or all targets of the party, the enemies or both. */
    void step_target_mode();

    s8 is_active;
    u8 pade1;
    s8 unke2;
    s8 unke3;
    u8 unke4[0x4];
    s64 shaded_quad_tag;
    s64 unkf0;
    s64 padf8;
    s64 unk100;
    s64 sprite_tag;
    s64 unk110;
    s32 pad118[4];
    s8 unk128;
    s8 unk129;
    s8 unk12a;
    s8 unk12b;
    void* unk12c;
    BattleActor* selectable_targets[11];
    Battle20EB20Object7* self_target;
    LibListObject* name_text;
    LibListObject* hint_text;
    s32 range_marker;
    BattleActor* chosen_targets[11];
    s32 chosen_count;
    s32 mode_flags;
    s32 allowed_flags;
    s32 mode_index;
    s32 mode_count;
    s32 target_count;
    s32 selected_index;
    s32 cursor_count;
    float name_width;
    float name_slide_x;
    float unk1c0;
#ifdef SO3_BATTLE_3253
    float marker_radius;
    float unk1c8;
    float unk1cc;
    float unk1d0;
    float unk1d4;
    u16 unk1d8;
    u16 unk1da;
    u16 unk1dc;
#else
    float marker_radius;
    float unk1c8;
    float unk1cc;
    float unk1d0;
    float unk1d4;
    u16 unk1d8;
    u16 unk1da;
    u16 unk1dc;
    s8 unk1de;
    u8 unk1df;
#endif
    u8 result;
    u8 selection_kind;
    u8 selected_side;
    u8 needs_new_target;
    u8 selects_all;
    u8 is_mode_fixed;
    u8 steps_forward;
    u8 skips_single_side;
    u8 selects_self;
#ifdef SO3_BATTLE_3253
    s8 has_no_target;
    u8 unk1e8[0xC];
    float unk1f4;
    u8 unk1f8[0x4];
    float w;
    u8 unk200[0x4];
    float unk204;
    u8 unk208[0x4];
    float unk20c;
    FieldVec4A unk210[2];
    FieldVec4A unk230[1];
    u8 unk240[0xA0];
    s32 unk2e0;
    s32 unk2e4;
    s32 unk2e8;
    u8 unk2ec[0x4];
#else
    s8 has_no_target;
    u8 unk1ea[0xA];
    float unk1f4;
    u8 unk1f8[0x4];
    float w;
    u8 unk200[0x4];
    float unk204;
    u8 unk208[0x4];
    float unk20c;
    FieldVec4A unk210[2];
    FieldVec4A unk230[1];
    u8 unk240[0xA0];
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

    /**
     * @brief Queue a line, when there is room.
     * @param actor Actor the line is about.
     * @param kind Kind of line.
     * @param number Number shown in the line.
     */
    void queue_notice(BattleActor* actor, s8 kind, s32 number);

    u8 step;
    u8 unke1;
    u8 unke2;
    u8 unke3;
    u8 line_kinds[12];
    u8 kind;
    u8 unkf1;
    s16 number;
    s16 line_numbers[12];
    s16 line_count;
    s16 line;
    s32 write_index;
    s32 read_index;
    BattleActor* queued_actors[48];
    u8 queued_kinds[48];
    s16 queued_numbers[48];
    BattleActor* actor;
    LibTextWidget* text;
    s64 shaded_quad_tag[2];
    s64 sprite_tag[2];
    float text_width;
    float text_height;
    float goal_x;
    float unk29c;
    float x;
    float y;
    float hold_time;
    u8 unk2ac[0x4];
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

    s32 unkf0[3];
    void* unkfc;
    void* unk100;
    s8 is_closing;
#ifdef SO3_BATTLE_3253
    u8 unk105;
    u8 unk106[0x2];
    s32 unk108;
    s32 unk10c;
    float unk110;
    float unk114;
    float unk118;
    float unk11c;
    float unk120;
    float unk124;
    float unk128;
    s32 unk12c;
    float unk130;
    s32 unk134;
    s32 unk138;
    float unk13c;
    s32 unk140;
    u8 unk144[0x6C];
    float unk1b0[3];
    float unk1bc;
    float unk1c0;
    float unk1c4;
    float unk1c8;
    float unk1cc;
    u8 unk1d0[0x40];
    s32 unk210;
    s32 unk214;
    s32 unk218;
    s32 unk21c;
    s32 unk220[3];
    u8 unk22c[0x24];
    s32 unk250;
    s8 unk254;
    s8 unk255;
    s8 unk256;
    s8 unk257;
    u8 unk258[0x3];
    s8 unk25b[5];
#else
    u8 unk105;
    u8 unk106[0x2];
    s32 unk108;
    s32 unk10c;
    s32 unk110;
    float unk114;
    float unk118;
    float unk11c;
    float unk120;
    float unk124;
    float unk128;
    float unk12c;
    s32 unk130;
    float unk134;
    s32 unk138;
    s32 unk13c;
    s32 unk140;
    float unk144;
    s32 unk148;
    u8 unk14c[0x6C];
    float unk1b8[3];
    float unk1c4;
    float unk1c8;
    float unk1cc;
    float unk1d0;
    float unk1d4;
    u8 unk1d8[16];
    u8 unk1e8[16];
    u8 unk1f8[16];
    u8 unk208[16];
    s32 unk218;
    s32 unk21c;
    s32 unk220;
    s32 unk224;
    s32 unk228[3];
    u8 unk234[0x24];
    s32 unk258;
    s8 unk25c;
    s8 unk25d;
    s8 unk25e;
    s8 unk25f;
    u8 unk260[0x3];
    s8 unk263[3];
    u8 unk266[0xA];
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

/** Object that copies a part of the display, scaled to 64 by 96 pixels, into a buffer, with vtable D_170CA0 in main data. */
class BattleScreenCapture : public LibTransformOwner, public LibDmaCallbacks
{
public:
    /**
     * @brief Allocate the packet, the pixels and the capture, and register this object and the capture for drawing.
     * @param display Display to copy from.
     * @param delay Frames to wait before the copy.
     */
    BattleScreenCapture(LibDisplay* display, s32 delay);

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

    LibDisplay* display;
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

/** One entry of BattleWordPopups. */
struct BattleWordPopup
{
    BattleWordPopup()
    {
    }

    s32 unk00;
    s32 unk04;
    s32 unk08;
    s16 unk0c;
    s16 unk0e;
    u32 unk10;
    float unk14;
    float unk18;
    float unk1c;
    float unk20;
    float unk24;
    float unk28;
    float unk2c;
    FieldVec4A unk30;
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

    /**
     * @brief Draw the two halves of the banner that slide together when a new bonus is won, with fading copies behind them.
     * @param buffer Packet buffer to write to.
     */
    void draw_bonus_banner(s32 buffer);

    /**
     * @brief Draw the title above the list of the active bonuses.
     * @param buffer Packet buffer to write to.
     */
    void draw_bonus_title(s32 buffer);

    /**
     * @brief Run the list of the active bonuses at the start of a battle: wait, fade in, stay for a while, fade out.
     * @return One when the list is over, else zero.
     */
    u8 update_active_bonuses();

    u8 step;
    u8 unke1;
    u8 slide_step;
    u8 unke3;
    s32 unke4;
    s32 bonus_count;
    u8 unkec[0x4];
    s64 unkf0;
    s64 unkf8;
    s64 pad100;
    s64 unk108;
    float left;
    float top;
    float slide_offset;
    float pad11c;
    float unk120;
    float unk124;
    float unk128;
    float timer;
    s32 confirm_buttons;
    LibListObject* bonus_labels[4];
    LibListObject* prompt_label;
    float unk148;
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
    u8 unke4[0x14];
    float unkf8;
    float unkfc;
    float unk100;
    float unk104;
    float unk108;
    float unk10c;
    float line_opacity;
    float unk114;
    u8 is_finished;
    u8 is_counted;
    u8 image_index;
};

/** One entry of BattleDamageNumbers. */
struct BattleDamageNumber
{
    u8 step;
    u8 unk01[0x3];
    s32 digits[8];
    s32 half_width;
    s32 digit_count;
    s32 kind;
    s32 stack_order;
    BattleActor* actor;
    float opacity;
    float rest_time;
    float stack_offset_y;
    float side_offset_x;
    u8 unk48[0x8];
    FieldVec4A position;
    FieldVec4A offset;
    FieldVec4A velocity;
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

    /**
     * @brief Draw one damage number: its digits and, for MP, the sign under them.
     * @param buffer Packet to add to.
     * @param number Number to draw.
     * @param position Place on the screen.
     */
    void draw_number(ResidentPacket* buffer, const BattleDamageNumber* number, const FieldVec4A* position);

    /**
     * @brief Split an amount into the digits to draw and work out how wide they are.
     * @param number Number that receives the digits.
     * @param amount Amount to show, limited to 0 to 99999999.
     */
    void set_number_digits(BattleDamageNumber* number, s32 amount);

    /**
     * @brief Show a number jumping out of an actor. It is stacked on numbers of the same kind that are still falling.
     * @param actor Actor the number jumps out of.
     * @param value Amount to show.
     * @param kind 0 for HP lost, 1 for MP lost, 2 for HP gained or 3 for MP gained.
     * @return One, or zero if all entries are used or the battle is already ending.
     */
    s32 add_number(BattleActor* actor, s32 value, s32 kind);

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
    u8 unkec[0x4];
    FieldVec4A unkf0;
    FieldVec4A unk100;
    float unk110;
    s32 unk114;
    s32 unk118;
    float unk11c;
    GsGifTag unk120;
    GsGifTag unk130;
    GsGifTag unk140;
    s32 unk150;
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
    float unk170;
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
    u8 unke4[0x4];
    BattleActor* actor;
    u8 unkec[0x4];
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
    float unk134;
    float unk138;
    u8 unk13c[0x4];
    FieldVec4A unk140;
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
    BattleActor* unk108;
    LibListObject* label;
    s32 unk110;
    s32 unk114;
    float text_width;
    s32 shown_time;
    float slide_offset;
    float unk124;
    u8 closes_after_name;
    u8 is_finished;
};

/** Colors and durations of a BattleScreenFade. */
struct BattleScreenFadeSettings
{
    s32 blend_mode;
    u32 start_color;
    u32 end_color;
    u8 skips_fade_in;
    float start_delay;
    float fade_in_time;
    float fade_out_time;
    float hold_time;
    float end_delay;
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

    /**
     * @brief Create the packets of the fade and start it over the whole viewport.
     * @param new_settings Colors and durations.
     * @param new_depth Depth to draw at.
     * @param new_pause_kind Which pauses stop the fade.
     * @return One, or zero if there was no memory for the packets.
     */
    s32 start(const BattleScreenFadeSettings* new_settings, s32 new_depth, u16 new_pause_kind);

    BattleScreenFadeSettings settings;
    s32 left;
    s32 top;
    s32 right;
    s32 bottom;
    s32 depth;
    u32 color;
    float time;
    u8 step;
    u8 unk121;
    u8 unk122;
    u8 unk123;
    u8 pause_kind;
    u8 draw_bucket_index;
    u8 is_closing : 1;
    u8 ends_hold : 1;
    u8 is_finished : 1;
    u8 closes_when_finished : 1;
};

#endif
