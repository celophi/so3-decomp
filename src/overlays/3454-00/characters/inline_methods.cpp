#include "overlays/3454-00/characters/inline_methods.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_emitters.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_flight.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/battle_stage.h"
#include "overlays/3454-00/characters/item_ball.h"
#include "overlays/3454-00/characters/rock_emitter.h"
#include "overlays/3454-00/magic/item_effect_base.h"

class BattleActor;

class BattleEnemyActor;
class BattlePlayerActor;
struct ConstantByteSetterOwnertext_002AF470;
struct ObjectPointer04;

class Battle2B0950Object2;
struct Battle2B0C90Object;
struct Battle3776F0Object2;

extern u8 D_15F5A0[];

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
#pragma inline_bottom_up on
/**
 * @brief Copy the position and keep its change from the previous position.
 * @param value New position.
 */
void LibAnimationTarget::copy_translation(const LibVector4* value)
{
    LibVector4* previous = &translation;

    if (has_translation)
    {
        translation_delta.x = value->x - previous->x;
        translation_delta.y = value->y - previous->y;
        translation_delta.z = value->z - previous->z;
    }
    else
    {
        has_translation = 1;
    }

    transform_dirty = 1;
    copy_vector(&translation, value);
}
#pragma pop

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
#pragma inline_bottom_up on
/**
 * @brief Copy the position and keep its change from the previous position.
 * @param value New position.
 */
void LibAnimationTarget::set_translation_vector(const LibVector4* value)
{
    LibVector4* previous = &translation;

    if (has_translation)
    {
        translation_delta.x = value->x - previous->x;
        translation_delta.y = value->y - previous->y;
        translation_delta.z = value->z - previous->z;
    }
    else
    {
        has_translation = 1;
    }

    transform_dirty = 1;
    copy_vector(&translation, value);
}
#pragma pop

/**
 * @brief Set the position and keep its change from the previous position.
 * @param x First component.
 * @param y Second component.
 * @param z Third component.
 */
void LibAnimationTarget::set_translation(float x, float y, float z)
{
    LibVector4* previous = &translation;

    if (has_translation)
    {
        translation_delta.x = x - previous->x;
        translation_delta.y = y - previous->y;
        translation_delta.z = z - previous->z;
    }
    else
    {
        has_translation = 1;
    }

    transform_dirty = 1;
    translation.x = x;
    translation.y = y;
    translation.z = z;
    translation.w = 1.0f;
}

/**
 * @brief Multiply two quaternions.
 * @param first Left factor.
 * @param second Right factor.
 * @return first * second.
 */
static inline FieldVec4B quaternion_product(const FieldVec4B& first, const FieldVec4B& second)
{
    FieldVec4B result;
    result.x = first.w * second.x + second.w * first.x + first.y * second.z - first.z * second.y;
    result.y = first.w * second.y + second.w * first.y + first.z * second.x - first.x * second.z;
    result.z = first.w * second.z + second.w * first.z + first.x * second.y - first.y * second.x;
    result.w = first.w * second.w - first.x * second.x - first.y * second.y - first.z * second.z;
    return result;
}

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
#pragma inline_bottom_up on
/**
 * @brief Copy the rotation and keep the rotation from the previous one.
 * @param value New rotation quaternion.
 */
void LibAnimationTarget::copy_orientation(const LibVector4* value)
{
    LibVector4* previous = &orientation;

    if (has_orientation)
    {
        orientation_delta =
            quaternion_product(lib_quaternion_inverse(*reinterpret_cast<const FieldVec4B*>(previous)), *reinterpret_cast<const FieldVec4B*>(value));
    }
    else
    {
        has_orientation = 1;
    }

    transform_dirty = 1;
    copy_vector(&orientation, value);
}
#pragma pop

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
#pragma inline_bottom_up on
/**
 * @brief Copy the rotation and keep the rotation from the previous one.
 * @param value New rotation quaternion.
 */
void LibAnimationTarget::set_orientation(const LibVector4* value)
{
    LibVector4* previous = &orientation;

    if (has_orientation)
    {
        orientation_delta =
            quaternion_product(lib_quaternion_inverse(*reinterpret_cast<const FieldVec4B*>(previous)), *reinterpret_cast<const FieldVec4B*>(value));
    }
    else
    {
        has_orientation = 1;
    }

    transform_dirty = 1;
    copy_vector(&orientation, value);
}
#pragma pop

