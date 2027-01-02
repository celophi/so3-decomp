#include "overlays/3253-00/init.h"
#include "main/program.h"
#include "overlays/lib/vector_inlines.h"

/** Script whose commands are member functions. */
class BattleMagicScript;

/** Member-function handler of one script command. */
typedef s32 (BattleMagicScript::*BattleScriptCommand)(u32 count);

// TODO: The game assigns member-function constants here; ours are read back from the data they compiled to.
struct BattleScriptCommandConstant
{
    BattleScriptCommand command;
} __attribute__((aligned(16)));

/** Partial module object, starting with its dispatch prefix. */
struct BattleModuleObject
{
    ResidentRegisteredObject registered;
    u8 unk04[0xDC];
};

extern BattleModuleObject D_3EC080;
extern const ResidentDispatchTable D_157640;
extern void* __vt__18BattleGridCollider[];
extern void* g_battle_grid_collider;
extern BattleScriptCommand D_3EC690[29];
extern const BattleScriptCommandConstant D_3DE170[29];
extern LibVector4 D_3E12C0[8];
extern LibVector4 D_3E1340[8];
extern LibVector4 D_3E4C30;
extern LibVector4 D_3E4CA0;
extern LibVector4 D_3E4E70;
extern LibVector4 D_3E5020;
extern LibVector4 D_3E50D0;
extern LibVector4 D_3E5270;
extern LibVector4 D_3E5280;
extern LibVector4 D_3E5380;
extern LibVector4 D_3E5390;
extern LibVector4 D_3E5460;
extern LibVector4 D_3E54D0;
extern LibVector4 D_3E5530;
extern LibVector4 D_3E5590;
extern LibVector4 D_3E5670;
extern LibVector4 D_3E56B0;
extern LibVector4 D_3E5790;
extern LibVector4 D_3E5890;
extern LibVector4 D_3E58E0;
extern LibVector4 D_3E5940;
extern LibVector4 D_3E5960[4];
extern LibVector4 D_3E5A40;
extern LibVector4 D_3E5AA0;
extern LibVector4 D_3E5C10;
extern LibVector4 D_3E5C70;
extern LibVector4 D_3E5D10;
extern LibVector4 D_3E5D20;
extern LibVector4 D_3E5EE0;
extern LibVector4 D_3E5EF0;
extern LibVector4 D_3E6060;
extern LibVector4 D_3E6100;
extern LibVector4 D_3E6110;
extern LibVector4 D_3E6200;
extern LibVector4 D_3E6280;
extern LibVector4 D_3E62C0;
extern LibVector4 D_3E6360[2];
extern LibVector4 D_3E64A0[28];
extern LibVector4 D_3E66B0;
extern LibVector4 D_3E67A0;
extern LibVector4 D_3E67E0;
extern LibVector4 D_3E6830;
extern LibVector4 D_3E68E0;
extern LibVector4 D_3E68F0;
extern LibVector4 D_3E6B70;
extern LibVector4 D_3E6BA0;
extern LibVector4 D_3E6C10;
extern LibVector4 D_3E6C40;
extern LibVector4 D_3E6CE0;
extern LibVector4 D_3E6D80;
extern LibVector4 D_3E6DF0;
extern LibVector4 D_3E6E60;
extern LibVector4 D_3E70B0;
extern LibVector4 g_fire_trail_size;
extern LibVector4 g_fire_burst_size;
extern LibVector4 g_thunder_trail_size;
extern LibVector4 g_thunder_ground_size;
extern LibVector4 g_ice_trail_size;
extern LibVector4 g_ice_blast_size;

/** @brief Register the module object and install its dispatch table. */
void func_003EAB00()
{
    resident_program_construct(&D_3EC080.registered);
    D_3EC080.registered.dispatch = &D_157640;
}

/**
 * @brief Perform no work.
 * @param object Unused.
 */
void func_003EAB30(void* object)
{
}

