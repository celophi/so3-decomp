#ifndef SO3_OVERLAYS_3454_00_BATTLE_MODEL_SETTINGS_H
#define SO3_OVERLAYS_3454_00_BATTLE_MODEL_SETTINGS_H

#include "types.h"

/** First 0x18 bytes of BattleModelSettings: its data ahead of the vtable pointer. */
struct BattleModelSettingsData
{
    s32 pool;
    s32 slot;
    s32 end_mode;
    float end_limit;
    float unk2a0;
    u8 effect_pause_mask;
    u8 is_released;
    u8 unk2a6[0x2];
};

/** Second base of the battle models, filters and effects, with vtable D_16F670 in main data. */
class BattleModelSettings : public BattleModelSettingsData
{
public:
    BattleModelSettings()
    {
        pool = -1;
        slot = -1;
        end_mode = 0;
        end_limit = 0;
        unk2a0 = -1.0f;
        effect_pause_mask = 0;
#ifndef SO3_BATTLE_3253
        is_released = 0;
#endif
    }

    void set_range(s32 value, float value2)
    {
        end_mode = value;
        end_limit = value2;
    }

    /**
     * @brief Report whether the effect is supported.
     * @return Always one here.
     */
    virtual bool owner_slot08();

    /** @brief Release the loaded resource. */
    virtual void release();
};

#endif
