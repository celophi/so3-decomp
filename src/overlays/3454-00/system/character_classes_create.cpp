#include "overlays/3454-00/system/character_classes_create.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_enemy_actor.h"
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
#include "overlays/3454-00/skills/adray.h"
#include "overlays/3454-00/skills/albel.h"
#include "overlays/3454-00/skills/cliff.h"
#include "overlays/3454-00/skills/fayt.h"
#include "overlays/3454-00/skills/maria.h"
#include "overlays/3454-00/skills/mirage.h"
#include "overlays/3454-00/skills/nel.h"
#include "overlays/3454-00/skills/peppita.h"
#include "overlays/3454-00/skills/roger.h"

class BattleChimeraActor;
class BattleCrystalStatueActor;
class BattleDragoonActor;
class BattleEarthDragonActor;
class BattleEnemyActor;
class BattleExecutioner03Actor;
class BattleFireCorpseActor;
class BattleIronGolemActor;
class BattleKillerWaspActor;
class BattleLesserDemonActor;
class BattleStagBeetleActor;
class BattleTutorialEnemyActor;

struct StateEntryF5E10
{
    u8 unk00[4];
    u8 unk04;
    u8 unk05[7];
};

struct StateF5E10
{
    u8 unk0000[0x3000];
    StateEntryF5E10 entries[4];
};

struct StateF5E60
{
    u8 unk0000[0x2F90];
    s32 unk2F90;
    s32 unk2F94;
    u8 unk2F98[0xC];
    s32 unk2FA4;
    u8 unk2FA8[0xC];
    s32 unk2FB4;
    u8 unk2FB8[0xC];
    s32 unk2FC4;
    s32 unk2FC8;
    u8 unk2FCC[8];
    s32 unk2FD4;
};

struct Battle2B54D0Object;
struct Battle2BAB50Object;
struct Battle2C5B80Object;
struct Battle2CF9D0Object;
struct Battle2D8380Object;
struct Battle2DEEA0Object;
struct Battle2E5560Object;
struct Battle2E9C20Object;
struct Battle2EE190Object;
struct Battle2F2C80Object;
struct Battle2F6D40Object;
struct Battle2F9540Object;
struct Battle2FB890Object;
struct Battle2FD100Object;
struct Battle2FF2C0Object;
struct Battle302D10Object;
struct Battle3059A0Object;
struct Battle3080F0Object;
struct Battle309340Object;
struct Battle30BD90Object;
struct Battle36F790Object;

void* construct_sophia_actor(Battle2E9C20Object* self);

void* func_002F6D40(Battle2F6D40Object* self);

void* func_002F9540(Battle2F9540Object* self);

void* func_002FB890(Battle2FB890Object* self);

void* func_002FD100(Battle2FD100Object* self);

void* func_002FF2C0(Battle2FF2C0Object* self);

void* func_00302D10(Battle302D10Object* self);

void* func_003059A0(Battle3059A0Object* self);

void* func_003080F0(Battle3080F0Object* self);

void* func_00309340(Battle309340Object* self);

void* func_0030BD90(Battle30BD90Object* self);

void* func_0036F790(Battle36F790Object* self);

/**
 * @brief Allocate an enemy and run its constructor.
 * @param size Size of its class.
 * @param construct Constructor.
 * @return The enemy, or null.
 */
template <class T> static inline BattleEnemyActor* create_actor(u32 size, void* (*construct)(T*))
{
    void* actor = operator new(size, 0);

    if (actor != 0)
    {
        actor = construct((T*)actor);
    }

    return (BattleEnemyActor*)actor;
}

/**
 * @brief Create the actor class that belongs to an enemy id. Ids without a class of their own get the plain enemy
 *        actor.
 * @param self Battle setup; unused.
 * @param enemy_id Enemy id.
 * @return The enemy, or null.
 */
