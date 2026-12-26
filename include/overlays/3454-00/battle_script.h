#ifndef SO3_OVERLAYS_3454_00_BATTLE_SCRIPT_H
#define SO3_OVERLAYS_3454_00_BATTLE_SCRIPT_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/lib/clip_region.h"

class BattleActor;
class BattleEffect;
struct BattleIndexedData;

/** Effect started by a script, with the place where it was registered. */
struct BattleMagicScriptEffect
{
    BattleEffect* effect;
    s16 slot;
    s16 pool;
};

/** Plays the effect of a used item: the file with the item effects, the actor hit and the actor who used the item. */
class BattleItemEffectPlayer
{
public:
    BattleItemEffectPlayer()
    {
        data = 0;
#ifndef SO3_BATTLE_3253
        user = 0;
        target = 0;
#endif
    }

#ifndef SO3_BATTLE_3253
    ~BattleItemEffectPlayer();

#endif

    /**
     * @brief Apply the effect of an item to an actor: HP and MP, cures, revival, protection, status changes or an instant defeat.
     * @param effect_id Number of the item effect.
     * @param target Actor that is changed.
     * @param source Actor that used the item.
     */
    void apply_item_effect(s32 effect_id, BattleActor* target, void* source);

    /**
     * @brief Change the HP and MP of the target, play the matching sound and count a loss for the trophies.
     * @param hp_change HP to add, negative for damage.
     * @param mp_change MP to add, negative for damage.
     */
    void change_hp_mp(s32 hp_change, s32 mp_change);

    /**
     * @brief Change the HP and MP of the target by a share of their maximum.
     * @param hp_percent Percent of the maximum HP, negative to take them away.
     * @param mp_percent Percent of the maximum MP, negative to take them away.
     */
    void change_hp_mp_by_percent(s32 hp_percent, s32 mp_percent);

    /**
     * @brief Shake the pad of the player who controls the target and play the voice of a hurt character.
     * @param damage HP and MP lost. Below zero only the voice may play.
     */
    void react_to_item_damage(s32 damage);

    /**
     * @brief Fill the fury of the target. With the given chance the target also loses half of its HP.
     * @param hp_loss_chance Chance in percent to lose half of the HP.
     */
    void refill_fury(u32 hp_loss_chance);

    /** @brief Free the index of the file with the item effects. */
    void release_item_effect_data();

    /**
     * @brief Make the index of the file with the item effects.
     * @param file File to index.
     */
    void set_item_effect_data(void* file);

    void show_item_found(BattleActor* actor);

    /**
     * @brief Play the effect that belongs to a message about an item.
     * @param message Message to show.
     * @param target Actor that is changed.
     * @param source Actor that used the item.
     * @param plays_effect Nonzero to play the effect.
     * @param notifies Nonzero to show the message too.
     */
    void show_item_result(s32 message, BattleActor* target, BattleActor* source, s32 plays_effect, s32 notifies);

    void start_item_blast_on_all(s32 kind, s32 hp_damage, s32 mp_damage);

    void start_item_blast_on_enemies(s32 kind, s32 hp_damage, s32 mp_damage);

    void start_item_status_blast(s32 kind);

    /**
     * @brief Throw a battle sphere from above the actor in the direction it faces. The right stick gives the ball its spin.
     * @param thrower Actor that throws.
     * @param unused Not used.
     * TODO: My guess is that the value from the right stick is a spin; it is only passed on to the ball.
     */
    void throw_item_ball(BattleActor* thrower, s32 unused);

    /**
     * @brief Try out the item effects with the second pad. While a button is held, the digits of a message number can be changed; otherwise
     * three other buttons play the message.
     */
    void func_0036AEB0();

    BattleIndexedData* data;
    BattleActor* target;
    BattleActor* user;
};

class BattleActor;
class BattleModelObject;
class BattleSequencer;

/** Runs the script of one spell, with vtable D_16BFF0 in main data. */
class BattleMagicScript : public LibListObject
{
public:
    BattleMagicScript();

    virtual ~BattleMagicScript();

    /** Update a spell: play the voice, run the handler of the spell and release the file and the sequence once it has ended. */
    virtual void update();

    /** @brief Start the effect of Angel Feather on every target and apply the spell to it. */
    void create_angel_feather_effects();

    /** @brief Start the effect of Antidote on every target and apply the spell to it. */
    void create_antidote_effects();

    void create_blood_scylla();

    /** @brief Start the effect of Cure Condition on every target and apply the spell to it. */
    void create_cure_condition_effects();

    void create_dark_circle();

    /** @brief Start the attack of Deep Freeze on the ground below the first target, with its sequence. */
    void create_deep_freeze_attack();

    /** @brief Start the attack of Earth Grave in front of the caster. It hits in three windows. */
    void create_earth_grave_attack();

    /** @brief Start the explosion on the ground below the first target, with its own copy of the hit shape and with its sequence. */
    void create_explosion();

    /** @brief Start one light for every target, about 800 units away in a random direction above it. */
    void create_fairy_lights();

    void create_gravitation_effect();

    /** @brief Start the effect of Growth on every target and apply the spell to it. */
    void create_growth_effects();

    /** @brief Apply Healing to the first target and show the particles around it, scaled to its size. */
    void create_healing_effect();

    /** @brief Start the attack of Ifrit Sword at the caster, with four windows in which it hits. */
    void create_ifrit_sword_attack();

