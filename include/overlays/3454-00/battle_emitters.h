#ifndef SO3_OVERLAYS_3454_00_BATTLE_EMITTERS_H
#define SO3_OVERLAYS_3454_00_BATTLE_EMITTERS_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"

class LibImageModel;

/** Members of BattleImageModelOwner in front of its vtable pointer. */
struct BattleImageModelOwnerData
{
    LibImageModel* model;
    void* grid;
    s8 unk08;
    u8 unk09[0x3];
};

/** Second base of the battle objects that own an image model, with vtable D_15EDA0. */
class BattleImageModelOwner : public BattleImageModelOwnerData
{
public:
    BattleImageModelOwner()
    {
        model = 0;
        grid = 0;
        unk08 = 0;
    }

    virtual ~BattleImageModelOwner()
    {
    }

    virtual s32 create_model(const void* settings) = 0;

    virtual void set_default_settings(void* settings) = 0;

    virtual void count_live_cells();

    virtual s32 has_live_cells();
};

/** Base of BattleBreathObject, with vtable D_15EE90. */
class BattleTimedEmitter : public LibListObject
{
public:
    BattleTimedEmitter()
    {
        lifetime = -1.0f;
        age = 0.0f;
        interval = 1.0f;
        interval_timer = 0.0f;
        pause_mask = 0;
        is_ending = 0;
#ifndef SO3_BATTLE_3253
        is_released = 0;
#endif
    }

    virtual ~BattleTimedEmitter()
    {
    }

    /** @brief Count the lifetime and the interval of func_slot1C, or end the object once func_slot20 says so. */
    virtual void update();

    virtual s32 get_default_list_kind()
    {
        return 4;
    }

    virtual void emit() = 0;

    virtual bool has_finished() = 0;

    virtual void release();

    virtual void stop();

    s32 pool;
    s32 slot;
    float lifetime;
    float age;
    float interval;
    float interval_timer;
    u8 pause_mask;
#ifndef SO3_BATTLE_3253
    u8 is_released;
#endif
    u8 is_ending;
#ifdef SO3_BATTLE_3253
    u8 unk2f[0x2];
#else
    u8 unk2f[0x1];
#endif
};

/** Second base of the battle objects that draw their image model, with vtable D_16E590. */
class BattleSparkEmitter : public BattleImageModelOwner
{
public:
    BattleSparkEmitter();

    virtual ~BattleSparkEmitter();

    virtual s32 create_model(const void* settings);

    virtual void set_default_settings(void* settings);
};

/** Listed battle object with a drawn image model, with vtable D_15EE40. */
class BattleTimedSparkEmitter : public BattleTimedEmitter, public BattleSparkEmitter
{
public:
    virtual ~BattleTimedSparkEmitter()
    {
    }

    virtual void emit();

    virtual bool has_finished();
};

/** Listed battle object that func_slot20 ends, with vtable D_15ED70. */
class BattlePooledEffect : public LibListObject
{
public:
    BattlePooledEffect()
    {
        pool = -1;
        slot = -1;
        sound_handles = 0;
        sound_count = 0;
#ifndef SO3_BATTLE_3253
        is_released = 0;
#endif
    }

    virtual ~BattlePooledEffect();

    virtual s32 get_default_list_kind();

    virtual void update();

    virtual void func_slot1C() = 0;

    virtual void release();

    s32 pool;
    s32 slot;
    s32 sound_handles;
    s32 sound_count;
    u8 pause_mask;
    s8 is_released;
    u8 unk26[0x2];
};

#endif