BattleEnemyActor* create_enemy_by_id(void* self, u32 enemy_id)
{
    switch (enemy_id)
    {
    case 0x268:
    case 0x267:
    case 0x249:
    case 0x217:
    case 0x216:
    case 0x215:
    case 0x214:
        return create_actor(0x3000, func_0036F790);

    case 0x69:
    case 0x68:
    case 0x67:
    case 0x66:
    case 0x1:
        return new (0) BattleEarthDragonActor;

    case 0x71:
    case 0x70:
    case 0x6F:
    case 0x6E:
    case 0x3:
        return new (0) BattleBrassDragonActor;

    case 0x243:
    case 0x1A9:
    case 0x1A8:
    case 0x1A7:
    case 0x1A6:
    case 0x47:
        return new (0) BattleMachine03Actor;

    case 0x237:
    case 0x235:
    case 0x22F:
    case 0x22E:
    case 0x22D:
    case 0x20D:
    case 0x1FF:
    case 0x1FA:
        return new (0) BattleNortonActor;

    case 0x236:
    case 0x1FB:
        return new (0) BattleShellbyActor;

    case 0x14D:
    case 0x14C:
    case 0x14B:
    case 0x14A:
    case 0x32:
        return new (0) BattleRivingArmorActor;

    case 0x115:
    case 0x114:
    case 0x113:
    case 0x112:
    case 0x25:
        return new (0) BattleAxeBeakActor;

    case 0x99:
    case 0x98:
    case 0x97:
    case 0x96:
    case 0xD:
        return new (0) BattleGiantMantisActor;

    case 0xCD:
    case 0xCC:
    case 0xCB:
    case 0xCA:
    case 0x15:
        return new (0) BattleDemonImpActor;

    case 0x9D:
    case 0x9C:
    case 0x9B:
    case 0x9A:
    case 0xE:
        return new (0) BattleLizardManActor;

    case 0xF9:
    case 0xF8:
    case 0xF7:
    case 0xF6:
    case 0x1F:
        return new (0) BattleScorpionActor;

    case 0x229:
    case 0x228:
    case 0x227:
    case 0x20F:
    case 0x20E:
        return new (0) BattleSgActor;

    case 0x159:
    case 0x158:
    case 0x157:
    case 0x156:
    case 0x33:
        return new (0) BattleIronGolemActor;

    case 0xD5:
    case 0xD4:
    case 0xD3:
    case 0xD2:
    case 0x17:
        return new (0) BattleDemonicHoundActor;

    case 0x199:
    case 0x198:
    case 0x197:
    case 0x196:
    case 0x43:
        return new (0) BattleYuantiActor;

    case 0x241:
    case 0x213:
    case 0x212:
    case 0x211:
    case 0x119:
    case 0x118:
    case 0x117:
    case 0x116:
    case 0x26:
        return new (0) BattleThievingScumbagActor;

    case 0x23D:
        return new (0) BattleTutorialEnemyActor;

    case 0x89:
    case 0x88:
    case 0x87:
    case 0x86:
    case 0x9:
        return new (0) BattleTarantulaActor;

    case 0x275:
    case 0x259:
    case 0x105:
    case 0x104:
    case 0x103:
    case 0x102:
    case 0x101:
    case 0x100:
    case 0xFF:
    case 0xFE:
    case 0x62:
    case 0x21:
        return new (0) BattleSlimeActor;

    case 0xF5:
    case 0xF4:
    case 0xF3:
    case 0xF2:
    case 0xF1:
    case 0xF0:
    case 0xEF:
    case 0xEE:
    case 0x61:
    case 0x1E:
        return new (0) BattlePorcupineActor;

    case 0x251:
    case 0x185:
    case 0x184:
    case 0x183:
    case 0x182:
    case 0xBD:
    case 0xBC:
    case 0xBB:
    case 0xBA:
    case 0x3E:
    case 0x11:
        return new (0) BattlePolyhedronActor;

    case 0x161:
    case 0x160:
    case 0x15F:
    case 0x15E:
    case 0x35:
        return new (0) BattleFireCorpseActor;

    case 0x12D:
    case 0x12C:
    case 0x12B:
    case 0x12A:
    case 0x2B:
        return new (0) BattleNecromancerActor;

    case 0x263:
    case 0x25E:
    case 0x1B9:
    case 0x1B8:
    case 0x1B7:
    case 0x1B6:
    case 0x4B:
        return new (0) BattleMachine07Actor;

    case 0x273:
    case 0x257:
    case 0x145:
    case 0x144:
    case 0x143:
    case 0x142:
    case 0x30:
        return new (0) BattleTrapPlantActor;

    case 0x109:
    case 0x108:
    case 0x107:
    case 0x106:
    case 0x22:
        return new (0) BattleChameleonActor;

    case 0xE5:
    case 0xE4:
    case 0xE3:
    case 0xE2:
    case 0x1B:
        return new (0) BattleBatActor;

    case 0x189:
    case 0x188:
    case 0x187:
    case 0x186:
    case 0x3F:
        return new (0) BattleSkeletonWarriorActor;

    case 0x151:
    case 0x150:
    case 0x14F:
    case 0x14E:
    case 0x64:
        return new (0) BattleFloatingArmorActor;

    case 0x191:
    case 0x190:
    case 0x18F:
    case 0x18E:
    case 0x41:
        return new (0) BattleGhostlyHagActor;

    case 0x95:
    case 0x94:
    case 0x93:
    case 0x92:
    case 0xC:
        return new (0) BattleKillerWaspActor;

    case 0xB9:
    case 0xB8:
    case 0xB7:
    case 0xB6:
    case 0x10:
        return new (0) BattleToadBeastActor;

    case 0x238:
    case 0x200:
        return new (0) BattleAzazelActor;

    case 0x149:
    case 0x148:
    case 0x147:
    case 0x146:
    case 0x31:
        return new (0) BattlePuppetGolemActor;

    case 0x26E:
    case 0x252:
    case 0x171:
    case 0x170:
    case 0x16F:
    case 0x16E:
    case 0x39:
        return new (0) BattleNovasBlazeActor;

    case 0x8D:
    case 0x8C:
    case 0x8B:
    case 0x8A:
    case 0xA:
        return new (0) BattleHugeSpiderActor;

    case 0x1CD:
    case 0x1CC:
    case 0x1CB:
    case 0x1CA:
    case 0x50:
        return new (0) BattleExecutioner02Actor;

    case 0x242:
    case 0x135:
    case 0x134:
    case 0x133:
    case 0x132:
    case 0x2D:
        return new (0) BattleLoveWitchActor;

    case 0x15D:
    case 0x15C:
    case 0x15B:
    case 0x15A:
    case 0x34:
        return new (0) BattleDragonZombieActor;

    case 0x1AD:
    case 0x1AC:
    case 0x1AB:
    case 0x1AA:
    case 0x48:
        return new (0) BattleIncapacitatorActor;

    case 0x271:
    case 0x255:
    case 0x232:
    case 0x111:
    case 0x110:
    case 0x10F:
    case 0x10E:
    case 0x24:
        return new (0) BattleGiantBatActor;

    case 0x264:
    case 0x25F:
    case 0xDD:
    case 0xDC:
    case 0xDB:
    case 0xDA:
    case 0x19:
        return new (0) BattleChimeraActor;

    case 0xB5:
    case 0xB4:
    case 0xB3:
    case 0xB2:
    case 0xB1:
    case 0xB0:
    case 0xAF:
    case 0xAE:
    case 0xAD:
    case 0xAC:
    case 0xAB:
    case 0xAA:
    case 0xA9:
    case 0xA8:
    case 0xA7:
    case 0xA6:
    case 0xA5:
    case 0xA4:
    case 0xA3:
    case 0xA2:
    case 0xA1:
    case 0xA0:
    case 0x9F:
    case 0x9E:
    case 0x60:
    case 0x5F:
    case 0x5E:
    case 0x5D:
    case 0x5C:
    case 0xF:
        return new (0) BattleBogleActor;

    case 0x139:
    case 0x138:
    case 0x137:
    case 0x136:
    case 0x2E:
        return new (0) BattleGrapeVineActor;

    case 0x1ED:
    case 0x1EC:
    case 0x1EB:
    case 0x1EA:
    case 0x58:
        return new (0) BattleSootieActor;

    case 0x261:
    case 0x25C:
    case 0x17D:
    case 0x17C:
    case 0x17B:
    case 0x17A:
    case 0x3C:
        return new (0) BattleCrystalStatueActor;

    case 0x85:
    case 0x84:
    case 0x83:
    case 0x82:
    case 0x8:
        return new (0) BattleStagBeetleActor;

    case 0x11D:
    case 0x11C:
    case 0x11B:
    case 0x11A:
    case 0x27:
        return new (0) BattleBerserkerActor;

    case 0x165:
    case 0x164:
    case 0x163:
    case 0x162:
    case 0x36:
        return new (0) BattleEarthPlutoActor;

    case 0x274:
    case 0x258:
    case 0x169:
    case 0x168:
    case 0x167:
    case 0x166:
    case 0x37:
        return new (0) BattleAquaRegiaActor;

    case 0x1E5:
    case 0x1E4:
    case 0x1E3:
    case 0x1E2:
    case 0x56:
        return new (0) BattleBigFootActor;

    case 0x195:
    case 0x194:
    case 0x193:
    case 0x192:
    case 0x42:
        return new (0) BattleUnholyTerrorActor;

    case 0x239:
    case 0x201:
        return new (0) BattleBelzeberActor;

    case 0x75:
    case 0x74:
    case 0x73:
    case 0x72:
    case 0x4:
        return new (0) BattleWaterReaperActor;

    case 0x79:
    case 0x78:
    case 0x77:
    case 0x76:
    case 0x5:
        return new (0) BattleCurrentFishActor;

    case 0x7D:
    case 0x7C:
    case 0x7B:
    case 0x7A:
    case 0x6:
        return new (0) BattleDoradoActor;

    case 0x23A:
    case 0x202:
        return new (0) BattleBelialActor;

    case 0x1D9:
    case 0x1D8:
    case 0x1D7:
    case 0x1D6:
    case 0x53:
        return new (0) BattleCockatriceActor;

    case 0x1A5:
    case 0x1A4:
    case 0x1A3:
    case 0x1A2:
    case 0x46:
        return new (0) BattleAttackBotActor;

    case 0x1B5:
    case 0x1B4:
    case 0x1B3:
    case 0x1B2:
    case 0x4A:
        return new (0) BattleMachine06Actor;

    case 0x1A1:
    case 0x1A0:
    case 0x19F:
    case 0x19E:
    case 0x45:
        return new (0) BattleMechaflyActor;

    case 0x125:
    case 0x124:
    case 0x123:
    case 0x122:
    case 0x29:
        return new (0) BattleNoviceFighterActor;

    case 0x23C:
    case 0x209:
        return new (0) BattleSoldier04Actor;

    case 0xC5:
    case 0xC4:
    case 0xC3:
    case 0xC2:
    case 0x13:
        return new (0) BattleLesserDemonActor;

    case 0x1B1:
    case 0x1B0:
    case 0x1AF:
    case 0x1AE:
    case 0x49:
        return new (0) BattleMachine05Actor;

    case 0x234:
    case 0x233:
    case 0x20B:
        return new (0) BattleSoldier06Actor;

    case 0x23E:
    case 0x22C:
    case 0x22B:
    case 0x22A:
    case 0x226:
    case 0x225:
    case 0x224:
    case 0x223:
    case 0x222:
    case 0x221:
    case 0x220:
    case 0x21F:
    case 0x210:
    case 0x20A:
    case 0x208:
    case 0x206:
        return new (0) BattleCommonSoldierActor;

    case 0x26F:
    case 0x253:
    case 0x230:
    case 0x175:
    case 0x174:
    case 0x173:
    case 0x172:
    case 0x3A:
        return new (0) BattleWillOWispActor;

    case 0x272:
    case 0x256:
    case 0x141:
    case 0x140:
    case 0x13F:
    case 0x13E:
    case 0x13D:
    case 0x13C:
    case 0x13B:
    case 0x13A:
    case 0x63:
    case 0x2F:
        return new (0) BattleShriekerActor;

    case 0xE9:
    case 0xE8:
    case 0xE7:
    case 0xE6:
    case 0x1C:
        return new (0) BattleDireWolfActor;

    case 0xE1:
    case 0xE0:
    case 0xDF:
    case 0xDE:
    case 0x1A:
        return new (0) BattlePyroHydraActor;

    case 0xFD:
    case 0xFC:
    case 0xFB:
    case 0xFA:
    case 0x20:
        return new (0) BattleGiantViperActor;

    case 0x277:
    case 0x25B:
    case 0x18D:
    case 0x18C:
    case 0x18B:
    case 0x18A:
    case 0x40:
        return new (0) BattleRamGuardianActor;

    case 0x155:
    case 0x154:
    case 0x153:
    case 0x152:
    case 0x65:
        return new (0) BattleFlyingKnightActor;

    case 0x91:
    case 0x90:
    case 0x8F:
    case 0x8E:
    case 0xB:
        return new (0) BattleMothGiantActor;

    case 0xC9:
    case 0xC8:
    case 0xC7:
    case 0xC6:
    case 0x14:
        return new (0) BattleSuccubusActor;

    case 0xD1:
    case 0xD0:
    case 0xCF:
    case 0xCE:
    case 0x16:
        return new (0) BattleGreaterDemonActor;

    case 0x262:
    case 0x25D:
    case 0xD9:
    case 0xD8:
    case 0xD7:
    case 0xD6:
    case 0x18:
        return new (0) BattleArcDemonActor;

    case 0x270:
    case 0x254:
    case 0x10D:
    case 0x10C:
    case 0x10B:
    case 0x10A:
    case 0x23:
        return new (0) BattleHarpyActor;

    case 0x23B:
    case 0x203:
        return new (0) BattleBlairActor;

    case 0x1C9:
    case 0x1C8:
    case 0x1C7:
    case 0x1C6:
    case 0x4F:
        return new (0) BattleProclaimerActor;

    case 0x16D:
    case 0x16C:
    case 0x16B:
    case 0x16A:
    case 0x38:
        return new (0) BattleRobinwindActor;

    case 0x276:
    case 0x25A:
    case 0x179:
    case 0x178:
    case 0x177:
    case 0x176:
    case 0x3B:
        return new (0) BattleShadowSavantActor;

    case 0x1F1:
    case 0x1F0:
    case 0x1EF:
    case 0x1EE:
    case 0x59:
        return new (0) BattlePhantomStrikerActor;

    case 0x204:
        return new (0) BattleFirstLutherActor;

    case 0x21E:
    case 0x1FE:
    case 0x1FD:
    case 0x1FC:
    case 0x1F9:
    case 0x1F8:
    case 0x1F7:
    case 0x1F6:
    case 0x5B:
        return new (0) BattleDragoonActor;

    case 0x81:
    case 0x80:
    case 0x7F:
    case 0x7E:
    case 0x7:
        return new (0) BattleLarvaCrabActor;

    case 0x121:
    case 0x120:
    case 0x11F:
    case 0x11E:
    case 0x28:
        return new (0) BattleNoblemanActor;

    case 0x129:
    case 0x128:
    case 0x127:
    case 0x126:
    case 0x2A:
        return new (0) BattleMasqueActor;

    case 0x278:
    case 0x1BD:
    case 0x1BC:
    case 0x1BB:
    case 0x1BA:
    case 0x4C:
        return new (0) BattleCrocellActor;

    case 0x1C1:
    case 0x1C0:
    case 0x1BF:
    case 0x1BE:
    case 0x4D:
        return new (0) BattleIseriaQueenActor;

    case 0x1C5:
    case 0x1C4:
    case 0x1C3:
    case 0x1C2:
    case 0x4E:
        return new (0) BattleGabrielCelestaActor;

    case 0x1D1:
    case 0x1D0:
    case 0x1CF:
    case 0x1CE:
    case 0x51:
        return new (0) BattleExecutioner03Actor;

    case 0x1D5:
    case 0x1D4:
    case 0x1D3:
    case 0x1D2:
    case 0x52:
        return new (0) BattleBioChimeraActor;

    case 0x1E1:
    case 0x1E0:
    case 0x1DF:
    case 0x1DE:
    case 0x55:
        return new (0) BattleLesserEyeActor;

    case 0x231:
    case 0x1E9:
    case 0x1E8:
    case 0x1E7:
    case 0x1E6:
    case 0x57:
        return new (0) BattleMudmanActor;

    case 0x260:
    case 0x205:
        return new (0) BattleLuciferAfterActor;

    case 0x1F5:
    case 0x1F4:
    case 0x1F3:
    case 0x1F2:
    case 0x5A:
        return new (0) BattleStormBrigadeActor;

    case 0x23F:
        return new (0) BattleLennethActor;

    case 0x240:
        return new (0) BattleFreyActor;

    case 0x26D:
    case 0x244:
        return create_actor(0x3000, func_0030BD90);

    case 0x245:
        return create_actor(0x2FE0, func_00309340);

    case 0x246:
        return create_actor(0x2FF0, func_003080F0);

    case 0x247:
        return create_actor(0x2FF0, func_003059A0);

    case 0x266:
    case 0x265:
    case 0x248:
        return create_actor(0x3030, func_00302D10);

    case 0x26A:
    case 0x269:
    case 0x24A:
        return create_actor(0x3020, func_002FF2C0);

    case 0x26C:
    case 0x26B:
    case 0x24B:
        return create_actor(0x2FE0, func_002FD100);

    case 0x24C:
        return create_actor(0x3020, func_002FB890);

    case 0x24D:
        return create_actor(0x2FF0, func_002F9540);

    case 0x24E:
        return create_actor(0x2FD0, func_002F6D40);

    default:
        return new (0) BattleEnemyActor;
    }
}