/** @brief Fill the color table and the first group of size vectors. */
void func_003EAB40()
{
    set_vector(&D_3E12C0[0], 0.5f, 0.98f, 1.0f, 1.0f);
    set_vector(&D_3E12C0[1], 0.91f, 0.66f, 1.0f, 1.0f);
    set_vector(&D_3E12C0[2], 0.58f, 0.55f, 1.0f, 1.0f);
    set_vector(&D_3E12C0[3], 1.0f, 1.0f, 0.5f, 1.0f);
    set_vector(&D_3E12C0[4], 1.0f, 0.3f, 0.6f, 1.0f);
    set_vector(&D_3E12C0[5], 0.68f, 0.16f, 1.0f, 1.0f);
    set_vector(&D_3E12C0[6], 0.3f, 1.0f, 0.38f, 1.0f);
    set_vector(&D_3E12C0[7], 1.0f, 0.55f, 0.36f, 1.0f);
    set_vector(&D_3E1340[0], 20.0f, 0.0f, 20.0f, 0.0f);
    set_vector(&D_3E1340[1], 80.0f, -25.0f, 80.0f, 0.0f);
    set_vector(&D_3E1340[2], 20.0f, 0.0f, 20.0f, 0.0f);
    set_vector(&D_3E1340[3], 30.0f, 0.0f, 30.0f, 0.0f);
    set_vector(&D_3E1340[4], 20.0f, 0.0f, 20.0f, 0.0f);
    set_vector(&D_3E1340[5], 20.0f, 0.0f, 20.0f, 0.0f);
    set_vector(&D_3E1340[6], 20.0f, 0.0f, 20.0f, 0.0f);
    set_vector(&D_3E1340[7], 22.0f, 0.0f, 22.0f, 0.0f);
    g_battle_grid_collider = __vt__18BattleGridCollider;
}

