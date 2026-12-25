#include "overlays/3454-00/system/inline_methods.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_voice_queue.h"

struct Battle2179E0Object;
struct Battle217D70Object;
struct Battle219210Object;
class Battle219400Object;
struct Battle21C150Object3;
struct Battle21C250Object;

extern u8 D_15C920[];
extern u8 D_15CE30[];
extern u8 D_15CEC0[];
extern u8 D_15CF50[];
extern u8 D_15CFE0[];
extern u8 D_15D100[];
extern u8 D_15D220[];
extern u8 D_15D2B0[];
extern u8 D_15D300[];
extern u8 D_1730F0[];
extern u8 D_174440[];
extern u8 D_177BE0[];
extern u8 D_218F00[];
extern u8 g_default_bounding_sphere[];
extern BootTrackPool<BootPooledVectorCurveTrack>* g_vector_curve_track_pool;
extern BootTrackPool<BootPooledVectorTrack>* g_vector_track_pool;

void func_00216C00(void* object0);

s32 func_00216F80(void* object0);

void func_00217280(void* object);

void func_00217660(void* object0);

void func_00217720(void* object);

void func_00217990(void* object0);

void func_00217A50(void* object0);

void func_002181B0(void* object0);

void func_00218270(void* object);

void func_00218520(void* object0);

void func_00218990(void* object0);

void func_00219390(void* object0);

void func_4CE4C0(float* output, const float* input);

float lib_float_segment_interpolate(void* object, float key);

void lib_vector_segment_interpolate(void* object);

/**
 * @brief Report the default list kind.
 * @param object Object.
 * @return Always three.
 */
s32 func_00211690(void* object)
{
    return 3;
}

/**
 * @brief Do nothing; the base class's version.
 * @param object Object.
 */
void func_002116A0(void* object)
{
}

/**
 * @brief Copy a translation and ask for a new matrix.
 * @param transform Transform.
 * @param translation Translation.
 */
void copy_transform_translation_vector(void* transform, const unsigned __int128* translation)
{
    FlagQuadwordOwnertext_0020D730* receiver = (FlagQuadwordOwnertext_0020D730*)transform;
    receiver->ready = 1;
    receiver->slots[0] = *translation;
}

/**
 * @brief Set the translation and ask for a new matrix.
 * @param x X.
 * @param y Y.
 * @param z Z.
 */
void LibOrientedTransform::set_translation(float x, float y, float z)
{
    LibOrientedTransform* self = this;
    self->transform_dirty = 1;
    self->translation.x = x;
    self->translation.y = y;
    self->translation.z = z;
    self->translation.w = 1.0f;
}

/**
 * @brief Set the orientation's components and ask for a new matrix.
 * @param x X.
 * @param y Y.
 * @param z Z.
 * @param w W.
 */
void LibOrientedTransform::set_orientation_components(float x, float y, float z, float w)
{
    FlagFloatQuadOwnertext_0020D730* receiver = (FlagFloatQuadOwnertext_0020D730*)this;
    receiver->flag50 = 1;
    receiver->values[0] = x;
    receiver->values[1] = y;
    receiver->values[2] = z;
    receiver->values[3] = w;
}

/**
 * @brief Copy an orientation and ask for a new matrix.
 * @param transform Transform.
 * @param orientation Orientation.
 */
void copy_transform_orientation(void* transform, const unsigned __int128* orientation)
{
    FlagQuadwordOwnertext_0020D730* receiver = (FlagQuadwordOwnertext_0020D730*)transform;
    receiver->ready = 1;
    receiver->slots[1] = *orientation;
}

/**
 * @brief Copy an orientation and ask for a new matrix.
 * @param transform Transform.
 * @param orientation Orientation.
 */
void set_transform_orientation(void* transform, const unsigned __int128* orientation)
{
    FlagQuadwordOwnertext_0020D730* receiver = (FlagQuadwordOwnertext_0020D730*)transform;
    receiver->ready = 1;
    receiver->slots[1] = *orientation;
}

/**
 * @brief Set the orientation from rotation angles and ask for a new matrix.
 * @param angles Angles.
 */
void LibOrientedTransform::convert_rotation(const LibVector4* angles)
{
    FlagFloatQuadOwnertext_0020D730* receiver = (FlagFloatQuadOwnertext_0020D730*)this;
    receiver->flag50 = 1;
    func_4CE4C0(receiver->values, (const float*)angles);
}

/**
 * @brief Set the orientation from rotation angles and ask for a new matrix.
 * @param angles Angles.
 */
void LibOrientedTransform::set_rotation_vector(const LibVector4* angles)
{
    FlagFloatQuadOwnertext_0020D730* receiver = (FlagFloatQuadOwnertext_0020D730*)this;
    receiver->flag50 = 1;
    func_4CE4C0(receiver->values, (const float*)angles);
}

/**
 * @brief Set the orientation from rotation angles and ask for a new matrix.
 * @param x Angle around X.
 * @param y Angle around Y.
 * @param z Angle around Z.
 */
void LibOrientedTransform::set_rotation(float x, float y, float z)
{
    u8* transform = (u8*)this;
    N66Vector4Source value;
    transform[0x50] = 1;
    value.x = x;
    value.y = y;
    value.z = z;
    value.w = 1.0f;
    func_4CE4C0((float*)(transform + 0x30), &value.x);
}

/**
 * @brief Copy a scale and ask for a new matrix.
 * @param transform Transform.
 * @param scale Scale.
 */
void copy_transform_scale(void* transform, const unsigned __int128* scale)
{
    FlagQuadwordOwnertext_0020D730* receiver = (FlagQuadwordOwnertext_0020D730*)transform;
    receiver->ready = 1;
    receiver->slots[2] = *scale;
}

/**
 * @brief Copy a scale and ask for a new matrix.
 * @param transform Transform.
 * @param scale Scale.
 */
void set_transform_scale_vector(void* transform, const unsigned __int128* scale)
{
    FlagQuadwordOwnertext_0020D730* receiver = (FlagQuadwordOwnertext_0020D730*)transform;
    receiver->ready = 1;
    receiver->slots[2] = *scale;
}

/**
 * @brief Set the scale and ask for a new matrix.
 * @param x Scale along X.
 * @param y Scale along Y.
 * @param z Scale along Z.
 */
void LibOrientedTransform::set_scale(float x, float y, float z)
{
    FlagFloatTripleOwnertext_0020D730* receiver = (FlagFloatTripleOwnertext_0020D730*)this;
    receiver->flag50 = 1;
    receiver->values[0] = x;
    receiver->values[1] = y;
    receiver->values[2] = z;
}

struct Battle211850Object
{
    s32 unk00;
    u8 unk04[0x88];
    s32 unk8c;
};

/**
 * @brief Take the layers of an object out of the active layer mask and destroy the object.
 * @param self Object that holds the layers.
 * @param delete_flag Positive to free the memory too.
 * @return The object.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00211850(Battle211850Object* self, s16 delete_flag)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15BD30;

        if (self != 0)
        {
            self->unk00 = (s32)D_178A90;
            s32 layers = self->unk8c;
            s32 kept_mask = ~layers;
            s32 old_mask = g_active_layer_mask;
            self->unk8c = layers & kept_mask;
            g_active_layer_mask &= kept_mask;

            if (old_mask != g_active_layer_mask)
            {
                g_layer_mask_changed = 1;
            }

            if (self != 0)
            {
                self->unk00 = (s32)D_15BCE0;

                if (self != 0)
                {
                    self->unk00 = (s32)D_15BCB0;

                    if (self != 0)
                    {
                        self->unk00 = (s32)D_15BE60;
                        lib_object_detach_owner(self);

                        if (self != 0)
                        {
                            self->unk00 = (s32)D_15BE50;

                            if (self != 0)
                            {
                                self->unk00 = (s32)D_15BE40;
                            }
                        }
                    }
                }
            }
        }

        if (delete_flag > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

/**
 * @brief Draw in bucket zero.
 * @param object Object.
 */
void func_00211940(void* object)
{
    ConstantByteSetterOwnertext_0020D730* receiver = (ConstantByteSetterOwnertext_0020D730*)object;
    receiver->unk60 = 0;
}

/**
 * @brief Do nothing; the base class's version.
 * @param object Object.
 */
void func_00211950(void* object)
{
}

/**
 * @brief Report no centre for box culling.
 * @param object Object.
 * @return Always zero.
 */
s32 func_00211960(void* object)
{
    return 0;
}

/**
 * @brief Test whether a fade value is not zero or more.
 * @param value Fade value.
 * @return One when it is negative, otherwise zero.
 */
s32 func_00211970(float value)
{
    s32 result = 1;

    if (!(value < 0.0f))
    {
        result = 0;
    }

    return result;
}

/**
 * @brief Get the default bounding sphere.
 * @return The sphere.
 */
const void* func_00211990(void)
{
    return g_default_bounding_sphere;
}

/**
 * @brief Do nothing; the base class's version.
 * @param object Object.
 */
void func_002119A0(void* object)
{
}

/**
 * @brief Report no copy.
 * @param object Object.
 * @return Always zero.
 */
s32 func_002119B0(void* object)
{
    return 0;
}

/**
 * @brief Do nothing; the base class's version.
 * @param object Object.
 */
void func_002119C0(void* object)
{
}

/**
 * @brief Do nothing; the base class's version.
 * @param object Object.
 */
void func_002119D0(void* object)
{
}

/**
 * @brief Report the default list kind.
 * @param object Object.
 * @return Always three.
 */
s32 func_002119E0(void* object)
{
    return 3;
}

struct FieldVtableB5CE0
{
    const void* vtable;
};

/**
 * @brief Detach a list object from its owner and destroy it.
 * @param receiver Object, or null.
 * @param delete_flag Positive to free the memory too.
 * @return The object.
 */
void* func_002119F0(void* receiver, s16 delete_flag)
{
    FieldVtableB5CE0* object = (FieldVtableB5CE0*)receiver;

    if (receiver != 0)
    {
        object->vtable = D_15BE90;

        if (receiver != 0)
        {
            object->vtable = D_15BE60;
            lib_object_detach_owner(receiver);

            if (receiver != 0)
            {
                object->vtable = D_15BE50;

                if (receiver != 0)
                {
                    object->vtable = D_15BE40;
                }
            }
        }

        if (delete_flag > 0)
        {
            operator delete(receiver);
        }
    }

    return receiver;
}

/**
 * @brief Report zero; the base class's answer.
 * @param object Object.
 * @return Always zero.
 */
s32 func_00211A80(void* object)
{
    return 0;
}

/** @brief Destroy the battle setup. */
BattleSetup::~BattleSetup()
{
}

/** @brief Destroy the queue of voices for the end of a battle. */
BattleEndVoiceQueue::~BattleEndVoiceQueue()
{
}

/** @brief Destroy the queue of voices for the start of a battle. */
BattleStartVoiceQueue::~BattleStartVoiceQueue()
{
}

/** @brief Destroy the part of the battle screen. */
BattleVersusResult::~BattleVersusResult()
{
}

/** @brief Draw in bucket nine. */
void BattleVersusResult::set_default_draw_bucket()
{
    draw_bucket = 9;
}

/**
 * @brief Do nothing; subclasses may add to the packet.
 * @param packet Packet.
 */
void BattleScreenPass::begin_packet(ResidentPacket* packet)
{
}

/**
 * @brief Do nothing; subclasses may add to the packet.
 * @param packet Packet.
 */
void BattleScreenPass::end_packet(ResidentPacket* packet)
{
}

/** @brief Destroy the part of the battle screen. */
BattleClass15BFF0::~BattleClass15BFF0()
{
}

/** @brief Draw in bucket nine. */
void BattleClass15BFF0::set_default_draw_bucket()
{
    draw_bucket = 9;
}

/** @brief Draw in bucket zero. */
void BattleStencilClear::set_default_draw_bucket()
{
    draw_bucket = 0;
}

/**
 * @brief Get a sphere so large that the object is never culled.
 * @return The sphere.
 */
const LibVector4* BattleStencilClear::get_bounding_sphere()
{
    s32 stack[4];
    stack[0] = 0;
    stack[3] = 0x7149F2CA;
    stack[1] = 0;
    const LibVector4* result = (const LibVector4*)stack;
    stack[2] = 0;
    return result;
}

/** @brief Draw in bucket nine. */
void BattleNoticePanel::set_default_draw_bucket()
{
    draw_bucket = 9;
}

/** @brief Destroy the part of the battle screen. */
BattleVersusTimer::~BattleVersusTimer()
{
}

/** @brief Draw in bucket 9 by default. */
void BattleVersusTimer::set_default_draw_bucket()
{
    draw_bucket = 9;
}

/** @brief Destroy the part of the battle screen. */
BattleClass15C230::~BattleClass15C230()
{
}

/** @brief Draw in bucket 6 by default. */
void BattleClass15C230::set_default_draw_bucket()
{
    draw_bucket = 6;
}

/** @brief Destroy the part of the battle screen. */
BattleCooldownIcons::~BattleCooldownIcons()
{
}

/** @brief Draw in bucket 9 by default. */
void BattleCooldownIcons::set_default_draw_bucket()
{
    draw_bucket = 9;
}

/** @brief Draw in bucket 9 by default. */
void BattleClass15C500::set_default_draw_bucket()
{
    draw_bucket = 9;
}

/** @brief Destroy the part of the battle screen. */
BattleClass15C5A0::~BattleClass15C5A0()
{
}

/** @brief Draw in bucket 9 by default. */
void BattleClass15C5A0::set_default_draw_bucket()
{
    draw_bucket = 9;
}

/** @brief Destroy the part of the battle screen. */
BattleClass15C630::~BattleClass15C630()
{
}

/** @brief Draw in bucket 9 by default. */
void BattleClass15C630::set_default_draw_bucket()
{
    draw_bucket = 9;
}

/** @brief Destroy the part of the battle screen. */
BattleGameOver::~BattleGameOver()
{
}

/** @brief Draw in bucket 9 by default. */
void BattleGameOver::set_default_draw_bucket()
{
    draw_bucket = 9;
}

/** @brief Destroy the bonus gauge. */
BattleBonusGauge::~BattleBonusGauge()
{
}

/** @brief Draw in bucket 6 by default. */
void BattleBonusGauge::set_default_draw_bucket()
{
    draw_bucket = 6;
}

/** @brief Draw in bucket 9 by default. */
void BattleTargetSelector::set_default_draw_bucket()
{
    draw_bucket = 9;
}

/**
 * @brief Allocate the pool's tracks, mark them pooled and clear the used bitmap.
 * @param pool Pool to fill.
 * @param count Number of tracks.
 * @return One on success, or zero when the tracks could not be allocated.
 */
s32 field_scalar_track_pool_init(BootTrackPool<BootPooledFloatTrack>* pool, s32 count)
{
    return pool->init(count);
}

/** @brief Destroy the track. */
BootPooledFloatTrack::~BootPooledFloatTrack()
{
}

/** @brief Construct the track. */
BootPooledFloatTrack::BootPooledFloatTrack()
{
}

/**
 * @brief Release every track in the pool and its storage.
 * @param pool Pool to clear.
 */
void release_float_track_pool(BootTrackPool<BootPooledFloatTrack>* pool)
{
    pool->release();
}

/**
 * @brief Allocate the pool's tracks, mark them pooled and clear the used bitmap.
 * @param pool Pool to fill.
 * @param count Number of tracks.
 * @return One on success, or zero when the tracks could not be allocated.
 */
s32 field_vector_track_pool_init(BootTrackPool<BootPooledVectorTrack>* pool, s32 count)
{
    return pool->init(count);
}

/** @brief Destroy the track. */
FieldPooledVectorTrack::~FieldPooledVectorTrack()
{
}

/** @brief Start a track that belongs to a pool. */
FieldPooledVectorTrack::FieldPooledVectorTrack()
{
}

/**
 * @brief Release every track in the pool and its storage.
 * @param pool Pool to clear.
 */
void release_vector_track_pool(BootTrackPool<BootPooledVectorTrack>* pool)
{
    pool->release();
}

/**
 * @brief Allocate the pool's tracks, mark them pooled and clear the used bitmap.
 * @param pool Pool to fill.
 * @param count Number of tracks.
 * @return One on success, or zero when the tracks could not be allocated.
 */
s32 init_slerp_quaternion_track_pool(BootTrackPool<BootPooledSlerpQuaternionTrack>* pool, s32 count)
{
    return pool->init(count);
}

/** @brief Destroy the track. */
BootPooledSlerpQuaternionTrack::~BootPooledSlerpQuaternionTrack()
{
}

/** @brief Construct the track. */
BootPooledSlerpQuaternionTrack::BootPooledSlerpQuaternionTrack()
{
}

/**
 * @brief Release every track in the pool and its storage.
 * @param pool Pool to clear.
 */
void release_slerp_quaternion_track_pool(BootTrackPool<BootPooledSlerpQuaternionTrack>* pool)
{
    pool->release();
}

/**
 * @brief Allocate the pool's tracks, mark them pooled and clear the used bitmap.
 * @param pool Pool to fill.
 * @param count Number of tracks.
 * @return One on success, or zero when the tracks could not be allocated.
 */
s32 field_hermite_track_pool_init(BootTrackPool<BootPooledFloatCurveTrack>* pool, s32 count)
{
    return pool->init(count);
}

/** @brief Destroy the track. */
BootPooledFloatCurveTrack::~BootPooledFloatCurveTrack()
{
}

/** @brief Construct the track. */
BootPooledFloatCurveTrack::BootPooledFloatCurveTrack()
{
}

/**
 * @brief Release every track in the pool and its storage.
 * @param pool Pool to clear.
 */
void release_float_curve_track_pool(BootTrackPool<BootPooledFloatCurveTrack>* pool)
{
    pool->release();
}

/**
 * @brief Allocate the pool's tracks, mark them pooled and clear the used bitmap.
 * @param pool Pool to fill.
 * @param count Number of tracks.
 * @return One on success, or zero when the tracks could not be allocated.
 */
s32 field_hermite_vector_track_pool_init(BootTrackPool<BootPooledVectorCurveTrack>* pool, s32 count)
{
    return pool->init(count);
}

/** @brief Destroy the track. */
FieldPooledHermiteVectorTrack::~FieldPooledHermiteVectorTrack()
{
}

/** @brief Start a track that belongs to a pool. */
FieldPooledHermiteVectorTrack::FieldPooledHermiteVectorTrack()
{
}

/**
 * @brief Release every track in the pool and its storage.
 * @param pool Pool to clear.
 */
void release_vector_curve_track_pool(BootTrackPool<BootPooledVectorCurveTrack>* pool)
{
    pool->release();
}

/**
 * @brief Allocate the pool's tracks, mark them pooled and clear the used bitmap.
 * @param pool Pool to fill.
 * @param count Number of tracks.
 * @return One on success, or zero when the tracks could not be allocated.
 */
s32 init_float_quaternion_track_pool(BootTrackPool<BootPooledFloatQuaternionTrack>* pool, s32 count)
{
    return pool->init(count);
}

struct Battle2142C0Object
{
    s32 unk00;
};

/**
 * @brief Destroy a pooled float rotation track.
 * @param self Track, or null.
 * @param delete_flag Positive to free the memory too.
 * @return The track.
 */
