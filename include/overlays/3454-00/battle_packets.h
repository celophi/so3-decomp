#ifndef SO3_OVERLAYS_3454_00_BATTLE_PACKETS_H
#define SO3_OVERLAYS_3454_00_BATTLE_PACKETS_H

#include "types.h"
#include "overlays/lib/clip_region.h"
#include "overlays/lib/transitions.h"

class LibImageCapture;
struct Battle1F8560Display;

/** Transform owner with one packet buffer that is told when its transfer has finished, with vtable D_15C080 in main data. */
class BattleClass15C080 : public LibTransformOwner, public DmaSubmission
{
public:
    /** @brief Allocate the packet. */
    BattleClass15C080();

    virtual ~BattleClass15C080();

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
class BattleClass15C350 : public LibTransformOwner
{
public:
    /** @brief Take the drawing area of the battle and start without packets. */
    BattleClass15C350();

    /** @brief Delete both packet buffers, then destroy the object. */
    virtual ~BattleClass15C350();

    virtual void build_packet(const void* matrix, void* context);

    /** @brief Nothing to do here. */
    virtual void func_slot74(ResidentPacket* packet);

    /** @brief Nothing to do here. */
    virtual void func_slot78(ResidentPacket* packet);

    LibPacketBuffer* packets[2];
    s32 unk98;
    s32 unk9c;
    s32 unka0;
    s32 unka4;
    float unka8;
    float unkac;
    float unkb0;
    float unkb4;
    float unkb8;
    u8 unkbc;
    u8 unkbd;
    u8 unkbe;
    u8 unkbf;
    u8 packet_index;
    u8 unkc1[0xF];
};

/** Packet object that starts its transfer itself, with vtable D_15C3D0 in main data. */
class BattleClass15C3D0 : public BattleClass15C350, public DmaSubmission
{
public:
    BattleClass15C3D0()
    {
        build_pass = 0;
    }

    virtual ~BattleClass15C3D0()
    {
    }

    /** @brief Queue the packet for its transfer. */
    virtual void render();

    virtual void func_slot74(ResidentPacket* packet);

    virtual void func_slot78(ResidentPacket* packet);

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
class BattleClass15C470 : public BattleClass15C350, public LibDmaCallbacks
{
public:
    BattleClass15C470();

    // TODO: this second constructor is a guess; the game has one copy out of line and inlines it in most derived classes.
    /**
     * @brief Construct the base of a packet object.
     * @param pass Pass that builds the packet.
     */
    BattleClass15C470(u8 pass)
    {
        build_pass = pass;
    }

    virtual ~BattleClass15C470()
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
class BattleClass15BF60 : public BattleClass15C470
{
public:
    /** @brief Set up the packets and the values that the object draws. */
    BattleClass15BF60();

    virtual ~BattleClass15BF60();

    virtual void update();

    /** @brief Draw in bucket 9. */
    virtual void set_default_draw_bucket();

    u8 unke0[0x50];
};

/** Packet object with vtable D_15BFF0 in main data. */
class BattleClass15BFF0 : public BattleClass15C470
{
public:
    BattleClass15BFF0() : BattleClass15C470(1)
    {
        type_id = 0x4016;
        unke0 = 0;
        unke1 = 0;
        unke2 = 0;
        unke3 = 0;
        unkb8 = 0.0f;
        unk10c = 0;
    }

    virtual ~BattleClass15BFF0();

    virtual void update();

    /** @brief Draw in bucket 9. */
    virtual void set_default_draw_bucket();

    u8 unke0;
    u8 unke1;
    u8 unke2;
    u8 unke3;
    u8 unke4[0x4];
    u8 unke8[20];
    s32 unkfc;
    float unk100;
    s32 unk104;
    u8 unk108[0x4];
    u8 unk10c;
};

/** Packet object with vtable D_15C1A0 in main data. */
class BattleClass15C1A0 : public BattleClass15C470
{
public:
    /** @brief Set up the packets and the values that the object draws. */
    BattleClass15C1A0();

    virtual ~BattleClass15C1A0();

    virtual void update();

    /** @brief Draw in bucket 9. */
    virtual void set_default_draw_bucket();

