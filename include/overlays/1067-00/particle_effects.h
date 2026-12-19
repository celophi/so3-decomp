#ifndef SO3_OVERLAYS_1067_00_PARTICLE_EFFECTS_H
#define SO3_OVERLAYS_1067_00_PARTICLE_EFFECTS_H

#include "types.h"
#include "overlays/1067-00/field_sounds.h"
#include "overlays/1067-00/grid_effect.h"
#include "overlays/1067-00/grid_frame.h"
#include "overlays/1067-00/field_loader.h"

class FieldSparkParticleArray;
class FieldDebrisParticleArray;
class FieldSmokeParticleArray;
class FieldDustParticleArray;
class FieldTrailParticleArray;
class FieldBurstParticleArray;
struct FieldScaledImageModelView;
struct FieldTrailParticleBatchView;
struct FieldDustParticleBatchView;
struct FieldSparkParticleBatchView;
struct FieldSmokeParticleBatchView;
struct FieldDebrisParticleBatchView;
struct FieldVec4A;
struct FieldVec4B;

/** Partial source for the receiver's copied float state. */
typedef struct FieldScaledImageModelView
{
    u8 unk00[0xAF0];
    float sprite_scale;
} FieldScaledImageModelView;

/** Slot view of a particle batch, holding its cursor. */
typedef struct FieldBurstParticleBatchView
{
    /**
     * @brief Report the cell features the emitters may fill in.
     * @return The mask 3.
     */
    u32 feature_mask();

    /**
     * @brief Restart the batch at the first row.
     * @param model Image model starting the pass; unused.
     */
    void reset_cursor(FieldScaledImageModelView* model);

    /**
     * @brief Report how far the cells reach past their positions; image models add it to their bounds.
     * @return Always 2500.
     */
    float bounds_padding();

    /**
     * @brief Do nothing when an image model finishes a draw pass.
     */
    void finish_pass();

    /**
     * @brief Report how far the cells reach past their positions; image models add it to their bounds.
     * @return Always 100.
     */
    float batch_bounds_padding();

    /**
     * @brief Take a frame header and records without keeping them.
     * @param header Frame header.
     * @param records Frame records.
     */
    void ignore_frames(FieldGridFrameHeader* header, FieldGridFrameRecord* records);

    s32 func_00282750();

    s32 func_00282790();

    void func_00282820(float value);

    float func_00282830();

    u8 func_00282860();

    float func_002828A0();

    u8 unk00[0x28];
    s32 cursor;
} FieldBurstParticleBatchView;

/** Slot view of a particle batch, holding its cursor. */
typedef struct FieldTrailParticlesView
{
    /**
     * @brief Report the cell features the emitters may fill in.
     * @return The mask 3.
     */
    u32 feature_mask();

    /**
     * @brief Restart the batch at the first row.
     * @param model Image model starting the pass; unused.
     */
    void reset_cursor(FieldScaledImageModelView* model);

    /**
     * @brief Report how far the cells reach past their positions; image models add it to their bounds.
     * @return Always 2500.
     */
    float bounds_padding();

    u8 unk00[0x28];
    s32 cursor;
} FieldTrailParticlesView;

/** Slot view of a particle batch, holding its cursor. */
typedef struct FieldDustParticlesView
{
    /**
     * @brief Report the cell features the emitters may fill in.
     * @return The mask 3.
     */
    u32 feature_mask();

    /**
     * @brief Restart the batch at the first row.
     * @param model Image model starting the pass; unused.
     */
    void reset_cursor(FieldScaledImageModelView* model);

    /**
     * @brief Report how far the cells reach past their positions; image models add it to their bounds.
     * @return Always 2500.
     */
    float bounds_padding();

    u8 unk00[0x28];
    s32 cursor;
} FieldDustParticlesView;

/** Slot view of a particle batch, holding its cursor. */
typedef struct FieldSmokeParticlesView
{
    /**
     * @brief Report the cell features the emitters may fill in.
     * @return The mask 3.
     */
    u32 feature_mask();

    /**
     * @brief Restart the batch at the first row.
     * @param model Image model starting the pass; unused.
     */
    void reset_cursor(FieldScaledImageModelView* model);

    /**
     * @brief Report how far the cells reach past their positions; image models add it to their bounds.
     * @return Always 2500.
     */
    float bounds_padding();

    u8 unk00[0x28];
    s32 cursor;
} FieldSmokeParticlesView;

/** Slot view of a particle batch, holding its cursor. */
typedef struct FieldDebrisParticlesView
{
    /**
     * @brief Report the cell features the emitters may fill in.
     * @return The mask 3.
     */
    u32 feature_mask();

    /**
     * @brief Restart the batch at the first row.
     * @param model Image model starting the pass; unused.
     */
    void reset_cursor(FieldScaledImageModelView* model);

    /**
     * @brief Report how far the cells reach past their positions; image models add it to their bounds.
     * @return Always 2500.
     */
    float bounds_padding();

    u8 unk00[0x28];
    s32 cursor;
} FieldDebrisParticlesView;

/**
 * @brief Do nothing when an image model finishes a draw pass.
 * @param object Callback receiver.
 */
void trail_finish_pass(FieldTrailParticleBatchView* object);

/**
 * @brief Report how far the cells reach past their positions; image models add it to their bounds.
 * @param object Callback receiver.
 * @return Always 100.
 */
float trail_batch_bounds_padding(FieldTrailParticleBatchView* object);

/**
 * @brief Take a frame header and records without keeping them.
 * @param object Callback receiver.
 * @param header Frame header supplied by the caller.
 * @param records Frame records supplied by the caller.
 */
void trail_ignore_frames(FieldTrailParticleBatchView* object, FieldGridFrameHeader* header, FieldGridFrameRecord* records);

