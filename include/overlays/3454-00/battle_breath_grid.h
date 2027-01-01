#ifndef SO3_OVERLAYS_3454_00_BATTLE_BREATH_GRID_H
#define SO3_OVERLAYS_3454_00_BATTLE_BREATH_GRID_H

#include "types.h"
#include "overlays/3454-00/battle_particle_grid.h"
#include "overlays/3454-00/battle_trophies.h"

class BattleActor;

/** Range of images that a particle picks one from. */
struct BattleBreathImageRange
{
    u8 first;
    u8 count;
};

/** Images of the breath particles in their three phases. */
struct BattleBreathImages
{
    float second_time;
    float third_time;
    BattleBreathImageRange first;
    BattleBreathImageRange second;
    BattleBreathImageRange third;
    u16 unk0e;
};

/**
 * Settings that a breath creates its model, its particle grid and its light from. The x and y of a motion are the speed
 * along the breath and its vertical part, and z and w their change per frame. In the second and the third motion and
 * color, the last component is the age at which they begin.
 */
struct BattleBreathSettings
{
    FieldVec4A position;
    FieldVec4A direction;
    FieldVec4A hit_center;
    FieldVec4A motion;
    FieldVec4A second_motion;
    FieldVec4A third_motion;
    FieldVec4A first_color;
    FieldVec4A second_color;
    FieldVec4A third_color;
    BattleBreathImages images;
    float start_size;
    float start_size_rate;
    float middle_size;
    float middle_size_time;
    float end_size;
    float end_size_time;
    s32 image_file;
    s32 image_index;
    s32 emission_flags;
    float emission_rate;
    float offscreen_emission_rate;
    float interval;
    s32 blend_mode;
    float start_radius;
    s32 end_mode;
    float end_limit;
    float length;
    float spread;
    float speed_spread;
    float ground_distance;
    float spin_speed;
    float spin_spread;
    float size_spread;
    float angle_range;
    float opacity;
    float fade_in_time;
    float fade_out_time;
    float fade_start;
    s32 particle_count;
    float hit_reach;
    float hit_interval;
    s32 particles_per_hit;
    float hit_radius;
    BattleActor* attacker;
    s32 attack_kind;
    s32 attack_index;
    u8 target_side;
    u8 bounce_mode;
    u8 unk132;
    u8 unk133[0x7];
    u8 has_light;
    u8 light_place;
    float light_intensity;
    float light_fade_in_time;
    float light_fade_out_time;
    float light_range;
    float light_distance;
    FieldVec4A light_color;
};

/** Particle of a breath, with vtable D_16CD28. */
class BattleBreathCell : public BattleParticleCell, public LibSpriteMotion
{
public:
    enum
    {
        FEATURES = 35
    };

    BattleBreathCell();

    virtual ~BattleBreathCell();

    /** @brief Start with the age, the turn and all phases cleared. */
    void reset()
    {
        age = 0;
        earlier_age = 0;
        clear_vector((LibVector4*)&drawn_shape);
        size_scale = 1.0f;
        motion_phase = 0;
        size_phase = 0;
        color_phase = 0;
        fade_phase = 0;
        image_phase = 0;
        can_hit = 0;
        is_drawn = 1;
    }

    /**
     * @brief Let the particle hit actors.
     * @param radius Radius of the hit.
     */
    void set_hit(float radius)
    {
        hit_radius = radius;
        can_hit = 1;
    }

    /**
     * @brief Set how the color of the particle changes.
     * @param phase First color phase.
     */
    void set_color_phase(u8 phase)
    {
        color_phase = phase;
    }

    /**
     * @brief Turn the sprite of the particle.
     * @param angle Angle.
     */
    void set_angle(float angle)
    {
        drawn_shape.sprite.rotation = angle;
    }

    FieldVec4A direction;
    FieldVec4A motion;
    LibParticleShape drawn_shape;
    float size_scale;
    float spin_speed;
    float hit_radius;
    u8 motion_phase;
    u8 size_phase;
    u8 color_phase;
    u8 fade_phase;
    u8 image_phase;
    u8 can_hit;
    u8 unkb2[0xE];
};