    u8 unke0[0x40];
};

/** Packet object with vtable D_15C230 in main data. */
class BattleClass15C230 : public BattleClass15C470
{
public:
    /** @brief Set up the packets and the values that the object draws. */
    BattleClass15C230();

    virtual ~BattleClass15C230();

    virtual void update();

    /** @brief Draw in bucket 6. */
    virtual void set_default_draw_bucket();

    u8 unke0[0x80];
};

/** Packet object with vtable D_15C2C0 in main data. */
class BattleClass15C2C0 : public BattleClass15C470
{
public:
    /** @brief Set up the packets and the values that the object draws. */
    BattleClass15C2C0();

    virtual ~BattleClass15C2C0();

    virtual void update();

    /** @brief Draw in bucket 9. */
    virtual void set_default_draw_bucket();

    u8 unke0[0x40];
};

/** Packet object with vtable D_15C5A0 in main data. */
class BattleClass15C5A0 : public BattleClass15C470
{
public:
    /** @brief Set up the packets and the values that the object draws. */
    BattleClass15C5A0();

    virtual ~BattleClass15C5A0();

    virtual void update();

    /** @brief Draw in bucket 9. */
    virtual void set_default_draw_bucket();

    u8 unke0[0x50];
};

/** Packet object with vtable D_15C630 in main data. */
class BattleClass15C630 : public BattleClass15C470
{
public:
    /** @brief Set up the packets and the values that the object draws. */
    BattleClass15C630(s32 index);

    virtual ~BattleClass15C630();

    virtual void update();

    /** @brief Draw in bucket 9. */
    virtual void set_default_draw_bucket();

    u8 unke0[0x50];
};

/** Packet object with vtable D_15C6C0 in main data. */
class BattleClass15C6C0 : public BattleClass15C470
{
public:
    /** @brief Set up the packets and the values that the object draws. */
    BattleClass15C6C0();

    virtual ~BattleClass15C6C0();

    virtual void update();

    /** @brief Draw in bucket 9. */
    virtual void set_default_draw_bucket();

    u8 unke0[0x50];
};

/** Packet object with vtable D_15C750 in main data. */
class BattleClass15C750 : public BattleClass15C470
{
public:
    /** @brief Set up the packets and the values that the object draws. */
    BattleClass15C750();

    virtual ~BattleClass15C750();

    virtual void update();

    /** @brief Draw in bucket 6. */
    virtual void set_default_draw_bucket();

    u8 unke0[0x24C0];
};

/** Packet object with vtable D_15C7E0 in main data. */
class BattleClass15C7E0 : public BattleClass15C470
{
public:
    /** @brief Set up the packets and the values that the object draws. */
    BattleClass15C7E0(s32 index);

    virtual ~BattleClass15C7E0();

    virtual void update();

    /** @brief Draw in bucket 9. */
    virtual void set_default_draw_bucket();

    u8 unke0[0x80];
    LibListObject* unk160;
    LibListObject* unk164;
    u8 unk168[0x178];
};

/** Packet object with vtable D_15C110 in main data. */
class BattleClass15C110 : public BattleClass15C470
{
public:
    /** @brief Set up the packets and the values that the object draws. */
    BattleClass15C110();

    virtual ~BattleClass15C110();

    virtual void update();

    /** @brief Draw in bucket 9. */
    virtual void set_default_draw_bucket();

    u8 unke0[0x18C];
    LibListObject* unk26c;
    u8 unk270[0x40];
};

/** Packet object with vtable D_15C500 in main data. */
class BattleClass15C500 : public BattleClass15C3D0
{
public:
    /** @brief Set up the packets and the values that the object draws. */
    BattleClass15C500();

    virtual ~BattleClass15C500();

    virtual void update();

    /** @brief Draw in bucket 9. */
    virtual void set_default_draw_bucket();

    u8 unkf0[0x180];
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
class BattleClass170CA0 : public LibTransformOwner, public LibDmaCallbacks
{
public:
    /**
     * @brief Allocate the packet, the pixels and the capture, and register this object and the capture for drawing.
     * @param display Display to copy from.
     * @param delay Frames to wait before the copy.
     */
    BattleClass170CA0(Battle3DB590Display* display, s32 delay);