void* func_002142C0(Battle2142C0Object* self, s16 delete_flag)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_177BE0;
        func_002179E0((Battle2179E0Object*)self, 0);

        if (delete_flag > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

/**
 * @brief Start a pooled float rotation track.
 * @param track Track.
 * @return The track.
 */
void* func_00214320(void* track)
{
    func_00218990(track);
    *(void**)track = D_177BE0;
    return track;
}

/**
 * @brief Release every track in the pool and its storage.
 * @param pool Pool to clear.
 */
void release_float_quaternion_track_pool(BootTrackPool<BootPooledFloatQuaternionTrack>* pool)
{
    pool->release();
}

/**
 * @brief Allocate the pool's tracks, mark them pooled and clear the used bitmap.
 * @param pool Pool to fill.
 * @param count Number of tracks.
 * @return One on success, or zero when the tracks could not be allocated.
 */
s32 init_quaternion_curve_track_pool(BootTrackPool<BootPooledQuaternionCurveTrack>* pool, s32 count)
{
    return pool->init(count);
}

/** @brief Destroy the track. */
FieldPooledQuaternionCurveTrack::~FieldPooledQuaternionCurveTrack()
{
}

/**
 * @brief Start a pooled rotation curve track.
 * @param track Track.
 * @return The track.
 */
void* func_00214820(void* track)
{
    func_00219390(track);
    *(void**)track = D_174440;
    return track;
}

/**
 * @brief Release every track in the pool and its storage.
 * @param pool Pool to clear.
 */
void release_quaternion_curve_track_pool(BootTrackPool<BootPooledQuaternionCurveTrack>* pool)
{
    pool->release();
}

/**
 * @brief Allocate the pool's tracks, mark them pooled and clear the used bitmap.
 * @param pool Pool to fill.
 * @param count Number of tracks.
 * @return One on success, or zero when the tracks could not be allocated.
 */
s32 field_packed_track_pool_init(BootTrackPool<BootPooledQuaternionTrack>* pool, s32 count)
{
    return pool->init(count);
}

/** @brief Destroy the track. */
FieldPooledPackedQuaternionTrack::~FieldPooledPackedQuaternionTrack()
{
}

/**
 * @brief Start a pooled packed rotation track.
 * @param track Track.
 * @return The track.
 */
void* func_00214D40(void* track)
{
    func_00219400((Battle219400Object*)track);
    *(void**)track = D_1730F0;
    return track;
}

/**
 * @brief Release every track in the pool and its storage.
 * @param pool Pool to clear.
 */
void release_packed_quaternion_track_pool(BootTrackPool<BootPooledQuaternionTrack>* pool)
{
    pool->release();
}

/**
 * @brief Interpolate a vector track's current segment.
 * @param object Track.
 */
void interpolate_vector_segment(void* object)
{
    lib_vector_segment_interpolate(object);
}

/**
 * @brief Append nothing. A track that can take keys overrides this.
 * @param track Unused.
 */
void func_00214F40(void* track)
{
}

/**
 * @brief Destroy a track and free its memory.
 * @param track Track, or null.
 */
void delete_track(void* track)
{
    if (track != 0)
    {
        ((FieldUnaryCallback*)track)->callback(1);
    }
}

/**
 * @brief Append nothing. A track that can take keys overrides this.
 * @param track Unused.
 * @return Always zero.
 */
s32 func_00214FD0(void* track)
{
    return 0;
}

/**
 * @brief Replace nothing. A track that can take keys overrides this.
 * @param track Unused.
 * @return Always zero.
 */
s32 func_00214FE0(void* track)
{
    return 0;
}

/**
 * @brief Insert nothing. A track that can take keys overrides this.
 * @param track Unused.
 * @return Always zero.
 */
s32 func_00214FF0(void* track)
{
    return 0;
}

/**
 * @brief Read nothing. A track that can take keys overrides this.
 * @param track Unused.
 * @return Always zero.
 */
s32 func_00215000(void* track)
{
    return 0;
}

/**
 * @brief Store nothing. A track that can take keys overrides this.
 * @param track Unused.
 */
void func_00215010(void* track)
{
}

/**
 * @brief Reset nothing. A track that can take keys overrides this.
 * @param track Unused.
 */
void func_00215020(void* track)
{
}

/** @brief Return a pooled track to its pool, or delete an ordinary track. */
void LibPooledVectorCurveTrack::release()
{
    if (this != 0)
    {
        if (state.pooled)
        {
            return_to_pool();
        }
        else
        {
            delete this;
        }
    }
}

/**
 * @brief Release a vector curve track and return it to the shared pool.
 */
void FieldPooledHermiteVectorTrack::return_to_pool()
{
    func_002181B0(this);
    free_vector_curve_track_slot(g_vector_curve_track_pool, (BootPooledVectorCurveTrack*)this);
}

/**
 * @brief Interpolate a float track's current segment.
 * @param object Track.
 * @param key Position on the track.
 * @return The value.
 */
float interpolate_float_segment(void* object, float key)
{
    return lib_float_segment_interpolate(object, key);
}

/** @brief Return a pooled track to its pool, or delete an ordinary track. */
void LibPooledVectorTrack::release()
{
    if (this != 0)
    {
        if (state.pooled)
        {
            return_to_pool();
        }
        else
        {
            delete this;
        }
    }
}

/**
 * @brief Release a vector track and return it to the shared pool.
 */
void FieldPooledVectorTrack::return_to_pool()
{
    func_00217660(this);
    free_vector_track_slot(g_vector_track_pool, (BootPooledVectorTrack*)this);
}

struct ResetVector90_0020D730
{
    u8 pad[0x90];
    FieldVec4B value;
};

/** @brief Forget the keys of the vector track and set its modes and search positions to their defaults. */
void FieldVectorTrack::reset()
{
    ((ResetVector90_0020D730*)this)->value = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    func_00217280(this);
}

/**
 * @brief Subtract the first three components of one vector from another.
 * @param left Vector to subtract from.
 * @param right Vector to subtract.
 * @return left minus right, keeping left's fourth component.
 */
static inline FieldVec4B vector_difference(const FieldVec4B& left, const FieldVec4B& right)
{
    FieldVec4B value(left);
    value.x -= right.x;
    value.y -= right.y;
    value.z -= right.z;
    return value;
}

/**
 * @brief Add the first three components of two vectors.
 * @param left First vector.
 * @param right Vector to add.
 * @return left plus right, keeping left's fourth component.
 */
static inline FieldVec4B vector_sum(const FieldVec4B& left, const FieldVec4B& right)
{
    FieldVec4B value(left);
    value.x += right.x;
    value.y += right.y;
    value.z += right.z;
    return value;
}

/**
 * @brief Scale all four components of a vector.
 * @param scale Factor to multiply by.
 * @param vector Vector to scale.
 * @return The scaled vector.
 */
static inline FieldVec4B vector_scaled(float scale, const FieldVec4B& vector)
{
    FieldVec4B value(vector);
    return value *= scale;
}

#pragma push
#pragma optimization_level 3
/**
 * @brief Evaluate the track at a key and cache the value and its change per second.
 * @param key Evaluation key.
 * @return Evaluated vector.
 */
FieldVec4A LibVectorTrack::sample(float key)
{
    s32 lower;
    s32 upper;
    float wrapped_key;
    u8 extrapolate;

    if (!key_array || !state.key_count)
    {
        return FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    }

    if (state.search_index >= state.key_capacity)
    {
        state.search_index = 0;
    }

    if (state.key_count == 1 && (!(key < key_array[0].value.w) || state.before_mode != LIB_TRACK_END_USE_PRE_START_KEY))
    {
        return *reinterpret_cast<FieldVec4A*>(&key_array[0].value);
    }

    if (key < key_array[0].value.w && state.before_mode == LIB_TRACK_END_USE_PRE_START_KEY)
    {
        upper = 0;
        wrapped_key = key;
        lower = -1;
    }
    else
    {
        wrapped_key = update_cycle_count(key);

        if (state.before_mode == LIB_TRACK_END_HOLD && state.cycle_count < 0)
        {
            return *reinterpret_cast<FieldVec4A*>(&key_array[0].value);
        }

        if (state.after_mode == LIB_TRACK_END_HOLD && state.cycle_count > 0)
        {
            return *reinterpret_cast<FieldVec4A*>(&key_array[state.key_count - 1].value);
        }

        extrapolate = find_surrounding_keys(wrapped_key, &lower, &upper);

        if (extrapolate)
        {
            wrapped_key = key;
        }
    }

    if (state.segment_lower != lower || state.segment_upper != upper)
    {
        state.segment_lower = lower;
        state.segment_upper = upper;
        LibVectorTrackKey* first = lower >= 0 ? key_array + lower : &single_key;
        sample_history.reset();
        sample_history.push_sample(first->value.w, reinterpret_cast<const FieldVec4A*>(&first->value));
        s32 last = state.key_count - 1;
        s32 upper_index = upper;

        if (upper_index == last && ((!(key < key_array[0].value.w) && state.after_mode == LIB_TRACK_END_CYCLE_TO_FIRST) ||
                                    (key < key_array[0].value.w && state.before_mode == LIB_TRACK_END_CYCLE_TO_FIRST)))
        {
            LibVectorTrackKey* entries = key_array;
            LibVectorTrackKey* second = entries + upper_index;
            sample_history.push_sample(second->value.w, reinterpret_cast<const FieldVec4A*>(&entries[0].value));
        }
        else if (lower < upper_index)
        {
            LibVectorTrackKey* second = key_array + upper_index;
            sample_history.push_sample(second->value.w, reinterpret_cast<const FieldVec4A*>(&second->value));
        }
        else
        {
            LibVectorTrackKey* second = key_array + last;
            sample_history.push_sample(second->value.w, reinterpret_cast<const FieldVec4A*>(&key_array[upper_index].value));
        }
    }

    FieldVec4B result = sample_history.sample(wrapped_key);

    if ((state.before_mode == LIB_TRACK_END_OFFSET_CYCLE && state.cycle_count < 0) || (state.after_mode == LIB_TRACK_END_OFFSET_CYCLE && state.cycle_count > 0))
    {
        FieldVec4B delta = vector_difference(key_array[state.key_count - 1].value, key_array[0].value);
        result += vector_scaled((float)state.cycle_count, delta);
    }

    value_rate = vector_scaled(1.0f / g_frame_ticks, vector_difference(result, last_value));
    last_value = result;
    return *reinterpret_cast<FieldVec4A*>(&result);
}
#pragma pop

/**
 * @brief Subtract the first three components.
 * @param left Vector to subtract from.
 * @param right Vector to subtract.
 * @return Difference, keeping the left vector's fourth component.
 */
static inline FieldVec4A sequence_difference(const FieldVec4B& left, const FieldVec4B& right)
{
    FieldVec4A value;
    *(unsigned __int128*)&value = *(const unsigned __int128*)&left;
    value.x -= right.x;
    value.y -= right.y;
    value.z -= right.z;
    return value;
}

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
/**
 * @brief Write the difference between the last and first key values.
 * @param output Receives the difference.
 */
void LibVectorTrack::get_end_delta(void* output) const
{
    if (key_array != 0)
    {
        *static_cast<FieldVec4B*>(output) = sequence_difference(static_cast<const LibVectorTrackKey*>(key_array)[state.key_count - 1].value,
                                                                static_cast<const LibVectorTrackKey*>(key_array)[0].value);
    }
}
#pragma pop

/**
 * @brief Get how fast the value of the vector track changed at the last lookup.
 * @param output Receives the value.
 */
void FieldVectorTrack::get_rate(FieldVec4B* output) const
{
    *output = *(const FieldVec4A*)((const u8*)this + 0xA0);
}

/** @brief Forget the keys of the float track and set its modes and search positions to their defaults. */
void BootFloatTrack::reset_state()
{
    ClearForwardWordOwnertext_0020D730* state = (ClearForwardWordOwnertext_0020D730*)this;
    state->unk48 = 0;
    func_00217720(this);
}

/**
 * @brief Get the difference between the last and the first value of the float track.
 * @param output Receives the value.
 */
void BootFloatTrack::get_end_delta(float* output) const
{
    const FloatKeyScanOwner_text_0020D730_08* receiver = (const FloatKeyScanOwner_text_0020D730_08*)this;
    FloatDiffEntry_text_0020D730_08* entries = (FloatDiffEntry_text_0020D730_08*)receiver->entries;

    if (entries != 0)
    {
        *output = entries[receiver->count18 - 1].value - entries[0].value;
    }
}

/**
 * @brief Get how fast the value of the float track changed at the last lookup.
 * @param output Receives the value.
 */
void BootFloatTrack::get_value_rate(float* output) const
{
    *output = *(const float*)((const u8*)this + 0x4C);
}

/** @brief Start without samples and with a zero rotation. */
FieldQuaternionHistory::FieldQuaternionHistory()
{
    unk00 = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
}

/** @brief Start without samples and with a zero vector. */
FieldVectorHistory::FieldVectorHistory()
{
    unk00 = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
}

/**
 * @brief Store a value and key in the two-entry history and count it, up to two.
 * @param key Key to store.
 * @param value Value to store.
 */
void FieldVectorHistory::push_sample(float key, const FieldVec4A* value)
{
    values[next_index] = *value;
    keys[next_index] = key;

    if (++next_index >= 2)
    {
        next_index = 0;
    }

    if (++sample_count > 2)
    {
        sample_count = 2;
    }
}

/**
 * @brief Start a float history with the value zero and without samples.
 * @param receiver History.
 * @return The history.
 */
void* func_002158B0(void* receiver)
{
    N59Receiver0_0020D730* object = (N59Receiver0_0020D730*)receiver;
    func_00216B30(receiver);
    object->vtable = D_15D300;
    object->unk00 = 0;
    return receiver;
}

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
/**
 * @brief Append a keyframe.
 * @param value Keyframe value.
 * @param key Sort key, stored in the value's w.
 * @return Nonzero when the keyframe was stored.
 */
bool LibVectorKeyTrack::on_append_key(const FieldVec4A* value, float key)
{
    if (key_array == 0)
    {
        return 0;
    }

    if (state.key_count >= state.key_capacity)
    {
        return 0;
    }

    static_cast<LibVectorTrackKey*>(key_array)[state.key_count].value = *value;
    static_cast<LibVectorTrackKey*>(key_array)[state.key_count].value.w = key;
    state.span = key - static_cast<LibVectorTrackKey*>(key_array)[0].value.w;
    state.segment_lower = -1;
    state.segment_upper = -1;
    state.key_count++;
    return 1;
}
#pragma pop

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
/**
 * @brief Replace an indexed keyframe.
 * @param index Keyframe index.
 * @param key Sort key, stored in the value's w.
 * @param value Keyframe value.
 * @return Nonzero when the keyframe was stored.
 */
bool LibVectorKeyTrack::on_replace_key(s32 index, float key, const FieldVec4A* value)
{
    if (key_array == 0)
    {
        return 0;
    }

    if (index >= state.key_capacity)
    {
        return 0;
    }

    static_cast<LibVectorTrackKey*>(key_array)[index].value = *value;
    static_cast<LibVectorTrackKey*>(key_array)[index].value.w = key;

    if (index == state.key_count - 1)
    {
        state.span = key - static_cast<LibVectorTrackKey*>(key_array)[0].value.w;
    }

    state.segment_lower = -1;
    state.segment_upper = -1;
    return 1;
}
#pragma pop

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
/**
 * @brief Read an indexed keyframe.
 * @param index Keyframe index.
 * @param key Receives the sort key, or null.
 * @param value Receives the value, or null.
 * @param first Unused; these keys have no tangents.
 * @param second Unused; these keys have no tangents.
 * @return One when the index is within the capacity, otherwise zero.
 */
s32 LibVectorKeyTrack::read_key(s32 index, float* key, void* value, void* first, void* second) const
{
    if (key_array == 0)
    {
        return 0;
    }

    if (index >= state.key_capacity)
    {
        return 0;
    }

    if (key)
    {
        *key = static_cast<const LibVectorTrackKey*>(key_array)[index].value.w;
    }

    if (value)
    {
        *static_cast<FieldVec4B*>(value) = static_cast<const LibVectorTrackKey*>(key_array)[index].value;
    }

    return 1;
}
#pragma pop

struct ResetVectorB0_0020D730
{
    u8 pad[0xB0];
    FieldVec4B value;
};

/** @brief Forget the keys of the vector curve track and set its modes and search positions to their defaults. */
void FieldHermiteVectorTrack::reset()
{
    ((ResetVectorB0_0020D730*)this)->value = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    ((FieldHermiteVectorTrackBase*)((Battle217D70Object*)this))->FieldHermiteVectorTrackBase::reset();
}

/**
 * @brief Return a vector curve track's last keyframe.
 * @param track Track with at least one keyframe.
 * @return The last keyframe.
 */
static inline LibVectorCurveTrackKey& last_entry(LibVectorCurveTrackBase* track)
{
    return static_cast<LibVectorCurveTrackKey*>(track->key_array)[track->state.key_count - 1];
}

/**
 * @brief Return a keyframe's key.
 * @param entry Keyframe.
 * @return The key, stored in the value's fourth component.
 */
static inline float key_of(const LibVectorCurveTrackKey* entry)
{
    return entry->value.w;
}

#pragma push
#pragma optimization_level 3
#pragma inline_depth(7)
/**
 * @brief Evaluate the track at a key, extrapolating past either end, and cache the value and its change per frame.
 * @param key Evaluation key.
 * @return Evaluated vector.
 */
FieldVec4A LibVectorCurveTrack::sample(float key)
{
    s32 lower;
    s32 upper;
    float wrapped_key;
    u8 extrapolate;
    FieldVec4B result;

    if (!key_array || !state.key_count)
    {
        return FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    }

    if (state.search_index >= state.key_capacity)
    {
        state.search_index = 0;
    }

    if (state.key_count == 1 && (!(key < static_cast<LibVectorCurveTrackKey*>(key_array)[0].value.w) || state.before_mode != LIB_TRACK_END_USE_PRE_START_KEY))
    {
        return *reinterpret_cast<FieldVec4A*>(&static_cast<LibVectorCurveTrackKey*>(key_array)[0].value);
    }

    extrapolate = 0;

    if (key < static_cast<LibVectorCurveTrackKey*>(key_array)[0].value.w && state.before_mode == LIB_TRACK_END_USE_PRE_START_KEY)
    {
        upper = 0;
        wrapped_key = key;
        lower = -1;
    }
    else
    {
        wrapped_key = update_cycle_count(key);

        if (state.cycle_count)
        {
            if (state.before_mode == LIB_TRACK_END_HOLD && state.cycle_count < 0)
            {
                return *reinterpret_cast<FieldVec4A*>(&static_cast<LibVectorCurveTrackKey*>(key_array)[0].value);
            }

            if (state.after_mode == LIB_TRACK_END_HOLD && state.cycle_count > 0)
            {
                return *reinterpret_cast<FieldVec4A*>(&static_cast<LibVectorCurveTrackKey*>(key_array)[state.key_count - 1].value);
            }
        }

        extrapolate = find_surrounding_keys(wrapped_key, &lower, &upper);

        if (extrapolate)
        {
            wrapped_key = key;
        }
    }

    if (!extrapolate)
    {
        if (state.segment_lower != lower || state.segment_upper != upper)
        {
            state.segment_lower = lower;
            state.segment_upper = upper;
            LibVectorCurveTrackKey* first = lower >= 0 ? static_cast<LibVectorCurveTrackKey*>(key_array) + lower : &single_key;
            s32 last = state.key_count - 1;

            if (upper == last && ((!(key < static_cast<LibVectorCurveTrackKey*>(key_array)[0].value.w) && state.after_mode == LIB_TRACK_END_CYCLE_TO_FIRST) ||
                                  (key < static_cast<LibVectorCurveTrackKey*>(key_array)[0].value.w && state.before_mode == LIB_TRACK_END_CYCLE_TO_FIRST)))
            {
                LibVectorCurveTrackKey* entries = static_cast<LibVectorCurveTrackKey*>(key_array);
                LibVectorCurveTrackKey* second = entries + upper;
                curve_segment.set_endpoints(first->value.w, second->value.w, reinterpret_cast<const FieldVec4A*>(&first->value),
                                            reinterpret_cast<const FieldVec4A*>(&first->out_tangent), reinterpret_cast<const FieldVec4A*>(&entries[0].value),
                                            reinterpret_cast<const FieldVec4A*>(&entries[0].in_tangent));
            }
            else if (lower < upper)
            {
                LibVectorCurveTrackKey* second = static_cast<LibVectorCurveTrackKey*>(key_array) + upper;
                curve_segment.set_endpoints(first->value.w, second->value.w, reinterpret_cast<const FieldVec4A*>(&first->value),
                                            reinterpret_cast<const FieldVec4A*>(&first->out_tangent), reinterpret_cast<const FieldVec4A*>(&second->value),
                                            reinterpret_cast<const FieldVec4A*>(&second->in_tangent));
            }
            else
            {
                LibVectorCurveTrackKey* second = static_cast<LibVectorCurveTrackKey*>(key_array) + last;
                curve_segment.set_endpoints(first->value.w, second->value.w, reinterpret_cast<const FieldVec4A*>(&first->value),
                                            reinterpret_cast<const FieldVec4A*>(&first->out_tangent), reinterpret_cast<const FieldVec4A*>(&second->value),
                                            reinterpret_cast<const FieldVec4A*>(&second->in_tangent));
            }
        }

        result = curve_segment.interpolate(wrapped_key);

        if (state.cycle_count && ((state.before_mode == LIB_TRACK_END_OFFSET_CYCLE && state.cycle_count < 0) ||
                                  (state.after_mode == LIB_TRACK_END_OFFSET_CYCLE && state.cycle_count > 0)))
        {
            FieldVec4B delta = vector_difference(static_cast<LibVectorCurveTrackKey*>(key_array)[state.key_count - 1].value,
                                                 static_cast<LibVectorCurveTrackKey*>(key_array)[0].value);
            result += vector_scaled((float)state.cycle_count, delta);
        }
    }
    else
    {
        FieldVec4B slope;

        if (wrapped_key < key)
        {
            slope = vector_scaled(1.0f / (last_entry(this).value.w - key_of(static_cast<LibVectorCurveTrackKey*>(key_array) + (state.key_count - 2))),
                                  static_cast<LibVectorCurveTrackKey*>(key_array)[state.key_count - 1].in_tangent);
            result =
                vector_sum(static_cast<LibVectorCurveTrackKey*>(key_array)[state.key_count - 1].value, vector_scaled(key - last_entry(this).value.w, slope));
        }
        else
        {
            slope =
                vector_scaled(1.0f / (key_of(static_cast<LibVectorCurveTrackKey*>(key_array) + 1) - key_of(static_cast<LibVectorCurveTrackKey*>(key_array))),
                              static_cast<LibVectorCurveTrackKey*>(key_array)[0].out_tangent);
            result = vector_sum(static_cast<LibVectorCurveTrackKey*>(key_array)[0].value,
                                vector_scaled(key - static_cast<LibVectorCurveTrackKey*>(key_array)[0].value.w, slope));
        }
    }

    value_rate = vector_scaled(g_inverse_frame_ticks, vector_difference(result, last_value));
    last_value = result;
    return *reinterpret_cast<FieldVec4A*>(&result);
}
#pragma pop

/**
 * @brief Append a keyframe.
 * @param value Keyframe value.
 * @param in_tangent Tangent arriving at the key.
 * @param out_tangent Tangent leaving the key.
 * @param key Sort key.
 * @return Nonzero when the keyframe was stored.
 */
bool LibVectorCurveTrack::append_curve_key(const FieldVec4A* value, const FieldVec4A* in_tangent, const FieldVec4A* out_tangent, float key)
{
    if (key_array == 0)
    {
        return 0;
    }

    if (state.key_count >= state.key_capacity)
    {
        return 0;
    }

    static_cast<LibVectorCurveTrackKey*>(key_array)[state.key_count].value = *value;
    static_cast<LibVectorCurveTrackKey*>(key_array)[state.key_count].in_tangent = *in_tangent;
    static_cast<LibVectorCurveTrackKey*>(key_array)[state.key_count].out_tangent = *out_tangent;
    static_cast<LibVectorCurveTrackKey*>(key_array)[state.key_count].value.w = key;
    state.span = key - static_cast<LibVectorCurveTrackKey*>(key_array)[0].value.w;
    state.key_count++;
    return 1;
}

/**
 * @brief Return a vector, or a zeroed fallback when it is missing.
 * @param vector Optional vector.
 * @param zero Storage for the zero vector.
 * @return The vector, or zero after clearing it.
 */
static inline const FieldVec4A* track_vector(const FieldVec4A* vector, FieldVec4A* zero)
{
    if (!vector)
    {
        zero->x = 0.0f;
        zero->y = 0.0f;
        zero->z = 0.0f;
        zero->w = 0.0f;
        return zero;
    }

    return vector;
}

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
/**
 * @brief Append a keyframe, using zero vectors for missing auxiliary vectors.
 * @param value Key value.
 * @param in_tangent Tangent arriving at the key.
 * @param out_tangent Tangent leaving the key.
 * @param key Key the keyframe sits at.
 * @return Nonzero when the keyframe was stored.
 */
bool LibVectorCurveTrack::append_key(const void* value, const void* in_tangent, const void* out_tangent, float key)
{
    FieldVec4A zero_first;
    FieldVec4A zero_second;
    out_tangent = track_vector(static_cast<const FieldVec4A*>(out_tangent), &zero_second);
    in_tangent = track_vector(static_cast<const FieldVec4A*>(in_tangent), &zero_first);
    return append_curve_key(static_cast<const FieldVec4A*>(value), static_cast<const FieldVec4A*>(in_tangent), static_cast<const FieldVec4A*>(out_tangent),
                            key);
}
#pragma pop

/**
 * @brief Replace an indexed keyframe.
 * @param index Keyframe index.
 * @param key Sort key.
 * @param value Keyframe value.
 * @param in_tangent Tangent arriving at the key.
 * @param out_tangent Tangent leaving the key.
 * @return Nonzero when the keyframe was stored.
 */
bool LibVectorCurveTrack::replace_curve_key(s32 index, float key, const FieldVec4A* value, const FieldVec4A* in_tangent, const FieldVec4A* out_tangent)
{
    if (key_array == 0)
    {
        return 0;
    }

    if (index >= state.key_capacity)
    {
        return 0;
    }

    static_cast<LibVectorCurveTrackKey*>(key_array)[index].value = *value;
    static_cast<LibVectorCurveTrackKey*>(key_array)[index].in_tangent = *in_tangent;
    static_cast<LibVectorCurveTrackKey*>(key_array)[index].out_tangent = *out_tangent;
    static_cast<LibVectorCurveTrackKey*>(key_array)[index].value.w = key;

    if (index == state.key_count - 1)
    {
        state.span = key - static_cast<LibVectorCurveTrackKey*>(key_array)[0].value.w;
    }

    return 1;
}

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
/**
 * @brief Replace an indexed keyframe, using zero vectors for missing auxiliary vectors.
 * @param index Key index.
 * @param key Key the keyframe sits at.
 * @param value Key value.
 * @param in_tangent Tangent arriving at the key.
 * @param out_tangent Tangent leaving the key.
 * @return Nonzero when the keyframe was stored.
 */
bool LibVectorCurveTrack::replace_key(s32 index, float key, const void* value, const void* in_tangent, const void* out_tangent)
{
    FieldVec4A zero_first;
    FieldVec4A zero_second;
    out_tangent = track_vector(static_cast<const FieldVec4A*>(out_tangent), &zero_second);
    in_tangent = track_vector(static_cast<const FieldVec4A*>(in_tangent), &zero_first);
    return replace_curve_key(index, key, static_cast<const FieldVec4A*>(value), static_cast<const FieldVec4A*>(in_tangent),
                             static_cast<const FieldVec4A*>(out_tangent));
}
#pragma pop

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
/**
 * @brief Insert a keyframe, using zero vectors for missing auxiliary vectors.
 * @param index Key index.
 * @param key Key the keyframe sits at.
 * @param value Key value.
 * @param in_tangent Tangent arriving at the key.
 * @param out_tangent Tangent leaving the key.
 * @return Nonzero when the keyframe was stored.
 */
s32 LibVectorCurveTrack::insert_key(s32 index, float key, const void* value, const void* in_tangent, const void* out_tangent)
{
    FieldVec4A zero_first;
    FieldVec4A zero_second;
    out_tangent = track_vector(static_cast<const FieldVec4A*>(out_tangent), &zero_second);
    in_tangent = track_vector(static_cast<const FieldVec4A*>(in_tangent), &zero_first);
    return insert_curve_key(index, key, static_cast<const FieldVec4A*>(value), static_cast<const FieldVec4A*>(in_tangent),
                            static_cast<const FieldVec4A*>(out_tangent));
}
#pragma pop

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
/**
 * @brief Store a single keyframe, using zero vectors for missing auxiliary vectors.
 * @param value Key value.
 * @param in_tangent Tangent arriving at the key.
 * @param out_tangent Tangent leaving the key.
 * @param key Key the keyframe sits at.
 */
void LibVectorCurveTrack::set_single_key(const void* value, const void* in_tangent, const void* out_tangent, float key)
{
    FieldVec4A zero_first;
    FieldVec4A zero_second;
    out_tangent = track_vector(static_cast<const FieldVec4A*>(out_tangent), &zero_second);
    in_tangent = track_vector(static_cast<const FieldVec4A*>(in_tangent), &zero_first);
    set_single_curve_key(static_cast<const FieldVec4A*>(value), static_cast<const FieldVec4A*>(in_tangent), static_cast<const FieldVec4A*>(out_tangent), key);
}
#pragma pop

/**
 * @brief Read an indexed keyframe.
 * @param index Keyframe index.
 * @param key Receives the sort key.
 * @param value Receives the value.
 * @param first Receives the first auxiliary vector.
 * @param second Receives the second auxiliary vector.
 * @return One when the index is within the capacity, otherwise zero.
 */
s32 LibVectorCurveTrack::read_key(s32 index, float* key, void* value, void* first, void* second) const
{
    if (key_array == 0)
    {
        return 0;
    }

    if (index >= state.key_capacity)
    {
        return 0;
    }

    if (key)
    {
        *key = static_cast<const LibVectorCurveTrackKey*>(key_array)[index].value.w;
    }

    if (value)
    {
        *static_cast<FieldVec4B*>(value) = static_cast<const LibVectorCurveTrackKey*>(key_array)[index].value;
    }

    if (first)
    {
        *static_cast<FieldVec4B*>(first) = static_cast<const LibVectorCurveTrackKey*>(key_array)[index].in_tangent;
    }

    if (second)
    {
        *static_cast<FieldVec4B*>(second) = static_cast<const LibVectorCurveTrackKey*>(key_array)[index].out_tangent;
    }

    return 1;
}

/** @brief Reset to a single zero keyframe at key zero. */
void LibVectorCurveTrack::reset_keys()
{
    FieldVec4A zero(0.0f, 0.0f, 0.0f, 0.0f);
    set_single_key(&zero, &zero, &zero, 0.0f);
}

/**
 * @brief Get how fast the value of the vector curve track changed at the last lookup.
 * @param output Receives the value.
 */
void FieldHermiteVectorTrack::get_rate(FieldVec4B* output) const
{
    *output = *(const FieldVec4A*)((const u8*)this + 0xC0);
}

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
/**
 * @brief Return the difference between the endpoint vectors.
 * @param output Receives the difference.
 */
void LibVectorCurveTrack::get_end_delta(void* output) const
{
    if (key_array != 0)
    {
        *static_cast<FieldVec4B*>(output) = sequence_difference(static_cast<const LibVectorCurveTrackKey*>(key_array)[state.key_count - 1].value,
                                                                static_cast<const LibVectorCurveTrackKey*>(key_array)[0].value);
    }
}
#pragma pop

/** @brief Forget the keys of the float curve track and set its modes and search positions to their defaults. */
void BootFloatCurveTrack::reset_state()
{
    ClearForwardWordOwnertext_0020D730* state = (ClearForwardWordOwnertext_0020D730*)this;
    state->unk4c = 0;
    func_00218270(this);
}

#pragma push
#pragma optimization_level 4
/**
 * @brief Append a keyframe, with zero for a missing tangent.
 * @param value Keyframe value.
 * @param in_tangent Incoming tangent, or null for zero.
 * @param out_tangent Outgoing tangent, or null for zero.
 * @param key Sort key.
 * @return Nonzero when the keyframe was stored.
 */
bool LibFloatCurveTrack::append_key(const void* value, const void* in_tangent, const void* out_tangent, float key)
{
    float in_value;
    float out_value;
    out_value = (out_tangent == 0) ? 0.0f : *static_cast<const float*>(out_tangent);
    out_tangent = &out_value;
    in_value = (in_tangent == 0) ? 0.0f : *static_cast<const float*>(in_tangent);
    in_tangent = &in_value;
    return append_curve_key(static_cast<const float*>(value), static_cast<const float*>(in_tangent), static_cast<const float*>(out_tangent), key);
}
#pragma pop

#pragma push
#pragma optimization_level 4
/**
 * @brief Replace a keyframe, with zero for a missing tangent.
 * @param index Keyframe index.
 * @param key Sort key.
 * @param value Keyframe value.
 * @param in_tangent Incoming tangent, or null for zero.
 * @param out_tangent Outgoing tangent, or null for zero.
 * @return Nonzero when the keyframe was stored.
 */
bool LibFloatCurveTrack::replace_key(s32 index, float key, const void* value, const void* in_tangent, const void* out_tangent)
{
    float in_value;
    float out_value;
    out_value = (out_tangent == 0) ? 0.0f : *static_cast<const float*>(out_tangent);
    out_tangent = &out_value;
    in_value = (in_tangent == 0) ? 0.0f : *static_cast<const float*>(in_tangent);
    in_tangent = &in_value;
    return replace_curve_key(index, key, static_cast<const float*>(value), static_cast<const float*>(in_tangent), static_cast<const float*>(out_tangent));
}
#pragma pop

#pragma push
#pragma optimization_level 4
/**
 * @brief Insert a keyframe, with zero for a missing tangent.
 * @param index Keyframe index.
 * @param key Sort key.
 * @param value Keyframe value.
 * @param in_tangent Incoming tangent, or null for zero.
 * @param out_tangent Outgoing tangent, or null for zero.
 * @return Nonzero when the keyframe was stored.
 */
s32 LibFloatCurveTrack::insert_key(s32 index, float key, const void* value, const void* in_tangent, const void* out_tangent)
{
    float in_value;
    float out_value;
    out_value = (out_tangent == 0) ? 0.0f : *static_cast<const float*>(out_tangent);
    out_tangent = &out_value;
    in_value = (in_tangent == 0) ? 0.0f : *static_cast<const float*>(in_tangent);
    in_tangent = &in_value;
    return insert_curve_key(index, key, static_cast<const float*>(value), static_cast<const float*>(in_tangent), static_cast<const float*>(out_tangent));
}
#pragma pop

#pragma push
#pragma optimization_level 4
/**
 * @brief Store the single keyframe, with zero for a missing tangent.
 * @param value Keyframe value.
 * @param in_tangent Incoming tangent, or null for zero.
 * @param out_tangent Outgoing tangent, or null for zero.
 * @param key Sort key.
 */
void LibFloatCurveTrack::set_single_key(const void* value, const void* in_tangent, const void* out_tangent, float key)
{
    float in_value;
    float out_value;
    out_value = (out_tangent == 0) ? 0.0f : *static_cast<const float*>(out_tangent);
    out_tangent = &out_value;
    in_value = (in_tangent == 0) ? 0.0f : *static_cast<const float*>(in_tangent);
    in_tangent = &in_value;
    set_single_curve_key(static_cast<const float*>(value), static_cast<const float*>(in_tangent), static_cast<const float*>(out_tangent), key);
}
#pragma pop

#pragma push
#pragma optimization_level 4
/** @brief Reset to a single zero keyframe at key zero. */
void LibFloatCurveTrack::reset_keys()
{
    float zero = 0.0f;
    set_single_key(&zero, &zero, &zero, 0.0f);
}
#pragma pop

/**
 * @brief Get how fast the value of the float curve track changed at the last lookup.
 * @param output Receives the value.
 */
void BootFloatCurveTrack::get_value_rate(float* output) const
{
    *output = *(const float*)((const u8*)this + 0x50);
}

/**
 * @brief Get the difference between the last and the first value of the float curve track.
 * @param output Receives the value.
 */
void BootFloatCurveTrack::get_end_delta(float* output) const
{
    const FloatKeyScanOwner_text_0020D730_10* receiver = (const FloatKeyScanOwner_text_0020D730_10*)this;
    FloatDiffEntry_text_0020D730_10* entries = (FloatDiffEntry_text_0020D730_10*)receiver->entries;

    if (entries != 0)
    {
        *output = entries[receiver->count20 - 1].value - entries[0].value;
    }
}

/** @brief Leave the segment unset. set_segment fills it. */
FieldHermiteVectorSegment::FieldHermiteVectorSegment()
{
}

/**
 * @brief Set the segment from the keys, values and tangents at its two ends.
 * @param from_key Key the segment starts at.
 * @param to_key Key the segment ends at.
 * @param from_value Value at the start key.
 * @param from_tangent Tangent at the start key.
 * @param to_value Value at the end key.
 * @param to_tangent Tangent at the end key.
 */
void FieldHermiteVectorSegment::set_segment(float from_key, float to_key, const FieldVec4A* from_value, const FieldVec4A* from_tangent,
                                            const FieldVec4A* to_value, const FieldVec4A* to_tangent)
{
    start_value = *from_value;
    start_key = from_key;
    start_tangent = *from_tangent;
    end_value = *to_value;
    end_key = to_key;
    end_tangent = *to_tangent;
    key_span = to_key - from_key;

    if (key_span == 0.0f)
    {
        key_span = 1.0f;
    }
}

/** @brief Leave the segment unset. set_endpoints fills it. */
BootFloatSegmentBase::BootFloatSegmentBase()
{
}

#pragma push
#pragma inline_depth(7)
/**
 * @brief Set the segment from the values, tangents and keys at its two ends.
 * @param from_value Value at the start key.
 * @param from_tangent Tangent at the start key.
 * @param to_value Value at the end key.
 * @param to_tangent Tangent at the end key.
 * @param from_key Key the segment starts at.
 * @param to_key Key the segment ends at.
 */
void BootFloatSegmentBase::set_endpoints(const float* from_value, const float* from_tangent, const float* to_value, const float* to_tangent, float from_key,
                                         float to_key)
{
    start_value = *from_value;
    start_key = from_key;
    start_tangent = *from_tangent;
    end_value = *to_value;
    end_key = to_key;
    end_tangent = *to_tangent;
    key_span = to_key - from_key;

    if (key_span == 0.0f)
    {
        key_span = 1.0f;
    }
}
#pragma pop

/** @brief Start without samples. */
FieldQuaternionHistoryBase::FieldQuaternionHistoryBase()
{
    clear_samples();
}

/** @brief Forget the stored samples. */
void FieldQuaternionHistoryBase::clear_samples()
{
    sample_count = 0;
    next_index = 0;
    unk14 = 0;
    unk18 = 0;
}

/** @brief Start without samples. */
FieldVectorHistoryBase::FieldVectorHistoryBase()
{
    clear_samples();
}

/** @brief Forget the stored samples. */
void FieldVectorHistoryBase::clear_samples()
{
    sample_count = 0;
    next_index = 0;
    unk14 = 0;
    unk18 = 0;
}

/**
 * @brief Start the base of a float history without samples.
 * @param history History.
 * @return The history.
 */
void* func_00216B30(void* history)
{
    ((WrapperPointerSlots*)history)->field10 = D_15D2B0;
    static_cast<LibLinearFloatHistory*>(history)->reset();
    return history;
}

/** @brief Forget the stored samples. */
void LibLinearFloatHistory::reset()
{
    sample_count = 0;
    next_index = 0;
    unk08 = 0;
    unk0C = 0;
}

struct Battle216B90Object
{
    s32 unk00;
};

/**
 * @brief Free the keys of a packed rotation track and destroy it.
 * @param self Track.
 * @param delete_flag Positive to free the memory too.
 * @return The track.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00216B90(Battle216B90Object* self, s16 delete_flag)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15D220;
        func_00216C00(self);

        if (self != 0)
        {
            self->unk00 = (s32)D_15C920;
        }

        if (delete_flag > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

/**
 * @brief Release owned keyframe storage and clear the keyframe pointer.
 */
void FieldFloatTrackBase::free_keys()
{
    if (!state.external_keys)
    {
        delete[] static_cast<FieldFloatKey*>(keys);
    }

    keys = 0;
}

struct Battle216C50Object
{
    s32 unk00;
};

/** @brief Free the keys of a rotation curve track and destroy it. */
FieldQuaternionCurveTrackBase::~FieldQuaternionCurveTrackBase()
{
    free_keys();
}

/** 48-byte keyframe of FieldQuaternionCurveTrackBase: a key, a rotation and its control rotation. */
struct FieldQuaternionCurveKey
{
    /** @brief Leave the keyframe uninitialized. */
    FieldQuaternionCurveKey();

    float key;
    FieldVec4B value;
    FieldVec4B control;
};

/**
 * @brief Release owned keyframe storage and clear the keyframe pointer.
 */
void FieldQuaternionCurveTrackBase::free_keys()
{
    if (!state.external_keys)
    {
        delete[] static_cast<FieldQuaternionCurveKey*>(keys);
    }

    keys = 0;
}

struct Battle216D10Object
{
    s32 unk00;
};

/**
 * @brief Free the keys of a slerp rotation track and destroy it.
 * @param self Track.
 * @param delete_flag Positive to free the memory too.
 * @return The track.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00216D10(Battle216D10Object* self, s16 delete_flag)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15D100;
        func_00216F80(self);

        if (self != 0)
        {
            self->unk00 = (s32)D_15C920;
        }

        if (delete_flag > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

#pragma push
#pragma optimization_level 4
/**
 * @brief Reset array storage, counts, packed controls, and cached indices.
 */
void LibFloatQuaternionTrackBase::reset_state()
{
    key_array = 0;
    state.before_mode = LIB_TRACK_END_CYCLE;
    state.after_mode = LIB_TRACK_END_CYCLE;
    state.key_capacity = 0;
    state.key_count = 0;
    state.search_index = -1;
    state.cycle_count = 0;
    state.segment_lower = -1;
    state.segment_upper = -1;
    state.extends_segment = 0;
    state.external_keys = 0;
}
#pragma pop

/**
 * @brief Set how the slerp rotation track behaves before its first key.
 * @param track Track.
 * @param mode Behavior mode.
 */
void set_slerp_quaternion_track_before_mode(void* track, u8 mode)
{
    PackedModesOwner* receiver = static_cast<PackedModesOwner*>(track);
    receiver->at42.lowMode = mode;
    receiver->at42.hasModeFour = receiver->at42.lowMode == 4 || receiver->at42.highMode == 4;
}

/**
 * @brief Set how the slerp rotation track behaves after its last key.
 * @param track Track.
 * @param mode Behavior mode.
 */
void set_slerp_quaternion_track_after_mode(void* track, u8 mode)
{
    PackedModesOwner* receiver = static_cast<PackedModesOwner*>(track);
    receiver->at42.highMode = mode;
    receiver->at42.hasModeFour = receiver->at42.lowMode == 4 || receiver->at42.highMode == 4;
}

/**
 * @brief Return how many times the last lookup went around the slerp rotation track.
 * @param track Track.
 * @return Number of cycles.
 */
u32 get_slerp_quaternion_track_cycle_count(const void* track)
{
    const WordGetterOwnertext_0020D730* receiver = (const WordGetterOwnertext_0020D730*)track;
    return receiver->unk30;
}

/**
 * @brief Return how many keys the slerp rotation track has.
 * @return Number of keys.
 */
s16 BootSlerpQuaternionTrackBase::get_key_count() const
{
    const HalfwordGetterOwnertext_0020D730* receiver = (const HalfwordGetterOwnertext_0020D730*)this;
    return receiver->unk38;
}

/**
 * @brief Return how many keys the slerp rotation track has room for.
 * @return Number of keys.
 */
s16 BootSlerpQuaternionTrackBase::get_key_capacity()
{
    const HalfwordGetterOwnertext_0020D730* receiver = (const HalfwordGetterOwnertext_0020D730*)this;
    return receiver->unk3a;
}

/**
 * @brief Write the value of a slerp rotation track without keys, which is zero.
 * @param output Receives the value.
 */
void func_00216F00(void* output)
{
    FourWordClearOwnertext_0020D730* receiver = (FourWordClearOwnertext_0020D730*)output;
    receiver->words[0] = 0;
    receiver->words[1] = 0;
    receiver->words[2] = 0;
    receiver->words[3] = 0;
}

/**
 * @brief Evaluate the track at a key.
 * @param key Evaluation key.
 * @param output Receives the evaluated vector.
 */
void FieldSlerpQuaternionTrackBase::evaluate_to(float key, FieldVec4B* output) const
{
    *output = evaluate(key);
}

/**
 * @brief Return the array of keys of the slerp rotation track.
 * @param track Track.
 * @return Address of the keys.
 */
u32 get_slerp_quaternion_track_keys(const void* track)
{
    const WordGetterOwnertext_0020D730* receiver = (const WordGetterOwnertext_0020D730*)track;
    return receiver->unk04;
}

#pragma push
#pragma optimization_level 4
/** @brief Delete the key storage unless it is external, and clear the key pointer. */
void LibFloatQuaternionTrackBase::free_keys()
{
    if (!state.external_keys)
    {
        delete[] key_array;
    }

    key_array = 0;
}
#pragma pop

/**
 * @brief Wrap a key into the key span and record how many spans it was past the first key.
 * @param key Key to wrap.
 * @return Wrapped key, reflected on odd cycles in ping-pong mode.
 */
float LibVectorTrackBase::update_cycle_count(float key)
{
    float first = key_array[0].value.w;
    float quotient = (key - first) / state.span;

    if (key < first)
    {
        quotient -= 1.0f;
    }

    state.cycle_count = quotient;

    if (state.cycle_count)
    {
        float result = key - (float)state.cycle_count * state.span;

        if ((state.before_mode == LIB_TRACK_END_PING_PONG && state.cycle_count < 0) || (state.after_mode == LIB_TRACK_END_PING_PONG && state.cycle_count > 0))
        {
            s32 last_index = state.key_count - 1;
            LibVectorTrackKey* last_entry = key_array + last_index;
            float last = last_entry->value.w;

            if (state.cycle_count & 1)
            {
                result = first + (last - result);
            }
        }

        return result;
    }

    return key;
}

/**
 * @brief Find the keys around a key, starting from the cached search index.
 * @param key Key to place.
 * @param lower Receives the lower key index.
 * @param upper Receives the upper key index.
 * @return One when an end mode extends the first or last segment, otherwise zero.
 */
u8 LibVectorTrackBase::find_surrounding_keys(float key, s32* lower, s32* upper)
{
    s32 index;
    s32 count;
    s32 next;

    if (state.extends_segment)
    {
        if (state.before_mode == LIB_TRACK_END_EXTEND_SEGMENT && state.cycle_count < 0)
        {
            *lower = 0;
            *upper = 1;
            state.search_index = 0;
            return 1;
        }

        if (state.after_mode == LIB_TRACK_END_EXTEND_SEGMENT && state.cycle_count > 0)
        {
            *lower = state.key_count - 2;
            *upper = state.key_count - 1;
            state.search_index = state.key_count - 2;
            return 1;
        }
    }

    index = state.search_index;
    count = state.key_count;

    while (index > 0 && key < static_cast<LibVectorTrackKey*>(key_array)[index].value.w)
    {
        index--;
    }

    index = clamp_low(index, 0);

    while ((next = index + 1) < count && !(key < static_cast<LibVectorTrackKey*>(key_array)[next].value.w))
    {
        index++;
    }

    if (index >= count - 1)
    {
        *lower = count - 2;
        *upper = count - 1;
    }
    else
    {
        *lower = index;
        *upper = index + 1;
    }

    state.search_index = index;
    return 0;
}

/** @brief Free the keys of the track. */
FieldVectorTrackBase::~FieldVectorTrackBase()
{
    free_keys();
}

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
#pragma inline_bottom_up on
/** @brief Reset the keys, counts, modes and cached indices. */
void LibVectorTrackBase::reset_state()
{
    key_array = 0;
    state.before_mode = LIB_TRACK_END_CYCLE;
    state.after_mode = LIB_TRACK_END_CYCLE;
    state.key_capacity = 0;
    state.key_count = 0;
    state.search_index = -1;
    state.cycle_count = 0;
    state.segment_lower = -1;
    state.segment_upper = -1;
    state.extends_segment = 0;
    state.external_keys = 0;
}
#pragma pop

/**
 * @brief Bind an external keyframe array and cache its first-to-last key span.
 * @param count Keyframe count.
 * @param keys External keyframe storage.
 */
void LibVectorTrackBase::bind_keys(s32 count, void* keys)
{
    s32 last_index = count - 1;
    LibVectorTrackKey* last;
    state.external_keys = 1;
    key_array = static_cast<LibVectorTrackKey*>(keys);
    state.key_capacity = count;
    state.key_count = count;
    last = key_array + last_index;
    state.span = last->value.w - key_array[0].value.w;
}

/**
 * @brief Set how the vector track behaves before its first key.
 * @param mode Behavior mode.
 */
void FieldVectorTrackBase::set_before_mode(u8 mode)
{
    PackedModesOwner* receiver = static_cast<PackedModesOwner*>((void*)this);
    receiver->at32.lowMode = mode;
    receiver->at32.hasModeFour = receiver->at32.lowMode == 4 || receiver->at32.highMode == 4;
}

/**
 * @brief Set how the vector track behaves after its last key.
 * @param mode Behavior mode.
 */
void FieldVectorTrackBase::set_after_mode(u8 mode)
{
    PackedModesOwner* receiver = static_cast<PackedModesOwner*>((void*)this);
    receiver->at32.highMode = mode;
    receiver->at32.hasModeFour = receiver->at32.lowMode == 4 || receiver->at32.highMode == 4;
}

/**
 * @brief Return how many times the last lookup went around the vector track.
 * @param track Track.
 * @return Number of cycles.
 */
u32 get_vector_track_cycle_count(const void* track)
{
    const WordGetterOwnertext_0020D730* receiver = (const WordGetterOwnertext_0020D730*)track;
    return receiver->unk20;
}

/**
 * @brief Return how many keys the vector track has.
 * @return Number of keys.
 */
s16 FieldVectorTrackBase::get_key_count() const
{
    const HalfwordGetterOwnertext_0020D730* receiver = (const HalfwordGetterOwnertext_0020D730*)this;
    return receiver->unk28;
}

/**
 * @brief Return how many keys the vector track has room for.
 * @return Number of keys.
 */
s16 FieldVectorTrackBase::get_key_capacity()
{
    const HalfwordGetterOwnertext_0020D730* receiver = (const HalfwordGetterOwnertext_0020D730*)this;
    return receiver->unk2a;
}

/** Find a key in the receiver's fixed-size entry array. */
/**
 * @brief Return whether the vector track has a key at exactly this position.
 * @param key Key to look for.
 * @return One if it has.
 */
s32 FieldVectorTrackBase::has_key_at(float key) const
{
    FloatKeyScanOwner_text_0020D730_10* receiver = static_cast<FloatKeyScanOwner_text_0020D730_10*>((void*)this);
    s16 count = receiver->count28;
    s32 index;

    for (index = 0; index < count; index++)
    {
        if (key == receiver->entries[index].key0c)
        {
            return 1;
        }
    }

    return 0;
}

/**
 * @brief Write the value of a vector track without keys, which is zero.
 * @param output Receives the value.
 */
void func_002174A0(void* output)
{
    FourWordClearOwnertext_0020D730* receiver = (FourWordClearOwnertext_0020D730*)output;
    receiver->words[0] = 0;
    receiver->words[1] = 0;
    receiver->words[2] = 0;
    receiver->words[3] = 0;
}

/**
 * @brief Return the distance between the first and the last key of the vector track.
 * @return Distance, or zero with less than two keys.
 */
float FieldVectorTrackBase::get_span() const
{
    const FloatKeyScanOwner_text_0020D730_10* receiver = static_cast<const FloatKeyScanOwner_text_0020D730_10*>((void*)this);
    s32 count = receiver->count28;

    if (count < 2)
    {
        return 0.0f;
    }

    const FloatKeyScanEntry_text_0020D730_10* entries = receiver->entries;
    const FloatKeyScanEntry_text_0020D730_10* lastEntry = entries + --count;
    float first = entries[0].key0c;
    float last = lastEntry->key0c;
    return last - first;
}

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
/**
 * @brief Return the value of the first keyframe at exactly a key.
 * @param key Key to find.
 * @return Keyframe value, or a zero vector when no key matches.
 */
FieldVec4A LibVectorTrackBase::find_key_value(float key)
{
    s32 index;

    for (index = 0; index < state.key_count; index++)
    {
        if (key == key_array[index].value.w)
        {
            LibVectorTrackKey* entry = key_array + index;
            return *reinterpret_cast<const FieldVec4A*>(entry);
        }
    }

    return FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
}
#pragma pop

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
/**
 * @brief Evaluate the track at a key.
 * @param key Evaluation key.
 * @param output Receives the evaluated value.
 */
void LibVectorTrackBase::evaluate(float key, void* output)
{
    *static_cast<FieldVec4B*>(output) = sample(key);
}
#pragma pop

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
/**
 * @brief Wrap a key by the first-to-last key span.
 * @param key Key to wrap.
 * @return Key with the whole spans it is past the first key removed.
 */
float LibVectorTrackBase::wrap_key(float key) const
{
    LibVectorTrackKey* last = key_array + (state.key_count - 1);
    float first = key_array[0].value.w;
    float span = last->value.w - first;
    float position = (key - first) / span;
    s32 cycles;

    if (position < 0.0f)
    {
        position -= 1.0f;
    }

    cycles = (s32)position;

    if (cycles != 0)
    {
        return key - cycles * span;
    }

    return key;
}
#pragma pop

/**
 * @brief Return the array of keys of the vector track.
 * @param track Track.
 * @return Address of the keys.
 */
u32 get_vector_track_keys(const void* track)
{
    const WordGetterOwnertext_0020D730* receiver = (const WordGetterOwnertext_0020D730*)track;
    return receiver->unk04;
}

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
/** @brief Delete the key storage unless it is external, and clear the key pointer. */
void LibVectorTrackBase::free_keys()
{
    if (!state.external_keys)
    {
        delete[] key_array;
    }

    key_array = 0;
}
#pragma pop

struct Battle2176B0Object
{
    s32 unk00;
};

/**
 * @brief Free the keys of a float track and destroy it.
 * @param self Track.
 * @param delete_flag Positive to free the memory too.
 * @return The track.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_002176B0(Battle2176B0Object* self, s16 delete_flag)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15CFE0;
        func_00217990(self);

        if (self != 0)
        {
            self->unk00 = (s32)D_15C920;
        }

        if (delete_flag > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
/** @brief Reset the keys, counts, modes and cached indices. */
void LibQuaternionTrackBase::reset_state()
{
    key_array = 0;
    state.before_mode = LIB_TRACK_END_CYCLE;
    state.after_mode = LIB_TRACK_END_CYCLE;
    state.key_capacity = 0;
    state.key_count = 0;
    state.search_index = -1;
    state.cycle_count = 0;
    state.segment_lower = -1;
    state.segment_upper = -1;
    state.extends_segment = 0;
    state.external_keys = 0;
}
#pragma pop

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
/**
 * @brief Allocate storage for a number of keyframes, dropping any keys the track owned.
 * @param count Keyframes to hold.
 */
void LibQuaternionTrackBase::allocate_keys(s32 count)
{
    state.external_keys = 0;
    delete[] key_array;
    key_array = new (0) LibQuaternionTrackKey[count];
    state.key_capacity = count;

    if (!key_array)
    {
        state.key_capacity = 0;
    }
}
#pragma pop

/**
 * @brief Set how the float track behaves before its first key.
 * @param track Track.
 * @param mode Behavior mode.
 */
void set_float_track_before_mode(void* track, u8 mode)
{
    PackedModesOwner* receiver = static_cast<PackedModesOwner*>(track);
    receiver->at22.lowMode = mode;
    receiver->at22.hasModeFour = receiver->at22.lowMode == 4 || receiver->at22.highMode == 4;
}

/**
 * @brief Set how the float track behaves after its last key.
 * @param track Track.
 * @param mode Behavior mode.
 */
void set_float_track_after_mode(void* track, u8 mode)
{
    PackedModesOwner* receiver = static_cast<PackedModesOwner*>(track);
    receiver->at22.highMode = mode;
    receiver->at22.hasModeFour = receiver->at22.lowMode == 4 || receiver->at22.highMode == 4;
}

/**
 * @brief Return how many times the last lookup went around the float track.
 * @param track Track.
 * @return Number of cycles.
 */
u32 get_float_track_cycle_count(const void* track)
{
    const WordGetterOwnertext_0020D730* receiver = (const WordGetterOwnertext_0020D730*)track;
    return receiver->unk10;
}

/**
 * @brief Return how many keys the float track has.
 * @param track Track.
 * @return Number of keys.
 */
s16 get_float_track_key_count(const void* track)
{
    const HalfwordGetterOwnertext_0020D730* receiver = (const HalfwordGetterOwnertext_0020D730*)track;
    return receiver->unk18;
}

/**
 * @brief Return how many keys the float track has room for.
 * @param track Track.
 * @return Number of keys.
 */
s16 get_float_track_key_capacity(const void* track)
{
    const HalfwordGetterOwnertext_0020D730* receiver = (const HalfwordGetterOwnertext_0020D730*)track;
    return receiver->unk1a;
}

/**
 * @brief Return the value of a float track without keys.
 * @param track Unused.
 * @return Always zero.
 */
float func_00217940(void* track)
{
    return 0.0f;
}

#pragma push
#pragma optimization_level 4
/**
 * @brief Evaluate the track at a key.
 * @param key Evaluation key.
 * @param output Receives the value.
 */
void LibFloatTrackBase::evaluate(float key, void* output)
{
    *static_cast<float*>(output) = sample(key);
}
#pragma pop

/**
 * @brief Return the array of keys of the float track.
 * @param track Track.
 * @return Address of the keys.
 */
u32 get_float_track_keys(const void* track)
{
    const WordGetterOwnertext_0020D730* receiver = (const WordGetterOwnertext_0020D730*)track;
    return receiver->unk04;
}

#pragma push
#pragma optimization_level 4
/** @brief Delete the key storage unless it is external, and clear the key pointer. */
void LibFloatTrackBase::free_keys()
{
    if (!state.external_keys)
    {
        delete[] key_array;
    }

    key_array = 0;
}
#pragma pop

struct Battle2179E0Object
{
    s32 unk00;
};

/**
 * @brief Free the keys of a float rotation track and destroy it.
 * @param self Track.
 * @param delete_flag Positive to free the memory too.
 * @return The track.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_002179E0(Battle2179E0Object* self, s16 delete_flag)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15CF50;
        func_00217A50(self);

        if (self != 0)
        {
            self->unk00 = (s32)D_15C920;
        }

        if (delete_flag > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

/** 32-byte keyframe of FieldFloatQuaternionTrackBase: a key, two extra values and a rotation quaternion at offset 0x10. */
struct FieldFloatQuaternionKey
{
    /** @brief Leave the keyframe uninitialized. */
    FieldFloatQuaternionKey();

    float key;
    float first;
    float second;
    FieldVec4B value;
};

/**
 * @brief Release owned keyframe storage and clear the keyframe pointer.
 */
void FieldFloatQuaternionTrackBase::free_keys()
{
    if (!state.external_keys)
    {
        delete[] static_cast<FieldFloatQuaternionKey*>(keys);
    }

    keys = 0;
}

/**
 * @brief Normalize a key across the cached span and store its signed period count.
 * @param key Key whose period count is representable as a signed 32-bit integer.
 * @return Normalized key, with odd-period reflection selected by the control fields.
 */
float LibVectorCurveTrackBase::update_cycle_count(float key)
{
    float first = static_cast<LibVectorCurveTrackKey*>(key_array)[0].value.w;
    float quotient = (key - first) / state.span;

    if (key < first)
    {
        quotient -= 1.0f;
    }

    state.cycle_count = quotient;

    if (state.cycle_count)
    {
        float result = key - (float)state.cycle_count * state.span;

        if ((state.before_mode == LIB_TRACK_END_PING_PONG && state.cycle_count < 0) || (state.after_mode == LIB_TRACK_END_PING_PONG && state.cycle_count > 0))
        {
            s32 last_index = state.key_count - 1;
            LibVectorCurveTrackKey* last_entry = static_cast<LibVectorCurveTrackKey*>(key_array) + last_index;
            float last = last_entry->value.w;

            if (state.cycle_count & 1)
            {
                result = first + (last - result);
            }
        }

        return result;
    }

    return key;
}

/**
 * @brief Find the entries around a key, starting from the cached cursor.
 * @param key Key to place.
 * @param lower Receives the lower entry index.
 * @param upper Receives the upper entry index.
 * @return One when the active end mode extends the first or last segment, otherwise zero.
 */
u8 LibVectorCurveTrackBase::find_surrounding_keys(float key, s32* lower, s32* upper)
{
    s32 index;
    s32 count;
    s32 next;

    if (state.extends_segment)
    {
        if (state.before_mode == LIB_TRACK_END_EXTEND_SEGMENT && state.cycle_count < 0)
        {
            *lower = 0;
            *upper = 1;
            state.search_index = 0;
            return 1;
        }

        if (state.after_mode == LIB_TRACK_END_EXTEND_SEGMENT && state.cycle_count > 0)
        {
            *lower = state.key_count - 2;
            *upper = state.key_count - 1;
            state.search_index = state.key_count - 2;
            return 1;
        }
    }

    index = state.search_index;
    count = state.key_count;

    while (index > 0 && key < static_cast<LibVectorCurveTrackKey*>(key_array)[index].value.w)
    {
        index--;
    }

    index = clamp_low(index, 0);

    while ((next = index + 1) < count && !(key < static_cast<LibVectorCurveTrackKey*>(key_array)[next].value.w))
    {
        index++;
    }

    if (index >= count - 1)
    {
        *lower = count - 2;
        *upper = count - 1;
    }
    else
    {
        *lower = index;
        *upper = index + 1;
    }

    state.search_index = index;
    return 0;
}

struct Battle217D00Object
{
    s32 unk00;
};

/**
 * @brief Free the keys of a vector curve track and destroy it.
 * @param self Track.
 * @param delete_flag Positive to free the memory too.
 * @return The track.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00217D00(Battle217D00Object* self, s16 delete_flag)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15CEC0;
        func_002181B0(self);

        if (self != 0)
        {
            self->unk00 = (s32)D_15C920;
        }

        if (delete_flag > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle217D70ObjectBits52
{
    u8 bit0 : 4;
    u8 bit4 : 4;
};

struct Battle217D70ObjectBits53
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 6;
};

struct Battle217D70Object
{
    u8 unk00[0x4];
    s32 unk04;
    u8 unk08[0x38];
    s32 unk40;
    u8 unk44[0x4];
    s16 unk48;
    s16 unk4a;
    s16 unk4c;
    s16 unk4e;
    s16 unk50;
    union
    {
    u8 unk52;
    Battle217D70ObjectBits52 unk52_bits;
    };
    union
    {
    u8 unk53;
    Battle217D70ObjectBits53 unk53_bits;
    };
};

/** @brief Forget the keys of the vector curve track and set its modes and search positions to their defaults. */
void FieldHermiteVectorTrackBase::reset()
{
    Battle217D70Object* self = (Battle217D70Object*)this;
    self->unk04 = 0;
    self->unk52_bits.bit0 = 1;
    self->unk52_bits.bit4 = 1;
    self->unk4a = 0;
    self->unk48 = 0;
    self->unk4c = -1;
    self->unk40 = 0;
    self->unk4e = -1;
    self->unk50 = -1;
    self->unk53_bits.bit0 = 0;
    self->unk53_bits.bit1 = 0;
}

/**
 * @brief Bind external 48-byte records and cache their first-to-last key span.
 * @param count Positive entry count representable in the receiver count fields.
 * @param keys External storage containing the specified number of entries.
 */
void LibVectorCurveTrackBase::bind_keys(s32 count, void* keys)
{
    s32 last_index = count - 1;
    LibVectorCurveTrackKey* last;
    state.external_keys = 1;
    key_array = static_cast<LibVectorCurveTrackKey*>(keys);
    state.key_capacity = count;
    state.key_count = count;
    last = static_cast<LibVectorCurveTrackKey*>(key_array) + last_index;
    state.span = last->value.w - static_cast<LibVectorCurveTrackKey*>(key_array)[0].value.w;
}

/**
 * @brief Set how the vector curve track behaves before its first key.
 * @param mode Behavior mode.
 */
void FieldHermiteVectorTrackBase::set_before_mode(u8 mode)
{
    PackedModesOwner* receiver = static_cast<PackedModesOwner*>((void*)this);
    receiver->at52.lowMode = mode;
    receiver->at52.hasModeFour = receiver->at52.lowMode == 4 || receiver->at52.highMode == 4;
}

/**
 * @brief Set how the vector curve track behaves after its last key.
 * @param mode Behavior mode.
 */
void FieldHermiteVectorTrackBase::set_after_mode(u8 mode)
{
    PackedModesOwner* receiver = static_cast<PackedModesOwner*>((void*)this);
    receiver->at52.highMode = mode;
    receiver->at52.hasModeFour = receiver->at52.lowMode == 4 || receiver->at52.highMode == 4;
}

/**
 * @brief Return how many times the last lookup went around the vector curve track.
 * @param track Track.
 * @return Number of cycles.
 */
u32 get_vector_curve_track_cycle_count(const void* track)
{
    const WordGetterOwnertext_0020D730* receiver = (const WordGetterOwnertext_0020D730*)track;
    return receiver->unk40;
}

/**
 * @brief Return how many keys the vector curve track has.
 * @return Number of keys.
 */
s16 FieldHermiteVectorTrackBase::get_key_count() const
{
    const HalfwordGetterOwnertext_0020D730* receiver = (const HalfwordGetterOwnertext_0020D730*)this;
    return receiver->unk48;
}

/**
 * @brief Return how many keys the vector curve track has room for.
 * @return Number of keys.
 */
s16 FieldHermiteVectorTrackBase::get_key_capacity()
{
    const HalfwordGetterOwnertext_0020D730* receiver = (const HalfwordGetterOwnertext_0020D730*)this;
    return receiver->unk4a;
}

/**
 * @brief Append nothing. A vector curve track that can take keys overrides this.
 * @return Always zero.
 */
s32 FieldHermiteVectorTrackBase::append_key_impl(const FieldVec4A*, const FieldVec4A*, const FieldVec4A*, float)
{
    return 0;
}

/**
 * @brief Replace nothing. A vector curve track that can take keys overrides this.
 * @return Always zero.
 */
s32 FieldHermiteVectorTrackBase::set_key_impl(s32, float, const FieldVec4A*, const FieldVec4A*, const FieldVec4A*)
{
    return 0;
}

/**
 * @brief Insert nothing. A vector curve track that can take keys overrides this.
 * @return Always zero.
 */
s32 FieldHermiteVectorTrackBase::insert_key_impl(s32, float, const FieldVec4A*, const FieldVec4A*, const FieldVec4A*)
{
    return 0;
}

/** @brief Store nothing. A vector curve track that can take keys overrides this. */
void FieldHermiteVectorTrackBase::add_key_impl(const FieldVec4A*, const FieldVec4A*, const FieldVec4A*, float)
{
}

/** Find a key in the receiver's fixed-size entry array. */
/**
 * @brief Return whether the vector curve track has a key at exactly this position.
 * @param key Key to look for.
 * @return One if it has.
 */
s32 FieldHermiteVectorTrackBase::has_key_at(float key) const
{
    FloatKeyScanOwner_text_0020D730_30* receiver = static_cast<FloatKeyScanOwner_text_0020D730_30*>((void*)this);
    s16 count = receiver->count48;
    s32 index;

    for (index = 0; index < count; index++)
    {
        if (key == receiver->entries[index].key0c)
        {
            return 1;
        }
    }

    return 0;
}

/**
 * @brief Write the value of a vector curve track without keys, which is zero.
 * @param output Receives the value.
 */
void func_00217FD0(void* output)
{
    FourWordClearOwnertext_0020D730* receiver = (FourWordClearOwnertext_0020D730*)output;
    receiver->words[0] = 0;
    receiver->words[1] = 0;
    receiver->words[2] = 0;
    receiver->words[3] = 0;
}

/**
 * @brief Return the last-to-first key difference, or zero below two records.
 * @return Difference between the last and first scalar keys, or zero.
 */
float LibVectorCurveTrackBase::get_key_span() const
{
    s32 last_index;
    LibVectorCurveTrackKey* last_entry;

    if (state.key_count < 2)
    {
        return 0.0f;
    }

    last_index = state.key_count - 1;
    last_entry = static_cast<LibVectorCurveTrackKey*>(key_array) + last_index;
    return last_entry->value.w - static_cast<LibVectorCurveTrackKey*>(key_array)[0].value.w;
}

/**
 * @brief Read the vector value associated with the first exactly equal key.
 * @param key Key to find.
 * @return Associated value, or a zero vector when no key matches.
 */
FieldVec4A LibVectorCurveTrackBase::find_key_value(float key)
{
    s32 index;

    for (index = 0; index < state.key_count; index++)
    {
        if (key == static_cast<LibVectorCurveTrackKey*>(key_array)[index].value.w)
        {
            LibVectorCurveTrackKey* entry = static_cast<LibVectorCurveTrackKey*>(key_array) + index;
            return *reinterpret_cast<const FieldVec4A*>(entry);
        }
    }

    return FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
}

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
/**
 * @brief Evaluate the track at a key.
 * @param key Evaluation key.
 * @param output Receives the evaluated value.
 */
void LibVectorCurveTrackBase::evaluate(float key, void* output)
{
    *static_cast<FieldVec4B*>(output) = sample(key);
}
#pragma pop

/**
 * @brief Adjust a scalar key by whole spans determined from the endpoint records.
 * @param key Scalar key whose normalized span quotient must fit in a signed word.
 * @return Key minus the computed number of endpoint spans, or the key for zero spans.
 */
float LibVectorCurveTrackBase::wrap_key(float key) const
{
    s32 last_index = state.key_count - 1;
    LibVectorCurveTrackKey* entries = static_cast<LibVectorCurveTrackKey*>(key_array);
    LibVectorCurveTrackKey* last = entries + last_index;
    float first = entries[0].value.w;
    float span = last->value.w - first;
    float quotient = (key - first) / span;
    s32 periods;

    if (quotient < 0.0f)
    {
        quotient -= 1.0f;
    }

    periods = quotient;

    if (periods != 0)
    {
        return key - (float)periods * span;
    }

    return key;
}

/**
 * @brief Return the array of keys of the vector curve track.
 * @param track Track.
 * @return Address of the keys.
 */
u32 get_vector_curve_track_keys(const void* track)
{
    const WordGetterOwnertext_0020D730* receiver = (const WordGetterOwnertext_0020D730*)track;
    return receiver->unk04;
}

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
/** @brief Delete the key storage unless it is external, and clear the key pointer. */
void LibVectorCurveTrackBase::free_keys()
{
    if (!state.external_keys)
    {
        delete[] static_cast<LibVectorCurveTrackKey*>(key_array);
    }

    key_array = 0;
}
#pragma pop

struct Battle218200Object
{
    s32 unk00;
};

/**
 * @brief Free the keys of a float curve track and destroy it.
 * @param self Track.
 * @param delete_flag Positive to free the memory too.
 * @return The track.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00218200(Battle218200Object* self, s16 delete_flag)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15CE30;
        func_00218520(self);

        if (self != 0)
        {
            self->unk00 = (s32)D_15C920;
        }

        if (delete_flag > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

#pragma push
#pragma optimization_level 4
/**
 * @brief Reset array storage, counts, packed controls, and cached indices.
 */
void LibFloatCurveTrackBase::reset_state()
{
    key_array = 0;
    state.before_mode = LIB_TRACK_END_CYCLE;
    state.after_mode = LIB_TRACK_END_CYCLE;
    state.key_capacity = 0;
    state.key_count = 0;
    state.search_index = -1;
    state.cycle_count = 0;
    state.segment_lower = -1;
    state.segment_upper = -1;
    state.extends_segment = 0;
    state.external_keys = 0;
}
#pragma pop

#pragma push
#pragma optimization_level 4
/**
 * @brief Allocate storage for the requested keyframe count.
 * @param count Requested keyframe count.
 */
void LibFloatCurveTrackBase::allocate_keys(s32 count)
{
    state.external_keys = 0;
    delete[] key_array;
    key_array = new (0) LibFloatCurveTrackKey[count];
    state.key_capacity = count;

    if (!key_array)
    {
        state.key_capacity = 0;
    }
}
#pragma pop

/**
 * @brief Set how the float curve track behaves before its first key.
 * @param track Track.
 * @param mode Behavior mode.
 */
void set_float_curve_track_before_mode(void* track, u8 mode)
{
    PackedModesOwner* receiver = static_cast<PackedModesOwner*>(track);
    receiver->at2a.lowMode = mode;
    receiver->at2a.hasModeFour = receiver->at2a.lowMode == 4 || receiver->at2a.highMode == 4;
}

/**
 * @brief Set how the float curve track behaves after its last key.
 * @param track Track.
 * @param mode Behavior mode.
 */
void set_float_curve_track_after_mode(void* track, u8 mode)
{
    PackedModesOwner* receiver = static_cast<PackedModesOwner*>(track);
    receiver->at2a.highMode = mode;
    receiver->at2a.hasModeFour = receiver->at2a.lowMode == 4 || receiver->at2a.highMode == 4;
}

/**
 * @brief Return how many times the last lookup went around the float curve track.
 * @param track Track.
 * @return Number of cycles.
 */
u32 get_float_curve_track_cycle_count(const void* track)
{
    const WordGetterOwnertext_0020D730* receiver = (const WordGetterOwnertext_0020D730*)track;
    return receiver->unk18;
}

/**
 * @brief Return how many keys the float curve track has.
 * @param track Track.
 * @return Number of keys.
 */
s16 get_float_curve_track_key_count(const void* track)
{
    const HalfwordGetterOwnertext_0020D730* receiver = (const HalfwordGetterOwnertext_0020D730*)track;
    return receiver->unk20;
}

/**
 * @brief Return how many keys the float curve track has room for.
 * @param track Track.
 * @return Number of keys.
 */
s16 get_float_curve_track_key_capacity(const void* track)
{
    const HalfwordGetterOwnertext_0020D730* receiver = (const HalfwordGetterOwnertext_0020D730*)track;
    return receiver->unk22;
}

/**
 * @brief Append nothing. A float curve track that can take keys overrides this.
 * @param track Unused.
 * @return Always zero.
 */
s32 func_00218490(void* track)
{
    return 0;
}

/**
 * @brief Replace nothing. A float curve track that can take keys overrides this.
 * @param track Unused.
 * @return Always zero.
 */
s32 func_002184A0(void* track)
{
    return 0;
}

/**
 * @brief Insert nothing. A float curve track that can take keys overrides this.
 * @param track Unused.
 * @return Always zero.
 */
s32 func_002184B0(void* track)
{
    return 0;
}

/**
 * @brief Store nothing. A float curve track that can take keys overrides this.
 * @param track Unused.
 */
void func_002184C0(void* track)
{
}

/**
 * @brief Return the value of a float curve track without keys.
 * @param track Unused.
 * @return Always zero.
 */
float func_002184D0(void* track)
{
    return 0.0f;
}

struct Battle2184E0Object2
{
    float unk00;
};

class Battle2184E0Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();

    virtual void func_slot24();

    virtual void func_slot28();

    virtual void func_slot2C();

    virtual void func_slot30();

    virtual void func_slot34();

    virtual void func_slot38();

    virtual void func_slot3C();

    virtual void func_slot40();

    virtual void func_slot44();

    virtual void func_slot48();

    virtual void func_slot4C();

    virtual void func_slot50();

    virtual void func_slot54();

    virtual void func_slot58();

    virtual void func_slot5C();

    virtual void func_slot60();

    virtual void func_slot64();

    virtual void func_slot68();

    virtual void func_slot6C();

    virtual void func_slot70();

    virtual void func_slot74();

    virtual void func_slot78();

    virtual void func_slot7C();

    virtual float func_slot80();
};