/** Actor that a breath can hit. */
struct BattleBreathTarget
{
    BattleActor* actor;
    float time_left;
    u8 can_be_hit;
    u8 unk09[0x3];
};

/** Grid of breath particles that also hits the actors in its way, with vtable D_16F6D0 in main data. */
class BattleBreathGrid : public BattleAnimatedParticleGrid<BattleBreathCell>
{
public:
    BattleBreathGrid()
    {
        track_bounds = 1;
        hits_targets = 0;
        has_hit_reach = 1;
        counts_misses = 0;
    }

    virtual ~BattleBreathGrid();

    virtual void begin_pass(LibTransform* model);

    virtual void advance_sprites(s32 capacity, void* output, bool keep_trail_shape);

    virtual s32 fill_batch(s32 capacity, void* output);

    /**
     * @brief Tell that the grid is built again every frame.
     * @return Always true.
     */
    virtual bool rebuilds_every_frame()
    {
        return true;
    }

    /**
     * @brief Tell which features the cells have.
     * @return Feature bits.
     */
    virtual u32 feature_mask()
    {
        return 3;
    }

    virtual void resize(s32 new_cell_count, s32 new_columns);

    u8 choose_victims();

    void collect_targets(u8 side);

    void calculate_fade_start(const FieldVec4A* speed, const FieldVec4A* direction, float reach);

    /**
     * @brief Let the breath hit actors.
     * @param center Center of the area the breath hits in.
     * @param reach Radius of the area, negative to hit at any distance.
     * @param interval Number of frames until an actor can be hit again.
     */
    void set_hit_area(const FieldVec4A& center, float reach, float interval)
    {
        hit_center = center;
        hit_reach = reach;
        hit_interval = interval;

        if (reach != 0.0f)
        {
            hits_targets = 1;

            if (reach < 0.0f)
            {
                has_hit_reach = 0;
            }
        }
    }

    /**
     * @brief Set the attack that the breath hits with.
     * @param new_attacker Attacking character.
     * @param kind Kind of attack, negative for an anti-attack aura.
     * @param index Attack, or the skill code for kind 0.
     */
    void set_attack(BattleActor* new_attacker, s32 kind, s32 index)
    {
        attacker = new_attacker;
        attack_kind = kind;
        attack_index = index;
    }

    /**
     * @brief Set the damage that the breath of an anti-attack aura answers.
     * @param new_hp_damage HP damage.
     * @param new_mp_damage MP damage.
     */
    void set_aura_damage(s32 new_hp_damage, s32 new_mp_damage)
    {
        hp_damage = new_hp_damage;
        mp_damage = new_mp_damage;
    }

    /**
     * @brief Set how the opacity of the particles changes.
     * @param new_opacity Largest opacity.
     * @param fade_in_time Number of frames of the fade in.
     * @param fade_out_time Number of frames of the fade out.
     */
    void set_opacity(float new_opacity, float fade_in_time, float fade_out_time)
    {
        opacity = new_opacity;
        fade_in_rate = new_opacity / fade_in_time;
        fade_out_rate = new_opacity / fade_out_time;
    }

    FieldVec4A hit_center;
    FieldVec4A second_motion;
    FieldVec4A third_motion;
    FieldVec4A first_color;
    FieldVec4A second_color;
    FieldVec4A third_color;
    float start_size;
    float start_size_rate;
    float middle_size;
    float middle_size_time;
    float end_size;
    float end_size_rate;
    BattleBreathImages images;
    float ground_distance;
    float opacity;
    float fade_in_rate;
    float fade_out_rate;
    float fade_start;
    float hit_reach;
    float hit_interval;
    BattleActor* attacker;
    s32 attack_kind;
    s32 attack_index;
    s32 hp_damage;
    s32 mp_damage;
    BattleBreathTarget targets[8];
    u8 target_count;
    u8 hits_targets;
    u8 has_hit_reach;
    u8 bounce_mode;
    u8 counts_misses;
    u8 has_hit;
    u8 unk17e[0x2];
};

#endif