/**
 * @brief Report the default count for callback slot 0x80.
 * @param object Callback receiver.
 * @return Zero entries.
 */
s32 func_00282950(FieldTrailParticleBatchView* object);

/**
 * @brief Report the default count for callback slot 0x90.
 * @param object Callback receiver.
 * @return Zero entries.
 */
s32 func_00282990(FieldTrailParticleBatchView* object);

/**
 * @brief Leave the receiver unchanged for the scalar callback.
 * @param object Callback receiver.
 * @param value Scalar value supplied by the caller.
 */
void func_00282A20(FieldTrailParticleBatchView* object, float value);

/**
 * @brief Return the default floating-point value.
 * @param object Callback receiver.
 * @return Always 0.
 */
float func_00282A30(FieldTrailParticleBatchView* object);

/**
 * @brief Return the default floating-point value.
 * @param object Callback receiver.
 * @return Always 0.
 */
float func_00282AA0(FieldTrailParticleBatchView* object);

/**
 * @brief Report the default mode value.
 * @param object Callback receiver.
 * @return Always zero.
 */
u8 func_00282A60(FieldTrailParticleBatchView* object);

/**
 * @brief Do nothing when an image model finishes a draw pass.
 * @param object Callback receiver.
 */
void dust_finish_pass(FieldDustParticleBatchView* object);

/**
 * @brief Report how far the cells reach past their positions; image models add it to their bounds.
 * @param object Callback receiver.
 * @return Always 100.
 */
float dust_batch_bounds_padding(FieldDustParticleBatchView* object);

/**
 * @brief Take a frame header and records without keeping them.
 * @param object Callback receiver.
 * @param header Frame header supplied by the caller.
 * @param records Frame records supplied by the caller.
 */
void dust_ignore_frames(FieldDustParticleBatchView* object, FieldGridFrameHeader* header, FieldGridFrameRecord* records);

/**
 * @brief Report the default count for callback slot 0x80.
 * @param object Callback receiver.
 * @return Zero entries.
 */
s32 func_00282B50(FieldDustParticleBatchView* object);

/**
 * @brief Report the default count for callback slot 0x90.
 * @param object Callback receiver.
 * @return Zero entries.
 */
s32 func_00282B90(FieldDustParticleBatchView* object);

/**
 * @brief Leave the receiver unchanged for the scalar callback.
 * @param object Callback receiver.
 * @param value Scalar value supplied by the caller.
 */
void func_00282C20(FieldDustParticleBatchView* object, float value);

/**
 * @brief Return the default floating-point value.
 * @param object Callback receiver.
 * @return Always 0.
 */
float func_00282C30(FieldDustParticleBatchView* object);

/**
 * @brief Return the default floating-point value.
 * @param object Callback receiver.
 * @return Always 0.
 */
float func_00282CA0(FieldDustParticleBatchView* object);

/**
 * @brief Report the default mode value.
 * @param object Callback receiver.
 * @return Always zero.
 */
u8 func_00282C60(FieldDustParticleBatchView* object);

/**
 * @brief Do nothing when an image model finishes a draw pass.
 * @param object Callback receiver.
 */
void smoke_finish_pass(FieldSmokeParticleBatchView* object);

/**
 * @brief Report how far the cells reach past their positions; image models add it to their bounds.
 * @param object Callback receiver.
 * @return Always 100.
 */
float smoke_batch_bounds_padding(FieldSmokeParticleBatchView* object);

/**
 * @brief Take a frame header and records without keeping them.
 * @param object Callback receiver.
 * @param header Frame header supplied by the caller.
 * @param records Frame records supplied by the caller.
 */
void smoke_ignore_frames(FieldSmokeParticleBatchView* object, FieldGridFrameHeader* header, FieldGridFrameRecord* records);

/**
 * @brief Report the default count for callback slot 0x80.
 * @param object Callback receiver.
 * @return Zero entries.
 */
s32 func_00282D50(FieldSmokeParticleBatchView* object);

/**
 * @brief Report the default count for callback slot 0x90.
 * @param object Callback receiver.
 * @return Zero entries.
 */
s32 func_00282D90(FieldSmokeParticleBatchView* object);

/**
 * @brief Leave the receiver unchanged for the scalar callback.
 * @param object Callback receiver.
 * @param value Scalar value supplied by the caller.
 */
void func_00282E20(FieldSmokeParticleBatchView* object, float value);

/**
 * @brief Return the default floating-point value.
 * @param object Callback receiver.
 * @return Always 0.
 */
float func_00282E30(FieldSmokeParticleBatchView* object);

/**
 * @brief Return the default floating-point value.
 * @param object Callback receiver.
 * @return Always 0.
 */
float func_00282EA0(FieldSmokeParticleBatchView* object);

/**
 * @brief Report the default mode value.
 * @param object Callback receiver.
 * @return Always zero.
 */
u8 func_00282E60(FieldSmokeParticleBatchView* object);

/**
 * @brief Do nothing when an image model finishes a draw pass.
 * @param object Callback receiver.
 */
void debris_finish_pass(FieldDebrisParticleBatchView* object);

/**
 * @brief Report how far the cells reach past their positions; image models add it to their bounds.
 * @param object Callback receiver.
 * @return Always 100.
 */
float debris_batch_bounds_padding(FieldDebrisParticleBatchView* object);

/**
 * @brief Take a frame header and records without keeping them.
 * @param object Callback receiver.
 * @param header Frame header supplied by the caller.
 * @param records Frame records supplied by the caller.
 */
void debris_ignore_frames(FieldDebrisParticleBatchView* object, FieldGridFrameHeader* header, FieldGridFrameRecord* records);

/**
 * @brief Report the default count for callback slot 0x80.
 * @param object Callback receiver.
 * @return Zero entries.
 */
s32 func_00282F50(FieldDebrisParticleBatchView* object);