/**
 * @brief Get the value of the float curve track at a position.
 * @param self Track.
 * @param output Receives the value.
 */
void evaluate_float_curve_track(Battle2184E0Object* self, Battle2184E0Object2* output)
{
    output->unk00 = self->func_slot80();
}

/**
 * @brief Return the array of keys of the float curve track.
 * @param track Track.
 * @return Address of the keys.
 */
u32 get_float_curve_track_keys(const void* track)
{
    const WordGetterOwnertext_0020D730* receiver = (const WordGetterOwnertext_0020D730*)track;
    return receiver->unk04;
}

#pragma push
#pragma optimization_level 4
/** @brief Delete the key storage unless it is external, and clear the key pointer. */
void LibFloatCurveTrackBase::free_keys()
{
    if (!state.external_keys)
    {
        delete[] key_array;
    }

    key_array = 0;
}
#pragma pop

/**
 * @brief Mark a track's pool slot as free.
 * @param pool Pool that owns the track.
 * @param track Track to release.
 */
void free_vector_track_slot(BootTrackPool<BootPooledVectorTrack>* pool, BootPooledVectorTrack* track)
{
    pool->free(track);
}

/**
 * @brief Mark a track's pool slot as free.
 * @param pool Pool that owns the track.
 * @param track Track to release.
 */
