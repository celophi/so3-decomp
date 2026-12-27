#ifndef SO3_OVERLAYS_3454_00_BATTLE_ACTOR_INLINES_H
#define SO3_OVERLAYS_3454_00_BATTLE_ACTOR_INLINES_H

#include "overlays/3454-00/battle_object.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/enemies/aqua_regia.h"
#include "overlays/3454-00/enemies/arc_demon.h"
#include "overlays/3454-00/enemies/attack_bot.h"
#include "overlays/3454-00/enemies/axe_beak.h"
#include "overlays/3454-00/enemies/azazel.h"
#include "overlays/3454-00/enemies/bat.h"
#include "overlays/3454-00/enemies/belial.h"
#include "overlays/3454-00/enemies/belzeber.h"
#include "overlays/3454-00/enemies/berserker.h"
#include "overlays/3454-00/enemies/big_foot.h"
#include "overlays/3454-00/enemies/bio_chimera.h"
#include "overlays/3454-00/enemies/blair.h"
#include "overlays/3454-00/enemies/bogle.h"
#include "overlays/3454-00/enemies/brass_dragon.h"
#include "overlays/3454-00/enemies/chameleon.h"
#include "overlays/3454-00/enemies/chimera.h"
#include "overlays/3454-00/enemies/cockatrice.h"
#include "overlays/3454-00/enemies/common_soldier.h"
#include "overlays/3454-00/enemies/crocell.h"
#include "overlays/3454-00/enemies/crystal_statue.h"
#include "overlays/3454-00/enemies/current_fish.h"
#include "overlays/3454-00/enemies/demon_imp.h"
#include "overlays/3454-00/enemies/demonic_hound.h"
#include "overlays/3454-00/enemies/dire_wolf.h"
#include "overlays/3454-00/enemies/dorado.h"
#include "overlays/3454-00/enemies/dragon_zombie.h"
#include "overlays/3454-00/enemies/dragoon.h"
#include "overlays/3454-00/enemies/earth_dragon.h"
#include "overlays/3454-00/enemies/earth_pluto.h"
#include "overlays/3454-00/enemies/executioner02.h"
#include "overlays/3454-00/enemies/executioner03.h"
#include "overlays/3454-00/enemies/fire_corpse.h"
#include "overlays/3454-00/enemies/first_luther.h"
#include "overlays/3454-00/enemies/floating_armor.h"
#include "overlays/3454-00/enemies/flying_knight.h"
#include "overlays/3454-00/enemies/frey.h"
#include "overlays/3454-00/enemies/gabriel_celesta.h"
#include "overlays/3454-00/enemies/ghostly_hag.h"
#include "overlays/3454-00/enemies/giant_bat.h"
#include "overlays/3454-00/enemies/giant_mantis.h"
#include "overlays/3454-00/enemies/giant_viper.h"
#include "overlays/3454-00/enemies/grape_vine.h"
#include "overlays/3454-00/enemies/greater_demon.h"
#include "overlays/3454-00/enemies/harpy.h"
#include "overlays/3454-00/enemies/huge_spider.h"
#include "overlays/3454-00/enemies/incapacitator.h"
#include "overlays/3454-00/enemies/iron_golem.h"
#include "overlays/3454-00/enemies/iseria_queen.h"
#include "overlays/3454-00/enemies/killer_wasp.h"
#include "overlays/3454-00/enemies/larva_crab.h"
#include "overlays/3454-00/enemies/lenneth.h"
#include "overlays/3454-00/enemies/lesser_demon.h"
#include "overlays/3454-00/enemies/lesser_eye.h"
#include "overlays/3454-00/enemies/lizard_man.h"
#include "overlays/3454-00/enemies/love_witch.h"
#include "overlays/3454-00/enemies/lucifer_after.h"
#include "overlays/3454-00/enemies/machine03.h"
#include "overlays/3454-00/enemies/machine05.h"
#include "overlays/3454-00/enemies/machine06.h"
#include "overlays/3454-00/enemies/machine07.h"
#include "overlays/3454-00/enemies/masque.h"
#include "overlays/3454-00/enemies/mechafly.h"
#include "overlays/3454-00/enemies/moth_giant.h"
#include "overlays/3454-00/enemies/mudman.h"
#include "overlays/3454-00/enemies/necromancer.h"
#include "overlays/3454-00/enemies/nobleman.h"
#include "overlays/3454-00/enemies/norton.h"
#include "overlays/3454-00/enemies/novas_blaze.h"
#include "overlays/3454-00/enemies/novice_fighter.h"
#include "overlays/3454-00/enemies/phantom_striker.h"
#include "overlays/3454-00/enemies/polyhedron.h"
#include "overlays/3454-00/enemies/porcupine.h"
#include "overlays/3454-00/enemies/proclaimer.h"
#include "overlays/3454-00/enemies/puppet_golem.h"
#include "overlays/3454-00/enemies/pyro_hydra.h"
#include "overlays/3454-00/enemies/ram_guardian.h"
#include "overlays/3454-00/enemies/riving_armor.h"
#include "overlays/3454-00/enemies/robinwind.h"
#include "overlays/3454-00/enemies/scorpion.h"
#include "overlays/3454-00/enemies/sg.h"
#include "overlays/3454-00/enemies/shadow_savant.h"
#include "overlays/3454-00/enemies/shellby.h"
#include "overlays/3454-00/enemies/shrieker.h"
#include "overlays/3454-00/enemies/skeleton_warrior.h"
#include "overlays/3454-00/enemies/slime.h"
#include "overlays/3454-00/enemies/soldier04.h"
#include "overlays/3454-00/enemies/soldier06.h"
#include "overlays/3454-00/enemies/sootie.h"
#include "overlays/3454-00/enemies/stag_beetle.h"
#include "overlays/3454-00/enemies/storm_brigade.h"
#include "overlays/3454-00/enemies/succubus.h"
#include "overlays/3454-00/enemies/tarantula.h"
#include "overlays/3454-00/enemies/thieving_scumbag.h"
#include "overlays/3454-00/enemies/toad_beast.h"
#include "overlays/3454-00/enemies/trap_plant.h"
#include "overlays/3454-00/enemies/tutorial_enemy.h"
#include "overlays/3454-00/enemies/unholy_terror.h"
#include "overlays/3454-00/enemies/water_reaper.h"
#include "overlays/3454-00/enemies/will_o_wisp.h"
#include "overlays/3454-00/enemies/yuanti.h"
#include "overlays/3454-00/system/character_classes_create.h"

