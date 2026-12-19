#ifndef SO3_OVERLAYS_1067_00_SCENE_PARTICLES_H
#define SO3_OVERLAYS_1067_00_SCENE_PARTICLES_H

#include "types.h"
#include "overlays/1067-00/field_object.h"
#include "overlays/1067-00/grid_effect.h"
#include "overlays/1067-00/grid_frame.h"
#include "overlays/1067-00/field_shapes.h"

class FieldGridEmitter120;
class FieldGridEmitterB0;
class FieldGridEmitter90;
class FieldGridEmitter60;
class FieldGridEmitter170;
class FieldScriptedParticles;
class FieldGridCell170;
class FieldGridCell120;
class FieldGridCellB0;
class FieldGridCell90;
class FieldGridCell60;
class FieldGrid60;
class FieldGrid90;
class FieldGridB0;
class FieldGrid120;
class FieldGrid170;
struct FieldObject154D50;
struct FieldKind0Shape4ParticlesView;
struct FieldKind0ParticlesView;
struct FieldGridLightList;
struct FieldGridColliderList;
struct FieldVec4B;
class LibClass173990;
class LibScene;

/** Optional vector inputs supplied to a linked emitter. */
enum FieldEmissionInputFlags
{
    FIELD_EMISSION_POSITION = 0x01,
    FIELD_EMISSION_FIRST_OFFSET = 0x02,
    FIELD_EMISSION_SECOND_OFFSET = 0x04,
    FIELD_EMISSION_COLOR_SCALE = 0x08
};

/** When a particle ends and fires its primary emission: an emitter's emission_kind, tested against emission_value. */
enum FieldParticleEnd
{
    FIELD_PARTICLE_END_NEVER = 0,
    FIELD_PARTICLE_END_AGE = 1,
    FIELD_PARTICLE_END_DISTANCE = 2,
    FIELD_PARTICLE_END_FADED = 3,
    FIELD_PARTICLE_END_FRAME_LOOPS = 4,
    FIELD_PARTICLE_END_HEIGHT = 5,
    FIELD_PARTICLE_END_COLLISION = 6
};

/** How an emitter places a particle's trail samples (its trail_mode). */
enum FieldTrailMode
{
    FIELD_TRAIL_FOLLOW = 0,
    FIELD_TRAIL_HOLD = 1,
    FIELD_TRAIL_FIXED_DIRECTION = 2
};

/** How a particle's trail samples take their colour from the samples ahead of them (an emitter's trail_color_mode). */
enum FieldTrailColorMode
{
    FIELD_TRAIL_COLOR_INHERIT = 0,
    FIELD_TRAIL_COLOR_KEEP = 1,
    FIELD_TRAIL_COLOR_INHERIT_FADING = 2,
    FIELD_TRAIL_COLOR_ALPHA_FADING = 3
};

/** A FieldGridEmitter60's settings, as the receiver of its slot accessors. */
typedef struct FieldGridEmitter60View
{
    /**
     * @brief Report whether the frame resource has more than one frame, so the draw buffers must be rebuilt every
     *        frame.
     * @return Whether the frames animate.
     */
    bool has_frame_animation();

    /**
     * @brief Report whether the draw buffers must be rebuilt every frame.
     * @return Always true.
     */
    bool always_rebuild();

    /**
     * @brief Set the particle size; it also pads the grid's bounding sphere.
     * @param value Particle size.
     */
    void set_particle_size(float value);

    /**
     * @brief Set the value that goes with the emission kind.
     * @param value Emission value.
     */
    void set_emission_value(float value);

    /**
     * @brief Get the value that goes with the emission kind.
     * @return Emission value.
     */
    float get_emission_value();

    /**
     * @brief Set how trail samples take their colour from the samples ahead of them.
     * @param value Trail colour mode, 0 to 3.
     */
    void set_trail_color_mode(u8 value);

    /**
     * @brief Get how trail samples take their colour.
     * @return Trail colour mode.
     */
    u8 get_trail_color_mode();

    /**
     * @brief Set the alpha each trail sample loses per step back along the trail.
     * @param value Alpha step.
     */
    void set_trail_alpha_step(float value);

    /**
     * @brief Set how trail samples are placed: following the history, held, or along a fixed direction.
     * @param value Trail mode.
     */
    void set_trail_mode(u8 value);

    /**
     * @brief Get how trail samples are placed.
     * @return Trail mode.
     */
    u8 get_trail_mode();

    /**
     * @brief Set the length used by fixed-direction trails.
     * @param value Trail scale.
     */
    void set_trail_scale(float value);

    /**
     * @brief Get the length used by fixed-direction trails.
     * @return Trail scale.
     */
    float get_trail_scale();

    /**
     * @brief Get the particle size.
     * @return Particle size.
     */
    float get_particle_size();

    /**
     * @brief Set the entry count for primary emission.
     * @param value Entry count.
     */
    void set_primary_emission_count(u8 value);

    /**
     * @brief Select the vectors supplied to primary emission.
     * @param value FieldEmissionInputFlags bits.
     */
    void set_primary_emission_flags(u8 value);

    /**
     * @brief Set the entry count for secondary emission.
     * @param value Entry count.
     */
    void set_secondary_emission_count(u8 value);

    /**
     * @brief Set the time between a particle's secondary emissions.
     * @param value Interval in seconds.
     */
    void set_secondary_emission_interval(float value);

    /**
     * @brief Select the vectors supplied to secondary emission.
     * @param value FieldEmissionInputFlags bits.
     */
    void set_secondary_emission_flags(u8 value);

    /**
     * @brief Set the scale applied to the first secondary-emission offset.
     * @param value Offset scale.
     */
    void set_secondary_emission_scale(float value);

    /**
     * @brief Bind the resource bytes and records and set the mode from byte zero.
     * @param header Resource header bytes.
     * @param records Resource records to bind.
     */
    void bind_grid_frame_resource(u8* header, FieldGridFrameRecord* records);

    /**
     * @brief Set how far each trail point moves toward the next one; 1.0 leaves the trail as it is.
     * @param value Trail spacing.
     */
    void set_trail_spacing(float value);

    u8 unk00[0x28];
    float particle_size;
    s32 cursor;
    float emission_value;
    float trail_alpha_step;
    float trail_spacing;
    float secondary_emission_interval;
    float secondary_emission_scale;
    float trail_scale;
    u8 unk48[4];
    u8 emission_kind;
    u8 trail_color_mode;
    u8 primary_emission_flags;
    u8 primary_emission_count;
    u8 unk50[4];
    u8 secondary_emission_flags;
    u8 secondary_emission_count;
    u8 trail_mode;
    u8 skip_frame_playback;
    u8 unk58[0x48];
    u8* frame_header;
    FieldGridFrameRecord* frame_records;
} FieldGridEmitter60View;

/** A FieldScaledKind0Particles's frame resource, as the receiver of its rebuild check. */
typedef struct FieldScaledKind0ParticlesView
{
    /**
     * @brief Report whether the frame resource has more than one frame, so the draw buffers must be rebuilt every
     *        frame.
     * @return Whether the frames animate.
     */
    bool has_frame_animation();

    u8 unk00[0xA0];
    u8* frame_header;
} FieldScaledKind0ParticlesView;

/** Partial scalar initializer receiver embedded at parent offset 0x50. */
typedef struct FieldListDelay
{
    float delay;
    s32 owner_id;

    /** @brief Start with a five-tick delay and no owner. */
    FieldListDelay();
} FieldListDelay;

/** A FieldKind4Particles's light and collider lists, as the receiver of their accessors. */
typedef struct FieldKind4ParticlesView
{
    void set_lights(FieldGridLightList* value);

    FieldGridLightList* get_lights();

    void set_colliders(FieldGridColliderList* value);

    FieldGridColliderList* get_colliders();

    u8 unk00[0xB0];
    FieldGridLightList* lights;
    FieldGridColliderList* colliders;
} FieldKind4ParticlesView;

/** A FieldScriptedParticles's script and light and collider lists, as the receiver of their accessors. */
typedef struct FieldScriptedParticlesView
{
    /** @brief Do nothing after a rebuilt draw buffer has been sent. */
    void after_rebuild();

    /**
     * @brief Report whether the draw buffers must be rebuilt every frame.
     * @return Always true.
     */
    bool always_rebuild();

    void set_lights(FieldGridLightList* value);

    FieldGridLightList* get_lights();

    void set_colliders(FieldGridColliderList* value);

    FieldGridColliderList* get_colliders();

    u8 unk00[0xB0];
    u8* script_opcodes;
    FieldVector4* script_operands;
    FieldGridLightList* lights;
    FieldGridColliderList* colliders;
    s32 script_capacity;
    s32 script_length;
} FieldScriptedParticlesView;

struct FieldVectorSource150;

