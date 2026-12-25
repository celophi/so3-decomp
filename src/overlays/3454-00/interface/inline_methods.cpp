#include "overlays/3454-00/interface/inline_methods.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_object.h"

class LibImageModel;
class LibTransform;

struct Battle261CA0Object;
class Battle261CA0Object2;

// TODO: Lib's destructor is out of line elsewhere but inlined here, so it is only inline in this unit.
/** @brief Destroy the array and release both buffers. */
inline LibLinkNodeArray::~LibLinkNodeArray()
{
    delete[] unk24;
    delete[] unk28;
    delete[] unk2c;
}

/** @brief Destroy the link list. */
FieldDelayedLinkList::~FieldDelayedLinkList()
{
}

/** @brief Update the delayed links, unless the battle is paused. */
void FieldDelayedLinkList::update()
{
    if (g_battle->status->pause_flags == 0)
    {
        ((LibLinkNodeArray*)this)->LibLinkNodeArray::update();
    }
}

/**
 * @brief Report the list kind of the link list.
 * @return Five.
 */
s32 FieldDelayedLinkList::get_default_list_kind()
{
    return 5;
}

/** @brief Destroy the image model. */
BattleMaskedImageModel::~BattleMaskedImageModel()
{
}

/** @brief Update the model, unless a pause flag is set that this model does not ignore. */
void BattleMaskedImageModel::update()
{
    if (has_missing_bits(g_battle->status->pause_flags, pause_mask) == 0)
    {
        LibImageModel::update();
    }
}

/**
 * @brief Report the list kind of the image models.
 * @return Seven.
 */
s32 LibImageModel::get_default_list_kind()
{
    return 7;
}

/**
 * @brief Apply the source blend mode and copy its inherited transform state.
 * @param source Blend transform to copy.
 */
void LibBlendTransform::copy_blend_state(const LibBlendTransform* source)
{
    set_blend_mode(source->blend_mode);
    LibTransform::copy_offset_transform_state(source);
}

/**
 * @brief Get the transform matrix of an image model.
 * @param self Image model.
 * @return The matrix.
 */
void* get_image_model_matrix(void* self)
{
    return (u8*)self + 0x90;
}

/**
 * @brief Get the offset position of an image model.
 * @param self Image model.
 * @return The position.
 */
void* get_image_model_translation(void* self)
{
    return (u8*)self + 0x1D0;
}

/**
 * @brief Get the offset rotation of an image model.
 * @param self Image model.
 * @return The rotation.
 */
void* get_image_model_rotation(void* self)
{
    return (u8*)self + 0x1E0;
}

/**
 * @brief Get the offset scale of an image model.
 * @param self Image model.
 * @return The scale.
 */
void* get_image_model_scale(void* self)
{
    return (u8*)self + 0x1F0;
}

/**
 * @brief Look for the data of a child. Image models have none.
 * @param self Unused.
 * @return Zero.
 */
s32 find_no_child_data(void* self)
{
    return 0;
}

/**
 * @brief Return the image record while an image is set.
 * @return The record, or null.
 */
void* LibImageModel::get_data()
{
    if (image != 0)
    {
        return &record;
    }

    return 0;
}

/** @brief Destroy the image model. */
BattlePausableImageModel::~BattlePausableImageModel()
{
}

/** @brief Update the model, unless the battle is paused. */
void BattlePausableImageModel::update()
{
    if (g_battle->status->pause_flags == 0)
    {
        LibImageModel::update();
    }
}

/** @brief Destroy the emitter. */
BattleMaskedEmitter::~BattleMaskedEmitter()
{
}

/** @brief Update the emitter, unless a pause flag is set that this emitter does not ignore. */
void BattleMaskedEmitter::update()
{
    if (has_missing_bits(g_battle->status->pause_flags, pause_mask) == 0)
    {
        LibParticleEmitter::update();
    }
}

/**
 * @brief Report the list kind of the particle emitters.
 * @return Six.
 */
s32 LibParticleEmitter::get_default_list_kind()
{
    return 6;
}

/** @brief Release the source, then detach and queue the emitter. */
void LibParticleEmitter::destroy()
{
    release_source();
    LibTransformOwner::destroy();
}

/** @brief Destroy the emitter. */
BattlePausableEmitter::~BattlePausableEmitter()
{
}

