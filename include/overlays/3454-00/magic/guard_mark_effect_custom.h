#ifndef SO3_OVERLAYS_3454_00_MAGIC_GUARD_MARK_EFFECT_CUSTOM_H
#define SO3_OVERLAYS_3454_00_MAGIC_GUARD_MARK_EFFECT_CUSTOM_H

#include "types.h"
#include "overlays/3454-00/battle_emitters.h"

struct Battle37CE00Object3;
struct Battle37CFD0Object6;
struct Battle37D400Object5;
class BattleActor;

struct Battle37CB90Object5;
class Battle37CE00Object;

/** Marks around an actor that an item protects, with vtable D_16BF60 in main data. */
class BattleItemProtectionEffect : public BattlePooledEffect
{
public:
    virtual ~BattleItemProtectionEffect();

    /** Update the effect of an item that protects from a status: send out six waves one after another, dim the light and end after 90 ticks. */
    virtual void update();

    /** Answer one for the item effects. */
    virtual s32 create();

    u8 unk28[0xCC];
    Battle37CB90Object5* unkf4[6];
    Battle37CE00Object* unk10c;
    u8 unk110[0x4];
    float unk114;
    u8 unk118;
    u8 unk119;
    u8 unk11a[0x6];
    float unk120[1];
};

/**
 * @brief Move the light to one of the six points and start the wave there. Later points are weaker.
 * @param self Effect to work on.
 * @param index Number of the point.
 */
void start_protection_wave(Battle37CE00Object3* self, s32 index);

/**
 * @brief Pick a random point around the actor and make the wave model that will be shown there.
 * @param self Effect to work on.
 * @param index Number of the point.
 * @return Whether the wave model was made.
 */
bool create_protection_wave_ring(Battle37CFD0Object6* self, s32 index);

/**
 * @brief Construct the protection effect around an actor, with a random first angle and a light in the given color.
 * @param self Effect to construct.
 * @param actor Actor in the middle.
 * @param color Color of the waves and of the light.
 * @return The effect.
 */
s32 func_0037D400(Battle37D400Object5* self, BattleActor* actor, u32 color);

#endif
