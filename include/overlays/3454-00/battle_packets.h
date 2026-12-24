#ifndef SO3_OVERLAYS_3454_00_BATTLE_PACKETS_H
#define SO3_OVERLAYS_3454_00_BATTLE_PACKETS_H

#include "types.h"
#include "overlays/lib/clip_region.h"
#include "overlays/lib/transitions.h"

/** Transform owner that builds its packet in one of two buffers, with vtable D_15C350 in main data. */
class BattleClass15C350 : public LibTransformOwner
{
public:
    /** @brief Delete both packet buffers, then destroy the object. */
    virtual ~BattleClass15C350();

    virtual void build_packet(const void* matrix, void* context);

    /** @brief Nothing to do here. */
    virtual void func_slot74(ResidentPacket* packet)
    {
    }

    /** @brief Nothing to do here. */
    virtual void func_slot78(ResidentPacket* packet)
    {
    }

    LibPacketBuffer* packets[2];
    u8 unk98[0x28];
    u8 packet_index;
    u8 unkc1[0xF];
};

/** Packet object that is told when its transfer has finished, with vtable D_15C470 in main data. */
class BattleClass15C470 : public BattleClass15C350, public LibDmaCallbacks
{
public:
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
    virtual ~BattleClass15BF60();

    virtual void update();

    /** @brief Draw in bucket 9. */
    virtual void set_default_draw_bucket()
    {
        draw_bucket = 9;
    }
};

/** Packet object with vtable D_15BFF0 in main data. */
class BattleClass15BFF0 : public BattleClass15C470
{
public:
    virtual ~BattleClass15BFF0();

    virtual void update();

    /** @brief Draw in bucket 9. */
    virtual void set_default_draw_bucket()
    {
        draw_bucket = 9;
    }
};

/** Packet object with vtable D_15C1A0 in main data. */
class BattleClass15C1A0 : public BattleClass15C470
{
public:
    virtual ~BattleClass15C1A0();

    virtual void update();

    /** @brief Draw in bucket 9. */
    virtual void set_default_draw_bucket()
    {
        draw_bucket = 9;
    }
};

/** Packet object with vtable D_15C230 in main data. */
class BattleClass15C230 : public BattleClass15C470
{
public:
    virtual ~BattleClass15C230();

    virtual void update();

    /** @brief Draw in bucket 6. */
    virtual void set_default_draw_bucket()
    {
        draw_bucket = 6;
    }
};

/** Packet object with vtable D_15C2C0 in main data. */
class BattleClass15C2C0 : public BattleClass15C470
{
public:
    virtual ~BattleClass15C2C0();

    virtual void update();

    /** @brief Draw in bucket 9. */
    virtual void set_default_draw_bucket()
    {
        draw_bucket = 9;
    }
};

/** Packet object with vtable D_15C5A0 in main data. */
class BattleClass15C5A0 : public BattleClass15C470
{
public:
    virtual ~BattleClass15C5A0();

    virtual void update();

    /** @brief Draw in bucket 9. */
    virtual void set_default_draw_bucket()
    {
        draw_bucket = 9;
    }
};

/** Packet object with vtable D_15C630 in main data. */
class BattleClass15C630 : public BattleClass15C470
{
public:
    virtual ~BattleClass15C630();

    virtual void update();

    /** @brief Draw in bucket 9. */
    virtual void set_default_draw_bucket()
    {
        draw_bucket = 9;
    }
};

/** Packet object with vtable D_15C6C0 in main data. */
class BattleClass15C6C0 : public BattleClass15C470
{
public:
    virtual ~BattleClass15C6C0();

    virtual void update();

    /** @brief Draw in bucket 9. */
    virtual void set_default_draw_bucket()
    {
        draw_bucket = 9;
    }
};

/** Packet object with vtable D_15C750 in main data. */
class BattleClass15C750 : public BattleClass15C470
{
public:
    virtual ~BattleClass15C750();

    virtual void update();

    /** @brief Draw in bucket 6. */
    virtual void set_default_draw_bucket()
    {
        draw_bucket = 6;
    }
};

/** Packet object with vtable D_15C7E0 in main data. */
class BattleClass15C7E0 : public BattleClass15C470
{
public:
    virtual ~BattleClass15C7E0();

    virtual void update();

    /** @brief Draw in bucket 9. */
    virtual void set_default_draw_bucket()
    {
        draw_bucket = 9;
    }

    u8 unke0[0x80];
    LibListObject* unk160;
    LibListObject* unk164;
};

/** Object that draws through its own packet, with vtable D_170CA0 in main data. */
class BattleClass170CA0 : public LibTransformOwner, public LibDmaCallbacks
{
public:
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

    s32 unk94;
    LibPacketBuffer* packet;
    u8 unk9c[0xC];
    s32 unka8;
    u8 unkac[0x14];
    s32 unkc0;
    u8 unkc4[0x8];
    LibListObject* unkcc;
    u8* unkd0;
};

#endif