class BattleChimeraActor;
class BattleCrystalStatueActor;
class BattleDragoonActor;
class BattleEarthDragonActor;
class BattleExecutioner03Actor;
class BattleFireCorpseActor;
class BattleIronGolemActor;
class BattleKillerWaspActor;
class BattleLesserDemonActor;
class BattleStagBeetleActor;
class BattleTutorialEnemyActor;
struct StateF5E10;
struct StateF5E60;

/**
 * @brief Make a reference refer to nothing.
 * @param ref Reference to clear.
 */
template <class T> static inline void clear_ref(BattleObjectRef<T>& ref)
{
    ref.slot = -1;
    ref.serial = -1;
    ref.pool = -1;
    ref.object = 0;
}

inline BattleEarthDragonActor::BattleEarthDragonActor()
{
    clear_ref(effect);
    effect.object = 0;
    breath = 0;
    wants_flight_change = 0;
    flight_change_delay = 0.0f;
}

inline BattleBrassDragonActor::BattleBrassDragonActor()
{
    aura.slot = -1;
    aura.serial = -1;
    aura.pool = -1;
    aura.object = 0;
    aura.object = 0;
    breath = 0;
    second_breath = 0;
    wants_idle_skill = 0;
    idle_skill_delay = 0.0f;
}

inline BattleMachine03Actor::BattleMachine03Actor()
{
    func_001F5ED0((RecordF5C*)&effect);
    func_001F5EB0((RecordF5C*)&attack);

    func_001F5EA0((RecordF5C*)&effect, 0);
    func_001F5E90((RecordF5C*)&attack, 0);
}

inline BattleNortonActor::BattleNortonActor()
{
    func_001F5ED0((RecordF5C*)&muzzle_effect);
    func_001F5ED0((RecordF5C*)&loading_effect);
    func_001F5EB0((RecordF5C*)&attack);

    func_001F5E60((StateF5E60*)this);
}

inline BattleShellbyActor::BattleShellbyActor()
{
    func_001F5ED0((RecordF5C*)&effect);
    func_001F5EB0((RecordF5C*)&attack);

    breath = 0;
    func_001F5EA0((RecordF5C*)&effect, 0);
    func_001F5E90((RecordF5C*)&attack, 0);
}

inline BattleRivingArmorActor::BattleRivingArmorActor()
{
}

inline BattleAxeBeakActor::BattleAxeBeakActor()
{
}

inline BattleGiantMantisActor::BattleGiantMantisActor()
{
    func_001F5EB0((RecordF5C*)&attack);
    func_001F5ED0((RecordF5C*)&effect);

    func_001F5E90((RecordF5C*)&attack, 0);
    func_001F5EA0((RecordF5C*)&effect, 0);
}

inline BattleDemonImpActor::BattleDemonImpActor()
{
}

inline BattleLizardManActor::BattleLizardManActor()
{
    breath = 0;
    is_gesturing = 0;
}

inline BattleScorpionActor::BattleScorpionActor()
{
    effect_sound = 0;
    effect_time = 0;
    effect = 0;
}

inline BattleSgActor::BattleSgActor()
{
    clear_ref(attack);
    muzzle_node = 0;
    attack.object = 0;
}

inline BattleIronGolemActor::BattleIronGolemActor()
{
    clear_ref(attack);
    attack.object = 0;
}

