#ifndef SO3_OVERLAYS_3253_00_ENEMIES_DRAGOON_H
#define SO3_OVERLAYS_3253_00_ENEMIES_DRAGOON_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"

struct Battle361930Object2;
class BattleBreathObject;
class BattleEffect;
class BattleGeneralAttack;

/** Battle object with vtable D_164DC0 in main data. */
class BattleDragoonActor : public BattleEnemyActor
{
public:
    BattleDragoonActor();

    virtual ~BattleDragoonActor();

    virtual void update();

    virtual void on_model_created();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void record_damage_dealt(void* value0, s32 value1, s32 value2, s32 value3, s32 value4, u8 value5);

    virtual void update_attack();

    virtual void update_skill_1();

    virtual void update_skill_2();

    virtual void update_skill_3();

    virtual void update_special_attack_1();

    s32 variant;
    BattleBreathObject* breaths[2];
    s32 strike_step;
    s32 magic_slot;
    BattleObjectRef<BattleGeneralAttack> attack;
    BattleObjectRef<BattleEffect> effect;
    u8 unk2fc4[0xC];
    FieldVec4A jump_start;
    FieldVec4A jump_end;
    float jump_frame;
    u8 unk2ff4[0xC];
};

/**
 * @brief Start a breath and store it in one of the two slots.
 * @param self Enemy that acts.
 * @param record Numbers of the settings, the texture and the sequence.
 * @param slot Slot 0, or 1 for the one that distorts the picture.
 */
void start_dragoon_breath(BattleDragoonActor* self, Battle361930Object2* record, s32 slot);

#endif
