#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_flight.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/effects/effect_owner.h"
#include "overlays/3253-00/effects/general_flight_object.h"
#include "overlays/3253-00/skills/acrobat_locus_object.h"
#include "overlays/3253-00/skills/adray.h"
#include "overlays/3253-00/skills/aerial_raid.h"
#include "overlays/3253-00/skills/albel.h"
#include "overlays/3253-00/skills/been_bugger.h"
#include "overlays/3253-00/skills/burst_tackle.h"
#include "overlays/3253-00/skills/cannon_shield_object.h"
#include "overlays/3253-00/skills/cliff.h"
#include "overlays/3253-00/skills/fate_enchant_weapon.h"
#include "overlays/3253-00/skills/fayt.h"
#include "overlays/3253-00/skills/flash_chariot_object.h"
#include "overlays/3253-00/skills/kokuyousen.h"
#include "overlays/3253-00/skills/maria.h"
#include "overlays/3253-00/skills/max_extension.h"
#include "overlays/3253-00/skills/nel.h"
#include "overlays/3253-00/skills/peppita.h"
#include "overlays/3253-00/skills/roger.h"
#include "overlays/3253-00/skills/skill_checks.h"
#include "overlays/3253-00/skills/sophia.h"
#include "overlays/3253-00/skills/sophia_attack_long_effect.h"
#include "overlays/3253-00/skills/strayer_void.h"
#include "overlays/3253-00/skills/stream_attack_object.h"
#include "overlays/3253-00/skills/turrell_mine.h"
#include "overlays/3253-00/skills/turrell_mine_object.h"

struct Battle3B3DF0Object;
struct Battle3C8A10Object6;
struct Battle3C9360Object6;

/** @brief Destroy the object. */
BattleClass15FA70::~BattleClass15FA70()
{
}

/** @brief Destroy the object. */
BattleEnchantWeaponEffect::~BattleEnchantWeaponEffect()
{
}

/** @brief Destroy the actor. */
BattleFaytActor::~BattleFaytActor()
{
}

/** @brief Destroy the object. */
BattleStrayerVoidEffect::~BattleStrayerVoidEffect()
{
}

/** @brief Destroy the actor. */
BattlePeppitaActor::~BattlePeppitaActor()
{
}

/**
 * @brief Do nothing when the bee is asked to fade out.
 * @param self Effect to work on.
 */
void ignore_tri_funnel_bee_fade(void* self)
{
}

/**
 * @brief Do nothing when the ball is asked to fade out.
 * @param self Effect to work on.
 */
void ignore_tri_funnel_ball_fade(void* self)
{
}

/**
 * @brief Do nothing when the fish is asked to fade out.
 * @param self Effect to work on.
 */
void ignore_tri_funnel_fish_fade(void* self)
{
}

/**
 * @brief Mark the mine as finished.
 * @param self Effect to work on.
 */
void finish_turrell_mine(BattleEffect* self)
{
    self->is_finished = 1;
}

/** @brief Destroy the object. */
BattleTurrellMine::~BattleTurrellMine()
{
}

/** @brief Destroy the object. */
BattleTurrellMineSetup::~BattleTurrellMineSetup()
{
}

/** @brief Destroy the actor. */
BattleRogerActor::~BattleRogerActor()
{
}

/** @brief Destroy the object. */
BattleCannonShieldMissile::~BattleCannonShieldMissile()
{
}

/**
 * @brief End the flight because it left the field, and count it if it missed.
 * @param self Effect to work on.
 */
void finish_flight_outside_field(void* self)
{
    finish_flight((Battle3C8A10Object6*)self);
    count_flight_miss((BattleGeneralFlight*)self);
}

/**
 * @brief End the flight where the missile touched the ground, and remember that it did.
 * @param self Effect to work on.
 * @param origin Position the hit comes from.
 * @param point Position of the contact.
 */
void finish_cannon_shield_missile_on_ground(BattleCannonShieldMissile* self, const FieldVec4A* origin, const FieldVec4A* point)
{
    show_hit_flash((Battle3B3DF0Object*)&self->unk290, point);
    finish_flight((Battle3C8A10Object6*)self);
    count_flight_miss(self);
    self->has_hit_ground = 1;
}

/**
 * @brief End the flight where it touched an object.
 * @param self Effect to work on.
 * @param origin Position the hit comes from.
 * @param point Position of the contact.
 */
void finish_flight_on_object(BattleGeneralFlight* self, const FieldVec4A* origin, const FieldVec4A* point)
{
    show_hit_flash((Battle3B3DF0Object*)&self->unk290, point);
    finish_flight((Battle3C8A10Object6*)self);
    count_flight_miss(self);
}

