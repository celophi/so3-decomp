#ifndef SO3_OVERLAYS_3454_00_EFFECTS_GUTSGUARDEFFECT_H
#define SO3_OVERLAYS_3454_00_EFFECTS_GUTSGUARDEFFECT_H

#include "types.h"
#include "overlays/3454-00/battle_emitters.h"

class BattleActor;
class BattleCounterAura;
class BattleGutsGuardModel;
class BattleRootParticle;
class FieldVec4A;

/** Cell at the edge of a spreading glow, and the direction it spreads in. */
struct BattleGlowEdgeCell
{
    BattleGlowEdgeCell()
    {
        previous = 0;
        next = 0;
    }

    BattleGlowEdgeCell* previous;
    BattleGlowEdgeCell* next;
    u8 sector;
    u8 cell;
    u8 heading;
};

/** Glow that spreads over the guard sphere from the cell that was hit, with vtable D_16EDA8 in main data. */
class BattleGuardGlow
{
public:
    enum
    {
        SECTOR_COUNT = 3,
        CELL_COUNT = 32
    };

    BattleGuardGlow* previous;
    BattleGuardGlow* next;
    BattleGutsGuardModel* sphere;
    BattleGlowEdgeCell* edge;
    u8 is_reached[SECTOR_COUNT][CELL_COUNT];
    float time;
    u8 step;
    u8 is_breaking;

    BattleGuardGlow();

    virtual ~BattleGuardGlow();

    /**
     * @brief Light the cell where the glow starts.
     * @param sector Sector of the cell.
     * @param cell Number of the cell in its sector.
     */
    void light_first_cell(u8 sector, u8 cell);

    /**
     * @brief Spread the glow to the neighbors of its edge every few ticks.
     * @return Whether the glow has ended.
     */
    bool spread();
};

/** Attack that the anti-attack aura has to answer. */
struct BattleAuraRequest
{
    /**
     * @brief Fill in the request; damage below zero counts as none.
     * @param new_position Place on the sphere that was hit.
     * @param new_attacker Actor to answer.
     * @param new_direction_index Direction of that place, in g_guard_cell_directions.
     * @param new_hp_damage HP damage of the attack.
     * @param new_mp_damage MP damage of the attack.
     */
    void set(const FieldVec4A& new_position, BattleActor* new_attacker, s32 new_direction_index, s32 new_hp_damage, s32 new_mp_damage)
    {
        position = new_position;
        attacker = new_attacker;
        direction_index = new_direction_index;

        if (new_hp_damage < 0)
        {
            new_hp_damage = 0;
        }

        if (new_mp_damage < 0)
        {
            new_mp_damage = 0;
        }

        hp_damage = new_hp_damage;
        mp_damage = new_mp_damage;
    }

    FieldVec4A position;
    BattleActor* attacker;
    s32 direction_index;
    s32 hp_damage;
    s32 mp_damage;
};

/** Shoots the flying shots of an anti-attack aura on its first update and ends, with vtable D_16ED80 in main data. */
class BattleCounterAuraMaker : public BattlePooledEffect
{
public:
    enum
    {
        MAX_SHOTS = 4,
        MAX_TARGETS = 8
    };

    BattleCounterAuraMaker()
    {
    }

    virtual ~BattleCounterAuraMaker();

    virtual void update();

    virtual s32 create();

    /**
     * @brief Set the damage that the aura answers.
     * @param new_hp_damage HP damage.
     * @param new_mp_damage MP damage.
     */
    void set_damage(s32 new_hp_damage, s32 new_mp_damage)
    {
        hp_damage = new_hp_damage;
        mp_damage = new_mp_damage;
    }

    /**
     * @brief Pick one of the possible targets at random.
     * @return The target.
     */
    BattleActor* pick_target();

    /**
     * @brief Shoot one shot.
     * @param index Number of the shot.
     * @param user Actor with the aura.
     * @param target Actor to shoot at, or null to pick one.
     * @param particles Particles that the shot leaves behind, or null.
     * @param position Where the shot starts.
     * @param direction Direction of the shot.
     * @param model_data Model file.
     * @param animation_data Animation file.
     * @param shape_data Shape file; every shot gets its own copy.
     * @param shape_size Size of the shape file in bytes.
     * @return The shot, or null.
     */
    BattleCounterAura* create_shot(s32 index, BattleActor* user, BattleActor* target, BattleRootParticle* particles, const FieldVec4A* position,
                                   const FieldVec4A* direction, s32 model_data, s32 animation_data, s32 shape_data, s32 shape_size);

    /**
     * @brief Create the ring that grows where the shots start.
     * @param position Middle of the ring.
     * @param direction Direction the ring faces.
     */
    void create_ring(const FieldVec4A* position, const FieldVec4A* direction);

    FieldVec4A position;
    FieldVec4A direction;
    BattleActor* actor;
    BattleActor* target;
    s32 shot_count;
    s32 aura_kind;
    s32 ring_palette;
    s32 sound;
    s32 hp_damage;
    s32 mp_damage;
    u8 target_slots[MAX_TARGETS];
    u8 target_count;
};

/** Guard of an actor with full fury: the sphere, its glows and the anti-attack aura, with vtable D_16EDC0 in main data. */
class BattleGutsGuard : public BattlePooledEffect
{
public:
    enum HitKind
    {
        HIT_GUARDED = 1,
        HIT_BREAKS_GUARD = 2
    };

    BattleGutsGuard(BattleActor* owner);

    virtual ~BattleGutsGuard();

    /** Run the attacker timers, the glows and a waiting aura. */
    virtual void update();

    /** Create the sphere of the actor. */
    virtual s32 create();

    /**
     * @brief Light the sphere where a hit landed, and let the aura answer a guarded hit.
     * @param hit_point Where the hit landed.
     * @param attacker Actor that attacked.
     * @param hit_kind One of HitKind.
     * @param hp_damage HP damage of the attack.
     * @param mp_damage MP damage of the attack.
     */
    void show_hit(const FieldVec4A* hit_point, BattleActor* attacker, u8 hit_kind, s32 hp_damage, s32 mp_damage);

    /** @brief Start the anti-attack aura that the actor has set. */
    void start_aura();

    /** @brief Answer with the ring wave: waves around the actor and a breath that rises from it. */
    void start_ring_wave();

    /**
     * @brief Answer with the star guard, a short breath.
     * @param position Where the breath starts.
     * @param direction Direction of the breath.
     */
    void shoot_star_guard(const FieldVec4A* position, const FieldVec4A* direction);

#ifndef SO3_BATTLE_3253
    float attacker_timers[11];
#endif
    BattleGuardGlow* glows;
    BattleActor* actor;
    BattleGutsGuardModel* sphere;
    s32 sphere_slot;
    BattleAuraRequest request;
    float center_height;
    float aura_delay;
    float aura_time;
    u8 is_aura_waiting;
    u8 unk9d[0x3];
};

#endif