/** A FieldGridEmitter170's settings, as the receiver of its slot accessors (shared with FieldScriptedParticles). */
typedef struct FieldGridEmitter170View
{
    /**
     * @brief Set the particle size; it also pads the grid's bounding sphere.
     * @param value Particle size.
     */
    void set_particle_size(float value);

    void set_emission_value(float value);

    float get_emission_value();

    /**
     * @brief Set how trail samples take their colour from the samples ahead of them.
     * @param value Trail colour mode, 0 to 3.
     */
    void set_trail_color_mode(u8 value);

    /**
     * @brief Get how trail samples take their colour.
     * @return Trail colour mode.
     */
    u8 get_trail_color_mode();

    /**
     * @brief Set the alpha each trail sample loses per step back along the trail.
     * @param value Alpha step.
     */
    void set_trail_alpha_step(float value);

    /**
     * @brief Set how trail samples are placed: following the history, held, or along a fixed direction.
     * @param value Trail mode.
     */
    void set_trail_mode(u8 value);

    /**
     * @brief Get how trail samples are placed.
     * @return Trail mode.
     */
    u8 get_trail_mode();

    /**
     * @brief Set the length used by fixed-direction trails.
     * @param value Trail scale.
     */
    void set_trail_scale(float value);

    /**
     * @brief Get the length used by fixed-direction trails.
     * @return Trail scale.
     */
    float get_trail_scale();

    /**
     * @brief Get the particle size.
     * @return Particle size.
     */
    float get_particle_size();

    /**
     * @brief Set the time between a particle's secondary emissions.
     * @param value Interval in seconds.
     */
    void set_secondary_emission_interval(float value);

    /**
     * @brief Bind a frame resource, skipping playback when it contains one frame.
     * @param header Frame resource header.
     * @param records Frame records containing duration values.
     */
    void bind_grid_frame_resource(FieldGridFrameHeader* header, FieldGridFrameRecord* records);

    /**
     * @brief Clear the frame resource bindings and select whether playback is skipped.
     * @param skip_playback Nonzero to skip frame playback.
     */
    void clear_grid_frame_resource(s32 skip_playback);

    /**
     * @brief Set how far each trail point moves toward the next one; 1.0 leaves the trail as it is.
     * @param value Trail spacing.
     */
    void set_trail_spacing(float value);

    /**
     * @brief Start an emission pass: reset the cursor and copy the source's transposed transform.
     * @param source Transform the grid emits from.
     */
    void begin_emission_pass(const FieldVectorSource150* source);

    /**
     * @brief Report whether the draw buffers must be rebuilt every frame.
     * @return Always true.
     */
    bool always_rebuild();

    u8 unk00[0x28];
    float particle_size;
    s32 cursor;
    float emission_value;
    float trail_alpha_step;
    float trail_spacing;
    float secondary_emission_interval;
    float secondary_emission_scale;
    float trail_scale;
    LibClass173990* primary_emitter;
    u8 emission_kind;
    u8 trail_color_mode;
    u8 primary_emission_flags;
    u8 primary_emission_count;
    LibClass173990* secondary_emitter;
    u8 secondary_emission_flags;
    u8 secondary_emission_count;
    u8 trail_mode;
    u8 skip_frame_playback;
    u8 unk58[8];
    FieldVector4 transform_rows[4];
    FieldGridFrameHeader* frame_header;
    FieldGridFrameRecord* frame_records;
} FieldGridEmitter170View;

struct FieldVectorSource150;

/** A FieldGridEmitter120's settings, as the receiver of its slot accessors. */
typedef struct FieldGridEmitter120View
{
    void begin_emission_pass(const FieldVectorSource150* source);

    /** @brief Do nothing after a rebuilt draw buffer has been sent. */
    void after_rebuild();

    /**
     * @brief Report whether the draw buffers must be rebuilt every frame.
     * @return Always true.
     */
    bool always_rebuild();

    /**
     * @brief Set the particle size; it also pads the grid's bounding sphere.
     * @param value Particle size.
     */
    void set_particle_size(float value);

    void set_emission_value(float value);

    float get_emission_value() const;

    /**
     * @brief Set how trail samples take their colour from the samples ahead of them.
     * @param value Trail colour mode, 0 to 3.
     */
    void set_trail_color_mode(u8 value);

    /**
     * @brief Get how trail samples take their colour.
     * @return Trail colour mode.
     */
    u8 get_trail_color_mode() const;

    /**
     * @brief Set the alpha each trail sample loses per step back along the trail.
     * @param value Alpha step.
     */
    void set_trail_alpha_step(float value);

    /**
     * @brief Set how trail samples are placed: following the history, held, or along a fixed direction.
     * @param value Trail mode.
     */
    void set_trail_mode(u8 value);

    /**
     * @brief Get how trail samples are placed.
     * @return Trail mode.
     */
    u8 get_trail_mode() const;

    /**
     * @brief Set the length used by fixed-direction trails.
     * @param value Trail scale.
     */
    void set_trail_scale(float value);

    /**
     * @brief Get the length used by fixed-direction trails.
     * @return Trail scale.
     */
    float get_trail_scale() const;

    /**
     * @brief Get the particle size.
     * @return Particle size.
     */
    float get_particle_size() const;

    /**
     * @brief Set the time between a particle's secondary emissions.
     * @param value Interval in seconds.
     */
    void set_secondary_emission_interval(float value);

    void bind_grid_frame_resource(u8* header, FieldGridFrameRecord* records);

    void clear_grid_frame_resource(s32 enabled);

    /**
     * @brief Set how far each trail point moves toward the next one; 1.0 leaves the trail as it is.
     * @param value Trail spacing.
     */
    void set_trail_spacing(float value);

    /**
     * @brief Set the light list the particles are lit by.
     * @param value Light list.
     */
    void set_lights(FieldGridLightList* value);

    /**
     * @brief Get the light list the particles are lit by.
     * @return Light list.
     */
    FieldGridLightList* get_lights();

    /**
     * @brief Set the collider list the particles collide with.
     * @param value Collider list.
     */
    void set_colliders(FieldGridColliderList* value);

    /**
     * @brief Get the collider list the particles collide with.
     * @return Collider list.
     */
    FieldGridColliderList* get_colliders();

    u8 unk00[0x28];
    float particle_size;
    s32 cursor;
    float emission_value;
    float trail_alpha_step;
    float trail_spacing;
    float secondary_emission_interval;
    float secondary_emission_scale;
    float trail_scale;
    LibClass173990* primary_emitter;
    u8 emission_kind;
    u8 trail_color_mode;
    u8 primary_emission_flags;
    u8 primary_emission_count;
    LibClass173990* secondary_emitter;
    u8 secondary_emission_flags;
    u8 secondary_emission_count;
    u8 trail_mode;
    u8 skip_frame_playback;
    u8 unk58[8];
    FieldVector4 transform_rows[4];
    u8* frame_header;
    FieldGridFrameRecord* frame_records;
} FieldGridEmitter120View;

struct FieldVectorSource150;

/** A FieldGridEmitterB0's settings, as the receiver of its slot accessors. */
typedef struct FieldGridEmitterB0View
{
    void begin_emission_pass_120(const FieldVectorSource150* source);

    /**
     * @brief Report whether the draw buffers must be rebuilt every frame.
     * @return Always true.
     */
    bool always_rebuild();

    /**
     * @brief Set the particle size; it also pads the grid's bounding sphere.
     * @param value Particle size.
     */
    void set_particle_size(float value);

    void set_emission_value(float value);

    float get_emission_value();

    /**
     * @brief Set how trail samples take their colour from the samples ahead of them.
     * @param value Trail colour mode, 0 to 3.
     */
    void set_trail_color_mode(u8 value);

    /**
     * @brief Get how trail samples take their colour.
     * @return Trail colour mode.
     */
    u8 get_trail_color_mode();

    /**
     * @brief Set the alpha each trail sample loses per step back along the trail.
     * @param value Alpha step.
     */
    void set_trail_alpha_step(float value);

    /**
     * @brief Set how trail samples are placed: following the history, held, or along a fixed direction.
     * @param value Trail mode.
     */
    void set_trail_mode(u8 value);

    /**
     * @brief Get how trail samples are placed.
     * @return Trail mode.
     */
    u8 get_trail_mode();

    /**
     * @brief Set the length used by fixed-direction trails.
     * @param value Trail scale.
     */
    void set_trail_scale(float value);

    /**
     * @brief Get the length used by fixed-direction trails.
     * @return Trail scale.
     */
    float get_trail_scale();

    /**
     * @brief Get the particle size.
     * @return Particle size.
     */
    float get_particle_size();

    /**
     * @brief Set the time between a particle's secondary emissions.
     * @param value Interval in seconds.
     */
    void set_secondary_emission_interval(float value);

    /**
     * @brief Bind the resource bytes and records and set the mode from byte zero.
     * @param header Resource header bytes.
     * @param records Resource records to bind.
     */
    void bind_grid_frame_resource(u8* header, FieldGridFrameRecord* records);

    /**
     * @brief Set how far each trail point moves toward the next one; 1.0 leaves the trail as it is.
     * @param value Trail spacing.
     */
    void set_trail_spacing(float value);

    /**
     * @brief Start an emission pass: reset the cursor and copy the source's transposed transform.
     * @param source Transform the grid emits from.
     */
    void begin_emission_pass(const FieldVectorSource150* source);

    u8 unk00[0x28];
    float particle_size;
    s32 cursor;
    float emission_value;
    float trail_alpha_step;
    float trail_spacing;
    float secondary_emission_interval;
    float secondary_emission_scale;
    float trail_scale;
    LibClass173990* primary_emitter;
    u8 emission_kind;
    u8 trail_color_mode;
    u8 primary_emission_flags;
    u8 primary_emission_count;
    LibClass173990* secondary_emitter;
    u8 secondary_emission_flags;
    u8 secondary_emission_count;
    u8 trail_mode;
    u8 skip_frame_playback;
    u8 unk58[8];
    FieldVector4 transform_rows[4];
    u8* frame_header;
    FieldGridFrameRecord* frame_records;
} FieldGridEmitterB0View;

/** Partial source containing four aligned values starting at offset 0x150. */
typedef struct FieldVectorSource150
{
    u8 unk00[0x150];
    FieldVector4 transposed_row0;
    FieldVector4 transposed_row1;
    FieldVector4 transposed_row2;
    FieldVector4 transposed_row3;
} FieldVectorSource150;

