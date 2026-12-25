#ifndef SO3_OVERLAYS_3454_00_TEXT_00370690_H
#define SO3_OVERLAYS_3454_00_TEXT_00370690_H

#include "types.h"

class BattleClass16AF50;
class BattleClass167290;
class BattleClass16A380;
class BattleClass167EA0;
class BattleClass163840;
class BattleClass165FA0;
class BattleClass1692E0;

void func_00375280(u8* receiver, void* value1, void* value2, void* value3);

/** Forward the receiver to the corresponding shared animation helper. */
void func_00370920(BattleClass163840* self);

void func_00370940(BattleClass163840* self);

void func_003730D0(BattleClass1692E0* self);

void func_003730F0(BattleClass1692E0* self);

void func_00373110(BattleClass1692E0* self);

/** Call the selected helper when the float at receiver offset 0x6A8 is zero. */
void func_00371850(BattleClass165FA0* self);

void func_00371890(BattleClass165FA0* self, s32 value, s32 value2);

void func_003720C0(BattleClass167290* self);

void func_00372730(BattleClass167EA0* self);

void func_00372770(BattleClass167EA0* self, s32 value, s32 value2);

void func_00373830(BattleClass16A380* self);

/** Return zero unless the float at 0x6A8 is zero, then return the helper result. */
s32 func_003718D0(BattleClass165FA0* self);

s32 func_00372150(BattleClass167290* self);

s32 func_003727B0(BattleClass167EA0* self);

s32 func_003738D0(BattleClass16A380* self);

/** Initialize the receiver's child object when its counter is zero. */
void func_00370A50(void* object);

/** Set the receiver word at offset 0x2F9C to one. */
void func_00373DC0(BattleClass16AF50* self);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00370A40(void* object);

#endif
