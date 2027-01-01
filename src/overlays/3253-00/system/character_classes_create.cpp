#include "overlays/3253-00/system/character_classes_create.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3253-00/enemies/aqua_regia.h"
#include "overlays/3253-00/enemies/arc_demon.h"
#include "overlays/3253-00/enemies/attack_bot.h"
#include "overlays/3253-00/enemies/axe_beak.h"
#include "overlays/3253-00/enemies/azazel.h"
#include "overlays/3253-00/enemies/bat.h"
#include "overlays/3253-00/enemies/belial.h"
#include "overlays/3253-00/enemies/belzeber.h"
#include "overlays/3253-00/enemies/berserker.h"
#include "overlays/3253-00/enemies/big_foot.h"
#include "overlays/3253-00/enemies/bio_chimera.h"
#include "overlays/3253-00/enemies/blair.h"
#include "overlays/3253-00/enemies/bogle.h"
#include "overlays/3253-00/enemies/brass_dragon.h"
#include "overlays/3253-00/enemies/chameleon.h"
#include "overlays/3253-00/enemies/chimera.h"
#include "overlays/3253-00/enemies/cockatrice.h"
#include "overlays/3253-00/enemies/common_soldier.h"
#include "overlays/3253-00/enemies/crocell.h"
#include "overlays/3253-00/enemies/crystal_statue.h"
#include "overlays/3253-00/enemies/current_fish.h"
#include "overlays/3253-00/enemies/demon_imp.h"
#include "overlays/3253-00/enemies/demonic_hound.h"
#include "overlays/3253-00/enemies/dire_wolf.h"
#include "overlays/3253-00/enemies/dorado.h"
#include "overlays/3253-00/enemies/dragon_zombie.h"
#include "overlays/3253-00/enemies/dragoon.h"
#include "overlays/3253-00/enemies/earth_dragon.h"
#include "overlays/3253-00/enemies/earth_pluto.h"
#include "overlays/3253-00/enemies/enemy_albel.h"
#include "overlays/3253-00/enemies/executioner02.h"
#include "overlays/3253-00/enemies/executioner03.h"
#include "overlays/3253-00/enemies/fire_corpse.h"
#include "overlays/3253-00/enemies/first_luther.h"
#include "overlays/3253-00/enemies/floating_armor.h"
#include "overlays/3253-00/enemies/flying_knight.h"
#include "overlays/3253-00/enemies/frey.h"
#include "overlays/3253-00/enemies/gabriel_celesta.h"
#include "overlays/3253-00/enemies/ghostly_hag.h"
#include "overlays/3253-00/enemies/giant_bat.h"
#include "overlays/3253-00/enemies/giant_mantis.h"
#include "overlays/3253-00/enemies/giant_viper.h"
#include "overlays/3253-00/enemies/grape_vine.h"
#include "overlays/3253-00/enemies/greater_demon.h"
#include "overlays/3253-00/enemies/harpy.h"
#include "overlays/3253-00/enemies/huge_spider.h"
#include "overlays/3253-00/enemies/incapacitator.h"
#include "overlays/3253-00/enemies/iron_golem.h"
#include "overlays/3253-00/enemies/iseria_queen.h"
#include "overlays/3253-00/enemies/killer_wasp.h"
#include "overlays/3253-00/enemies/larva_crab.h"
#include "overlays/3253-00/enemies/lenneth.h"
#include "overlays/3253-00/enemies/lesser_demon.h"
#include "overlays/3253-00/enemies/lesser_eye.h"
#include "overlays/3253-00/enemies/lizard_man.h"
#include "overlays/3253-00/enemies/love_witch.h"
#include "overlays/3253-00/enemies/lucifer_after.h"
#include "overlays/3253-00/enemies/machine03.h"
#include "overlays/3253-00/enemies/machine05.h"
#include "overlays/3253-00/enemies/machine06.h"
#include "overlays/3253-00/enemies/machine07.h"
#include "overlays/3253-00/enemies/masque.h"
#include "overlays/3253-00/enemies/mechafly.h"
#include "overlays/3253-00/enemies/moth_giant.h"
#include "overlays/3253-00/enemies/mudman.h"
#include "overlays/3253-00/enemies/necromancer.h"
#include "overlays/3253-00/enemies/nobleman.h"
#include "overlays/3253-00/enemies/norton.h"
#include "overlays/3253-00/enemies/novas_blaze.h"
#include "overlays/3253-00/enemies/novice_fighter.h"
#include "overlays/3253-00/enemies/phantom_striker.h"
#include "overlays/3253-00/enemies/polyhedron.h"
#include "overlays/3253-00/enemies/porcupine.h"
#include "overlays/3253-00/enemies/proclaimer.h"
#include "overlays/3253-00/enemies/puppet_golem.h"
#include "overlays/3253-00/enemies/pyro_hydra.h"
#include "overlays/3253-00/enemies/ram_guardian.h"
#include "overlays/3253-00/enemies/riving_armor.h"
#include "overlays/3253-00/enemies/robinwind.h"
#include "overlays/3253-00/enemies/scorpion.h"
#include "overlays/3253-00/enemies/sg.h"
#include "overlays/3253-00/enemies/shadow_savant.h"
#include "overlays/3253-00/enemies/shellby.h"
#include "overlays/3253-00/enemies/shrieker.h"
#include "overlays/3253-00/enemies/skeleton_warrior.h"
#include "overlays/3253-00/enemies/slime.h"
#include "overlays/3253-00/enemies/soldier04.h"
#include "overlays/3253-00/enemies/soldier06.h"
#include "overlays/3253-00/enemies/sootie.h"
#include "overlays/3253-00/enemies/stag_beetle.h"
#include "overlays/3253-00/enemies/storm_brigade.h"
#include "overlays/3253-00/enemies/succubus.h"
#include "overlays/3253-00/enemies/tarantula.h"
#include "overlays/3253-00/enemies/thieving_scumbag.h"
#include "overlays/3253-00/enemies/toad_beast.h"
#include "overlays/3253-00/enemies/trap_plant.h"
#include "overlays/3253-00/enemies/tutorial_enemy.h"
#include "overlays/3253-00/enemies/unholy_terror.h"
#include "overlays/3253-00/enemies/water_reaper.h"
#include "overlays/3253-00/enemies/will_o_wisp.h"
#include "overlays/3253-00/enemies/yuanti.h"
#include "overlays/3253-00/skills/adray.h"
#include "overlays/3253-00/skills/albel.h"
#include "overlays/3253-00/skills/cliff.h"
#include "overlays/3253-00/skills/fayt.h"
#include "overlays/3253-00/skills/maria.h"
#include "overlays/3253-00/skills/mirage.h"
#include "overlays/3253-00/skills/nel.h"
#include "overlays/3253-00/skills/peppita.h"
#include "overlays/3253-00/skills/roger.h"
#include "overlays/3253-00/skills/sophia.h"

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