/** A FieldGridEmitter90's settings, as the receiver of its slot accessors. */
typedef struct FieldGridEmitter90View
{
    /**
     * @brief Report whether the draw buffers must be rebuilt every frame.
     * @return Always true.
     */
    bool always_rebuild();

    /**
     * @brief Set the particle size; it also pads the grid's bounding sphere.
     * @param value Particle size.
     */
    void set_particle_size(float value);

    void set_emission_value(float value);

    float get_emission_value();

    /**
     * @brief Set how trail samples take their colour from the samples ahead of them.
     * @param value Trail colour mode, 0 to 3.
     */
    void set_trail_color_mode(u8 value);

    /**
     * @brief Get how trail samples take their colour.
     * @return Trail colour mode.
     */
    u8 get_trail_color_mode();

    /**
     * @brief Set the alpha each trail sample loses per step back along the trail.
     * @param value Alpha step.
     */
    void set_trail_alpha_step(float value);

    /**
     * @brief Set how trail samples are placed: following the history, held, or along a fixed direction.
     * @param value Trail mode.
     */
    void set_trail_mode(u8 value);

    /**
     * @brief Get how trail samples are placed.
     * @return Trail mode.
     */
    u8 get_trail_mode();

    /**
     * @brief Set the length used by fixed-direction trails.
     * @param value Trail scale.
     */
    void set_trail_scale(float value);

    /**
     * @brief Get the length used by fixed-direction trails.
     * @return Trail scale.
     */
    float get_trail_scale();

    /**
     * @brief Get the particle size.
     * @return Particle size.
     */
    float get_particle_size();

    /**
     * @brief Set the time between a particle's secondary emissions.
     * @param value Interval in seconds.
     */
    void set_secondary_emission_interval(float value);

    /**
     * @brief Bind the resource bytes and records and set the mode from byte zero.
     * @param header Resource header bytes.
     * @param records Resource records to bind.
     */
    void bind_grid_frame_resource(u8* header, FieldGridFrameRecord* records);

    /**
     * @brief Set how far each trail point moves toward the next one; 1.0 leaves the trail as it is.
     * @param value Trail spacing.
     */
    void set_trail_spacing(float value);

    /**
     * @brief Start an emission pass: reset the cursor and copy the source's transposed transform.
     * @param source Transform the grid emits from.
     */
    void begin_emission_pass(const FieldVectorSource150* source);

    u8 unk00[0x28];
    float particle_size;
    s32 cursor;
    float emission_value;
    float trail_alpha_step;
    float trail_spacing;
    float secondary_emission_interval;
    float secondary_emission_scale;
    float trail_scale;
    LibClass173990* primary_emitter;
    u8 emission_kind;
    u8 trail_color_mode;
    u8 primary_emission_flags;
    u8 primary_emission_count;
    LibClass173990* secondary_emitter;
    u8 secondary_emission_flags;
    u8 secondary_emission_count;
    u8 trail_mode;
    u8 skip_frame_playback;
    u8 unk58[8];
    FieldVector4 transform_rows[4];
    u8* frame_header;
    FieldGridFrameRecord* frame_records;
} FieldGridEmitter90View;

/**
 * @brief Report whether the draw buffers must be rebuilt every frame.
 * @param object Grid; unused.
 * @return Always false: the particles don't move.
 */
bool always_rebuild(FieldKind0Shape4ParticlesView* object);

/**
 * @brief Report whether the draw buffers must be rebuilt every frame.
 * @param object Grid; unused.
 * @return Always false: the particles don't move.
 */
bool always_rebuild(FieldKind0ParticlesView* object);

/**
 * @brief Do nothing after a rebuilt draw buffer has been sent.
 * @param object Grid; unused.
 */
void after_rebuild_b0(void* object);

/**
 * @brief Ignore a light list; this grid keeps none.
 * @param object Grid; unused.
 */
void ignore_lights_b0(void* object);

/**
 * @brief Report that the grid keeps no light list.
 * @param object Grid; unused.
 * @return Always null.
 */
s32 no_lights_b0(void* object);

/**
 * @brief Ignore a collider list; this grid keeps none.
 * @param object Grid; unused.
 */
void ignore_colliders_b0(void* object);

/**
 * @brief Report that the grid keeps no collider list.
 * @param object Grid; unused.
 * @return Always null.
 */
s32 no_colliders_b0(void* object);

/**
 * @brief Do nothing after a rebuilt draw buffer has been sent.
 * @param object Grid; unused.
 */
void after_rebuild_90(void* object);

/**
 * @brief Ignore a light list; this grid keeps none.
 * @param object Grid; unused.
 */
void ignore_lights_90(void* object);

/**
 * @brief Report that the grid keeps no light list.
 * @param object Grid; unused.
 * @return Always null.
 */
s32 no_lights_90(void* object);

/**
 * @brief Ignore a collider list; this grid keeps none.
 * @param object Grid; unused.
 */
void ignore_colliders_90(void* object);

/**
 * @brief Report that the grid keeps no collider list.
 * @param object Grid; unused.
 * @return Always null.
 */
s32 no_colliders_90(void* object);

/**
 * @brief Do nothing after a rebuilt draw buffer has been sent.
 * @param object Grid; unused.
 */
void after_rebuild_60(void* object);

/**
 * @brief Ignore a light list; this grid keeps none.
 * @param object Grid; unused.
 */
void ignore_lights_60(void* object);

/**
 * @brief Report that the grid keeps no light list.
 * @param object Grid; unused.
 * @return Always null.
 */
s32 no_lights_60(void* object);

/**
 * @brief Ignore a collider list; this grid keeps none.
 * @param object Grid; unused.
 */
void ignore_colliders_60(void* object);

/**
 * @brief Report that the grid keeps no collider list.
 * @param object Grid; unused.
 * @return Always null.
 */
s32 no_colliders_60(void* object);

/**
 * @brief Do nothing after a rebuilt draw buffer has been sent.
 * @param object Grid; unused.
 */
void after_rebuild_170(void* object);

/**
 * @brief Ignore a light list; this grid keeps none.
 * @param object Grid; unused.
 */
void ignore_lights_170(void* object);

/**
 * @brief Report that the grid keeps no light list.
 * @param object Grid; unused.
 * @return Always null.
 */
s32 no_lights_170(void* object);

/**
 * @brief Ignore a collider list; this grid keeps none.
 * @param object Grid; unused.
 */
void ignore_colliders_170(void* object);

/**
 * @brief Report that the grid keeps no collider list.
 * @param object Grid; unused.
 * @return Always null.
 */
s32 no_colliders_170(void* object);

/**
 * @brief Get the particle size of a grid without emitter settings.
 * @param object Grid; unused.
 * @return Always 1.0.
 */
float default_particle_size_120(FieldObject154D50* object);

/**
 * @brief Get the particle size of a grid without emitter settings.
 * @param object Grid; unused.
 * @return Always 1.0.
 */
float default_particle_size_b0(FieldObject154D50* object);

/**
 * @brief Get the particle size of a grid without emitter settings.
 * @param object Grid; unused.
 * @return Always 1.0.
 */
float default_particle_size_90(FieldObject154D50* object);

/**
 * @brief Get the particle size of a grid without emitter settings.
 * @param object Grid; unused.
 * @return Always 1.0.
 */
float default_particle_size_60(FieldObject154D50* object);

/**
 * @brief Get the particle size of a grid without emitter settings.
 * @param object Grid; unused.
 * @return Always 1.0.
 */
float default_particle_size_170(FieldObject154D50* object);

/** Field LibClass172E10 shape that starts updating after a delay, with vtable D_157420 in main data. */
class FieldClass157420 : public LibClass172E10, public FieldShapeDelay
{
public:
    virtual ~FieldClass157420();

    /** @brief Update the shape once the start delay has run out. */
    virtual void update();
};

/** Field LibClass172F30 shape that starts updating after a delay, with vtable D_1574B0 in main data. */
class FieldClass1574B0 : public LibClass172F30, public FieldShapeDelay
{
public:
    virtual ~FieldClass1574B0();

    /** @brief Update the shape once the start delay has run out. */
    virtual void update();
};

/** The field's LibScene, with vtable D_158820 in main data: it adds the field's particle grids and object kinds. */
class FieldScene : public LibScene
{
public:
    virtual ~FieldScene();

    /**
     * @brief Create an object of the given kind.
     * @param kind Object kind.
     * @return The new object, or null.
     */
    virtual void* func_00471480(u8 kind);

    /**
     * @brief Create an object from a record.
     * @param record Source record.
     * @return The new object, or null.
     */
    virtual void* func_0046C540(void* record);

    /**
     * @brief Create a kind 0x11 object; the shape and data are unused.
     * @param shape Unused shape.
     * @param data Unused shape data.
     * @return The new object, or null.
     */
    virtual void* func_0046BA00(u8 shape, void* data);
};

/** Scale track of the scaled emitters; it starts with its key data. */
struct FieldEmitterScaleTrack
{
    /**
     * @brief Scale the size of every particle in the used groups by the track's largest scale axis.
     * @param output First particle.
     * @param capacity Number of particles to visit.
     * @param first First group index.
     * @param count Particles per group.
     * @param end Group index to stop at.
     * @param used Group bitset.
     */
    void scale_particle_sizes(void* output, s32 capacity, s32 first, s32 count, s32 end, u64* used);

    /** @brief Follow the current actor. */
    FieldEmitterScaleTrack()
    {
        data = D_001B6434;
    }

    void* data;
};

/** Partial FieldGridElement with vtable D_158A68 in main data: the common grid element base. */
class FieldGridCellBase : public FieldGridElement
{
public:
    FieldGridCellBase()
    {
    }

    virtual ~FieldGridCellBase()
    {
    }

    /**
     * @brief Get the cell position.
     * @return The position vector.
     */
    const FieldVector4& position() const
    {
        return unk10;
    }

    u8 unk04[0xC];
    FieldVector4 unk10;
    FieldVector4 color;
    u8 unk30[0xC];
    float secondary_emission_timer;
};

/** Partial FieldGridCellBase with vtable D_158A48 in main data; it adds no fields. */
class FieldClass158A48 : public FieldGridCellBase
{
public:
    FieldClass158A48()
    {
    }

    virtual ~FieldClass158A48()
    {
    }
};

/** Partial FieldClass158A48 with vtable D_158A28 in main data; it adds no fields. */
class FieldClass158A28 : public FieldClass158A48
{
public:
    FieldClass158A28()
    {
    }

    virtual ~FieldClass158A28()
    {
    }
};

/** Complete 0x140-byte grid element base with vtable D_158A08 in main data. */
class FieldGridCell140 : public FieldClass158A28
{
public:
    FieldGridCell140()
    {
    }

    virtual ~FieldGridCell140()
    {
    }

    u8 unk40[0xF0];
    u8 script_pc;
    u8 flags;
    u8 color_mode;
    u8 wait_mode;
    u8 unk134[0xC];
};

/** Complete 0x90-byte grid element with vtable D_158A58 in main data. */
class FieldGridCell90 : public FieldGridCellBase
{
public:
    FieldGridCell90();

    virtual ~FieldGridCell90();