inline BattleDemonicHoundActor::BattleDemonicHoundActor()
{
    func_001F5ED0((RecordF5C*)&effect);
    func_001F5EB0((RecordF5C*)&attack);

    breath = 0;
    func_001F5EA0((RecordF5C*)&effect, 0);
    func_001F5E90((RecordF5C*)&attack, 0);
}

inline BattleYuantiActor::BattleYuantiActor()
{
    clear_ref(effect);
    breath = 0;
    effect.object = 0;
}

inline BattleThievingScumbagActor::BattleThievingScumbagActor()
{
}

inline BattleTarantulaActor::BattleTarantulaActor()
{
    breath = 0;
}

inline BattleSlimeActor::BattleSlimeActor()
{
}

inline BattlePorcupineActor::BattlePorcupineActor()
{
    clear_ref(effect);
    effect.object = 0;
    roll_sound = -1;
}

inline BattlePolyhedronActor::BattlePolyhedronActor()
{
    clear_ref(attack);
    attack.object = 0;
}

inline BattleFireCorpseActor::BattleFireCorpseActor()
{
    dissolve_parts[0] = 0;
    dissolve_parts[1] = 0;
    unk2f98 = 0;
    unk2f9c = 0;
}

inline BattleNecromancerActor::BattleNecromancerActor()
{
    clear_ref(effect);
    effect.object = 0;
}

inline BattleTrapPlantActor::BattleTrapPlantActor()
{
    breath = 0;
}

inline BattleChameleonActor::BattleChameleonActor()
{
    clear_ref(attack);
    opacity = 1.0f;
    target_opacity = 1.0f;
    breath = 0;
    wants_idle_skill = 0;
    idle_skill_delay = 0.0f;
    attack.object = 0;
}

inline BattleBatActor::BattleBatActor()
{
    clear_ref(attack);
    attack.object = 0;
}

inline BattleSkeletonWarriorActor::BattleSkeletonWarriorActor()
{
}

inline BattleFloatingArmorActor::BattleFloatingArmorActor()
{
}

inline BattleGhostlyHagActor::BattleGhostlyHagActor()
{
    func_001F5EB0((RecordF5C*)&attack);

    RecordF5C* slot = (RecordF5C*)flights;

    do
    {
        func_001F5DF0(slot);
        slot++;
    } while (slot != (RecordF5C*)&unk2fe4[0]);

    func_001F5E90((RecordF5C*)&attack, 0);

    // TODO: the loop only matches through a copy of this; I haven't worked out what the original did.
    BattleGhostlyHagActor* self = this;

    for (s32 i = 0; i < 4; i++)
    {
        func_001F5DE0((RecordF5C*)&self->flights[i], 0);
        self->unk2fe4[i] = 0;
    }
}

inline BattleKillerWaspActor::BattleKillerWaspActor()
{
    grabbed_actor = 0;
}

inline BattleToadBeastActor::BattleToadBeastActor()
{
    breath = 0;
}

inline BattleAzazelActor::BattleAzazelActor()
{
    func_001F5EB0((RecordF5C*)&attack);
    func_001F5ED0((RecordF5C*)&bind_effect);
    func_001F5DD0((RecordF5C*)&thrust_offset);

    func_001F5E90((RecordF5C*)&attack, 0);
    func_001F5EA0((RecordF5C*)&bind_effect, 0);
    bound_actor = 0;
}

inline BattlePuppetGolemActor::BattlePuppetGolemActor()
{
    func_001F5EB0((RecordF5C*)&attack);
    func_001F5ED0((RecordF5C*)&unk2fa4);
    func_001F5DD0((RecordF5C*)&attack_position);

    func_001F5E90((RecordF5C*)&attack, 0);
    func_001F5EA0((RecordF5C*)&unk2fa4, 0);
}

inline BattleNovasBlazeActor::BattleNovasBlazeActor()
{
    func_001F5EB0((RecordF5C*)&attack);
    func_001F5DB0((RecordF5C*)&shot);

    breath = 0;
    breath2 = 0;
    func_001F5E90((RecordF5C*)&attack, 0);
    func_001F5DA0((RecordF5C*)&shot, 0);
}

inline BattleHugeSpiderActor::BattleHugeSpiderActor()
{
}

inline BattleExecutioner02Actor::BattleExecutioner02Actor()
{
    func_001F5DD0((RecordF5C*)&aim_position);
    func_001F5EB0((RecordF5C*)&attack);
    func_001F5ED0((RecordF5C*)&marker_effect);

    func_001F5E90((RecordF5C*)&attack, 0);
    func_001F5EA0((RecordF5C*)&marker_effect, 0);
    sound_handles[0] = -1;
    sound_handles[1] = -1;
}

inline BattleLoveWitchActor::BattleLoveWitchActor()
{
    func_001F5EB0((RecordF5C*)&attack);

    RecordF5C* slot = (RecordF5C*)stars;

    do
    {
        func_001F5D80(slot);
        slot++;
    } while (slot != (RecordF5C*)&skill_sequencer);

    func_001F5E90((RecordF5C*)&attack, 0);
    func_001F5D70((RecordF5C*)&stars[0], 0);
    func_001F5D70((RecordF5C*)&stars[1], 0);
    func_001F5D70((RecordF5C*)&stars[2], 0);
    func_001F5D70((RecordF5C*)&stars[3], 0);
    skill_sequencer = 0;
}

