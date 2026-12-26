#ifndef SO3_OVERLAYS_3454_00_BATTLE_ATTACK_H
#define SO3_OVERLAYS_3454_00_BATTLE_ATTACK_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"

/** One range of animation frames in which an attack can hit. The flags say which values replace the attacker's own. */
struct BattleAttackWindow
{
    enum
    {
        OVERRIDES_KNOCKBACK = 0x01,
        OVERRIDES_HIT_SOUND = 0x02,
        OVERRIDES_KNOCKBACK_POWER = 0x04,
        OVERRIDES_KNOCKBACK_RESISTANCE = 0x08,
        OVERRIDES_DOWN_CHANCE = 0x10,
        HITS_SILENTLY = 0x20
    };

    float knockback_forward;
    float knockback_up;
    s32 hit_sound;
    s32 knockback_power;
    s32 knockback_resistance;
    s32 down_chance;
#ifndef SO3_BATTLE_3253
    float power_rate;
#endif
    float start_frame;
    float end_frame;
    u8 override_flags;
    u8 shape_mask;
    u8 is_enabled;
};

/** An attack that hits while its animation is inside one of up to ten windows. The vtable is D_170160 in main data. */
class BattleGeneralAttack : public BattleEffect
{
public:
    enum
    {
        WINDOW_COUNT = 10
    };

    BattleGeneralAttack();

    virtual ~BattleGeneralAttack()
    {
    }

    virtual void update();

    virtual u8 load(void* value0, s32 value1, s32 value2, s32 value3);

    virtual void on_hit_actor();

    /** @brief End the hit test of the cord when it touches the ground. It counts as a hit without an actor. */
    void end_beyond_lure_on_ground();

    /** @brief End the hit test of the cord when it touches a field object. It counts as a hit without an actor. */
    void end_beyond_lure_on_object();

    /**
     * @brief Load the attack and choose how it hits.
     * @param model_data Model file.
     * @param animation_data Animation file, or zero.
     * @param shape_data Hit shape file, or zero.
     * @param owns_shape_data Nonzero to free the shape file with the effect.
     * @return Whether loading worked.
     */
    s32 load_been_bugger_effect(void* model_data, s32 animation_data, s32 shape_data, s32 owns_shape_data);

    /**
     * @brief Load the attack so that it hits one target only, of any kind.
     * @param model_data Model file.
     * @param animation_data Animation file, or zero.
     * @param shape_data Hit shape file, or zero.
     * @param owns_shape_data Nonzero to free the shape file with the effect.
     * @return Whether loading worked.
     */
    s32 load_beyond_lure(void* model_data, s32 animation_data, s32 shape_data, s32 owns_shape_data);

    /**
     * @brief Load the attack so that it can hit several actors.
     * @param model_data Model file.
     * @param animation_data Animation file, or zero.
     * @param shape_data Hit shape file, or zero.
     * @param owns_shape_data Nonzero to free the shape file with the attack.
     * @return Whether loading worked.
     */
    u8 load_general_attack(void* model_data, s32 animation_data, s32 shape_data, s32 owns_shape_data);

    /**
     * @brief Load a motion into a slot of a body.
     * @param data Motion data, or 0.
     * @param slot Slot to fill.
     * @param motion Motion number for the slot.
     * @param replace Nonzero to free the old motion first.
     * @return Nonzero if it was loaded.
     */
    u8 load_motion(s32 data, u32 slot, u8 motion, s32 replace);

    /**
     * @brief Turn the attack like its owner and put it on the ground at one of the listed distances.
     * @param index Distance to use.
     */
    void place_uraouka_sakkou(s32 index);

    /**
     * @brief Start a sequence that belongs to the effect.
     * @param data Sequence data.
     * @param stays_in_place Zero to play from the effect, nonzero to play from the place where the effect is now.
     */
    void start_effect_sequencer(void* data, s32 stays_in_place);

    /**
     * @brief Add a window of animation frames in which the attack can hit.
     * @param shape_mask Shapes of the attack that are tested, one bit each.
     * @param start_frame First frame that hits.
     * @param end_frame Last frame that hits.
     * @return Index of the window.
     */
    s32 add_window(s32 shape_mask, float start_frame, float end_frame);

#ifndef SO3_BATTLE_3253
    /**
     * @brief Scale the power of one hit window.
     * @param index Hit window.
     * @param rate Power rate, one for full power.
     */
    void set_window_power_rate(s32 index, float rate);
#endif

    /**
     * @brief Replace the chance to knock the target down for a range of hit windows.
     * @param first First window.
     * @param last Last window, included.
     * @param chance Chance out of 255.
     */
    void set_windows_down_chance(s32 first, s32 last, s32 chance);

    /**
     * @brief Use one knockback resistance for every hit window that was added.
     * @param resistance Knockback resistance.
     */
    void set_all_windows_resistance(s32 resistance);

    /**
     * @brief Replace the chance that a hit knocks the target down.
     * @param index Hit window.
     * @param chance Chance out of 255.
     */
    void set_window_down_chance(s32 index, s32 chance);

    /**
     * @brief Replace the knockback resistance that the target's record would give.
     * @param index Hit window.
     * @param resistance Knockback resistance.
     */
    void set_window_knockback_resistance(s32 index, s32 resistance);

    /**
     * @brief Replace the knockback power that the attacker's record would give.
     * @param index Hit window.
     * @param power Knockback power.
     */
    void set_window_knockback_power(s32 index, s32 power);

    /**
     * @brief Replace the hit sound of one hit window.
     * @param index Hit window.
     * @param sound Sound to play on a hit.
     */
    void set_window_sound(s32 index, s32 sound);

    /**
     * @brief Replace the knockback of one hit window.
     * @param index Hit window.
     * @param forward Push away from the hit.
     * @param up Push upward.
     */
    void set_window_knockback(s32 index, float forward, float up);

    /**
     * @brief Make the hits of one window silent.
     * @param index Hit window.
     */
    void silence_window(s32 index);

    /**
     * @brief Turn all ten hit windows on or off.
     * @param enabled Nonzero to let the windows hit.
     */
    void set_windows_enabled(u8 enabled);

    /**
     * @brief Let one hit window hit.
     * @param index Hit window.
     */
    void enable_window(s32 index)
    {
        windows[index].is_enabled = 1;
    }

    BattleAttackWindow windows[WINDOW_COUNT];
    s32 window_count;
    u8 hit_target_flags;
    u8 window_index;
    u8 has_hit;
#ifndef SO3_BATTLE_3253
    u8 has_hit_target;
#endif
    u8 ends_with_animation;
    u8 releases_at_end;
#ifdef SO3_BATTLE_3253
    u8 unk5fa[0xF];
#else
    u8 unk5fa[0x6];
#endif
};

#endif
