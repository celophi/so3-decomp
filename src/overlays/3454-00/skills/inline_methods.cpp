#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_flight.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/effects/general_flight_object.h"
#include "overlays/3454-00/skills/acrobat_locus_object.h"
#include "overlays/3454-00/skills/adray.h"
#include "overlays/3454-00/skills/adray_emotion_torrent.h"
#include "overlays/3454-00/skills/adray_sea_gate.h"
#include "overlays/3454-00/skills/adray_shot.h"
#include "overlays/3454-00/skills/aerial_raid.h"
#include "overlays/3454-00/skills/albel.h"
#include "overlays/3454-00/skills/been_bugger.h"
#include "overlays/3454-00/skills/burst_tackle.h"
#include "overlays/3454-00/skills/cannon_shield_object.h"
#include "overlays/3454-00/skills/cliff.h"
#include "overlays/3454-00/skills/fate_enchant_weapon.h"
#include "overlays/3454-00/skills/fayt.h"
#include "overlays/3454-00/skills/flash_chariot_object.h"
#include "overlays/3454-00/skills/kokuyousen.h"
#include "overlays/3454-00/skills/maria.h"
#include "overlays/3454-00/skills/max_extension.h"
#include "overlays/3454-00/skills/mirage.h"
#include "overlays/3454-00/skills/mirage_blazing_cannon.h"
#include "overlays/3454-00/skills/nel.h"
#include "overlays/3454-00/skills/peppita.h"
#include "overlays/3454-00/skills/roger.h"
#include "overlays/3454-00/skills/sophia.h"
#include "overlays/3454-00/skills/sophia_attack_long_effect.h"
#include "overlays/3454-00/skills/strayer_void.h"
#include "overlays/3454-00/skills/stream_attack_object.h"
#include "overlays/3454-00/skills/turrell_mine.h"
#include "overlays/3454-00/skills/turrell_mine_object.h"

struct Battle2F13A0Object;
class BattleEffect;

struct BattlePartSet;
struct ConstantByteSetterOwnertext_002EF9F0;

struct Battle3B3DF0Object;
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
void finish_turrell_mine(ConstantByteSetterOwnertext_002EF9F0* self)
{
    self->unk39d = 0x1;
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
 * @brief Show the hit flash at a position, end the flight and count it if it missed.
 * @param self Effect to work on.
 * @param position Position of the hit.
 */
void finish_flight_at(BattleGeneralFlight* self, void* position)
{
    show_hit_flash((Battle3B3DF0Object*)&self->unk290, (const FieldVec4A*)position);
    finish_flight((Battle3C8A10Object6*)self);
    count_flight_miss(self);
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

class Battle2F44E0Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();

    virtual void func_slot24();

    virtual void func_slot28();

    virtual void func_slot2C();

    virtual void func_slot30();

    virtual void func_slot34();

    virtual void func_slot38();

    virtual void func_slot3C();

    virtual void func_slot40();

    virtual void func_slot44();

    virtual void func_slot48();

    virtual void func_slot4C();

    virtual void func_slot50();

    virtual void func_slot54();

    virtual void func_slot58();

    virtual void func_slot5C();

    virtual void func_slot60();

    virtual void func_slot64();

    virtual void func_slot68();

    virtual void func_slot6C();

    virtual void func_slot70();

    virtual void func_slot74();

    virtual void func_slot78();

    virtual void func_slot7C();

    virtual void func_slot80();

    virtual void func_slot84();

    virtual void func_slot88(s32 value0);

    u8 unk04[0x520];
    s8 unk524;
};

/**
 * @brief End the flight where the missile touched the ground, and remember that it did.
 * @param self Effect to work on.
 * @param origin Position the hit comes from.
 * @param point Position of the contact.
 */
void finish_cannon_shield_missile_on_ground(Battle2F44E0Object* self, s32 origin, s32 point)
{
    self->func_slot88(point);
    self->unk524 = 1;
}

class Battle2F4520Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();

    virtual void func_slot24();

    virtual void func_slot28();

    virtual void func_slot2C();

    virtual void func_slot30();

    virtual void func_slot34();

    virtual void func_slot38();

    virtual void func_slot3C();

    virtual void func_slot40();

    virtual void func_slot44();

    virtual void func_slot48();

    virtual void func_slot4C();

    virtual void func_slot50();

    virtual void func_slot54();

    virtual void func_slot58();

    virtual void func_slot5C();

    virtual void func_slot60();

    virtual void func_slot64();

    virtual void func_slot68();

    virtual void func_slot6C();

    virtual void func_slot70();

    virtual void func_slot74();

    virtual void func_slot78();

    virtual void func_slot7C();

    virtual void func_slot80();

    virtual void func_slot84();

    virtual void func_slot88(s32 value0);
};