    FieldVector4 acceleration;
    FieldVector4 travel;
    u8 unk60[0x30];
};

/** Complete 0xB0-byte grid element with vtable D_158A38 in main data. */
class FieldGridCellB0 : public FieldClass158A48
{
public:
    FieldGridCellB0();

    virtual ~FieldGridCellB0();

    u8 unk40[0x70];
};

/** Complete 0x120-byte grid element with vtable D_158A18 in main data. */
class FieldGridCell120 : public FieldClass158A28
{
public:
    FieldGridCell120();

    virtual ~FieldGridCell120();

    u8 unk40[0xB0];
    u8 frame_motion[0x30];
};

/** Complete 0x170-byte grid element with vtable D_1589F8 in main data. */
class FieldGridCell170 : public FieldGridCell140, public FieldGridFrameMotion
{
public:
    FieldGridCell170();

    virtual ~FieldGridCell170();
};

/** Complete 0x60-byte grid element with vtable D_158A78 in main data. */
class FieldGridCell60 : public FieldGridElement
{
public:
    FieldGridCell60();

    virtual ~FieldGridCell60();

    /**
     * @brief Get the cell position.
     * @return The position vector.
     */
    const FieldVector4& position() const
    {
        return unk10;
    }

    u8 unk04[0xC];
    FieldVector4 unk10;
    FieldVector4 color;
    u8 unk30[0xC];
    float secondary_emission_timer;
    u8 unk40[0x20];
};

/** Partial grid of FieldGridCell170 cells with vtable D_158DD0 in main data. */
class FieldGrid170 : public FieldGrid
{
public:
    /** @brief Start with no storage. */
    FieldGrid170();

    /** @brief Release the cells, the bit set and the secondary elements. */
    virtual ~FieldGrid170();

    // Grid slot overrides; their bodies are still free functions at the slot addresses.
    virtual void* row_at(s32 index);

    virtual void* cell_at(s32 row, s32 column);

    virtual FieldGridBitset* func_slot30();

    virtual void func_slot34();

    virtual void func_slot38();

    virtual s32 selected_cell();

    virtual void func_slot48();

    virtual void resize(s32 rows, s32 columns);

    /**
     * @brief Get a cell.
     * @param index Cell index.
     * @return The cell.
     */
    FieldGridCell170* get_cell(s32 index);

    /**
     * @brief Get one of a cell's trail elements.
     * @param row Cell index.
     * @param column Element index within the cell's row.
     * @return The trail element.
     */
    FieldGridSubElementData* get_row_element(s32 row, s32 column);

    /**
     * @brief Get the bit set of active cells.
     * @return The bit set.
     */
    FieldGridBitset* get_active();

    /**
     * @brief Get the cell count.
     * @return Cell count.
     */
    s32 get_cell_count();

    /**
     * @brief Get the column count: the cell plus its trail elements.
     * @return Column count.
     */
    s32 get_columns();

    /**
     * @brief Report which cell features the grid's cells carry; each larger cell layout adds a bit.
     * @return Feature bits.
     */
    u32 cell_features();

    /**
     * @brief Test whether the cells are allocated.
     * @return Whether the cells are allocated.
     */
    bool has_cells();

    /**
     * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
     * @param new_cell_count Cell count.
     * @param new_columns Secondary elements per cell plus one.
     */
    void reallocate(s32 new_cell_count, s32 new_columns);

    /**
     * @brief Copy another grid's size and reallocate this grid to match.
     * @param other Grid whose size is copied.
     */
    void copy_settings(const FieldGrid170* other);

    FieldGridCell170* cells;
    FieldGridCell170* cell_storage;
    FieldGridBitset* active;
    FieldGridSubElementData* rows;
    FieldGridSubElement* row_storage;
};

class FieldGridSubElement;

/** Partial FieldGrid170 with vtable D_158860 in main data. */
class FieldGridEmitter170 : public FieldGrid170
{
public:
    /** @brief Start with default emission settings. */
    FieldGridEmitter170()
    {
        trail_spacing = 1.0f;
        trail_scale = 0;
        primary_emitter = 0;
        emission_kind = 0;
        trail_color_mode = 0;
        primary_emission_count = 1;
        secondary_emitter = 0;
        secondary_emission_count = 1;
        trail_mode = 0;
        skip_frame_playback = 0;
        track_bounds = 1;
    }

    virtual ~FieldGridEmitter170()
    {
    }

    // Grid slot overrides; their bodies are still free functions at the slot addresses.
    virtual void func_slot0c();

    virtual void advance_into_batch(s32 capacity, void* output, s32 preserve_row_vector);

    virtual void func_002729B0();

    virtual void func_slot20();

    virtual void func_slot28();

    virtual void func_slot2c();

    virtual void func_slot40();

    virtual void func_slot44();

    virtual void func_slot48();

    virtual void func_slot4c();

    virtual void func_slot50();

    virtual void func_slot54();

    /**
     * @brief Set the grid's primary linked emitter.
     * @param value Emitter to store.
     */
    void set_primary_emitter(LibClass173990* value);

    /**
     * @brief Return the grid's primary linked emitter.
     * @return Stored emitter.
     */
    LibClass173990* get_primary_emitter() const;

    /**
     * @brief Set the entry count for primary emission.
     * @param value Entry count.
     */
    void set_primary_emission_count(u8 value);

    /**
     * @brief Select the vectors supplied to primary emission.
     * @param value Bits selecting position, first offset, second offset and color.
     */
    void set_primary_emission_flags(u8 value);

    /**
     * @brief Set the grid's secondary linked emitter.
     * @param value Emitter to store.
     */
    void set_secondary_emitter(LibClass173990* value);

    /**
     * @brief Return the grid's secondary linked emitter.
     * @return Stored emitter.
     */
    LibClass173990* get_secondary_emitter() const;

    /**
     * @brief Set the entry count for secondary emission.
     * @param value Entry count.
     */
    void set_secondary_emission_count(u8 value);

    /**
     * @brief Select the vectors supplied to secondary emission.
     * @param value Bits selecting position, first offset, second offset and color.
     */
    void set_secondary_emission_flags(u8 value);

    /**
     * @brief Set the scale applied to the first secondary-emission offset.
     * @param value Offset scale.
     */
    void set_secondary_emission_scale(float value);

    /**
     * @brief Position a secondary row using optional linear and angular steps.
     * @param cell Cell supplying the initial position and color.
     * @param row First secondary element of the row.
     * @param index Nonzero to put the particle size in each stepped element's control vector.
     * @param position_step Displacement subtracted per element, or null to copy the cell position.
     * @param angle_pair Initial two angles in radians, or null for linear stepping only.
     * @param axis_radii Initial per-axis radii used with the two angles.
     * @param angle_step Change subtracted from the two angles per element.
     * @param radius_step Change subtracted from the three radii per element.
     */
    void position_secondary_row(FieldGridCell170* cell, FieldGridSubElement* row, s32 index,
                                const FieldVector4* position_step, const FieldVector4* angle_pair, const FieldVector4* axis_radii,
                                const FieldVector4* angle_step, const FieldVector4* radius_step);

    /**
     * @brief Emit entries through the primary linked emitter.
     * @param position Position transformed when the position flag is set.
     * @param first_offset First offset, transformed when its flag is set.
     * @param second_offset Second offset, transformed when its flag is set.
     * @param color_scale Color multiplier used when its flag is set.
     */
    void emit_primary_entries(const LibVector4* position, const LibVector4* first_offset, const LibVector4* second_offset,
                              const LibVector4* color_scale);

    /**
     * @brief Emit entries through the secondary linked emitter.
     * @param position Position transformed when the position flag is set.
     * @param first_offset First offset, transformed when its flag is set. Its fourth component receives the grid value after emission.
     * @param second_offset Second offset, transformed when its flag is set.
     * @param color_scale Color multiplier used when its flag is set.
     */
    void emit_secondary_entries(const LibVector4* position, LibVector4* first_offset, const LibVector4* second_offset,
                                const LibVector4* color_scale);

    /**
     * @brief Copy another grid's size and settings, reallocating this grid to match.
     * @param other Grid to copy.
     */
    void copy_settings(const FieldGridEmitter170* other);

    /**
     * @brief Restart the cell's particle script, then position its trail row.
     * @param cell Cell whose script is restarted.
     * @param row First secondary element of the row.
     * @param index Value passed through to the row handler.
     * @param position_step Displacement subtracted per row element.
     * @param angle_pair Optional angle pair used by the row handler.
     * @param axis_radii Initial per-axis radii used with the angle pair.
     * @param angle_step Per-row change to the angle pair.
     * @param radius_step Change subtracted from the radii per row element.
     */
    void field_prepare_cell_row(FieldGridCell170* cell, FieldGridSubElement* row, s32 index, const FieldVector4* position_step, const FieldVector4* angle_pair,
                                const FieldVector4* axis_radii, const FieldVector4* angle_step, const FieldVector4* radius_step);

    /**
     * @brief Restart the cell's particle script, then fill its trail row.
     * @param cell Cell whose script is restarted.
     * @param row First secondary element of the row.
     * @param index Value passed through to the row handler.
     * @param source Vector supplied to the row handler.
     */
    void field_prepare_cell_row_from_vector(FieldGridCell170* cell, FieldGridSubElement* row, s32 index, const FieldVector4* source);

    /**
     * @brief Advance active cells' frame vectors and playback state into an output batch.
     * @param capacity Output-entry budget, counted in steps of the grid column count.
     * @param output Output records, with each cell written at the start of its row.
     * @param preserve_row_vector Nonzero to retain the saved xyz components in the first secondary element.
     */
    void field_update_grid_frame_vectors(s32 capacity, FieldGridOutputRecord* output, s32 preserve_row_vector);

    /**
     * @brief Fill a row of secondary elements from a cell (or an explicit vector).
     * @param cell Cell whose vectors are copied.
     * @param row First secondary element of the row.
     * @param index Unused.
     * @param source Vector copied to each element, or null to use the cell's.
     */
    void fill_secondary_row(FieldGridCell170* cell, FieldGridSubElement* row, s32 index, const FieldVector4* source);

