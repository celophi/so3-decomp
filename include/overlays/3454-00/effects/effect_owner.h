#ifndef SO3_OVERLAYS_3454_00_EFFECTS_EFFECT_OWNER_H
#define SO3_OVERLAYS_3454_00_EFFECTS_EFFECT_OWNER_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"

class BattleEffectOwner;
struct Battle3B4160Object2;
class BattleEffectOwner;

class Battle3B4460Object8;
class Battle3B46E0Object;
class BattleEffectOwner;
class BattleEffectOwner;
class BattleEffectOwner;
struct Battle3B5F70Object;
struct BattleModelSettingsData;
class FieldVec4A;

/**
 * @brief Remember a sound that an effect plays.
 * @param effect Effect that plays it.
 * @param index Entry of its sound list.
 * @param sound Handle of the sound.
 */
static inline void set_effect_sound(BattleEffectOwner& effect, s32 index, s32 sound)
{
    if (effect.sounds != 0)
    {
#ifdef SO3_BATTLE_3253
        if (index >= effect.sound_count)
        {
            debug_report_error(286, g_base_polygon_object_h_name, 0x18A9F, 0, 0, 0, 0);
        }

#endif
        ((s32*)effect.sounds)[index] = sound;
    }
}

/**
 * @brief Choose the sparks that the effect shows on a hit.
 * @param self Effect to work on.
 * @param kind Color in the low digit and size in the high digit. Zero shows nothing.
 * @param color Color for the custom kind, or null to keep it.
 */
void set_hit_flash(BattleEffectOwner* self, u8 kind, Battle3B4160Object2* color);

/**
 * @brief Hit an actor with the effect. The overrides only last for this hit.
 * @param self Effect to work on.
 * @param origin Position the hit comes from.
 * @param point Position of the contact.
 * @param hit_actor Actor that was hit.
 */
void hit_actor_with_effect(BattleEffectOwner* self, s32 origin, s32 point, s32 hit_actor);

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
void test_effect_line_hit(BattleEffectOwner* self, void* position, void* start, void* end, u8 target_flags, float radius);

/**
 * @brief Find the first thing that the shape of an effect touches: an actor, the field shape, the ground, or the border of the field.
 * @param self Effect that stored the request. It receives the kind of the hit.
 */
void search_effect_hit(BattleEffectOwner* self);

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
s32 find_effect_hit(BattleEffectOwner* self, void* query);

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
 * @brief Get the position of one of the effect's emitters.
 * @param self Effect to work on.
 * @param position Receives the position.
 * @param index Emitter.
 * @return Whether the emitter exists.
 */
u8 get_emitter_position(BattleEffectOwner* self, FieldVec4A* position, u8 index);

/**
 * @brief Get one of the effect's emitters.
 * @param owner Effect that owns the emitters.
 * @param index Emitter.
 * @return The emitter, or zero.
 */
u32 get_effect_emitter(u8* owner, u8 index);

/**
 * @brief Stop the effect's emitters. Particles that are alive stay.
 * @param owner Effect that owns the emitters.
 */
void stop_effect_emitters(void* owner);

void* func_003B5F70(Battle3B5F70Object* self, s16 flags);

/**
 * @brief Hand the effect back to the effect manager, or delete it if it was never added. Only the first call does something.
 * @param self Effect to work on.
 */
void release_effect(BattleModelSettingsData* self);

#endif
