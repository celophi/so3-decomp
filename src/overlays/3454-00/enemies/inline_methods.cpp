#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_flight.h"
#include "overlays/3454-00/battle_laser.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/character_update.h"
#include "overlays/3454-00/characters/enemy_behavior.h"
#include "overlays/3454-00/characters/enemy_character.h"
#include "overlays/3454-00/characters/enemy_character_common.h"
#include "overlays/3454-00/characters/enemy_plan.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/effects/general_flight_object.h"
#include "overlays/3454-00/enemies/aqua_regia.h"
#include "overlays/3454-00/enemies/arc_demon.h"
#include "overlays/3454-00/enemies/attack_bot.h"
#include "overlays/3454-00/enemies/axe_beak.h"
#include "overlays/3454-00/enemies/azazel.h"
#include "overlays/3454-00/enemies/bat.h"
#include "overlays/3454-00/enemies/belzeber.h"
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
#include "overlays/3454-00/enemies/enemy_adray.h"
#include "overlays/3454-00/enemies/enemy_albel.h"
#include "overlays/3454-00/enemies/enemy_cliff.h"
#include "overlays/3454-00/enemies/enemy_fayt.h"
#include "overlays/3454-00/enemies/enemy_maria.h"
#include "overlays/3454-00/enemies/enemy_mirage.h"
#include "overlays/3454-00/enemies/enemy_nel.h"
#include "overlays/3454-00/enemies/enemy_peppita.h"
#include "overlays/3454-00/enemies/enemy_roger.h"
#include "overlays/3454-00/enemies/enemy_sophia.h"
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
#include "overlays/3454-00/enemies/yuanti.h"
#include "overlays/3454-00/skills/souffle_dance_object.h"
#include "overlays/3454-00/system/battle_setup.h"

class BattleActor;
class BattleEffect;
class BattleGeneralAttack;
struct BattleIndexedData;

class BattleChimeraActor;
class BattleCrystalStatueActor;
class BattleDragoonActor;
class BattleEarthDragonActor;
class BattleEnemyActor;
class BattleEnemyCliffActor;
class BattleEnemyMirageActor;
class BattleEnemyNelActor;
class BattleEnemyRogerActor;
class BattleExecutioner03Actor;
class BattleFireCorpseActor;
class BattleIronGolemActor;
class BattleKillerWaspActor;
class BattleLesserDemonActor;
struct BattlePartSet;
class BattleStagBeetleActor;
class BattleTutorialEnemyActor;
struct IndexedRecordTableOwnertext_003C1A40;

struct Battle27DCE0Object2;
struct Battle27DDF0Object3;
class Battle27E420Object7;
class Battle370780Object;
class Battle371190Object;
class Battle373E40Object;
struct Battle3B24E0Object6;
struct Battle3B3DF0Object;
struct Battle3C92E0Object;
struct Battle3C92E0Object2;

extern u8 D_163570[];
extern u8 D_1652B0[];
extern u8 D_3E2150[];
extern u8 D_3E3050[];
extern u8 D_3E3300[];
extern u8 D_3E3540[];

float func_004CCBE0(void* object0, void* object1);

/** @brief Destroy the object. */
BattleSuccubusEffect::~BattleSuccubusEffect()
{
}

struct Battle36F8B0Object
{
    u8 unk00[0x290];
    s32 unk290;
};

/**
 * @brief Fade out the effect. If it has filters, the first one is switched to its last mode.
 * @param self Effect to fade out.
 */
void fade_out_succubus_effect(BattleSouffleDanceEffect* self)
{
    fade_out_effect((Battle3B24E0Object6*)self);

    if (self->has_filters != 0)
    {
        Battle36F8B0Object* filter = self->filters;

        if (filter != 0)
        {
            filter->unk290 &= 0xFFFFFF;
        }
    }
}

class Battle36F900Object2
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

    u8 unk04[0x330];
    s32 unk334;
    u8 unk338[0x1D8];
    BattleEnemyActor* unk510;
};

/**
 * @brief Hit the ground: make an explosion there and end the shot.
 * @param self Shot that landed.
 * @param origin Unused.
 * @param position Place of the hit.
 */
void hit_ground_with_novas_blaze_shot(Battle36F900Object2* self, s32 origin, void* position)
{
    BattleEnemyActor* owner;
    s32 opponent = self->unk334;
    owner = self->unk510;

    if (g_battle->status->phase < 5)
    {
        u8 action = owner->action;
        owner->action = 0x12;
        BattleGeneralAttack* attack = (BattleGeneralAttack*)battle_enemy_create_attack(owner, (Battle27BF90Object6*)D_3E2150, 4, (Battle27BF90Object7*)position,
                                                                                       (Battle27BF90Object8*)&owner->rotation, 0, 0, 65535.0f);
        owner->action = action;

        if (attack != 0)
        {
            attack->target = (void*)opponent;
            attack->hit_mode = 2;
            attack->model_scale.x = 1.5f;
            attack->model_scale.y = 1.5f;
            attack->model_scale.z = 1.5f;
            resident_sound_play_at(g_sound, 440, attack->sound_emitter, 0, 0, 0x7F, 0);
        }
    }

    self->func_slot88((s32)position);
}

struct Battle36FA00Object
{
    u8 unk00[0x290];
    u8 unk290[269];
    s8 unk39d;
    u8 unk39e[0x15E];
    s8 unk4fc;
    u8 unk4fd[0x17];
    s32 unk514;
};

/**
 * @brief Hit an actor. Only the first hit counts, but the shot flies on.
 * @param self Shot that hits.
 * @param origin Position the hit comes from.
 * @param point Position of the contact.
 * @param hit_actor Actor that was hit.
 */
void hit_actor_with_novas_blaze_shot(Battle36FA00Object* self, s32 origin, void* point, void* hit_actor)
{
    if (self->unk514 == 0)
    {
        hit_actor_with_effect((Battle3B41F0Object2*)self->unk290, origin, (s32)point, (s32)hit_actor);
        self->unk4fc = 1;
        self->unk39d = 0;
        self->unk514++;
    }
}

/** @brief Destroy the object. */
BattleLarvaCrabShot::~BattleLarvaCrabShot()
{
}

/** @brief Update the shot and count down the time until it may show sparks again. */
void BattleLarvaCrabShot::update()
{
    u8 pause_mask = unk2a4;
    BattleStatus* status = g_battle->status;
    bool is_paused = has_missing_bits(status->pause_flags, pause_mask);

    if (!is_paused && status->phase <= 8)
    {
        float time_left = unk510;

        if (!(time_left <= 0.0f))
        {
            unk510 = time_left - g_frame_ticks;
        }
    }

    func_003C8B30((Battle3C8B30Object4*)this);
}

struct Battle36FBC0Object
{
    u8 unk00[0x290];
    u8 unk290[640];
    float unk510;
};

/**
 * @brief Hit an object: show sparks, at most every 10 ticks.
 * @param self Shot that hits.
 * @param origin Unused.
 * @param point Position of the contact.
 */
