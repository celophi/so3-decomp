#ifndef SO3_OVERLAYS_3454_00_BATTLE_STAGE_H
#define SO3_OVERLAYS_3454_00_BATTLE_STAGE_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"

/** Interface that samples a height, with vtable D_15EEE0 in main data. */
class BattleHeightSampler
{
public:
    virtual float sample_height(LibVector4* position) = 0;
};

/** Interface with vtable D_15EED0 in main data. */
class BattleLinkGround
{
public:
    virtual s32 test(const void* value, float* zero_output, float* small_output);
};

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
     * @return Height at the point; 0 without a grid.
     */
    virtual float sample_height(LibVector4* position)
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

    u8 unkd8[0xA0];
    s32 unk178;
    void* motion_set;
    BattleObject* motion;
    void* unk184;
    BattleObject* ground;
    void* file;
    u8 unk190[0x4];
    LibHeightGridTransform* height_grid;
    u8 unk198[0x1C];
    float unk1b4;
    float unk1b8;
    float unk1bc;
    float unk1c0;
#ifdef SO3_BATTLE_3253
    u8 unk1c4[0x8];
#else
    u8 unk1c4[0x28];
#endif
    s32 dim_request_count;
    u8 is_ready;
    s8 is_dimmed;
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
    u8 unk1[0x1F];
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

/** First 0x1C bytes of BattleClass15EEC0: its data ahead of the vtable pointer. */
struct BattleClass15EEC0Data
{
    u8 unk00[0x1C];
};

/** Extra base of BattleClass15F0C0, with vtable D_15EEC0 in main data. */
class BattleClass15EEC0 : public BattleClass15EEC0Data
{
public:
    /** @brief Nothing to do here. */
    virtual void func_slot08()
    {
    }
};

#endif
