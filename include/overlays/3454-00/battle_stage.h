#ifndef SO3_OVERLAYS_3454_00_BATTLE_STAGE_H
#define SO3_OVERLAYS_3454_00_BATTLE_STAGE_H

#include "types.h"
#include "overlays/lib/ground.h"
#include "overlays/lib/height_grid.h"
#include "overlays/lib/particles.h"
#include "overlays/3454-00/battle_object.h"

struct BattleMotionPlayer;
class BattleMotion;
class BattleShapeLines;
class LibPacketBuffer;

struct Battle265660Object3;

/** Battle object that owns a height grid, with vtable D_15EF90 in main data. */
class BattleStage : public BattleModelObject, public LibGround, public LibLinkGround
{
public:
    BattleStage();

    virtual ~BattleStage();

    virtual void update();

    /**
     * @brief Sample the height grid.
     * @param point Point to sample at.
     * @param model Not used.
     * @return Height at the point; 0 without a grid.
     */
    virtual float ground_height_at(const FieldVec4B* point, LibModel* model)
    {
        float result = 0.0f;

        if (height_grid != 0)
        {
            result = lib_height_grid_sample(height_grid, reinterpret_cast<const LibVector4*>(point));
        }

        return result;
    }

    virtual s32 test(const FieldVec4A* point, float* height, float* depth);

    virtual void on_set_up();

    /**
     * @brief Read the height of the ground at a position.
     * @param position Position to test.
     * @param height Receives the height, or 0 without a height grid.
     * @return 1 if the position lies on the height grid, otherwise 0.
     */
    u8 sample_ground_height(void* position, Battle265660Object3* height);

    /** @brief Take the limits of the stage from the two marker nodes of its model. */
    void read_stage_limits();

    /**
     * @brief Ask for a dark battle field, or take the request back.
     *
     * The field gets bright again once every request has been taken back.
     *
     * @param is_dimmed Nonzero to darken it.
     */
    void set_field_dimmed(s8 is_dimmed);

    s32 bending_parts[16];
    s32 up_down_parts[24];
    s32 field_modifier;
    BattleMotionPlayer* motion_player;
    BattleMotion* motion;
    LibListObject* clear_pass;
    BattleObject* ground;
    void* file;
    void* floor_sounds;
    LibHeightGridTransform* height_grid;
    LibTransform* sound_emitters;
    s32* sound_handles;
    s32 sound_count;
    s32 unk1a4;
    s32 unk1a8;
    u32 clear_color;
    u8 sounds_stopped;
    u8 unk1b1[0x3];
    float min_x;
    float max_x;
    float min_z;
    float max_z;
#ifndef SO3_BATTLE_3253
    u8 unk1c4[0xC];
    float tint_red;
    float tint_green;
    float tint_blue;
    u8 unk1dc[0x4];
    float brightness;
#endif
    float ground_top;
    float ground_bottom;
    s32 dim_request_count;
    u8 is_ready;
    u8 is_dimmed;
    u8 unk1f2[0x2];
    s32 unk1f4;
    BattleShapeLines* shape_lines;
    LibPacketBuffer* packet_buffer;
};

/** Ends the particles of the battle that hit the ground, with vtable D_15F9F8 in main data. */
class BattleGridCollider : public LibGridCollider
{
public:
    virtual bool collide(const LibVector4* transform, const LibVector4* position, const void* color, const void* travel, float limit);
};

/** Entry of BattleRockEmitter. */
struct BattleRockPath
{
    FieldVec4A start;
    FieldVec4A directions[4];
    s32 unk50;
    float unk54;
    u8 unk58[0x8];
};

/** Extra base of BattleRockyField, with vtable D_15F0B0 in main data. */
class BattleRockEmitter
{
public:
    BattleRockEmitter()
    {
    }

    u8 unk0[1];
    u8 unk1[0x3];
    u8 unk04;
    u8 unk05[0x3];
    float unk08;
    float unk0c;
    float unk10;
    s32 unk14;
    u8 unk18[0x8];
    BattleRockPath paths[2];
    s32 path_count;

    virtual void update();
};

/** Battle object with vtable D_15F060 in main data. */
class BattleRockyField : public BattleStage, public BattleRockEmitter
{
public:
    /**
     * @brief Create the object for a battle stage.
     * @param stage Number of the stage.
     */
    BattleRockyField(s32 stage) : stage(stage)
    {
    }

    virtual ~BattleRockyField();

    virtual void update();

    virtual void on_set_up();

    s32 stage;
    u8 unk2f4[0xC];
};

/** First 0x1C bytes of BattleContactHandler: its data ahead of the vtable pointer. */
struct BattleContactHandlerData
{
    u8 unk00[0x1C];
};

/** Extra base of BattleContactEffect, with vtable D_15EEC0 in main data. */
class BattleContactHandler : public BattleContactHandlerData
{
public:
    /** @brief Nothing to do here. */
    virtual void func_slot08()
    {
    }
};

#endif