void free_vector_curve_track_slot(BootTrackPool<BootPooledVectorCurveTrack>* pool, BootPooledVectorCurveTrack* track)
{
    pool->free(track);
}

/**
 * @brief Adjust a scalar key by whole spans determined from the endpoint records.
 * @param key Scalar key whose normalized span quotient must fit in a signed word.
 * @return Key minus the computed number of endpoint spans, or the key for zero spans.
 */
float LibFloatCurveTrackBase::wrap_key(float key) const
{
    s32 last_index = state.key_count - 1;
    LibFloatCurveTrackKey* entries = key_array;
    LibFloatCurveTrackKey* last = entries + last_index;
    float first = entries[0].key;
    float span = last->key - first;
    float quotient = (key - first) / span;
    s32 periods;

    if (quotient < 0.0f)
    {
        quotient -= 1.0f;
    }

    periods = quotient;

    if (periods != 0)
    {
        return key - (float)periods * span;
    }

    return key;
}

/**
 * @brief Find the value stored with the first exactly equal scalar key.
 * @param key Scalar key to find.
 * @return The first matching value, or zero when the key is absent.
 */
float LibFloatCurveTrackBase::find_key_value(float key)
{
    s32 index;

    for (index = 0; index < state.key_count; index++)
    {
        if (key == key_array[index].key)
        {
            LibFloatCurveTrackKey* entry = key_array + index;
            return entry->value;
        }
    }

    return 0.0f;
}