// TODO: this one only matches with these pragmas; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
#pragma inline_bottom_up on
/**
 * @brief Set the rotation and keep the rotation from the previous one.
 * @param x First component.
 * @param y Second component.
 * @param z Third component.
 * @param w Fourth component.
 */
void LibAnimationTarget::set_orientation_components(float x, float y, float z, float w)
{
    LibVector4* previous = &orientation;

    if (has_orientation)
    {
        orientation_delta = quaternion_product(lib_quaternion_inverse(*reinterpret_cast<const FieldVec4B*>(previous)), FieldVec4B(x, y, z, w));
    }
    else
    {
        has_orientation = 1;
    }

    transform_dirty = 1;
    orientation.x = x;
    orientation.y = y;
    orientation.z = z;
    orientation.w = w;
}
#pragma pop

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
#pragma inline_bottom_up on
/**
 * @brief Copy the scale and keep its change from the previous scale.
 * @param value New scale.
 */
void LibAnimationTarget::copy_scale(const LibVector4* value)
{
    LibVector4* previous = &scale;

    if (has_scale)
    {
        scale_delta.x = value->x - previous->x;
        scale_delta.y = value->y - previous->y;
        scale_delta.z = value->z - previous->z;
    }
    else
    {
        has_scale = 1;
    }

    transform_dirty = 1;
    copy_vector(&scale, value);
}
#pragma pop

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
#pragma inline_bottom_up on
/**
 * @brief Copy the scale and keep its change from the previous scale.
 * @param value New scale.
 */
void LibAnimationTarget::set_scale_vector(const LibVector4* value)
{
    LibVector4* previous = &scale;

    if (has_scale)
    {
        scale_delta.x = value->x - previous->x;
        scale_delta.y = value->y - previous->y;
        scale_delta.z = value->z - previous->z;
    }
    else
    {
        has_scale = 1;
    }

    transform_dirty = 1;
    copy_vector(&scale, value);
}
#pragma pop

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
#pragma inline_bottom_up on
/**
 * @brief Set the scale's xyz and keep its change from the previous scale.
 * @param x First component.
 * @param y Second component.
 * @param z Third component.
 */
void LibAnimationTarget::set_scale(float x, float y, float z)
{
    LibVector4* previous = &scale;

    if (has_scale)
    {
        scale_delta.x = x - previous->x;
        scale_delta.y = y - previous->y;
        scale_delta.z = z - previous->z;
    }
    else
    {
        has_scale = 1;
    }

    transform_dirty = 1;
    scale.x = x;
    scale.y = y;
    scale.z = z;
}
#pragma pop

/** @brief Nothing to update in every frame. */
void BattlePooledEffect::update()
{
}

/**
 * @brief Return the kind of update list these effects belong to.
 * @return Always 4.
 */
s32 BattlePooledEffect::get_default_list_kind()
{
    return 4;
}

/** @brief Count the live cells of the image model. */
void BattleImageModelOwner::count_live_cells()
{
    ObjectPointer04* self = (ObjectPointer04*)this;
    count_live_image_cells(self->unk04);
}

/**
 * @brief Test whether the image model still has a live cell.
 * @param self Part of an effect that owns the image model.
 */
void func_002B08C0(ObjectPointer04* self)
{
    has_live_image_cell(self->unk04);
}

/** @brief Empty hook of the model effects. */
void BattleEffectOwner::on_no_hit()
{
}

/** @brief Set one flag of a model effect. */
void BattleEffectOwner::on_hit_object()
{
    ConstantByteSetterOwnertext_002AF470* self = (ConstantByteSetterOwnertext_002AF470*)this;
    self->unk10d = 0x1;
}

/** @brief Set one flag of a model effect. */
void BattleEffectOwner::on_hit_ground()
{
    ConstantByteSetterOwnertext_002AF470* self = (ConstantByteSetterOwnertext_002AF470*)this;
    self->unk10d = 0x1;
}

/** @brief Set one flag of a model effect. */
void BattleEffectOwner::on_leave_field()
{
    ConstantByteSetterOwnertext_002AF470* self = (ConstantByteSetterOwnertext_002AF470*)this;
    self->unk10d = 0x1;
}

/**
 * @brief Always answer yes.
 * @param self Object to test.
 * @return Always 1.
 */
s32 func_002B0920(void* self)
{
    return 1;
}

struct N57Word14And178
{
    u8 unk00[0x14];
    u32 unk14;
    u8 unk18[0x160];
    u32 unk178;
};

/**
 * @brief Copy one stored word of an effect into another.
 * @param self Effect to change.
 */
