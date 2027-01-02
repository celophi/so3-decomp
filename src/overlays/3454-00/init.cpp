#include "overlays/3454-00/init.h"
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

extern BattleModuleObject D_3E6400;
extern const ResidentDispatchTable D_15BE80;
extern void* __vt__18BattleGridCollider[];
extern void* g_battle_grid_collider;
extern BattleScriptCommand D_3E6720[29];
extern const BattleScriptCommandConstant D_3DDB50[29];
extern LibVector4 D_3DFD20[10];
extern LibVector4 D_3DFDC0[10];
extern LibVector4 D_3E1140;
extern LibVector4 D_3E11B0;
extern LibVector4 D_3E1380;
extern LibVector4 D_3E1530;
extern LibVector4 D_3E15E0;
extern LibVector4 D_3E1780;
extern LibVector4 D_3E1790;
extern LibVector4 D_3E1890;
extern LibVector4 D_3E18A0;
extern LibVector4 D_3E1970;
extern LibVector4 D_3E19E0;
extern LibVector4 D_3E1A40;
extern LibVector4 D_3E1AA0;
extern LibVector4 D_3E1B90;
extern LibVector4 D_3E1BD0;
extern LibVector4 D_3E1CB0;
extern LibVector4 D_3E1DB0;
extern LibVector4 D_3E1E00;
extern LibVector4 D_3E1E60;
extern LibVector4 D_3E1E80[4];
extern LibVector4 D_3E1F60;
extern LibVector4 D_3E1FC0;
extern LibVector4 D_3E2130;
extern LibVector4 D_3E2190;
extern LibVector4 D_3E2230;
extern LibVector4 D_3E2240;
extern LibVector4 D_3E2400;
extern LibVector4 D_3E2410;
extern LibVector4 D_3E2580;
extern LibVector4 D_3E2620;
extern LibVector4 D_3E2630;
extern LibVector4 D_3E2720;
extern LibVector4 D_3E27A0;
extern LibVector4 D_3E27E0;
extern LibVector4 D_3E2880[2];
extern LibVector4 D_3E29C0[28];
extern LibVector4 D_3E2BD0;
extern LibVector4 D_3E2CC0;
extern LibVector4 D_3E2D00;
extern LibVector4 D_3E2D50;
extern LibVector4 D_3E2E00;
extern LibVector4 D_3E2E10;
extern LibVector4 D_3E3090;
extern LibVector4 D_3E30C0;
extern LibVector4 D_3E3130;
extern LibVector4 D_3E3160;
extern LibVector4 D_3E3200;
extern LibVector4 D_3E32A0;
extern LibVector4 D_3E3310;
extern LibVector4 D_3E3380;
extern LibVector4 D_3E35D0;
extern LibVector4 g_fire_trail_size;
extern LibVector4 g_fire_burst_size;
extern LibVector4 g_thunder_trail_size;
extern LibVector4 g_thunder_ground_size;
extern LibVector4 g_ice_trail_size;
extern LibVector4 g_ice_blast_size;

/** @brief Register the module object and install its dispatch table. */
void func_003E4E00()
{
    resident_program_construct(&D_3E6400.registered);
    D_3E6400.registered.dispatch = &D_15BE80;
}

/**
 * @brief Perform no work.
 * @param object Unused.
 */
void func_003E4E30(void* object)
{
}

