#ifndef SO3_OVERLAYS_3454_00_BATTLE_EFFECT_SETTINGS_H
#define SO3_OVERLAYS_3454_00_BATTLE_EFFECT_SETTINGS_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"

class BattleActor;
class BattleEffect;
class BattleGeneralAttack;
struct BattleIndexedData;

/**
 * Settings of an effect to create. The entries are numbers in the data, or addresses of the files when there is no data. The slot, pool and serial
 * number are filled in when the effect is made.
 */
class BattleEffectSettings
{
public:
    BattleEffectSettings()
    {
        emitter_count = 0;
        parent = 0;
        direction = 0;
        rotation = 0;
        loops = 0;
    }

    BattleIndexedData* data;
    s32 model_entry;
    s32 animation_entry;
    FieldVec4A* position;
    FieldVec4A* direction;
    FieldVec4A* rotation;
    BattleScene* parent;
    s32 emitter_count;
    BattleActor* attacker;
    BattleActor* target;
    s16 slot;
    s16 pool;
    s32 serial;
    u8 loops;
};

/** Settings of an attack to create. The slot, pool and serial number are filled in when the attack is made. */
class BattleAttackSettings
{
public:
    BattleAttackSettings()
    {
        emitter_count = 0;
        parent = 0;
        direction = 0;
        rotation = 0;
    }

    BattleIndexedData* data;
    s32 model_entry;
    s32 animation_entry;
    s32 shape_entry;
    FieldVec4A* position;
    FieldVec4A* direction;
    FieldVec4A* rotation;
    BattleScene* parent;
    s32 emitter_count;
    BattleActor* attacker;
    BattleActor* target;
    s32 attack_kind;
    s32 attack_index;
    float hit_interval;
    s16 slot;
    s16 pool;
    s32 serial;
};

/**
 * @brief Create an effect, load it and add it to the effect manager. The slot, pool and serial number are written back to the settings.
 * @param settings Settings of the new effect. They also receive its slot.
 * @return The effect, or null if it could not be made.
 */
BattleEffect* create_effect_from_settings(BattleEffectSettings* settings);

/**
 * @brief Create a general attack, load it and add it to the effect manager. The slot, pool and serial number are written back to the settings.
 * @param settings Settings of the new attack. They also receive its slot.
 * @return The attack, or null if it could not be made.
 */
BattleGeneralAttack* create_attack_from_settings(BattleAttackSettings* settings);

#endif