void hit_object_with_larva_crab_shot(Battle36FBC0Object* self, s32 origin, s32 point)
{
    if (self->unk510 <= 0.0f)
    {
        self->unk510 = 10.0f;
        show_hit_flash((Battle3B3DF0Object*)self->unk290, (const FieldVec4A*)point);
    }
}

/** @brief Destroy the object. */
BattleExecutioner03Laser::~BattleExecutioner03Laser()
{
}

struct Battle36FC70Object
{
    u8 unk00[0x22C];
    s32 unk22c;
};

/**
 * @brief Release the laser and stop using its trail. This happens only once.
 * @param self Laser to release.
 */
void release_laser(BattleGeneralLaser* self)
{
    if (self->unk2a5 == 0)
    {
        Battle36FC70Object* trail = self->trail;

        if (trail != 0)
        {
            trail->unk22c--;
        }

        release_effect((BattleModelSettingsData*)&self->unk290);
    }
}

struct Battle36FCC0Object2
{
    u8 unk00[0x174];
    s32 unk174;
    u8 unk178[0x108];
    Battle36FCC0Object2* unk280;
    u8 unk284[0x2DD];
    u8 unk561;
};

/**
 * @brief Hit the ground: make an explosion there.
 * @param self Laser that landed.
 * @param origin Unused.
 * @param position Place of the hit.
 */
void hit_ground_with_executioner03_laser(Battle36FCC0Object2* self, s32 origin, void* position)
{
    s32 opponent = self->unk174;
    self = self->unk280;

    if (g_battle->status->phase < 5)
    {
        u8 old_action = self->unk561;
        self->unk561 = 6;
        BattleGeneralAttack* attack = (BattleGeneralAttack*)battle_enemy_create_attack((BattleEnemyActor*)self, (Battle27BF90Object6*)D_3E3050, 4,
                                                                                       (Battle27BF90Object7*)position, 0, 0, 0, 0.0f);
        self->unk561 = old_action;

        if (attack != 0)
        {
            attack->target = (void*)opponent;
            attack->hit_mode = 2;
            resident_sound_play_at(g_sound, 440, attack->sound_emitter, 0, 0, 80, 0);
        }
    }
}

class Battle36FD70Object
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

    u8 unk04[0x170];
    s32 unk174;
    u8 unk178[0x158];
    BattleMudmanActor* unk2d0;
    s32 unk2d4;
};

/**
 * @brief Hit the ground: let the owner make its explosion there and end the shot.
 * @param self Shot that landed.
 * @param origin Unused.
 * @param position Place of the hit.
 */
void hit_ground_with_bio_chimera_shot(Battle36FD70Object* self, s32 origin, void* position)
{
    create_biochimera_shot_explosion(self->unk2d0, position, self->unk2d4, self->unk174);
    self->func_slot84((s32)position);
}

class Battle36FDD0Object2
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

    u8 unk04[0x170];
    s32 unk174;
    u8 unk178[0x158];
    BattleEnemyActor* unk2d0;
};

/**
 * @brief Hit the ground: make an explosion there and end the shot.
 * @param self Shot that landed.
 * @param origin Unused.
 * @param position Place of the hit.
 */
void hit_ground_with_frey_shot(Battle36FDD0Object2* self, s32 origin, void* position)
{
    BattleEnemyActor* owner;
    s32 opponent = self->unk174;
    owner = self->unk2d0;

    if (g_battle->status->phase <= 4)
    {
        s32 action = owner->action;
        owner->action = 0;
        BattleGeneralAttack* attack =
            (BattleGeneralAttack*)battle_enemy_create_attack(owner, (Battle27BF90Object6*)D_3E3540, 4, (Battle27BF90Object7*)position, 0, 0, 0, 65535.0f);
        owner->action = action;

        if (attack != 0)
        {
            attack->hit_mode = 2;
            attack->target = (void*)opponent;
            resident_sound_play_at(g_sound, 0x1B7, attack->sound_emitter, 0, 0, 80, 0);
        }
    }

    self->func_slot84((s32)position);
}

struct Battle36FEC0Object
{
    u8 unk00[0xD0];
    u8 unkd0[269];
    s8 unk1dd;
    u8 unk1de[0xDE];
    s8 unk2bc;
    u8 unk2bd[0x17];
    s32 unk2d4;
};

/**
 * @brief Hit an actor. Only the first hit counts, but the shot flies on.
 * @param self Shot that hits.
 * @param origin Position the hit comes from.
 * @param point Position of the contact.
 * @param hit_actor Actor that was hit.
 */
void hit_actor_with_frey_shot(Battle36FEC0Object* self, s32 origin, void* point, void* hit_actor)
{
    if (self->unk2d4 == 0)
    {
        hit_actor_with_effect((Battle3B41F0Object2*)self->unkd0, origin, (s32)point, (s32)hit_actor);
        self->unk2bc = 1;
        self->unk1dd = 0;
        self->unk2d4++;
    }
}

/** @brief Destroy the object. */
BattleEnemyMirageActor::~BattleEnemyMirageActor()
{
}

/** @brief Destroy the object. */
BattleEnemyAdrayActor::~BattleEnemyAdrayActor()
{
}

/** @brief Destroy the object. */
BattleEnemyPeppitaActor::~BattleEnemyPeppitaActor()
{
}

/** @brief Destroy the object. */
BattleEnemyRogerActor::~BattleEnemyRogerActor()
{
}

/** @brief Destroy the object. */
BattleEnemyNelActor::~BattleEnemyNelActor()
{
}

/** @brief Destroy the object. */
BattleEnemyCliffActor::~BattleEnemyCliffActor()
{
}

/** @brief Destroy the object. */
BattleEnemyMariaActor::~BattleEnemyMariaActor()
{
}

/** @brief Destroy the object. */
BattleEnemySophiaActor::~BattleEnemySophiaActor()
{
}

/** @brief Destroy the object. */
BattleEnemyFaytActor::~BattleEnemyFaytActor()
{
}

/** @brief Destroy the object. */
BattleFreyActor::~BattleFreyActor()
{
}

/** @brief Destroy the object. */
BattleLennethActor::~BattleLennethActor()
{
}

/** @brief Destroy the object. */
BattleStormBrigadeActor::~BattleStormBrigadeActor()
{
}

/** @brief Destroy the object. */
BattleLesserEyeActor::~BattleLesserEyeActor()
{
}

class Battle3704C0Object3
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

    u8 unk04[0x5C];
    FieldVec4A unk60;
    u8 unk70[0x228];
    s32 unk298;
    u8 unk29c[0x98];
    s32 unk334;
    u8 unk338[0x65];
    s8 unk39d;
    u8 unk39e[0x1];
    s8 unk39f;
    u8 unk3a0[0xC0];
    FieldVec4A unk460;
    u8 unk470[0x8C];
    s8 unk4fc;
    u8 unk4fd[0x13];
    Battle3100F0Object4* unk510;
    s32 unk514;
    s32 unk518;
    u8 unk51c[0x10];
    s32 unk52c;
};