/**
 * @brief Set the object of a reference and leave its slot, serial number and pool alone.
 * @param reference Reference to a registered battle object.
 * @param object New object.
 * @return The reference.
 */
RecordF5C* func_001F5CD0(RecordF5C* reference, void* object)
{
    reference->unk0C = object;
    return reference;
}

/**
 * @brief Make a reference to a registered battle object empty: no slot, no serial number, no pool and no object.
 * @param reference Reference.
 * @return The reference.
 */
RecordF5C* func_001F5CE0(RecordF5C* reference)
{
    reference->unk00 = -1;
    reference->unk04 = -1;
    reference->unk08 = -1;
    reference->unk0C = 0;
    return reference;
}

/**
 * @brief Set the object of a reference and leave its slot, serial number and pool alone.
 * @param reference Reference to a registered battle object.
 * @param object New object.
 * @return The reference.
 */
RecordF5C* func_001F5D00(RecordF5C* reference, void* object)
{
    reference->unk0C = object;
    return reference;
}

/**
 * @brief Make a reference to a registered battle object empty: no slot, no serial number, no pool and no object.
 * @param reference Reference.
 * @return The reference.
 */
RecordF5C* func_001F5D10(RecordF5C* reference)
{
    reference->unk00 = -1;
    reference->unk04 = -1;
    reference->unk08 = -1;
    reference->unk0C = 0;
    return reference;
}

