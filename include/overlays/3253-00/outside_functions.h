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
class BattleEffect;
class Battle3B3710Object4;
struct Battle3B60D0Object2;
struct Battle3C9480Object4;
class BattleEffectBody;
class FieldVec4A;

void* construct_battle_model_object(void* object);

void* construct_battle_effect_body(void* object);

float cosf_guess(float value0);

s32 func_001012D0(s32 value0);

void func_001134C0(s32 value0);

s32 func_001135B0(s32 value0, s32 value1);

s32 func_00113710(s32 value0, s32 value1);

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

void func_003AD2A0(BattleEffect* self);

void* func_003AE200(void* object);

void func_003AE4E0(Battle3B3710Object4* self);

void* func_003B0FE0(Battle3B60D0Object2* self);

void func_003C4A60(Battle3C9480Object4* self);

void func_00410B20(void* object0);

void func_003F9EF0(const void* object0, const void* object1, void* object2, s32 value3);

s32 func_00403060(void* object0);

s32 func_004095C0(s32 value0, void* object1, void* object2, void* object3, void* object4, void* object5, void* object6, void* object7, void* object8, void* object9, void* object10);

s32 func_004095C0(s32 value0, void* object1, void* object2, void* object3, void* object4, void* object5, void* object6, void* object7, void* object8, void* object9);

void func_0042EFB0(void* object0, s16 value1);

s32 func_004190C0(void* object0);

s32 func_00419230(void* object0);

void func_004193C0(void* object0);

void func_00419550(void* object0, s32 value1, s32 value2, s32 value3);

void func_00420B60(void* object0, u32 value1);

void func_0043AEA0(void* object0, void* object1, float value2);

void func_0043AEC0(void* object0, void* object1, float value2);

float func_0043AEE0(void* object0, void* object1, float value2);

void func_0043AF60(void* object0, void* object1, float value2);

u8 func_0046A590(void* object0, s32 value1, s32 value2, s32 value3, s32 value4);

void func_00456D60(void* object0, void* object1);

s32 func_0046BF80(void* object0, s32 value1, s32 value2);

u8 func_00471170(void* object0, void* object1, void* object2, void* object3, float value4);

float func_004711A0(void* object0, void* object1, void* object2);

s32 func_004713A0(void* object0);

s32 func_004650B0(void* object0, s32 value1);

void func_00466A40(void* object0, void* object1);

void func_00466BE0(void* object0);

float func_0049FD50(void* object0, s32 value1);

void func_0049FF00(void* object0, s32 value1);

s32 func_00473040(void* object0, void* object1);

s32 func_004A0D10(void* object0, void* object1);

s32 func_004A0FC0(s32 value0, void* object1);

u8 func_004A17F0(void* object0, void* object1, void* object2, void* object3, void* object4, void* object5, u8 value6);

void func_004A72F0(void* object0);

void func_004D5890(void* object0);

void* func_004D6E90(void* object0);

void func_00478A00(s32 value0, s32 value1);

void func_0047B8A0(void* object0);

void func_0048DBF0(s32 value0);

void func_0048DD00(void* object0);

u8 func_002B5070(void* object0, void* object1);

s32 func_004C6A40(void* object0);

float func_004E6BC0(void* value0, float value1);

float func_004E6EF0(float value0);

float func_004E70B0(float value0);

void func_004E7670(void* object0, void* object1, float value2);

float func_004E7DC0(void* object0, void* object1, void* object2, float value3);

float func_004E8230(void* object0, void* object1);

float func_004CDA40(void* object0, void* object1);

FieldVec4A func_004E9500(void* object0, void* object1);

void func_004E9850(void* object0, void* object1, float value2);

float func_004CEFD0(void* object0, void* object1);

void func_004CFEE0(void* object0, float value1);

FieldVec4A func_004DA6F0(void* object0);

s32 func_004DD1F0(void* object0);

u64 func_004DBCA0(void* object0, s32 value1);

void func_004F0E30(void* object0);

void apply_effect_hit(BattleActor* self, BattleActor* target, s32 hp_damage, s32 mp_damage, FieldVec4A* origin, void* hit, s32 element);

void lose_hp(BattleActor* self, s32 amount, s32 shows_number);

void lose_mp(BattleActor* self, s32 amount, s32 shows_number);

u32 func_4A1120(u32 value, const void* data);

s32 malloc_guess(s32 value0);

void operator delete[](void* object);

s32 sprintf(char* destination, const char* format, ...);

#endif