/**
 * @brief Return the distance between the first and the last key of the float curve track.
 * @param track Track.
 * @return Distance, or zero with less than two keys.
 */
float get_float_curve_track_key_span(void* track)
{
    const FloatKeyScanOwner_text_0020D730_10* receiver = static_cast<const FloatKeyScanOwner_text_0020D730_10*>(track);
    s32 count = receiver->count20;

    if (count < 2)
    {
        return 0.0f;
    }

    const FloatKeyScanEntry_text_0020D730_10* entries = receiver->entries;
    const FloatKeyScanEntry_text_0020D730_10* lastEntry = entries + --count;
    float first = entries[0].key00;
    float last = lastEntry->key00;
    return last - first;
}

/** Find a key in the receiver's fixed-size entry array. */
/**
 * @brief Return whether the float curve track has a key at exactly this position.
 * @param track Track.
 * @param key Key to look for.
 * @return One if it has.
 */
s32 has_float_curve_track_key(void* track, float key)
{
    FloatKeyScanOwner_text_0020D730_10* receiver = static_cast<FloatKeyScanOwner_text_0020D730_10*>(track);
    s16 count = receiver->count20;
    s32 index;

    for (index = 0; index < count; index++)
    {
        if (key == receiver->entries[index].key00)
        {
            return 1;
        }
    }

    return 0;
}

#pragma push
#pragma optimization_level 4
/**
 * @brief Bind an external keyframe array and cache its first-to-last key span.
 * @param count Keyframe count.
 * @param keys External keyframe storage.
 */
void LibFloatCurveTrackBase::bind_keys(s32 count, void* keys)
{
    s32 last_index = count - 1;
    LibFloatCurveTrackKey* last;
    state.external_keys = 1;
    key_array = static_cast<LibFloatCurveTrackKey*>(keys);
    state.key_capacity = count;
    state.key_count = count;
    last = key_array + last_index;
    state.span = last->key - key_array[0].key;
}
#pragma pop

/** @brief Clear the pooled flag and reset the keyframe state. */
FieldHermiteTrackBase::FieldHermiteTrackBase()
{
    pooled = false;
    reset();
}

/**
 * @brief Allocate storage for the requested keyframe count.
 * @param count Requested keyframe count.
 */
void FieldHermiteVectorTrackBase::allocate_keys(s32 count)
{
    state.external_keys = 0;
    delete[] static_cast<FieldHermiteVectorKey*>(keys);
    keys = new (0) FieldHermiteVectorKey[count];
    state.key_capacity = count;

    if (!keys)
    {
        state.key_capacity = 0;
    }
}

/** @brief Start empty and outside any pool. */
FieldHermiteVectorTrackBase::FieldHermiteVectorTrackBase()
{
    state.pooled = false;
    reset();
}

/** @brief Start empty and outside any pool. */
FieldFloatQuaternionTrackBase::FieldFloatQuaternionTrackBase()
{
    state.pooled = false;
    reset();
}

/**
 * @brief Wrap a key by whole spans between the first and last keys.
 * @param key Key position.
 * @return Wrapped key.
 */
float LibFloatTrackBase::wrap_key(float key) const
{
    s32 last_index = state.key_count - 1;
    float first = key_array[0].key;
    float span = key_array[last_index].key - first;
    float position = (key - first) / span;
    s32 cycles;

    if (position < 0.0f)
    {
        position -= 1.0f;
    }

    cycles = (s32)position;

    if (cycles != 0)
    {
        return key - cycles * span;
    }

    return key;
}

#pragma push
#pragma optimization_level 4
/**
 * @brief Read the value associated with the first exactly equal key.
 * @param key Key to find.
 * @return Associated value, or zero when no key matches.
 */
float LibFloatTrackBase::find_key_value(float key)
{
    s32 index;

    for (index = 0; index < state.key_count; index++)
    {
        if (key == key_array[index].key)
        {
            LibFloatTrackKey* entry = key_array + index;
            return entry->value;
        }
    }

    return 0.0f;
}
#pragma pop

/**
 * @brief Return the distance between the first and the last key of the float track.
 * @param track Track.
 * @return Distance, or zero with less than two keys.
 */
float get_float_track_key_span(void* track)
{
    const FloatKeyScanOwner_text_0020D730_08* receiver = static_cast<const FloatKeyScanOwner_text_0020D730_08*>(track);
    s32 count = receiver->count18;

    if (count < 2)
    {
        return 0.0f;
    }

    const FloatKeyScanEntry_text_0020D730_08* entries = receiver->entries;
    const FloatKeyScanEntry_text_0020D730_08* lastEntry = entries + --count;
    float first = entries[0].key00;
    float last = lastEntry->key00;
    return last - first;
}

/** Find a key in the receiver's fixed-size entry array. */
/**
 * @brief Return whether the float track has a key at exactly this position.
 * @param track Track.
 * @param key Key to look for.
 * @return One if it has.
 */
s32 has_float_track_key(void* track, float key)
{
    FloatKeyScanOwner_text_0020D730_08* receiver = static_cast<FloatKeyScanOwner_text_0020D730_08*>(track);
    s16 count = receiver->count18;
    s32 index;

    for (index = 0; index < count; index++)
    {
        if (key == receiver->entries[index].key00)
        {
            return 1;
        }
    }

    return 0;
}

#pragma push
#pragma optimization_level 4
/**
 * @brief Store a single keyframe through on_set_single_key.
 * @param value Keyframe value.
 * @param in_tangent Unused.
 * @param out_tangent Unused.
 * @param key Sort key.
 */
void LibSlerpQuaternionTrackBase::set_single_key(const void* value, const void* in_tangent, const void* out_tangent, float key)
{
    on_set_single_key(static_cast<const FieldVec4A*>(value), key);
}
#pragma pop

/** @brief Store nothing. A float track that can take keys overrides this. */
void FieldFloatTrackBase::add_key_impl(const float*, float)
{
}

#pragma push
#pragma optimization_level 4
/**
 * @brief Insert a keyframe through on_insert_key.
 * @param index Keyframe index.
 * @param key Sort key.
 * @param value Keyframe value.
 * @param in_tangent Unused.
 * @param out_tangent Unused.
 * @return Nonzero when the keyframe was stored.
 */
s32 LibSlerpQuaternionTrackBase::insert_key(s32 index, float key, const void* value, const void* in_tangent, const void* out_tangent)
{
    return on_insert_key(index, key, static_cast<const FieldVec4A*>(value));
}
#pragma pop

/**
 * @brief Insert nothing. A float track that can take keys overrides this.
 * @return Always zero.
 */
s32 FieldFloatTrackBase::insert_key_impl(s32, float, const float*)
{
    return 0;
}

#pragma push
#pragma optimization_level 4
/**
 * @brief Replace a keyframe through on_replace_key.
 * @param index Keyframe index.
 * @param key Sort key.
 * @param value Keyframe value.
 * @param in_tangent Unused.
 * @param out_tangent Unused.
 * @return Nonzero when the keyframe was stored.
 */
bool LibSlerpQuaternionTrackBase::replace_key(s32 index, float key, const void* value, const void* in_tangent, const void* out_tangent)
{
    return on_replace_key(index, key, static_cast<const FieldVec4A*>(value));
}
#pragma pop

/**
 * @brief Replace nothing. A float track that can take keys overrides this.
 * @return Always zero.
 */
s32 FieldFloatTrackBase::set_key_impl(s32, float, const float*)
{
    return 0;
}

#pragma push
#pragma optimization_level 4
/**
 * @brief Append a keyframe through on_append_key.
 * @param value Keyframe value.
 * @param in_tangent Unused.
 * @param out_tangent Unused.
 * @param key Sort key.
 * @return Nonzero when the keyframe was stored.
 */
bool LibSlerpQuaternionTrackBase::append_key(const void* value, const void* in_tangent, const void* out_tangent, float key)
{
    return on_append_key(static_cast<const FieldVec4A*>(value), key);
}
#pragma pop

/**
 * @brief Append nothing. A float track that can take keys overrides this.
 * @return Always zero.
 */
s32 FieldFloatTrackBase::append_key_impl(const float*, float)
{
    return 0;
}

/**
 * @brief Use external key storage and cache its key span.
 * @param count Key count.
 * @param keys External keys.
 */
void LibFloatTrackBase::bind_keys(s32 count, void* keys)
{
    s32 last_index = count - 1;
    state.external_keys = 1;
    key_array = (LibFloatTrackKey*)keys;
    state.key_capacity = count;
    state.key_count = count;
    state.span = key_array[last_index].key - key_array[0].key;
}

/** @brief Start empty and outside any pool. */
FieldFloatTrackBase::FieldFloatTrackBase()
{
    state.pooled = false;
    reset();
}

class Battle218D50Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();

    virtual void func_slot24();

    virtual void func_slot28();

    virtual void func_slot2C();

    virtual void func_slot30();

    virtual void func_slot34();

    virtual void func_slot38();

    virtual void func_slot3C();

    virtual void func_slot40();

    virtual void func_slot44();

    virtual void func_slot48();

    virtual void func_slot4C();

    virtual void func_slot50();

    virtual void func_slot54();

    virtual void func_slot58();

    virtual void func_slot5C();

    virtual void func_slot60();

    virtual void func_slot64();

    virtual void func_slot68();

    virtual void func_slot6C();

    virtual void func_slot70();

    virtual void func_slot74();
};

/** @brief Store the only key through the handler of the vector track. */
void FieldVectorTrackBase::add_key(const FieldVec4A*, float)
{
    Battle218D50Object* self = (Battle218D50Object*)this;
    self->func_slot74();
}

/** @brief Store nothing. A vector track that can take keys overrides this. */
void FieldVectorTrackBase::add_key_impl(const FieldVec4A*, float)
{
}

class Battle218D90Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();

    virtual void func_slot24();

    virtual void func_slot28();

    virtual void func_slot2C();

    virtual void func_slot30();

    virtual void func_slot34();

    virtual void func_slot38();

    virtual void func_slot3C();

    virtual void func_slot40();

    virtual void func_slot44();

    virtual void func_slot48();

    virtual void func_slot4C();

    virtual void func_slot50();

    virtual void func_slot54();

    virtual void func_slot58();

    virtual void func_slot5C();

    virtual void func_slot60();

    virtual void func_slot64();

    virtual void func_slot68();

    virtual void func_slot6C();

    virtual void func_slot70();
};

/**
 * @brief Insert a key through the handler of the vector track.
 * @param self Track.
 */
void insert_vector_track_key(Battle218D90Object* self)
{
    self->func_slot70();
}

/**
 * @brief Insert nothing. A vector track that can take keys overrides this.
 * @return Always zero.
 */
s32 FieldVectorTrackBase::insert_key_impl(s32, float, const FieldVec4A*)
{
    return 0;
}

class Battle218DD0Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();

    virtual void func_slot24();

    virtual void func_slot28();

    virtual void func_slot2C();

    virtual void func_slot30();

    virtual void func_slot34();

    virtual void func_slot38();

    virtual void func_slot3C();

    virtual void func_slot40();

    virtual void func_slot44();

    virtual void func_slot48();

    virtual void func_slot4C();

    virtual void func_slot50();

    virtual void func_slot54();

    virtual void func_slot58();

    virtual void func_slot5C();

    virtual void func_slot60();

    virtual void func_slot64();

    virtual void func_slot68();

    virtual void func_slot6C();
};

/**
 * @brief Replace a key through the handler of the vector track.
 * @param self Track.
 */
void replace_vector_track_key(Battle218DD0Object* self)
{
    self->func_slot6C();
}

/**
 * @brief Replace nothing. A vector track that can take keys overrides this.
 * @return Always zero.
 */
s32 FieldVectorTrackBase::set_key_impl(s32, float, const FieldVec4A*)
{
    return 0;
}

class Battle218E10Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();

    virtual void func_slot24();

    virtual void func_slot28();

    virtual void func_slot2C();

    virtual void func_slot30();

    virtual void func_slot34();

    virtual void func_slot38();

    virtual void func_slot3C();

    virtual void func_slot40();

    virtual void func_slot44();

    virtual void func_slot48();

    virtual void func_slot4C();

    virtual void func_slot50();

    virtual void func_slot54();

    virtual void func_slot58();

    virtual void func_slot5C();

    virtual void func_slot60();

    virtual void func_slot64();

    virtual void func_slot68();
};

/**
 * @brief Append a key through the handler of the vector track.
 * @param self Track.
 */
void append_vector_track_key(Battle218E10Object* self)
{
    self->func_slot68();
}

/**
 * @brief Append nothing. A vector track that can take keys overrides this.
 * @return Always zero.
 */
s32 FieldVectorTrackBase::append_key_impl(const FieldVec4A*, float)
{
    return 0;
}

struct Battle218E50ObjectBits33
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 6;
};

struct Battle218E50Object
{
    u8 unk00[0x4];
    s32 unk04;
    u8 unk08[0x22];
    s16 unk2a;
    u8 unk2c[0x7];
    union
    {
    u8 unk33;
    Battle218E50ObjectBits33 unk33_bits;
    };
};

/**
 * @brief Drop the keys of the vector track and make room for new ones.
 * @param self Track.
 * @param key_count Number of keys.
 */
void allocate_vector_track_keys(Battle218E50Object* self, s32 key_count)
{
    self->unk33_bits.bit1 = 0;
    s32 value4 = self->unk04;

    if (value4 != 0)
    {
        operator delete[]((void*)(value4 - 0x10));
    }

    self->unk04 = func_00142F10((s32) operator new[](key_count * 0x10 + 0x10, 0), D_218F00, 0, 0x10, key_count);
    self->unk2a = key_count;

    if (self->unk04 == 0)
    {
        self->unk2a = 0;
    }
}

/**
 * @brief Leave a key of a vector track unset.
 * @param key Key.
 * @return The key.
 */
void* func_00218F00(void* key)
{
    return key;
}

/** @brief Start empty and outside any pool. */
FieldVectorTrackBase::FieldVectorTrackBase()
{
    state.pooled = false;
    reset();
}

/** 32-byte keyframe of FieldSlerpQuaternionTrackBase: a key and a value at offset 0x10. */
struct FieldSlerpQuaternionKey
{
    /** @brief Leave the keyframe uninitialized. */
    FieldSlerpQuaternionKey();

    float key;
    FieldVec4B value;
};

/**
 * @brief Wrap a key by whole spans between the first and last keys.
 * @param key Key position.
 * @return Wrapped key.
 */
float FieldSlerpQuaternionTrackBase::wrap_key(float key) const
{
    s32 last_index = state.key_count - 1;
    FieldSlerpQuaternionKey* entries = static_cast<FieldSlerpQuaternionKey*>(keys);
    FieldSlerpQuaternionKey* last = entries + last_index;
    float first = entries[0].key;
    float span = last->key - first;
    float position = (key - first) / span;
    s32 cycles;

    if (position < 0.0f)
    {
        position -= 1.0f;
    }

    cycles = (s32)position;

    if (cycles != 0)
    {
        return key - cycles * span;
    }

    return key;
}

/**
 * @brief Return the value of the first keyframe at exactly a key.
 * @param key Key to find.
 * @return Keyframe value, or a zero vector when no key matches.
 */
FieldVec4A FieldSlerpQuaternionTrackBase::find_value(float key)
{
    s32 index;

    for (index = 0; index < state.key_count; index++)
    {
        if (key == static_cast<const FieldSlerpQuaternionKey*>(keys)[index].key)
        {
            const FieldSlerpQuaternionKey* entry = static_cast<const FieldSlerpQuaternionKey*>(keys) + index;
            return *reinterpret_cast<const FieldVec4A*>(&entry->value);
        }
    }

    return FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
}

/**
 * @brief Return the distance between the first and the last key of the slerp rotation track.
 * @return Distance, or zero with less than two keys.
 */
float BootSlerpQuaternionTrackBase::get_key_span() const
{
    const FloatKeyScanOwner_text_0020D730_20* receiver = static_cast<const FloatKeyScanOwner_text_0020D730_20*>((void*)this);
    s32 count = receiver->count38;

    if (count < 2)
    {
        return 0.0f;
    }

    const FloatKeyScanEntry_text_0020D730_20* entries = receiver->entries;
    const FloatKeyScanEntry_text_0020D730_20* lastEntry = entries + --count;
    float first = entries[0].key00;
    float last = lastEntry->key00;
    return last - first;
}

/** Find a key in the receiver's fixed-size entry array. */
/**
 * @brief Return whether the slerp rotation track has a key at exactly this position.
 * @param key Key to look for.
 * @return One if it has.
 */
s32 BootSlerpQuaternionTrackBase::has_key(float key) const
{
    FloatKeyScanOwner_text_0020D730_20* receiver = static_cast<FloatKeyScanOwner_text_0020D730_20*>((void*)this);
    s16 count = receiver->count38;
    s32 index;

    for (index = 0; index < count; index++)
    {
        if (key == receiver->entries[index].key00)
        {
            return 1;
        }
    }

    return 0;
}

class Battle219110Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();

    virtual void func_slot24();

    virtual void func_slot28();

    virtual void func_slot2C();

    virtual void func_slot30();

    virtual void func_slot34();

    virtual void func_slot38();

    virtual void func_slot3C();

    virtual void func_slot40();

    virtual void func_slot44();

    virtual void func_slot48();

    virtual void func_slot4C();

    virtual void func_slot50();

    virtual void func_slot54();

    virtual void func_slot58();

    virtual void func_slot5C();

    virtual void func_slot60();

    virtual void func_slot64();

    virtual void func_slot68();

    virtual void func_slot6C();

    virtual void func_slot70();

    virtual void func_slot74();
};

/** @brief Store the only key through the handler of the slerp rotation track. */
void BootSlerpQuaternionTrackBase::set_single_key(const FieldVec4A*, float)
{
    Battle219110Object* self = (Battle219110Object*)this;
    self->func_slot74();
}

/**
 * @brief Store nothing. A slerp rotation track that can take keys overrides this.
 * @param track Unused.
 */
void func_00219140(void* track)
{
}

class Battle219150Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();

    virtual void func_slot24();

    virtual void func_slot28();

    virtual void func_slot2C();

    virtual void func_slot30();

    virtual void func_slot34();

    virtual void func_slot38();

    virtual void func_slot3C();

    virtual void func_slot40();

    virtual void func_slot44();

    virtual void func_slot48();

    virtual void func_slot4C();

    virtual void func_slot50();

    virtual void func_slot54();

    virtual void func_slot58();

    virtual void func_slot5C();

    virtual void func_slot60();

    virtual void func_slot64();

    virtual void func_slot68();

    virtual void func_slot6C();

    virtual void func_slot70();
};

/**
 * @brief Insert a key through the handler of the slerp rotation track.
 * @param self Track.
 */
void insert_slerp_quaternion_track_key(Battle219150Object* self)
{
    self->func_slot70();
}

/**
 * @brief Insert nothing. A slerp rotation track that can take keys overrides this.
 * @param track Unused.
 * @return Always zero.
 */
s32 func_00219180(void* track)
{
    return 0;
}

class Battle219190Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();

    virtual void func_slot24();

    virtual void func_slot28();

    virtual void func_slot2C();

    virtual void func_slot30();

    virtual void func_slot34();

    virtual void func_slot38();

    virtual void func_slot3C();

    virtual void func_slot40();

    virtual void func_slot44();

    virtual void func_slot48();

    virtual void func_slot4C();

    virtual void func_slot50();

    virtual void func_slot54();

    virtual void func_slot58();

    virtual void func_slot5C();

    virtual void func_slot60();

    virtual void func_slot64();

    virtual void func_slot68();

    virtual void func_slot6C();
};

/**
 * @brief Replace a key through the handler of the slerp rotation track.
 * @param self Track.
 */
void replace_slerp_quaternion_track_key(Battle219190Object* self)
{
    self->func_slot6C();
}

/**
 * @brief Replace nothing. A slerp rotation track that can take keys overrides this.
 * @param track Unused.
 * @return Always zero.
 */
s32 func_002191C0(void* track)
{
    return 0;
}

class Battle2191D0Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();

    virtual void func_slot24();

    virtual void func_slot28();

    virtual void func_slot2C();

    virtual void func_slot30();

    virtual void func_slot34();

    virtual void func_slot38();

    virtual void func_slot3C();

    virtual void func_slot40();

    virtual void func_slot44();

    virtual void func_slot48();

    virtual void func_slot4C();

    virtual void func_slot50();

    virtual void func_slot54();

    virtual void func_slot58();

    virtual void func_slot5C();

    virtual void func_slot60();

    virtual void func_slot64();

    virtual void func_slot68();
};

/**
 * @brief Append a key through the handler of the slerp rotation track.
 * @param self Track.
 */
void append_slerp_quaternion_track_key(Battle2191D0Object* self)
{
    self->func_slot68();
}

/**
 * @brief Append nothing. A slerp rotation track that can take keys overrides this.
 * @param track Unused.
 * @return Always zero.
 */
s32 func_00219200(void* track)
{
    return 0;
}

struct Battle219210Object2Bits43
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 6;
};

struct Battle219210Object2
{
    u8 unk00[0x4];
    Battle219210Object* unk04;
    u8 unk08[0x2C];
    float unk34;
    s16 unk38;
    s16 unk3a;
    u8 unk3c[0x7];
    union
    {
    u8 unk43;
    Battle219210Object2Bits43 unk43_bits;
    };
};

struct Battle219210Object3
{
    float unk00;
    u8 unk04[0x1C];
};

struct Battle219210Object
{
    Battle219210Object3 unk00[1];
};

/**
 * @brief Let the slerp rotation track use an array of keys that someone else owns.
 * @param key_count Number of keys.
 * @param keys Array of keys.
 */
