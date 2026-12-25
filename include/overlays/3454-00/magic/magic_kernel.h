#ifndef SO3_OVERLAYS_3454_00_MAGIC_MAGIC_KERNEL_H
#define SO3_OVERLAYS_3454_00_MAGIC_MAGIC_KERNEL_H

#include "types.h"

struct Battle380250Object4;
struct Battle3806E0Object;
struct Battle380700Object;
struct Battle3808A0Object;
struct Battle3808A0Object3;
struct Battle380960Object;
class BattleThunderFlareEffect;

/**
 * @brief Play the voice of the caster during a spell: choose one of the clips in the file, wait for its time, play it and wait for its end.
 * @param self Spell script.
 */
void update_magic_voice(Battle380250Object4* self);

/**
 * @brief Mark the spell as ended and forget its file index.
 * @param self Spell script.
 */
void end_magic_script(Battle3806E0Object* self);

/**
 * @brief Give the script the file of its spell and list the voice clips in it with their delays.
 * @param self Spell script.
 * @param file File of the spell.
 * @param is_borrowed Nonzero if somebody else frees the file.
 * @return One if the file could be used, zero otherwise.
 */
s32 set_magic_script_file(Battle380700Object* self, void* file, s32 is_borrowed);

/**
 * @brief Set the targets of a spell.
 * @param self Script of the spell.
 * @param count Number of targets. Only the first eleven are used.
 * @param targets Actors to aim at.
 */
void set_script_targets(Battle3808A0Object3* self, s32 count, Battle3808A0Object* targets);

/**
 * @brief Release the effects of the script and set every value back for the next spell.
 * @param self Spell script.
 */
void reset_magic_script(Battle380960Object* self);

/**
 * @brief Empty the effect list of the script.
 * @param self Spell script.
 * @param releases_effects Nonzero to release the effects first, zero to only clear the list.
 */
void release_script_effects(BattleThunderFlareEffect* self, s32 releases_effects);

void* func_00380E40(Battle380960Object* self);

#endif