/**
 * @brief Return the object as it is; an empty constructor.
 * @param record Object.
 * @return The object.
 */
RecordF5C* func_001F5D30(RecordF5C* record)
{
    return record;
}

/**
 * @brief Set the object of a reference and leave its slot, serial number and pool alone.
 * @param reference Reference to a registered battle object.
 * @param object New object.
 * @return The reference.
 */
RecordF5C* func_001F5D40(RecordF5C* reference, void* object)
{
    reference->unk0C = object;
    return reference;
}

/**
 * @brief Make a reference to a registered battle object empty: no slot, no serial number, no pool and no object.
 * @param reference Reference.
 * @return The reference.
 */
RecordF5C* func_001F5D50(RecordF5C* reference)
{
    reference->unk00 = -1;
    reference->unk04 = -1;
    reference->unk08 = -1;
    reference->unk0C = 0;
    return reference;
}

/**
 * @brief Set the object of a reference and leave its slot, serial number and pool alone.
 * @param reference Reference to a registered battle object.
 * @param object New object.
 * @return The reference.
 */
RecordF5C* func_001F5D70(RecordF5C* reference, void* object)
{
    reference->unk0C = object;
    return reference;
}

/**
 * @brief Make a reference to a registered battle object empty: no slot, no serial number, no pool and no object.
 * @param reference Reference.
 * @return The reference.
 */