void BootSlerpQuaternionTrackBase::bind_keys(s32 key_count, BootSlerpQuaternionTrackKey* keys)
{
    Battle219210Object2* self = (Battle219210Object2*)this;
    self->unk43_bits.bit1 = 1;
    self->unk04 = (Battle219210Object*)keys;
    self->unk3a = key_count;
    self->unk38 = (s16)key_count;
    Battle219210Object* target = self->unk04;
    self->unk34 = *(float*)((u8*)target + (key_count - 1) * 32) - target->unk00[0].unk00;
}

/**
 * @brief Allocate storage for the requested keyframe count.
 * @param count Requested keyframe count.
 */
void FieldSlerpQuaternionTrackBase::allocate_keys(s32 count)
{
    state.external_keys = 0;
    delete[] static_cast<FieldSlerpQuaternionKey*>(keys);
    keys = new (0) FieldSlerpQuaternionKey[count];
    state.key_capacity = count;

    if (!keys)
    {
        state.key_capacity = 0;
    }
}

/**
 * @brief Leave a key of a slerp rotation track unset.
 * @param key Key.
 * @return The key.
 */
void* func_00219310(void* key)
{
    return key;
}

struct Battle219320ObjectBits43
{
    u8 bit0 : 2;
    u8 bit2 : 1;
    u8 bit3 : 5;
};

class Battle219320Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();

    virtual void func_slot24();

    virtual void func_slot28();

    virtual void func_slot2C();

    virtual void func_slot30();

    virtual void func_slot34();

    virtual void func_slot38();

    virtual void func_slot3C();

    virtual void func_slot40();

    virtual void func_slot44();

    virtual void func_slot48();

    virtual void func_slot4C();

    virtual void func_slot50();

    virtual void func_slot54();

    virtual void func_slot58();

    virtual void func_slot5C();

    virtual void func_slot60();

    u8 unk04[0x3F];
    union
    {
    u8 unk43;
    Battle219320ObjectBits43 unk43_bits;
    };
};

/**
 * @brief Start a slerp rotation track outside any pool and without keys.
 * @param self Track.
 * @return The track.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00219320(Battle219320Object* self)
{
    *(s32*)((u8*)self) = (s32)D_15C920;
    *(s32*)((u8*)self) = (s32)D_15D100;
    self->unk43_bits.bit2 = 0;
    self->func_slot60();
    return self;
}

/** @brief Start empty and outside any pool. */
FieldQuaternionCurveTrackBase::FieldQuaternionCurveTrackBase()
{
    state.pooled = false;
    reset();
}

struct Battle219400ObjectBits23
{
    u8 bit0 : 2;
    u8 bit2 : 1;
    u8 bit3 : 5;
};

class Battle219400Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();

    virtual void func_slot24();

    virtual void func_slot28();

    virtual void func_slot2C();

    virtual void func_slot30();

    virtual void func_slot34();

    virtual void func_slot38();

    virtual void func_slot3C();

    virtual void func_slot40();

    virtual void func_slot44();

    virtual void func_slot48();

    virtual void func_slot4C();

    virtual void func_slot50();

    virtual void func_slot54();

    virtual void func_slot58();

    virtual void func_slot5C();

    virtual void func_slot60();

    u8 unk04[0x1F];
    union
    {
    u8 unk23;
    Battle219400ObjectBits23 unk23_bits;
    };
};

/**
 * @brief Start a packed rotation track outside any pool and without keys.
 * @param track Track.
 * @return The track.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00219400(Battle219400Object* track)
{
    *(s32*)((u8*)track) = (s32)D_15C920;
    *(s32*)((u8*)track) = (s32)D_15D220;
    track->unk23_bits.bit2 = 0;
    track->func_slot60();
    return track;
}

#pragma push
#pragma optimization_level 4
/**
 * @brief Read an indexed keyframe.
 * @param index Keyframe index.
 * @param key Receives the sort key.
 * @param value Receives the value.
 * @param first Receives the incoming tangent.
 * @param second Receives the outgoing tangent.
 * @return One when the index is within the capacity, otherwise zero.
 */
s32 LibFloatCurveTrack::read_key(s32 index, float* key, void* value, void* first, void* second) const
{
    if (!key_array)
    {
        return 0;
    }

    if (index >= state.key_capacity)
    {
        return 0;
    }

    if (key)
    {
        *key = key_array[index].key;
    }

    if (value)
    {
        *static_cast<float*>(value) = key_array[index].value;
    }

    if (first)
    {
        *static_cast<float*>(first) = key_array[index].in_tangent;
    }

    if (second)
    {
        *static_cast<float*>(second) = key_array[index].out_tangent;
    }

    return 1;
}
#pragma pop

#pragma push
#pragma optimization_level 4
/**
 * @brief Store a single entry in the cached entry.
 * @param value Key value.
 * @param in_tangent Tangent arriving at the key.
 * @param out_tangent Tangent leaving the key.
 * @param key Sort value.
 */
void LibFloatCurveTrack::set_single_curve_key(const float* value, const float* in_tangent, const float* out_tangent, float key)
{
    set_before_mode(LIB_TRACK_END_USE_PRE_START_KEY);
    single_key.value = *value;
    single_key.in_tangent = *in_tangent;
    single_key.out_tangent = *out_tangent;
    single_key.key = key;
}
#pragma pop

#pragma push
#pragma optimization_level 4
/**
 * @brief Insert three values and their key before an existing entry.
 * @param index Nonnegative insertion index, less than the current entry count.
 * @param key Key associated with the inserted entry.
 * @param value Key value.
 * @param in_tangent Tangent arriving at the key.
 * @param out_tangent Tangent leaving the key.
 * @return One if inserted, or zero if storage, index, or remaining capacity is invalid.
 */
s32 LibFloatCurveTrack::insert_curve_key(s32 index, float key, const float* value, const float* in_tangent, const float* out_tangent)
{
    s32 cursor;

    if (!key_array)
    {
        return 0;
    }

    if (index >= state.key_count)
    {
        return 0;
    }

    if (state.key_count >= state.key_capacity)
    {
        return 0;
    }

    for (cursor = state.key_count; cursor > index; cursor--)
    {
        LibFloatCurveTrackKey* destination = &key_array[cursor];
        LibFloatCurveTrackKey* source = &key_array[cursor - 1];
        destination->key = source->key;
        destination->value = source->value;
        destination->in_tangent = source->in_tangent;
        destination->out_tangent = source->out_tangent;
    }

    key_array[index].value = *value;
    key_array[index].in_tangent = *in_tangent;
    key_array[index].out_tangent = *out_tangent;
    key_array[index].key = key;

    if (index == state.key_count - 1)
    {
        state.span = key - key_array[0].key;
    }

    state.key_count++;
    return 1;
}
#pragma pop

#pragma push
#pragma optimization_level 4
/**
 * @brief Replace an indexed three-value entry and update the span for the last entry.
 * @param index Nonnegative entry index, checked against capacity.
 * @param key Key associated with the entry.
 * @param value Key value.
 * @param in_tangent Tangent arriving at the key.
 * @param out_tangent Tangent leaving the key.
 * @return One if stored, or zero if storage is absent or the index is outside capacity.
 */
bool LibFloatCurveTrack::replace_curve_key(s32 index, float key, const float* value, const float* in_tangent, const float* out_tangent)
{
    if (!key_array)
    {
        return 0;
    }

    if (index >= state.key_capacity)
    {
        return 0;
    }

    key_array[index].value = *value;
    key_array[index].in_tangent = *in_tangent;
    key_array[index].out_tangent = *out_tangent;
    key_array[index].key = key;

    if (index == state.key_count - 1)
    {
        state.span = key - key_array[0].key;
    }

    return 1;
}
#pragma pop

#pragma push
#pragma optimization_level 4
/**
 * @brief Append three values and their key, updating the span and entry count.
 * @param value Key value.
 * @param in_tangent Tangent arriving at the key.
 * @param out_tangent Tangent leaving the key.
 * @param key Key associated with the new entry.
 * @return One if appended, or zero if storage is absent or capacity is exhausted.
 */
bool LibFloatCurveTrack::append_curve_key(const float* value, const float* in_tangent, const float* out_tangent, float key)
{
    if (!key_array)
    {
        return 0;
    }

    if (state.key_count >= state.key_capacity)
    {
        return 0;
    }

    key_array[state.key_count].value = *value;
    key_array[state.key_count].in_tangent = *in_tangent;
    key_array[state.key_count].out_tangent = *out_tangent;
    key_array[state.key_count].key = key;
    state.span = key - key_array[0].key;
    state.key_count++;
    return 1;
}
#pragma pop

#pragma push
#pragma optimization_level 4
/**
 * @brief Evaluate the track with cached interpolation, wrapping and endpoint extrapolation.
 * @param key Sort value.
 * @return Evaluated value; updates the cached value and its scaled change.
 */
float LibFloatCurveTrack::sample(float key)
{
    s32 lower;
    s32 upper;
    float wrapped_key;
    u8 extrapolate;
    float result;

    if (!key_array || !state.key_count)
    {
        return 0.0f;
    }

    if (state.search_index >= state.key_capacity)
    {
        state.search_index = 0;
    }

    if (state.key_count == 1 && (!(key < key_array[0].key) || state.before_mode != LIB_TRACK_END_USE_PRE_START_KEY))
    {
        return key_array[0].value;
    }

    extrapolate = 0;

    if (key < key_array[0].key && state.before_mode == LIB_TRACK_END_USE_PRE_START_KEY)
    {
        upper = 0;
        wrapped_key = key;
        lower = -1;
    }
    else
    {
        wrapped_key = update_cycle_count(key);

        if (state.cycle_count)
        {
            if (state.before_mode == LIB_TRACK_END_HOLD && state.cycle_count < 0)
            {
                return key_array[0].value;
            }

            if (state.after_mode == LIB_TRACK_END_HOLD && state.cycle_count > 0)
            {
                return key_array[state.key_count - 1].value;
            }
        }

        extrapolate = find_surrounding_keys(wrapped_key, &lower, &upper);

        if (extrapolate)
        {
            wrapped_key = key;
        }
    }

    if (!extrapolate)
    {
        if (state.segment_lower != lower || state.segment_upper != upper)
        {
            state.segment_lower = lower;
            state.segment_upper = upper;
            LibFloatCurveTrackKey* first = lower >= 0 ? key_array + lower : &single_key;
            s32 last = state.key_count - 1;

            if (upper == last && ((!(key < key_array[0].key) && state.after_mode == LIB_TRACK_END_CYCLE_TO_FIRST) ||
                                  (key < key_array[0].key && state.before_mode == LIB_TRACK_END_CYCLE_TO_FIRST)))
            {
                LibFloatCurveTrackKey* entries = key_array;
                curve_segment.set_endpoints(&first->value, &first->out_tangent, &entries[0].value, &entries[0].in_tangent, first->key, entries[upper].key);
            }
            else if (lower < upper)
            {
                LibFloatCurveTrackKey* second = key_array + upper;
                curve_segment.set_endpoints(&first->value, &first->out_tangent, &second->value, &second->in_tangent, first->key, second->key);
            }
            else
            {
                LibFloatCurveTrackKey* second = key_array + last;
                curve_segment.set_endpoints(&first->value, &first->out_tangent, &second->value, &second->in_tangent, first->key, second->key);
            }
        }

        result = curve_segment.interpolate(wrapped_key);

        if (state.cycle_count && ((state.before_mode == LIB_TRACK_END_OFFSET_CYCLE && state.cycle_count < 0) ||
                                  (state.after_mode == LIB_TRACK_END_OFFSET_CYCLE && state.cycle_count > 0)))
        {
            float delta = key_array[state.key_count - 1].value - key_array[0].value;
            result += delta * state.cycle_count;
        }
    }
    else if (wrapped_key < key)
    {
        s32 count = state.key_count;
        LibFloatCurveTrackKey* entries = key_array;
        LibFloatCurveTrackKey* last_entry = entries + (count - 1);
        LibFloatCurveTrackKey* previous_entry = entries + (count - 2);
        float last_key = last_entry->key;
        float previous_key = previous_entry->key;
        float slope = entries[count - 1].in_tangent / (last_key - previous_key);
        result = entries[count - 1].value + slope * (key - last_key);
    }
    else
    {
        LibFloatCurveTrackKey* entries = key_array;
        float first_key = entries[0].key;
        result = entries[0].value + (entries[0].out_tangent / (entries[1].key - first_key)) * (key - first_key);
    }

    value_rate = g_inverse_frame_ticks * (result - last_value);
    last_value = result;
    return result;
}
#pragma pop

/**
 * @brief Store a single keyframe in the cached vectors.
 * @param value Keyframe value.
 * @param in_tangent Tangent arriving at the key.
 * @param out_tangent Tangent leaving the key.
 * @param key Key, stored in the value's fourth component.
 */
void LibVectorCurveTrack::set_single_curve_key(const FieldVec4A* value, const FieldVec4A* in_tangent, const FieldVec4A* out_tangent, float key)
{
    set_before_mode(LIB_TRACK_END_USE_PRE_START_KEY);
    single_key.value = *value;
    single_key.in_tangent = *in_tangent;
    single_key.out_tangent = *out_tangent;
    single_key.value.w = key;
}

/**
 * @brief Insert a keyframe at an index.
 * @param index Keyframe index.
 * @param key Sort key.
 * @param value Keyframe value.
 * @param in_tangent Tangent arriving at the key.
 * @param out_tangent Tangent leaving the key.
 * @return Nonzero when the keyframe was stored.
 */
s32 LibVectorCurveTrack::insert_curve_key(s32 index, float key, const FieldVec4A* value, const FieldVec4A* in_tangent, const FieldVec4A* out_tangent)
{
    s32 count;
    s32 i;

    if (key_array == 0)
    {
        return 0;
    }

    count = state.key_count;

    if (index >= count)
    {
        return 0;
    }

    if (count >= state.key_capacity)
    {
        return 0;
    }

    for (i = count; i > index; i--)
    {
        static_cast<LibVectorCurveTrackKey*>(key_array)[i] = static_cast<LibVectorCurveTrackKey*>(key_array)[i - 1];
    }

    static_cast<LibVectorCurveTrackKey*>(key_array)[index].value = *value;
    static_cast<LibVectorCurveTrackKey*>(key_array)[index].in_tangent = *in_tangent;
    static_cast<LibVectorCurveTrackKey*>(key_array)[index].out_tangent = *out_tangent;
    static_cast<LibVectorCurveTrackKey*>(key_array)[index].value.w = key;

    if (index == state.key_count - 1)
    {
        state.span = key - static_cast<LibVectorCurveTrackKey*>(key_array)[0].value.w;
    }

    state.key_count++;
    return 1;
}

#pragma push
#pragma optimization_level 4
/**
 * @brief Store a single keyframe in the cached key and value.
 * @param value Keyframe value.
 * @param key Sort key.
 */
void LibFloatKeyTrack::on_set_single_key(const float* value, float key)
{
    set_before_mode(LIB_TRACK_END_USE_PRE_START_KEY);
    single_key.value = *value;
    single_key.key = key;
}
#pragma pop

#pragma push
#pragma optimization_level 4
/**
 * @brief Read an indexed keyframe.
 * @param index Keyframe index.
 * @param key Receives the sort key.
 * @param value Receives the value.
 * @param first Unused; float keys have no auxiliary values.
 * @param second Unused; float keys have no auxiliary values.
 * @return One when the index is within the capacity, otherwise zero.
 */
s32 LibFloatKeyTrack::read_key(s32 index, float* key, void* value, void* first, void* second) const
{
    if (key_array == 0)
    {
        return 0;
    }

    if (index >= state.key_capacity)
    {
        return 0;
    }

    if (key != 0)
    {
        *key = key_array[index].key;
    }

    if (value != 0)
    {
        *static_cast<float*>(value) = key_array[index].value;
    }

    return 1;
}
#pragma pop

#pragma push
#pragma optimization_level 4
/**
 * @brief Insert a float entry before an existing index and shift following entries.
 * @param index Nonnegative index less than the current count.
 * @param key Key associated with the entry.
 * @param value Entry value to copy.
 * @return One if inserted, or zero if storage is absent, full, or the index is too large.
 */
s32 LibFloatKeyTrack::on_insert_key(s32 index, float key, const float* value)
{
    s32 cursor;

    if (key_array == 0)
    {
        return 0;
    }

    if (index >= state.key_count)
    {
        return 0;
    }

    if (state.key_count >= state.key_capacity)
    {
        return 0;
    }

    for (cursor = state.key_count; cursor > index; cursor--)
    {
        LibFloatTrackKey* destination = &key_array[cursor];
        LibFloatTrackKey* source = &key_array[cursor - 1];
        destination->key = source->key;
        destination->value = source->value;
    }

    key_array[index].value = *value;
    key_array[index].key = key;

    if (index == state.key_count - 1)
    {
        state.span = key - key_array[0].key;
    }

    state.segment_lower = -1;
    state.segment_upper = -1;
    state.key_count++;
    return 1;
}
#pragma pop

#pragma push
#pragma optimization_level 4
/**
 * @brief Replace an indexed float entry and update the span when it is the last entry.
 * @param index Nonnegative entry index, checked against capacity.
 * @param key Key associated with the entry.
 * @param value Entry value to copy.
 * @return One if stored, or zero if storage is absent or the index is outside capacity.
 */
bool LibFloatKeyTrack::on_replace_key(s32 index, float key, const float* value)
{
    if (key_array == 0)
    {
        return 0;
    }

    if (index >= state.key_capacity)
    {
        return 0;
    }

    key_array[index].value = *value;
    key_array[index].key = key;

    if (index == state.key_count - 1)
    {
        state.span = key - key_array[0].key;
    }

    state.segment_lower = -1;
    state.segment_upper = -1;
    return 1;
}
#pragma pop

#pragma push
#pragma optimization_level 4
/**
 * @brief Append a float entry and update the cached key span.
 * @param value Entry value to copy.
 * @param key Key associated with the entry.
 * @return One if appended, or zero if storage is absent or full.
 */
bool LibFloatKeyTrack::on_append_key(const float* value, float key)
{
    if (key_array == 0)
    {
        return 0;
    }

    if (state.key_count >= state.key_capacity)
    {
        return 0;
    }

    key_array[state.key_count].value = *value;
    key_array[state.key_count].key = key;
    state.span = key - key_array[0].key;
    state.segment_lower = -1;
    state.segment_upper = -1;
    state.key_count++;
    return 1;
}
#pragma pop

/**
 * @brief Store a single keyframe in the cached key, and use it before the first key.
 * @param value Keyframe value.
 * @param key Sort key, stored in the value's w.
 */
void LibVectorKeyTrack::on_set_single_key(const FieldVec4A* value, float key)
{
    set_before_mode(LIB_TRACK_END_USE_PRE_START_KEY);
    single_key.value = *value;
    single_key.value.w = key;
}

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
/**
 * @brief Insert a keyframe at an index, moving the later keys up.
 * @param index Keyframe index.
 * @param key Sort key, stored in the value's w.
 * @param value Keyframe value.
 * @return Nonzero when the keyframe was stored.
 */
s32 LibVectorKeyTrack::on_insert_key(s32 index, float key, const FieldVec4A* value)
{
    s32 count;
    s32 i;

    if (key_array == 0)
    {
        return 0;
    }

    count = state.key_count;

    if (index >= count)
    {
        return 0;
    }

    if (count >= state.key_capacity)
    {
        return 0;
    }

    for (i = count; i > index; i--)
    {
        static_cast<LibVectorTrackKey*>(key_array)[i] = static_cast<LibVectorTrackKey*>(key_array)[i - 1];
    }

    static_cast<LibVectorTrackKey*>(key_array)[index].value = *value;
    static_cast<LibVectorTrackKey*>(key_array)[index].value.w = key;

    if (index == state.key_count - 1)
    {
        state.span = key - static_cast<LibVectorTrackKey*>(key_array)[0].value.w;
    }

    state.segment_lower = -1;
    state.segment_upper = -1;
    state.key_count++;
    return 1;
}
#pragma pop

#pragma push
#pragma optimization_level 4
/**
 * @brief Store a single keyframe in the cached key and value, and use it before the first key.
 * @param value Keyframe value.
 * @param key Sort key.
 */
void LibSlerpQuaternionKeyTrack::on_set_single_key(const FieldVec4A* value, float key)
{
    set_before_mode(LIB_TRACK_END_USE_PRE_START_KEY);
    single_value = *value;
    single_key = key;
}
#pragma pop

#pragma push
#pragma optimization_level 4
/**
 * @brief Read an indexed keyframe.
 * @param index Keyframe index.
 * @param key Receives the sort key.
 * @param value Receives the value.
 * @param first Unused; this track has no auxiliary vectors.
 * @param second Unused; this track has no auxiliary vectors.
 * @return One when the index is within the capacity, otherwise zero.
 */
s32 LibSlerpQuaternionKeyTrack::read_key(s32 index, float* key, void* value, void* first, void* second) const
{
    if (key_array == 0)
    {
        return 0;
    }

    if (index >= state.key_capacity)
    {
        return 0;
    }

    if (key)
    {
        *key = key_array[index].key;
    }

    if (value)
    {
        *static_cast<FieldVec4B*>(value) = key_array[index].value;
    }

    return 1;
}
#pragma pop

#pragma push
#pragma optimization_level 4
/**
 * @brief Insert a keyframe at an index.
 * @param index Keyframe index.
 * @param key Sort key.
 * @param value Keyframe value.
 * @return Nonzero when the keyframe was stored.
 */
s32 LibSlerpQuaternionKeyTrack::on_insert_key(s32 index, float key, const FieldVec4A* value)
{
    s32 count;
    s32 i;

    if (key_array == 0)
    {
        return 0;
    }

    count = state.key_count;

    if (index >= count)
    {
        return 0;
    }

    if (count >= state.key_capacity)
    {
        return 0;
    }

    for (i = count; i > index; i--)
    {
        key_array[i] = key_array[i - 1];
    }

    key_array[index].value = *value;
    key_array[index].key = key;

    if (index == state.key_count - 1)
    {
        state.span = key - key_array[0].key;
    }

    state.segment_lower = -1;
    state.segment_upper = -1;
    state.key_count++;
    return 1;
}
#pragma pop

#pragma push
#pragma optimization_level 4
/**
 * @brief Replace an indexed keyframe.
 * @param index Keyframe index.
 * @param key Sort key.
 * @param value Keyframe value.
 * @return Nonzero when the keyframe was stored.
 */
bool LibSlerpQuaternionKeyTrack::on_replace_key(s32 index, float key, const FieldVec4A* value)
{
    if (key_array == 0)
    {
        return 0;
    }

    if (index >= state.key_capacity)
    {
        return 0;
    }

    key_array[index].value = *value;
    key_array[index].key = key;

    if (index == state.key_count - 1)
    {
        state.span = key - key_array[0].key;
    }

    state.segment_lower = -1;
    state.segment_upper = -1;
    return 1;
}
#pragma pop

#pragma push
#pragma optimization_level 4
/**
 * @brief Append a keyframe.
 * @param value Keyframe value.
 * @param key Sort key.
 * @return Nonzero when the keyframe was stored.
 */
bool LibSlerpQuaternionKeyTrack::on_append_key(const FieldVec4A* value, float key)
{
    if (key_array == 0)
    {
        return 0;
    }

    if (state.key_count >= state.key_capacity)
    {
        return 0;
    }

    key_array[state.key_count].value = *value;
    key_array[state.key_count].key = key;
    state.span = key - key_array[0].key;
    state.segment_lower = -1;
    state.segment_upper = -1;
    state.key_count++;
    return 1;
}
#pragma pop

#pragma push
#pragma optimization_level 4
/** @brief Reset to a single zero keyframe at key zero, then select the cycle end mode. */
void LibFloatTrack::reset_keys()
{
    float zero = 0.0f;
    on_set_single_key(&zero, 0.0f);
    set_before_mode(LIB_TRACK_END_CYCLE);
}
#pragma pop

#pragma push
#pragma optimization_level 3
/**
 * @brief Evaluate the track at a key.
 * @param key Evaluation key.
 * @return Evaluated value.
 */
