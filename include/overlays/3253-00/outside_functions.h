#ifndef SO3_OVERLAYS_3253_00_OUTSIDE_FUNCTIONS_H
#define SO3_OVERLAYS_3253_00_OUTSIDE_FUNCTIONS_H

#include "types.h"
#include "overlays/boot/tracks.h"
#include "overlays/lib/battle_setup.h"
#include "overlays/lib/character_record.h"
#include "overlays/lib/model_entries.h"
#include "sdk/main/libc_00137250.h"
#include "sdk/main/libc_0013CA60.h"

class BattleActor;
struct Battle27AE10Object2;
struct Battle2AEB40Object;
struct Battle3977D0Object;
struct Battle39AFD0Object;
struct Battle39EEB0Object;
struct Battle3A4380Object;
struct Battle3AAC80Object2;
struct Battle3B1520Object;
struct Battle3B60D0Object2;
struct Battle3C9480Object4;
class BattleEffectBody;
class FieldVec4A;

void* construct_battle_model_object(void* object);

void* construct_battle_effect_body(void* object);

float cosf_guess(float value0);

float func_00132768(float value0);

void func_00146E80(s32 value0, void* object1);

s32 func_00147180(s32 value0, void* object1, void* object2, s32 value3, s32 value4);

s32 func_00269040(s32 value0);

void* func_002826F0(Battle27AE10Object2* self);

void* func_002B39A0(Battle2AEB40Object* self, s16 value);

void func_002C5FA0(void* object0);

s32 func_00367820(s32 value0);

void* func_00390FF0(Battle3977D0Object* self);

void* func_00394840(Battle39AFD0Object* self);

void* func_003987E0(Battle39EEB0Object* self);

void* func_0039B6A0(BattleEffectBody* self);

void* func_0039E420(Battle3A4380Object* self);

void* func_003A5A30(Battle3AAC80Object2* self);

void* func_003ABF00(Battle3B1520Object* self);

void* func_003AE200(void* object);

void* func_003B0FE0(Battle3B60D0Object2* self);

void func_003C4A60(Battle3C9480Object4* self);

s32 func_00403060(void* object0);

/**
 * @brief Return the costs of an ability; see lib_get_ability_costs in lib/character.h.
 *
 * This version of the library doesn't take the character record.
 */
bool lib_get_ability_costs(s32 ability, void* detail, s32* minor_mp_cost, s32* minor_hp_cost, s32* cp_cost, s32* minor_fury_cost,
                           s32* major_damage_scale, s32* major_fury_cost, s32* major_mp_cost, s32* major_hp_cost);

/**
 * @brief Return the data of a spell, with its power for a character; see lib_get_spell_power in lib/character.h.
 *
 * The library of this build doesn't return the MP damage.
 *
 * @param spell Spell; see BattleSpell.
 * @param mode 1 in battle, 0 for the weaker use in the menu.
 * @param level Level of the spell.
 * @param record Character that casts it, or null.
 * @param power Receives the HP damage or the healing, or null.
 * @param shape Receives 0 for one target, 1 for a whole side and another number for the area around the character, or null.
 * @param side Receives 0 if it is for the own side and another number if it is for the enemies, or null.
 * @param elements Receives the element flags, or null.
 * @param range Receives the range, or null.
 * @param cast_time Receives the time it takes to cast, or null.
 * @return 1 when the spell can be used in this mode, otherwise 0.
 */
s32 lib_get_spell_power(s32 spell, s32 mode, s32 level, const LibCharacterRecord* record, s32* power, s32* shape, s32* side, u32* elements, float* range,
                        s32* cast_time);

void func_0043AEA0(void* object0, void* object1, float value2);

void func_0043AEC0(void* object0, void* object1, float value2);

void set_cylinder_emission(void* object0, void* object1, float value2);

void set_sphere_shell_emission(void* object0, void* object1, float value2);

void set_sphere_emission(void* object0, void* object1, float value2);

void func_00456D60(void* object0, void* object1);

s32 func_004650B0(void* object0, s32 value1);

void func_00466BE0(void* object0);

void func_004A72F0(void* object0);

void* func_004D6E90(void* object0);

void func_00478A00(s32 value0, s32 value1);

void func_0047B8A0(void* object0);

float func_004CEFD0(void* object0, void* object1);

void func_004CFEE0(void* object0, float value1);

FieldVec4A func_004DA6F0(void* object0);

s32 func_004DD1F0(void* object0);

u64 func_004DBCA0(void* object0, s32 value1);

void func_004F0E30(void* object0);

void apply_effect_hit(BattleActor* self, BattleActor* target, s32 hp_damage, s32 mp_damage, FieldVec4A* origin, void* hit, s32 element);

void lose_hp(BattleActor* self, s32 amount, s32 shows_number);

void lose_mp(BattleActor* self, s32 amount, s32 shows_number);

s32 malloc_guess(s32 value0);

void operator delete[](void* object);

s32 sprintf(char* destination, const char* format, ...);

#endif