    float particle_size;
    s32 cursor;
    float emission_value;
    float trail_alpha_step;
    float trail_spacing;
    float secondary_emission_interval;
    float secondary_emission_scale;
    float trail_scale;
    LibClass173990* primary_emitter;
    u8 emission_kind;
    u8 trail_color_mode;
    u8 primary_emission_flags;
    u8 primary_emission_count;
    LibClass173990* secondary_emitter;
    u8 secondary_emission_flags;
    u8 secondary_emission_count;
    u8 trail_mode;
    u8 skip_frame_playback;
    u8 unk58[8];
    FieldVector4 transform_rows[4];
    FieldGridFrameHeader* frame_header;
    FieldGridFrameRecord* frame_records;
};

/** Partial FieldGridEmitter170 with vtable D_158930 in main data: a grid run by a script of opcodes and vector operands, which it owns unless the script is borrowed. */
class FieldScriptedParticles : public FieldGridEmitter170
{
public:
    /** @brief Start with no storage. */
    FieldScriptedParticles();

    /** @brief Release the script unless it is borrowed. */
    virtual ~FieldScriptedParticles();

    // Grid slot overrides; their bodies are still free functions at the slot addresses.
    virtual void func_slot0c();

    virtual s32 func_slot18(s32 capacity, void* output);

    virtual void func_slot28();

    virtual void func_slot2c();

    virtual void func_slot40();

    virtual void func_slot44();

    /**
     * @brief Append a script step while there is room for it.
     * @param opcode Step opcode.
     * @param operand Optional step operand.
     */
    void append_script_step(u8 opcode, const FieldVec4B* operand);

    /**
     * @brief Copy another grid's size, emission settings and storage settings: FieldScriptedParticles's settings copy (vtable
     *        slot 0xB4).
     * @param other Grid to copy.
     */
    void copy_settings(const FieldScriptedParticles* other);

    u8* script_opcodes;
    FieldVec4B* script_operands;
    void* lights;
    void* colliders;
    s32 script_capacity;
    s32 script_length;
    u8 swirl;
    bool borrowed_script;
};

/** Partial grid of FieldGridCell120 cells with vtable D_158D00 in main data. */
class FieldGrid120 : public FieldGrid
{
public:
    /** @brief Start with no storage. */
    FieldGrid120();

    /** @brief Release the cells, the bit set and the secondary elements. */
    virtual ~FieldGrid120();

    // Grid slot overrides; their bodies are still free functions at the slot addresses.
    virtual void* row_at(s32 index);

    virtual void* cell_at(s32 row, s32 column);

    virtual FieldGridBitset* func_slot30();

    virtual void func_slot34();

    virtual void func_slot38();

    virtual s32 selected_cell();

    virtual void func_slot48();

    virtual void resize(s32 rows, s32 columns);

    /**
     * @brief Get a cell's frame motion, which ends the cell.
     * @param index Cell index.
     * @return The frame motion, or null when the cell address is null.
     */
    void* get_frame_motion(s32 index);

    /**
     * @brief Get a cell.
     * @param index Cell index.
     * @return The cell.
     */
    FieldGridCell120* get_cell(s32 index);

    /**
     * @brief Get one of a cell's trail elements.
     * @param row Cell index.
     * @param column Element index within the cell's row.
     * @return The trail element.
     */
    FieldGridSubElementData* get_row_element(s32 row, s32 column);

    /**
     * @brief Get the bit set of active cells.
     * @return The bit set.
     */
    FieldGridBitset* get_active();

    /**
     * @brief Get the cell count.
     * @return Cell count.
     */
    s32 get_cell_count();

    /**
     * @brief Get the column count: the cell plus its trail elements.
     * @return Column count.
     */
    s32 get_columns();

    /**
     * @brief Report which cell features the grid's cells carry; each larger cell layout adds a bit.
     * @return Feature bits.
     */
    u32 cell_features();

    /**
     * @brief Test whether the cells are allocated.
     * @return Whether the cells are allocated.
     */
    bool has_cells();

    /**
     * @brief Copy another grid's size and reallocate this grid to match.
     * @param other Grid whose size is copied.
     */
    void copy_settings(const FieldGrid120* other);

    /**
     * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
     * @param new_cell_count Cell count.
     * @param new_columns Secondary elements per cell plus one.
     */
    void reallocate(s32 new_cell_count, s32 new_columns);

    FieldGridCell120* cells;
    FieldGridCell120* cell_storage;
    FieldGridBitset* active;
    FieldGridSubElementData* rows;
    FieldGridSubElement* row_storage;
};

/** Partial grid of FieldGridCellB0 cells with vtable D_158C30 in main data. */
class FieldGridB0 : public FieldGrid
{
public:
    /** @brief Start with no storage. */
    FieldGridB0();

    /** @brief Release the cells, the bit set and the secondary elements. */
    virtual ~FieldGridB0();

    // Grid slot overrides; their bodies are still free functions at the slot addresses.
    virtual void* row_at(s32 index);

    virtual void* cell_at(s32 row, s32 column);

    virtual FieldGridBitset* func_slot30();

    virtual void func_slot34();

    virtual void func_slot38();

    virtual s32 selected_cell();

    virtual void func_slot48();

    virtual void resize(s32 rows, s32 columns);

    /**
     * @brief Get a cell.
     * @param index Cell index.
     * @return The cell.
     */
    FieldGridCellB0* get_cell(s32 index);

    /**
     * @brief Get one of a cell's trail elements.
     * @param row Cell index.
     * @param column Element index within the cell's row.
     * @return The trail element.
     */
    FieldGridSubElementData* get_row_element(s32 row, s32 column);

    /**
     * @brief Get the bit set of active cells.
     * @return The bit set.
     */
    FieldGridBitset* get_active();

    /**
     * @brief Get the cell count.
     * @return Cell count.
     */
    s32 get_cell_count();

    /**
     * @brief Get the column count: the cell plus its trail elements.
     * @return Column count.
     */
    s32 get_columns();

    /**
     * @brief Report which cell features the grid's cells carry; each larger cell layout adds a bit.
     * @return Feature bits.
     */
    u32 cell_features();

    /**
     * @brief Test whether the cells are allocated.
     * @return Whether the cells are allocated.
     */
    bool has_cells();

    /**
     * @brief Copy another grid's size and reallocate this grid to match.
     * @param other Grid whose size is copied.
     */
    void copy_settings(const FieldGridB0* other);

    /**
     * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
     * @param new_cell_count Cell count.
     * @param new_columns Secondary elements per cell plus one.
     */
    void reallocate(s32 new_cell_count, s32 new_columns);

    FieldGridCellB0* cells;
    FieldGridCellB0* cell_storage;
    FieldGridBitset* active;
    FieldGridSubElementData* rows;
    FieldGridSubElement* row_storage;
};

/** Partial grid of FieldGridCell90 cells with vtable D_158B60 in main data. */
class FieldGrid90 : public FieldGrid
{
public:
    /** @brief Start with no storage. */
    FieldGrid90();

    /** @brief Release the cells, the bit set and the secondary elements. */
    virtual ~FieldGrid90();

    // Grid slot overrides; their bodies are still free functions at the slot addresses.
    virtual void* row_at(s32 index);

    virtual void* cell_at(s32 row, s32 column);

    virtual FieldGridBitset* func_slot30();

    virtual void func_slot34();

    virtual void func_slot38();

    virtual s32 selected_cell();

    virtual void func_slot48();

    virtual void resize(s32 rows, s32 columns);

    /**
     * @brief Get a cell.
     * @param index Cell index.
     * @return The cell.
     */
    FieldGridCell90* get_cell(s32 index);

    /**
     * @brief Get one of a cell's trail elements.
     * @param row Cell index.
     * @param column Element index within the cell's row.
     * @return The trail element.
     */
    FieldGridSubElementData* get_row_element(s32 row, s32 column);

    /**
     * @brief Get the bit set of active cells.
     * @return The bit set.
     */
    FieldGridBitset* get_active();

    /**
     * @brief Get the cell count.
     * @return Cell count.
     */
    s32 get_cell_count();

    /**
     * @brief Get the column count: the cell plus its trail elements.
     * @return Column count.
     */
    s32 get_columns();

    /**
     * @brief Report which cell features the grid's cells carry; each larger cell layout adds a bit.
     * @return Feature bits.
     */
    u32 cell_features();

    /**
     * @brief Test whether the cells are allocated.
     * @return Whether the cells are allocated.
     */
    bool has_cells();

    /**
     * @brief Copy another grid's size and reallocate this grid to match.
     * @param other Grid whose size is copied.
     */
    void copy_settings(const FieldGrid90* other);

    /**
     * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
     * @param new_cell_count Cell count.
     * @param new_columns Secondary elements per cell plus one.
     */
    void reallocate(s32 new_cell_count, s32 new_columns);

    FieldGridCell90* cells;
    FieldGridCell90* cell_storage;
    FieldGridBitset* active;
    FieldGridSubElementData* rows;
    FieldGridSubElement* row_storage;
};

/** Partial grid of FieldGridCell60 cells with vtable D_158A90 in main data. */
class FieldGrid60 : public FieldGrid
{
public:
    /** @brief Start with no storage. */
    FieldGrid60();

    /** @brief Release the cells, the bit set and the secondary elements. */
    virtual ~FieldGrid60();

    // Grid slot overrides; their bodies are still free functions at the slot addresses.
    virtual void* row_at(s32 index);

    virtual void* cell_at(s32 row, s32 column);

    virtual FieldGridBitset* func_slot30();

    virtual void func_slot34();

    virtual void func_slot38();

    virtual s32 selected_cell();

    virtual void func_slot48();

    virtual void resize(s32 rows, s32 columns);

    /**
     * @brief Get a cell.
     * @param index Cell index.
     * @return The cell.
     */
    FieldGridCell60* get_cell(s32 index);

    /**
     * @brief Get one of a cell's trail elements.
     * @param row Cell index.
     * @param column Element index within the cell's row.
     * @return The trail element.
     */
    FieldGridSubElementData* get_row_element(s32 row, s32 column);

    /**
     * @brief Get the bit set of active cells.
     * @return The bit set.
     */
    FieldGridBitset* get_active();