/** @brief Update the emitter, unless the battle is paused. */
void BattlePausableEmitter::update()
{
    if (g_battle->status->pause_flags == 0)
    {
        LibParticleEmitter::update();
    }
}

/** @brief Destroy the object. */
BattleMatrixTransform::~BattleMatrixTransform()
{
}

/** @brief Do nothing; the arrows have no steps of their own. */
void BattleScrollArrows::update_state()
{
}

/** @brief Draw the container in the bucket it was set up with. */
void BattleCommandList::set_default_draw_bucket()
{
    u8* self = (u8*)this;
    self[0x60] = self[0xA8];
}

/** @brief Destroy the two arrow images. */
BattleScrollArrows::~BattleScrollArrows()
{
}

/** @brief Do nothing when the movement reaches its goal. */
void LibMovementState::on_arrived()
{
}

/**
 * @brief Do nothing; the container has no rows to fill.
 * @param self Unused.
 */
void refresh_no_rows(void* self)
{
}

/**
 * @brief Do nothing; the container has no rows to place.
 * @param self Unused.
 */
void arrange_no_rows(void* self)
{
}

/**
 * @brief Return the floating-point value 0.
 * @param object Receiver or first argument; unused.
 * @return 0.0f.
 */
float func_00261100(void* object)
{
    return 0.0f;
}

/** @brief Destroy the glow burst. */
FieldGlowBurst::~FieldGlowBurst()
{
}

/**
 * @brief Report the list kind of the glow bursts.
 * @return Two.
 */
s32 FieldGlowBurst::get_default_list_kind()
{
    return 2;
}

/**
 * @brief Report the list kind of the camp menu object.
 * @param self Unused.
 * @return Four.
 */
s32 get_camp_list_kind(void* self)
{
    return 4;
}

/** @brief Do nothing; the tooltip frame never changes. */
void LibWidget::update_widget()
{
}

/** @brief Destroy the slot window with its texts, marker and frame. */
BattleCardSlotWindow::~BattleCardSlotWindow()
{
}

/** @brief Destroy the title with its frame, label and number. */
BattleResultHeading::~BattleResultHeading()
{
}

/** @brief Destroy the row with its frame, label and text. */
BattleResultLine::~BattleResultLine()
{
}

/** @brief Destroy the total with its frame, label and number. */
BattleResultNumber::~BattleResultNumber()
{
}

struct Battle261730Object
{
    s32 unk00;
};

/**
 * @brief Destroy the result window.
 * @param self Result window, may be null.
 * @param delete_flag Above zero to free the memory as well.
 * @return The result window.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* destroy_result_window(Battle261730Object* self, s16 delete_flag)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15E1B0;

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

        if (delete_flag > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

/**
 * @brief Report the list kind of the result window.
 * @param self Unused.
 * @return Four.
 */
s32 get_result_window_list_kind(void* self)
{
    return 4;
}

/** @brief Destroy the bonus label with its text and number. */
BattleClass15E260::~BattleClass15E260()
{
}

// TODO: this one only matches with these settings; I haven't worked out what the original did.
#pragma push
#pragma inline_depth(7)
/** @brief Destroy the scene. */
BattleScene::~BattleScene()
{
}
#pragma pop

/**
 * @brief Create an object of kind 0x11; the base scene ignores the shape and data.
 * @param shape Emitter shape.
 * @param data Shape data.
 * @return The new object, or null.
 */
void* LibScene::create_emitter(u8 shape, void* data)
{
    return create_object(0x11);
}

/** @brief Destroy the model. */
BattleClass15E490::~BattleClass15E490()
{
}

/** @brief Destroy the model. */
BattleTexturedModel::~BattleTexturedModel()
{
}

struct Battle261B20Object
{
    s32 unk00;
    u8 unk04[0xCC];
    s32 unkd0;
};

/** @brief Destroy the word popups. */
BattleClass15E690::~BattleClass15E690()
{
}

/** @brief Draw in bucket 6. */
void BattleClass15E690::set_default_draw_bucket()
{
    draw_bucket = 6;
}

/** @brief Draw in bucket 10. */
void BattleBonusAnnouncement::set_default_draw_bucket()
{
    draw_bucket = 10;
}