void func_002B0930(N57Word14And178* self)
{
    self->unk14 = self->unk178;
}

/** @brief Empty hook of the effect owners. */
void BattleFlightState::update_homing()
{
}

class Battle2B0950Object2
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

    virtual void func_slot80();

    virtual void func_slot84();

    virtual void func_slot88();

    virtual void func_slot8C();

    virtual void func_slot90();

    virtual void func_slot94();

    virtual void func_slot98();

    virtual void func_slot9C();

    virtual void func_slotA0();

    virtual void func_slotA4();

    virtual void func_slotA8();

    virtual void func_slotAC();

    virtual void func_slotB0();

    virtual void func_slotB4();

    virtual void func_slotB8();

    virtual void func_slotBC();

    virtual void func_slotC0();

    virtual void func_slotC4();

    virtual void func_slotC8();

    virtual void func_slotCC();

    virtual void func_slotD0();

    virtual void func_slotD4();

    virtual void func_slotD8();

    virtual void func_slotDC();

    virtual void func_slotE0();

    virtual void func_slotE4();

    virtual void func_slotE8();

    virtual void func_slotEC();

    virtual void func_slotF0();

    virtual void func_slotF4();

    virtual void func_slotF8();

    virtual void func_slotFC();
};

void BattleTimedSparkEmitter::emit()
{
    ((Battle2B0950Object2*)model)->func_slotFC();
}

bool BattleTimedSparkEmitter::has_finished()
{
    return !has_live_cells();
}

/**
 * @brief Emit once per interval, and end when the lifetime is over or the battle ends.
 *
 * Once it has ended, the emitter is released as soon as it is empty.
 */
void BattleTimedEmitter::update()
{
    u8 pause_mask = this->pause_mask;
    BattleStatus* status = g_battle->status;

    if (!has_missing_bits(status->pause_flags, pause_mask))
    {
        if (is_ending == 0)
        {
            if (status->phase <= 4)
            {
                float interval_left = interval_timer - g_frame_ticks;
                interval_timer = interval_left;

                if (interval_left <= 0.0f)
                {
                    interval_timer = interval_left + interval;
                    emit();
                }

                if (!(lifetime < 0.0f))
                {
                    float age_now = age + g_frame_ticks;
                    age = age_now;

                    if (!(age_now < lifetime))
                    {
                        is_ending = 1;
                    }
                }
            }
            else
            {
                is_ending = 1;
            }
        }
        else if (has_finished())
        {
            release();
        }
    }
}

struct SmallConditionalInput04
{
    u8 unk00[4];
    float unk04;
};

/**
 * @brief Test whether a point is below a flat ground at height zero.
 * @param self Object the ground belongs to.
 * @param position Point to test.
 * @param height_out Receives the height of the ground.
 * @param friction_out Receives the friction of the ground.
 * @return 1 if it is, otherwise 0.
 */
s32 sample_flat_ground(void* self, const void* position, float* height_out, float* friction_out)
{
    const SmallConditionalInput04* point = (const SmallConditionalInput04*)position;

    if (!(point->unk04 <= 0.0f))
    {
        *height_out = 0.0f;
        *friction_out = 0.05f;
        return 1;
    }

    return 0;
}

struct FieldVtableB5CE0
{
    const void* vtable;
};

struct FieldVtableB5D80
{
    const void* vtable;
};

/**
 * @brief Destroy a list object that has nothing of its own to free.
 * @param receiver Object to destroy.
 * @param free_memory Positive to free the memory.
 * @return The object.
 */
void* func_002B0BD0(void* receiver, s16 free_memory)
{
    FieldVtableB5D80* self = (FieldVtableB5D80*)receiver;

    if (receiver != 0)
    {
        self->vtable = D_15EF50;

        if (receiver != 0)
        {
            self->vtable = D_15BE60;
            lib_object_detach_owner(receiver);

            if (receiver != 0)
            {
                self->vtable = D_15BE50;

                if (receiver != 0)
                {
                    self->vtable = D_15BE40;
                }
            }
        }

        if (free_memory > 0)
        {
            operator delete(receiver);
        }
    }

    return receiver;
}

struct Battle2B0C90Object2
{
    u8 unk00[0x194];
    Battle2B0C90Object* unk194;
    u8 unk198[0x4C];
    float unk1e4;
};

struct Battle2B0C90Object3
{
    u8 unk00[0x4];
    float unk04;
};

struct Battle2B0C90Object
{
    u8 unk00[0x255];
    u8 unk255;
};

struct Battle2B0C90Object4
{
    float unk00;
};