/**
 * @brief End the flight where it touched an object.
 * @param self Effect to work on.
 * @param origin Position the hit comes from.
 * @param point Position of the contact.
 */
void finish_flight_on_object(Battle2F4520Object* self, s32 origin, s32 point)
{
    self->func_slot88(point);
}

/** @brief Destroy the object. */
BattleStreamAttackShell::~BattleStreamAttackShell()
{
}

/**
 * @brief Show the hit flash at a position, end the flight and count it if it missed.
 * @param self Effect to work on.
 * @param position Position of the hit.
 */
void finish_model_flight_at(BattleGeneralFlightModel* self, void* position)
{
    show_hit_flash((Battle3B3DF0Object*)&self->unk290, (const FieldVec4A*)position);
    finish_model_flight((Battle3C9360Object6*)self);
    count_model_flight_miss(self);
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

class Battle2F46B0Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();

    virtual void func_slot24();

    virtual void func_slot28();

    virtual void func_slot2C();

    virtual void func_slot30();

    virtual void func_slot34();

    virtual void func_slot38();

    virtual void func_slot3C();

    virtual void func_slot40();

    virtual void func_slot44();

    virtual void func_slot48();

    virtual void func_slot4C();

    virtual void func_slot50();

    virtual void func_slot54();

    virtual void func_slot58();

    virtual void func_slot5C();

    virtual void func_slot60();

    virtual void func_slot64();

    virtual void func_slot68();

    virtual void func_slot6C();

    virtual void func_slot70();

    virtual void func_slot74();

    virtual void func_slot78();

    virtual void func_slot7C();

    virtual void func_slot80();

    virtual void func_slot84(s32 value0);
};

/**
 * @brief End the flight where it touched the ground.
 * @param self Effect to work on.
 * @param origin Position the hit comes from.
 * @param point Position of the contact.
 */
void finish_model_flight_on_ground(Battle2F46B0Object* self, s32 origin, s32 point)
{
    self->func_slot84(point);
}

/**
 * @brief End the flight where it touched an object.
 * @param self Effect to work on.
 * @param origin Position the hit comes from.
 * @param point Position of the contact.
 */