inline BattleDragonZombieActor::BattleDragonZombieActor()
{
    shot_node = 0;
    breath = 0;
}

inline BattleIncapacitatorActor::BattleIncapacitatorActor()
{
    clear_ref(attack);
    attack.object = 0;
}

inline BattleGiantBatActor::BattleGiantBatActor()
{
}

inline BattleChimeraActor::BattleChimeraActor()
{
    clear_ref(attack);
    breath = 0;
    attack.object = 0;
    wants_to_switch_flight = 0;
    flight_switch_delay = 0.0f;
    memset(&unk2fac, 0, 0x2C);
}

inline BattleBogleActor::BattleBogleActor()
{
    clear_ref(attack);
    kind = 0;
    attack.object = 0;
    is_idle_variation = 0;
}

inline BattleGrapeVineActor::BattleGrapeVineActor()
{
    func_001F5EB0((RecordF5C*)&root_attack);
    func_001F5ED0((RecordF5C*)&effect);

    func_001F5E90((RecordF5C*)&root_attack, 0);
    func_001F5EA0((RecordF5C*)&effect, 0);
}

inline BattleSootieActor::BattleSootieActor()
{
    func_001F5EB0((RecordF5C*)&self_destruct_attack);
    func_001F5EB0((RecordF5C*)&attack);

    func_001F5E90((RecordF5C*)&self_destruct_attack, 0);
    func_001F5E90((RecordF5C*)&attack, 0);
    sound_handle = -1;
}

inline BattleStagBeetleActor::BattleStagBeetleActor()
{
    func_001F5DD0((RecordF5C*)&start_position);
    func_001F5DD0((RecordF5C*)&move_start);
    func_001F5DD0((RecordF5C*)&move_end);
    func_001F5ED0((RecordF5C*)&grab_effect);

    must_face_target = 0;
    func_001F5EA0((RecordF5C*)&grab_effect, 0);
    wants_flight_change = 0;
    flight_change_delay = 0.0f;
}

inline BattleBerserkerActor::BattleBerserkerActor()
{
    clear_ref(attack);
    attack.object = 0;
}

inline BattleEarthPlutoActor::BattleEarthPlutoActor()
{
    breath = 0;
    hit_breath = 0;
    ground_attack = 0;
}

inline BattleAquaRegiaActor::BattleAquaRegiaActor()
{
    clear_ref(attack);
    attack.object = 0;
}

inline BattleBigFootActor::BattleBigFootActor()
{
    func_001F5ED0((RecordF5C*)&effect);
    func_001F5EB0((RecordF5C*)&attack);

    func_001F5EA0((RecordF5C*)&effect, 0);
    func_001F5E90((RecordF5C*)&attack, 0);
    breath = 0;
    sounds[0] = -1;
    sounds[1] = -1;
}

inline BattleUnholyTerrorActor::BattleUnholyTerrorActor()
{
    clear_ref(effect);
    effect.object = 0;
    has_reacted = 0;
}

inline BattleBelzeberActor::BattleBelzeberActor()
{
    clear_ref(effect);
    effect.object = 0;
}

inline BattleWaterReaperActor::BattleWaterReaperActor()
{
    func_001F5ED0((RecordF5C*)&mouth_effect);
    func_001F5EB0((RecordF5C*)&attack);

    func_001F5EA0((RecordF5C*)&mouth_effect, 0);
    func_001F5E90((RecordF5C*)&attack, 0);
}

inline BattleCurrentFishActor::BattleCurrentFishActor()
{
}

inline BattleDoradoActor::BattleDoradoActor()
{
    clear_ref(effect);
    effect.object = 0;
}

inline BattleBelialActor::BattleBelialActor()
{
    func_001F5EB0((RecordF5C*)&attack);
    func_001F5E40((RecordF5C*)&trail_effect_slot);
    func_001F5DD0((RecordF5C*)&unk2fc0);
    func_001F5DD0((RecordF5C*)&unk2fe0);
    func_001F5DD0((RecordF5C*)&aim_position);

    func_001F5E90((RecordF5C*)&attack, 0);
    func_001F5E30((RecordF5C*)&trail_effect_slot, 0);
    sound_handles[0] = -1;
    sound_handles[1] = -1;
    lights[0] = 0;
    lights[1] = 0;
    lights[2] = 0;
}

inline BattleCockatriceActor::BattleCockatriceActor()
{
    breath = 0;
}

inline BattleAttackBotActor::BattleAttackBotActor()
{
    func_001F5ED0((RecordF5C*)&right_flame);
    func_001F5ED0((RecordF5C*)&left_flame);

    func_001F5EA0((RecordF5C*)&right_flame, 0);
    func_001F5EA0((RecordF5C*)&left_flame, 0);
    colored_node = 0;
    color_time = 0.0f;
    sound_handle = -1;
}

