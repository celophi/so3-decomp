#ifndef SO3_OVERLAYS_3454_00_OUTSIDE_FUNCTIONS_H
#define SO3_OVERLAYS_3454_00_OUTSIDE_FUNCTIONS_H

#include "types.h"
#include "overlays/boot/tracks.h"
#include "overlays/lib/battle_setup.h"
#include "overlays/lib/character_record.h"
#include "overlays/lib/model_entries.h"
#include "overlays/lib/experience_table.h"
#include "overlays/lib/shape.h"
#include "overlays/lib/sound_effects.h"
#include "sdk/main/libc_00137250.h"
#include "sdk/main/libc_0013CA60.h"

struct Battle27AE10Object2;
struct Battle2AEB40Object;
struct Battle3977D0Object;
struct Battle39AFD0Object;
class BattleBufferedModel;
struct Battle39EEB0Object;
struct Battle3A4380Object;
struct Battle3AAC80Object2;
struct Battle3B1520Object;
class BattlePolygonFilter;
class Battle3B3710Object4;
struct Battle3B60D0Object2;
class BattleGeneralAttack;
struct Battle3C9480Object4;
class BattleEffectBody;
class FieldVec4A;

void* construct_battle_model_object(void* object);

float cosf_guess(float value0);

float func_00141938(float value0);

void func_00142C10(s32 value0, void* object1);

s32 func_00142F10(s32 value0, void* object1, void* object2, s32 value3, s32 value4);

s32 func_00262480(s32 value0);

void* func_0027AE10(Battle27AE10Object2* self);

void* func_002AEB40(Battle2AEB40Object* self, s16 value);

void func_002DE170(void* object0);

s32 func_003744C0(s32 value0);

void* func_003977D0(Battle3977D0Object* self);

void* func_0039AFD0(Battle39AFD0Object* self);

void* func_0039EEB0(Battle39EEB0Object* self);

void* func_003A1AD0(BattleEffectBody* self);

void* func_003A4380(Battle3A4380Object* self);

void* func_003AAC80(Battle3AAC80Object2* self);

void* func_003B1520(Battle3B1520Object* self);

void func_003B2750(BattlePolygonFilter* self);

void* func_003B3430(void* object);

void func_003B3710(Battle3B3710Object4* self);

void* func_003B60D0(Battle3B60D0Object2* self);

void func_003C9480(Battle3C9480Object4* self);

s32 func_00402990(void* object0);

s32 func_004095C0(s32 value0, void* object1, void* object2, void* object3, void* object4, void* object5, void* object6, void* object7, void* object8, void* object9, void* object10);

void func_0043AEA0(void* object0, void* object1, float value2);

void func_0043AEC0(void* object0, void* object1, float value2);

float func_0043AEE0(void* object0, void* object1, float value2);

void func_0043AF60(void* object0, void* object1, float value2);

void func_00456D60(void* object0, void* object1);

s32 func_004650B0(void* object0, s32 value1);

void func_0046B620(void* object0);

s32 func_00473040(void* object0, void* object1);

void func_004793A0(void* object0);

void* func_004A85B0(void* object0);

void func_004A8E30(s32 value0, s32 value1);

void func_004ABA60(void* object0);

s32 func_004C6A40(void* object0);

float func_004CDA40(void* object0, void* object1);

float func_004CEFD0(void* object0, void* object1);

void func_004CFEE0(void* object0, float value1);

FieldVec4A func_004DA6F0(void* object0);

s32 func_004DAD90(void* object0);

u64 func_004DBCA0(void* object0, s32 value1);

void func_004E0FC0(void* object0);

s32 malloc_guess(s32 value0);

void operator delete[](void* object);

s32 sprintf(char* destination, const char* format, ...);

#endif