RecordF5C* func_001F5D80(RecordF5C* reference)
{
    reference->unk00 = -1;
    reference->unk04 = -1;
    reference->unk08 = -1;
    reference->unk0C = 0;
    return reference;
}

/**
 * @brief Set the object of a reference and leave its slot, serial number and pool alone.
 * @param reference Reference to a registered battle object.
 * @param object New object.
 * @return The reference.
 */
RecordF5C* func_001F5DA0(RecordF5C* reference, void* object)
{
    reference->unk0C = object;
    return reference;
}

/**
 * @brief Make a reference to a registered battle object empty: no slot, no serial number, no pool and no object.
 * @param reference Reference.
 * @return The reference.
 */
RecordF5C* func_001F5DB0(RecordF5C* reference)
{
    reference->unk00 = -1;
    reference->unk04 = -1;
    reference->unk08 = -1;
    reference->unk0C = 0;
    return reference;
}

/**
 * @brief Return the object as it is; an empty constructor.
 * @param record Object.
 * @return The object.
 */
RecordF5C* func_001F5DD0(RecordF5C* record)
{
    return record;
}

/**
 * @brief Set the object of a reference and leave its slot, serial number and pool alone.
 * @param reference Reference to a registered battle object.
 * @param object New object.
 * @return The reference.
 */