struct Battle2B0C90Object5
{
    s32 unk00;
};

/**
 * @brief Test whether a point is below the ground of a height grid.
 * @param self Object that owns the grid.
 * @param position Point to test.
 * @param height_out Receives the height of the ground.
 * @param friction_out Receives the friction of the ground.
 * @return 1 if it is, otherwise 0.
 */
s32 sample_grid_ground(Battle2B0C90Object2* self, Battle2B0C90Object3* position, Battle2B0C90Object4* height_out, Battle2B0C90Object5* friction_out)
{
    bool is_valid;

    if (!(self->unk1e4 <= position->unk04))
    {
        return 0;
    }

    Battle2B0C90Object* grid = self->unk194;
    float height = 0.0f;

    if (grid == 0)
    {
        is_valid = 0;
    }
    else
    {
        height = lib_height_grid_sample((LibHeightGridTransform*)grid, (LibVector4*)position);

        if (grid->unk255 == 0)
        {
            is_valid = 1;
        }
        else
        {
            is_valid = 0;
        }
    }

    if (is_valid && height < position->unk04)
    {
        height_out->unk00 = height;
        friction_out->unk00 = 0x3EC7AE14;
        return 1;
    }

    return 0;
}

struct FieldWord14And338
{
    u8 unk00[0x14];
    u32 unk14;
    u8 unk18[0x320];
    u32 unk338;
};

/**
 * @brief Copy one stored word of an effect into another.
 * @param self Effect to change.
 */
void func_002B0D70(FieldWord14And338* self)
{
    self->unk14 = self->unk338;
}

/** @brief Destroy the field; its members free themselves. */
BattleRockyField::~BattleRockyField()
{
}

/** @brief Set one value of a screen filter to 8. */
void BattleNoiseFilter::set_default_draw_bucket()
{
    ConstantByteSetterOwnertext_002AF470* self = (ConstantByteSetterOwnertext_002AF470*)this;
    self->unk60 = 0x8;
}

// TODO: only matches with this inline depth; I haven't worked out what the original did.
#pragma push
#pragma inline_depth(1)
#pragma auto_inline on
/** @brief Free the owned array and leave the global table of these effects. */
BattleAttackBall::~BattleAttackBall()
{
    if (shape_buffer != 0)
    {
        delete[] shape_buffer;
        shape_buffer = 0;
    }

    unregister_ball(this);
}

/** @brief Destroy the ball; its bases free everything. */
BattleItemBall::~BattleItemBall()
{
}

/** @brief Destroy the rock; its bases free everything. */
BattleFallingRock::~BattleFallingRock()
{
}
#pragma pop

/**
 * @brief Hand the colors of an item to the parts of an item effect.
 * @param receiver Effect to change.
 * @param color Color value that is passed on.
 * @param source Second value that is passed on.
 * @param unused Not used.
 */
void func_002B0EF0(u8* receiver, void* color, void* source, void* unused)
{
    u8* adjusted = receiver;

    if (adjusted != 0)
    {
        adjusted = adjusted + 0x290;
    }

    set_item_effect_colors(receiver + 0x460, (Battle3776F0Object2*)adjusted, (u32)color, source, 1);
}

/** @brief Set one value of a filter or an effect to 8. */
void BattleFrameFilter::set_default_draw_bucket()
{
    ConstantByteSetterOwnertext_002AF470* self = (ConstantByteSetterOwnertext_002AF470*)this;
    self->unk60 = 0x8;
}

/**
 * @brief Set one of the two flags that let the effect of a dying boss end.
 * @param self Effect to change.
 */
void func_002B0F40(ConstantByteSetterOwnertext_002AF470* self)
{
    self->unk4a3 = 0x1;
}

struct Battle2B0F50Object
{
    s32 unk00;
};

/**
 * @brief Destroy a list object that has nothing of its own to free.
 * @param self Object to destroy.
 * @param free_memory Positive to free the memory.
 * @return The object.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_002B0F50(Battle2B0F50Object* self, s16 free_memory)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15F5A0;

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

        if (free_memory > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

/**
 * @brief Set one flag of a model object.
 * @param self Object to change.
 */
void func_002B0FE0(ConstantByteSetterOwnertext_002AF470* self)
{
    self->unk04 = 0x1;
}

/**
 * @brief Destroy a list object that has nothing of its own to free.
 * @param receiver Object to destroy.
 * @param free_memory Positive to free the memory.
 * @return The object.
 */
