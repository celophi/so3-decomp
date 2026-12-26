#ifndef SO3_OVERLAYS_3454_00_BATTLE_MODELS_H
#define SO3_OVERLAYS_3454_00_BATTLE_MODELS_H

#include "types.h"
#include "overlays/3454-00/battle_vectors.h"
#include "overlays/3454-00/battle_model_vector.h"
#include "overlays/3454-00/battle_spark_settings.h"
#include "overlays/3454-00/battle_tail_line.h"
#include "overlays/3454-00/battle_model_settings.h"
#include "overlays/3454-00/battle_vu0.h"
#include "overlays/lib/emission.h"
#include "overlays/lib/image_model.h"
#include "overlays/lib/model.h"
#include "overlays/lib/render_buffer.h"
#include "sdk/main/libkernl_00121940.h"

class BattleActor;
struct Battle3A3620Object;

/** Image model whose update can be suspended, with vtable D_15D3E0 in main data. */
class BattleMaskedImageModel : public LibImageModel
{
public:
    virtual ~BattleMaskedImageModel();

    /** @brief Advance the model when unk02 is clear apart from the bits this object allows. */
    virtual void update();

    u8 pause_mask;
};

/** Image model whose update can be suspended, with vtable D_15D4D0 in main data. */
class BattlePausableImageModel : public LibImageModel
{
public:
    virtual ~BattlePausableImageModel();

    /** @brief Advance the model when unk02 is clear. */
    virtual void update();
};

/** Particle emitter whose update can be suspended, with vtable D_15D5C0 in main data. */
class BattleMaskedEmitter : public LibParticleEmitter
{
public:
    virtual ~BattleMaskedEmitter();

    /** @brief Advance the emitter when unk02 is clear apart from the bits this object allows. */
    virtual void update();

    u8 pause_mask;
};

/** Particle emitter whose update can be suspended, with vtable D_15D660 in main data. */
class BattlePausableEmitter : public LibParticleEmitter
{
public:
    virtual ~BattlePausableEmitter();

    /** @brief Advance the emitter when unk02 is clear. */
    virtual void update();
};

/** Transform that applies an extra matrix after its own, with vtable D_15D700 in main data. */
class BattleMatrixTransform : public LibTransform
{
public:
    BattleMatrixTransform()
    {
        extra_matrix.set_identity();
        extra_enabled = 0;
        type_id = 0x4000;
    }

    virtual ~BattleMatrixTransform();

    /** @brief Update the matrices, then apply the extra matrix once if it is enabled. */
    virtual void update_transform_matrix();

    LibMatrix44Value extra_matrix;
    u8 extra_enabled;
};

/** Model with vtable D_15E490 in main data. */
class BattleSteppedModel : public LibModel
{
public:
    virtual ~BattleSteppedModel();

    /**
     * @brief Build the camera's stepped matrices once per frame, then build the model's packet.
     * @param matrix Matrix supplied by the caller; a LibCamera.
     * @param context Opaque caller context.
     */
    virtual void build_packet(const void* matrix, void* context);

    /**
     * @brief Write the stepped matrices before the draw packet unless unk80 is set.
     * @param block Block address (uncached).
     * @param address Address of the model's draw packet.
     * @return End of what was written.
     */
    virtual s32 build_before_packet(s32 block, s32 address);

    /**
     * @brief Write a jump into the draw packet after it unless unk80 is set.
     * @param block Block address (uncached).
     * @param address Address of the model's draw packet.
     * @return End of what was written.
     */
    virtual s32 build_after_packet(s32 block, s32 address);
};

/** Texture that a model puts in place of the one in its mesh. */
struct BattleModelTexture
{
    void* image;
    u8 unk04[0x8];
    LibImageHeader* replacement;
    u8 unk10[0x10];
};

/** Textures a model supplies for one texture record. */
struct BattleModelTextureSet
{
    s32 count;
    BattleModelTexture* textures;
};

/** Model that supplies its own textures, with vtable D_15E590 in main data. */
class BattleTexturedModel : public LibModel
{
public:
    virtual ~BattleTexturedModel();

    /**
     * @brief Find a texture of the model and its palette.
     * @param image Image header the record draws.
     * @param index Record's index.
     * @param palette Receives the palette packet.
     * @return VRAM address, or zero to skip the texture.
     */
    virtual s32 place_texture(void* image, s16 index, void** palette);