RecordF5C* func_001F5DE0(RecordF5C* reference, void* object)
{
    reference->unk0C = object;
    return reference;
}

/**
 * @brief Make a reference to a registered battle object empty: no slot, no serial number, no pool and no object.
 * @param reference Reference.
 * @return The reference.
 */
RecordF5C* func_001F5DF0(RecordF5C* reference)
{
    reference->unk00 = -1;
    reference->unk04 = -1;
    reference->unk08 = -1;
    reference->unk0C = 0;
    return reference;
}

/**
 * @brief Clear one flag byte in each of four entries of an actor's own data.
 * @param state Actor.
 */
void func_001F5E10(StateF5E10* state)
{
    state->entries[0].unk04 = 0;
    state->entries[1].unk04 = 0;
    state->entries[2].unk04 = 0;
    state->entries[3].unk04 = 0;
}

/**
 * @brief Set the object of a reference and leave its slot, serial number and pool alone.
 * @param reference Reference to a registered battle object.
 * @param object New object.
 * @return The reference.
 */
RecordF5C* func_001F5E30(RecordF5C* reference, void* object)
{
    reference->unk0C = object;
    return reference;
}

/**
 * @brief Make a reference to a registered battle object empty: no slot, no serial number, no pool and no object.
 * @param reference Reference.
 * @return The reference.
 */