struct Battle3704C0Object4
{
    FieldVec4A unk00;
};

struct Battle3704C0Object
{
    u8 unk00[0x334];
    s32 unk334;
    u8 unk338[0x18];
    float unk350;
};

/**
 * @brief Hit the ground: one kind explodes, the other stays there and turns into an attack of its own.
 * @param self Shot that landed.
 * @param origin Unused.
 * @param position Place of the hit.
 */
void hit_ground_with_lucifer_after_shot(Battle3704C0Object3* self, s32 origin, Battle3704C0Object4* position)
{
    FieldVec4A center;
    s32 speed_w;
    s32 speed_z;
    s32 speed_y;
    s32 speed_x;

    if (self->unk518 == 0)
    {
        create_luther_explosion(self->unk510, position, self->unk334);
        self->func_slot88((s32)position);
        return;
    }

    if (self->unk514 == 0)
    {
        self->unk39d = 1;
        self->unk4fc = 1;
        center = position->unk00;
        center.y -= 50.0f;
        Battle3100F0Object4* owner;
        s32 opponent = self->unk334;
        owner = self->unk510;

        if (g_battle->status->phase <= 4)
        {
            Battle3704C0Object* attack = (Battle3704C0Object*)battle_enemy_create_attack((BattleEnemyActor*)owner, (Battle27BF90Object6*)D_3E3300, 0,
                                                                                         (Battle27BF90Object7*)&center, 0, 0, 0, 0.0f);

            if (attack != 0)
            {
                start_effect_sequencer((BattleGeneralAttack*)(Battle3B3060Object3*)attack,
                                       (void*)battle_get_indexed_entry((BattleIndexedData*)owner->unkcc0, 0x40), 0);
                attack->unk334 = opponent;
                s32 window = add_attack_window((Battle3C8390Object2*)attack, 4, 10.0f, 50.0f);
                set_attack_window_down_chance((IndexedRecordTableOwnertext_003C1A40*)attack, window, 0xFF);
                set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)attack, window, 20.0f, 25.0f);
                attack->unk350 = 20.0f;
            }
        }

        self->unk60 = center;
        self->unk39d = 0;
        loop_motion_section((BattleActor*)self, 0, 1, 1, 0);
        speed_x = 0;
        speed_y = 0;
        speed_z = 0;
        speed_w = 0;
        self->unk460 = speed_x;
        self->unk52c = 0x477FFF00;
        self->unk39f = 1;
        self->unk298 = 3;
        self->unk514++;
    }
}

struct Battle370690Object4
{
    u8 unk00[0x558];
    u8 unk558;
};

struct Battle370690Object3
{
    u8 unk00[0x290];
    u8 unk290[269];
    s8 unk39d;
    u8 unk39e[0x15E];
    s8 unk4fc;
    u8 unk4fd[0x13];
    s32 unk510;
    u8 unk514[0x18];
    float unk52c;
};

struct Battle370690Object
{
    float unk00;
    u8 unk04[0x2FE0];
};

struct Battle370690Object2
{
    float unk00;
};

/**
 * @brief Hit an actor unless one of the shots hit it a moment ago.
 * @param self Shot that hits.
 * @param origin Position the hit comes from.
 * @param point Position of the contact.
 * @param hit_actor Actor that was hit.
 * @param unused Unused.
 */
void hit_actor_with_lucifer_after_shot(Battle370690Object3* self, s32 origin, s32 point, Battle370690Object4* hit_actor, s32 unused)
{
    s32 timer_offset = hit_actor->unk558 * 4;
    Battle370690Object* timer_owner = (Battle370690Object*)(timer_offset + self->unk510);
    timer_owner++;

    if (timer_owner->unk00 <= 0.0f)
    {
        hit_actor_with_effect((Battle3B41F0Object2*)self->unk290, origin, (s32)((void*)point), (s32)hit_actor);
        self->unk4fc = 1;
        self->unk39d = 0;
        Battle370690Object2* timer = (Battle370690Object2*)(timer_offset + self->unk510 + 0x2FE4);
        timer->unk00 = self->unk52c;
    }
}

/** @brief Destroy the object. */
BattleLuciferAfterActor::~BattleLuciferAfterActor()
{
}

struct Battle370780Object2
{
    s32 unk00;
    u8 unk04[0x2FA4];
    Battle370780Object* unk2fa8[1];
};

class Battle370780Object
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
};

/**
 * @brief Destroy the enemy and give its two tracks back.
 * @param self Enemy to destroy.
 * @param frees_memory Greater than zero to free the memory too.
 * @return The enemy.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00370780(Battle370780Object2* self, s16 frees_memory)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_163570;

        for (s32 i = 0; i < 2; i++)
        {
            Battle370780Object* track = self->unk2fa8[i];

            if (track != 0)
            {
                track->func_slot58();
                self->unk2fa8[i] = 0;
            }
        }

        if (self != 0)
        {
            self->unk00 = (s32)D_15F780;
            destroy_battle_actor((Battle2A8300Object2*)self, 0);
        }

        if (frees_memory > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

/** @brief Destroy the object. */
BattleBioChimeraActor::~BattleBioChimeraActor()
{
}

/** @brief Destroy the object. */
BattleExecutioner03Actor::~BattleExecutioner03Actor()
{
}

/** @brief Run the special attack with the steps that skill 3 uses too. */
void BattleExecutioner03Actor::update_special_attack_1()
{
    update_enforcer_special_attack(this);
}

/** @brief Run skill 3 with the steps that the special attack uses too. */
void BattleExecutioner03Actor::update_skill_3()
{
    update_enforcer_special_attack(this);
}

/** @brief Destroy the object. */
BattleGabrielCelestaActor::~BattleGabrielCelestaActor()
{
}

/** @brief Destroy the object. */
BattleIseriaQueenLaser::~BattleIseriaQueenLaser()
{
}

/**
 * @brief Do nothing when the laser hits the ground.
 * @param self Laser that landed.
 */
void hit_ground_with_laser(void* self)
{
}

/**
 * @brief Hit an actor. Only the first hit counts, but the laser goes on.
 * @param self Laser that hits.
 * @param origin Position the hit comes from.
 * @param point Position of the contact.
 * @param hit_actor Actor that was hit.
 */
void hit_actor_with_iseria_queen_laser(void* self, s32 origin, void* point, void* hit_actor)
{
    u8* bytes = static_cast<u8*>(self);

    if (*(u32*)(bytes + 0x284) == 0)
    {
        hit_actor_with_effect((Battle3B41F0Object2*)(bytes + 0xD0), origin, (s32)point, (s32)hit_actor);
        bytes[0x1DD] = 0;
        (*(u32*)(bytes + 0x284))++;
    }
}

/** @brief Destroy the object. */
BattleIseriaQueenActor::~BattleIseriaQueenActor()
{
}

/** @brief Destroy the object. */
BattleCrocellActor::~BattleCrocellActor()
{
}

/** @brief Destroy the object. */
BattleMasqueActor::~BattleMasqueActor()
{
}