    /**
     * @brief Swap a texture record for the one the model supplies.
     * @param image Image header the record draws.
     * @param index Record's index.
     * @return The replacement, or zero for none.
     */
    virtual s32 replace_texture(void* image, s32 index);

#ifdef SO3_BATTLE_3253
    virtual void build_packet(const void* matrix, void* context);

    s32 unk820;
#endif
    BattleModelTextureSet* texture_sets[8];
};

/** Entry of a model that marks itself for BattleBufferedModel, with vtable D_16BC50 in main data. */
class BattleModelEntry : public LibClass1734B0
{
public:
    BattleModelEntry()
    {
    }

    virtual ~BattleModelEntry()
    {
    }
};

/** Entry that BattleShockWaveModel attaches to itself, with vtable D_16DFE0 in main data. */
class BattleShockWaveModelEntry : public BattleModelEntry
{
public:
    BattleShockWaveModelEntry(LibModel* owner)
    {
        unk19 = 1;
        kind = 0x80;
        wave_model = owner;
        blue_tint = 0;
        green_tint = 0;
        red_tint = 0;
        segment = 0;
        corner = 0;
        circle_side = 1;
    }

    virtual ~BattleShockWaveModelEntry()
    {
    }

    virtual void func_slot10(LibEntryOutput* output, s32 index);

    virtual s32 func_slot14();

    virtual s32 func_slot1C(LibTransform* root);

    LibModel* wave_model;
    s32 red_tint;
    s32 green_tint;
    s32 blue_tint;
    s8 segment;
    s8 corner;
    s8 circle_side;
    u8 unk43;
};

/** Entry that BattleMagicStartRing attaches to itself, with vtable D_16BC70 in main data. */
class BattleMagicStartRingEntry : public BattleShockWaveModelEntry
{
public:
    BattleMagicStartRingEntry(LibModel* owner) : BattleShockWaveModelEntry(owner)
    {
        kind = 130;
    }

    virtual ~BattleMagicStartRingEntry()
    {
    }
};

/** Entry that BattleSphereModel attaches to itself, with vtable D_16E340 in main data. */
class BattleSphereModelEntry : public BattleModelEntry
{
public:
    BattleSphereModelEntry()
    {
        unk19 = 1;
        kind = 0x87;
        has_new_radius = 0;
        has_new_color = 0;
    }

    virtual ~BattleSphereModelEntry();

    virtual void func_slot10(LibEntryOutput* output, s32 index);

    virtual s32 func_slot14();

    virtual s32 func_slot1C(LibTransform* root);

    float radius;
    s32 color;
    s8 has_new_radius;
    s8 has_new_color;
    u8 unk3a[0x2];
};

/** Entry that BattleFaintLightModel attaches to itself, with vtable D_16EE20 in main data. */
class BattleFaintLightModelEntry : public BattleModelEntry
{
public:
    BattleFaintLightModelEntry()
    {
        unk19 = 1;
        kind = 0x84;
        has_new_radius = 0;
        has_new_color = 0;
    }

    virtual ~BattleFaintLightModelEntry();

    virtual void func_slot10(LibEntryOutput* output, s32 index);

    virtual s32 func_slot14();

    virtual s32 func_slot1C(LibTransform* root);

    /**
     * @brief Get one channel of the first or second color of a faint light.
     * @param channel Color and channel to read, one bit each.
     * @return Value of the channel.
     */
    u8 get_faint_light_channel(u8 channel);

    /**
     * @brief Replace the chosen channels in one or both colors of a faint light.
     * @param color New color.
     * @param channels Which colors and which channels to replace, one bit each.
     */
    void set_faint_light_channels(s32 color, u8 channels);

    float radius;
    s32 center_color;
    s32 edge_color;
    s8 has_new_radius;
    s8 has_new_color;
    u8 unk3e[0x2];
};

/** Model that draws from its own buffer, with vtable D_16E480 in main data. */
class BattleBufferedModel : public LibModel, public BattleModelSettings
{
public:
    BattleBufferedModel();

    /** @brief Delete the entry, then destroy the buffer and the model. */
    virtual ~BattleBufferedModel()
    {
        if (entry != 0)
        {
            delete entry;
            entry = 0;
            FlushCache(0);
        }
    }