/** @brief Fill the second group of size and offset vectors. */
void func_003EADD0()
{
    set_vector(&D_3E4C30, 32.0f, 0.0f, 32.0f, 1.0f);
    set_vector(&D_3E4CA0, 32.0f, 0.0f, 32.0f, 1.0f);
    set_vector(&D_3E4E70, 30.0f, 0.0f, 30.0f, 1.0f);
    set_vector(&D_3E5020, 40.0f, 0.5f, 60.0f, 1.0f);
    set_vector(&D_3E50D0, 32.0f, 0.0f, 32.0f, 1.0f);
    set_vector(&D_3E5270, 90.0f, 0.0f, 90.0f, 1.0f);
    set_vector(&D_3E5280, 60.0f, 0.0f, 60.0f, 1.0f);
    set_vector(&D_3E5380, 90.0f, 0.0f, 90.0f, 1.0f);
    set_vector(&D_3E5390, 60.0f, 0.0f, 60.0f, 1.0f);
    set_vector(&D_3E5460, 40.0f, 0.0f, 40.0f, 1.0f);
    set_vector(&D_3E54D0, 16.0f, 0.0f, 16.0f, 1.0f);
    set_vector(&D_3E5530, 40.0f, 0.0f, 40.0f, 1.0f);
    set_vector(&D_3E5590, 30.0f, 0.0f, 30.0f, 1.0f);
    set_vector(&D_3E5670, 32.0f, 0.0f, 32.0f, 1.0f);
    set_vector(&D_3E56B0, 24.0f, 0.0f, 24.0f, 1.0f);
    set_vector(&D_3E5790, 30.0f, 0.0f, 30.0f, 1.0f);
    set_vector(&D_3E5890, 24.0f, 0.0f, 24.0f, 1.0f);
    set_vector(&D_3E58E0, 16.0f, 0.0f, 16.0f, 1.0f);
    set_vector(&D_3E5940, 32.0f, 0.0f, 32.0f, 1.0f);
    set_vector(&D_3E5960[0], -200.0f, -5.0f, 200.0f, 0.0f);
    set_vector(&D_3E5960[1], -95.0f, -5.0f, 300.0f, 0.0f);
    set_vector(&D_3E5960[2], 95.0f, -5.0f, 300.0f, 0.0f);
    set_vector(&D_3E5960[3], 200.0f, -5.0f, 200.0f, 0.0f);
    set_vector(&D_3E5A40, 32.0f, 0.0f, 32.0f, 1.0f);
    set_vector(&D_3E5AA0, 16.0f, 0.0f, 16.0f, 1.0f);
    set_vector(&D_3E5C10, 30.0f, 0.25f, 35.0f, 0.0f);
    set_vector(&D_3E5C70, 0.08726646f, 0.0f, 0.08726646f, 0.0f);
    set_vector(&D_3E5D10, 55.0f, 0.0f, 55.0f, 1.0f);
    set_vector(&D_3E5D20, 32.0f, 0.0f, 32.0f, 1.0f);
    set_vector(&D_3E5EE0, 65.0f, 0.0f, 65.0f, 1.0f);
    set_vector(&D_3E5EF0, 30.0f, 0.0f, 30.0f, 1.0f);
    set_vector(&D_3E6060, 32.0f, 0.0f, 32.0f, 1.0f);
    set_vector(&D_3E6100, 10.0f, 0.4f, 50.0f, 1.0f);
    set_vector(&D_3E6110, 20.0f, 0.0f, 20.0f, 1.0f);
    set_vector(&D_3E6200, 24.0f, 0.0f, 24.0f, 1.0f);
    set_vector(&D_3E6280, 40.0f, 0.0f, 40.0f, 1.0f);
    set_vector(&D_3E62C0, 24.0f, 0.0f, 24.0f, 1.0f);
    set_vector(&D_3E6360[0], 8.0f, 8.0f, 8.0f, 8.0f);
    set_vector(&D_3E6360[1], 6.0f, 6.0f, 6.0f, 6.0f);
    set_vector(&D_3E64A0[0], 1.5f, 1.0f, 1.0f, 1.0f);
    set_vector(&D_3E64A0[1], 1.5f, 1.5f, 1.0f, 1.0f);
    set_vector(&D_3E64A0[2], 1.0f, 1.5f, 1.0f, 1.0f);
    set_vector(&D_3E64A0[3], 1.0f, 1.5f, 1.5f, 1.0f);
    set_vector(&D_3E64A0[4], 1.0f, 1.0f, 1.5f, 1.0f);
    set_vector(&D_3E64A0[5], 1.5f, 1.0f, 1.5f, 1.0f);
    set_vector(&D_3E64A0[6], 1.5f, 1.0f, 1.0f, 1.0f);
    set_vector(&D_3E64A0[7], 0.5f, 0.125f, 0.125f, 1.0f);
    set_vector(&D_3E64A0[8], 0.5f, 0.5f, 0.125f, 1.0f);
    set_vector(&D_3E64A0[9], 0.125f, 0.5f, 0.125f, 1.0f);
    set_vector(&D_3E64A0[10], 0.125f, 0.5f, 0.5f, 1.0f);
    set_vector(&D_3E64A0[11], 0.125f, 0.125f, 0.5f, 1.0f);
    set_vector(&D_3E64A0[12], 0.5f, 0.125f, 0.5f, 1.0f);
    set_vector(&D_3E64A0[13], 0.5f, 0.125f, 0.125f, 1.0f);
    set_vector(&D_3E64A0[14], 0.25f, 0.125f, 0.125f, 1.0f);
    set_vector(&D_3E64A0[15], 0.25f, 0.25f, 0.125f, 1.0f);
    set_vector(&D_3E64A0[16], 0.125f, 0.25f, 0.125f, 1.0f);
    set_vector(&D_3E64A0[17], 0.125f, 0.25f, 0.25f, 1.0f);
    set_vector(&D_3E64A0[18], 0.125f, 0.125f, 0.25f, 1.0f);
    set_vector(&D_3E64A0[19], 0.25f, 0.125f, 0.25f, 1.0f);
    set_vector(&D_3E64A0[20], 0.25f, 0.125f, 0.125f, 1.0f);
    set_vector(&D_3E64A0[21], 0.25f, 0.125f, 0.125f, 1.0f);
    set_vector(&D_3E64A0[22], 0.25f, 0.25f, 0.125f, 1.0f);
    set_vector(&D_3E64A0[23], 0.125f, 0.25f, 0.125f, 1.0f);
    set_vector(&D_3E64A0[24], 0.125f, 0.25f, 0.25f, 1.0f);
    set_vector(&D_3E64A0[25], 0.125f, 0.125f, 0.25f, 1.0f);
    set_vector(&D_3E64A0[26], 0.25f, 0.125f, 0.25f, 1.0f);
    set_vector(&D_3E64A0[27], 0.25f, 0.125f, 0.125f, 1.0f);
    set_vector(&D_3E66B0, 32.0f, 0.0f, 32.0f, 1.0f);
    set_vector(&D_3E67A0, 32.0f, 0.0f, 32.0f, 1.0f);
    set_vector(&D_3E67E0, 0.3f, 0.3f, 0.3f, 1.0f);
    set_vector(&D_3E6830, 5.0f, 5.0f, 5.0f, 1.0f);
    set_vector(&D_3E68E0, 30.0f, 0.0f, 30.0f, 1.0f);
    set_vector(&D_3E68F0, 40.0f, 0.0f, 40.0f, 1.0f);
    set_vector(&D_3E6B70, 30.0f, 0.0f, 30.0f, 1.0f);
    set_vector(&D_3E6BA0, 20.0f, 0.1f, 28.0f, 1.0f);
    set_vector(&D_3E6C10, 20.0f, 0.0f, 20.0f, 1.0f);
    set_vector(&D_3E6C40, 8.0f, 0.05f, 15.0f, 1.0f);
    set_vector(&D_3E6CE0, 34.0f, 0.0f, 34.0f, 1.0f);
    set_vector(&D_3E6D80, 40.0f, 0.0f, 40.0f, 1.0f);
    set_vector(&D_3E6DF0, 25.0f, 0.1f, 30.0f, 1.0f);
    set_vector(&D_3E6E60, 40.0f, 0.2f, 45.0f, 1.0f);
    set_vector(&D_3E70B0, 40.0f, 0.0f, 40.0f, 1.0f);
}