/** @brief Destroy the object. */
BattleNoblemanActor::~BattleNoblemanActor()
{
}

/** @brief Destroy the object. */
BattleLarvaCrabActor::~BattleLarvaCrabActor()
{
}

/** @brief Destroy the object. */
BattleShadowSavantActor::~BattleShadowSavantActor()
{
}

/** @brief Destroy the object. */
BattleRobinwindActor::~BattleRobinwindActor()
{
}

/** @brief Destroy the object. */
BattleSoldier06Actor::~BattleSoldier06Actor()
{
}

/** @brief Destroy the object. */
BattleFlyingKnightActor::~BattleFlyingKnightActor()
{
}

/** @brief Destroy the object. */
BattleRamGuardianActor::~BattleRamGuardianActor()
{
}

/** @brief Destroy the object. */
BattleShriekerActor::~BattleShriekerActor()
{
}

/** @brief Destroy the object. */
BattleGiantViperActor::~BattleGiantViperActor()
{
}

/** @brief Destroy the object. */
BattleDireWolfActor::~BattleDireWolfActor()
{
}

/** @brief Destroy the object. */
BattlePyroHydraActor::~BattlePyroHydraActor()
{
}

/** @brief Destroy the object. */
BattleMothGiantActor::~BattleMothGiantActor()
{
}

/** @brief Destroy the object. */
BattleSoldier04Actor::~BattleSoldier04Actor()
{
}

struct Battle371190Object2
{
    s32 unk00;
    u8 unk04[0x2FAC];
    Battle371190Object* unk2fb0[1];
};

class Battle371190Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

/**
 * @brief Destroy the enemy and the three objects it holds.
 * @param self Enemy to destroy.
 * @param frees_memory Greater than zero to free the memory too.
 * @return The enemy.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00371190(Battle371190Object2* self, s16 frees_memory)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_1652B0;

        for (s32 i = 0; i < 3; i++)
        {
            Battle371190Object* held_object = self->unk2fb0[i];

            if (held_object != 0)
            {
                held_object->func_slot10();
                self->unk2fb0[i] = 0;
            }
        }

        if (self != 0)
        {
            self->unk00 = (s32)D_15F780;
            destroy_battle_actor((Battle2A8300Object2*)self, 0);
        }

        if (frees_memory > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

/** @brief Destroy the object. */
BattleBelzeberActor::~BattleBelzeberActor()
{
}

/** @brief Run skill 1, the first form of a skill that both numbers share. */
void BattleBelzeberActor::update_skill_1()
{
    drain_all_opponents((Battle32E520Object6*)this, 0);
}

/** @brief Run skill 2, the second form of the skill that skill 1 uses. */
void BattleBelzeberActor::update_skill_2()
{
    drain_all_opponents((Battle32E520Object6*)this, 1);
}

/** @brief Destroy the object. */
BattleCockatriceRockfall::~BattleCockatriceRockfall()
{
}

/** @brief Destroy the object. */
BattleCockatriceActor::~BattleCockatriceActor()
{
}

/** @brief Destroy the object. */
BattleMachine06Actor::~BattleMachine06Actor()
{
}

/** @brief Destroy the object. */
BattleMachine05Actor::~BattleMachine05Actor()
{
}

/** @brief Destroy the object. */
BattleAttackBotActor::~BattleAttackBotActor()
{
}

/** @brief Destroy the object. */
BattleMechaflyActor::~BattleMechaflyActor()
{
}

/** @brief Destroy the object. */
BattleUnholyTerrorActor::~BattleUnholyTerrorActor()
{
}

/**
 * @brief Run a normal attack. For attack 6 the enemy sets four times and starts the steps it shares with the special attack.
 */
void BattleUnholyTerrorActor::update_attack()
{
    if (action == 6)
    {
        fade_out_start = 20.0f;
        fade_out_time = 10.0f;
        fade_in_start = 10.0f;
        fade_in_time = 10.0f;
        teleport_unholy_terror((Battle335A80Object5*)this, 0);
        return;
    }

    battle_enemy_update_action(this);
}

/** @brief Run the special attack: set four times and run the steps it shares with attack 6. */
void BattleUnholyTerrorActor::update_special_attack_1()
{
    fade_out_start = 20.0f;
    fade_out_time = 10.0f;
    fade_in_start = 10.0f;
    fade_in_time = 10.0f;
    teleport_unholy_terror((Battle335A80Object5*)this, 1);
}

/** @brief Run skill 1, the first form of a skill that both numbers share. */
void BattleUnholyTerrorActor::update_skill_1()
{
    drain_unholy_terror_target((Battle335240Object2*)this, 0);
}

/** @brief Run skill 2, the second form of the skill that skill 1 uses. */
void BattleUnholyTerrorActor::update_skill_2()
{
    drain_unholy_terror_target((Battle335240Object2*)this, 1);
}

/** @brief Destroy the object. */
BattleNoviceFighterActor::~BattleNoviceFighterActor()
{
}

/** @brief Destroy the object. */
BattleLesserDemonActor::~BattleLesserDemonActor()
{
}

struct FloatField6A8_00370690
{
    u8 pad[0x6A8];
    float value;
};

void BattleLesserDemonActor::start_random_attack()
{
    if (((FloatField6A8_00370690*)this)->value == 0.0f)
    {
        this->BattleEnemyActor::start_random_attack();
    }
}

/**
 * @brief Start a skill, but only on the ground.
 * @param action Action of the skill, 18 is skill 1.
 * @param opponent Target, or null to pick one.
 */
void BattleLesserDemonActor::start_skill(s32 action, s32 opponent)
{
    if (((FloatField6A8_00370690*)this)->value == 0.0f)
    {
        start_enemy_skill((Battle27E740Object2*)this, action, (BattleActor*)opponent);
    }
}

/**
 * @brief Start the special attack when a character is in reach, but only on the ground.
 * @param self Enemy that attacks.
 * @return Whether it was started.
 */
s32 start_lesser_demon_special_in_reach(BattleLesserDemonActor* self)
{
    if (((FloatField6A8_00370690*)self)->value != 0.0f)
    {
        return 0;
    }

    return start_enemy_special_in_reach((Battle27E420Object7*)self);
}

/** @brief Begin a normal attack. In the air it is canceled. */
void BattleLesserDemonActor::begin_attack()
{
    if (flight_height != 0.0f)
    {
        battle_actor_set_state((Battle2A0720Object4*)this, 0);
        return;
    }

    this->BattleEnemyActor::begin_attack();
}

/**
 * @brief Begin a skill. In the air it is canceled.
 * @param self Enemy that uses the skill.
 * @param announces Nonzero to show the name of the skill.
 * @param unused Unused.
 */
void begin_lesser_demon_skill(BattleLesserDemonActor* self, s32 announces, s32 unused)
{
    if (self->flight_height != 0.0f)
    {
        battle_actor_set_state((Battle2A0720Object4*)self, 0);
        return;
    }

    ((BattleEnemyActor*)(Battle27DDF0Object3*)self)->BattleEnemyActor::begin_skill(announces);
}