    /**
     * @brief Get the cell count.
     * @return Cell count.
     */
    s32 get_cell_count();

    /**
     * @brief Get the column count: the cell plus its trail elements.
     * @return Column count.
     */
    s32 get_columns();

    /**
     * @brief Report which cell features the grid's cells carry; each larger cell layout adds a bit.
     * @return Feature bits.
     */
    u32 cell_features();

    /**
     * @brief Test whether the cells are allocated.
     * @return Whether the cells are allocated.
     */
    bool has_cells();

    /**
     * @brief Copy another grid's size and reallocate this grid to match.
     * @param other Grid whose size is copied.
     */
    void copy_settings(const FieldGrid60* other);

    /**
     * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
     * @param new_cell_count Cell count.
     * @param new_columns Secondary elements per cell plus one.
     */
    void reallocate(s32 new_cell_count, s32 new_columns);

    FieldGridCell60* cells;
    FieldGridCell60* cell_storage;
    FieldGridBitset* active;
    FieldGridSubElementData* rows;
    FieldGridSubElement* row_storage;
};

class FieldGridSubElement;

/** Partial FieldGrid120 with vtable D_157AF0 in main data. */
class FieldGridEmitter120 : public FieldGrid120
{
public:
    /** @brief Start with default emission settings. */
    FieldGridEmitter120()
    {
        trail_spacing = 1.0f;
        trail_scale = 0;
        primary_emitter = 0;
        emission_kind = 0;
        trail_color_mode = 0;
        primary_emission_count = 1;
        secondary_emitter = 0;
        secondary_emission_count = 1;
        trail_mode = 0;
        skip_frame_playback = 0;
        track_bounds = 1;
    }

    virtual ~FieldGridEmitter120()
    {
    }

    // Grid slot overrides; their bodies are still free functions at the slot addresses.
    virtual void func_slot0c();

    virtual void advance_into_batch(s32 capacity, void* output, s32 preserve_row_vector);

    virtual void func_002729B0();

    virtual void func_slot20();

    virtual void func_slot28();

    virtual void func_slot2c();

    virtual void func_slot40();

    virtual void func_slot44();

    virtual void func_slot48();

    virtual void func_slot4c();

    virtual void func_slot50();

    virtual void func_slot54();

    /**
     * @brief Set the grid's primary linked emitter.
     * @param value Emitter to store.
     */
    void set_primary_emitter(LibClass173990* value);

    /**
     * @brief Return the grid's primary linked emitter.
     * @return Stored emitter.
     */
    LibClass173990* get_primary_emitter() const;

    /**
     * @brief Set the number of entries generated by primary emission.
     * @param value Entry count.
     */
    void set_primary_emission_count(u8 value);

    /**
     * @brief Set the optional inputs supplied to primary emission.
     * @param value Input flags.
     */
    void set_primary_emission_flags(u8 value);

    /**
     * @brief Set the grid's secondary linked emitter.
     * @param value Emitter to store.
     */
    void set_secondary_emitter(LibClass173990* value);

    /**
     * @brief Return the grid's secondary linked emitter.
     * @return Stored emitter.
     */
    LibClass173990* get_secondary_emitter() const;

    /**
     * @brief Set the number of entries generated by secondary emission.
     * @param value Entry count.
     */
    void set_secondary_emission_count(u8 value);

    /**
     * @brief Set the optional inputs supplied to secondary emission.
     * @param value Input flags.
     */
    void set_secondary_emission_flags(u8 value);

    /**
     * @brief Set the scale applied to the first secondary-emission offset.
     * @param value Offset scale.
     */
    void set_secondary_emission_scale(float value);

    /**
     * @brief Emit entries through the primary linked emitter.
     * @param position Position transformed when the position flag is set.
     * @param first_offset First offset, transformed when its flag is set.
     * @param second_offset Second offset, transformed when its flag is set.
     * @param color_scale Color multiplier used when its flag is set.
     */
    void emit_primary_entries(const LibVector4* position, const LibVector4* first_offset, const LibVector4* second_offset,
                              const LibVector4* color_scale);

    /**
     * @brief Emit entries through the secondary linked emitter.
     * @param position Position transformed when the position flag is set.
     * @param first_offset First offset, transformed when its flag is set. Its fourth component receives the grid value after emission.
     * @param second_offset Second offset, transformed when its flag is set.
     * @param color_scale Color multiplier used when its flag is set.
     */
    void emit_secondary_entries(const LibVector4* position, LibVector4* first_offset, const LibVector4* second_offset,
                                const LibVector4* color_scale);

    /**
     * @brief Copy another grid's size and settings, reallocating this grid to match.
     * @param other Grid to copy.
     */
    void copy_settings(const FieldGridEmitter120* other);

    /**
     * @brief Fill a row of secondary elements from a cell (or an explicit vector).
     * @param cell Cell whose vectors are copied.
     * @param row First secondary element of the row.
     * @param index Unused.
     * @param source Vector copied to each element, or null to use the cell's.
     */
    void fill_secondary_row(FieldGridCell120* cell, FieldGridSubElement* row, s32 index, const FieldVector4* source);

    float particle_size;
    s32 cursor;
    float emission_value;
    float trail_alpha_step;
    float trail_spacing;
    float secondary_emission_interval;
    float secondary_emission_scale;
    float trail_scale;
    LibClass173990* primary_emitter;
    u8 emission_kind;
    u8 trail_color_mode;
    u8 primary_emission_flags;
    u8 primary_emission_count;
    LibClass173990* secondary_emitter;
    u8 secondary_emission_flags;
    u8 secondary_emission_count;
    u8 trail_mode;
    u8 skip_frame_playback;
    u8 unk58[8];
    FieldVector4 transform_rows[4];
    u8* frame_header;
    FieldGridFrameRecord* frame_records;
};

/** Partial FieldGridB0 with vtable D_157E30 in main data. */
class FieldGridEmitterB0 : public FieldGridB0
{
public:
    /** @brief Start with default emission settings. */
    FieldGridEmitterB0()
    {
        trail_spacing = 1.0f;
        trail_scale = 0;
        primary_emitter = 0;
        emission_kind = 0;
        trail_color_mode = 0;
        primary_emission_count = 1;
        secondary_emitter = 0;
        secondary_emission_count = 1;
        trail_mode = 0;
        skip_frame_playback = 0;
        track_bounds = 1;
    }

    virtual ~FieldGridEmitterB0()
    {
    }

    // Grid slot overrides; their bodies are still free functions at the slot addresses.
    virtual void func_slot0c();

    virtual void advance_into_batch(s32 capacity, void* output, s32 preserve_row_vector);

    virtual void func_002729B0();

    virtual void func_slot20();

    virtual void func_slot28();

    virtual void func_slot2c();

    virtual void func_slot40();

    virtual void func_slot44();

    virtual void func_slot48();

    virtual void func_slot4c();

    virtual void func_slot50();

    virtual void func_slot54();

    /**
     * @brief Set the grid's primary linked emitter.
     * @param value Emitter to store.
     */
    void set_primary_emitter(LibClass173990* value);

    /**
     * @brief Return the grid's primary linked emitter.
     * @return Stored emitter.
     */
    LibClass173990* get_primary_emitter() const;

    /**
     * @brief Set the number of entries generated by primary emission.
     * @param value Entry count.
     */
    void set_primary_emission_count(u8 value);

    /**
     * @brief Set the optional inputs supplied to primary emission.
     * @param value Input flags.
     */
    void set_primary_emission_flags(u8 value);

    /**
     * @brief Set the grid's secondary linked emitter.
     * @param value Emitter to store.
     */
    void set_secondary_emitter(LibClass173990* value);

    /**
     * @brief Return the grid's secondary linked emitter.
     * @return Stored emitter.
     */
    LibClass173990* get_secondary_emitter() const;

    /**
     * @brief Set the number of entries generated by secondary emission.
     * @param value Entry count.
     */
    void set_secondary_emission_count(u8 value);

    /**
     * @brief Set the optional inputs supplied to secondary emission.
     * @param value Input flags.
     */
    void set_secondary_emission_flags(u8 value);

    /**
     * @brief Set the scale applied to the first secondary-emission offset.
     * @param value Offset scale.
     */
    void set_secondary_emission_scale(float value);

    /**
     * @brief Position a secondary row using optional linear and angular steps.
     * @param cell Cell supplying the initial position and color.
     * @param row First secondary element of the row.
     * @param index Nonzero to put the particle size in each stepped element's control vector.
     * @param position_step Displacement subtracted per element, or null to copy the cell position.
     * @param angle_pair Initial two angles in radians, or null for linear stepping only.
     * @param axis_radii Initial per-axis radii used with the two angles.
     * @param angle_step Change subtracted from the two angles per element.
     * @param radius_step Change subtracted from the three radii per element.
     */
    void position_secondary_row(FieldGridCellB0* cell, FieldGridSubElement* row, s32 index,
                                const FieldVector4* position_step, const FieldVector4* angle_pair, const FieldVector4* axis_radii,
                                const FieldVector4* angle_step, const FieldVector4* radius_step);

    /**
     * @brief Emit entries through the primary linked emitter.
     * @param position Position transformed when the position flag is set.
     * @param first_offset First offset, transformed when its flag is set.
     * @param second_offset Second offset, transformed when its flag is set.
     * @param color_scale Color multiplier used when its flag is set.
     */
    void emit_primary_entries(const LibVector4* position, const LibVector4* first_offset, const LibVector4* second_offset,
                              const LibVector4* color_scale);

    /**
     * @brief Emit entries through the secondary linked emitter.
     * @param position Position transformed when the position flag is set.
     * @param first_offset First offset, transformed when its flag is set. Its fourth component receives the grid value after emission.
     * @param second_offset Second offset, transformed when its flag is set.
     * @param color_scale Color multiplier used when its flag is set.
     */
    void emit_secondary_entries(const LibVector4* position, LibVector4* first_offset, const LibVector4* second_offset,
                                const LibVector4* color_scale);