    virtual s32 get_default_list_kind()
    {
        return (s16)(unk949 != 0 ? 9 : 3);
    }

    virtual void update();

    virtual bool owner_slot08();

    /**
     * @brief Set the texture of a ring or sphere effect.
     * @param texture Texture to draw.
     * @param first_texcoord Texture coordinate of the first corner.
     * @param last_texcoord Texture coordinate of the last corner.
     * @param texture_setting Setting drawn with the texture.
     */
    void set_effect_texture(s32 texture, s32 first_texcoord, s32 last_texcoord, s8 texture_setting);

    LibDrawBuffer draw_buffer;
    FieldVec4A facing;
    LibModelEntry* entry;
    void* texture;
    float fade_time;
    float bounds_radius;
    float elapsed_time;
    s32 time_offset;
    s32 blend_mode;
    s32 uv_start;
    s32 uv_end;
    u8 unk944;
    u8 unk945;
    u8 unk946;
    s8 unk947;
    u8 unk948;
    u8 unk949;
    u8 fades_after_battle;
    u8 unk94b[0x5];
};

/** BattleBufferedModel with vtable D_16E370 in main data. */
class BattleSphereModel : public BattleBufferedModel
{
public:
    BattleSphereModel();

    virtual ~BattleSphereModel();

    virtual void update();

    virtual bool owner_slot08();

    u8 unk950[0x8];
    float radius;
    s32 color;
    u8 side_count;
    u8 unk961;
    u8 ring_count;
    s8 is_bursting;
    u8 unk964[0xC];
};

/** BattleBufferedModel with vtable D_16E780 in main data. */
class BattleRangeCircleModel : public BattleBufferedModel
{
public:
    BattleRangeCircleModel();

    virtual ~BattleRangeCircleModel();

    virtual void update();

    virtual bool owner_slot08();

    FieldVec4A* points;
    void* sines;
    void* cosines;
    float height;
    float radius;
    float pulse_speed;
    s32 color;
    float pulse_position;
    u8 side_count;
    u8 ring_count;
    s8 needs_placing;
    u8 has_pulse_ended;
    u8 is_pulsing;
    u8 unk975[0xB];
};

/** How one circle of a shock wave grows and fades. The size and the alpha are added to the ones the circle starts with. */
struct BattleWaveMotion
{
    FieldVec4A velocity;
    FieldVec4A acceleration;
    FieldVec4A size;
    float alpha_speed;
    float alpha_acceleration;
    float alpha;
    u8 unk3c[0x4];

    /**
     * @brief Set how the circle grows and fades.
     * @param new_velocity Speed to grow with.
     * @param change Change of the speed per second.
     * @param new_alpha_speed Speed to fade with.
     * @param alpha_change Change of the fade speed per second.
     */
    void set(const FieldVec4A& new_velocity, const FieldVec4A& change, float new_alpha_speed, float alpha_change)
    {
        velocity = new_velocity;
        vu0_scale_xyz(&acceleration, &change, 0.5f);
        alpha_speed = new_alpha_speed;
        alpha_acceleration = alpha_change;
        alpha_acceleration *= 0.5f;
    }
};

/** One circle of a wave: how it starts, grows and fades. A wave is the band between two of them. */
struct BattleWaveRing
{
    BattleWaveRing()
    {
    }

    FieldVec4A velocity;
    FieldVec4A acceleration;
    FieldVec4A growth;
    float alpha_speed;
    float alpha_acceleration;
    float radius;
    float height;
    float alpha;
    u32 color;
    u8 unk48[0x8];
};

/** One wave of a BattleMultiWaveModel. */
struct BattleWave
{
    BattleWave()
    {
    }

    FieldVec4A center;
    float age;
    u8 is_running;
    u8 is_local;
    u8 unk16[0xA];
};

/** Attack that a wave carries. */
struct BattleWaveHitSettings
{
    BattleActor* attacker;
    s32 attack_kind;
    s32 attack_index;
    float interval;
#ifndef SO3_BATTLE_3253
    float power;
#endif
};

/** What battle_create_multi_wave needs to know about a wave. */
struct BattleMultiWaveSettings
{
    BattleWaveRing rings[2];
    FieldVec4A position;
    s32 segment_count;
    s16 texture_region;
    s16 texture_setting;
    s32 end_mode;
    float end_limit;
};