inline BattleMachine06Actor::BattleMachine06Actor()
{
    clear_ref(flame_effect);
    flame_effect.object = 0;
    bomb_count = 0;
    sound_handle = -1;
}

inline BattleMechaflyActor::BattleMechaflyActor()
{
    func_001F5EB0((RecordF5C*)&attack);
    func_001F5ED0((RecordF5C*)&flame_effect);

    func_001F5E90((RecordF5C*)&attack, 0);
    func_001F5EA0((RecordF5C*)&flame_effect, 0);
    sound_handle = -1;
}

inline BattleNoviceFighterActor::BattleNoviceFighterActor()
{
    clear_ref(attack);
    attack.object = 0;
}

inline BattleSoldier04Actor::BattleSoldier04Actor()
{
    clear_ref(attack);
    attack.object = 0;
}

inline BattleLesserDemonActor::BattleLesserDemonActor()
{
    func_001F5EB0((RecordF5C*)&attack);
    func_001F5D50((RecordF5C*)&shot);
    func_001F5ED0((RecordF5C*)&skill_effect);

    func_001F5E90((RecordF5C*)&attack, 0);
    func_001F5D40((RecordF5C*)&shot, 0);
    func_001F5EA0((RecordF5C*)&skill_effect, 0);
    wave_model = 0;
    wants_to_switch_flight = 0;
    flight_switch_delay = 0.0f;
}

inline BattleMachine05Actor::BattleMachine05Actor()
{
    func_001F5DD0((RecordF5C*)&move_start);
    func_001F5DD0((RecordF5C*)&move_end);
    func_001F5DD0((RecordF5C*)&charge_direction);
    func_001F5EB0((RecordF5C*)&attack);
    func_001F5D30((RecordF5C*)&last_muzzle_rotation);
    func_001F5DD0((RecordF5C*)&last_muzzle_position);

    faces_target = 0;
    func_001F5E90((RecordF5C*)&attack, 0);
}

inline BattleSoldier06Actor::BattleSoldier06Actor()
{
    breath = 0;
}

inline BattleCommonSoldierActor::BattleCommonSoldierActor()
{
}

inline BattleWillOWispActor::BattleWillOWispActor()
{
    func_001F5D10((RecordF5C*)&body_effect);
    func_001F5D10((RecordF5C*)&burst_effect);
    func_001F5EB0((RecordF5C*)&attack);

    func_001F5D00((RecordF5C*)&body_effect, 0);
    func_001F5D00((RecordF5C*)&burst_effect, 0);
    func_001F5E90((RecordF5C*)&attack, 0);
    color_time = 0.0f;
    texture_offset = 0.0f;
    sound_handles[0] = -1;
    sound_handles[1] = -1;
    color_tracks[0] = 0;
    color_nodes[0] = 0;
    color_tracks[1] = 0;
    color_nodes[1] = 0;
    color_tracks[2] = 0;
    color_nodes[2] = 0;
    color_tracks[3] = 0;
    color_nodes[3] = 0;
}

inline BattleShriekerActor::BattleShriekerActor()
{
    clear_ref(wave_effect);
    wave_effect.object = 0;
    wave_hit_time = 0.0f;
}

inline BattleDireWolfActor::BattleDireWolfActor()
{
    clear_ref(mouth_effect);
    breath = 0;
    mouth_effect.object = 0;
}

inline BattlePyroHydraActor::BattlePyroHydraActor()
{
    breaths[0] = 0;
    breaths[1] = 0;
    breaths[2] = 0;
    head_update_time = 0.0f;
}

inline BattleGiantViperActor::BattleGiantViperActor()
{
    clear_ref(attack);
    breath = 0;
    attack_node = 0;
    breath_node = 0;
    attack.object = 0;
    sound_handle = -1;
    skill_sequencer = 0;
}

inline BattleRamGuardianActor::BattleRamGuardianActor()
{
    func_001F5ED0((RecordF5C*)&skill_effect);
    func_001F5EB0((RecordF5C*)&attack);

    blast_node = 0;
    func_001F5EA0((RecordF5C*)&skill_effect, 0);
    func_001F5E90((RecordF5C*)&attack, 0);
}

inline BattleFlyingKnightActor::BattleFlyingKnightActor()
{
    clear_ref(attack);
    attack.object = 0;
}

inline BattleMothGiantActor::BattleMothGiantActor()
{
    clear_ref(skill_effect);
    skill_effect.object = 0;
    memset(&hit_delays, 0, sizeof(hit_delays));
}