/** @brief Begin the special attack. In the air it is canceled. */
void BattleLesserDemonActor::begin_special_attack()
{
    if (flight_height != 0.0f)
    {
        battle_actor_set_state((Battle2A0720Object4*)this, 0);
        return;
    }

    ((BattleEnemyActor*)(Battle27DCE0Object2*)this)->BattleEnemyActor::begin_special_attack();
}

/** @brief Destroy the object. */
BattleDoradoActor::~BattleDoradoActor()
{
}

/** @brief Run skill 1 with two repeats of the steps it shares with skill 2. */
void BattleDoradoActor::update_skill_1()
{
    update_dorado_rush((Battle338840Object4*)this, 2);
}

/** @brief Run skill 2 with five repeats of the steps it shares with skill 1. */
void BattleDoradoActor::update_skill_2()
{
    update_dorado_rush((Battle338840Object4*)this, 5);
}

/** @brief Destroy the object. */
BattleCurrentFishActor::~BattleCurrentFishActor()
{
}

/** @brief Destroy the object. */
BattleWaterReaperActor::~BattleWaterReaperActor()
{
}

/** @brief Destroy the object. */
BattleSootieActor::~BattleSootieActor()
{
}

/** @brief Destroy the object. */
BattleCrystalStatueActor::~BattleCrystalStatueActor()
{
}

/** @brief Destroy the object. */
BattleAzazelActor::~BattleAzazelActor()
{
}

/** @brief Destroy the object. */
BattleFloatingArmorActor::~BattleFloatingArmorActor()
{
}

/** @brief Destroy the object. */
BattleIncapacitatorActor::~BattleIncapacitatorActor()
{
}

/** @brief Destroy the object. */
BattleGhostlyHagActor::~BattleGhostlyHagActor()
{
}

/** @brief Destroy the object. */
BattleNovasBlazeActor::~BattleNovasBlazeActor()
{
}

/** @brief Destroy the object. */
BattlePuppetGolemActor::~BattlePuppetGolemActor()
{
}

/**
 * @brief Begin a skill, but only if no enemy stands in the way. Otherwise it is canceled.
 * @param announces Nonzero to show the name of the skill.
 */
void BattlePuppetGolemActor::begin_skill(s32 announces)
{
    if (find_actor_near_puppet_golem(this, 0) == 0)
    {
        this->BattleEnemyActor::begin_skill(announces);
        return;
    }

    battle_actor_set_state((Battle2A0720Object4*)this, 0);
}

/** @brief Destroy the object. */
BattleGrapeVineActor::~BattleGrapeVineActor()
{
}

/** @brief Destroy the object. */
BattleGiantBatActor::~BattleGiantBatActor()
{
}

/** @brief Destroy the object. */
BattleChimeraActor::~BattleChimeraActor()
{
}

/** @brief Start a random attack, but only on the ground. */
void BattleChimeraActor::start_random_attack()
{
    if (((FloatField6A8_00370690*)this)->value == 0.0f)
    {
        this->BattleEnemyActor::start_random_attack();
    }
}

/**
 * @brief Start a skill if it fits: one skill works on the ground only, all others in the air only.
 * @param action Action of the skill, 18 is skill 1.
 * @param opponent Target, or null to pick one.
 */
void BattleChimeraActor::start_skill(s32 action, s32 opponent)
{
    if (action == 0x12 != ((flight_height == 0.0f) & 0xFF))
    {
        start_enemy_skill((Battle27E740Object2*)this, action, (BattleActor*)opponent);
    }
}

/**
 * @brief Start the special attack when a character is in reach, but only on the ground.
 * @param self Enemy that attacks.
 * @return Whether it was started.
 */
s32 start_chimera_special_in_reach(BattleChimeraActor* self)
{
    if (((FloatField6A8_00370690*)self)->value != 0.0f)
    {
        return 0;
    }

    return start_enemy_special_in_reach((Battle27E420Object7*)self);
}

/** @brief Begin a normal attack. In the air it is canceled. */
void BattleChimeraActor::begin_attack()
{
    if (flight_height != 0.0f)
    {
        battle_actor_set_state((Battle2A0720Object4*)this, 0);
        return;
    }

    this->BattleEnemyActor::begin_attack();
}

/** @brief Begin the special attack. In the air it is canceled. */
void BattleChimeraActor::begin_special_attack()
{
    if (flight_height != 0.0f)
    {
        battle_actor_set_state((Battle2A0720Object4*)this, 0);
        return;
    }

    ((BattleEnemyActor*)(Battle27DCE0Object2*)this)->BattleEnemyActor::begin_special_attack();
}

/** @brief Destroy the object. */
BattleToadBeastActor::~BattleToadBeastActor()
{
}

/** @brief Destroy the object. */
BattleBogleActor::~BattleBogleActor()
{
}

/** @brief Destroy the object. */
BattleKillerWaspActor::~BattleKillerWaspActor()
{
}

/** @brief Destroy the object. */
BattleExecutioner02Actor::~BattleExecutioner02Actor()
{
}

/** @brief Destroy the object. */
BattleDragonZombieActor::~BattleDragonZombieActor()
{
}

class Battle372460Object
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

    virtual void func_slot80(s32 value0, s32 value1);

    u8 unk04[0x28C];
    u8 unk290[1];
};

/**
 * @brief Hit an actor, then run the routine that ends the shot.
 * @param self Attack that hits.
 * @param origin Position the hit comes from.
 * @param point Position of the contact.
 * @param hit_actor Actor that was hit.
 */
void hit_actor_with_love_witch_attack(Battle372460Object* self, s32 origin, s32 point, void* hit_actor)
{
    hit_actor_with_effect((Battle3B41F0Object2*)self->unk290, origin, (s32)((void*)point), (s32)hit_actor);
    self->func_slot80(origin, point);
}

/** @brief Destroy the object. */
BattleLoveWitchActor::~BattleLoveWitchActor()
{
}

/** @brief Destroy the object. */
BattleHugeSpiderStickyWave::~BattleHugeSpiderStickyWave()
{
}

struct Battle3725F0Object
{
    u8 unk00[0x1F0];
    u8 unk1f0[624];
    FieldVec4A unk460;
    u8 unk470[0xA4];
    u8 unk514;
};

/**
 * @brief Let the net land: go on with its motion and stop its flight. This happens only once.
 * @param self Net that landed.
 */
void hit_ground_with_huge_spider_net(Battle3725F0Object* self)
{
    FieldVec4A velocity;

    if (self->unk514 == 0)
    {
        set_motion_hold((BattlePartSet*)self->unk1f0, 0);
        resume_motion((BattlePartSet*)self->unk1f0);
        velocity.x = 0.0f;
        velocity.w = 1.0f;
        velocity.y = 0.0f;
        velocity.z = 0.0f;
        self->unk460 = velocity;
        self->unk514 = 1;
    }
}