void finish_model_flight_on_object(Battle2F46B0Object* self, s32 origin, s32 point)
{
    self->func_slot84(point);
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
void finish_flight_on_ground(Battle2F4520Object* self, s32 origin, s32 point)
{
    self->func_slot88(point);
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
    battle_apply_attack_hit(self->unk338, hit_actor, point, self->attack_kind, self->attack_index, origin, self->power_rate * self->power, 0, 0);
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

/** @brief Destroy the object. */
BattleBlazingCannonShot::~BattleBlazingCannonShot()
{
}

/** @brief Destroy the actor. */
BattleMirageActor::~BattleMirageActor()
{
}

/** @brief Destroy the object. */
BattleEmotionTorrentElement::~BattleEmotionTorrentElement()
{
}

/** @brief Destroy the object. */
BattleEmotionTorrentEffect::~BattleEmotionTorrentEffect()
{
}

/** @brief Destroy the object. */
BattleSeaGateEffect::~BattleSeaGateEffect()
{
}

/** @brief Destroy the object. */
BattleAdrayShot::~BattleAdrayShot()
{
}

/**
 * @brief Show the hit flash at a position and count the shot if it missed.
 * @param self Effect to work on.
 * @param position Position of the hit.
 */
void finish_adray_shot_at(void* self, void* position)
{
    show_hit_flash((Battle3B3DF0Object*)((u8*)self + 0x290), (const FieldVec4A*)position);
    count_flight_miss((BattleGeneralFlight*)self);
}

class Battle2F54B0Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();

    virtual void func_slot24();

    virtual void func_slot28();

    virtual void func_slot2C();

    virtual void func_slot30();

    virtual void func_slot34();

    virtual void func_slot38();

    virtual void func_slot3C();

    virtual void func_slot40();

    virtual void func_slot44();

    virtual void func_slot48();

    virtual void func_slot4C();

    virtual void func_slot50();

    virtual void func_slot54();

    virtual void func_slot58();

    virtual void func_slot5C();

    virtual void func_slot60();

    virtual void func_slot64();

    virtual void func_slot68();

    virtual void func_slot6C();

    virtual void func_slot70();

    virtual void func_slot74();

    virtual void func_slot78();

    virtual void func_slot7C();

    virtual void func_slot80();

    virtual void func_slot84();

    virtual void func_slot88(s32 value0);

    u8 unk04[0x1EC];
    u8 unk1f0[168];
    s32 unk298;
    s32 unk29c;
    u8 unk2a0[0x1C0];
    FieldVec4A unk460;
    u8 unk470[0x88];
    s8 unk4f8;
};

/**
 * @brief Stop the shot where it touched the ground and play the last part of its motion.
 * @param self Effect to work on.
 * @param origin Position the hit comes from.
 * @param point Position of the contact.
 */
void burst_adray_shot_on_ground(Battle2F54B0Object* self, s32 origin, s32 point)
{
    self->unk4f8 = 0;

    if (battle_get_part_frame((BattlePartSet*)self->unk1f0) <= 95.0f)
    {
        set_motion_repeat((BattlePartSet*)self->unk1f0, 0);
        battle_set_part_frame((BattlePartSet*)self->unk1f0, 95.0f);
        self->unk298 = 1;
        self->unk29c = 0;
        FieldVec4A velocity;
        clear_vector((LibVector4*)&velocity);
        self->unk460 = velocity;
    }

    self->unk298 = 1;
    self->unk29c = 0;
    self->func_slot88(point);
}

/**
 * @brief Stop the shot where it touched an object and play the last part of its motion.
 * @param self Effect to work on.
 * @param origin Position the hit comes from.
 * @param point Position of the contact.
 */
void burst_adray_shot_on_object(Battle2F54B0Object* self, s32 origin, s32 point)
{
    self->unk4f8 = 0;

    if (battle_get_part_frame((BattlePartSet*)self->unk1f0) <= 95.0f)
    {
        set_motion_repeat((BattlePartSet*)self->unk1f0, 0);
        battle_set_part_frame((BattlePartSet*)self->unk1f0, 95.0f);
        self->unk298 = 1;
        self->unk29c = 0;
        FieldVec4A velocity;
        clear_vector((LibVector4*)&velocity);
        self->unk460 = velocity;
    }

    self->unk298 = 1;
    self->unk29c = 0;
    self->func_slot88(point);
}

/**
 * @brief Stop the shot, play the last part of its motion and hit an actor.
 * @param self Effect to work on.
 * @param origin Position the hit comes from.
 * @param point Position of the contact.
 * @param hit_actor Actor that was hit.
 */
void burst_adray_shot_on_actor(Battle2F13A0Object* self, s32 origin, void* point, void* hit_actor)
{
    self->unk4f8 = 0;

    if (battle_get_part_frame((BattlePartSet*)self->unk1f0) <= 95.0f)
    {
        set_motion_repeat((BattlePartSet*)self->unk1f0, 0);
        battle_set_part_frame((BattlePartSet*)self->unk1f0, 95.0f);
        self->unk298 = 1;
        self->unk29c = 0;
        FieldVec4A velocity;
        clear_vector((LibVector4*)&velocity);
        self->unk460 = velocity;
    }

    self->unk298 = 1;
    self->unk29c = 0;
    hit_actor_with_flight((Battle3C8990Object*)self, origin, (Battle3C8990Object2*)point, hit_actor);
}

/** @brief Destroy the object. */
BattleAdrayCharge::~BattleAdrayCharge()
{
}

/** @brief Destroy the actor. */
BattleAdrayActor::~BattleAdrayActor()
{
}