inline BattleSuccubusActor::BattleSuccubusActor()
{
    func_001F5ED0((RecordF5C*)&effect);
    func_001F5EB0((RecordF5C*)&attack);

    RecordF5C* slot = (RecordF5C*)charm_effects;

    do
    {
        func_001F5ED0(slot);
        slot++;
    } while (slot != (RecordF5C*)&charmed_count);

    func_001F5EA0((RecordF5C*)&effect, 0);
    func_001F5E90((RecordF5C*)&attack, 0);
    wants_idle_skill = 0;
    idle_skill_delay = 0.0f;

    // TODO: the loop only matches through a copy of this; I haven't worked out what the original did.
    BattleSuccubusActor* self = this;

    for (s32 i = 0; i < 3; i++)
    {
        func_001F5EA0((RecordF5C*)&self->charm_effects[i], 0);
    }
}

inline BattleGreaterDemonActor::BattleGreaterDemonActor()
{
    func_001F5ED0((RecordF5C*)&effect);
    func_001F5EB0((RecordF5C*)&attack);

    breath = 0;
    second_breath = 0;
    impact_effect = 0;
    func_001F5EA0((RecordF5C*)&effect, 0);
    func_001F5E90((RecordF5C*)&attack, 0);
}

inline BattleArcDemonActor::BattleArcDemonActor()
{
    clear_ref(attack);
    attack.object = 0;
    waves = 0;
    opacity = 1.0f;
    target_opacity = 1.0f;
    skill_sequencer = 0;
    current_render_mode = 0;
}

inline BattleHarpyActor::BattleHarpyActor()
{
    func_001F5ED0((RecordF5C*)&effect);
    func_001F5D10((RecordF5C*)&particle_effect);
    func_001F5EB0((RecordF5C*)&attack);
    func_001F5DD0((RecordF5C*)&dive_velocity);

    breath = 0;
    func_001F5EA0((RecordF5C*)&effect, 0);
    func_001F5D00((RecordF5C*)&particle_effect, 0);
    func_001F5E90((RecordF5C*)&attack, 0);
    particle_emitter = 0;
    dive_height_track = 0;
}

inline BattleBlairActor::BattleBlairActor()
{
    clear_ref(attack);
    attack.object = 0;
}

inline BattleRobinwindActor::BattleRobinwindActor()
{
    func_001F5EB0((RecordF5C*)&ground_attack);
    func_001F5EB0((RecordF5C*)&forward_attack);
    func_001F5DD0((RecordF5C*)&aim_position);

    func_001F5E90((RecordF5C*)&ground_attack, 0);
    func_001F5E90((RecordF5C*)&forward_attack, 0);
    sound_handle = -1;
    is_forward_attack_running = 0;
}

inline BattleShadowSavantActor::BattleShadowSavantActor()
{
    RecordF5C* slot = (RecordF5C*)orbit_attacks;

    do
    {
        func_001F5EB0(slot);
        slot++;
    } while (slot != (RecordF5C*)&hit_delays[0]);

    func_001F5DF0((RecordF5C*)&flight);
    func_001F5ED0((RecordF5C*)&model_effect);
    func_001F5D10((RecordF5C*)&skill_effect);

    func_001F5E90((RecordF5C*)&orbit_attacks[0], 0);
    func_001F5E90((RecordF5C*)&orbit_attacks[1], 0);
    func_001F5E90((RecordF5C*)&orbit_attacks[2], 0);
    func_001F5DE0((RecordF5C*)&flight, 0);
    func_001F5EA0((RecordF5C*)&model_effect, 0);
    func_001F5D00((RecordF5C*)&skill_effect, 0);
    sound_handle = -1;
    skill_sequencer = 0;
    is_orbiting = 0;
}

inline BattlePhantomStrikerActor::BattlePhantomStrikerActor()
{
    func_001F5EB0((RecordF5C*)&attack);

    color_track = 0;
    func_001F5E90((RecordF5C*)&attack, 0);
    shadow_part = 0;
    texture_scroll[0] = 0.0f;
    texture_scroll[1] = 0.0f;
    vanish_step = 0;
    opacity = 1.0f;
    color_time = 0.0f;
}

inline BattleFirstLutherActor::BattleFirstLutherActor()
{
    clear_ref(attack);
    attack.object = 0;
    attack_sound = -1;
}

inline BattleDragoonActor::BattleDragoonActor()
{
    func_001F5EB0((RecordF5C*)&attack);
    func_001F5ED0((RecordF5C*)&effect);
    func_001F5DD0((RecordF5C*)&jump_start);
    func_001F5DD0((RecordF5C*)&jump_end);

    breaths[0] = 0;
    breaths[1] = 0;
    func_001F5E90((RecordF5C*)&attack, 0);
    func_001F5EA0((RecordF5C*)&effect, 0);
    magic_slot = -1;
}

inline BattleLarvaCrabActor::BattleLarvaCrabActor()
{
    clear_ref(skill_effect);
    billboard_nodes[0] = 0;
    billboard_nodes[1] = 0;
    ring_nodes[0] = 0;
    ring_nodes[1] = 0;
    skill_effect.object = 0;
}