/** @brief Destroy the object. */
BattleHugeSpiderActor::~BattleHugeSpiderActor()
{
}

/** @brief Destroy the object. */
BattleStagBeetleActor::~BattleStagBeetleActor()
{
}

/** @brief Start a random attack, but only on the ground. */
void BattleStagBeetleActor::start_random_attack()
{
    if (((FloatField6A8_00370690*)this)->value == 0.0f)
    {
        this->BattleEnemyActor::start_random_attack();
    }
}

/**
 * @brief Start a skill, but only on the ground.
 * @param action Action of the skill, 18 is skill 1.
 * @param opponent Target, or null to pick one.
 */
void BattleStagBeetleActor::start_skill(s32 action, s32 opponent)
{
    if (((FloatField6A8_00370690*)this)->value == 0.0f)
    {
        start_enemy_skill((Battle27E740Object2*)this, action, (BattleActor*)opponent);
    }
}

/**
 * @brief Start the special attack when a character is in reach, but only on the ground.
 * @param self Enemy that attacks.
 * @return Whether it was started.
 */
s32 start_stag_beetle_special_in_reach(BattleStagBeetleActor* self)
{
    if (((FloatField6A8_00370690*)self)->value != 0.0f)
    {
        return 0;
    }

    return start_enemy_special_in_reach((Battle27E420Object7*)self);
}

/** @brief Begin a normal attack. In the air it is canceled. */
void BattleStagBeetleActor::begin_attack()
{
    if (flight_height != 0.0f)
    {
        battle_actor_set_state((Battle2A0720Object4*)this, 0);
        return;
    }

    this->BattleEnemyActor::begin_attack();
}

/**
 * @brief Begin a skill. In the air it is canceled.
 * @param announces Nonzero to show the name of the skill.
 */
void BattleStagBeetleActor::begin_skill(s32 announces)
{
    if (flight_height != 0.0f)
    {
        battle_actor_set_state((Battle2A0720Object4*)this, 0);
        return;
    }

    ((BattleEnemyActor*)(Battle27DDF0Object3*)this)->BattleEnemyActor::begin_skill(announces);
}

/** @brief Begin the special attack. In the air it is canceled. */
void BattleStagBeetleActor::begin_special_attack()
{
    if (flight_height != 0.0f)
    {
        battle_actor_set_state((Battle2A0720Object4*)this, 0);
        return;
    }

    ((BattleEnemyActor*)(Battle27DCE0Object2*)this)->BattleEnemyActor::begin_special_attack();
}

/** @brief Destroy the object. */
BattleMachine07Actor::~BattleMachine07Actor()
{
}

/** @brief Destroy the object. */
BattleSkeletonWarriorActor::~BattleSkeletonWarriorActor()
{
}

/** @brief Destroy the object. */
BattlePolyhedronActor::~BattlePolyhedronActor()
{
}

/** @brief Run skill 1. The second kind of polyhedron blows itself up, the first one charges. */
void BattlePolyhedronActor::update_skill_1()
{
    if (variant >> 4 != 0)
    {
        explode_polyhedron((Battle34BA30Object6*)this);
        return;
    }

    func_0034BCD0(this);
}

/** @brief Run skill 2. The first kind of polyhedron blows itself up. */
void BattlePolyhedronActor::update_skill_2()
{
    if (variant >> 4 == 0)
    {
        explode_polyhedron((Battle34BA30Object6*)this);
        return;
    }

    battle_enemy_update_action(this);
}

struct Battle372AB0Object
{
    u8 unk00[0xF0];
    u8 unkf0[480];
    u8 unk2d0[16];
    FieldVec4A unk2e0;
    FieldVec4A unk2f0;
};

struct Battle372AB0Object2
{
    u8 unk00[0x10];
};

/**
 * @brief Move a vector on by a step.
 * @param vector Vector to move.
 * @param step Step to add.
 */
static inline void advance_xyz(FieldVec4A& vector, const FieldVec4A& step)
{
    vector.x += step.x;
    vector.y += step.y;
    vector.z += step.z;
}

/**
 * @brief Add a vector to another one.
 * @param vector Vector to change.
 * @param other Vector to add.
 * @return Sum of the two.
 */
static inline FieldVec4A add_vector(FieldVec4A& vector, const FieldVec4A& other)
{
    vector.x += other.x;
    vector.y += other.y;
    vector.z += other.z;
    return vector;
}

/**
 * @brief Move a vector on by a step.
 * @param vector Vector to move.
 * @param step Step to add.
 * @return New value.
 */
static inline FieldVec4A advance_vector(FieldVec4A& vector, const FieldVec4A& step)
{
    add_vector(vector, step);
    return vector;
}

/** @brief Update the missile and bend its path by turning the start direction a little more each time. */
void BattleFireCorpseMissile::update()
{
    Battle372AB0Object* self = (Battle372AB0Object*)this;
    Battle372AB0Object2 rotation;
    lib_quaternion_from_euler((FieldVec4B*)&rotation, (float*)&self->unk2e0);
    func_004CEAE0(&rotation, self->unk2d0);
    advance_vector(self->unk2e0, self->unk2f0);
    func_004CCBE0(&rotation, self->unkf0);
    func_003C9480((Battle3C9480Object4*)self);
}

/** @brief Destroy the object. */
BattleFireCorpseActor::~BattleFireCorpseActor()
{
}

/**
 * @brief Remember what an attacker did. A deadly hit starts the time after which the body dissolves.
 * @param attacker Attacker, or null.
 * @param unused Unused.
 * @param flags Flags of the hit.
 * @param hp_damage HP damage.
 * @param mp_damage MP damage.
 * @param unused2 Unused.
 */
void BattleFireCorpseActor::record_damage_taken(void* attacker, s32 unused, s32 flags, s32 hp_damage, s32 mp_damage, s32 unused2)
{
    if (flags & 2 && dissolve_time == 0.0f)
    {
        dissolve_time = 1.0f;
    }

    record_enemy_damage((Battle28BEC0Object18*)this, (Battle28BEC0Object19*)attacker, unused, flags, hp_damage, mp_damage, unused2);
}

/** @brief Destroy the object. */
BattleTrapPlantActor::~BattleTrapPlantActor()
{
}

/** @brief Destroy the object. */
BattleNecromancerActor::~BattleNecromancerActor()
{
}

/** @brief Destroy the object. */
BattleChameleonActor::~BattleChameleonActor()
{
}

/** @brief Destroy the object. */
BattleSlimeActor::~BattleSlimeActor()
{
}

/** @brief Destroy the object. */
BattlePorcupineActor::~BattlePorcupineActor()
{
}

/** @brief Destroy the object. */
BattleCommonSoldierActor::~BattleCommonSoldierActor()
{
}

/** @brief Destroy the object. */
BattleBatActor::~BattleBatActor()
{
}

/** @brief Destroy the object. */
BattleTarantulaActor::~BattleTarantulaActor()
{
}

/** @brief Destroy the object. */
BattleSgActor::~BattleSgActor()
{
}