struct Battle261BD0Object
{
    s32 unk00;
    u8 unk04[0xCC];
    s32 unkd0;
};

/** @brief Destroy the banner. */
BattleEncounterBanner::~BattleEncounterBanner()
{
}

/** @brief Draw in bucket 9. */
void BattleEncounterBanner::set_default_draw_bucket()
{
    draw_bucket = 9;
}

struct Battle261C70Object
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    float unk0c;
};

/**
 * @brief Get the point at the origin. It lives on the stack, so the caller has to copy it at once.
 * @return The point.
 */
void* get_origin_point()
{
    Battle261C70Object point;
    point.unk0c = 1.0f;
    point.unk00 = 0;
    point.unk04 = 0;
    point.unk08 = 0;
    return &point;
}

struct Battle261CA0Object3
{
    s32 unk00;
    u8 unk04[0x3C];
    Battle261CA0Object2* unk40;
    Battle261CA0Object* unk44;
};

struct Battle261CA0Object
{
    u8 unk00[0x96];
    s8 unk96;
    u8 unk97[0x91];
    s32 unk128;
};

class Battle261CA0Object2
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

/**
 * @brief Destroy the battle camera: switch the screen filter off and delete the camera object it owns.
 * @param self Battle camera, may be null.
 * @param delete_flag Above zero to free the memory as well.
 * @return The battle camera.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* destroy_battle_camera(Battle261CA0Object3* self, s16 delete_flag)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15E860;

        if (self != 0)
        {
            self->unk00 = (s32)D_15E840;
            Battle261CA0Object* filter = self->unk44;

            if (filter != 0)
            {
                filter->unk96 = 0;
                filter->unk128 = 0;
                g_renderer_extra_enabled = 0;
            }

            Battle261CA0Object2* camera = self->unk40;

            if (camera != 0)
            {
                camera->func_slot10();
                self->unk40 = 0;
            }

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

        if (delete_flag > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

/** @brief Draw in the bucket chosen when the fade was started. */
void BattleScreenFade::set_default_draw_bucket()
{
    draw_bucket = draw_bucket_index;
}

/**
 * @brief Report the list kind of the fade.
 * @return Four.
 */
s32 BattleScreenFade::get_default_list_kind()
{
    return 4;
}

struct Battle261DA0Object
{
    s32 unk00;
    u8 unk04[0xCC];
    s32 unkd0;
};

/** @brief Destroy the damage numbers. */
BattleDamageNumbers::~BattleDamageNumbers()
{
}

/** @brief Draw in bucket 6. */
void BattleDamageNumbers::set_default_draw_bucket()
{
    draw_bucket = 6;
}

/** @brief Destroy the file loader. */
BattleEndFileLoader::~BattleEndFileLoader()
{
}

/**
 * @brief Report the list kind of the background decompressor.
 * @param self Unused.
 * @return Twelve.
 */
s32 get_decompressor_list_kind(void* self)
{
    return 12;
}

/** @brief Destroy the request. */
FieldLinkFastForwardRequest::~FieldLinkFastForwardRequest()
{
}

/**
 * @brief Report the list kind of the fast forward request.
 * @return Five.
 */
s32 FieldLinkFastForwardRequest::get_default_list_kind()
{
    return 5;
}

/**
 * @brief Do nothing; the ghost trail's shape does not need this step.
 * @param self Unused.
 */
void func_00261F80(void* self)
{
}

/**
 * @brief Answer yes for the ghost trail's shape.
 * @param self Unused.
 * @return One.
 */
s32 func_00261F90(void* self)
{
    return 1;
}

/**
 * @brief Report the kind of the model entry that shapes a ghost trail.
 * @param self Unused.
 * @return One.
 */
s32 get_ghost_trail_entry_kind(void* self)
{
    return 1;
}

/**
 * @brief Report the list kind of the ghost trail.
 * @param self Unused.
 * @return Five.
 */
s32 get_ghost_trail_list_kind(void* self)
{
    return 5;
}

struct Battle261FC0Object
{
    s32 unk00;
    u8 unk04[0xCC];
    s32 unkd0;
};

/** @brief Destroy the direction arrows. */
BattleDirectionArrows::~BattleDirectionArrows()
{
}