inline BattleNoblemanActor::BattleNoblemanActor()
{
    func_001F5D10((RecordF5C*)&money_effect);
    func_001F5ED0((RecordF5C*)&skill_effect);

    func_001F5D00((RecordF5C*)&money_effect, 0);
    func_001F5EA0((RecordF5C*)&skill_effect, 0);
    money_raise_count = 0;
    money_effect_time = 0.0f;
}

inline BattleMasqueActor::BattleMasqueActor()
{
    replacement.slot = -1;
    replacement.serial = -1;
    replacement.pool = -1;
    replacement.object = 0;
    replacement.object = 0;
    victim = 0;
    replacement_time = 0.0f;
    follow_up_delay = 0.0f;
    victim_alpha = 1.0f;
    victim_alpha_step = 0.0f;
}

inline BattleCrocellActor::BattleCrocellActor()
{
    stance = 0;
    breath = 0;
    left_step_node = 0;
    right_step_node = 0;
}

inline BattleIseriaQueenActor::BattleIseriaQueenActor()
{
    func_001F5EB0((RecordF5C*)&attack);
    func_001F5ED0((RecordF5C*)&star_effect);
    func_001F5EB0((RecordF5C*)&binding_field);

    func_001F5E90((RecordF5C*)&attack, 0);
    func_001F5E90((RecordF5C*)&binding_field, 0);
    cylinder_node = 0;
    func_001F5EA0((RecordF5C*)&star_effect, 0);
    skill_sequencer = 0;
    bound_actor = 0;
    screen_fade = 0;

    for (s32 i = 0; i < 2; i++)
    {
        for (s32 j = 0; j < 12; j++)
        {
            star_nodes[i][j] = 0;
        }
    }

    for (s32 i = 0; i < 12; i++)
    {
        star_glow_times[i] = 0.0f;
        star_hit_delays[i] = 0.0f;
        star_hit_times[i] = 0.0f;
    }

    for (s32 i = 0; i < 3; i++)
    {
        judgment_nodes[i] = 0;
        judgment_animations[i] = 0;
        judgment_times[i] = 0.0f;
        judgment_key_times[i] = 0.0f;
    }
}

inline BattleGabrielCelestaActor::BattleGabrielCelestaActor()
{
    func_001F5EB0((RecordF5C*)&attack);
    func_001F5ED0((RecordF5C*)&skill_effect);

    func_001F5E90((RecordF5C*)&attack, 0);
    func_001F5EA0((RecordF5C*)&skill_effect, 0);
    screen_fade = 0;
    caught_actor = 0;
    skill_sequencer = 0;
    first_sound_nodes[0] = 0;
    first_sound_nodes[1] = 0;
    first_sound_nodes[2] = 0;
    second_sound_nodes[0] = 0;
    second_sound_nodes[1] = 0;
    second_sound_nodes[2] = 0;
}

inline BattleExecutioner03Actor::BattleExecutioner03Actor()
{
    func_001F5ED0((RecordF5C*)&effect);
    func_001F5EB0((RecordF5C*)&attack);
    func_001F5DF0((RecordF5C*)&destruction_flight);
    func_001F5D10((RecordF5C*)&ground_effect);

    func_001F5EA0((RecordF5C*)&effect, 0);
    func_001F5E90((RecordF5C*)&attack, 0);
    func_001F5DE0((RecordF5C*)&destruction_flight, 0);
    func_001F5D00((RecordF5C*)&ground_effect, 0);
    dummy_nodes[0] = 0;
    dummy_nodes[1] = 0;
}

inline BattleLesserEyeActor::BattleLesserEyeActor()
{
    func_001F5ED0((RecordF5C*)&skill_effect);
    func_001F5EB0((RecordF5C*)&attack);
    func_001F5EB0((RecordF5C*)&shadow);
    func_001F5DD0((RecordF5C*)&shadow_position);

    func_001F5EA0((RecordF5C*)&skill_effect, 0);
    func_001F5E90((RecordF5C*)&attack, 0);
    shadow_follow_rate = 1.0f;
    shadow_follow_goal = 1.0f;
    func_001F5E90((RecordF5C*)&shadow, 0);
    shadow_nodes[0] = 0;
    shadow_nodes[1] = 0;
    shadow_turn_time = 0.0f;
    is_playing_idle_motion = 0;
}

inline BattleMudmanActor::BattleMudmanActor()
{
    func_001F5EB0((RecordF5C*)&attack);

    scroll_times[0] = 0.0f;
    scroll_times[1] = 0.0f;
    color_time = 0.0f;
    glow_time = 0.0f;
    glow_material = 0;
    color_track = 0;
    glow_track = 0;
    func_001F5E90((RecordF5C*)&attack, 0);
    breath = 0;
    body_node = 0;
}

