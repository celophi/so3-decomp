#ifndef SO3_OVERLAYS_3454_00_BATTLE_MODEL_SETTINGS_H
#define SO3_OVERLAYS_3454_00_BATTLE_MODEL_SETTINGS_H

#include "types.h"

/** First 0x18 bytes of BattleModelSettings: its data ahead of the vtable pointer. */
struct BattleModelSettingsData
{
    s32 unk290;
    s32 unk294;
    s32 unk298;
    float unk29c;
    float unk2a0;
    u8 unk2a4;
    u8 unk2a5;
    u8 unk2a6[0x2];
};

/** Second base of the battle models, filters and effects, with vtable D_16F670 in main data. */
class BattleModelSettings : public BattleModelSettingsData
{
public:
    BattleModelSettings()
    {
        unk290 = -1;
        unk294 = -1;
        unk298 = 0;
        unk29c = 0;
        unk2a0 = -1.0f;
        unk2a4 = 0;
#ifndef SO3_BATTLE_3253
        unk2a5 = 0;
#endif
    }

    void set_range(s32 value, float value2)
    {
        unk298 = value;
        unk29c = value2;
    }

    /**
     * @brief Report whether the effect is supported.
     * @return Always one here.
     */
    virtual s32 owner_slot08();

    /** @brief Release the loaded resource. */
    virtual void release();
};

#endif