struct StateF5E60
{
    u8 unk0000[0x2FA0];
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

/**
 * @brief Create the actor class that belongs to an enemy id. Ids without a class of their own get the plain enemy
 *        actor.
 * @param self Battle setup; unused.
 * @param enemy_id Enemy id.
 * @return The enemy, or null.
 */
BattleEnemyActor* create_enemy_by_id(void* self, u32 enemy_id)
{
    BattleEnemyActor* actor;

    switch (enemy_id)
    {
    case 0x214:
    case 0x215:
    case 0x216:
    case 0x217:
        actor = new (230, g_chr_classes_create_cpp_name) BattleEnemyAlbelActor;
        break;

    case 0x1:
    case 0x66:
    case 0x67:
    case 0x68:
    case 0x69:
        actor = new (238, g_chr_classes_create_cpp_name) BattleEarthDragonActor;
        break;

    case 0x3:
    case 0x6E:
    case 0x6F:
    case 0x70:
    case 0x71:
        actor = new (246, g_chr_classes_create_cpp_name) BattleBrassDragonActor;
        break;

    case 0x47:
    case 0x1A6:
    case 0x1A7:
    case 0x1A8:
    case 0x1A9:
    case 0x243:
        actor = new (255, g_chr_classes_create_cpp_name) BattleMachine03Actor;
        break;

    case 0x1FA:
    case 0x1FF:
    case 0x20D:
    case 0x22D:
    case 0x22E:
    case 0x22F:
    case 0x235:
    case 0x237:
        actor = new (266, g_chr_classes_create_cpp_name) BattleNortonActor;
        break;

    case 0x1FB:
    case 0x236:
        actor = new (271, g_chr_classes_create_cpp_name) BattleShellbyActor;
        break;

    case 0x32:
    case 0x14A:
    case 0x14B:
    case 0x14C:
    case 0x14D:
        actor = new (279, g_chr_classes_create_cpp_name) BattleRivingArmorActor;
        break;

    case 0x25:
    case 0x112:
    case 0x113:
    case 0x114:
    case 0x115:
        actor = new (287, g_chr_classes_create_cpp_name) BattleAxeBeakActor;
        break;

    case 0xD:
    case 0x96:
    case 0x97:
    case 0x98:
    case 0x99:
        actor = new (295, g_chr_classes_create_cpp_name) BattleGiantMantisActor;
        break;

    case 0x15:
    case 0xCA:
    case 0xCB:
    case 0xCC:
    case 0xCD:
        actor = new (303, g_chr_classes_create_cpp_name) BattleDemonImpActor;
        break;

    case 0xE:
    case 0x9A:
    case 0x9B:
    case 0x9C:
    case 0x9D:
        actor = new (311, g_chr_classes_create_cpp_name) BattleLizardManActor;
        break;

    case 0x1F:
    case 0xF6:
    case 0xF7:
    case 0xF8:
    case 0xF9:
        actor = new (319, g_chr_classes_create_cpp_name) BattleScorpionActor;
        break;

    case 0x20E:
    case 0x20F:
    case 0x227:
    case 0x228:
    case 0x229:
        actor = new (327, g_chr_classes_create_cpp_name) BattleSgActor;
        break;

    case 0x33:
    case 0x156:
    case 0x157:
    case 0x158:
    case 0x159:
        actor = new (335, g_chr_classes_create_cpp_name) BattleIronGolemActor;
        break;

    case 0x17:
    case 0xD2:
    case 0xD3:
    case 0xD4:
    case 0xD5:
        actor = new (343, g_chr_classes_create_cpp_name) BattleDemonicHoundActor;
        break;

    case 0x43:
    case 0x196:
    case 0x197:
    case 0x198:
    case 0x199:
        actor = new (351, g_chr_classes_create_cpp_name) BattleYuantiActor;
        break;

    case 0x26:
    case 0x116:
    case 0x117:
    case 0x118:
    case 0x119:
    case 0x211:
    case 0x212:
    case 0x213:
    case 0x241:
        actor = new (363, g_chr_classes_create_cpp_name) BattleThievingScumbagActor;
        break;

    case 0x23D:
        actor = new (367, g_chr_classes_create_cpp_name) BattleTutorialEnemyActor;
        break;

    case 0x9:
    case 0x86:
    case 0x87:
    case 0x88:
    case 0x89:
        actor = new (375, g_chr_classes_create_cpp_name) BattleTarantulaActor;
        break;

    case 0x21:
    case 0x62:
    case 0xFE:
    case 0xFF:
    case 0x100:
    case 0x101:
    case 0x102:
    case 0x103:
    case 0x104:
    case 0x105:
        actor = new (388, g_chr_classes_create_cpp_name) BattleSlimeActor;
        break;

    case 0x1E:
    case 0x61:
    case 0xEE:
    case 0xEF:
    case 0xF0:
    case 0xF1:
    case 0xF2:
    case 0xF3:
    case 0xF4:
    case 0xF5:
        actor = new (401, g_chr_classes_create_cpp_name) BattlePorcupineActor;
        break;

    case 0x11:
    case 0x3E:
    case 0xBA:
    case 0xBB:
    case 0xBC:
    case 0xBD:
    case 0x182:
    case 0x183:
    case 0x184:
    case 0x185:
        actor = new (414, g_chr_classes_create_cpp_name) BattlePolyhedronActor;
        break;

    case 0x35:
    case 0x15E:
    case 0x15F:
    case 0x160:
    case 0x161:
        actor = new (422, g_chr_classes_create_cpp_name) BattleFireCorpseActor;
        break;

    case 0x2B:
    case 0x12A:
    case 0x12B:
    case 0x12C:
    case 0x12D:
        actor = new (430, g_chr_classes_create_cpp_name) BattleNecromancerActor;
        break;

    case 0x4B:
    case 0x1B6:
    case 0x1B7:
    case 0x1B8:
    case 0x1B9:
        actor = new (438, g_chr_classes_create_cpp_name) BattleMachine07Actor;
        break;

    case 0x30:
    case 0x142:
    case 0x143:
    case 0x144:
    case 0x145:
        actor = new (446, g_chr_classes_create_cpp_name) BattleTrapPlantActor;
        break;

    case 0x22:
    case 0x106:
    case 0x107:
    case 0x108:
    case 0x109:
        actor = new (454, g_chr_classes_create_cpp_name) BattleChameleonActor;
        break;

    case 0x1B:
    case 0xE2:
    case 0xE3:
    case 0xE4:
    case 0xE5:
        actor = new (462, g_chr_classes_create_cpp_name) BattleBatActor;
        break;

    case 0x3F:
    case 0x186:
    case 0x187:
    case 0x188:
    case 0x189:
        actor = new (470, g_chr_classes_create_cpp_name) BattleSkeletonWarriorActor;
        break;

    case 0x64:
    case 0x14E:
    case 0x14F:
    case 0x150:
    case 0x151:
        actor = new (478, g_chr_classes_create_cpp_name) BattleFloatingArmorActor;
        break;

    case 0x41:
    case 0x18E:
    case 0x18F:
    case 0x190:
    case 0x191:
        actor = new (486, g_chr_classes_create_cpp_name) BattleGhostlyHagActor;
        break;

    case 0xC:
    case 0x92:
    case 0x93:
    case 0x94:
    case 0x95:
        actor = new (494, g_chr_classes_create_cpp_name) BattleKillerWaspActor;
        break;

    case 0x10:
    case 0xB6:
    case 0xB7:
    case 0xB8:
    case 0xB9:
        actor = new (502, g_chr_classes_create_cpp_name) BattleToadBeastActor;
        break;

    case 0x200:
    case 0x238:
        actor = new (507, g_chr_classes_create_cpp_name) BattleAzazelActor;
        break;

    case 0x31:
    case 0x146:
    case 0x147:
    case 0x148:
    case 0x149:
        actor = new (515, g_chr_classes_create_cpp_name) BattlePuppetGolemActor;
        break;

    case 0x39:
    case 0x16E:
    case 0x16F:
    case 0x170:
    case 0x171:
        actor = new (523, g_chr_classes_create_cpp_name) BattleNovasBlazeActor;
        break;

    case 0xA:
    case 0x8A:
    case 0x8B:
    case 0x8C:
    case 0x8D:
        actor = new (531, g_chr_classes_create_cpp_name) BattleHugeSpiderActor;
        break;

    case 0x50:
    case 0x1CA:
    case 0x1CB:
    case 0x1CC:
    case 0x1CD:
        actor = new (539, g_chr_classes_create_cpp_name) BattleExecutioner02Actor;
        break;

    case 0x2D:
    case 0x132:
    case 0x133:
    case 0x134:
    case 0x135:
    case 0x242:
        actor = new (548, g_chr_classes_create_cpp_name) BattleLoveWitchActor;
        break;

    case 0x34:
    case 0x15A:
    case 0x15B:
    case 0x15C:
    case 0x15D:
        actor = new (556, g_chr_classes_create_cpp_name) BattleDragonZombieActor;
        break;

    case 0x48:
    case 0x1AA:
    case 0x1AB:
    case 0x1AC:
    case 0x1AD:
        actor = new (564, g_chr_classes_create_cpp_name) BattleIncapacitatorActor;
        break;

    case 0x24:
    case 0x10E:
    case 0x10F:
    case 0x110:
    case 0x111:
    case 0x232:
        actor = new (573, g_chr_classes_create_cpp_name) BattleGiantBatActor;
        break;

    case 0x19:
    case 0xDA:
    case 0xDB:
    case 0xDC:
    case 0xDD:
        actor = new (581, g_chr_classes_create_cpp_name) BattleChimeraActor;
        break;

    case 0xF:
    case 0x5C:
    case 0x5D:
    case 0x5E:
    case 0x5F:
    case 0x60:
    case 0x9E:
    case 0x9F:
    case 0xA0:
    case 0xA1:
    case 0xA2:
    case 0xA3:
    case 0xA4:
    case 0xA5:
    case 0xA6:
    case 0xA7:
    case 0xA8:
    case 0xA9:
    case 0xAA:
    case 0xAB:
    case 0xAC:
    case 0xAD:
    case 0xAE:
    case 0xAF:
    case 0xB0:
    case 0xB1:
    case 0xB2:
    case 0xB3:
    case 0xB4:
    case 0xB5:
        actor = new (614, g_chr_classes_create_cpp_name) BattleBogleActor;
        break;

    case 0x2E:
    case 0x136:
    case 0x137:
    case 0x138:
    case 0x139:
        actor = new (622, g_chr_classes_create_cpp_name) BattleGrapeVineActor;
        break;

    case 0x58:
    case 0x1EA:
    case 0x1EB:
    case 0x1EC:
    case 0x1ED:
        actor = new (630, g_chr_classes_create_cpp_name) BattleSootieActor;
        break;

    case 0x3C:
    case 0x17A:
    case 0x17B:
    case 0x17C:
    case 0x17D:
        actor = new (638, g_chr_classes_create_cpp_name) BattleCrystalStatueActor;
        break;

    case 0x8:
    case 0x82:
    case 0x83:
    case 0x84:
    case 0x85:
        actor = new (646, g_chr_classes_create_cpp_name) BattleStagBeetleActor;
        break;

    case 0x27:
    case 0x11A:
    case 0x11B:
    case 0x11C:
    case 0x11D:
        actor = new (654, g_chr_classes_create_cpp_name) BattleBerserkerActor;
        break;

    case 0x36:
    case 0x162:
    case 0x163:
    case 0x164:
    case 0x165:
        actor = new (662, g_chr_classes_create_cpp_name) BattleEarthPlutoActor;
        break;

    case 0x37:
    case 0x166:
    case 0x167:
    case 0x168:
    case 0x169:
        actor = new (670, g_chr_classes_create_cpp_name) BattleAquaRegiaActor;
        break;

    case 0x56:
    case 0x1E2:
    case 0x1E3:
    case 0x1E4:
    case 0x1E5:
        actor = new (678, g_chr_classes_create_cpp_name) BattleBigFootActor;
        break;

    case 0x42:
    case 0x192:
    case 0x193:
    case 0x194:
    case 0x195:
        actor = new (686, g_chr_classes_create_cpp_name) BattleUnholyTerrorActor;
        break;

    case 0x201:
    case 0x239:
        actor = new (691, g_chr_classes_create_cpp_name) BattleBelzeberActor;
        break;

    case 0x4:
    case 0x72:
    case 0x73:
    case 0x74:
    case 0x75:
        actor = new (699, g_chr_classes_create_cpp_name) BattleWaterReaperActor;
        break;

    case 0x5:
    case 0x76:
    case 0x77:
    case 0x78:
    case 0x79:
        actor = new (707, g_chr_classes_create_cpp_name) BattleCurrentFishActor;
        break;

    case 0x6:
    case 0x7A:
    case 0x7B:
    case 0x7C:
    case 0x7D:
        actor = new (715, g_chr_classes_create_cpp_name) BattleDoradoActor;
        break;

    case 0x202:
    case 0x23A:
        actor = new (720, g_chr_classes_create_cpp_name) BattleBelialActor;
        break;

    case 0x53:
    case 0x1D6:
    case 0x1D7:
    case 0x1D8:
    case 0x1D9:
        actor = new (728, g_chr_classes_create_cpp_name) BattleCockatriceActor;
        break;

    case 0x46:
    case 0x1A2:
    case 0x1A3:
    case 0x1A4:
    case 0x1A5:
        actor = new (736, g_chr_classes_create_cpp_name) BattleAttackBotActor;
        break;

    case 0x4A:
    case 0x1B2:
    case 0x1B3:
    case 0x1B4:
    case 0x1B5:
        actor = new (744, g_chr_classes_create_cpp_name) BattleMachine06Actor;
        break;

    case 0x45:
    case 0x19E:
    case 0x19F:
    case 0x1A0:
    case 0x1A1:
        actor = new (752, g_chr_classes_create_cpp_name) BattleMechaflyActor;
        break;

    case 0x29:
    case 0x122:
    case 0x123:
    case 0x124:
    case 0x125:
        actor = new (760, g_chr_classes_create_cpp_name) BattleNoviceFighterActor;
        break;

    case 0x209:
    case 0x23C:
        actor = new (765, g_chr_classes_create_cpp_name) BattleSoldier04Actor;
        break;

    case 0x13:
    case 0xC2:
    case 0xC3:
    case 0xC4:
    case 0xC5:
        actor = new (773, g_chr_classes_create_cpp_name) BattleLesserDemonActor;
        break;

    case 0x49:
    case 0x1AE:
    case 0x1AF:
    case 0x1B0:
    case 0x1B1:
        actor = new (781, g_chr_classes_create_cpp_name) BattleMachine05Actor;
        break;

    case 0x20B:
    case 0x233:
    case 0x234:
        actor = new (787, g_chr_classes_create_cpp_name) BattleSoldier06Actor;
        break;

    case 0x206:
    case 0x208:
    case 0x20A:
    case 0x210:
    case 0x21F:
    case 0x220:
    case 0x221:
    case 0x222:
    case 0x223:
    case 0x224:
    case 0x225:
    case 0x226:
    case 0x22A:
    case 0x22B:
    case 0x22C:
    case 0x23E:
        actor = new (806, g_chr_classes_create_cpp_name) BattleCommonSoldierActor;
        break;

    case 0x3A:
    case 0x172:
    case 0x173:
    case 0x174:
    case 0x175:
    case 0x230:
        actor = new (815, g_chr_classes_create_cpp_name) BattleWillOWispActor;
        break;

    case 0x2F:
    case 0x63:
    case 0x13A:
    case 0x13B:
    case 0x13C:
    case 0x13D:
    case 0x13E:
    case 0x13F:
    case 0x140:
    case 0x141:
        actor = new (828, g_chr_classes_create_cpp_name) BattleShriekerActor;
        break;

    case 0x1C:
    case 0xE6:
    case 0xE7:
    case 0xE8:
    case 0xE9:
        actor = new (836, g_chr_classes_create_cpp_name) BattleDireWolfActor;
        break;

    case 0x1A:
    case 0xDE:
    case 0xDF:
    case 0xE0:
    case 0xE1:
        actor = new (844, g_chr_classes_create_cpp_name) BattlePyroHydraActor;
        break;

    case 0x20:
    case 0xFA:
    case 0xFB:
    case 0xFC:
    case 0xFD:
        actor = new (852, g_chr_classes_create_cpp_name) BattleGiantViperActor;
        break;

    case 0x40:
    case 0x18A:
    case 0x18B:
    case 0x18C:
    case 0x18D:
        actor = new (860, g_chr_classes_create_cpp_name) BattleRamGuardianActor;
        break;

    case 0x65:
    case 0x152:
    case 0x153:
    case 0x154:
    case 0x155:
        actor = new (868, g_chr_classes_create_cpp_name) BattleFlyingKnightActor;
        break;

    case 0xB:
    case 0x8E:
    case 0x8F:
    case 0x90:
    case 0x91:
        actor = new (876, g_chr_classes_create_cpp_name) BattleMothGiantActor;
        break;

    case 0x14:
    case 0xC6:
    case 0xC7:
    case 0xC8:
    case 0xC9:
        actor = new (884, g_chr_classes_create_cpp_name) BattleSuccubusActor;
        break;

    case 0x16:
    case 0xCE:
    case 0xCF:
    case 0xD0:
    case 0xD1:
        actor = new (892, g_chr_classes_create_cpp_name) BattleGreaterDemonActor;
        break;

    case 0x18:
    case 0xD6:
    case 0xD7:
    case 0xD8:
    case 0xD9:
        actor = new (900, g_chr_classes_create_cpp_name) BattleArcDemonActor;
        break;

    case 0x23:
    case 0x10A:
    case 0x10B:
    case 0x10C:
    case 0x10D:
        actor = new (908, g_chr_classes_create_cpp_name) BattleHarpyActor;
        break;

    case 0x203:
    case 0x23B:
        actor = new (913, g_chr_classes_create_cpp_name) BattleBlairActor;
        break;

    case 0x4F:
    case 0x1C6:
    case 0x1C7:
    case 0x1C8:
    case 0x1C9:
        actor = new (921, g_chr_classes_create_cpp_name) BattleProclaimerActor;
        break;

    case 0x38:
    case 0x16A:
    case 0x16B:
    case 0x16C:
    case 0x16D:
        actor = new (929, g_chr_classes_create_cpp_name) BattleRobinwindActor;
        break;

    case 0x3B:
    case 0x176:
    case 0x177:
    case 0x178:
    case 0x179:
        actor = new (937, g_chr_classes_create_cpp_name) BattleShadowSavantActor;
        break;

    case 0x59:
    case 0x1EE:
    case 0x1EF:
    case 0x1F0:
    case 0x1F1:
        actor = new (945, g_chr_classes_create_cpp_name) BattlePhantomStrikerActor;
        break;

    case 0x204:
        actor = new (949, g_chr_classes_create_cpp_name) BattleFirstLutherActor;
        break;

    case 0x5B:
    case 0x1F6:
    case 0x1F7:
    case 0x1F8:
    case 0x1F9:
    case 0x1FC:
    case 0x1FD:
    case 0x1FE:
    case 0x21E:
        actor = new (961, g_chr_classes_create_cpp_name) BattleDragoonActor;
        break;

    case 0x7:
    case 0x7E:
    case 0x7F:
    case 0x80:
    case 0x81:
        actor = new (969, g_chr_classes_create_cpp_name) BattleLarvaCrabActor;
        break;

    case 0x28:
    case 0x11E:
    case 0x11F:
    case 0x120:
    case 0x121:
        actor = new (977, g_chr_classes_create_cpp_name) BattleNoblemanActor;
        break;

    case 0x2A:
    case 0x126:
    case 0x127:
    case 0x128:
    case 0x129:
        actor = new (985, g_chr_classes_create_cpp_name) BattleMasqueActor;
        break;

    case 0x4C:
    case 0x1BA:
    case 0x1BB:
    case 0x1BC:
    case 0x1BD:
        actor = new (993, g_chr_classes_create_cpp_name) BattleCrocellActor;
        break;

    case 0x4D:
    case 0x1BE:
    case 0x1BF:
    case 0x1C0:
    case 0x1C1:
        actor = new (1001, g_chr_classes_create_cpp_name) BattleIseriaQueenActor;
        break;

    case 0x4E:
    case 0x1C2:
    case 0x1C3:
    case 0x1C4:
    case 0x1C5:
        actor = new (1009, g_chr_classes_create_cpp_name) BattleGabrielCelestaActor;
        break;

    case 0x51:
    case 0x1CE:
    case 0x1CF:
    case 0x1D0:
    case 0x1D1:
        actor = new (1017, g_chr_classes_create_cpp_name) BattleExecutioner03Actor;
        break;

    case 0x52:
    case 0x1D2:
    case 0x1D3:
    case 0x1D4:
    case 0x1D5:
        actor = new (1025, g_chr_classes_create_cpp_name) BattleBioChimeraActor;
        break;

    case 0x55:
    case 0x1DE:
    case 0x1DF:
    case 0x1E0:
    case 0x1E1:
        actor = new (1033, g_chr_classes_create_cpp_name) BattleLesserEyeActor;
        break;

    case 0x57:
    case 0x1E6:
    case 0x1E7:
    case 0x1E8:
    case 0x1E9:
    case 0x231:
        actor = new (1042, g_chr_classes_create_cpp_name) BattleMudmanActor;
        break;

    case 0x205:
        actor = new (1046, g_chr_classes_create_cpp_name) BattleLuciferAfterActor;
        break;

    case 0x5A:
    case 0x1F2:
    case 0x1F3:
    case 0x1F4:
    case 0x1F5:
        actor = new (1054, g_chr_classes_create_cpp_name) BattleStormBrigadeActor;
        break;

    case 0x23F:
        actor = new (1058, g_chr_classes_create_cpp_name) BattleLennethActor;
        break;

    case 0x240:
        actor = new (1062, g_chr_classes_create_cpp_name) BattleFreyActor;
        break;

    default:
        actor = new (1073, g_chr_classes_create_cpp_name) BattleEnemyActor;
        break;
    }

    return actor;
}

/**
 * @brief Set the object of a reference and leave its slot, serial number and pool alone.
 * @param reference Reference to a registered battle object.
 * @param object New object.
 * @return The reference.
 */
RecordF5C* func_001FCC80(RecordF5C* reference, void* object)
{
    reference->unk0C = object;
    return reference;
}

/**
 * @brief Make a reference to a registered battle object empty: no slot, no serial number, no pool and no object.
 * @param reference Reference.
 * @return The reference.
 */
RecordF5C* func_001FCC90(RecordF5C* reference)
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
RecordF5C* func_001FCCB0(RecordF5C* reference, void* object)
{
    reference->unk0C = object;
    return reference;
}

/**
 * @brief Make a reference to a registered battle object empty: no slot, no serial number, no pool and no object.
 * @param reference Reference.
 * @return The reference.
 */
RecordF5C* func_001FCCC0(RecordF5C* reference)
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
RecordF5C* func_001FCCE0(RecordF5C* record)
{
    return record;
}

/**
 * @brief Set the object of a reference and leave its slot, serial number and pool alone.
 * @param reference Reference to a registered battle object.
 * @param object New object.
 * @return The reference.
 */
RecordF5C* func_001FCCF0(RecordF5C* reference, void* object)
{
    reference->unk0C = object;
    return reference;
}

/**
 * @brief Make a reference to a registered battle object empty: no slot, no serial number, no pool and no object.
 * @param reference Reference.
 * @return The reference.
 */
RecordF5C* func_001FCD00(RecordF5C* reference)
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
RecordF5C* func_001FCD20(RecordF5C* reference, void* object)
{
    reference->unk0C = object;
    return reference;
}

/**
 * @brief Make a reference to a registered battle object empty: no slot, no serial number, no pool and no object.
 * @param reference Reference.
 * @return The reference.
 */
RecordF5C* func_001FCD30(RecordF5C* reference)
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
RecordF5C* func_001FCD50(RecordF5C* reference, void* object)
{
    reference->unk0C = object;
    return reference;
}

/**
 * @brief Make a reference to a registered battle object empty: no slot, no serial number, no pool and no object.
 * @param reference Reference.
 * @return The reference.
 */
RecordF5C* func_001FCD60(RecordF5C* reference)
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
RecordF5C* func_001FCD80(RecordF5C* record)
{
    return record;
}

/**
 * @brief Set the object of a reference and leave its slot, serial number and pool alone.
 * @param reference Reference to a registered battle object.
 * @param object New object.
 * @return The reference.
 */
RecordF5C* func_001FCD90(RecordF5C* reference, void* object)
{
    reference->unk0C = object;
    return reference;
}

/**
 * @brief Make a reference to a registered battle object empty: no slot, no serial number, no pool and no object.
 * @param reference Reference.
 * @return The reference.
 */
RecordF5C* func_001FCDA0(RecordF5C* reference)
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
RecordF5C* func_001FCDC0(RecordF5C* reference, void* object)
{
    reference->unk0C = object;
    return reference;
}

/**
 * @brief Make a reference to a registered battle object empty: no slot, no serial number, no pool and no object.
 * @param reference Reference.
 * @return The reference.
 */
RecordF5C* func_001FCDD0(RecordF5C* reference)
{
    reference->unk00 = -1;
    reference->unk04 = -1;
    reference->unk08 = -1;
    reference->unk0C = 0;
    return reference;
}

struct Battle1FCDF0Object
{
    u8 unk00[0x2FA0];
    s32 unk2fa0;
    s32 unk2fa4;
    u8 unk2fa8[0xC];
    s32 unk2fb4;
    u8 unk2fb8[0xC];
    s32 unk2fc4;
    u8 unk2fc8[0xC];
    s32 unk2fd4;
    u8 unk2fd8[0x8];
    s32 unk2fe0;
};

/**
 * @brief Clear the words an actor adds to the enemy actor, and set the last one to -1.
 * @param state Actor.
 */
void func_001FCDF0(StateF5E60* state)
{
    Battle1FCDF0Object* self = (Battle1FCDF0Object*)state;
    self->unk2fa0 = 0;
    self->unk2fa4 = 0;
    self->unk2fb4 = 0;
    self->unk2fc4 = 0;
    self->unk2fd4 = 0;
    self->unk2fe0 = -1;
}

/**
 * @brief Set the object of a reference and leave its slot, serial number and pool alone.
 * @param reference Reference to a registered battle object.
 * @param object New object.
 * @return The reference.
 */
RecordF5C* func_001FCE10(RecordF5C* reference, void* object)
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
RecordF5C* func_001FCE20(RecordF5C* reference, void* object)
{
    reference->unk0C = object;
    return reference;
}

/**
 * @brief Make a reference to a registered battle object empty: no slot, no serial number, no pool and no object.
 * @param reference Reference.
 * @return The reference.
 */
RecordF5C* func_001FCE30(RecordF5C* reference)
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
RecordF5C* func_001FCE50(RecordF5C* reference)
{
    reference->unk00 = -1;
    reference->unk04 = -1;
    reference->unk08 = -1;
    reference->unk0C = 0;
    return reference;
}

/**
 * @brief Allocate a party actor and run its constructor.
 * @param size Size of its class.
 * @param line Source line of the allocation.
 * @param construct Constructor.
 * @return The actor, or null when there is no memory.
 */
template <class T> static inline void* create_party_class(u32 size, s32 line, void* (*construct)(T*))
{
    void* actor = operator new(size, line, g_chr_classes_create_cpp_name);

    if (actor != 0)
    {
        actor = construct((T*)actor);
    }

    return actor;
}

/**
 * @brief Create the actor class of a party character.
 * @param self Battle setup; unused.
 * @param character_id Character id: 1 to 8, or 10.
 * @return The actor, or null.
 */
void* create_party_actor(void* self, s32 character_id)
{
    void* actor = 0;

    switch (character_id)
    {
    case 1:
        actor = create_party_class(0x2F30, 159, func_002BB7E0);
        break;
    case 2:
        actor = new (164, g_chr_classes_create_cpp_name) BattleSophiaActor;
        break;
    case 3:
        actor = create_party_class(0x2F70, 169, func_002E5900);
        break;
    case 4:
        actor = create_party_class(0x2EF0, 174, construct_cliff_actor);
        break;
    case 5:
        actor = create_party_class(0x2F40, 179, func_002DB370);
        break;
    case 6:
        actor = create_party_class(0x2F20, 184, construct_albel_actor);
        break;
    case 7:
        actor = create_party_class(0x2FD0, 189, func_002CEB40);
        break;
    case 8:
        actor = create_party_class(0x2F10, 194, func_002C20D0);
        break;
    case 10:
        actor = new (199, g_chr_classes_create_cpp_name) BattleAdrayActor;
        break;
    default:
        debug_report_error(205, g_chr_classes_create_cpp_name, 0x186AF, 0, 0, 0, 0);
        debug_show_errors(g_display);
        break;
    }

    return actor;
}