void* func_002B0FF0(void* receiver, s16 free_memory)
{
    FieldVtableB5D80* self = (FieldVtableB5D80*)receiver;

    if (receiver != 0)
    {
        self->vtable = D_15F640;

        if (receiver != 0)
        {
            self->vtable = D_15BE60;
            lib_object_detach_owner(receiver);

            if (receiver != 0)
            {
                self->vtable = D_15BE50;

                if (receiver != 0)
                {
                    self->vtable = D_15BE40;
                }
            }
        }

        if (free_memory > 0)
        {
            operator delete(receiver);
        }
    }

    return receiver;
}

/**
 * @brief Return one stored number of the object.
 * @param self Object to read.
 * @return The number.
 */
s16 func_002B1080(const void* self)
{
    const HalfwordGetterOwnertext_002AF470* receiver = (const HalfwordGetterOwnertext_002AF470*)self;
    return receiver->unk18;
}

/** @brief Most characters have no effect that follows their ability. */
void BattlePlayerActor::func_slot30(void*)
{
}

/**
 * @brief Return the first flags of the item a character uses.
 * @param self Character to read.
 * @return Flags of the item.
 */
u32 get_player_used_item_flags(const BattlePlayerActor* self)
{
    return self->used_item_flags;
}

/**
 * @brief Return the second flags of the item a character uses.
 * @param self Character to read.
 * @return Flags of the item.
 */
u32 get_player_used_item_flags2(const BattlePlayerActor* self)
{
    return self->used_item_flags2;
}

/**
 * @brief Return the special effects of a character's running chain.
 * @param self Character to read.
 * @return One bit for each effect.
 */
u32 get_player_chain_flags(const BattlePlayerActor* self)
{
    return self->chain_flags;
}

/**
 * @brief Return the ability a character uses.
 * @param self Character to read.
 * @return Ability number.
 */
u8 get_player_active_ability(const BattlePlayerActor* self)
{
    return self->ability;
}

/**
 * @brief Return whether an ability of the character has something placed on the field.
 * @param self Character to test.
 * @return Nonzero if it has.
 */
u8 func_002B10E0(const BattlePlayerActor* self)
{
    return self->unkcda;
}

/**
 * @brief Return whether a character's ability is running.
 * @param self Character to test.
 * @return Nonzero if it is.
 */
u8 is_player_ability_active(const BattlePlayerActor* self)
{
    return self->ability_active;
}

/**
 * @brief Return how many attacks a character has chained.
 * @param self Character to read.
 * @return Number of attacks.
 */
u8 get_player_chain_count(const BattlePlayerActor* self)
{
    return self->chain_count;
}

/**
 * @brief Always answer 0; no actor has another answer.
 * @param self Actor to read.
 * @return Always 0.
 */
s32 func_002B1110(BattlePlayerActor* self)
{
    return 0;
}

/**
 * @brief Members of the party carry no items to drop.
 * @return Always 0.
 */
s32 BattleActor::get_drop_item(s32)
{
    BattlePlayerActor* self = (BattlePlayerActor*)this;
    return 0;
}

/**
 * @brief Members of the party have no chance to drop an item.
 * @return Always 0.
 */
s32 BattleActor::get_drop_chance(s32)
{
    BattlePlayerActor* self = (BattlePlayerActor*)this;
    return 0;
}

/**
 * @brief Enemies have no effect that follows an ability.
 * @param self Enemy.
 */
void func_002B1140(BattleEnemyActor* self)
{
}

/**
 * @brief Enemies never add an extra attack to a hit.
 * @param self Attacker.
 * @return Always 0.
 */
s32 func_002B1150(BattleEnemyActor* self)
{
    return 0;
}

/**
 * @brief Enemies never answer a hit with an extra attack.
 * @param self Enemy that was hit.
 * @return Always 0.
 */
s32 func_002B1160(BattleEnemyActor* self)
{
    return 0;
}

/**
 * @brief Return whether an enemy gives no experience and money.
 * @param self Enemy to test.
 * @return Nonzero if it gives none.
 */
u8 is_enemy_reward_withheld(const BattleEnemyActor* self)
{
    return self->withholds_reward;
}

/**
 * @brief Decode the money an enemy gives.
 * @return Amount of money.
 */
s32 BattleEnemyActor::get_money()
{
    s32 mask = encoding_key & 0x83410F5C;
    return encoded_money ^ mask;
}

/**
 * @brief Enemies use no items, so there are no item flags.
 * @return Always 0.
 */