    /**
     * @brief Fill a row of secondary elements from a cell (or an explicit vector).
     * @param cell Cell whose vectors are copied.
     * @param row First secondary element of the row.
     * @param index Unused.
     * @param source Vector copied to each element, or null to use the cell's.
     */
    void fill_secondary_row(FieldGridCellB0* cell, FieldGridSubElement* row, s32 index, const FieldVector4* source);

    /**
     * @brief Copy another grid's size and settings, reallocating this grid to match.
     * @param other Grid to copy.
     */
    void copy_settings(const FieldGridEmitterB0* other);

    float particle_size;
    s32 cursor;
    float emission_value;
    float trail_alpha_step;
    float trail_spacing;
    float secondary_emission_interval;
    float secondary_emission_scale;
    float trail_scale;
    LibClass173990* primary_emitter;
    u8 emission_kind;
    u8 trail_color_mode;
    u8 primary_emission_flags;
    u8 primary_emission_count;
    LibClass173990* secondary_emitter;
    u8 secondary_emission_flags;
    u8 secondary_emission_count;
    u8 trail_mode;
    u8 skip_frame_playback;
    u8 unk58[8];
    FieldVector4 transform_rows[4];
    u8* frame_header;
    FieldGridFrameRecord* frame_records;
};

/** Partial FieldGrid90 with vtable D_158170 in main data. */
class FieldGridEmitter90 : public FieldGrid90
{
public:
    /** @brief Start with default emission settings. */
    FieldGridEmitter90()
    {
        trail_spacing = 1.0f;
        trail_scale = 0;
        primary_emitter = 0;
        emission_kind = 0;
        trail_color_mode = 0;
        primary_emission_count = 1;
        secondary_emitter = 0;
        secondary_emission_count = 1;
        trail_mode = 0;
        skip_frame_playback = 0;
        track_bounds = 1;
    }

    virtual ~FieldGridEmitter90()
    {
    }

    // Grid slot overrides; their bodies are still free functions at the slot addresses.
    virtual void func_slot0c();

    virtual void advance_into_batch(s32 capacity, void* output, s32 preserve_row_vector);

    virtual void func_002729B0();

    virtual void func_slot20();

    virtual void func_slot28();

    virtual void func_slot2c();

    virtual void func_slot40();

    virtual void func_slot44();

    virtual void func_slot48();

    virtual void func_slot4c();

    virtual void func_slot50();

    virtual void func_slot54();

    /**
     * @brief Set the grid's primary linked emitter.
     * @param value Emitter to store.
     */
    void set_primary_emitter(LibClass173990* value);

    /**
     * @brief Return the grid's primary linked emitter.
     * @return Stored emitter.
     */
    LibClass173990* get_primary_emitter() const;

    /**
     * @brief Set the number of entries generated by primary emission.
     * @param value Entry count.
     */
    void set_primary_emission_count(u8 value);

    /**
     * @brief Set the optional inputs supplied to primary emission.
     * @param value Input flags.
     */
    void set_primary_emission_flags(u8 value);

    /**
     * @brief Set the grid's secondary linked emitter.
     * @param value Emitter to store.
     */
    void set_secondary_emitter(LibClass173990* value);

    /**
     * @brief Return the grid's secondary linked emitter.
     * @return Stored emitter.
     */
    LibClass173990* get_secondary_emitter() const;

    /**
     * @brief Set the number of entries generated by secondary emission.
     * @param value Entry count.
     */
    void set_secondary_emission_count(u8 value);

    /**
     * @brief Set the optional inputs supplied to secondary emission.
     * @param value Input flags.
     */
    void set_secondary_emission_flags(u8 value);

    /**
     * @brief Set the scale applied to the first secondary-emission offset.
     * @param value Offset scale.
     */
    void set_secondary_emission_scale(float value);

    /**
     * @brief Position a secondary row using optional linear and angular steps.
     * @param cell Cell supplying the initial position and color.
     * @param row First secondary element of the row.
     * @param index Nonzero to put the particle size in each stepped element's control vector.
     * @param position_step Displacement subtracted per element, or null to copy the cell position.
     * @param angle_pair Initial two angles in radians, or null for linear stepping only.
     * @param axis_radii Initial per-axis radii used with the two angles.
     * @param angle_step Change subtracted from the two angles per element.
     * @param radius_step Change subtracted from the three radii per element.
     */
    void position_secondary_row(FieldGridCell90* cell, FieldGridSubElement* row, s32 index,
                                const FieldVector4* position_step, const FieldVector4* angle_pair, const FieldVector4* axis_radii,
                                const FieldVector4* angle_step, const FieldVector4* radius_step);

    /**
     * @brief Emit entries through the primary linked emitter.
     * @param position Position transformed when the position flag is set.
     * @param first_offset First offset, transformed when its flag is set.
     * @param second_offset Second offset, transformed when its flag is set.
     * @param color_scale Color multiplier used when its flag is set.
     */
    void emit_primary_entries(const LibVector4* position, const LibVector4* first_offset, const LibVector4* second_offset,
                              const LibVector4* color_scale);

    /**
     * @brief Emit entries through the secondary linked emitter.
     * @param position Position transformed when the position flag is set.
     * @param first_offset First offset, transformed when its flag is set. Its fourth component receives the grid value after emission.
     * @param second_offset Second offset, transformed when its flag is set.
     * @param color_scale Color multiplier used when its flag is set.
     */
    void emit_secondary_entries(const LibVector4* position, LibVector4* first_offset, const LibVector4* second_offset,
                                const LibVector4* color_scale);

    /**
     * @brief Fill a row of secondary elements from a cell (or an explicit vector).
     * @param cell Cell whose vectors are copied.
     * @param row First secondary element of the row.
     * @param index Unused.
     * @param source Vector copied to each element, or null to use the cell's.
     */
    void fill_secondary_row(FieldGridCell90* cell, FieldGridSubElement* row, s32 index, const FieldVector4* source);

    /**
     * @brief Copy another grid's size and settings, reallocating this grid to match.
     * @param other Grid to copy.
     */
    void copy_settings(const FieldGridEmitter90* other);

    float particle_size;
    s32 cursor;
    float emission_value;
    float trail_alpha_step;
    float trail_spacing;
    float secondary_emission_interval;
    float secondary_emission_scale;
    float trail_scale;
    LibClass173990* primary_emitter;
    u8 emission_kind;
    u8 trail_color_mode;
    u8 primary_emission_flags;
    u8 primary_emission_count;
    LibClass173990* secondary_emitter;
    u8 secondary_emission_flags;
    u8 secondary_emission_count;
    u8 trail_mode;
    u8 skip_frame_playback;
    u8 unk58[8];
    FieldVector4 transform_rows[4];
    u8* frame_header;
    FieldGridFrameRecord* frame_records;
};

/** Partial FieldGrid60 with vtable D_158720 in main data. */
class FieldGridEmitter60 : public FieldGrid60
{
public:
    /** @brief Start with default emission settings. */
    FieldGridEmitter60()
    {
        trail_spacing = 1.0f;
        trail_scale = 0;
        primary_emitter = 0;
        emission_kind = 0;
        trail_color_mode = 0;
        primary_emission_count = 1;
        secondary_emitter = 0;
        secondary_emission_count = 1;
        trail_mode = 0;
        skip_frame_playback = 0;
        track_bounds = 1;
    }

    virtual ~FieldGridEmitter60()
    {
    }

    // Grid slot overrides; their bodies are still free functions at the slot addresses.
    virtual void func_slot0c();

    virtual void advance_into_batch(s32 capacity, void* output, s32 preserve_row_vector);

    virtual void func_002729B0();

    virtual void func_slot20();

    virtual void func_slot28();

    virtual void func_slot2c();

    virtual void func_slot40();

    virtual void func_slot44();

    virtual void func_slot48();

    virtual void func_slot4c();

    virtual void func_slot50();

    virtual void func_slot54();

    /**
     * @brief Position a secondary row using optional linear and angular steps.
     * @param cell Cell supplying the initial position and color.
     * @param row First secondary element of the row.
     * @param index Nonzero to put the particle size in each stepped element's control vector.
     * @param position_step Displacement subtracted per element, or null to copy the cell position.
     * @param angle_pair Initial two angles in radians, or null for linear stepping only.
     * @param axis_radii Initial per-axis radii used with the two angles.
     * @param angle_step Change subtracted from the two angles per element.
     * @param radius_step Change subtracted from the three radii per element.
     */
    void position_secondary_row(FieldGridCell60* cell, FieldGridSubElement* row, s32 index,
                                const FieldVector4* position_step, const FieldVector4* angle_pair, const FieldVector4* axis_radii,
                                const FieldVector4* angle_step, const FieldVector4* radius_step);

    /**
     * @brief Fill a row of secondary elements from a cell (or an explicit vector).
     * @param cell Cell whose vectors are copied.
     * @param row First secondary element of the row.
     * @param index Unused.
     * @param source Vector copied to each element, or null to use the cell's.
     */
    void fill_secondary_row(FieldGridCell60* cell, FieldGridSubElement* row, s32 index, const FieldVector4* source);

    /**
     * @brief Copy another grid's size and settings, reallocating this grid to match.
     * @param other Grid to copy.
     */
    void copy_settings(const FieldGridEmitter60* other);

    float particle_size;
    s32 cursor;
    float emission_value;
    float trail_alpha_step;
    float trail_spacing;
    float secondary_emission_interval;
    float secondary_emission_scale;
    float trail_scale;
    LibClass173990* primary_emitter;
    u8 emission_kind;
    u8 trail_color_mode;
    u8 primary_emission_flags;
    u8 primary_emission_count;
    LibClass173990* secondary_emitter;
    u8 secondary_emission_flags;
    u8 secondary_emission_count;
    u8 trail_mode;
    u8 skip_frame_playback;
    u8 unk58[8];
    FieldVector4 transform_rows[4];
    u8* frame_header;
    FieldGridFrameRecord* frame_records;
};

/** Partial FieldGridEmitterB0 with vtable D_1577B0 in main data: kind-4 particles, pushed by the scene's lights and bounced off its colliders. */
class FieldKind4Particles : public FieldGridEmitterB0
{
public:
    /** @brief Clear the two words. */
    FieldKind4Particles()
    {
        lights = 0;
        colliders = 0;
    }