/** @brief Fill the script command table. */
void func_003EB920()
{
    D_3EC690[0] = D_3DE170[0].command;
    D_3EC690[1] = D_3DE170[1].command;
    D_3EC690[2] = D_3DE170[2].command;
    D_3EC690[3] = D_3DE170[3].command;
    D_3EC690[4] = D_3DE170[4].command;
    D_3EC690[5] = D_3DE170[5].command;
    D_3EC690[6] = D_3DE170[6].command;
    D_3EC690[7] = D_3DE170[7].command;
    D_3EC690[8] = D_3DE170[8].command;
    D_3EC690[9] = D_3DE170[9].command;
    D_3EC690[10] = D_3DE170[10].command;
    D_3EC690[11] = D_3DE170[11].command;
    D_3EC690[12] = D_3DE170[12].command;
    D_3EC690[13] = D_3DE170[13].command;
    D_3EC690[14] = D_3DE170[14].command;
    D_3EC690[15] = D_3DE170[15].command;
    D_3EC690[16] = D_3DE170[16].command;
    D_3EC690[17] = D_3DE170[17].command;
    D_3EC690[18] = D_3DE170[18].command;
    D_3EC690[19] = D_3DE170[19].command;
    D_3EC690[20] = D_3DE170[20].command;
    D_3EC690[21] = D_3DE170[21].command;
    D_3EC690[22] = D_3DE170[22].command;
    D_3EC690[23] = D_3DE170[23].command;
    D_3EC690[24] = D_3DE170[24].command;
    D_3EC690[25] = D_3DE170[25].command;
    D_3EC690[26] = D_3DE170[26].command;
    D_3EC690[27] = D_3DE170[27].command;
    D_3EC690[28] = D_3DE170[28].command;
}

/** @brief Fill the third group of size vectors. */
void func_003EBF40()
{
    set_vector(&g_fire_trail_size, 10.0f, 10.0f, 10.0f, 0.0f);
    set_vector(&g_fire_burst_size, 100.0f, 100.0f, 100.0f, 0.0f);
    set_vector(&g_thunder_trail_size, 40.0f, 40.0f, 40.0f, 0.0f);
    set_vector(&g_thunder_ground_size, 160.0f, 30.0f, 160.0f, 0.0f);
    set_vector(&g_ice_trail_size, 15.0f, 15.0f, 15.0f, 0.0f);
    set_vector(&g_ice_blast_size, 250.0f, 250.0f, 250.0f, 0.0f);
}