    /** @brief Shoot the lightning of Lightning Blast from the hand of the caster toward the first target. */
    void create_lightning_blast();

    /** @brief Start the effect of Protection on every target and apply the spell to it. */
    void create_protection_effects();

    void create_raze_dead_effect();

    /** @brief Start the effect of Reflection on every target and apply the spell to it. */
    void create_reflection_effects();

    /** @brief Start the attack of Rock Rain on the ground below the first target. */
    void create_rock_rain_attack();

    /** @brief Start the effect of Silence on every target and apply the spell to it. */
    void create_silence_effects();

    /** @brief Start the attack of Southern Cross on the ground below the caster. */
    void create_southern_cross_attack();

    void create_thunder_flare();

    /** @brief Start the attack of Thunder Strike on the ground below the first target, with four windows in which it hits. */
    void create_thunder_strike_attack();

    /** @brief Run the spell Angel Feather. It ends when the effects of all targets are over; the caster is free after 60 ticks. */
    void update_angel_feather_spell();

    /** @brief Run the spell Antidote. It ends when the effects of all targets are over; the caster is free after 60 ticks. */
    void update_antidote_spell();

    /** @brief Run the spell Blood Scylla. The caster is free after 360 ticks, or earlier when the battle is over, and the spell ends after 570. */
    void update_blood_scylla_spell();

    /** @brief Run the spell Cure Condition. It ends when the effects of all targets are over; the caster is free after 60 ticks. */
    void update_cure_condition_spell();

    /** @brief Run the spell Dark Circle. The caster is free after 120 ticks, or earlier when the battle is over, and the spell ends after 420. */
    void update_dark_circle_spell();

    /** @brief Run the spell Deep Freeze. It ends when the attack is over; the caster is free after 120 ticks. */
    void update_deep_freeze_spell();

    /** @brief Run the spell Earth Grave. The caster is free after 90 ticks, or earlier when the battle is over, and the spell ends after 420. */
    void update_earth_grave_spell();

    /** @brief Run the spell Explosion. It ends when the effect is over; the caster is free after 120 ticks, or at once when the script has no start rings. */
    void update_explosion_spell();

    /** @brief Run the spell Fairy Light. It ends when the lights of all targets are over; the caster is free after 60 ticks. */
    void update_fairy_light_spell();

    /** @brief Run the spell Gravitation. The caster is free after 120 ticks and the spell ends after 720. */
    void update_gravitation_spell();

    /** @brief Run the spell Gremlin Lair. It ends when the gate and all creatures are gone; the caster is free after 180 ticks. */
    void update_gremlin_lair_spell();

    /** @brief Run the spell Growth. It ends when the effects of all targets are over; the caster is free after 60 ticks. */
    void update_growth_spell();

    /** @brief Run the spell Healing. The caster is free after 60 ticks and the spell ends after 240. */
    void update_healing_spell();

    /** @brief Run the spell Ifrit Sword. The caster is free after 180 ticks and the spell ends after 420. */
    void update_ifrit_sword_spell();

    /** @brief Run the spell Lightning Blast. It ends when the lightning is over; the caster is free after 45 ticks. */
    void update_lightning_blast_spell();

    /** @brief Run the spell Protection. It ends when the effects of all targets are over; the caster is free after 60 ticks. */
    void update_protection_spell();

    /** @brief Run the spell Raze Dead. It ends when its effect is over; the caster is free after 60 ticks. */
    void update_raze_dead_spell();

    /** @brief Run the spell Reflection. It ends when the effects of all targets are over; the caster is free after 60 ticks. */
    void update_reflection_spell();

    /** @brief Run the spell Rock Rain. The caster is free after 150 ticks and the spell ends after 600. */
    void update_rock_rain_spell();

    /** @brief Run the spell Silence. It ends when the effects of all targets are over; the caster is free after 60 ticks. */
    void update_silence_spell();

    /** @brief Run the spell Southern Cross. The caster is free after 180 ticks and the spell ends after 360. */
    void update_southern_cross_spell();

    /** @brief Run the spell Thunder Flare. It ends when the effect is over; the caster is free after 150 ticks. */
    void update_thunder_flare_spell();

    /** @brief Run the spell Thunder Strike. The caster is free after 240 ticks and the spell ends after 360. */
    void update_thunder_strike_spell();

    u8 step;
    u8 step_count;
    u8 shot_total;
    s8 chain_bonus;
    float timer;
    float second_timer;
    float step_delay;
    s32 shot_interval;
    s32 unk28;
    s32 unk2c;
    s32 unk30;
    s32 unk34;
    s32 unk38;
    s32 unk3c;
    s32 unk40;
    s32 unk44;
    BattleSequencer* sequencer;
    s32 file;
    s32 file_index;
    BattleActor* caster;
    BattleModelObject* targets[29];
    s32 target_count;
    s32 unkd0;
    u8 voice_state;
    u8 spell;
    union
    {
        u8 unkd6;
        struct
        {
            u8 is_running : 1;
            u8 is_caster_free : 1;
            u8 is_reserved : 1;
            u8 is_file_borrowed : 1;
            u8 is_finished : 1;
            u8 can_play_voice : 1;
            u8 is_chained : 1;
            u8 bit7 : 1;
        } state;
    };
    u8 unkd7[0x1];
    BattleIndexedData data;
    BattleMagicScriptEffect effects[64];
};

#endif