/** @brief Fill the color table and the first group of size vectors. */
void func_003E4E40()
{
    set_vector(&D_3DFD20[0], 0.5f, 0.98f, 1.0f, 1.0f);
    set_vector(&D_3DFD20[1], 0.91f, 0.66f, 1.0f, 1.0f);
    set_vector(&D_3DFD20[2], 0.58f, 0.55f, 1.0f, 1.0f);
    set_vector(&D_3DFD20[3], 1.0f, 1.0f, 0.5f, 1.0f);
    set_vector(&D_3DFD20[4], 1.0f, 0.3f, 0.6f, 1.0f);
    set_vector(&D_3DFD20[5], 0.68f, 0.16f, 1.0f, 1.0f);
    set_vector(&D_3DFD20[6], 0.3f, 1.0f, 0.38f, 1.0f);
    set_vector(&D_3DFD20[7], 1.0f, 0.55f, 0.36f, 1.0f);
    set_vector(&D_3DFD20[8], 0.6f, 0.2f, 0.2f, 1.0f);
    set_vector(&D_3DFD20[9], 1.0f, 0.8f, 0.4f, 1.0f);
    set_vector(&D_3DFDC0[0], 20.0f, 0.0f, 20.0f, 0.0f);
    set_vector(&D_3DFDC0[1], 80.0f, -25.0f, 80.0f, 0.0f);
    set_vector(&D_3DFDC0[2], 20.0f, 0.0f, 20.0f, 0.0f);
    set_vector(&D_3DFDC0[3], 30.0f, 0.0f, 30.0f, 0.0f);
    set_vector(&D_3DFDC0[4], 20.0f, 0.0f, 20.0f, 0.0f);
    set_vector(&D_3DFDC0[5], 20.0f, 0.0f, 20.0f, 0.0f);
    set_vector(&D_3DFDC0[6], 20.0f, 0.0f, 20.0f, 0.0f);
    set_vector(&D_3DFDC0[7], 22.0f, 0.0f, 22.0f, 0.0f);
    set_vector(&D_3DFDC0[8], 30.0f, 0.0f, 30.0f, 0.0f);
    set_vector(&D_3DFDC0[9], 20.0f, 0.0f, 20.0f, 0.0f);
    g_battle_grid_collider = __vt__18BattleGridCollider;
}