    /** @brief Delete the packet and the buffer, then destroy the object. */
    virtual ~BattleClass170CA0();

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
class BattleClass15EA00 : public LibListObject, public LibDmaCallbacks
{
public:
    /**
     * @brief Construct the object without requests.
     * @param buffers Buffers the requests use.
     */
    BattleClass15EA00(struct BattlePacketBuffers* buffers);

    virtual ~BattleClass15EA00();

    /** @brief Move the requests on, one file at a time. */
    virtual void update();

    /**
     * @brief Clear the flag at 0x64A.
     * @param value Notification value; unused.
     */
    virtual void on_packet_complete(u32 value);

    u8 unk18[0x620];
    struct BattlePacketBuffers* unk638;
    s32 unk63c;
    s32 unk640;
    s32 unk644;
    u8 unk648;
    u8 unk649;
    u8 unk64a;
};

/** One entry of BattleClass15E690. */
struct BattleClass15E690Entry
{
    BattleClass15E690Entry()
    {
    }

    u8 unk00[0x40];
};

/** Packet object with vtable D_15E690 in main data. */
class BattleClass15E690 : public BattleClass15C470
{
public:
    BattleClass15E690();

    virtual ~BattleClass15E690();

    virtual void update();

    /** @brief Draw in bucket 6. */
    virtual void set_default_draw_bucket();

    GsGifTag unke0;
    BattleClass15E690Entry unkf0[18];
    s32 unk570;
};

/** Packet object with vtable D_15E720 in main data. */
class BattleClass15E720 : public BattleClass15C470
{
public:
    /** @brief Set up the packets and the values that the object draws. */
    BattleClass15E720();

    virtual ~BattleClass15E720();

    virtual void update();

    /** @brief Draw in bucket 10. */
    virtual void set_default_draw_bucket();

    u8 unke0;
    u8 unke1;
    u8 unke2;
    u8 unke3;
    u8 unke4[0x4];
    s32 unke8;
    u8 unkec[0x40];
    s32 unk12c;
    s32 unk130;
    LibListObject* unk134[4];
    LibListObject* unk144;
    u8 unk148[0x4C];
    LibListObject* unk194;
};

/** Packet object with vtable D_15E7B0 in main data. */
class BattleClass15E7B0 : public BattleClass15C470
{
public:
    /** @brief Set up the packets and the values that the object draws. */
    BattleClass15E7B0();

    virtual ~BattleClass15E7B0();

    virtual void update();

    /** @brief Draw in bucket 9. */
    virtual void set_default_draw_bucket();

    u8 unke0;
    u8 unke1;
    u8 unke2;
    u8 unke3;
    u8 unke4[0x2C];
    s32 unk110;
    u8 unk114[0x4];
    u8 unk118;
    u8 unk119;
    u8 unk11a;
};

/** One entry of BattleClass15E910. */
struct BattleClass15E910Entry
{
    u8 unk00;
    u8 unk01[0x7F];
};

/** Packet object with vtable D_15E910 in main data. */
class BattleClass15E910 : public BattleClass15C470
{
public:
    /** @brief Set up the packets and the values that the object draws. */
    BattleClass15E910();

    virtual ~BattleClass15E910();

    virtual void update();

    /** @brief Draw in bucket 6. */
    virtual void set_default_draw_bucket();

    BattleClass15E910Entry unke0[0x40];
    GsGifTag unk20e0;
    s32 unk20f0;
};

/** Packet object with vtable D_15EAA0 in main data. */
class BattleClass15EAA0 : public BattleClass15C470
{
public:
    /** @brief Set up the packets and the values that the object draws. */
    BattleClass15EAA0();

    virtual ~BattleClass15EAA0();

    virtual void update();

    /** @brief Draw in bucket 9. */
    virtual void set_default_draw_bucket();

