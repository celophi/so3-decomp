#ifndef SO3_OVERLAYS_LIB_TRANSITIONS_H
#define SO3_OVERLAYS_LIB_TRANSITIONS_H

#include "types.h"
#include "main/object.h"
#include "main/packet.h"
#include "main/main.h"
#include "main/decode.h"
#include "main/dma_queue.h"
#include "gs.h"
#include "ee.h"
#include "main/microcode_loader.h"
#include "sdk/main/libgraph_0012EAC8.h"
#include "main/system.h"
#include "main/utility.h"
#include "sdk/main/libdma_0012B2C8.h"
#include "overlays/lib/character.h"
#include "overlays/lib/clip_region.h"

class LibCameraContext;
class LibPacketTransform;
struct LibPacketQueue;
struct LibScreenVertex;
class LibTextureCache;
struct LibVramAllocator;

/**
 * @brief Store a word at receiver offset 0x14.
 * @param object Receiver.
 * @param value Word value.
 */
void func_003F3E60(void* object, u32 value);

/**
 * @brief Read the word at receiver offset 0x3C78.
 * @param object Receiver.
 * @return Stored word.
 */
u32 func_003F3E70(const void* object);

/**
 * @brief Store a word at receiver offset 0x4.
 * @param object Receiver.
 * @param value Word value.
 */
void func_003F3E80(void* object, u32 value);

/**
 * @brief Store a word at receiver offset 0x8C.
 * @param object Receiver.
 * @param value Word value.
 */
void func_003F3E90(void* object, u32 value);

/**
 * @brief Return the receiver address at offset 0x3C60.
 * @param object Receiver.
 * @return Address of the field.
 */
void* func_003F3EF0(void* object);

/**
 * @brief Store a word at receiver offset 0x3C7C.
 * @param object Receiver.
 * @param value Word value.
 */
void func_003F3F00(void* object, u32 value);

/** Release the resident category storage and clear its counters. */
void func_003EF860(void);

/** Remove and free the keyed Lib resource. */
void func_003EF8A0(void);

/**
 * @brief Allocate an aligned buffer by selecting among temporary allocations.
 * @param size Requested buffer size in bytes.
 * @param alignment Buffer alignment in bytes.
 * @return Selected allocated buffer, or null when allocation fails.
 */
void* lib_allocate_highest(u32 size, u32 alignment);

/** Mode byte the screen-space drawing reads; LibExpandingRings's quads scale texture v by 16/13 for 1 and 8/13 for 2. */
extern u8 D_001B655C;

/**
 * @brief Add a textured triangle strip or fan, in screen coordinates relative to the display's centre, to the
 *        object's packet.
 * @param object Object whose packet to extend.
 * @param count Number of vertices.
 * @param vertices Vertices.
 * @param depth Depth of every vertex.
 * @param color Vertex colour.
 * @param blend Nonzero to alpha blend.
 * @param fan Nonzero for a triangle fan, zero for a strip.
 */
void func_0044D9C0(LibPacketTransform* object, s32 count, const LibScreenVertex* vertices, u32 depth, u32 color,
                              s32 blend, s32 fan);

/**
 * @brief Add the depth state packet to the object's packet: the display's depth buffer with writes enabled, the depth
 * test, and the clamp mode.
 * @param object Object whose packet to extend.
 */
void func_0044E080(LibPacketTransform* object);

/**
 * @brief Evaluate the degree-thirteen VU0 sine approximation.
 * @param angle Angle in radians.
 * @return Approximated sine.
 */
float lib_sine(float angle);

/** The game's texture cache. */
extern LibTextureCache* g_texture_cache;

/** Display Lib draws on. */
extern LibCameraContext* g_display;

/** The game's VRAM allocator. */
extern LibVramAllocator* g_vram_allocator;

/** The game's packet queue. */
extern LibPacketQueue* g_packet_queue;

/** GS ALPHA register values; the first is the usual (Cs - Cd) * As + Cd blend. */
extern u64 D_004ED330[];

/**
 * @brief Rebuild Lib's frame packet, which resets the context-2 drawing state, and send it.
 */
void lib_begin_frame_packet(void);

/** Buffer func_0040B760 allocates for the item catalog at D_001B64F0. */
extern u8* D_001B64EC;

extern ItemCreationCategoryDefinition* D_001B64F4;
/** List object with vtable D_171FD0 in main data; only its destructor is known. */
class LibClass171FD0 : public LibListObject
{
public:
    virtual ~LibClass171FD0();

    /**
     * @brief Return the list kind.
     * @return Nine.
     */
    virtual s32 get_default_list_kind();

    /** @brief Destroy the held object, then leave the owner's list and delete this object. */
    virtual void update();

    LibListObject* held;
};

/** Vertex of a screen-space polygon: texture coordinates, then the position relative to the screen centre. */
struct LibScreenVertex
{
    float u;
    float v;
    float x;
    float y;
};

/** VRAM area a texture cache miss asks for. */
struct LibTextureRequest
{
    u16 width;
    s16 height;
    s32 size;
    u8 unk08[4];
    u16 psm;
    u8 width_log2;
    u8 height_log2;
};

/** Two-callback DMA interface, with vtable D_171FF0 in main data. */
class LibDmaCallbacks
{
public:
    inline LibDmaCallbacks();

    /**
     * @brief Default DMA notification hook; does nothing.
     * @param value Notification value.
     */
    virtual void on_packet_notify(u32 value);

    /**
     * @brief Default preparation hook; does nothing.
     * @param value Notification word or packet address.
     */
    virtual void on_packet_complete(u32 value);
};

#endif