inline BattleLuciferAfterActor::BattleLuciferAfterActor()
{
    func_001F5ED0((RecordF5C*)&wings);
    func_001F5EB0((RecordF5C*)&attack);

    RecordF5C* slot = (RecordF5C*)beams;

    do
    {
        func_001F5CE0(slot);
        slot++;
    } while (slot != (RecordF5C*)wing_nodes);

    func_001F5EA0((RecordF5C*)&wings, 0);
    func_001F5E90((RecordF5C*)&attack, 0);
    func_001F5CD0((RecordF5C*)beams, 0);
    func_001F5CD0((RecordF5C*)beams + 1, 0);
    wing_nodes[0] = 0;
    wing_nodes[1] = 0;
    wing_node = 0;
    unk2fe0 = 0;
    wing_material = 0;

    for (s32 i = 0; i < 11; i++)
    {
        unk2fe4[i] = 0.0f;
    }

    screen_fade = 0;
    wing_fade_time = 0.0f;
    wing_follow_rate = 0.05f;
    wing_turn_rate = 0.1f;
    wing_follow_goal = 0.0f;
    follow_change_time = 0.0f;
    sound = -1;
    skill_sequencer = 0;
    is_wing_fading = 1;
    death_step = 0;
    is_field_hidden = 0;
}

inline BattleStormBrigadeActor::BattleStormBrigadeActor()
{
    clear_ref(attack);
    attack.object = 0;
}

inline BattleLennethActor::BattleLennethActor()
{
    clear_ref(attack);
    attack.object = 0;
}

inline BattleFreyActor::BattleFreyActor()
{
    func_001F5EB0((RecordF5C*)&attack);
    func_001F5ED0((RecordF5C*)&effect);

    func_001F5E90((RecordF5C*)&attack, 0);
    func_001F5EA0((RecordF5C*)&effect, 0);
}

inline BattleTutorialEnemyActor::BattleTutorialEnemyActor()
{
}

inline BattleMachine07Actor::BattleMachine07Actor()
{
    RecordF5C* slot = (RecordF5C*)effects;

    do
    {
        func_001F5ED0(slot);
        slot++;
    } while (slot != (RecordF5C*)&attack);

    func_001F5EB0((RecordF5C*)&attack);
    func_001F5E40((RecordF5C*)&missile_smoke_slot);

    func_001F5E90((RecordF5C*)&attack, 0);
    func_001F5E30((RecordF5C*)&missile_smoke_slot, 0);
    func_001F5EA0((RecordF5C*)&effects[0], 0);
    func_001F5EA0((RecordF5C*)&effects[1], 0);
    func_001F5EA0((RecordF5C*)&effects[2], 0);
    unk2fe4 = 0;
    unk2fe8 = 0;
    unk2fec = 0;
    sounds[0] = -1;
    sounds[1] = -1;
    sounds[2] = -1;
    func_001F5E10((StateF5E10*)this);
}

inline BattleCrystalStatueActor::BattleCrystalStatueActor()
{
    RecordF5C* slot = (RecordF5C*)skill_attacks;

    do
    {
        func_001F5EB0(slot);
        slot++;
    } while (slot != (RecordF5C*)&attack);

    func_001F5EB0((RecordF5C*)&attack);

    func_001F5E90((RecordF5C*)&skill_attacks[0], 0);
    func_001F5E90((RecordF5C*)&skill_attacks[1], 0);
    func_001F5E90((RecordF5C*)&skill_attacks[2], 0);
    func_001F5E90((RecordF5C*)&attack, 0);
    last_attacker = 0;
    counter_step = 0;
    sound_handles[0] = -1;
    sound_handles[1] = -1;
    is_idle_variation = 0;
}

inline BattleProclaimerActor::BattleProclaimerActor()
{
    // TODO: the loop only matches through a copy of this; I haven't worked out what the original did.
    BattleProclaimerActor* self = this;

    RecordF5C* slot = (RecordF5C*)self->unk2fa0;

    do
    {
        func_001F5DD0(slot);
        slot++;
    } while (slot != (RecordF5C*)&self->attack);

    func_001F5EB0((RecordF5C*)&attack);
    func_001F5ED0((RecordF5C*)&effect);
    func_001F5ED0((RecordF5C*)&ground_effect);
    func_001F5E90((RecordF5C*)&attack, 0);
    func_001F5EA0((RecordF5C*)&effect, 0);
    func_001F5EA0((RecordF5C*)&ground_effect, 0);
}

inline BattleBioChimeraActor::BattleBioChimeraActor()
{
    RecordF5C* slot = (RecordF5C*)vortices;

    do
    {
        func_001F5DF0(slot);
        slot++;
    } while (slot != (RecordF5C*)&skill_effect);

    func_001F5ED0((RecordF5C*)&skill_effect);

    breath = 0;
    func_001F5DE0((RecordF5C*)&vortices[0], 0);
    func_001F5DE0((RecordF5C*)&vortices[1], 0);
    func_001F5DE0((RecordF5C*)&vortices[2], 0);
    func_001F5DE0((RecordF5C*)&vortices[3], 0);
    gas = 0;
    func_001F5EA0((RecordF5C*)&skill_effect, 0);
    wants_rage_skill = 0;
    rage_skill_delay = 0.0f;
}

#endif