/** @brief Destroy the object. */
BattleYuantiActor::~BattleYuantiActor()
{
}

/** @brief Destroy the object. */
BattleIronGolemActor::~BattleIronGolemActor()
{
}

/** @brief Run the special attack, one of the golem's smashes. */
void BattleIronGolemActor::update_special_attack_1()
{
    update_iron_golem_smash(this);
}

/** @brief Run a normal attack, one of the golem's smashes. */
void BattleIronGolemActor::update_attack()
{
    update_iron_golem_smash(this);
}

/** @brief Run skill 2, the smash with both sides. */
void BattleIronGolemActor::update_skill_2()
{
    update_iron_golem_smash(this);
}

/** @brief Destroy the object. */
BattleScorpionActor::~BattleScorpionActor()
{
}

/** @brief Destroy the object. */
BattleDemonicHoundActor::~BattleDemonicHoundActor()
{
}

/** @brief Destroy the object. */
BattleDemonImpActor::~BattleDemonImpActor()
{
}

/** @brief Destroy the object. */
BattleLizardManActor::~BattleLizardManActor()
{
}

/** @brief Destroy the object. */
BattleGiantMantisActor::~BattleGiantMantisActor()
{
}

/** @brief Destroy the object. */
BattleShellbyActor::~BattleShellbyActor()
{
}

/** @brief Destroy the object. */
BattleNortonActor::~BattleNortonActor()
{
}

/** @brief Destroy the object. */
BattleMachine03Actor::~BattleMachine03Actor()
{
}

/** @brief Destroy the object. */
BattleBigFootAttack::~BattleBigFootAttack()
{
}

/** @brief Destroy the object. */
BattleBigFootActor::~BattleBigFootActor()
{
}

/** @brief Destroy the object. */
BattleAquaRegiaAttack::~BattleAquaRegiaAttack()
{
}

/** @brief Destroy the object. */
BattleAquaRegiaActor::~BattleAquaRegiaActor()
{
}

/** @brief Destroy the object. */
BattleBrassDragonActor::~BattleBrassDragonActor()
{
}

/** @brief Destroy the object. */
BattleEarthDragonActor::~BattleEarthDragonActor()
{
}

/** @brief Run skill 1, the first breath. */
void BattleEarthDragonActor::update_skill_1()
{
    update_earth_dragon_breath(this, 0);
}

/** @brief Run skill 2, the second breath. */
void BattleEarthDragonActor::update_skill_2()
{
    update_earth_dragon_breath(this, 1);
}

/** @brief Start a random attack, but only on the ground. */
void BattleEarthDragonActor::start_random_attack()
{
    if (((FloatField6A8_00370690*)this)->value == 0.0f)
    {
        this->BattleEnemyActor::start_random_attack();
    }
}

/**
 * @brief Start a skill if it fits: skill 2 works in the air only, all others on the ground only.
 * @param action Action of the skill, 18 is skill 1.
 * @param opponent Target, or null to pick one.
 */
void BattleEarthDragonActor::start_skill(s32 action, s32 opponent)
{
    if (flight_height == 0.0f)
    {
        if (action == 0x13)
        {
            return;
        }

        goto block_6;
    }

    if (action == 0x13)
    {
    block_6:
        start_enemy_skill((Battle27E740Object2*)this, action, (BattleActor*)opponent);
    }
}

/**
 * @brief Start the special attack when a character is in reach, but only on the ground.
 * @param self Enemy that attacks.
 * @return Whether it was started.
 */
s32 start_earth_dragon_special_in_reach(BattleEarthDragonActor* self)
{
    if (((FloatField6A8_00370690*)self)->value != 0.0f)
    {
        return 0;
    }

    return start_enemy_special_in_reach((Battle27E420Object7*)self);
}

/** @brief Begin a normal attack. In the air it is canceled. */
void BattleEarthDragonActor::begin_attack()
{
    if (flight_height != 0.0f)
    {
        battle_actor_set_state((Battle2A0720Object4*)this, 0);
        return;
    }

    this->BattleEnemyActor::begin_attack();
}

/**
 * @brief Begin a skill if it fits: skill 2 works in the air only, all others on the ground only. Otherwise it is canceled.
 * @param self Enemy that uses the skill.
 * @param announces Nonzero to show the name of the skill.
 * @param unused Unused.
 * @param unused2 Unused.
 */
void begin_earth_dragon_skill(BattleEarthDragonActor* self, s32 announces, s32 unused, s32 unused2)
{
    if (self->flight_height == 0.0f)
    {
        if (self->action == 0x13)
        {
            battle_actor_set_state((Battle2A0720Object4*)self, 0);
            return;
        }

        goto block_6;
    }

    if (self->action != 0x13)
    {
        battle_actor_set_state((Battle2A0720Object4*)self, 0);
        return;
    }

block_6:
    ((BattleEnemyActor*)(Battle27DDF0Object3*)self)->BattleEnemyActor::begin_skill(announces);
}

/** @brief Begin the special attack. In the air it is canceled. */
void BattleEarthDragonActor::begin_special_attack()
{
    if (flight_height != 0.0f)
    {
        battle_actor_set_state((Battle2A0720Object4*)this, 0);
        return;
    }

    ((BattleEnemyActor*)(Battle27DCE0Object2*)this)->BattleEnemyActor::begin_special_attack();
}

/** @brief Destroy the object. */
BattleThievingScumbagActor::~BattleThievingScumbagActor()
{
}

/** @brief Destroy the object. */
BattleEarthPlutoActor::~BattleEarthPlutoActor()
{
}

/** @brief Destroy the object. */
BattleRivingArmorActor::~BattleRivingArmorActor()
{
}

/** @brief Destroy the object. */
BattleAxeBeakActor::~BattleAxeBeakActor()
{
}

/** @brief Destroy the object. */
BattleTutorialEnemyActor::~BattleTutorialEnemyActor()
{
}

/** @brief Destroy the object. */
BattleFirstLutherActor::~BattleFirstLutherActor()
{
}

/** @brief Destroy the object. */
BattleBlairActor::~BattleBlairActor()
{
}

/** @brief Destroy the object. */
BattleDragoonActor::~BattleDragoonActor()
{
}

struct Func00373DC0Object
{
    u8 unk00[0x2F9C];
    u32 unk2F9C;
};

/** @brief Remember that the current skill hit someone. */
void BattleDragoonActor::record_damage_dealt(void*, s32, s32, s32, s32, u8)
{
    ((Func00373DC0Object*)this)->unk2F9C = 1;
}

/** @brief Destroy the object. */
BattleProclaimerActor::~BattleProclaimerActor()
{
}

class Battle373E40Object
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
};

/** @brief Give the height track of the dive back and destroy the enemy. */
BattleHarpyActor::~BattleHarpyActor()
{
    Battle373E40Object* track = (Battle373E40Object*)dive_height_track;

    if (track != 0)
    {
        track->func_slot58();
        dive_height_track = 0;
    }
}

/** @brief Destroy the object. */
BattleArcDemonActor::~BattleArcDemonActor()
{
}