/** @brief Fill the second group of size and offset vectors. */
void func_003E5160()
{
    set_vector(&D_3E1140, 32.0f, 0.0f, 32.0f, 1.0f);
    set_vector(&D_3E11B0, 32.0f, 0.0f, 32.0f, 1.0f);
    set_vector(&D_3E1380, 30.0f, 0.0f, 30.0f, 1.0f);
    set_vector(&D_3E1530, 40.0f, 0.5f, 60.0f, 1.0f);
    set_vector(&D_3E15E0, 32.0f, 0.0f, 32.0f, 1.0f);
    set_vector(&D_3E1780, 90.0f, 0.0f, 90.0f, 1.0f);
    set_vector(&D_3E1790, 60.0f, 0.0f, 60.0f, 1.0f);
    set_vector(&D_3E1890, 90.0f, 0.0f, 90.0f, 1.0f);
    set_vector(&D_3E18A0, 60.0f, 0.0f, 60.0f, 1.0f);
    set_vector(&D_3E1970, 40.0f, 0.0f, 40.0f, 1.0f);
    set_vector(&D_3E19E0, 16.0f, 0.0f, 16.0f, 1.0f);
    set_vector(&D_3E1A40, 40.0f, 0.0f, 40.0f, 1.0f);
    set_vector(&D_3E1AA0, 30.0f, 0.0f, 30.0f, 1.0f);
    set_vector(&D_3E1B90, 32.0f, 0.0f, 32.0f, 1.0f);
    set_vector(&D_3E1BD0, 24.0f, 0.0f, 24.0f, 1.0f);
    set_vector(&D_3E1CB0, 30.0f, 0.0f, 30.0f, 1.0f);
    set_vector(&D_3E1DB0, 24.0f, 0.0f, 24.0f, 1.0f);
    set_vector(&D_3E1E00, 16.0f, 0.0f, 16.0f, 1.0f);
    set_vector(&D_3E1E60, 32.0f, 0.0f, 32.0f, 1.0f);
    set_vector(&D_3E1E80[0], -200.0f, -5.0f, 200.0f, 0.0f);
    set_vector(&D_3E1E80[1], -95.0f, -5.0f, 300.0f, 0.0f);
    set_vector(&D_3E1E80[2], 95.0f, -5.0f, 300.0f, 0.0f);
    set_vector(&D_3E1E80[3], 200.0f, -5.0f, 200.0f, 0.0f);
    set_vector(&D_3E1F60, 32.0f, 0.0f, 32.0f, 1.0f);
    set_vector(&D_3E1FC0, 16.0f, 0.0f, 16.0f, 1.0f);
    set_vector(&D_3E2130, 30.0f, 0.25f, 35.0f, 0.0f);
    set_vector(&D_3E2190, 0.08726646f, 0.0f, 0.08726646f, 0.0f);
    set_vector(&D_3E2230, 55.0f, 0.0f, 55.0f, 1.0f);
    set_vector(&D_3E2240, 32.0f, 0.0f, 32.0f, 1.0f);
    set_vector(&D_3E2400, 65.0f, 0.0f, 65.0f, 1.0f);
    set_vector(&D_3E2410, 30.0f, 0.0f, 30.0f, 1.0f);
    set_vector(&D_3E2580, 32.0f, 0.0f, 32.0f, 1.0f);
    set_vector(&D_3E2620, 10.0f, 0.4f, 50.0f, 1.0f);
    set_vector(&D_3E2630, 20.0f, 0.0f, 20.0f, 1.0f);
    set_vector(&D_3E2720, 24.0f, 0.0f, 24.0f, 1.0f);
    set_vector(&D_3E27A0, 40.0f, 0.0f, 40.0f, 1.0f);
    set_vector(&D_3E27E0, 24.0f, 0.0f, 24.0f, 1.0f);
    set_vector(&D_3E2880[0], 8.0f, 8.0f, 8.0f, 8.0f);
    set_vector(&D_3E2880[1], 6.0f, 6.0f, 6.0f, 6.0f);
    set_vector(&D_3E29C0[0], 1.5f, 1.0f, 1.0f, 1.0f);
    set_vector(&D_3E29C0[1], 1.5f, 1.5f, 1.0f, 1.0f);
    set_vector(&D_3E29C0[2], 1.0f, 1.5f, 1.0f, 1.0f);
    set_vector(&D_3E29C0[3], 1.0f, 1.5f, 1.5f, 1.0f);
    set_vector(&D_3E29C0[4], 1.0f, 1.0f, 1.5f, 1.0f);
    set_vector(&D_3E29C0[5], 1.5f, 1.0f, 1.5f, 1.0f);
    set_vector(&D_3E29C0[6], 1.5f, 1.0f, 1.0f, 1.0f);
    set_vector(&D_3E29C0[7], 0.5f, 0.125f, 0.125f, 1.0f);
    set_vector(&D_3E29C0[8], 0.5f, 0.5f, 0.125f, 1.0f);
    set_vector(&D_3E29C0[9], 0.125f, 0.5f, 0.125f, 1.0f);
    set_vector(&D_3E29C0[10], 0.125f, 0.5f, 0.5f, 1.0f);
    set_vector(&D_3E29C0[11], 0.125f, 0.125f, 0.5f, 1.0f);
    set_vector(&D_3E29C0[12], 0.5f, 0.125f, 0.5f, 1.0f);
    set_vector(&D_3E29C0[13], 0.5f, 0.125f, 0.125f, 1.0f);
    set_vector(&D_3E29C0[14], 0.25f, 0.125f, 0.125f, 1.0f);
    set_vector(&D_3E29C0[15], 0.25f, 0.25f, 0.125f, 1.0f);
    set_vector(&D_3E29C0[16], 0.125f, 0.25f, 0.125f, 1.0f);
    set_vector(&D_3E29C0[17], 0.125f, 0.25f, 0.25f, 1.0f);
    set_vector(&D_3E29C0[18], 0.125f, 0.125f, 0.25f, 1.0f);
    set_vector(&D_3E29C0[19], 0.25f, 0.125f, 0.25f, 1.0f);
    set_vector(&D_3E29C0[20], 0.25f, 0.125f, 0.125f, 1.0f);
    set_vector(&D_3E29C0[21], 0.25f, 0.125f, 0.125f, 1.0f);
    set_vector(&D_3E29C0[22], 0.25f, 0.25f, 0.125f, 1.0f);
    set_vector(&D_3E29C0[23], 0.125f, 0.25f, 0.125f, 1.0f);
    set_vector(&D_3E29C0[24], 0.125f, 0.25f, 0.25f, 1.0f);
    set_vector(&D_3E29C0[25], 0.125f, 0.125f, 0.25f, 1.0f);
    set_vector(&D_3E29C0[26], 0.25f, 0.125f, 0.25f, 1.0f);
    set_vector(&D_3E29C0[27], 0.25f, 0.125f, 0.125f, 1.0f);
    set_vector(&D_3E2BD0, 32.0f, 0.0f, 32.0f, 1.0f);
    set_vector(&D_3E2CC0, 32.0f, 0.0f, 32.0f, 1.0f);
    set_vector(&D_3E2D00, 0.3f, 0.3f, 0.3f, 1.0f);
    set_vector(&D_3E2D50, 5.0f, 5.0f, 5.0f, 1.0f);
    set_vector(&D_3E2E00, 30.0f, 0.0f, 30.0f, 1.0f);
    set_vector(&D_3E2E10, 40.0f, 0.0f, 40.0f, 1.0f);
    set_vector(&D_3E3090, 30.0f, 0.0f, 30.0f, 1.0f);
    set_vector(&D_3E30C0, 20.0f, 0.1f, 28.0f, 1.0f);
    set_vector(&D_3E3130, 20.0f, 0.0f, 20.0f, 1.0f);
    set_vector(&D_3E3160, 8.0f, 0.05f, 15.0f, 1.0f);
    set_vector(&D_3E3200, 34.0f, 0.0f, 34.0f, 1.0f);
    set_vector(&D_3E32A0, 40.0f, 0.0f, 40.0f, 1.0f);
    set_vector(&D_3E3310, 25.0f, 0.1f, 30.0f, 1.0f);
    set_vector(&D_3E3380, 37.0f, 0.2f, 42.0f, 1.0f);
    set_vector(&D_3E35D0, 40.0f, 0.0f, 40.0f, 1.0f);
}

