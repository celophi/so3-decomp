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
#include "include_asm.h"
#include "vu0.h"
#include "main/resident_data.h"
#include "sdk/main/libkernl_00121940.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "main/sound.h"
#include "main/sound_stream.h"
#include "main/stream_thread.h"
#include "sdk/main/libc_guess_00137290.h"
#include "sdk/main/libc_guess_0013C948.h"
#include "sdk/main/libc_0013C6D0.h"
#include "sdk/main/libc_0013CA60.h"
#include "clamp.h"
#include "main/input.h"
#include "angle.h"
#include "main/debug.h"
#include "main/object_list.h"
#include "overlays/lib/character.h"
#include "overlays/lib/clip_region.h"

#ifdef __cplusplus
class LibCameraContext;
class LibClass1748D0;
struct LibPacketQueue;
struct LibScreenVertex;
class LibTextureCache;
struct LibVramAllocator;
#else
typedef struct LibCameraContext LibCameraContext;
typedef struct LibClass1748D0 LibClass1748D0;
typedef struct LibPacketQueue LibPacketQueue;
typedef struct LibScreenVertex LibScreenVertex;
typedef struct LibTextureCache LibTextureCache;
typedef struct LibVramAllocator LibVramAllocator;
#endif

#ifdef __cplusplus

/**
 * @brief Store a word at receiver offset 0x14.
 * @param object Receiver.
 * @param value Word value.
 */
extern "C" void func_003F3E60(void* object, u32 value);

/**
 * @brief Read the word at receiver offset 0x3C78.
 * @param object Receiver.
 * @return Stored word.
 */
extern "C" u32 func_003F3E70(const void* object);

/**
 * @brief Store a word at receiver offset 0x4.
 * @param object Receiver.
 * @param value Word value.
 */
extern "C" void func_003F3E80(void* object, u32 value);

/**
 * @brief Store a word at receiver offset 0x8C.
 * @param object Receiver.
 * @param value Word value.
 */
extern "C" void func_003F3E90(void* object, u32 value);

/**
 * @brief Return the receiver address at offset 0x3C60.
 * @param object Receiver.
 * @return Address of the field.
 */
extern "C" void* func_003F3EF0(void* object);

/**
 * @brief Store a word at receiver offset 0x3C7C.
 * @param object Receiver.
 * @param value Word value.
 */
extern "C" void func_003F3F00(void* object, u32 value);
#endif

#ifdef __cplusplus
extern "C" {
#endif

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
void* func_00433880(u32 size, u32 alignment);
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus

/** Mode byte the screen-space drawing reads; LibClass172080's quads scale texture v by 16/13 for 1 and 8/13 for 2. */
extern "C" u8 D_001B655C;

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
extern "C" void func_0044D9C0(LibClass1748D0* object, s32 count, const LibScreenVertex* vertices, u32 depth, u32 color,
                              s32 blend, s32 fan);

/**
 * @brief Add the depth state packet to the object's packet: the display's depth buffer with writes enabled, the depth
 * test, and the clamp mode.
 * @param object Object whose packet to extend.
 */
extern "C" void func_0044E080(LibClass1748D0* object);
#endif

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Evaluate the degree-thirteen VU0 sine approximation.
 * @param angle Angle in radians.
 * @return Approximated sine.
 */
float lib_sine(float angle);
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus

/** The game's texture cache. */
extern "C" LibTextureCache* g_texture_cache;

/** Display Lib draws on. */
extern LibCameraContext* g_display;
#endif

#ifdef __cplusplus
extern "C" {
#endif

/** The game's VRAM allocator. */
extern LibVramAllocator* g_vram_allocator;

/** The game's packet queue. */
extern LibPacketQueue* g_packet_queue;
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus

/** GS ALPHA register values; the first is the usual (Cs - Cd) * As + Cd blend. */
extern "C" u64 D_004ED330[];

/**
 * @brief Rebuild Lib's frame packet, which resets the context-2 drawing state, and send it.
 */
extern "C" void lib_begin_frame_packet(void);
#endif

extern LibUpdateList* g_update_list;

/** Buffer func_0040B760 allocates for the item catalog at D_001B64F0. */
extern "C" u8* D_001B64EC;

extern "C" ItemCreationCategoryDefinition* D_001B64F4;

extern LibListObject* g_scene_camera;

extern "C" {
extern void* g_display_callbacks;
}

/** Bounding sphere objects without bounds report: centred on the origin, radius 1000000. */
extern "C" LibVector4 g_default_bounding_sphere;
#ifdef __cplusplus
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

#endif