/** @brief Destroy the object. */
BattleGreaterDemonActor::~BattleGreaterDemonActor()
{
}

/** @brief Destroy the object. */
BattleSuccubusActor::~BattleSuccubusActor()
{
}

/** @brief Destroy the object. */
BattleEnemyAlbelActor::~BattleEnemyAlbelActor()
{
}

struct Battle3740A0Object
{
    u8 unk00[0x4];
    u8 unk04;
    u8 unk05[0x1B];
    u8 unk20[1];
};

/**
 * @brief Make the second attack if a hit on an actor asks for it, then hit the actor.
 * @param self Flight that hits.
 * @param origin Position the hit comes from.
 * @param point Position of the contact.
 * @param hit_actor Actor that was hit.
 */
void hit_actor_with_follow_up_flight_model(Battle3740A0Object* self, s32 origin, void* point, s32 hit_actor)
{
    if (self->unk04 != 0)
    {
        create_follow_up_attack((Battle349F70Object3*)self, (Battle349F70Object4*)point);
    }

    hit_actor_with_model_flight((Battle3C92E0Object*)self->unk20, origin, (Battle3C92E0Object2*)point, (void*)hit_actor);
}

struct Battle374110Object2
{
    u8 unk00[0x5];
    u8 unk05;
    u8 unk06[0x1A];
    u8 unk20[1];
};

class Battle374110Object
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
 * @brief Make the second attack if a hit on an object asks for it, then end the flight.
 * @param self Flight that hits.
 * @param origin Position the hit comes from.
 * @param point Position of the contact.
 */
void hit_object_with_follow_up_flight_model(Battle374110Object2* self, s32 origin, void* point)
{
    if (self->unk05 != 0)
    {
        create_follow_up_attack((Battle349F70Object3*)self, (Battle349F70Object4*)point);
    }

    ((Battle374110Object*)self->unk20)->func_slot84((s32)point);
}

struct Battle374160Object2
{
    u8 unk00[0x6];
    u8 unk06;
    u8 unk07[0x19];
    u8 unk20[1];
};

class Battle374160Object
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
 * @brief Make the second attack if a hit on the ground asks for it, then end the flight.
 * @param self Flight that hits.
 * @param origin Position the hit comes from.
 * @param point Position of the contact.
 */
void hit_ground_with_follow_up_flight_model(Battle374160Object2* self, s32 origin, void* point)
{
    if (self->unk06 != 0)
    {
        create_follow_up_attack((Battle349F70Object3*)self, (Battle349F70Object4*)point);
    }

    ((Battle374160Object*)self->unk20)->func_slot84((s32)point);
}

s32 BattleFollowUpFlightModel::prepare_next_attack(void* object)
{
    BattleEffect* effect = (BattleEffect*)object;
    effect->target = target;
    effect->unk338 = unk338;
    ((BattleEffectOwner&)*effect).link_owner();
    s32 value35c = attack_index;
    effect->attack_kind = attack_kind;
    effect->attack_index = value35c;
    return (s32)unk338 + 0xCC0;
}

struct Battle374220Object
{
    u8 unk00[0x4];
    u8 unk04;
    u8 unk05[0x1B];
    u8 unk20[1];
};

/**
 * @brief Make the second attack if a hit on an actor asks for it, then hit the actor.
 * @param self Flight that hits.
 * @param origin Position the hit comes from.
 * @param point Position of the contact.
 * @param hit_actor Actor that was hit.
 */
void hit_actor_with_follow_up_flight(Battle374220Object* self, s32 origin, void* point, void* hit_actor)
{
    if (self->unk04 != 0)
    {
        create_follow_up_attack((Battle349F70Object3*)self, (Battle349F70Object4*)point);
    }

    hit_actor_with_flight((Battle3C8990Object*)self->unk20, origin, (Battle3C8990Object2*)point, hit_actor);
}

struct Battle374290Object2
{
    u8 unk00[0x5];
    u8 unk05;
    u8 unk06[0x1A];
    u8 unk20[1];
};

class Battle374290Object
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
 * @brief Make the second attack if a hit on an object asks for it, then end the flight.
 * @param self Flight that hits.
 * @param origin Position the hit comes from.
 * @param point Position of the contact.
 */
void hit_object_with_follow_up_flight(Battle374290Object2* self, s32 origin, void* point)
{
    if (self->unk05 != 0)
    {
        create_follow_up_attack((Battle349F70Object3*)self, (Battle349F70Object4*)point);
    }

    ((Battle374290Object*)self->unk20)->func_slot88((s32)point);
}

struct Battle3742E0Object2
{
    u8 unk00[0x6];
    u8 unk06;
    u8 unk07[0x19];
    u8 unk20[1];
};

class Battle3742E0Object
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
 * @brief Make the second attack if a hit on the ground asks for it, then end the flight.
 * @param self Flight that hits.
 * @param origin Position the hit comes from.
 * @param point Position of the contact.
 */
void hit_ground_with_follow_up_flight(Battle3742E0Object2* self, s32 origin, void* point)
{
    if (self->unk06 != 0)
    {
        create_follow_up_attack((Battle349F70Object3*)self, (Battle349F70Object4*)point);
    }

    ((Battle3742E0Object*)self->unk20)->func_slot88((s32)point);
}

s32 BattleFollowUpFlight::prepare_next_attack(void* object)
{
    BattleEffect* effect = (BattleEffect*)object;
    effect->target = target;
    effect->unk338 = unk338;
    ((BattleEffectOwner&)*effect).link_owner();
    s32 value35c = attack_index;
    effect->attack_kind = attack_kind;
    effect->attack_index = value35c;
    return (s32)unk338 + 0xCC0;
}

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
#pragma inline_bottom_up on
/**
 * @brief Take a free track from a pool.
 * @param pool Pool to take from; may be null.
 * @return The track with its state reset, or null when there is no pool or every slot is used.
 */
LibPooledFloatCurveTrack* float_curve_track_pool_allocate(LibTrackPool<LibPooledFloatCurveTrack>* pool)
{
    if (pool == 0)
    {
        return 0;
    }

    return pool->allocate();
}
#pragma pop

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
#pragma inline_bottom_up on
/**
 * @brief Take a free track from a pool.
 * @param pool Pool to take from; may be null.
 * @return The track with its state reset, or null when there is no pool or every slot is used.
 */
LibPooledVectorTrack* vector_track_pool_allocate(LibTrackPool<LibPooledVectorTrack>* pool)
{
    if (pool == 0)
    {
        return 0;
    }

    return pool->allocate();
}
#pragma pop

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
#pragma inline_bottom_up on
/**
 * @brief Take a free track from a pool.
 * @param pool Pool to take from; may be null.
 * @return The track with its state reset, or null when there is no pool or every slot is used.
 */
LibPooledFloatTrack* float_track_pool_allocate(LibTrackPool<LibPooledFloatTrack>* pool)
{
    if (pool == 0)
    {
        return 0;
    }

    return pool->allocate();
}
#pragma pop