/** BattleBufferedModel with vtable D_16E8C0 in main data. */
class BattleMultiWaveModel : public BattleBufferedModel
{
public:
    BattleMultiWaveModel();

    virtual ~BattleMultiWaveModel();

    virtual void update();

    virtual bool owner_slot08();

    /**
     * @brief Advance the two circles of a wave and stop the wave at its end: after a time, at a size, or once it is transparent.
     * @param index Wave to advance.
     */
    void advance_wave(s32 index);

    /**
     * @brief Reserve the waves and the circle tables they are drawn with.
     * @param wave_count Number of waves.
     * @return One if the memory could be reserved, zero otherwise.
     */
    s32 allocate_waves(s32 wave_count);

    /**
     * @brief Find a wave that is not in use.
     * @return Index of the wave, or minus one if all are running.
     */
    s32 find_free_wave();

    /**
     * @brief Clear the state of a wave so that it can be filled in.
     * @param index Wave.
     * @return The wave, or null.
     */
    BattleWave* reset_wave(s32 index);

    /**
     * @brief Clear a pair of wave rings so that it can be filled in.
     * @param index Wave.
     * @return The first ring of the pair, or null.
     */
    BattleWaveRing* reset_wave_ring(s32 index);

    /**
     * @brief Start a wave that has been filled in.
     * @param wave Wave.
     */
    void start_wave(s32 wave);

    FieldVec4A spin_velocity;
    FieldVec4A spin_acceleration;
#ifdef SO3_BATTLE_3253
    u8 unk970[0x94];
#else
    u8 unk970[0x98];
#endif
    s32 unka08;
    float unka0c[1];
    s32 unka10;
    s32 unka14;
    s32 unka18;
    s32 unka1c;
    u8 unka20[0x18];
    s32 unka38;
    BattleWaveRing* rings;
    BattleWave* waves;
    float* sines;
    float* cosines;
    FieldVec4A* ground_points;
    s32 wave_count;
    s8 segment_count;
    s8 is_spinning;
    s8 ends_when_idle;
    s8 follows_ground;
    s8 hides_next;
    s8 hits_actors;
#ifdef SO3_BATTLE_3253
    u8 unka5a[0xA];
#else
    u8 unka5a[0x6];
#endif
};

/** BattleBufferedModel with vtable D_16EA00 in main data. */
class BattleLightMapModel : public BattleBufferedModel
{
public:
    BattleLightMapModel();

    virtual ~BattleLightMapModel();

    virtual void update();

    virtual bool owner_slot08();

    FieldVec4A* points;
    Battle3A3620Object* light;
    float brightness;
    float half_size;
    s32 color;
    s32 segment_count;
    u8 unk968[0x8];
    float size_rate;
    s32 spot_blend_mode;
    float height;
    float brightness_rate;
};

/** BattleBufferedModel with vtable D_16F240 in main data. */
class BattleDiscModel : public BattleBufferedModel
{
public:
    BattleDiscModel()
    {
        radius = 0;
        center_color = 0;
        edge_color = 0;
        segment_count = 0x10;
    }

    virtual ~BattleDiscModel()
    {
    }

    virtual bool owner_slot08();

    virtual void build_disc();

    float radius;
    s32 center_color;
    s32 edge_color;
    s32 segment_count;
};

/** BattleDiscModel with vtable D_16EE50 in main data. */
class BattleFaintLightModel : public BattleDiscModel
{
public:
    BattleFaintLightModel();

    virtual ~BattleFaintLightModel();

    virtual void update();

    virtual bool owner_slot08();
};

/** BattleBufferedModel with vtable D_16F0B0 in main data. */
class BattleRingModel : public BattleBufferedModel
{
public:
    BattleRingModel();

    virtual ~BattleRingModel()
    {
    }

    virtual bool owner_slot08();

    virtual void build_strip();

    virtual void build_quads();

    virtual s32 get_corner_uv();

    float outer_radius;
    s32 outer_alpha;
    s32 outer_color;
    s32 inner_radius;
    s32 inner_alpha;
    s32 inner_color;
    s32 height;
    s8 segment_count;
    u8 shown_segment_count;
    s8 uses_strip;
    u8 unk96f;
};

/** BattleRingModel with vtable D_16E010 in main data. */
class BattleShockWaveModel : public BattleRingModel
{
public:
    BattleShockWaveModel();