RecordF5C* func_001F5E40(RecordF5C* reference)
{
    reference->unk00 = -1;
    reference->unk04 = -1;
    reference->unk08 = -1;
    reference->unk0C = 0;
    return reference;
}

/**
 * @brief Clear the words an actor adds to the enemy actor, and set the last one to -1.
 * @param state Actor.
 */
void func_001F5E60(StateF5E60* state)
{
    state->unk2F90 = 0;
    state->unk2F94 = 0;
    state->unk2FA4 = 0;
    state->unk2FB4 = 0;
    state->unk2FC4 = 0;
    state->unk2FC8 = 0;
    state->unk2FD4 = -1;
}

/**
 * @brief Set the object of a reference and leave its slot, serial number and pool alone.
 * @param reference Reference to a registered battle object.
 * @param object New object.
 * @return The reference.
 */
RecordF5C* func_001F5E90(RecordF5C* reference, void* object)
{
    reference->unk0C = object;
    return reference;
}

/**
 * @brief Set the object of a reference and leave its slot, serial number and pool alone.
 * @param reference Reference to a registered battle object.
 * @param object New object.
 * @return The reference.
 */
RecordF5C* func_001F5EA0(RecordF5C* reference, void* object)
{
    reference->unk0C = object;
    return reference;
}