/** @brief Destroy the object. */
BattleStreamAttackShell::~BattleStreamAttackShell()
{
}

/**
 * @brief End the flight because it left the field, and count it if it missed.
 * @param self Effect to work on.
 */
void finish_model_flight_outside_field(void* self)
{
    finish_model_flight((Battle3C9360Object6*)self);
    count_model_flight_miss((BattleGeneralFlightModel*)self);
}

/**
 * @brief End the flight where it touched the ground.
 * @param self Effect to work on.
 * @param origin Position the hit comes from.
 * @param point Position of the contact.
 */
void finish_model_flight_on_ground(BattleGeneralFlightModel* self, const FieldVec4A* origin, const FieldVec4A* point)
{
    show_hit_flash((Battle3B3DF0Object*)&self->unk290, point);
    finish_model_flight((Battle3C9360Object6*)self);
    count_model_flight_miss(self);
}

/**
 * @brief End the flight where it touched an object.
 * @param self Effect to work on.
 * @param origin Position the hit comes from.
 * @param point Position of the contact.
 */
void finish_model_flight_on_object(BattleGeneralFlightModel* self, const FieldVec4A* origin, const FieldVec4A* point)
{
    show_hit_flash((Battle3B3DF0Object*)&self->unk290, point);
    finish_model_flight((Battle3C9360Object6*)self);
    count_model_flight_miss(self);
}

/** @brief Destroy the actor. */
BattleNelActor::~BattleNelActor()
{
}

/** @brief Destroy the object. */
BattleKokuyousenEffect::~BattleKokuyousenEffect()
{
}

/**
 * @brief End the flight where it touched the ground.
 * @param self Effect to work on.
 * @param origin Position the hit comes from.
 * @param point Position of the contact.
 */
void finish_flight_on_ground(BattleGeneralFlight* self, const FieldVec4A* origin, const FieldVec4A* point)
{
    show_hit_flash((Battle3B3DF0Object*)&self->unk290, point);
    finish_flight((Battle3C8A10Object6*)self);
    count_flight_miss(self);
}

/** @brief Destroy the actor. */
BattleMariaActor::~BattleMariaActor()
{
}

/**
 * @brief Hit an actor with the power of the bullet.
 * @param self Effect to work on.
 * @param origin Position the hit comes from.
 * @param point Position of the contact.
 * @param hit_actor Actor that was hit.
 */
void hit_actor_with_gravity_bullet(BattleEffect* self, void* origin, void* point, void* hit_actor)
{
    check_attacker(self->unk338, 53, D_3E4BA0);
    check_attack_number(self->attack_kind, 54, D_3E4B80);
    check_attack_number(self->attack_index, 55, D_3E4B60);
    battle_apply_attack_hit(self->unk338, hit_actor, point, self->attack_kind, self->attack_index, origin, 0x100, 0, 0);
}

/** @brief Destroy the object. */
BattleAerialRaidEffect::~BattleAerialRaidEffect()
{
}

/** @brief Destroy the object. */
BattleAcrobatLocusEffect::~BattleAcrobatLocusEffect()
{
}

/** @brief Destroy the object. */
BattleFlashChariotEffect::~BattleFlashChariotEffect()
{
}

/** @brief Destroy the actor. */
BattleCliffActor::~BattleCliffActor()
{
}

/** @brief Destroy the object. */
BattleBurstTackleEffect::~BattleBurstTackleEffect()
{
}

/** @brief Destroy the object. */
BattleBeenBuggerEffect::~BattleBeenBuggerEffect()
{
}

/** @brief Destroy the object. */
BattleMaxExtensionEffect::~BattleMaxExtensionEffect()
{
}

/**
 * @brief Do nothing when the shot touches the ground, so that it flies on.
 * @param self Effect to work on.
 */
void ignore_max_extension_ground_hit(void* self)
{
}

/**
 * @brief Do nothing when the shot touches an object, so that it flies on.
 * @param self Effect to work on.
 */
void ignore_max_extension_object_hit(void* self)
{
}

/** @brief Destroy the actor. */
BattleAlbelActor::~BattleAlbelActor()
{
}

/** @brief Destroy the actor. */
BattleSophiaActor::~BattleSophiaActor()
{
}

/** @brief Destroy the object. */
BattleSophiaPachinkoShot::~BattleSophiaPachinkoShot()
{
}

/** @brief Destroy the actor. */
BattleAdrayActor::~BattleAdrayActor()
{
}
