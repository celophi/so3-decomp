#ifndef SO3_OVERLAYS_3454_00_SKILLS_ADRAY_H
#define SO3_OVERLAYS_3454_00_SKILLS_ADRAY_H

#include "types.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_object_ref.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_flight.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_player_actor.h"

struct Battle2F13A0Object;
struct Battle2F1CE0Object6;
struct Battle2F21C0Object6;
struct Battle2F28D0Object;
struct Battle2F2C80Object;
class FieldVec4A;

/** Battle object with vtable D_161B30 in main data. */
class BattleAdrayActor : public BattlePlayerActor
{
public:
    virtual ~BattleAdrayActor();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void update_attack();

    virtual void update_ability();

    /**
     * @brief Clean up after a battle skill or attack that was interrupted, then do what every player character does on a state change.
     * @param new_state State that begins.
     * @param old_state State that ends.
     */
    void change_adray_state(u8 new_state, s32 old_state);

    /**
     * @brief End the rush of Chaos Tide: set the last push, let the motion go on and release the wave.
     * @param speed Speed of the last push. Zero stops him.
     */
    void end_adray_chaos_tide_rush(float speed);

    /**
     * @brief Hit every opponent near a point with Chaos Tide. The rare version is stronger.
     * @param point Position in front of the actor.
     * @return Whether an actor was hit, or the battle is already over.
     */
    u8 hit_actors_with_adray_chaos_tide(FieldVec4A* point);

    /** @brief End the sequence and the effects that an earlier battle skill left behind. */
    void reset_adray_skill_effects();

    /** @brief Stop Emotion Torrent early. Effects that have already gone past their first phase keep running. */
    void stop_adray_emotion_torrent();

    /** @brief Fade out both effects of Emotion Torrent and forget them. */
    void stop_adray_emotion_torrent_effects();

    /** @brief Run Adray's attack 13, which hits the ground in front of him. */
    void update_adray_dash_attack();

    /** @brief Run Adray's Sirocco: one attack with a long hit window and a last hit that pushes the target up. */
    void update_adray_sirocco();

    /** @brief Run Adray's cast of a spell. His motion loops until the spell is finished. */
    void update_adray_spell();

    BattleEffectHandle<BattleGeneralAttack> skill_effect;
    BattleEffectHandle<BattleEffect> chaos_tide_effect;
    s32 unk2ed8;
    u8 unk2edc[0x8];
    s32 unk2ee4;
    u8 unk2ee8[0x8];
    BattleEffectHandle<BattleEffect> charge_effect;
    BattleEffectHandle<Battle2F13A0Object> shot;
    BattleEffectHandle<BattleEffect> titan_fist_effect;
    BattleEffectHandle<BattleEffect> sea_gate_effect;
    BattleEffectHandle<BattleEffect> emotion_torrent_effect;
    BattleEffectHandle<BattleEffect> element_effect;
    u8 unk2f38[0x8];
    FieldVec4A last_position;
    FieldVec4A rush_direction;
    float rush_time;
    u8 unk2f64[0xC];
};

/**
 * @brief Run Adray's charged shot: create the charge and the shot that starts from it.
 * @param self Actor to work on.
 */
void update_adray_charged_shot_attack(Battle2F1CE0Object6* self);

/**
 * @brief Run Adray's shot: an effect while he prepares, then a shot that flies straight at the target.
 * @param self Actor to work on.
 */
void update_adray_shot_attack(Battle2F21C0Object6* self);

/**
 * @brief Stop the battle skill early and fade out its effects.
 * @param self Actor to work on.
 * @param count Number of effects the skill uses.
 */
void stop_adray_skill(Battle2F28D0Object* self, s32 count);

void* construct_adray_actor(Battle2F2C80Object* self);

#endif