/**
 * @brief Make a reference to a registered battle object empty: no slot, no serial number, no pool and no object.
 * @param reference Reference.
 * @return The reference.
 */
RecordF5C* func_001F5EB0(RecordF5C* reference)
{
    reference->unk00 = -1;
    reference->unk04 = -1;
    reference->unk08 = -1;
    reference->unk0C = 0;
    return reference;
}

/**
 * @brief Make a reference to a registered battle object empty: no slot, no serial number, no pool and no object.
 * @param reference Reference.
 * @return The reference.
 */
RecordF5C* func_001F5ED0(RecordF5C* reference)
{
    reference->unk00 = -1;
    reference->unk04 = -1;
    reference->unk08 = -1;
    reference->unk0C = 0;
    return reference;
}

/**
 * @brief Create the actor class of a party character.
 * @param self Battle setup; unused.
 * @param character_id Character id, 1 to 10.
 * @return The actor, or null.
 */
void* create_party_actor(void* self, s32 character_id)
{
    void* actor = 0;

    switch (character_id)
    {
    case 1:
    {
        void* memory = operator new(0x2F50, 0);

        if (memory != 0)
        {
            memory = func_002B54D0((Battle2B54D0Object*)memory);
        }

        actor = memory;
        break;
    }
    case 2:
    {
        void* memory = operator new(0x2F10, 0);

        if (memory != 0)
        {
            memory = construct_sophia_actor((Battle2E9C20Object*)memory);
        }

        actor = memory;
        break;
    }
    case 3:
    {
        void* memory = operator new(0x2F90, 0);

        if (memory != 0)
        {
            memory = func_002D8380((Battle2D8380Object*)memory);
        }

        actor = memory;
        break;
    }
    case 4:
    {
        void* memory = operator new(0x2F10, 0);

        if (memory != 0)
        {
            memory = construct_cliff_actor((Battle2DEEA0Object*)memory);
        }

        actor = memory;
        break;
    }
    case 5:
    {
        void* memory = operator new(0x2F60, 0);

        if (memory != 0)
        {
            memory = func_002CF9D0((Battle2CF9D0Object*)memory);
        }

        actor = memory;
        break;
    }
    case 6:
    {
        void* memory = operator new(0x2F40, 0);

        if (memory != 0)
        {
            memory = construct_albel_actor((Battle2E5560Object*)memory);
        }

        actor = memory;
        break;
    }
    case 7:
    {
        void* memory = operator new(0x2FF0, 0);

        if (memory != 0)
        {
            memory = func_002C5B80((Battle2C5B80Object*)memory);
        }

        actor = memory;
        break;
    }
    case 8:
    {
        void* memory = operator new(0x2F30, 0);

        if (memory != 0)
        {
            memory = func_002BAB50((Battle2BAB50Object*)memory);
        }

        actor = memory;
        break;
    }
    case 9:
    {
        void* memory = operator new(0x2F70, 0);

        if (memory != 0)
        {
            memory = construct_adray_actor((Battle2F2C80Object*)memory);
        }

        actor = memory;
        break;
    }
    case 10:
    {
        void* memory = operator new(0x2F10, 0);

        if (memory != 0)
        {
            memory = construct_mirage_actor((Battle2EE190Object*)memory);
        }

        actor = memory;
        break;
    }
    }

    return actor;
}