/** @brief Draw in bucket 9. */
void BattleDirectionArrows::set_default_draw_bucket()
{
    draw_bucket = 9;
}

struct Battle262060Object
{
    s32 unk00;
    u8 unk04[0xCC];
    s32 unkd0;
};

/** @brief Destroy the target cursor. */
BattleTargetCursor::~BattleTargetCursor()
{
}

/** @brief Draw in bucket 6. */
void BattleTargetCursor::set_default_draw_bucket()
{
    draw_bucket = 6;
}

struct Battle262100Object
{
    s32 unk00;
    u8 unk04[0xCC];
    s32 unkd0;
};

/** @brief Destroy the actor marker. */
BattleActorMarker::~BattleActorMarker()
{
}

/** @brief Draw in bucket 9. */
void BattleActorMarker::set_default_draw_bucket()
{
    draw_bucket = 9;
}

/** @brief Draw in bucket 7. */
void BattleTechniqueName::set_default_draw_bucket()
{
    draw_bucket = 7;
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

// TODO: this one only matches with these settings; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Evaluate the track at a key without wrapping or extrapolating, and cache the value and its change per frame.
 * @param key Evaluation key.
 * @return Evaluated vector; the last key's value at or past the last key.
 */
FieldVec4A LibVectorCurveTrack::sample_once(float key)
{
    FieldVec4B result;

    if (!key_array)
    {
        return FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    }

    if (state.key_count == 1)
    {
        return *reinterpret_cast<FieldVec4A*>(&static_cast<LibVectorCurveTrackKey*>(key_array)[0].value);
    }

    if (!(key < key_at(state.key_count - 1)))
    {
        state.cycle_count = 1;
        state.search_index = 0;
        return *reinterpret_cast<FieldVec4A*>(&static_cast<LibVectorCurveTrackKey*>(key_array)[state.key_count - 1].value);
    }

    state.cycle_count = 0;

    while (state.search_index > 0 && key < key_at(state.search_index))
    {
        state.search_index--;
    }

    if (state.search_index < 0)
    {
        state.search_index = 0;
    }

    while (state.search_index + 1 < state.key_count && !(key < key_at(state.search_index + 1)))
    {
        state.search_index++;
    }

    if (state.search_index >= state.key_count - 1)
    {
        state.search_index = state.key_count - 2;
    }

    if (state.segment_lower != state.search_index)
    {
        state.segment_lower = state.search_index;
        LibVectorCurveTrackKey* first = static_cast<LibVectorCurveTrackKey*>(key_array) + state.search_index;
        LibVectorCurveTrackKey* second = static_cast<LibVectorCurveTrackKey*>(key_array) + (state.search_index + 1);
        curve_segment.set_endpoints(first->value.w, second->value.w, reinterpret_cast<const FieldVec4A*>(&first->value),
                                    reinterpret_cast<const FieldVec4A*>(&first->out_tangent), reinterpret_cast<const FieldVec4A*>(&second->value),
                                    reinterpret_cast<const FieldVec4A*>(&second->in_tangent));
    }

    result = curve_segment.interpolate(key);
    value_rate = vector_scaled(g_inverse_frame_ticks, vector_difference(result, last_value));
    last_value = result;
    return *reinterpret_cast<FieldVec4A*>(&result);
}
#pragma pop

struct BattleResetFields69020
{
    u8 pad00[0x40];
    u32 value40;
    u32 pad44;
    s16 value48;
    s16 pad4A;
    s16 value4C;
    s16 value4E;
    s16 value50;
};

/**
 * @brief Empty a trail: no points and no first or last index.
 * @param self Trail to reset.
 */
void reset_trail_state(BattleResetFields69020* self)
{
    self->value48 = 0;
    self->value4C = -1;
    self->value40 = 0;
    self->value4E = -1;
    self->value50 = -1;
}

// TODO: this one only matches with these settings; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
#pragma inline_bottom_up on
/**
 * @brief Take a free track from a pool.
 * @param pool Pool to take from; may be null.
 * @return The track with its state reset, or null when there is no pool or every slot is used.
 */
LibPooledVectorCurveTrack* vector_curve_track_pool_allocate(LibTrackPool<LibPooledVectorCurveTrack>* pool)
{
    if (pool == 0)
    {
        return 0;
    }

    return pool->allocate();
}
#pragma pop