    virtual ~BattleShockWaveModel();

    virtual void update();

    virtual bool owner_slot08();

    virtual void create_entry();

    virtual void advance();

    virtual float calculate_end();

    BattleWaveMotion outer;
    BattleWaveMotion inner;
    FieldVec4A spin_velocity;
    FieldVec4A spin_acceleration;
    u8 unka10[0x98];
    float unkaa8;
    s32 unkaac;
    s32 unkab0;
    u8 flickers;
    u8 is_finished;
    u8 is_spinning;
    u8 follows_ground;
    u8 hits_actors;
    u8 unkab9[0x7];
};

/** BattleShockWaveModel with vtable D_16C9E0 in main data. */
class BattleJaggedRingModel : public BattleShockWaveModel
{
public:
    BattleJaggedRingModel()
    {
        type_id = 0x5001;
    }

    virtual ~BattleJaggedRingModel()
    {
    }

    virtual void build_strip();
};

/** BattleJaggedRingModel with vtable D_16BB20 in main data. */
class BattleMagicStartRing : public BattleJaggedRingModel
{
public:
    BattleMagicStartRing()
    {
        type_id = 0x5002;
        fade_in_rate = 0.0f;
        unkac4 = 0.0f;
        segment_count = 20;
        blend_mode = 2;
        FieldVec4A zero;
        clear_vector((LibVector4*)&zero);
        *(FieldVec4A*)&base_color_factor = zero;
#ifndef SO3_FIELD_1070
        update_combined_color_factor();
#endif
#ifdef SO3_BATTLE_3253
        vu0_multiply_xyzw(&combined_color_factor, &base_color_factor, &color_modulation);
#endif
        is_fading_in = 1;
    }

    virtual ~BattleMagicStartRing();

    virtual void create_entry();

    virtual void advance();

    virtual float calculate_end();

    float fade_in_rate;
    float unkac4;
    s8 is_fading_in;
    u8 unkac9[0x7];
};

/** Image model with the settings of BattleModelSettings, with vtable D_16DD20 in main data. */
class BattleParticleModel : public LibImageModel, public BattleModelSettings
{
public:
    BattleParticleModel();

    virtual ~BattleParticleModel()
    {
    }

    virtual void copy_image_state(LibImageModel* source);

    virtual void set_up_drawing() = 0;

    virtual void update_emission() = 0;

    /**
     * @brief Set how many particles the model emits.
     * @param rate Rate while the model is on the screen.
     * @param offscreen_rate Rate while it is not.
     */
    void set_emission_rate(float rate, float offscreen_rate)
    {
        emission_rate = rate;
        offscreen_emission_rate = offscreen_rate;
    }

    /**
     * @brief Set the image of the particles.
     * @param file Image file.
     * @param index Index of the image in the file.
     */
    void set_image_source(s32 file, s32 index)
    {
        image_file = file;
        image_index = index;
    }

    /**
     * @brief Get the image file of the particles.
     * @return The image file.
     */
    s32 get_image_file() const
    {
        return image_file;
    }

    s32 image_file;
    s32 image_index;
    s32 emission_flags;
    float offscreen_emission_rate;
    float emission_rate;
    float emission_count;
    s32 primitive;
    s32 blend_mode;
    float start_radius;
};

/** Model that draws thunder strands and emits them, with vtable D_16E240 in main data. */
class BattleThunderModel : public BattleParticleModel
{
public:
    BattleThunderModel()
    {
        aims_at_end = 0;
        direction.clear();
        length = 0.0f;
        growth_speed = 0.0f;
        growth_speed_spread = 0.0f;
        tip_alpha = 0.0f;
        start_alpha = 128.0f;
        strand_count = 1;
        smallest_offset = 0.0f;
        largest_offset = 0.0f;
        jitter_interval = 1.0f;
    }

    virtual ~BattleThunderModel()
    {
    }

    virtual void set_up_drawing();

    virtual void update_emission();

    void set_direction_between(const void* start, const void* end);

    void emit_strands();

    void emit_strands_on_scratchpad();

    /**
     * @brief Set the color of new strands.
     * @param new_color Color.
     * @param tip Opacity at the tip, 128 for as much as at the start.
     * @param start Opacity at the start.
     */
    void set_color(const FieldVec4A& new_color, float tip, float start)
    {
        color = new_color;
        tip_alpha = tip;
        start_alpha = start;
    }

