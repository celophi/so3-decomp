#ifndef SO3_OVERLAYS_3454_00_BATTLE_STAGE_H
#define SO3_OVERLAYS_3454_00_BATTLE_STAGE_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"

/** Interface that samples a height, with vtable D_15EEE0 in main data. */
class BattleHeightSampler
{
public:
    /**
     * @brief Sample the height under a point.
     * @param position Point to sample at.
     * @param unused Always 0.
     * @return Height at the point.
     */
    virtual float sample_height(LibVector4* position, s32 unused) = 0;
};

/** Interface with vtable D_15EED0 in main data. */
class BattleLinkGround
{
public:
    virtual s32 test(const void* value, float* zero_output, float* small_output);
};

struct Battle265660Object3;

/** Battle object that owns a height grid, with vtable D_15EF90 in main data. */
class BattleStage : public BattleModelObject, public BattleHeightSampler, public BattleLinkGround
{
public:
    BattleStage();

    virtual ~BattleStage();

    virtual void update();

    /**
     * @brief Sample the height grid.
     * @param position Point to sample at.
     * @param unused Always 0.
     * @return Height at the point; 0 without a grid.
     */
    virtual float sample_height(LibVector4* position, s32 unused)
    {
        float result = 0.0f;

        if (height_grid != 0)
        {
            result = lib_height_grid_sample(height_grid, position);
        }

        return result;
    }

    virtual s32 test(const void* value, float* zero_output, float* small_output);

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

    u8 unkd8[0x4];
    s8 unkdc;
    u8 unkdd[0x1F];
    float unkfc;
    float unk100;
    float unk104;
    u8 unk108[0x4];
    float unk10c;
    s32 unk110;
    s32 unk114;
    s32 unk118;
    s8 unk11c;
    s8 unk11d;
    u8 unk11e[0x5A];
    s32 field_modifier;
    void* motion_set;
    BattleObject* motion;
    void* unk184;
    BattleObject* ground;
    void* file;
    s32 unk190;
    LibHeightGridTransform* height_grid;
    void* unk198;
    void* unk19c;
    s32 unk1a0;
    s32 unk1a4;
    s32 unk1a8;
    u32 unk1ac;
    u8 unk1b0;
    u8 unk1b1[0x3];
    float min_x;
    float max_x;
    float min_z;
    float max_z;
#ifdef SO3_BATTLE_3253
    u8 unk1c4[0x8];
#else
    u8 unk1c4[0xC];
    float unk1d0;
    float unk1d4;
    float unk1d8;
    u8 unk1dc[0x4];
    float unk1e0;
    float unk1e4;
    float unk1e8;
#endif
    s32 dim_request_count;
    u8 is_ready;
    s8 is_dimmed;
    u8 unk1f2[0x2];
    s32 unk1f4;
    u8 unk1f8[0x8];
};

/** Entry of BattleRockEmitter. */
struct BattleRockPath
{
    FieldVec4A start;
    FieldVec4A directions[4];
    u8 unk50[0x10];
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