float LibFloatTrack::sample(float key)
{
    s32 lower;
    s32 upper;
    float wrapped_key;
    float result;
    u8 extrapolate;

    if (!key_array || !state.key_count)
    {
        return 0.0f;
    }

    if (state.search_index >= state.key_capacity)
    {
        state.search_index = 0;
    }

    if (state.key_count == 1 && (!(key < key_array[0].key) || state.before_mode != LIB_TRACK_END_USE_PRE_START_KEY))
    {
        return key_array[0].value;
    }

    if (key < key_array[0].key && state.before_mode == LIB_TRACK_END_USE_PRE_START_KEY)
    {
        upper = 0;
        wrapped_key = key;
        lower = -1;
    }
    else
    {
        wrapped_key = update_cycle_count(key);

        if (state.before_mode == LIB_TRACK_END_HOLD && state.cycle_count < 0)
        {
            return key_array[0].value;
        }

        if (state.after_mode == LIB_TRACK_END_HOLD && state.cycle_count > 0)
        {
            return key_array[state.key_count - 1].value;
        }

        extrapolate = find_surrounding_keys(wrapped_key, &lower, &upper);

        if (extrapolate)
        {
            wrapped_key = key;
        }
    }

    if (state.segment_lower != lower || state.segment_upper != upper)
    {
        state.segment_lower = lower;
        state.segment_upper = upper;
        LibFloatTrackKey* first = lower >= 0 ? key_array + lower : &single_key;
        sample_history.reset();
        sample_history.add_sample(first->key, first->value);
        s32 last = state.key_count - 1;
        // Keep a separate index for the upper key to preserve register allocation.
        s32 upper_index = upper;

        if (upper_index == last && ((!(key < key_array[0].key) && state.after_mode == LIB_TRACK_END_CYCLE_TO_FIRST) ||
                                    (key < key_array[0].key && state.before_mode == LIB_TRACK_END_CYCLE_TO_FIRST)))
        {
            LibFloatTrackKey* entries = key_array;
            sample_history.add_sample(entries[upper_index].key, entries[0].value);
        }
        else if (lower < upper_index)
        {
            LibFloatTrackKey* second = key_array + upper_index;
            sample_history.add_sample(second->key, second->value);
        }
        else
        {
            sample_history.add_sample(key_array[last].key, key_array[upper_index].value);
        }
    }

    result = sample_history.sample(wrapped_key);

    if ((state.before_mode == LIB_TRACK_END_OFFSET_CYCLE && state.cycle_count < 0) || (state.after_mode == LIB_TRACK_END_OFFSET_CYCLE && state.cycle_count > 0))
    {
        float delta = key_array[state.key_count - 1].value - key_array[0].value;
        result += delta * state.cycle_count;
    }

    value_rate = (result - last_value) / g_frame_ticks;
    last_value = result;
    return result;
}
#pragma pop

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
/** @brief Reset to a single zero keyframe at key zero, then select the cycle end mode. */
void LibVectorTrack::reset_keys()
{
    FieldVec4A zero(0.0f, 0.0f, 0.0f, 0.0f);
    on_set_single_key(&zero, 0.0f);
    set_before_mode(LIB_TRACK_END_CYCLE);
}
#pragma pop

/**
 * @brief Set how the float rotation track behaves before its first key.
 * @param track Track.
 * @param mode Behavior mode.
 */
void set_float_quaternion_track_before_mode(void* track, u8 mode)
{
    PackedModesOwner* receiver = static_cast<PackedModesOwner*>(track);
    receiver->at42.lowMode = mode;
    receiver->at42.hasModeFour = receiver->at42.lowMode == 4 || receiver->at42.highMode == 4;
}

/**
 * @brief Set how the rotation curve track behaves before its first key.
 * @param mode Behavior mode.
 */
void FieldQuaternionCurveTrackBase::set_before_mode(u8 mode)
{
    PackedModesOwner* receiver = static_cast<PackedModesOwner*>((void*)this);
    receiver->at52.lowMode = mode;
    receiver->at52.hasModeFour = receiver->at52.lowMode == 4 || receiver->at52.highMode == 4;
}

/**
 * @brief Set how the packed rotation track behaves before its first key.
 * @param track Track.
 * @param mode Behavior mode.
 */
void set_packed_quaternion_track_before_mode(void* track, u8 mode)
{
    PackedModesOwner* receiver = static_cast<PackedModesOwner*>(track);
    receiver->at22.lowMode = mode;
    receiver->at22.hasModeFour = receiver->at22.lowMode == 4 || receiver->at22.highMode == 4;
}

/**
 * @brief Store a value and key in the two-entry history and count it, up to two.
 * @param key Key to store.
 * @param value Value to store.
 */
void FieldQuaternionHistory::push_sample(float key, const FieldVec4A* value)
{
    values[next_index] = *value;
    keys[next_index] = key;

    if (++next_index >= 2)
    {
        next_index = 0;
    }

    if (++sample_count > 2)
    {
        sample_count = 2;
    }
}

/**
 * @brief Store a value and key in the two-entry history and count it, up to two.
 * @param value Value to store.
 * @param key Key to store.
 */
void LibLinearFloatHistory::push_sample(const float* value, float key)
{
    values[next_index] = *value;
    keys[next_index] = key;

    if (++next_index >= 2)
    {
        next_index = 0;
    }

    if (++sample_count > 2)
    {
        sample_count = 2;
    }
}

/**
 * @brief Do nothing.
 */
void FieldQuaternionHistoryBase::func_slot08()
{
}

/**
 * @brief Do nothing.
 */
void FieldVectorHistoryBase::func_slot08()
{
}

/**
 * @brief Do nothing. A segment that evaluates itself overrides this.
 * @param segment Unused.
 */
void func_0021AC20(void* segment)
{
}

struct Battle21AC30ObjectBits22
{
    u8 bit0 : 4;
    u8 bit4 : 4;
};

struct Battle21AC30ObjectBits23
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 6;
};

struct Battle21AC30Object
{
    u8 unk00[0x4];
    s32 unk04;
    u8 unk08[0x8];
    s32 unk10;
    u8 unk14[0x4];
    s16 unk18;
    s16 unk1a;
    s16 unk1c;
    s16 unk1e;
    s16 unk20;
    union
    {
    u8 unk22;
    Battle21AC30ObjectBits22 unk22_bits;
    };
    union
    {
    u8 unk23;
    Battle21AC30ObjectBits23 unk23_bits;
    };
};

/**
 * @brief Forget the keys of the packed rotation track and set its modes and search positions to their defaults.
 * @param self Track.
 */
void reset_packed_quaternion_track_state(Battle21AC30Object* self)
{
    self->unk04 = 0;
    self->unk22_bits.bit0 = 1;
    self->unk22_bits.bit4 = 1;
    self->unk1a = 0;
    self->unk18 = 0;
    self->unk1c = -1;
    self->unk10 = 0;
    self->unk1e = -1;
    self->unk20 = -1;
    self->unk23_bits.bit0 = 0;
    self->unk23_bits.bit1 = 0;
}

struct Battle21ACC0ObjectBits23
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 6;
};

struct Battle21ACC0Object
{
    u8 unk00[0x4];
    s32 unk04;
    u8 unk08[0x12];
    s16 unk1a;
    u8 unk1c[0x7];
    union
    {
    u8 unk23;
    Battle21ACC0ObjectBits23 unk23_bits;
    };
};

/**
 * @brief Drop the keys of the packed rotation track and make room for new ones.
 * @param self Track.
 * @param key_count Number of keys.
 */
void allocate_packed_quaternion_track_keys(Battle21ACC0Object* self, s32 key_count)
{
    self->unk23_bits.bit1 = 0;
    s32 value4 = self->unk04;

    if (value4 != 0)
    {
        operator delete[]((void*)(value4 - 0x10));
    }

    self->unk04 = func_00142F10((s32) operator new[](key_count * 8 + 0x10, 0), 0, 0, 8, key_count);
    self->unk1a = key_count;

    if (self->unk04 == 0)
    {
        self->unk1a = 0;
    }
}

/**
 * @brief Bind an external keyframe array and cache its first-to-last key span.
 * @param count Keyframe count.
 * @param keys External keyframe storage.
 */
void LibQuaternionTrackBase::bind_keys(s32 count, void* keys)
{
    s32 last_index = count - 1;
    LibQuaternionTrackKey* last;
    state.external_keys = 1;
    key_array = static_cast<LibQuaternionTrackKey*>(keys);
    state.key_capacity = count;
    state.key_count = count;
    last = key_array + last_index;
    state.span = (float)last->key - (float)key_array[0].key;
}

/**
 * @brief Set how the packed rotation track behaves after its last key.
 * @param track Track.
 * @param mode Behavior mode.
 */
void set_packed_quaternion_track_after_mode(void* track, u8 mode)
{
    PackedModesOwner* receiver = static_cast<PackedModesOwner*>(track);
    receiver->at22.highMode = mode;
    receiver->at22.hasModeFour = receiver->at22.lowMode == 4 || receiver->at22.highMode == 4;
}

/**
 * @brief Return how many times the last lookup went around the packed rotation track.
 * @param track Track.
 * @return Number of cycles.
 */
u32 get_packed_quaternion_track_cycle_count(const void* track)
{
    const WordGetterOwnertext_0020D730* receiver = (const WordGetterOwnertext_0020D730*)track;
    return receiver->unk10;
}

/**
 * @brief Return how many keys the packed rotation track has.
 * @param track Track.
 * @return Number of keys.
 */
s16 get_packed_quaternion_track_key_count(const void* track)
{
    const HalfwordGetterOwnertext_0020D730* receiver = (const HalfwordGetterOwnertext_0020D730*)track;
    return receiver->unk18;
}

/**
 * @brief Return how many keys the packed rotation track has room for.
 * @param track Track.
 * @return Number of keys.
 */
s16 get_packed_quaternion_track_key_capacity(const void* track)
{
    const HalfwordGetterOwnertext_0020D730* receiver = (const HalfwordGetterOwnertext_0020D730*)track;
    return receiver->unk1a;
}

/**
 * @brief Append nothing. A packed rotation track that can take keys overrides this.
 * @param track Unused.
 * @return Always zero.
 */
s32 func_0021AE50(void* track)
{
    return 0;
}

/** Partial callback interface with methods at offsets 0x64 through 0x70. */
class FieldCallbackDispatch70
{
public:
    virtual void slot8();

    virtual void slotc();

    virtual void slot10();

    virtual void slot14();

    virtual void slot18();

    virtual void slot1c();

    virtual void slot20();

    virtual void slot24();

    virtual void slot28();

    virtual void slot2c();

    virtual void slot30();

    virtual void slot34();

    virtual void slot38();

    virtual void slot3c();

    virtual void slot40();

    virtual void slot44();

    virtual void slot48();

    virtual void slot4c();

    virtual void slot50();

    virtual void slot54();

    virtual void slot58();

    virtual void slot5c();

    virtual void slot60();

    virtual void slot64();

    virtual void slot68();

    virtual void slot6c();

    virtual void slot70();

    virtual void slot74();

    virtual void slot78();

    virtual float slot7c();
};

/**
 * @brief Append a key through the handler of the packed rotation track.
 * @param track Track.
 */
void append_packed_quaternion_track_key(void* track)
{
    ((FieldCallbackDispatch70*)track)->slot68();
}

/**
 * @brief Replace nothing. A packed rotation track that can take keys overrides this.
 * @param track Unused.
 * @return Always zero.
 */
s32 func_0021AE90(void* track)
{
    return 0;
}

/**
 * @brief Replace a key through the handler of the packed rotation track.
 * @param track Track.
 */
void replace_packed_quaternion_track_key(void* track)
{
    ((FieldCallbackDispatch70*)track)->slot6c();
}

/**
 * @brief Insert nothing. A packed rotation track that can take keys overrides this.
 * @param track Unused.
 * @return Always zero.
 */
s32 func_0021AED0(void* track)
{
    return 0;
}

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
/**
 * @brief Insert a keyframe through on_insert_key.
 * @param index Keyframe index.
 * @param key Sort key.
 * @param value Keyframe value.
 * @param in_tangent First auxiliary value.
 * @param out_tangent Second auxiliary value.
 * @return Nonzero when the keyframe was stored.
 */
s32 LibQuaternionTrackBase::insert_key(s32 index, float key, const void* value, const void* in_tangent, const void* out_tangent)
{
    return on_insert_key(index, key, static_cast<const FieldVec4A*>(value), static_cast<const FieldVec4A*>(in_tangent),
                         static_cast<const FieldVec4A*>(out_tangent));
}
#pragma pop

/**
 * @brief Store nothing. A packed rotation track that can take keys overrides this.
 * @param track Unused.
 */
void func_0021AF10(void* track)
{
}

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
/**
 * @brief Store a single keyframe through on_set_single_key.
 * @param value Keyframe rotation.
 * @param in_tangent Unused.
 * @param out_tangent Unused.
 * @param key Sort key.
 */
void LibQuaternionTrackBase::set_single_key(const void* value, const void* in_tangent, const void* out_tangent, float key)
{
    on_set_single_key(static_cast<const FieldVec4A*>(value), key);
}
#pragma pop

/**
 * @brief Test whether the track has a keyframe at a key.
 * @param key Key to find.
 * @return One when a keyframe sits at the key, otherwise zero.
 */
s32 LibQuaternionTrackBase::has_key(float key) const
{
    s16 count = state.key_count;
    s32 index;

    for (index = 0; index < count; index++)
    {
        if (key == key_array[index].key)
        {
            return 1;
        }
    }

    return 0;
}

/**
 * @brief Write the value of a packed rotation track without keys, which is zero.
 * @param output Receives the value.
 */
void func_0021AFB0(void* output)
{
    FourWordClearOwnertext_0020D730* receiver = (FourWordClearOwnertext_0020D730*)output;
    receiver->words[0] = 0;
    receiver->words[1] = 0;
    receiver->words[2] = 0;
    receiver->words[3] = 0;
}

/**
 * @brief Return the span between the first and last keys.
 * @return Key span, or zero when fewer than two keys are stored.
 */
float LibQuaternionTrackBase::get_key_span() const
{
    s32 last_index;
    LibQuaternionTrackKey* last;

    if (state.key_count < 2)
    {
        return 0.0f;
    }

    last_index = state.key_count - 1;
    last = key_array + last_index;
    return (float)last->key - (float)key_array[0].key;
}

/**
 * @brief Read the result pointer back after the copy.
 * @param out Result pointer.
 */
static inline void reread_result(FieldVec4A*& out)
{
    // TODO: The game reads the result pointer back through its address after the copy and never uses it. Every
    // non-volatile form I tried gets optimised away, so I'm not sure yet what the original wrote here.
    FieldVec4A* volatile* slot = &out;
    (void)*slot;
}

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
/**
 * @brief LibQuaternionTrackBase's find_key_value (slot 0x7C): find the keyframe with a key and decode its rotation.
 * @param out Receives the rotation, or zero when the key is absent.
 * @param track Track to search.
 * @param key Key to find.
 */
void quaternion_track_find_key_value(FieldVec4A* out, LibQuaternionTrackBase* track, float key)
{
    s32 index;

    for (index = 0; index < track->state.key_count; index++)
    {
        LibQuaternionTrackKey* entry = track->key_array + index;

        if (key == entry->key)
        {
            FieldVec4A value;
            vu0_decode_short_quaternion(entry);
            vu0_store_decoded_quaternion(&value);
            *out = value;
            reread_result(out);
            return;
        }
    }

    FieldVec4A* result = out;
    result->x = 0.0f;
    result->y = 0.0f;
    result->z = 0.0f;
    result->w = 0.0f;
}
#pragma pop

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
/**
 * @brief Evaluate the track at a key.
 * @param key Evaluation key.
 * @param output Receives the rotation.
 */
void LibQuaternionTrackBase::evaluate(float key, void* output)
{
    *static_cast<FieldVec4B*>(output) = sample(key);
}
#pragma pop

/**
 * @brief Wrap a key by whole spans between the first and last keys.
 * @param key Key position.
 * @return Wrapped key.
 */
float LibQuaternionTrackBase::wrap_key(float key) const
{
    s32 last_index = state.key_count - 1;
    LibQuaternionTrackKey* entries = key_array;
    LibQuaternionTrackKey* last = entries + last_index;
    float first = entries[0].key;
    float span = last->key - first;
    float position = (key - first) / span;
    s32 cycles;

    if (position < 0.0f)
    {
        position -= 1.0f;
    }

    cycles = (s32)position;

    if (cycles != 0)
    {
        return key - cycles * span;
    }

    return key;
}

/**
 * @brief Return the array of keys of the packed rotation track.
 * @param track Track.
 * @return Address of the keys.
 */
u32 get_packed_quaternion_track_keys(const void* track)
{
    const WordGetterOwnertext_0020D730* receiver = (const WordGetterOwnertext_0020D730*)track;
    return receiver->unk04;
}

/**
 * @brief Reset 48-byte record storage, counts, packed controls, and cached indices.
 */
void LibVectorCurveTrackBase::reset_state()
{
    static_cast<LibVectorCurveTrackKey*>(key_array) = 0;
    state.before_mode = LIB_TRACK_END_CYCLE;
    state.after_mode = LIB_TRACK_END_CYCLE;
    state.key_capacity = 0;
    state.key_count = 0;
    state.search_index = -1;
    state.cycle_count = 0;
    state.segment_lower = -1;
    state.segment_upper = -1;
    state.extends_segment = 0;
    state.external_keys = 0;
}

/**
 * @brief Allocate storage for the requested keyframe count.
 * @param count Requested keyframe count.
 */
void FieldQuaternionCurveTrackBase::allocate_keys(s32 count)
{
    state.external_keys = 0;
    delete[] static_cast<FieldQuaternionCurveKey*>(keys);
    keys = new (0) FieldQuaternionCurveKey[count];
    state.key_capacity = count;

    if (!keys)
    {
        state.key_capacity = 0;
    }
}

/**
 * @brief Bind external 48-byte records and cache their first-to-last key span.
 * @param count Positive entry count representable in the receiver count fields.
 * @param keys External storage containing the specified number of entries.
 */
void LibQuaternionCurveTrackBase::bind_keys(s32 count, void* keys)
{
    s32 last_index = count - 1;
    LibQuaternionCurveTrackKey* last;
    state.external_keys = 1;
    key_array = static_cast<LibQuaternionCurveTrackKey*>(keys);
    state.key_capacity = count;
    state.key_count = count;
    last = key_array + last_index;
    state.span = last->key - key_array[0].key;
}

/**
 * @brief Set how the rotation curve track behaves after its last key.
 * @param mode Behavior mode.
 */
void FieldQuaternionCurveTrackBase::set_after_mode(u8 mode)
{
    PackedModesOwner* receiver = static_cast<PackedModesOwner*>((void*)this);
    receiver->at52.highMode = mode;
    receiver->at52.hasModeFour = receiver->at52.lowMode == 4 || receiver->at52.highMode == 4;
}

/**
 * @brief Return how many times the last lookup went around the rotation curve track.
 * @param track Track.
 * @return Number of cycles.
 */
u32 get_quaternion_curve_track_cycle_count(const void* track)
{
    const WordGetterOwnertext_0020D730* receiver = (const WordGetterOwnertext_0020D730*)track;
    return receiver->unk40;
}

/**
 * @brief Return how many keys the rotation curve track has.
 * @return Number of keys.
 */
s16 FieldQuaternionCurveTrackBase::get_key_count() const
{
    const HalfwordGetterOwnertext_0020D730* receiver = (const HalfwordGetterOwnertext_0020D730*)this;
    return receiver->unk48;
}

/**
 * @brief Return how many keys the rotation curve track has room for.
 * @return Number of keys.
 */
s16 FieldQuaternionCurveTrackBase::get_key_capacity()
{
    const HalfwordGetterOwnertext_0020D730* receiver = (const HalfwordGetterOwnertext_0020D730*)this;
    return receiver->unk4a;
}

/**
 * @brief Append nothing. A rotation curve track that can take keys overrides this.
 * @return Always zero.
 */
s32 FieldQuaternionCurveTrackBase::append_key_impl(const FieldVec4A*, const FieldVec4A*, const FieldVec4A*, float)
{
    return 0;
}

/**
 * @brief Append a key through the handler of the rotation curve track.
 * @param track Track.
 */
void append_quaternion_curve_track_key(void* track)
{
    ((FieldCallbackDispatch70*)track)->slot68();
}

/**
 * @brief Replace nothing. A rotation curve track that can take keys overrides this.
 * @return Always zero.
 */
s32 FieldQuaternionCurveTrackBase::set_key_impl(s32, float, const FieldVec4A*, const FieldVec4A*, const FieldVec4A*)
{
    return 0;
}

/**
 * @brief Replace a key through the handler of the rotation curve track.
 * @param track Track.
 */
void replace_quaternion_curve_track_key(void* track)
{
    ((FieldCallbackDispatch70*)track)->slot6c();
}

/**
 * @brief Insert nothing. A rotation curve track that can take keys overrides this.
 * @return Always zero.
 */
s32 FieldQuaternionCurveTrackBase::insert_key_impl(s32, float, const FieldVec4A*, const FieldVec4A*, const FieldVec4A*)
{
    return 0;
}

class Battle21B4D0Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();

    virtual void func_slot24();

    virtual void func_slot28();

    virtual void func_slot2C();

    virtual void func_slot30();

    virtual void func_slot34();

    virtual void func_slot38();

    virtual void func_slot3C();

    virtual void func_slot40();

    virtual void func_slot44();

    virtual void func_slot48();

    virtual void func_slot4C();

    virtual void func_slot50();

    virtual void func_slot54();

    virtual void func_slot58();

    virtual void func_slot5C();

    virtual void func_slot60();

    virtual void func_slot64();

    virtual void func_slot68();

    virtual void func_slot6C();

    virtual void func_slot70();
};

/**
 * @brief Insert a key through the handler of the rotation curve track.
 * @param self Track.
 */
void insert_quaternion_curve_track_key(Battle21B4D0Object* self)
{
    self->func_slot70();
}

/** @brief Store nothing. A rotation curve track that can take keys overrides this. */
void FieldQuaternionCurveTrackBase::add_key_impl(const FieldVec4A*, const FieldVec4A*, const FieldVec4A*, float)
{
}

class Battle21B510Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();

    virtual void func_slot24();

    virtual void func_slot28();

    virtual void func_slot2C();

    virtual void func_slot30();

    virtual void func_slot34();

    virtual void func_slot38();

    virtual void func_slot3C();

    virtual void func_slot40();

    virtual void func_slot44();

    virtual void func_slot48();

    virtual void func_slot4C();

    virtual void func_slot50();

    virtual void func_slot54();

    virtual void func_slot58();

    virtual void func_slot5C();

    virtual void func_slot60();

    virtual void func_slot64();

    virtual void func_slot68();

    virtual void func_slot6C();

    virtual void func_slot70();

    virtual void func_slot74();
};

/** @brief Store the only key through the handler of the rotation curve track. */
void FieldQuaternionCurveTrackBase::add_key(const FieldVec4A*, const FieldVec4A*, const FieldVec4A*, float)
{
    Battle21B510Object* self = (Battle21B510Object*)this;
    self->func_slot74();
}

/** Find a key in the receiver's fixed-size entry array. */
/**
 * @brief Return whether the rotation curve track has a key at exactly this position.
 * @param key Key to look for.
 * @return One if it has.
 */
s32 FieldQuaternionCurveTrackBase::has_key_at(float key) const
{
    FloatKeyScanOwner_text_0020D730_30* receiver = static_cast<FloatKeyScanOwner_text_0020D730_30*>((void*)this);
    s16 count = receiver->count48;
    s32 index;

    for (index = 0; index < count; index++)
    {
        if (key == receiver->entries[index].key00)
        {
            return 1;
        }
    }

    return 0;
}

/**
 * @brief Write the value of a rotation curve track without keys, which is zero.
 * @param output Receives the value.
 */
void func_0021B590(void* output)
{
    FourWordClearOwnertext_0020D730* receiver = (FourWordClearOwnertext_0020D730*)output;
    receiver->words[0] = 0;
    receiver->words[1] = 0;
    receiver->words[2] = 0;
    receiver->words[3] = 0;
}

/**
 * @brief Return the last-to-first key difference, or zero below two records.
 * @return Difference between the last and first scalar keys, or zero.
 */