    /**
     * @brief Set how far the segments of new strands may jump to the side.
     * @param smallest Smallest offset.
     * @param largest Largest offset, zero for straight strands.
     */
    void set_offset_range(float smallest, float largest)
    {
        smallest_offset = smallest;
        largest_offset = largest;
    }

    /**
     * @brief Set how long the segments of new strands take to reach their next offset.
     * @param interval Number of frames.
     * @param spread Size of the random part.
     */
    void set_jitter_interval(float interval, float spread)
    {
        jitter_interval = interval;
        jitter_interval_spread = spread;
    }

    BattleModelVector direction;
    BattleModelVector color;
    BattleModelVector end_offset;
    float length;
    float growth_speed;
    float growth_speed_spread;
    float tip_alpha;
    float start_alpha;
    float color_spread;
    float width;
    float width_spread;
    float smallest_offset;
    float largest_offset;
    float jitter_interval;
    float jitter_interval_spread;
    s16 strand_count;
    s16 segment_count;
    u8 aims_at_end;
};

/** Look of the tail lines that a spark model gives its sparks. The constructor is defined in battle_model_inlines.h. */
class BattleSparkTailLine : public BattleSparkTailSettings
{
public:
    BattleSparkTailLine() throw();
};

/** Model that draws sparks and emits them, with vtable D_16E5C0 in main data. */
class BattleSparkModel : public BattleParticleModel
{
public:
    BattleSparkModel()
    {
        spread_axes = 7;
        position_range.clear();
        target = 0;
        start_age = 0.0f;
        velocity_spread = 0.0f;
        given_hp = -1;
        given_mp = -1;
        has_tail_lines = 0;
    }

    virtual ~BattleSparkModel()
    {
    }

    /**
     * @brief Set the size of new sparks.
     * @param x Width.
     * @param y Height.
     * @param z Largest amount by which a spark is smaller or larger.
     */
    virtual void set_scale(float x, float y, float z)
    {
        width = x;
        height = y;
        size_spread = z;
    }

    virtual void set_up_drawing();

    virtual void update_emission();

    void set_motion(const FieldVec4A* new_velocity, const FieldVec4A* new_acceleration, s32 applies_to_all);

    void emit_sparks();

    void emit_sparks_on_scratchpad();

    BattleModelVector exact_position;
    BattleModelVector position_range;
    BattleModelVector velocity;
    BattleModelVector half_acceleration;
    BattleModelVector color;
    BattleModelVector target_position;
    BattleActor* target;
    s32 spread_axes;
    float velocity_spread;
    float start_age;
    float width;
    float height;
    float size_spread;
    float sprite_spin_speed;
    BattleActor* receiver;
    s32 given_hp;
    s32 given_mp;
    u8 unkbbc[0x4];
    BattleSparkTailLine tail_line;
    u8 has_tail_lines;
    u8 flies_to_target;
};

/** Model that draws laser trails and emits them, with vtable D_16EC10 in main data. */
class BattleLaserModel : public BattleParticleModel
{
public:
    BattleLaserModel()
    {
        direction.clear();
        spread = 0.0f;
        has_spread = 0;
    }

    virtual ~BattleLaserModel()
    {
    }

    virtual void set_up_drawing();

    virtual void update_emission();

    void emit_trail(const FieldVec4A* position, const FieldVec4A* goal);

    /**
     * @brief Set where new trails fly.
     * @param new_direction Direction.
     * @param new_spread Largest angle a trail is turned away from it.
     */
    void set_direction(const FieldVec4A& new_direction, float new_spread)
    {
        direction = new_direction;
        spread = new_spread;

        if (new_spread != 0.0f)
        {
            has_spread = 1;
        }
    }

    /**
     * @brief Set how fast new trails move.
     * @param new_speed Speed.
     * @param new_acceleration Change of the speed per frame.
     */
    void set_speed(float new_speed, float new_acceleration)
    {
        speed = new_speed;
        acceleration = new_acceleration;
    }

    BattleModelVector color;
    BattleModelVector direction;
    float spread;
    float speed;
    float acceleration;
    u8 has_spread;
};

