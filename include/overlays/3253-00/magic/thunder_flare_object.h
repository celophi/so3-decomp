#ifndef SO3_OVERLAYS_3253_00_MAGIC_THUNDER_FLARE_OBJECT_H
#define SO3_OVERLAYS_3253_00_MAGIC_THUNDER_FLARE_OBJECT_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"

struct Battle37DC70Object5;
struct Battle37E2E0Object2;
class Battle37E5E0Object3;
class Battle37FD20Object2;
class Battle37FD20Object3;
class Battle37FD20Object4;

/** Battle object with vtable D_165D70 in main data. */
class BattleThunderFlareEffect : public BattleEffect
{
public:
    BattleThunderFlareEffect()
    {
        glow = 0;
        light = 0;
        inner_thunder = 0;
        bolts = 0;
        sparks = 0;
        has_final_hit = 0;
        reports_failed_bolts = 1;
        state = 0;
    }

    virtual ~BattleThunderFlareEffect();

    virtual void update();

    virtual void fade_out();

    virtual u8 load(void* value0, s32 value1, s32 value2, s32 value3);

    /**
     * @brief Make the lightning that strikes out of the ball.
     * @param height Not used.
     */
    void create_thunder_flare_bolts(float height);

    /**
     * @brief Send out two crossing shock waves from the ball of lightning.
     * @param is_last Zero for the waves while the ball works, nonzero for the last ones.
     */
    void create_thunder_flare_shock_waves(u8 is_last);

    /** @brief Let the beam shrink away: a beam that still works skips to its end. Count the ticks since then. */
    void fade_out_thunder_flare();

    /**
     * @brief Empty the effect list of the script.
     * @param releases_effects Nonzero to release the effects first, zero to only clear the list.
     */
    void release_script_effects(s32 releases_effects);

    FieldVec4A base_position;
    void* glow;
    Battle37E5E0Object3* light;
    Battle37FD20Object2* inner_thunder;
    Battle37FD20Object3* bolts;
    Battle37FD20Object4* sparks;
    s32 thunder_texture;
    u8 unk488[0x4];
    u8 thunder_image[0x8];
    u8 has_final_hit;
    u8 restarts_sparks;
    u8 reports_failed_bolts;
    u8 unk497[0x9];
};

/**
 * @brief Hit every living actor inside the ball of lightning whose hit timer is over.
 * @param self Effect to work on.
 * @param power Power of the hit, 256 is normal.
 */
void hit_actors_with_thunder_flare(Battle37DC70Object5* self, s32 power);

/**
 * @brief Make the particles that fly around the ball of lightning.
 * @param self Effect to work on.
 */
void create_thunder_flare_sparks(Battle37E2E0Object2* self);

#endif