float LibQuaternionCurveTrackBase::get_key_span() const
{
    s32 last_index;
    LibQuaternionCurveTrackKey* last_entry;

    if (state.key_count < 2)
    {
        return 0.0f;
    }

    last_index = state.key_count - 1;
    last_entry = key_array + last_index;
    return last_entry->key - key_array[0].key;
}

/**
 * @brief Read the vector value associated with the first exactly equal key.
 * @param key Key to find.
 * @return Associated value, or a zero vector when no key matches.
 */
FieldVec4A LibQuaternionCurveTrackBase::find_key_value(float key)
{
    s32 index;

    for (index = 0; index < state.key_count; index++)
    {
        if (key == key_array[index].key)
        {
            LibQuaternionCurveTrackKey* entry = key_array + index;
            return *reinterpret_cast<const FieldVec4A*>(&entry->value);
        }
    }

    return FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
}

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
/**
 * @brief Evaluate the track at a key.
 * @param key Evaluation key.
 * @param output Receives the evaluated value.
 */
void LibQuaternionCurveTrackBase::evaluate(float key, void* output)
{
    *static_cast<FieldVec4B*>(output) = sample(key);
}
#pragma pop

/**
 * @brief Adjust a scalar key by whole spans determined from the endpoint records.
 * @param key Scalar key whose normalized span quotient must fit in a signed word.
 * @return Key minus the computed number of endpoint spans, or the key for zero spans.
 */
float LibQuaternionCurveTrackBase::wrap_key(float key) const
{
    s32 last_index = state.key_count - 1;
    LibQuaternionCurveTrackKey* entries = key_array;
    LibQuaternionCurveTrackKey* last = entries + last_index;
    float first = entries[0].key;
    float span = last->key - first;
    float quotient = (key - first) / span;
    s32 periods;

    if (quotient < 0.0f)
    {
        quotient -= 1.0f;
    }

    periods = quotient;

    if (periods != 0)
    {
        return key - (float)periods * span;
    }

    return key;
}

/**
 * @brief Return the array of keys of the rotation curve track.
 * @param track Track.
 * @return Address of the keys.
 */
u32 get_quaternion_curve_track_keys(const void* track)
{
    const WordGetterOwnertext_0020D730* receiver = (const WordGetterOwnertext_0020D730*)track;
    return receiver->unk04;
}

/**
 * @brief Wrap a key across the span and store its signed cycle count.
 * @param key Key position.
 * @return Wrapped key, reflected on odd ping-pong cycles.
 */
float LibFloatTrackBase::update_cycle_count(float key)
{
    float first = key_array[0].key;
    float quotient = (key - first) / state.span;

    if (key < first)
    {
        quotient -= 1.0f;
    }

    state.cycle_count = quotient;

    if (state.cycle_count)
    {
        float result = key - (float)state.cycle_count * state.span;

        if ((state.before_mode == LIB_TRACK_END_PING_PONG && state.cycle_count < 0) || (state.after_mode == LIB_TRACK_END_PING_PONG && state.cycle_count > 0))
        {
            s32 last_index = state.key_count - 1;
            LibFloatTrackKey* last_entry = key_array + last_index;
            float last = last_entry->key;

            if (state.cycle_count & 1)
            {
                result = first + (last - result);
            }
        }

        return result;
    }

    return key;
}

/**
 * @brief Find the keys around a position, starting from the cached search index.
 * @param key Key position.
 * @param lower Receives the lower key index.
 * @param upper Receives the upper key index.
 * @return One when an end mode extends the first or last segment, otherwise zero.
 */
u8 LibFloatTrackBase::find_surrounding_keys(float key, s32* lower, s32* upper)
{
    s32 index;
    s32 count;
    s32 next;

    if (state.extends_segment)
    {
        if (state.before_mode == LIB_TRACK_END_EXTEND_SEGMENT && state.cycle_count < 0)
        {
            *lower = 0;
            *upper = 1;
            state.search_index = 0;
            return 1;
        }

        if (state.after_mode == LIB_TRACK_END_EXTEND_SEGMENT && state.cycle_count > 0)
        {
            *lower = state.key_count - 2;
            *upper = state.key_count - 1;
            state.search_index = state.key_count - 2;
            return 1;
        }
    }

    index = state.search_index;
    count = state.key_count;

    while (index > 0 && key < key_array[index].key)
    {
        index--;
    }

    index = clamp_low(index, 0);

    while ((next = index + 1) < count && !(key < key_array[next].key))
    {
        index++;
    }

    if (index >= count - 1)
    {
        *lower = count - 2;
        *upper = count - 1;
    }
    else
    {
        *lower = index;
        *upper = index + 1;
    }

    state.search_index = index;
    return 0;
}

/** @brief Reset the sequence: no keys, both end modes cycling, the search indices cleared. */
void FieldFloatQuaternionTrackBase::reset()
{
    keys = 0;
    state.before_mode = LIB_TRACK_END_CYCLE;
    state.after_mode = LIB_TRACK_END_CYCLE;
    state.key_capacity = 0;
    state.key_count = 0;
    state.search_index = -1;
    state.cycle_count = 0;
    state.segment_lower = -1;
    state.segment_upper = -1;
    state.extends_segment = 0;
    state.external_keys = 0;
}

/**
 * @brief Allocate storage for the requested keyframe count.
 * @param count Requested keyframe count.
 */
void FieldFloatQuaternionTrackBase::allocate_keys(s32 count)
{
    state.external_keys = 0;
    delete[] static_cast<FieldFloatQuaternionKey*>(keys);
    keys = new (0) FieldFloatQuaternionKey[count];
    state.key_capacity = count;

    if (!keys)
    {
        state.key_capacity = 0;
    }
}

/**
 * @brief Set how the float rotation track behaves after its last key.
 * @param track Track.
 * @param mode Behavior mode.
 */
void set_float_quaternion_track_after_mode(void* track, u8 mode)
{
    PackedModesOwner* receiver = static_cast<PackedModesOwner*>(track);
    receiver->at42.highMode = mode;
    receiver->at42.hasModeFour = receiver->at42.lowMode == 4 || receiver->at42.highMode == 4;
}

/**
 * @brief Return how many times the last lookup went around the float rotation track.
 * @param track Track.
 * @return Number of cycles.
 */
u32 get_float_quaternion_track_cycle_count(const void* track)
{
    const WordGetterOwnertext_0020D730* receiver = (const WordGetterOwnertext_0020D730*)track;
    return receiver->unk30;
}

/**
 * @brief Return how many keys the float rotation track has.
 * @return Number of keys.
 */
s16 FieldFloatQuaternionTrackBase::get_key_count() const
{
    const HalfwordGetterOwnertext_0020D730* receiver = (const HalfwordGetterOwnertext_0020D730*)this;
    return receiver->unk38;
}

/**
 * @brief Return how many keys the float rotation track has room for.
 * @return Number of keys.
 */
s16 FieldFloatQuaternionTrackBase::get_key_capacity()
{
    const HalfwordGetterOwnertext_0020D730* receiver = (const HalfwordGetterOwnertext_0020D730*)this;
    return receiver->unk3a;
}

/**
 * @brief Append nothing. A float rotation track that can take keys overrides this.
 * @return Always zero.
 */
s32 FieldFloatQuaternionTrackBase::append_key_impl(const FieldVec4A*, const FieldVec4A*, const FieldVec4A*, float)
{
    return 0;
}

/**
 * @brief Append a key through the handler of the float rotation track.
 * @param track Track.
 */
void append_float_quaternion_track_key(void* track)
{
    ((FieldCallbackDispatch70*)track)->slot68();
}

/**
 * @brief Replace nothing. A float rotation track that can take keys overrides this.
 * @return Always zero.
 */
s32 FieldFloatQuaternionTrackBase::set_key_impl(s32, float, const FieldVec4A*, const FieldVec4A*, const FieldVec4A*)
{
    return 0;
}

/**
 * @brief Replace a key through the handler of the float rotation track.
 * @param track Track.
 */
void replace_float_quaternion_track_key(void* track)
{
    ((FieldCallbackDispatch70*)track)->slot6c();
}

/**
 * @brief Insert nothing. A float rotation track that can take keys overrides this.
 * @return Always zero.
 */
s32 FieldFloatQuaternionTrackBase::insert_key_impl(s32, float, const FieldVec4A*, const FieldVec4A*, const FieldVec4A*)
{
    return 0;
}

class Battle21BC10Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();

    virtual void func_slot24();

    virtual void func_slot28();

    virtual void func_slot2C();

    virtual void func_slot30();

    virtual void func_slot34();

    virtual void func_slot38();

    virtual void func_slot3C();

    virtual void func_slot40();

    virtual void func_slot44();

    virtual void func_slot48();

    virtual void func_slot4C();

    virtual void func_slot50();

    virtual void func_slot54();

    virtual void func_slot58();

    virtual void func_slot5C();

    virtual void func_slot60();

    virtual void func_slot64();

    virtual void func_slot68();

    virtual void func_slot6C();

    virtual void func_slot70();
};

/**
 * @brief Insert a key through the handler of the float rotation track.
 * @param self Track.
 */
void insert_float_quaternion_track_key(Battle21BC10Object* self)
{
    self->func_slot70();
}

/** @brief Store nothing. A float rotation track that can take keys overrides this. */
void FieldFloatQuaternionTrackBase::add_key_impl(const FieldVec4A*, const FieldVec4A*, const FieldVec4A*, float)
{
}

class Battle21BC50Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();

    virtual void func_slot24();

    virtual void func_slot28();

    virtual void func_slot2C();

    virtual void func_slot30();

    virtual void func_slot34();

    virtual void func_slot38();

    virtual void func_slot3C();

    virtual void func_slot40();

    virtual void func_slot44();

    virtual void func_slot48();

    virtual void func_slot4C();

    virtual void func_slot50();

    virtual void func_slot54();

    virtual void func_slot58();

    virtual void func_slot5C();

    virtual void func_slot60();

    virtual void func_slot64();

    virtual void func_slot68();

    virtual void func_slot6C();

    virtual void func_slot70();

    virtual void func_slot74();
};

/** @brief Store the only key through the handler of the float rotation track. */
void FieldFloatQuaternionTrackBase::add_key(const FieldVec4A*, const FieldVec4A*, const FieldVec4A*, float)
{
    Battle21BC50Object* self = (Battle21BC50Object*)this;
    self->func_slot74();
}

/**
 * @brief Write the value of a float rotation track without keys, which is zero.
 * @param output Receives the value.
 */
void func_0021BC80(void* output)
{
    FourWordClearOwnertext_0020D730* receiver = (FourWordClearOwnertext_0020D730*)output;
    receiver->words[0] = 0;
    receiver->words[1] = 0;
    receiver->words[2] = 0;
    receiver->words[3] = 0;
}

/**
 * @brief Evaluate the track at a key.
 * @param key Evaluation key.
 * @param output Receives the evaluated vector.
 */
void FieldFloatQuaternionTrackBase::evaluate_to(float key, FieldVec4B* output) const
{
    *output = evaluate(key);
}

/**
 * @brief Return the array of keys of the float rotation track.
 * @param track Track.
 * @return Address of the keys.
 */
u32 get_float_quaternion_track_keys(const void* track)
{
    const WordGetterOwnertext_0020D730* receiver = (const WordGetterOwnertext_0020D730*)track;
    return receiver->unk04;
}

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
/**
 * @brief Forward to slot 0x68.
 * @param value Key value.
 * @param in_tangent First auxiliary vector.
 * @param out_tangent Second auxiliary vector.
 * @param key Key the keyframe sits at.
 * @return Nonzero when the keyframe was stored.
 */
bool LibQuaternionCurveTrackBase::append_key(const void* value, const void* in_tangent, const void* out_tangent, float key)
{
    return on_append_key(static_cast<const FieldVec4A*>(value), static_cast<const FieldVec4A*>(in_tangent), static_cast<const FieldVec4A*>(out_tangent), key);
}
#pragma pop

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
/**
 * @brief Forward to slot 0x6C.
 * @param index Key index.
 * @param key Key the keyframe sits at.
 * @param value Key value.
 * @param in_tangent First auxiliary vector.
 * @param out_tangent Second auxiliary vector.
 * @return Nonzero when the keyframe was stored.
 */
bool LibQuaternionCurveTrackBase::replace_key(s32 index, float key, const void* value, const void* in_tangent, const void* out_tangent)
{
    return on_replace_key(index, key, static_cast<const FieldVec4A*>(value), static_cast<const FieldVec4A*>(in_tangent),
                          static_cast<const FieldVec4A*>(out_tangent));
}
#pragma pop

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
/**
 * @brief Forward to slot 0x70.
 * @param index Key index.
 * @param key Key the keyframe sits at.
 * @param value Key value.
 * @param in_tangent First auxiliary vector.
 * @param out_tangent Second auxiliary vector.
 * @return Nonzero when the keyframe was stored.
 */
s32 LibQuaternionCurveTrackBase::insert_key(s32 index, float key, const void* value, const void* in_tangent, const void* out_tangent)
{
    return on_insert_key(index, key, static_cast<const FieldVec4A*>(value), static_cast<const FieldVec4A*>(in_tangent),
                         static_cast<const FieldVec4A*>(out_tangent));
}
#pragma pop

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
/**
 * @brief Forward to slot 0x74.
 * @param value Key value.
 * @param in_tangent First auxiliary vector.
 * @param out_tangent Second auxiliary vector.
 * @param key Key the keyframe sits at.
 */
void LibQuaternionCurveTrackBase::set_single_key(const void* value, const void* in_tangent, const void* out_tangent, float key)
{
    on_set_single_key(static_cast<const FieldVec4A*>(value), static_cast<const FieldVec4A*>(in_tangent), static_cast<const FieldVec4A*>(out_tangent), key);
}
#pragma pop

#pragma push
#pragma optimization_level 4
/**
 * @brief Normalize a key across the cached span and store its signed period count.
 * @param key Key whose period count is representable as a signed 32-bit integer.
 * @return Normalized key, with odd-period reflection selected by the control fields.
 */
float LibFloatCurveTrackBase::update_cycle_count(float key)
{
    float first = key_array[0].key;
    float quotient = (key - first) / state.span;

    if (key < first)
    {
        quotient -= 1.0f;
    }

    state.cycle_count = quotient;

    if (state.cycle_count)
    {
        float result = key - (float)state.cycle_count * state.span;

        if ((state.before_mode == LIB_TRACK_END_PING_PONG && state.cycle_count < 0) || (state.after_mode == LIB_TRACK_END_PING_PONG && state.cycle_count > 0))
        {
            s32 last_index = state.key_count - 1;
            LibFloatCurveTrackKey* last_entry = key_array + last_index;
            float last = last_entry->key;

            if (state.cycle_count & 1)
            {
                result = first + (last - result);
            }
        }

        return result;
    }

    return key;
}
#pragma pop

#pragma push
#pragma optimization_level 4
/**
 * @brief Find the entries around a key, starting from the cached cursor.
 * @param key Key to place.
 * @param lower Receives the lower entry index.
 * @param upper Receives the upper entry index.
 * @return One when the active end mode extends the first or last segment, otherwise zero.
 */
u8 LibFloatCurveTrackBase::find_surrounding_keys(float key, s32* lower, s32* upper)
{
    s32 index;
    s32 count;
    s32 next;

    if (state.extends_segment)
    {
        if (state.before_mode == LIB_TRACK_END_EXTEND_SEGMENT && state.cycle_count < 0)
        {
            *lower = 0;
            *upper = 1;
            state.search_index = 0;
            return 1;
        }

        if (state.after_mode == LIB_TRACK_END_EXTEND_SEGMENT && state.cycle_count > 0)
        {
            *lower = state.key_count - 2;
            *upper = state.key_count - 1;
            state.search_index = state.key_count - 2;
            return 1;
        }
    }

    index = state.search_index;
    count = state.key_count;

    while (index > 0 && key < key_array[index].key)
    {
        index--;
    }

    index = clamp_low(index, 0);

    while ((next = index + 1) < count && !(key < key_array[next].key))
    {
        index++;
    }

    if (index >= count - 1)
    {
        *lower = count - 2;
        *upper = count - 1;
    }
    else
    {
        *lower = index;
        *upper = index + 1;
    }

    state.search_index = index;
    return 0;
}
#pragma pop

class Battle21C000Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();

    virtual void func_slot24();

    virtual void func_slot28();

    virtual void func_slot2C();

    virtual void func_slot30();

    virtual void func_slot34();

    virtual void func_slot38();

    virtual void func_slot3C();

    virtual void func_slot40();

    virtual void func_slot44();

    virtual void func_slot48();

    virtual void func_slot4C();

    virtual void func_slot50();

    virtual void func_slot54();

    virtual void func_slot58();

    virtual void func_slot5C();

    virtual void func_slot60();

    virtual void func_slot64();

    virtual void func_slot68();
};

/**
 * @brief Append a key through the handler of the float curve track.
 * @param self Track.
 */
void append_float_curve_track_key(Battle21C000Object* self)
{
    self->func_slot68();
}

class Battle21C030Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();

    virtual void func_slot24();

    virtual void func_slot28();

    virtual void func_slot2C();

    virtual void func_slot30();

    virtual void func_slot34();

    virtual void func_slot38();

    virtual void func_slot3C();

    virtual void func_slot40();

    virtual void func_slot44();

    virtual void func_slot48();

    virtual void func_slot4C();

    virtual void func_slot50();

    virtual void func_slot54();

    virtual void func_slot58();

    virtual void func_slot5C();

    virtual void func_slot60();

    virtual void func_slot64();

    virtual void func_slot68();

    virtual void func_slot6C();
};

/**
 * @brief Replace a key through the handler of the float curve track.
 * @param self Track.
 */
void replace_float_curve_track_key(Battle21C030Object* self)
{
    self->func_slot6C();
}

class Battle21C060Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();

    virtual void func_slot24();

    virtual void func_slot28();

    virtual void func_slot2C();

    virtual void func_slot30();

    virtual void func_slot34();

    virtual void func_slot38();

    virtual void func_slot3C();

    virtual void func_slot40();

    virtual void func_slot44();

    virtual void func_slot48();

    virtual void func_slot4C();

    virtual void func_slot50();

    virtual void func_slot54();

    virtual void func_slot58();

    virtual void func_slot5C();

    virtual void func_slot60();

    virtual void func_slot64();

    virtual void func_slot68();

    virtual void func_slot6C();

    virtual void func_slot70();
};

/**
 * @brief Insert a key through the handler of the float curve track.
 * @param self Track.
 */
void insert_float_curve_track_key(Battle21C060Object* self)
{
    self->func_slot70();
}

class Battle21C090Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();

    virtual void func_slot24();

    virtual void func_slot28();

    virtual void func_slot2C();

    virtual void func_slot30();

    virtual void func_slot34();

    virtual void func_slot38();

    virtual void func_slot3C();

    virtual void func_slot40();

    virtual void func_slot44();

    virtual void func_slot48();

    virtual void func_slot4C();

    virtual void func_slot50();

    virtual void func_slot54();

    virtual void func_slot58();

    virtual void func_slot5C();

    virtual void func_slot60();

    virtual void func_slot64();

    virtual void func_slot68();

    virtual void func_slot6C();

    virtual void func_slot70();

    virtual void func_slot74();
};

/** @brief Store the only key through the handler of the float curve track. */
void FieldHermiteTrackBase::add_key(const float*, const float*, const float*, float)
{
    Battle21C090Object* self = (Battle21C090Object*)this;
    self->func_slot74();
}

struct Battle21C0C0Object3
{
    float unk00;
    u8 unk04[0x1C];
};

/**
 * @brief Wrap a position into the span between the first and the last key of the float rotation track.
 * @param position Position on the track.
 * @return Position within the span.
 */
float FieldFloatQuaternionTrackBase::wrap_key(float position) const
{
    FieldFloatQuaternionKey* target = (FieldFloatQuaternionKey*)keys;
    float scale2 = *(float*)((u8*)target);
    float scale = *(float*)((u8*)target + (this->state.key_count - 1) * 32) - scale2;
    float scale3 = (position - scale2) / scale;

    if (scale3 < 0.0f)
    {
        scale3 -= 1.0f;
    }

    s32 state = scale3;

    if (state != 0)
    {
        return position - state * scale;
    }

    return position;
}

struct Battle21C150Object2
{
    u8 unk00[0x4];
    Battle21C150Object3* unk04;
    u8 unk08[0x30];
    s16 unk38;
};

struct Battle21C150Object4
{
    float unk00;
    u8 unk04[0xC];
    FieldVec4A unk10;
};

struct Battle21C150Object3
{
    Battle21C150Object4 unk00[1];
};

struct Battle21C150Object
{
    FieldVec4A unk00;
};

/**
 * @brief Get the value of the key of the float rotation track at exactly this position, or a zero value.
 * @param output Receives the value.
 * @param track Track.
 * @param position Position on the track.
 */
void find_float_quaternion_track_key_value(Battle21C150Object* output, Battle21C150Object2* track, float position)
{
    s16 value38 = track->unk38;

    for (s32 i = 0; i < value38; i++)
    {
        if (position == track->unk04->unk00[i].unk00)
        {
            output->unk00 = track->unk04->unk00[i].unk10;
            return;
        }
    }

    output->unk00.x = 0.0f;
    output->unk00.y = 0.0f;
    output->unk00.z = 0.0f;
    output->unk00.w = 0.0f;
}

/**
 * @brief Return the distance between the first and the last key of the float rotation track.
 * @return Distance, or zero with less than two keys.
 */
float FieldFloatQuaternionTrackBase::get_span() const
{
    const FloatKeyScanOwner_text_0020D730_20* receiver = static_cast<const FloatKeyScanOwner_text_0020D730_20*>((void*)this);
    s32 count = receiver->count38;

    if (count < 2)
    {
        return 0.0f;
    }

    const FloatKeyScanEntry_text_0020D730_20* entries = receiver->entries;
    const FloatKeyScanEntry_text_0020D730_20* lastEntry = entries + --count;
    float first = entries[0].key00;
    float last = lastEntry->key00;
    return last - first;
}

/** Find a key in the receiver's fixed-size entry array. */
/**
 * @brief Return whether the float rotation track has a key at exactly this position.
 * @param key Key to look for.
 * @return One if it has.
 */
s32 FieldFloatQuaternionTrackBase::has_key_at(float key) const
{
    FloatKeyScanOwner_text_0020D730_20* receiver = static_cast<FloatKeyScanOwner_text_0020D730_20*>((void*)this);
    s16 count = receiver->count38;
    s32 index;

    for (index = 0; index < count; index++)
    {
        if (key == receiver->entries[index].key00)
        {
            return 1;
        }
    }

    return 0;
}

struct Battle21C250Object2Bits43
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 6;
};

struct Battle21C250Object2
{
    u8 unk00[0x4];
    Battle21C250Object* unk04;
    u8 unk08[0x2C];
    float unk34;
    s16 unk38;
    s16 unk3a;
    u8 unk3c[0x7];
    union
    {
    u8 unk43;
    Battle21C250Object2Bits43 unk43_bits;
    };
};

struct Battle21C250Object3
{
    float unk00;
    u8 unk04[0x1C];
};

struct Battle21C250Object
{
    Battle21C250Object3 unk00[1];
};

/**
 * @brief Let the float rotation track use an array of keys that someone else owns.
 * @param self Track.
 * @param key_count Number of keys.
 * @param keys Array of keys.
 */
void bind_float_quaternion_track_keys(Battle21C250Object2* self, u32 key_count, Battle21C250Object* keys)
{
    self->unk43_bits.bit1 = 1;
    self->unk04 = keys;
    self->unk3a = key_count;
    self->unk38 = key_count;
    Battle21C250Object* target = self->unk04;
    self->unk34 = *(float*)((u8*)target + (key_count - 1) * 32) - *(float*)((u8*)target);
}

/**
 * @brief Leave a key of a float rotation track unset.
 * @param key Key.
 * @return The key.
 */
void* func_0021C2A0(void* key)
{
    return key;
}

/**
 * @brief Leave a key of a float rotation track unset.
 * @param key Key.
 * @return The key.
 */
void* func_0021C2B0(void* key)
{
    return key;
}