/** @brief Fill the script command table. */
void func_003E5CB0()
{
    D_3E6720[0] = D_3DDB50[0].command;
    D_3E6720[1] = D_3DDB50[1].command;
    D_3E6720[2] = D_3DDB50[2].command;
    D_3E6720[3] = D_3DDB50[3].command;
    D_3E6720[4] = D_3DDB50[4].command;
    D_3E6720[5] = D_3DDB50[5].command;
    D_3E6720[6] = D_3DDB50[6].command;
    D_3E6720[7] = D_3DDB50[7].command;
    D_3E6720[8] = D_3DDB50[8].command;
    D_3E6720[9] = D_3DDB50[9].command;
    D_3E6720[10] = D_3DDB50[10].command;
    D_3E6720[11] = D_3DDB50[11].command;
    D_3E6720[12] = D_3DDB50[12].command;
    D_3E6720[13] = D_3DDB50[13].command;
    D_3E6720[14] = D_3DDB50[14].command;
    D_3E6720[15] = D_3DDB50[15].command;
    D_3E6720[16] = D_3DDB50[16].command;
    D_3E6720[17] = D_3DDB50[17].command;
    D_3E6720[18] = D_3DDB50[18].command;
    D_3E6720[19] = D_3DDB50[19].command;
    D_3E6720[20] = D_3DDB50[20].command;
    D_3E6720[21] = D_3DDB50[21].command;
    D_3E6720[22] = D_3DDB50[22].command;
    D_3E6720[23] = D_3DDB50[23].command;
    D_3E6720[24] = D_3DDB50[24].command;
    D_3E6720[25] = D_3DDB50[25].command;
    D_3E6720[26] = D_3DDB50[26].command;
    D_3E6720[27] = D_3DDB50[27].command;
    D_3E6720[28] = D_3DDB50[28].command;
}

/** @brief Fill the third group of size vectors. */
void func_003E62D0()
{
    set_vector(&g_fire_trail_size, 10.0f, 10.0f, 10.0f, 0.0f);
    set_vector(&g_fire_burst_size, 100.0f, 100.0f, 100.0f, 0.0f);
    set_vector(&g_thunder_trail_size, 40.0f, 40.0f, 40.0f, 0.0f);
    set_vector(&g_thunder_ground_size, 160.0f, 30.0f, 160.0f, 0.0f);
    set_vector(&g_ice_trail_size, 15.0f, 15.0f, 15.0f, 0.0f);
    set_vector(&g_ice_blast_size, 250.0f, 250.0f, 250.0f, 0.0f);
}
