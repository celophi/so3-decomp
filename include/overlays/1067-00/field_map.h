#ifndef SO3_OVERLAYS_1067_00_FIELD_MAP_H
#define SO3_OVERLAYS_1067_00_FIELD_MAP_H

#include "types.h"
#include "overlays/1067-00/screen_transitions.h"

#ifdef __cplusplus
class FieldClass153730;
struct LibAnimation;
class LibCamera;
class LibClass178F30;
class LibContainer;
class LibLightList;
class LibScene;
struct LibTextWidget;
class LibTransform;
#else
typedef struct FieldClass153730 FieldClass153730;
typedef struct LibAnimation LibAnimation;
typedef struct LibCamera LibCamera;
typedef struct LibClass178F30 LibClass178F30;
typedef struct LibContainer LibContainer;
typedef struct LibLightList LibLightList;
typedef struct LibScene LibScene;
typedef struct LibTextWidget LibTextWidget;
typedef struct LibTransform LibTransform;
#endif

#ifdef __cplusplus

/** Image file the overlay draws from: the texture key sits 0x24 bytes in. */
typedef struct FieldValues24
{
    u8 pad[8];
    s16 width;
    s16 height;
    s16 origin_x;
    s16 origin_y;
    s16 tile_width;
    s16 tile_height;
    u16 flags;
    u8 pad16[0xE];
    u32 first;
    u32 second;
} FieldValues24;

/** Six-byte record in the D_302610 table, which ends at an unk0 of -1; unk4 matches FieldResourceDescriptor::unk13. */
struct FieldRecord302610
{
    s16 unk0;
    s16 unk2;
    s8 unk4;
    u8 unk5;
};

/** Optional packet hook of FieldClass153730; build_packet calls slot 0xC with the image. */
class FieldImageHook
{
public:
    virtual ~FieldImageHook();

    /**
     * @brief Add to the image's packet.
     * @param image Image whose packet is being built.
     */
    virtual void build(FieldClass153730* image);
};

/** Packet batch drawn from one image file, with its completion callback at 0x90 (0x13E0 bytes). */
class FieldClass153730 : public LibClass172000, public FieldClass1DD400
{
public:
    FieldClass153730();

    /** @brief Free the buffer and the packet buffer. */
    virtual ~FieldClass153730();

    /**
     * @brief Report this object's default list kind.
     * @return Always 3.
     */
    virtual s32 get_default_list_kind();

    virtual void destroy();

    virtual void update();

    virtual void render();

    /** @brief Draw in bucket 9. */
    virtual void set_default_draw_bucket();

    virtual void build_packet(const void* matrix, void* context);

    /**
     * @brief Release the image's texture and finish the packet.
     * @param argument Unused.
     */
    virtual void func_001DDB30(void* argument);

    /**
     * @brief Set the packet size and allocate the packet buffer.
     * @param quadwords Packet size in quadwords.
     */
    void func_00253580(s32 quadwords);

    /**
     * @brief Set up the image buffer, then count the current area's scene flags and find its D_302610 record.
     * @param buffer Image buffer; values points at its first 128-byte boundary.
     * @param unused Unused.
     */
    void func_00253600(void* buffer, u32 unused);

    u8 unk94[0xC];
    float matrix[4][4];
    float unke0;
    float unke4;
    float unke8;
    float unkec;
    s32 view_x;
    s32 view_y;
    s32 view_width;
    s32 view_height;
    s32 scroll_x;
    s32 scroll_y;
    s32 request_x;
    s32 request_y;
    s32 request_width;
    s32 request_height;
    u8* unk118;
    FieldValues24* values;
    FieldClass1525F0* packet;
    FieldImageHook* hook;
    const FieldRecord302610* unk128;
    LibContainer* container;
    LibTextWidget* child;
    LibTextWidget* unk134;
    s32 unk138;
    float unk13c;
    float unk140;
    u8 unk144[0x4C];
    u8 unk190[0x1040];
    DmaSourceTag* chain_cursor;
    u32 unk11d4;
    GsGifTag unk11d8;
    GsGifTag marker;
    s32 screen_left;
    s32 screen_top;
    s32 screen_right;
    s32 screen_bottom;
    s32 depth;
    s32 resource_slot;
    u32 unk1210;
    u32 unk1214;
    s32 state;
    LibClass178F30* draw_list;
    LibLightList* lights;
    LibCamera* camera;
    LibTransform* camera_target;
    LibScene* scene;
    LibTransform* scene_node;
    LibAnimation* animation;
    float unk1238;
    FieldTransitionChunk chunks[32];
    u32 extra_packets[32];
    s32 chunk_count;
    s32 extra_count;
    s8 unk13c4;
    u8 unk13c5_0 : 1;
    u8 unk13c5_1 : 1;
    u8 unk13c5_2 : 1;
    u8 unk13c5_3 : 1;
    u8 unk13c5_4 : 1;
    u8 unk13c5_5_7 : 3;
    u8 unk13c6[2];
    s32 set_flag_count;
    s32 flag_count;
    float unk13d0;
    u32 unk13d4;
    u8 unk13d8;
    u8 unk13d9;
    u8 unk13da;
    u8 unk13db;
    u8 unk13dc[4];
};
#endif

/**
 * @brief Build a UV value that points at a texel's centre.
 * @param u Texel column.
 * @param v Texel row.
 * @return UV register value.
 */
static inline u64 texel_centre(s32 u, s32 v)
{
    return (s64)(s32)((u * 16 + 8) | ((v * 16 + 8) << 16));
}

#endif