/** Model that draws elastic lines and emits them, with vtable D_16EFB0 in main data. */
class BattleElasticLineModel : public BattleParticleModel
{
public:
    BattleElasticLineModel()
    {
        start_speed = end_speed = 100.0f;
        speed_spread = 0.0f;
        start_width = end_width = 1.0f;
        width_spread = 0.0f;
    }

    virtual ~BattleElasticLineModel()
    {
    }

    virtual void set_up_drawing();

    virtual void update_emission();

    void emit_lines();

    void emit_lines_on_scratchpad();

    /**
     * @brief Set how fast the two ends of new lines move.
     * @param start Speed of the start per frame.
     * @param end Speed of the end per frame.
     */
    void set_speed(float start, float end)
    {
        start_speed = start;
        end_speed = end;
    }

    /**
     * @brief Set how wide new lines are.
     * @param start Width at the start.
     * @param end Width at the end.
     */
    void set_width(float start, float end)
    {
        start_width = start;
        end_width = end;
    }

    float start_speed;
    float end_speed;
    float speed_spread;
    float start_width;
    float end_width;
    float width_spread;
};

/** Model that draws the particles of a breath and emits them, with vtable D_16F7B0 in main data. */
class BattleBreathModel : public BattleParticleModel
{
public:
    BattleBreathModel();

    virtual ~BattleBreathModel()
    {
    }

    virtual void set_up_drawing();

    virtual void update_emission();

    void emit_particles();

    void emit_particles_on_scratchpad();

    /**
     * @brief Set where new particles fly.
     * @param new_direction Direction.
     * @param new_spread Largest angle a particle is turned away from it.
     */
    void set_direction(const FieldVec4A& new_direction, float new_spread)
    {
        direction = new_direction;
        spread = new_spread;

        if (new_spread != 0.0f)
        {
            has_spread = 1;
        }
    }

    /**
     * @brief Set how fast new particles move.
     * @param new_motion Speed and its change.
     * @param new_spread Size of the random part of the speed.
     */
    void set_motion(const FieldVec4A& new_motion, float new_spread)
    {
        motion = new_motion;
        speed_spread = new_spread;

        if (new_spread != 0.0f)
        {
            has_speed_spread = 1;
        }
    }

    /**
     * @brief Set how fast new particles spin.
     * @param speed Speed.
     * @param new_spread Size of the random part of the speed.
     */
    void set_spin(float speed, float new_spread)
    {
        spin_speed = speed;
        spin_spread = new_spread;

        if (new_spread != 0.0f)
        {
            has_spin_spread = 1;
        }
    }

    /**
     * @brief Set how much new particles differ.
     * @param new_size_spread Size of the random part of the size.
     * @param new_angle_range Largest angle a particle starts with.
     */
    void set_variation(float new_size_spread, float new_angle_range)
    {
        size_spread = new_size_spread;
        angle_range = new_angle_range;

        if (new_size_spread != 0.0f)
        {
            has_size_spread = 1;
        }

        if (new_angle_range != 0.0f)
        {
            has_random_angle = 1;
        }
    }

    /**
     * @brief Set which particles can hit.
     * @param interval One of how many particles can hit, zero for none.
     * @param radius Radius of the hit.
     */
    void set_hits(s32 interval, float radius)
    {
        particles_per_hit = interval;
        hit_radius = radius;

        if (interval > 0)
        {
            can_hit = 1;
        }
    }

    BattleModelVector motion;
    BattleModelVector node_offset;
    BattleModelVector direction;
    float spread;
    float speed_spread;
    u8 unkb68[0x4];
    float spin_speed;
    float spin_spread;
    float size_spread;
    float angle_range;
    s32 hit_counter;
    s32 particles_per_hit;
    float hit_radius;
    u8 color_phase;
    u8 has_spread;
    u8 has_speed_spread;
    u8 has_spin_spread;
    u8 has_size_spread;
    u8 has_random_angle;
    u8 can_hit;
};

/** Model that draws the tail lines, with vtable D_16FC60 in main data. */
class BattleTailLineModel : public BattleParticleModel
{
public:
    BattleTailLineModel()
    {
    }

    virtual ~BattleTailLineModel()
    {
    }

    virtual void set_up_drawing();

    /** @brief Do nothing. The lines are added one by one. */
    virtual void update_emission()
    {
    }

    s32 add_line(BattleTailLineSource* source);
};

#endif