s32 BattleActor::get_used_item_flags()
{
    BattleEnemyActor* self = (BattleEnemyActor*)this;
    return 0;
}

/**
 * @brief Enemies use no items, so there are no second item flags.
 * @return Always 0.
 */
s32 BattleActor::get_used_item_flags2()
{
    BattleEnemyActor* self = (BattleEnemyActor*)this;
    return 0;
}

/**
 * @brief Enemies were never controlled by a player.
 * @return Always 0.
 */
s32 BattleActor::was_player_controlled()
{
    BattleEnemyActor* self = (BattleEnemyActor*)this;
    return 0;
}

/**
 * @brief Enemies have no tactical skills.
 * @return Always 0.
 */
s32 BattleActor::has_tactical_skill()
{
    BattleEnemyActor* self = (BattleEnemyActor*)this;
    return 0;
}

/**
 * @brief Enemies chain no attacks.
 * @return Always 0.
 */
s32 BattleActor::get_chain_count()
{
    BattleEnemyActor* self = (BattleEnemyActor*)this;
    return 0;
}

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
#pragma inline_bottom_up on
/**
 * @brief Take a free track from a pool.
 * @param pool Pool to take from; may be null.
 * @return The track with its state reset, or null when there is no pool or every slot is used.
 */
LibPooledSlerpQuaternionTrack* slerp_quaternion_track_pool_allocate(LibTrackPool<LibPooledSlerpQuaternionTrack>* pool)
{
    if (pool == 0)
    {
        return 0;
    }

    return pool->allocate();
}
#pragma pop

struct FieldListResult
{
    u32 unk00;
    s32 count;
    u64* values;
};

struct FieldListReceiver
{
    virtual void slot00() = 0;

    virtual void slot04() = 0;

    virtual void slot08() = 0;

    virtual void slot0C() = 0;

    virtual void slot10() = 0;

    virtual void slot14() = 0;

    virtual void slot18() = 0;

    virtual void slot1C() = 0;

    virtual void slot20() = 0;

    virtual void slot24() = 0;

    virtual FieldListResult* getList() = 0;
};

/**
 * @brief Return whether an image model still has a live cell.
 * @param model Image model to read.
 * @return 1 if it has, otherwise 0.
 */
s32 has_live_image_cell(void* model)
{
    FieldListReceiver* source = (FieldListReceiver*)model;
    FieldListResult* mask = source->getList();

    if (mask != 0)
    {
        s32 count = mask->count;
        u64* words = mask->values;
        s32 i = 0;

        while (i < count)
        {
            if (*words != 0)
            {
                return 1;
            }

            i++;
            words++;
        }
    }

    return 0;
}

struct FieldBitsetResult
{
    s32 count;
    u32 unk04;
    u64* words;
};

/**
 * @brief Count the live cells of an image model.
 * @param model Image model to read.
 * @return Number of cells.
 */
s32 count_live_image_cells(void* model)
{
    FieldListReceiver* source = (FieldListReceiver*)model;
    FieldBitsetResult* mask = (FieldBitsetResult*)source->getList();

    if (mask == 0)
    {
        return 0;
    }

    s32 count = mask->count;
    s32 set_count = 0;
    u32 index = 0;

    while ((s32)index < count)
    {
        if ((mask->words[index >> 6] >> (index & 0x3F)) & 1)
        {
            set_count++;
        }

        index++;
    }

    return set_count;
}

class Battle2B1410Object
{
public:
    virtual float func_slot08(s32 value0, s32 value1);
};

/**
 * @brief Test whether a particle is below the ground.
 *
 * The place is only tested at age zero. Every later call answers yes.
 *
 * @param self Object the test belongs to.
 * @param matrix Matrix of the particle.
 * @param position Position of the particle.
 * @param age Second input of the test.
 * @return Nonzero if it is below the ground.
 *
 * TODO: My guess is that the number that switches the test off is the particle's age.
 */
s32 func_002B1410(s32 self, s32 matrix, s32 position, float age)
{
    FieldVec4A registers[7];
    FieldVec4A world_position;
    s32 is_below;

    if (age == 0.0f)
    {
        vu0_save_particle_registers(registers);
        vu0_apply_matrix((void*)matrix, (void*)position, &world_position);

        if (!(g_ground_top <= world_position.y))
        {
            is_below = 0;
        }
        else
        {
            is_below = (D_1B64A4->func_slot08((s32)&world_position, 0) < world_position.y) & 0xFF;
        }

        vu0_restore_particle_registers(registers);
        return is_below;
    }

    return 1;
}