/**
 * @brief Report the default count for callback slot 0x90.
 * @param object Callback receiver.
 * @return Zero entries.
 */
s32 func_00282F90(FieldDebrisParticleBatchView* object);

/**
 * @brief Leave the receiver unchanged for the scalar callback.
 * @param object Callback receiver.
 * @param value Scalar value supplied by the caller.
 */
void func_00283020(FieldDebrisParticleBatchView* object, float value);

/**
 * @brief Return the default floating-point value.
 * @param object Callback receiver.
 * @return Always 0.
 */
float func_00283030(FieldDebrisParticleBatchView* object);

/**
 * @brief Return the default floating-point value.
 * @param object Callback receiver.
 * @return Always 0.
 */
float func_002830A0(FieldDebrisParticleBatchView* object);

/**
 * @brief Report the default mode value.
 * @param object Callback receiver.
 * @return Always zero.
 */
u8 func_00283060(FieldDebrisParticleBatchView* object);

/**
 * @brief Do nothing when an image model finishes a draw pass.
 * @param object Callback receiver.
 */
void spark_finish_pass(FieldSparkParticleBatchView* object);

/**
 * @brief Report how far the cells reach past their positions; image models add it to their bounds.
 * @param object Callback receiver.
 * @return Always 100.
 */
float spark_batch_bounds_padding(FieldSparkParticleBatchView* object);

/**
 * @brief Take a frame header and records without keeping them.
 * @param object Callback receiver.
 * @param header Frame header supplied by the caller.
 * @param records Frame records supplied by the caller.
 */
void spark_ignore_frames(FieldSparkParticleBatchView* object, FieldGridFrameHeader* header, FieldGridFrameRecord* records);

/**
 * @brief Report the default count for callback slot 0x80.
 * @param object Callback receiver.
 * @return Zero entries.
 */
s32 func_00283150(FieldSparkParticleBatchView* object);

/**
 * @brief Report the default count for callback slot 0x90.
 * @param object Callback receiver.
 * @return Zero entries.
 */
s32 func_00283190(FieldSparkParticleBatchView* object);

/**
 * @brief Leave the receiver unchanged for the scalar callback.
 * @param object Callback receiver.
 * @param value Scalar value supplied by the caller.
 */
void func_00283220(FieldSparkParticleBatchView* object, float value);

/**
 * @brief Return the default floating-point value.
 * @param object Callback receiver.
 * @return Always 0.
 */
float func_00283230(FieldSparkParticleBatchView* object);

/**
 * @brief Return the default floating-point value.
 * @param object Callback receiver.
 * @return Always 0.
 */
float func_002832A0(FieldSparkParticleBatchView* object);

/**
 * @brief Report the default mode value.
 * @param object Callback receiver.
 * @return Always zero.
 */
u8 func_00283260(FieldSparkParticleBatchView* object);

/**
 * @brief Do nothing in place of writing the batch's second stream.
 * @param object Receiver or first argument; unused.
 */
void smoke_skip_second_stream(void* object);

/**
 * @brief Report whether the cells changed since the last pass.
 * @param object Receiver or first argument; unused.
 * @return Always one.
 */
s32 burst_cells_changed(void* object);

/**
 * @brief Report whether the cells changed since the last pass.
 * @param object Receiver or first argument; unused.
 * @return Always one.
 */
s32 trail_cells_changed(void* object);

/**
 * @brief Return the fixed value 4.
 * @param object Receiver or first argument; unused.
 * @return Always 4.
 */
s32 func_00280AE0(void* object);

/**
 * @brief Report whether the cells changed since the last pass.
 * @param object Receiver or first argument; unused.
 * @return Always one.
 */
s32 dust_cells_changed(void* object);

/**
 * @brief Report whether the cells changed since the last pass.
 * @param object Receiver or first argument; unused.
 * @return Always one.
 */
s32 smoke_cells_changed(void* object);

/**
 * @brief Report whether the cells changed since the last pass.
 * @param object Receiver or first argument; unused.
 * @return Always one.
 */
s32 debris_cells_changed(void* object);

/**
 * @brief Report the value handed back with a claimed cell.
 * @param object Receiver or first argument; unused.
 * @return Always zero.
 */