    virtual ~FieldKind4Particles()
    {
    }

    // Grid slot overrides; their bodies are still free functions at the slot addresses.
    virtual void func_slot0c();

    virtual s32 func_slot18(s32 capacity, void* output);

    u32 lights;
    u32 colliders;
};

/** Partial FieldGridEmitter120 with vtable D_157A20 in main data: kind-3 particles that swirl and fade their colour. */
class FieldKind3Particles : public FieldGridEmitter120
{
public:
    FieldKind3Particles()
    {
    }

    virtual ~FieldKind3Particles()
    {
    }

    // Grid slot overrides; their bodies are still free functions at the slot addresses.
    virtual s32 func_slot18(s32 capacity, void* output);
};

/** Partial FieldGridEmitterB0 with vtable D_157D60 in main data: kind-2 particles that fade their colour. */
class FieldKind2Particles : public FieldGridEmitterB0
{
public:
    FieldKind2Particles()
    {
    }

    virtual ~FieldKind2Particles()
    {
    }

    // Grid slot overrides; their bodies are still free functions at the slot addresses.
    virtual s32 func_slot18(s32 capacity, void* output);
};

/** Partial FieldGridEmitter90 with vtable D_1580A0 in main data: kind-1 particles that move without changing colour. */
class FieldKind1Particles : public FieldGridEmitter90
{
public:
    FieldKind1Particles()
    {
    }

    virtual ~FieldKind1Particles()
    {
    }

    // Grid slot overrides; their bodies are still free functions at the slot addresses.
    virtual s32 func_slot18(s32 capacity, void* output);
};

/** Partial FieldGridEmitter60 with vtable D_1583E0 in main data: kind-0 particles of shape 4, which stay where they are emitted. */
class FieldKind0Shape4Particles : public FieldGridEmitter60
{
public:
    FieldKind0Shape4Particles()
    {
    }

    virtual ~FieldKind0Shape4Particles()
    {
    }

    // Grid slot overrides; their bodies are still free functions at the slot addresses.
    virtual s32 func_slot18(s32 capacity, void* output);

    virtual void func_slot2c();
};

/** Partial FieldGridEmitter60 with vtable D_158650 in main data: kind-0 particles, which stay where they are emitted. */
class FieldKind0Particles : public FieldGridEmitter60
{
public:
    FieldKind0Particles()
    {
    }

    virtual ~FieldKind0Particles()
    {
    }

    // Grid slot overrides; their bodies are still free functions at the slot addresses.
    virtual s32 func_slot18(s32 capacity, void* output);

    virtual void func_slot2c();
};

/** Partial FieldKind4Particles with vtable D_1576E0 in main data. */
class FieldScaledKind4Particles : public FieldKind4Particles
{
public:
    FieldScaledKind4Particles()
    {
    }

    virtual ~FieldScaledKind4Particles()
    {
    }

    FieldEmitterScaleTrack scale;
};

/** Partial FieldKind3Particles with vtable D_157950 in main data. */
class FieldScaledKind3Particles : public FieldKind3Particles
{
public:
    FieldScaledKind3Particles()
    {
    }

    virtual ~FieldScaledKind3Particles()
    {
    }

    FieldEmitterScaleTrack scale;
};

/** Partial FieldKind2Particles with vtable D_157C90 in main data. */
class FieldScaledKind2Particles : public FieldKind2Particles
{
public:
    FieldScaledKind2Particles()
    {
    }

    virtual ~FieldScaledKind2Particles()
    {
    }

    FieldEmitterScaleTrack scale;
};

/** Partial FieldKind1Particles with vtable D_157FD0 in main data. */
class FieldScaledKind1Particles : public FieldKind1Particles
{
public:
    FieldScaledKind1Particles()
    {
    }

    virtual ~FieldScaledKind1Particles()
    {
    }

    FieldEmitterScaleTrack scale;
};

/** Partial FieldKind0Shape4Particles with vtable D_158310 in main data. */
class FieldScaledKind0Shape4Particles : public FieldKind0Shape4Particles
{
public:
    FieldScaledKind0Shape4Particles()
    {
    }

    virtual ~FieldScaledKind0Shape4Particles()
    {
    }

    // Grid slot overrides; their bodies are still free functions at the slot addresses.
    virtual void func_slot2c();

    FieldEmitterScaleTrack scale;
};

/** Partial FieldKind0Particles with vtable D_158580 in main data. */
class FieldScaledKind0Particles : public FieldKind0Particles
{
public:
    FieldScaledKind0Particles()
    {
    }

    virtual ~FieldScaledKind0Particles()
    {
    }

    // Grid slot overrides; their bodies are still free functions at the slot addresses.
    virtual void func_slot2c();

    FieldEmitterScaleTrack scale;
};

/** Partial FieldScaledKind4Particles with vtable D_157610 in main data. */
class FieldSceneKind4Particles : public FieldScaledKind4Particles
{
public:
    FieldSceneKind4Particles()
    {
    }

    virtual ~FieldSceneKind4Particles();

    // Grid slot overrides; their bodies are still free functions at the slot addresses.
    virtual void advance_into_batch(s32 capacity, void* output, s32 preserve_row_vector);

    virtual void resize(s32 rows, s32 columns);

    /**
     * @brief Resize the grid with the default heap selected.
     * @param rows Cell count.
     * @param columns Secondary elements per cell plus one.
     */
    void resize_on_default_heap(s32 rows, s32 columns);
};

/** Partial FieldScaledKind3Particles with vtable D_157880 in main data. */
class FieldSceneKind3Particles : public FieldScaledKind3Particles
{
public:
    FieldSceneKind3Particles()
    {
    }

    virtual ~FieldSceneKind3Particles();

    // Grid slot overrides; their bodies are still free functions at the slot addresses.
    virtual void advance_into_batch(s32 capacity, void* output, s32 preserve_row_vector);

    virtual void resize(s32 rows, s32 columns);

    /**
     * @brief Resize the grid with the default heap selected.
     * @param rows Cell count.
     * @param columns Secondary elements per cell plus one.
     */
    void resize_on_default_heap(s32 rows, s32 columns);
};

/**
 * Partial FieldScriptedParticles with vtable D_173F80 in main data (a Lib-region vtable; its destructor
 * slot points to the Lib copy at 0x441600).
 */
class FieldScaledScriptedParticles : public FieldScriptedParticles
{
public:
    FieldScaledScriptedParticles()
    {
    }

    virtual ~FieldScaledScriptedParticles()
    {
    }

    // Lib slot overrides kept out of line in Lib.
    virtual void func_slot40();

    virtual void func_slot44();

    FieldEmitterScaleTrack scale;
};

/** Partial FieldScaledScriptedParticles with vtable D_157540 in main data. */
class FieldSceneScriptedParticles : public FieldScaledScriptedParticles
{
public:
    FieldSceneScriptedParticles()
    {
    }

    virtual ~FieldSceneScriptedParticles();

    // Grid slot overrides; their bodies are still free functions at the slot addresses.
    virtual void advance_into_batch(s32 capacity, void* output, s32 preserve_row_vector);

    virtual void resize(s32 rows, s32 columns);

    /**
     * @brief Resize the grid with the default heap selected.
     * @param rows Cell count.
     * @param columns Secondary elements per cell plus one.
     */
    void resize_on_default_heap(s32 rows, s32 columns);
};

/** Partial FieldScaledKind2Particles with vtable D_157BC0 in main data. */
class FieldSceneKind2Particles : public FieldScaledKind2Particles
{
public:
    FieldSceneKind2Particles()
    {
    }

    virtual ~FieldSceneKind2Particles();

    // Grid slot overrides; their bodies are still free functions at the slot addresses.
    virtual void advance_into_batch(s32 capacity, void* output, s32 preserve_row_vector);

    virtual void resize(s32 rows, s32 columns);

    /**
     * @brief Resize the grid with the default heap selected.
     * @param rows Cell count.
     * @param columns Secondary elements per cell plus one.
     */
    void resize_on_default_heap(s32 rows, s32 columns);
};

/** Partial FieldScaledKind1Particles with vtable D_157F00 in main data. */
class FieldSceneKind1Particles : public FieldScaledKind1Particles
{
public:
    FieldSceneKind1Particles()
    {
    }

    virtual ~FieldSceneKind1Particles();

    // Grid slot overrides; their bodies are still free functions at the slot addresses.
    virtual void advance_into_batch(s32 capacity, void* output, s32 preserve_row_vector);

    virtual void resize(s32 rows, s32 columns);

    /**
     * @brief Resize the grid with the default heap selected.
     * @param rows Cell count.
     * @param columns Secondary elements per cell plus one.
     */
    void resize_on_default_heap(s32 rows, s32 columns);
};

/** Partial FieldScaledKind0Shape4Particles with vtable D_158240 in main data. */
class FieldSceneKind0Shape4Particles : public FieldScaledKind0Shape4Particles
{
public:
    FieldSceneKind0Shape4Particles()
    {
    }

    virtual ~FieldSceneKind0Shape4Particles();

    // Grid slot overrides; their bodies are still free functions at the slot addresses.
    virtual void advance_into_batch(s32 capacity, void* output, s32 preserve_row_vector);

    virtual void resize(s32 rows, s32 columns);

    /**
     * @brief Resize the grid with the default heap selected.
     * @param rows Cell count.
     * @param columns Secondary elements per cell plus one.
     */
    void resize_on_default_heap(s32 rows, s32 columns);
};

/** Partial FieldScaledKind0Particles with vtable D_1584B0 in main data. */
class FieldSceneKind0Particles : public FieldScaledKind0Particles
{
public:
    FieldSceneKind0Particles()
    {
    }

    virtual ~FieldSceneKind0Particles();

    // Grid slot overrides; their bodies are still free functions at the slot addresses.
    virtual void advance_into_batch(s32 capacity, void* output, s32 preserve_row_vector);

    virtual void resize(s32 rows, s32 columns);

    /**
     * @brief Resize the grid with the default heap selected.
     * @param rows Cell count.
     * @param columns Secondary elements per cell plus one.
     */
    void resize_on_default_heap(s32 rows, s32 columns);
};

#endif
