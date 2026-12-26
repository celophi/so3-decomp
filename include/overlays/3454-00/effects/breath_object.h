#ifndef SO3_OVERLAYS_3454_00_EFFECTS_BREATH_OBJECT_H
#define SO3_OVERLAYS_3454_00_EFFECTS_BREATH_OBJECT_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_emitters.h"

class Battle3ACD10Object2;

class Battle3B6750Object3;
class BattleBreathGrid;
class BattleBreathObject;
class BattleSequencer;
class FieldVec4A;
class BattleBreathObject;
struct Battle3B7850Object2;
struct Battle3B79D0Object4;
struct Battle3B91A0Object2;

/** Object that battle_create_breath creates and registers, with vtable D_16F680. */
class BattleBreathObject : public BattleTimedEmitter, public BattleImageModelOwner
{
public:
    BattleBreathObject()
    {
        node = 0;
        sequencer = 0;
        light = 0;
        is_ending = 0;
        unk5d = 0;
    }

    virtual ~BattleBreathObject();

    /** @brief Advance the object. */
    virtual void update();

    virtual s32 create_model(const void* settings);

    virtual void set_default_settings(void* settings);

    virtual void emit();

    virtual bool has_finished();

    virtual void stop();

    /**
     * @brief Start a sequence at the node the breath comes from.
     * @param data Sequence data.
     */
    void start_breath_sequencer(void* data);

    BattleSequencer* sequencer;
    Battle3ACD10Object2* node;
    Battle3B6750Object3* light;
    float unk4c;
    float unk50;
    float unk54;
    float unk58;
    u8 unk5c;
    s8 unk5d;
    u8 unk5e[0x2];
};

BattleBreathObject* battle_create_breath(void* owner, void* settings, s32 node, u8 start_mode, u16 uses_vertical_axis, float distance);

/**
 * @brief Mark the targets that the breath may hit in this frame.
 * @param self Breath grid with the targets.
 * @return One when there is such a target.
 */
u8 choose_breath_victims(Battle3B7850Object2* self);

/**
 * @brief Collect the actors of a side as targets of the breath.
 * @param self Breath grid that keeps the targets.
 * @param side Side to hit, seen from the attacker.
 */
void collect_breath_targets(Battle3B79D0Object4* self, u8 side);

/**
 * @brief Find the time a breath needs to reach its length. The particles start to fade then.
 * @param self Grid that receives the time.
 * @param speed Horizontal and vertical speed, followed by their change per tick.
 * @param direction Direction of the breath.
 * @param reach Length of the breath.
 */
void calculate_breath_fade_start(BattleBreathGrid* self, const FieldVec4A* speed, const FieldVec4A* direction, float reach);

/**
 * @brief Emit the breath particles that are due in this frame. Only every few of them can hit, which keeps the hit test cheap.
 * @param self Breath model that emits.
 */
void emit_breath_particles(Battle3B91A0Object2* self);

/**
 * @brief Emit breath particles with the stack on the scratchpad.
 * @param self Breath model that emits.
 */
void emit_breath_on_scratchpad(void* self);

#endif