s32 burst_cell_value(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002826F0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282710(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282720(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282730(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282740(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282760(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282770(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282780(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002827A0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002827B0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002827C0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002827D0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002827E0(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_002827F0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282800(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_00282810(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282840(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282850(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282870(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_00282880(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282890(void* object);

/**
 * @brief Do nothing when the image model clears its image.
 * @param object Receiver or first argument; unused.
 */
void burst_on_image_cleared(void* object);

/**
 * @brief Report the value handed back with a claimed cell.
 * @param object Receiver or first argument; unused.
 * @return Always zero.
 */
s32 trail_cell_value(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002828F0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282910(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282920(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282930(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282940(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282960(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282970(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282980(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002829A0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002829B0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002829C0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002829D0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002829E0(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_002829F0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282A00(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_00282A10(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282A40(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282A50(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282A70(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_00282A80(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282A90(void* object);

/**
 * @brief Do nothing when the image model clears its image.
 * @param object Receiver or first argument; unused.
 */
void trail_on_image_cleared(void* object);

/**
 * @brief Report the value handed back with a claimed cell.
 * @param object Receiver or first argument; unused.
 * @return Always zero.
 */
s32 dust_cell_value(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282AF0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282B10(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282B20(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282B30(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282B40(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282B60(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282B70(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282B80(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282BA0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282BB0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282BC0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282BD0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282BE0(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_00282BF0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282C00(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_00282C10(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282C40(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282C50(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282C70(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_00282C80(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282C90(void* object);

/**
 * @brief Do nothing when the image model clears its image.
 * @param object Receiver or first argument; unused.
 */
void dust_on_image_cleared(void* object);

/**
 * @brief Report the value handed back with a claimed cell.
 * @param object Receiver or first argument; unused.
 * @return Always zero.
 */
s32 smoke_cell_value(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282CF0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282D10(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282D20(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282D30(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282D40(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282D60(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282D70(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282D80(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282DA0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282DB0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282DC0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282DD0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282DE0(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_00282DF0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282E00(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_00282E10(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282E40(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282E50(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282E70(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_00282E80(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282E90(void* object);

/**
 * @brief Do nothing when the image model clears its image.
 * @param object Receiver or first argument; unused.
 */
void smoke_on_image_cleared(void* object);

/**
 * @brief Report the value handed back with a claimed cell.
 * @param object Receiver or first argument; unused.
 * @return Always zero.
 */
s32 debris_cell_value(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282EF0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282F10(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282F20(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282F30(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282F40(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282F60(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282F70(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282F80(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282FA0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282FB0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282FC0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282FD0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282FE0(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_00282FF0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00283000(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_00283010(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00283040(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00283050(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00283070(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_00283080(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00283090(void* object);

/**
 * @brief Do nothing when the image model clears its image.
 * @param object Receiver or first argument; unused.
 */
void debris_on_image_cleared(void* object);

/**
 * @brief Report the value handed back with a claimed cell.
 * @param object Receiver or first argument; unused.
 * @return Always zero.
 */
s32 spark_cell_value(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002830F0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00283110(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00283120(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00283130(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00283140(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00283160(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00283170(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00283180(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002831A0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002831B0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002831C0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002831D0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002831E0(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_002831F0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00283200(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_00283210(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00283240(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00283250(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00283270(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_00283280(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00283290(void* object);

/**
 * @brief Do nothing when the image model clears its image.
 * @param object Receiver or first argument; unused.
 */
void spark_on_image_cleared(void* object);

/** Hit sound that counts against its actor's playing hit sounds (vtable D_155810 in main data). */
class FieldImpactSound : public FieldPlacedSound
{
public:
    /** @brief Set flag bit 4 and clear the owner's actor ID. */
    inline FieldImpactSound();

    virtual ~FieldImpactSound();

    /** @brief Drop the owner actor's playing hit sound count, then delete this object. */
    virtual void release();

    /** @brief Run the base handler, detach the object and delete it. */
    virtual void stop_or_suspend();

    u32 owner_id;
};

/** Burst of light-blue cells thrown out of a sphere around an actor (vtable D_155B40 in main data). */
class FieldActorBurstEffect : public FieldEffect
{
public:
    /** @brief Use key 0x13 and queue 30 cells. */
    FieldActorBurstEffect()
    {
        key = 0x13;
        pending_cells = 0x1E;
    }

    virtual ~FieldActorBurstEffect();

    /**
     * @brief Set up the linked image model: primitive, fog off, flags, and the field's FISP image 7.
     * @param target Linked image model.
     */
    virtual void setup_model(LibObject1751A0* target);

    /** @brief Spawn the queued burst cells around this object's position, then finish once no cell is live. */
    virtual void emit_step();

    /** @brief Create the grid for this object. */
    virtual void create_grid();

    /** @brief Run the base update, then centre the image model's bounds on the burst and spawn the queued cells. */
    virtual void update();

    u8 unk28[8];
    FieldVec4A centre;
    float radius;
    s32 pending_cells;
};

/** White trail cells emitted above and ahead of the player (vtable D_155D20 in main data). */
class FieldPlayerTrailEffect : public FieldEffect
{
public:
    /** @brief Use key 8 and emit for 60 ticks. */
    FieldPlayerTrailEffect()
    {
        key = 8;
        emit_time = 60.0f;
    }

    virtual ~FieldPlayerTrailEffect();

    /** @brief Move the emit point above and ahead of the player, then run the base update and emit while live. */
    virtual void update();

    /**
     * @brief Set up the linked image model: primitive 2, fog on, flags.
     * @param target Linked image model.
     */
    virtual void setup_model(LibObject1751A0* target);

    /** @brief While time runs, emit a trail cell near the effect until its timer runs out, then finish once empty. */
    virtual void emit_step();

    /** @brief Create the grid for this object. */
    virtual void create_grid();

    u8 unk28[8];
    FieldVec4A emit_position;
    float emit_time;
};

/** 0x30-byte output record of a particle cell pass. */
struct FieldParticleOutput
{
    FieldVec4B position;
    FieldVec4B colour;
    FieldVec4B size;
};

/** Partial FieldGridElement with vtable D_1565E0 in main data; its only virtual is the destructor. */
class FieldBurstParticle : public FieldGridElement
{
public:
    FieldBurstParticle();

    virtual ~FieldBurstParticle();

    u8 unk04[0x7C];
};

/** Partial 96-byte grid element with vtable D_156620 in main data. */
class FieldDebrisParticle : public FieldGridElement
{
public:
    /** @brief Start with a random timer of 60 to 120 ticks, no ground height and the dim greys. */
    FieldDebrisParticle();

    virtual ~FieldDebrisParticle();

    u8 unk04[0x2C];
    float timer;
    u8 unk34[4];
    s32 ground;
    u8 unk3C[0x14];
    u8 bright;
    u8 unk51[0xF];
};

/** Partial 128-byte grid element with vtable D_156610 in main data. */
class FieldSmokeParticle : public FieldGridElement
{
public:
    /** @brief Start with a unit scale. */
    FieldSmokeParticle();

    virtual ~FieldSmokeParticle();

    u8 unk04[0x5C];
    float size;
    u8 unk64[0x1C];
};

/** Partial 112-byte grid element with vtable D_156600 in main data. */
class FieldDustParticle : public FieldGridElement
{
public:
    /** @brief Start with a zero floor and a unit size. */
    FieldDustParticle();

    virtual ~FieldDustParticle();

    u8 unk04[0x5C];
    s32 floor;
    float size;
    u8 unk68[8];
};

/** Partial 80-byte grid element with vtable D_1565F0 in main data. */
class FieldTrailParticle : public FieldGridElement
{
public:
    /** @brief Start with a 64-tick timer, already started. */
    FieldTrailParticle();

    virtual ~FieldTrailParticle();

    u8 unk04[0x3C];
    float timer;
    u8 started : 1;
    u8 unk44_1_7 : 7;
    u8 unk45[0xB];
};

/** Partial grid of FieldDebrisParticle cells with vtable D_156710 in main data. */
class FieldDebrisParticleArray : public FieldGrid
{
public:
    /** @brief Start with no storage. */
    FieldDebrisParticleArray();

    /** @brief Release the cells, the bit set and the secondary elements. */
    virtual ~FieldDebrisParticleArray();

    void* row_at(s32 index);

    void* cell_at(s32 row, s32 column);

    /**
     * @brief Get the live-cell bit set.
     * @return The bit set.
     */
    FieldGridBitset* get_live_cells();

    /**
     * @brief Get the row count.
     * @return Rows allocated.
     */
    s32 get_cell_count();

    /**
     * @brief Get the column count.
     * @return Secondary elements per cell plus one.
     */
    s32 get_columns();

    /**
     * @brief Report the cell features the emitters may fill in.
     * @return The mask 1.
     */
    u32 feature_mask();

    /**
     * @brief Report whether the cells are allocated.
     * @return Nonzero once the cells exist.
     */
    s32 has_storage();

    /**
     * @brief Copy another grid's size and reallocate this grid to match.
     * @param other Grid whose size is copied.
     */
    void copy_settings(const FieldDebrisParticleArray* other);

    /**
     * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
     * @param rows Cell count.
     * @param columns Secondary elements per cell plus one.
     */
    void resize(s32 rows, s32 columns);

    /**
     * @brief Report how far the cells reach past their positions; image models add it to their bounds.
     * @return Always one.
     */
    float bounds_padding();

    u8* cells;
    FieldDebrisParticle* cell_storage;
    FieldGridBitset* live_cells;
    u8* sub_elements;
    FieldGridSubElement* sub_element_storage;
};

/** Partial grid of FieldSmokeParticle cells with vtable D_1567E0 in main data. */
class FieldSmokeParticleArray : public FieldGrid
{
public:
    /** @brief Start with no storage. */
    FieldSmokeParticleArray();

    /** @brief Release the cells, the bit set and the secondary elements. */
    virtual ~FieldSmokeParticleArray();

    void* row_at(s32 index);

    void* cell_at(s32 row, s32 column);

    /**
     * @brief Get the live-cell bit set.
     * @return The bit set.
     */
    FieldGridBitset* get_live_cells();

    /**
     * @brief Get the row count.
     * @return Rows allocated.
     */
    s32 get_cell_count();

    /**
     * @brief Get the column count.
     * @return Secondary elements per cell plus one.
     */
    s32 get_columns();

    /**
     * @brief Report the cell features the emitters may fill in.
     * @return The mask 0x20.
     */
    u32 feature_mask();

    /**
     * @brief Report whether the cells are allocated.
     * @return Nonzero once the cells exist.
     */
    s32 has_storage();

    /**
     * @brief Copy another grid's size and reallocate this grid to match.
     * @param other Grid whose size is copied.
     */
    void copy_settings(const FieldSmokeParticleArray* other);

    /**
     * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
     * @param rows Cell count.
     * @param columns Secondary elements per cell plus one.
     */
    void resize(s32 rows, s32 columns);

    /**
     * @brief Report how far the cells reach past their positions; image models add it to their bounds.
     * @return Always one.
     */
    float bounds_padding();

    u8* cells;
    FieldSmokeParticle* cell_storage;
    FieldGridBitset* live_cells;
    u8* sub_elements;
    FieldGridSubElement* sub_element_storage;
};

/** Partial grid of FieldDustParticle cells with vtable D_1568B0 in main data. */
class FieldDustParticleArray : public FieldGrid
{
public:
    /** @brief Start with no storage. */
    FieldDustParticleArray();

    /** @brief Release the cells, the bit set and the secondary elements. */
    virtual ~FieldDustParticleArray();

    void* row_at(s32 index);

    void* cell_at(s32 row, s32 column);

    /**
     * @brief Get the live-cell bit set.
     * @return The bit set.
     */
    FieldGridBitset* get_live_cells();

    /**
     * @brief Get the row count.
     * @return Rows allocated.
     */
    s32 get_cell_count();

    /**
     * @brief Get the column count.
     * @return Secondary elements per cell plus one.
     */
    s32 get_columns();

    /**
     * @brief Report the cell features the emitters may fill in.
     * @return The mask 0x20.
     */
    u32 feature_mask();

    /**
     * @brief Report whether the cells are allocated.
     * @return Nonzero once the cells exist.
     */
    s32 has_storage();

    /**
     * @brief Copy another grid's size and reallocate this grid to match.
     * @param other Grid whose size is copied.
     */
    void copy_settings(const FieldDustParticleArray* other);

    /**
     * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
     * @param rows Cell count.
     * @param columns Secondary elements per cell plus one.
     */
    void resize(s32 rows, s32 columns);

    /**
     * @brief Report how far the cells reach past their positions; image models add it to their bounds.
     * @return Always one.
     */
    float bounds_padding();

    u8* cells;
    FieldDustParticle* cell_storage;
    FieldGridBitset* live_cells;
    u8* sub_elements;
    FieldGridSubElement* sub_element_storage;
};

/** Partial grid of FieldTrailParticle cells with vtable D_156980 in main data. */
class FieldTrailParticleArray : public FieldGrid
{
public:
    /** @brief Start with no storage. */
    FieldTrailParticleArray();

    /** @brief Release the cells, the bit set and the secondary elements. */
    virtual ~FieldTrailParticleArray();

    void* row_at(s32 index);

    void* cell_at(s32 row, s32 column);

    /**
     * @brief Get the live-cell bit set.
     * @return The bit set.
     */
    FieldGridBitset* get_live_cells();

    /**
     * @brief Get the row count.
     * @return Rows allocated.
     */
    s32 get_cell_count();

    /**
     * @brief Get the column count.
     * @return Secondary elements per cell plus one.
     */
    s32 get_columns();

    /**
     * @brief Report the cell features the emitters may fill in.
     * @return The mask 1.
     */
    u32 feature_mask();

    /**
     * @brief Report whether the cells are allocated.
     * @return Nonzero once the cells exist.
     */
    s32 has_storage();

    /**
     * @brief Copy another grid's size and reallocate this grid to match.
     * @param other Grid whose size is copied.
     */
    void copy_settings(const FieldTrailParticleArray* other);

    /**
     * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
     * @param rows Cell count.
     * @param columns Secondary elements per cell plus one.
     */
    void resize(s32 rows, s32 columns);

    /**
     * @brief Report how far the cells reach past their positions; image models add it to their bounds.
     * @return Always one.
     */
    float bounds_padding();

    u8* cells;
    FieldTrailParticle* cell_storage;
    FieldGridBitset* live_cells;
    u8* sub_elements;
    FieldGridSubElement* sub_element_storage;
};

/** Partial grid of FieldBurstParticle cells with vtable D_156A50 in main data. */
class FieldBurstParticleArray : public FieldGrid
{
public:
    /** @brief Start with no storage. */
    FieldBurstParticleArray();

    /** @brief Release the cells, the bit set and the secondary elements. */
    virtual ~FieldBurstParticleArray();

    void* row_at(s32 index);

    void* cell_at(s32 row, s32 column);

    /**
     * @brief Get the live-cell bit set.
     * @return The bit set.
     */
    FieldGridBitset* get_live_cells();

    /**
     * @brief Get the row count.
     * @return Rows allocated.
     */
    s32 get_cell_count();

    /**
     * @brief Get the column count.
     * @return Secondary elements per cell plus one.
     */
    s32 get_columns();

    /**
     * @brief Report the cell features the emitters may fill in.
     * @return The mask 0x20.
     */
    u32 feature_mask();

    /**
     * @brief Report whether the cells are allocated.
     * @return Nonzero once the cells exist.
     */
    s32 has_storage();

    /**
     * @brief Copy another grid's size and reallocate this grid to match.
     * @param other Grid whose size is copied.
     */
    void copy_settings(const FieldBurstParticleArray* other);

    /**
     * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
     * @param rows Cell count.
     * @param columns Secondary elements per cell plus one.
     */
    void resize(s32 rows, s32 columns);

    /**
     * @brief Report how far the cells reach past their positions; image models add it to their bounds.
     * @return Always one.
     */
    float bounds_padding();

    u8* cells;
    FieldBurstParticle* cell_storage;
    FieldGridBitset* live_cells;
    u8* sub_elements;
    FieldGridSubElement* sub_element_storage;
};

/** Partial 128-byte grid element with vtable D_156630 in main data. */
class FieldSparkParticle : public FieldGridElement
{
public:
    /** @brief Start with a unit size and a zero floor. */
    FieldSparkParticle();

    virtual ~FieldSparkParticle();

    u8 unk04[0x5C];
    float size;
    s32 floor;
    u8 unk68[0x18];
};

/** Partial grid of FieldSparkParticle cells with vtable D_156640 in main data. */
class FieldSparkParticleArray : public FieldGrid
{
public:
    /** @brief Start with no storage. */
    FieldSparkParticleArray();

    /** @brief Release the cells, the bit set and the secondary elements. */
    virtual ~FieldSparkParticleArray();

    void* row_at(s32 index);

    void* cell_at(s32 row, s32 column);

    /**
     * @brief Get the live-cell bit set.
     * @return The bit set.
     */
    FieldGridBitset* get_live_cells();

    /**
     * @brief Get the row count.
     * @return Rows allocated.
     */
    s32 get_cell_count();

    /**
     * @brief Get the column count.
     * @return Secondary elements per cell plus one.
     */
    s32 get_columns();

    /**
     * @brief Report the cell features the emitters may fill in.
     * @return The mask 0x20.
     */
    u32 feature_mask();

    /**
     * @brief Report whether the cells are allocated.
     * @return Nonzero once the cells exist.
     */
    s32 has_storage();

    /**
     * @brief Copy another grid's size and reallocate this grid to match.
     * @param other Grid whose size is copied.
     */
    void copy_settings(const FieldSparkParticleArray* other);

    /**
     * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
     * @param rows Cell count.
     * @param columns Secondary elements per cell plus one.
     */
    void resize(s32 rows, s32 columns);

    /**
     * @brief Report how far the cells reach past their positions; image models add it to their bounds.
     * @return Always one.
     */
    float bounds_padding();

    u8* cells;
    FieldSparkParticle* cell_storage;
    FieldGridBitset* live_cells;
    u8* sub_elements;
    FieldGridSubElement* sub_element_storage;
};

/** Partial FieldBurstParticleArray with vtable D_1559A0 in main data. */
class FieldBurstParticleBatch : public FieldBurstParticleArray
{
public:
    /** @brief Start the cursor at the first row. */
    FieldBurstParticleBatch()
    {
        cursor = 0;
    }

    virtual ~FieldBurstParticleBatch()
    {
    }

    s32 cursor;
};

/** Partial FieldTrailParticleArray with vtable D_155C50 in main data. */
class FieldTrailParticleBatch : public FieldTrailParticleArray
{
public:
    /** @brief Start the cursor at the first row. */
    FieldTrailParticleBatch()
    {
        cursor = 0;
    }

    virtual ~FieldTrailParticleBatch()
    {
    }

    s32 cursor;
};

/** Partial FieldDustParticleArray with vtable D_155E60 in main data. */
class FieldDustParticleBatch : public FieldDustParticleArray
{
public:
    /** @brief Start the cursor at the first row. */
    FieldDustParticleBatch()
    {
        cursor = 0;
    }

    virtual ~FieldDustParticleBatch()
    {
    }

    s32 cursor;
};

/** Partial FieldSparkParticleArray with vtable D_156080 in main data. */
class FieldSparkParticleBatch : public FieldSparkParticleArray
{
public:
    /** @brief Start the cursor at the first row. */
    FieldSparkParticleBatch()
    {
        cursor = 0;
    }

    virtual ~FieldSparkParticleBatch()
    {
    }

    s32 cursor;
};

/** Partial FieldSmokeParticleArray with vtable D_156220 in main data. */
class FieldSmokeParticleBatch : public FieldSmokeParticleArray
{
public:
    /** @brief Start the cursor at the first row. */
    FieldSmokeParticleBatch()
    {
        cursor = 0;
    }

    virtual ~FieldSmokeParticleBatch()
    {
    }

    s32 cursor;
};

/** Partial FieldDebrisParticleArray with vtable D_1564D0 in main data. */
class FieldDebrisParticleBatch : public FieldDebrisParticleArray
{
public:
    /** @brief Start the cursor at the first row. */
    FieldDebrisParticleBatch()
    {
        cursor = 0;
    }

    virtual ~FieldDebrisParticleBatch()
    {
    }

    s32 cursor;
};

/** Partial FieldBurstParticleBatch with vtable D_155A70 in main data. */
class FieldAnimatedBurstParticleBatch : public FieldBurstParticleBatch
{
public:
    /** @brief Start with no frames bound and playback on. */
    FieldAnimatedBurstParticleBatch()
    {
        frame_header = 0;
        frame_records = 0;
        skip_frame_playback = 0;
    }

    virtual ~FieldAnimatedBurstParticleBatch()
    {
    }

    /**
     * @brief Advance the active cells' frame vectors and playback state into an output batch.
     * @param capacity Output budget, counted in steps of the column count.
     * @param output FieldGridOutputRecord records, each cell written at the start of its row.
     * @param preserve_row_vector Nonzero to keep the first secondary element's vector.
     */
    virtual void advance_into_batch(s32 capacity, void* output, s32 preserve_row_vector);

    FieldGridFrameHeader* frame_header;
    FieldGridFrameRecord* frame_records;
    u8 skip_frame_playback;
};

/** Partial FieldTrailParticleBatch with vtable D_155B80 in main data. */
class FieldTrailParticles : public FieldTrailParticleBatch
{
public:
    /** @brief Clear state bit 0. */
    FieldTrailParticles()
    {
        fading = 0;
    }

    virtual ~FieldTrailParticles();

    // FieldGrid slot overrides; their bodies are still free functions at the slot addresses.
    virtual void func_slot0c();

    virtual s32 func_slot18(s32 capacity, void* output);

    virtual void* row_at(s32 index);

    virtual void func_slot20();

    virtual void* cell_at(s32 row, s32 column);

    virtual void func_slot28();

    virtual void func_slot2c();

    virtual FieldGridBitset* func_slot30();

    virtual void func_slot34();

    virtual void func_slot38();

    virtual void func_slot40();

    virtual void func_slot44();

    virtual void func_slot48();

    virtual void func_slot4c();

    virtual void func_slot50();

    virtual void func_slot54();

    virtual void resize(s32 rows, s32 columns);

    u8 fading : 1;
    u8 unk2c_1_7 : 7;
    u8 unk2d[3];
};

/** Partial FieldDustParticleBatch with vtable D_155D90 in main data. */
class FieldDustParticles : public FieldDustParticleBatch
{
public:
    virtual ~FieldDustParticles();

    // FieldGrid slot overrides; their bodies are still free functions at the slot addresses.
    virtual void func_slot0c();

    virtual s32 func_slot18(s32 capacity, void* output);

    virtual void* row_at(s32 index);

    virtual void func_slot20();

    virtual void* cell_at(s32 row, s32 column);

    virtual void func_slot28();

    virtual void func_slot2c();

    virtual FieldGridBitset* func_slot30();

    virtual void func_slot34();

    virtual void func_slot38();

    virtual void func_slot40();

    virtual void func_slot44();

    virtual void func_slot48();

    virtual void func_slot4c();

    virtual void func_slot50();

    virtual void func_slot54();

    virtual void resize(s32 rows, s32 columns);
};

/** Partial FieldSparkParticleBatch with vtable D_155FB0 in main data. */
class FieldAnimatedSparkParticleBatch : public FieldSparkParticleBatch
{
public:
    /** @brief Start with no frames bound and playback on. */
    FieldAnimatedSparkParticleBatch()
    {
        frame_header = 0;
        frame_records = 0;
        skip_frame_playback = 0;
    }

    virtual ~FieldAnimatedSparkParticleBatch()
    {
    }

    /**
     * @brief Advance the active cells' frame vectors and playback state into an output batch.
     * @param capacity Output budget, counted in steps of the column count.
     * @param output FieldGridOutputRecord records, each cell written at the start of its row.
     * @param preserve_row_vector Nonzero to keep the first secondary element's vector.
     */
    virtual void advance_into_batch(s32 capacity, void* output, s32 preserve_row_vector);

    FieldGridFrameHeader* frame_header;
    FieldGridFrameRecord* frame_records;
    u8 skip_frame_playback;
};

/** Partial FieldSmokeParticleBatch with vtable D_1562F0 in main data. */
class FieldAnimatedSmokeParticleBatch : public FieldSmokeParticleBatch
{
public:
    /** @brief Start with no frames bound and playback on. */
    FieldAnimatedSmokeParticleBatch()
    {
        frame_header = 0;
        frame_records = 0;
        skip_frame_playback = 0;
    }

    virtual ~FieldAnimatedSmokeParticleBatch()
    {
    }

    /**
     * @brief Advance the active cells' frame vectors and playback state into an output batch.
     * @param capacity Output budget, counted in steps of the column count.
     * @param output FieldGridOutputRecord records, each cell written at the start of its row.
     * @param preserve_row_vector Nonzero to keep the first secondary element's vector.
     */
    virtual void advance_into_batch(s32 capacity, void* output, s32 preserve_row_vector);

    FieldGridFrameHeader* frame_header;
    FieldGridFrameRecord* frame_records;
    u8 skip_frame_playback;
};

/** Partial FieldDebrisParticleBatch with vtable D_156400 in main data. */
class FieldDebrisParticles : public FieldDebrisParticleBatch
{
public:
    virtual ~FieldDebrisParticles();

    // FieldGrid slot overrides; their bodies are still free functions at the slot addresses.
    virtual void func_slot0c();

    virtual s32 func_slot18(s32 capacity, void* output);

    virtual void* row_at(s32 index);

    virtual void func_slot20();

    virtual void* cell_at(s32 row, s32 column);

    virtual void func_slot28();

    virtual void func_slot2c();

    virtual FieldGridBitset* func_slot30();

    virtual void func_slot34();

    virtual void func_slot38();

    virtual void func_slot40();

    virtual void func_slot44();

    virtual void func_slot48();

    virtual void func_slot4c();

    virtual void func_slot50();

    virtual void func_slot54();

    virtual void resize(s32 rows, s32 columns);
};

/** Partial FieldAnimatedBurstParticleBatch with vtable D_1558D0 in main data. */
class FieldBurstParticles : public FieldAnimatedBurstParticleBatch
{
public:
    virtual ~FieldBurstParticles();

    // FieldGrid slot overrides; their bodies are still free functions at the slot addresses.
    virtual void func_slot0c();

    virtual s32 func_slot18(s32 capacity, void* output);

    virtual void* row_at(s32 index);

    virtual void func_slot20();

    virtual void* cell_at(s32 row, s32 column);

    virtual void func_slot28();

    virtual void func_slot2c();

    virtual FieldGridBitset* func_slot30();

    virtual void func_slot34();

    virtual void func_slot38();

    virtual void func_slot40();

    virtual void func_slot44();

    virtual void func_slot48();

    virtual void func_slot4c();

    virtual void func_slot50();

    virtual void func_slot54();

    virtual void resize(s32 rows, s32 columns);
};

/** Partial FieldAnimatedSmokeParticleBatch with vtable D_156150 in main data. */
class FieldSmokeParticles : public FieldAnimatedSmokeParticleBatch
{
public:
    virtual ~FieldSmokeParticles();

    // FieldGrid slot overrides; their bodies are still free functions at the slot addresses.
    virtual void func_slot0c();

    virtual s32 func_slot18(s32 capacity, void* output);

    virtual void* row_at(s32 index);

    virtual void func_slot20();

    virtual void* cell_at(s32 row, s32 column);

    virtual void func_slot28();

    virtual void func_slot2c();

    virtual FieldGridBitset* func_slot30();

    virtual void func_slot34();

    virtual void func_slot38();

    virtual void func_slot40();

    virtual void func_slot44();

    virtual void func_slot48();

    virtual void func_slot4c();

    virtual void func_slot50();

    virtual void func_slot54();

    virtual void resize(s32 rows, s32 columns);
};

/** 0x80-byte particle cell: position, colour, size, floor height and velocity. */
struct FieldParticleCell
{
    u8 unk00[0x10];
    FieldVec4B position;
    FieldVec4A colour;
    FieldGridFrameMotion motion;
    float size;
    float floor;
    u8 unk68[8];
    FieldVec4B velocity;
};

/** Base of FieldSparkEffect: key 3 with a 300-cell FieldSparkParticles grid (vtable D_156C40 in main data). */
class FieldSparkEffectBase : public FieldParticleEffect
{
public:
    /** @brief Use key 3 and clear the word at 0x28. */
    FieldSparkEffectBase()
    {
        key = 3;
        unk28 = 0;
    }

    virtual ~FieldSparkEffectBase()
    {
    }

    /** @brief Run the base update, then slot 0x20 while bit 2 is set. */
    virtual void update();

    /**
     * @brief Set up the linked image model: primitive, fog off, flags, and the field's FISP image 2.
     * @param target Linked image model.
     */
    virtual void setup_model(LibObject1751A0* target);

    /** @brief Do nothing. */
    virtual void emit_step();

    /** @brief Create the grid for this object. */
    virtual void create_grid();

    u32 unk28;
};

/** The field's spark burst effect (vtable D_155F70 in main data); g_spark_effect holds the one instance. */
class FieldSparkEffect : public FieldSparkEffectBase
{
public:
    /** @brief Clear g_spark_effect if it refers to this object, then destroy the object. */
    virtual ~FieldSparkEffect();

    /** @brief Run the FieldSparkEffectBase update. */
    virtual void update();

    /**
     * @brief Claim up to 32 particle cells around a position, one per unit of the vector's length, and launch each
     *        with a random pale cyan colour, size and upward velocity that grows with the length.
     * @param position Centre of the burst.
     * @param vector Vector whose length sets the cell count and launch speed.
     */
    void burst(const FieldVec4A* position, const FieldVec4A* vector);
};

extern FieldSparkEffect* g_spark_effect;

#endif
