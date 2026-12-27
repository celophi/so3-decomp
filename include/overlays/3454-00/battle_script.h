#ifndef SO3_OVERLAYS_3454_00_BATTLE_SCRIPT_H
#define SO3_OVERLAYS_3454_00_BATTLE_SCRIPT_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_effect_body.h"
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
    enum
    {
        CLIP_COUNT = 8,
        TARGET_COUNT = 11,
        EFFECT_COUNT = 32,
        POINT_COUNT = 8
    };

    /** States of the caster's voice. */
    enum
    {
        VOICE_IDLE,
        VOICE_CHOOSING,
        VOICE_WAITING,
        VOICE_PLAYING,
        VOICE_DONE
    };

    BattleMagicScript();

    virtual ~BattleMagicScript();

    /** Update a spell: play the voice, run the handler of the spell and release the file and the sequence once it has ended. */
    virtual void update();

    /**
     * @brief Play the voice of the caster during a spell: choose one of the clips in the file, wait for its time, play it and wait for its end.
     */
    void update_voice();

    /** @brief Mark the spell as ended and forget its data. */
    void end();

    /**
     * @brief Give the script the file of its spell and list the voice clips in it with their delays.
     * @param file File of the spell.
     * @param is_borrowed Nonzero if somebody else frees the file.
     * @return One if the file could be used, zero otherwise.
     */
    s32 set_file(void* file, s32 is_borrowed);

    /**
     * @brief Set the targets of a spell.
     * @param count Number of targets. Only the first eleven are used.
     * @param targets Actors to aim at.
     */
    void set_targets(s32 count, BattleActor** targets);

    /** @brief Release the effects of the script and set every value back for the next spell. */
    void reset();

    /**
     * @brief Empty the effect list of the script.
     * @param deletes_effects Nonzero to delete the effects first, zero to only clear the list.
     */
    void release_effects(s32 deletes_effects);

    /** @brief Start the rain on the first target, with its sequence. */
    void create_acid_rain();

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

    /** @brief Shoot one to four bolts by the level of the spell. They leave the hand of the caster in different directions. */
    void create_fire_bolts();

    void create_gravitation_effect();

    /** @brief Open the gate of Gremlin Lair in front of the caster. The level of the spell gives the number of creatures. */
    void create_gremlin_lair_gate();

    /** @brief Start the effect of Growth on every target and apply the spell to it. */
    void create_growth_effects();

    /** @brief Apply Healing to the first target and show the particles around it, scaled to its size. */
    void create_healing_effect();

    /**
     * @brief Shoot the next needle. The first one flies straight at the target and brings the particles for all; the others stray a little.
     */
    void create_ice_needle();

    /** @brief Start the attack of Ifrit Sword at the caster, with four windows in which it hits. */
    void create_ifrit_sword_attack();

    /** @brief Shoot the lightning of Lightning Blast from the hand of the caster toward the first target. */
    void create_lightning_blast();

#ifdef SO3_BATTLE_3253
    /**
     * @brief Show the spinning rings of a spell that starts. They face the way the caster does and their color depends on its side.
     * @param delay Time before the rings appear.
     */
    void create_magic_start_rings(float delay);
#else
    /**
     * @brief Show the spinning rings of a spell that starts. Their color depends on the side of the caster.
     * @param direction Direction the rings face, or null for the direction of the caster.
     * @param delay Time before the rings appear.
     */
    void create_magic_start_rings(FieldVec4A* direction, float delay);
#endif

    /** @brief Drop the weight of Press on the first target. */
    void create_press_effect();

    /** @brief Start the effect of Protection on every target and apply the spell to it. */
    void create_protection_effects();

    /** @brief Shoot the bullet from the hand of the caster to a place high above the first target. */
    void create_ray_bullet();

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

    /** @brief Run the spell Acid Rain. It ends when the effect is over; the caster is free after 60 ticks. */
    void update_acid_rain_spell();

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

    /** @brief Run the spell Fire Bolt: shoot the bolts with a wave at the hand of the caster and end when all bolts are gone. */
    void update_fire_bolt_spell();

    /** @brief Run the spell Gravitation. The caster is free after 120 ticks and the spell ends after 720. */
    void update_gravitation_spell();

    /** @brief Run the spell Gremlin Lair. It ends when the gate and all creatures are gone; the caster is free after 180 ticks. */
    void update_gremlin_lair_spell();

    /** @brief Run the spell Growth. It ends when the effects of all targets are over; the caster is free after 60 ticks. */
    void update_growth_spell();

    /** @brief Run the spell Healing. The caster is free after 60 ticks and the spell ends after 240. */
    void update_healing_spell();

    /** @brief Run the spell Ice Needles: shoot 5 to 10 needles by the level of the spell, show where they break and end when all are gone. */
    void update_ice_needle_spell();

    /** @brief Run the spell Ifrit Sword. The caster is free after 180 ticks and the spell ends after 420. */
    void update_ifrit_sword_spell();

    /** @brief Run the spell Lightning Blast. It ends when the lightning is over; the caster is free after 45 ticks. */
    void update_lightning_blast_spell();

    /**
     * @brief Run the spell Meteor Swarm: dim the field, let 12 to 20 meteors fall by the level of the spell, light the field up again and end.
     */
    void update_meteor_swarm_spell();

    /** @brief Run the spell Press: drop the weight, send three bunnies away from where it landed and end when they are gone. */
    void update_press_spell();

    /** @brief Run the spell Protection. It ends when the effects of all targets are over; the caster is free after 60 ticks. */
    void update_protection_spell();

    /**
     * @brief Run the spell Ray: shoot the bullet, open the circle in the sky and the one on the ground when it has arrived, and end after them.
     */
    void update_ray_spell();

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

    /**
     * @brief Forget the sequencer and let it end after a delay.
     * @param delay Time in ticks.
     */
    void release_sequencer(s32 delay)
    {
        if (sequencer != 0)
        {
            g_battle->app->sequencers->schedule_release(sequencer, delay);
            sequencer = 0;
        }
    }

    u8 step;
    u8 step_count;
    u8 shot_total;
    u8 chain_bonus;
    float timer;
    float second_timer;
    float step_delay;
    float shot_interval;
    float clip_delays[CLIP_COUNT];
    BattleSequencer* sequencer;
    s32 file;
    BattleIndexedDataBlock* file_data;
    BattleActor* caster;
    BattleActor* targets[TARGET_COUNT];
    s32 clip_sizes[CLIP_COUNT];
    s32 clips[CLIP_COUNT];
    s32 clip_count;
    s32 clip;
    s32 target_count;
    s32 voice_sound;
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
    BattleMagicScriptEffect effects[EFFECT_COUNT];
    FieldVec4A directions[POINT_COUNT];
    FieldVec4A positions[POINT_COUNT];
};

#endif