    GsGifTag unke0;
    GsGifTag unkf0;
    s32 unk100;
    s32 unk104;
    s32 unk108;
    s32 unk10c;
    u8 unk110;
    u8 unk111;
    u8 unk112;
    u8 unk113;
    u8 unk114;
    u8 unk115;
    s16 unk116;
    u8 unk118;
    u8 unk119[0x3];
    u8 unk11c[60];
};

/** Packet object with vtable D_15EB30 in main data. */
class BattleClass15EB30 : public BattleClass15C470
{
public:
    /** @brief Set up the packets and the values that the object draws. */
    BattleClass15EB30();

    virtual ~BattleClass15EB30();

    virtual void update();

    /** @brief Draw in bucket 6. */
    virtual void set_default_draw_bucket();

    u8 unke0;
    u8 unke1;
    u8 unke2;
    u8 unke3;
    s32 unke4;
    s32 unke8;
    u8 unkec[0x34];
    GsGifTag unk120;
    GsGifTag unk130;
    GsGifTag unk140;
    u8 unk150[0x4];
    s32 unk154;
    s32 unk158;
    s32 unk15c;
    s32 unk160;
    s32 unk164;
    s32 unk168;
    u8 unk16c;
    u8 unk16d;
    u8 unk16e;
    u8 unk16f;
    u8 unk170[0x4];
    s32 unk174;
    s32 unk178;
    s32 unk17c;
    s32 unk180;
    s32 unk184;
    u8 unk188;
};

/** Packet object with vtable D_15EBC0 in main data. */
class BattleClass15EBC0 : public BattleClass15C470
{
public:
    /** @brief Set up the packets and the values that the object draws. */
    BattleClass15EBC0();

    virtual ~BattleClass15EBC0();

    virtual void update();

    /** @brief Draw in bucket 9. */
    virtual void set_default_draw_bucket();

    u8 unke0;
    u8 unke1;
    u8 unke2;
    u8 unke3;
    u8 unke4[0xC];
    GsGifTag unkf0;
    GsGifTag unk100;
    GsGifTag unk110;
    s32 unk120;
    s32 unk124;
    s32 unk128;
    s32 unk12c;
    u8 unk130;
    u8 unk131;
    u8 unk132;
    u8 unk133;
    u8 unk134[0x1C];
};

/** Packet object with vtable D_15EC50 in main data. */
class BattleClass15EC50 : public BattleClass15C470
{
public:
    /** @brief Set up the packets and the values that the object draws. */
    BattleClass15EC50();

    virtual ~BattleClass15EC50();

    virtual void update();

    /** @brief Draw in bucket 7. */
    virtual void set_default_draw_bucket();

    u8 unke0;
    u8 unke1;
    u8 unke2;
    u8 unke3;
    u8 unke4[0x4];
    GsGifTag unke8;
    GsGifTag unkf8;
    u8 unk108[0x4];
    LibListObject* unk10c;
    u8 unk110[0x8];
    s32 unk118;
    s32 unk11c;
    s32 unk120;
    u8 unk124[0x4];
    u8 unk128;
    u8 unk129;
};

/** Object that draws a flat colour over the screen for a time, with vtable D_15E880 in main data. */
class BattleClass15E880 : public BattleClass15C470
{
public:
    /** @brief Start without a colour, drawn in bucket 10. */
    BattleClass15E880();

    // TODO: this second constructor is a guess; the game has one copy out of line and inlines it in most functions.
    /**
     * @brief Start without a colour.
     * @param bucket Bucket to draw in.
     */
    BattleClass15E880(u8 bucket)
    {
        unk110 = 0;
        unk10c = 0;
        unk108 = 0;
        unk104 = 0;
        unk125 = bucket;
        type_id = 0x4001;
    }

    virtual ~BattleClass15E880();

    /**
     * @brief Report the list kind of the object.
     * @return Four.
     */
    virtual s32 get_default_list_kind();

    virtual void update();

    /** @brief Draw in the bucket chosen when the object was started. */
    virtual void set_default_draw_bucket();

    u8 unke0[0x24];
    s32 unk104;
    s32 unk108;
    s32 unk10c;
    s32 unk110;
    u8 unk114[0xC];
    u8 unk120;
    u8 unk121;
    u8 unk122;
    u8 unk123;
    u8 unk124;
    u8 unk125;
    u8 unk126_0 : 1;
};

#endif
