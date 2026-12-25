#ifndef SO3_OVERLAYS_3454_00_EFFECTS_EFFECT_OWNER_H
#define SO3_OVERLAYS_3454_00_EFFECTS_EFFECT_OWNER_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"

struct Battle3B3DF0Object;
struct Battle3B4160Object;
struct Battle3B4160Object2;
struct Battle3B41F0Object2;
class Battle3B4460Object8;
class Battle3B46E0Object;
struct Battle3B4C50Object;
struct Battle3B4CF0Object2;
struct Battle3B5210Object;
struct Battle3B5900Object2;
struct Battle3B5A00Object;
struct Battle3B5AC0Object2;
struct Battle3B5BE0Object3;
struct Battle3B5CC0Object7;
struct Battle3B5E50Object;
struct Battle3B5EA0Object;
struct Battle3B5F70Object;
struct BattleModelSettingsData;
class FieldVec4A;

void show_hit_flash(Battle3B3DF0Object* self, const FieldVec4A* position);

/**
 * @brief Choose the sparks that the effect shows on a hit.
 * @param self Effect to work on.
 * @param kind Color in the low digit and size in the high digit. Zero shows nothing.
 * @param color Color for the custom kind, or null to keep it.
 */
void set_hit_flash(Battle3B4160Object* self, u8 kind, Battle3B4160Object2* color);

/**
 * @brief Hit an actor with the effect. The overrides only last for this hit.
 * @param self Effect to work on.
 * @param origin Position the hit comes from.
 * @param point Position of the contact.
 * @param hit_actor Actor that was hit.
 */
void hit_actor_with_effect(Battle3B41F0Object2* self, s32 origin, s32 point, s32 hit_actor);

/**
 * @brief Hit the actors of the target's side that touch a live particle of the effect.
 * @param self Effect to test.
 */
void test_particle_hits(Battle3B4460Object8* self);

/**
 * @brief Test the line that an effect moved along. In mode 1 the first thing touched counts, in mode 2 every actor on the line can be hit.
 * @param self Effect that stored the line.
 */
void trace_effect_line(Battle3B46E0Object* self);

/**
 * @brief Test the line of an effect with the stack on the scratchpad.
 * @param self Effect that stored the line.
 */
void trace_effect_line_on_scratchpad(void* self);

/**
 * @brief Test a line for hits and tell the effect what it touched.
 * @param self Effect to work on.
 * @param position Current position of the effect.
 * @param start Start of the line.
 * @param end End of the line.
 * @param target_flags What can be hit: actors, objects or the ground.
 * @param radius Radius around the line.
 */
void test_effect_line_hit(Battle3B4C50Object* self, void* position, void* start, void* end, u8 target_flags, float radius);

/**
 * @brief Find the first thing that the shape of an effect touches: an actor, the field shape, the ground, or the border of the field.
 * @param self Effect that stored the request. It receives the kind of the hit.
 */
void search_effect_hit(Battle3B4CF0Object2* self);

/**
 * @brief Look for a hit of an effect with the stack on the scratchpad.
 * @param self Effect that stored the request.
 */
void search_effect_hit_on_scratchpad(s32 self);

/**
 * @brief Find the first thing that the effect's shape touches.
 * @param self Effect to work on.
 * @param query Position, targets and shapes to test. It receives what was hit.
 * @return Zero for an actor, one for an object, two for the ground, three outside the field, or minus one for nothing.
 */
s32 find_effect_hit(Battle3B5210Object* self, void* query);

/**
 * @brief Test the shape of an effect and report what it touches. In mode 1 the first thing touched counts, in mode 2 every actor whose hit timer has run out.
 * @param effect Effect that stored the hit test.
 */
void apply_effect_hits(void* effect);

/**
 * @brief Test the shape of an effect with the stack on the scratchpad.
 * @param self Effect that stored the hit test.
 */
void apply_effect_hits_on_scratchpad(void* self);

/**
 * @brief Get the scale that makes an effect fit its target.
 * @param self Effect to work on.
 * @param scale Receives the scale.
 * @param mode Zero to fit the larger of width and height, one to do the same with a smaller width, two to scale both on their own.
 */
void get_target_scale(Battle3B5900Object2* self, FieldVec4A* scale, s32 mode);

/**
 * @brief Find a sound entry of the effect that is empty or has stopped.
 * @param self Effect to work on.
 * @return Index of the entry, or minus one if all are playing.
 */
s32 find_free_sound_slot(Battle3B5A00Object* self);

/**
 * @brief Make room for the sounds of the effect.
 * @param self Effect to work on.
 * @param count Number of sounds that can play at once.
 * @return Whether the memory could be reserved.
 */
s32 allocate_sound_slots(Battle3B5AC0Object2* self, s32 count);

/**
 * @brief Get the position of one of the effect's emitters.
 * @param self Effect to work on.
 * @param position Receives the position.
 * @param index Emitter.
 * @return Whether the emitter exists.
 */
u8 get_emitter_position(Battle3B5BE0Object3* self, FieldVec4A* position, u8 index);

/**
 * @brief Get one of the effect's emitters.
 * @param owner Effect that owns the emitters.
 * @param index Emitter.
 * @return The emitter, or zero.
 */
u32 get_effect_emitter(u8* owner, u8 index);

/**
 * @brief Report whether any emitter of the effect still shows particles.
 * @param self Effect to work on.
 * @return One if a particle is alive, zero otherwise.
 */
u8 has_live_particles(Battle3B5CC0Object7* self);

/**
 * @brief Stop the effect's emitters. Particles that are alive stay.
 * @param owner Effect that owns the emitters.
 */
void stop_effect_emitters(void* owner);

/**
 * @brief Set how long an effect cannot hit an actor again.
 * @param self Effect to change.
 * @param actor Actor to protect.
 * @param time Time in ticks.
 */
void set_effect_hit_timer(Battle3B5E50Object* self, void* actor, float time);

/**
 * @brief Stop the sequencer and all sounds of an effect.
 * @param self Effect to silence.
 */
void stop_effect_sounds(Battle3B5EA0Object* self);

void* func_003B5F70(Battle3B5F70Object* self, s16 flags);

/**
 * @brief Hand the effect back to the effect manager, or delete it if it was never added. Only the first call does something.
 * @param self Effect to work on.
 */
void release_effect(BattleModelSettingsData* self);

#endif
