#include "include_asm.h"
#include "overlays/1067-00/text_001FF260.h"
#include "overlays/1067-00/text_00207AF0.h"
#include "overlays/1067-00/text_0021FB80.h"
#include "overlays/1067-00/text_001E6C50.h"
#include "overlays/lib/animation.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/1067-00/text_0028E530.h"
#include "overlays/1067-00/text_00200710.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/quaternion_inlines.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/lib/vector_inlines.h"
#include "vu0.h"

typedef unsigned __int128 FieldLocalQword;

extern "C" s32 func_0022A160(void*);

extern u8 D_3013A0[];
extern u8 D_3014A0[];



extern "C" void func_001FF7F0(class FieldClass150D00*, u32);

extern "C" void func_001FF5A0(FieldFlaggedPointerA0* object, s32 key, u32 option);

union FieldLocalVector4
{
    u32 words[4];
    FieldLocalQword packed;
};


extern "C" bool func_00227280(FieldState3BA*);

struct FieldSlot { u8 pad[0x20]; FieldLocalQword unk20; };
struct FieldState704 { u8 pad[0x704]; u32 unk704; };
struct FieldState79C { u8 pad[0x79C]; u8 unk79c; };
struct FieldState794 { u8 pad[0x794]; u8 unk794; };
struct FieldState570 { u8 pad[0x570]; u8 unk570; };
struct FieldNested634 { u8 pad[0x634]; u32 unk634; };
struct FieldOuter870 { u8 pad[0x838]; FieldNested634* unk838; u8 pad83c[0x34]; void* unk870; };
struct FieldFlagTarget { u8 pad[0x6A]; u16 flags; };
struct FieldItem10 {
    FieldFlagTarget* target;
    u8 pad04[8];
    u8 unk0_1 : 2;
    u8 unk2 : 1;
    u8 unk3_7 : 5;
    u8 pad0d[3];
};
struct FieldListAC { u8 pad[0xA4]; FieldItem10* items; s32 count; };
struct FieldStateAD { u8 pad[0xA0]; void* unka0; u8 pad_a4[9]; u8 unkad_0 : 1; u8 unkad_rest : 7; };
struct FieldState820 { u8 pad[0x820]; void* unk820; };
struct FieldState634 { u8 pad[0x5A0]; u8 unk5a0; u8 pad5a1[0x93]; void* unk634; };
struct FieldState2C { u8 pad[0x1C]; u32 unk1c; u32 unk20; float unk24; u8 pad28[4]; u8 unk2c_0 : 1; u8 unk2c_rest : 7; };

extern "C" int func_00206280(void*);

extern "C" void func_4C9010(FieldOuter870*, void*, void*);

extern "C" void func_4A5E60(FieldState820*, void*, void*);

extern "C" void func_4D5C90(void*);

extern "C" void func_448250(FieldState634*);

struct FieldState544 { u8 pad[0x544]; float source; };
struct FieldMotion {
    FieldState544* source;
    u8 pad04[0x6C];
    u32 flags;
    u8 pad74[0x6C];
    float start;
    float target;
    float duration;
    float step;
};
struct FieldMotion2 {
    u8 pad00[0x70]; u32 flags;
    u8 pad74[0x84]; float current;
    u8 padFC[0xC]; float fallback;
    u8 pad10C[0x14]; float duration;
    float change;
    float target;
};
struct FieldMotion3 {
    u8 pad00[0x70]; u32 flags;
    float duration;
    float change;
    float target;
    u8 pad80[0x74]; float current;
    u8 padF8[0xC]; float fallback;
};
struct FieldMotion4 {
    u8 pad00[0x70]; u32 flags;
    u8 pad74[0x3C]; float current;
    float previous;
    u8 padB8[4]; float duration;
    float change;
    float target;
};

struct FieldCallbackBase { u8 pad[0xC]; };
class FieldCallbackObject : FieldCallbackBase
{
public:
    virtual void action(s32);

    virtual void finish();
};

extern "C" void func_00205260(FieldCallbackState*);

extern "C" void func_00204E40(FieldCallbackState*);

extern "C" void* func_00204A10(void*);

extern "C" void func_45B0E0(void*, void*, bool);

/**
 * @brief Read the field frame increment.
 * @return Current frame increment.
 */
static inline float field_frame_ticks()
{
    return g_frame_ticks;
}

/**
 * @brief Measure the vector's xyz length.
 * @param v Vector to measure.
 * @return Length of the xyz components.
 */
static inline float field_length(const FieldVec4B& v)
{
    FieldVec4A out;
    vu0_length_xyz(&out, &v);
    return out.x;
}

/** Partial FieldClass151460 with vtable D_150D00 in main data. */
class FieldClass150D00 : public FieldClass151460
{
public:
    /** @brief Destroy the object. */
    virtual ~FieldClass150D00();

    /** @brief Reset the base motion, then reselect entry zero. */
    virtual void func_00208AB0();

    /** @brief Start the interpolation and clear the pending-index flag. */
    virtual void func_00208C30();

    /**
     * @brief Report whether the motion is busy.
     * @return True while interpolating, while flag 4 is set, or while the byte at 0xAC is set.
     */
    virtual bool func_00208C80() const;

    /** @brief Advance the timed height change and the selection, update the base motion, then move the transform. */
    virtual void func_00208E60();

    /**
     * @brief Follow a new transform; unless flag 8 is set, also save the position and the pending index.
     * @param source Transform to follow, or null.
     * @param flags Update options.
     */
    virtual void func_00209160(void* source, u32 flags);

    FieldVec4A unk90;
    FieldClass151510* unka0;
    s32 unka4;
    s32 unka8;
    bool unkAC;
};

FieldClass150D00::~FieldClass150D00()
{
}

/** @brief Start the interpolation and clear the pending-index flag. */
void FieldClass150D00::func_00208C30()
{
    FieldClass151460::func_00208C30();
    unk70 &= ~0x10u;
}

/**
 * @brief Follow a new transform; unless flag 8 is set, also save the position and the pending index.
 * @param source Transform to follow, or null.
 * @param flags Update options.
 */
void FieldClass150D00::func_00209160(void* source, u32 flags)
{
    FieldClass151460::func_00209160(source, flags);

    if (!(flags & 8))
    {
        *reinterpret_cast<FieldLocalQword*>(&unk90) = *reinterpret_cast<const FieldLocalQword*>(&unk10);

        if (unk70 & 0x10)
        {
            unka8 = unka4;
        }
        else
        {
            unka8 = -1;
        }
    }
}

/** @brief Reset the base motion, then reselect entry zero. */
void FieldClass150D00::func_00208AB0()
{
    FieldClass151460::func_00208AB0();
    func_001FF5A0(reinterpret_cast<FieldFlaggedPointerA0*>(this), 0, 1);
}

void func_001FF400(u8* object)
{
    *(FieldLocalQword*)(object + 0x10) = *(FieldLocalQword*)(object + 0x90);
    *(FieldLocalQword*)(object + 0x30) = *(FieldLocalQword*)(object + 0x90);
    s32 next = *(s32*)(object + 0xA8);

    if (next >= 0) {
        *(s32*)(object + 0xA4) = next;
        func_001FF5A0((FieldFlaggedPointerA0*)object, *(u32*)(object + 0xA4), 1);
        *(u32*)(object + 0x70) |= 0x10;
    }
}

void func_001FF460(u8* object)
{
    *(FieldLocalQword*)(object + 0x90) = *(FieldLocalQword*)(object + 0x10);
    if (*(u32*)(object + 0x70) & 0x10) *(u32*)(object + 0xA8) = *(u32*)(object + 0xA4);
    else *(u32*)(object + 0xA8) = -1;
}

void func_001FF4A0(FieldFlaggedPointerA0* object, void* value)
{
    if ((object->unk70 & 0x10) && object->unka0 == value)
    {
        object->unka0 = 0;
    }
}

/**
 * @brief Report whether the motion is busy.
 * @return True while interpolating, while flag 4 is set, or while the byte at 0xAC is set.
 */
bool FieldClass150D00::func_00208C80() const
{
    if (FieldClass151460::func_00208C80()) return true;
    if (unk70 & 4) return true;
    return unkAC;
}

void func_001FF530(FieldFlaggedPointerA0* object, void* value, u32 option)
{
    object->unka0 = value;
    object->unk81_0 = 0;

    if (value == 0) {
        object->unk70 &= ~0x10u;
        object->unka4 = -1;
    } else {
        object->unk70 |= 0x10;
        func_001FF7F0(reinterpret_cast<FieldClass150D00*>(object), option);
    }
}

/**
 * @brief Select a listed object by key, or clear the selection for key -1.
 * @param object Receiver to update.
 * @param key Object key, or -1.
 * @param option Option passed to the selection helper.
 */
extern "C" void func_001FF5A0(FieldFlaggedPointerA0* object, s32 key, u32 option)
{
    if (key == -1)
    {
        func_001FF530(object, 0, 0);
        return;
    }

    FieldFlaggedListObject* found = func_001DEE30((FieldFlaggedListObject*)g_field_context_ref->context->unk04, key, 2);

    if (found != 0)
    {
        object->unka4 = key;
        func_001FF530(object, found, option);
    }
}

void func_001FF630(u8* object, float first, float second)
{
    *(float*)(object + 0x78) = first - *(float*)(object + 0x34);
    float zero = 0.0f;
    if (second != zero) *(float*)(object + 0x78) = *(float*)(object + 0x78) / second;
    *(float*)(object + 0x7C) = first;
    *(float*)(object + 0x74) = second;
    *(u32*)(object + 0x70) = (*(u32*)(object + 0x70) & ~0x10u) | 4;
}

/** Partial camera context whose byte at 0x36E selects the camera mode. */
struct FieldCameraMode36E
{
    u8 unk00[0x36E];
    u8 mode;
};

/**
 * @brief Read the target's position: its transform's translation when it has a model, otherwise its stored position.
 * @param target Followed object.
 * @param position Receives the position.
 */
static inline void field_target_position(FieldClass151510* target, FieldVec4B* position)
{
    if (target->test_unk148())
    {
        LibTransform* transform = static_cast<LibTransform*>(target->unk80);

        if (transform)
        {
            if (!transform->matrix_ready)
            {
                transform->update_transform_matrix();
            }

            position->x = transform->base_transform.m[0][3];
            position->y = transform->base_transform.m[1][3];
            position->z = transform->base_transform.m[2][3];
            position->w = 1.0f;
        }
        else
        {
            position->set(target->unk20);
        }
    }
    else
    {
        position->set(target->unk20);
    }
}

/**
 * @brief Add the follower's offset, rotated by the target's orientation, to a position.
 * @param offset Offset to rotate.
 * @param target Followed object.
 * @param position Position to move.
 */
static inline void field_add_target_offset(const void* offset, FieldClass151510* target, FieldVec4B* position)
{
    LibMatrix44Value matrix;
    FieldVec4B rotated;

    vu0_start_microprogram_720_vf5(&target->unk30);
    matrix_row_vector(matrix, 3).x = 0.0f;
    matrix_row_vector(matrix, 3).y = 0.0f;
    matrix_row_vector(matrix, 3).z = 0.0f;
    matrix_row_vector(matrix, 3).w = 1.0f;
    vu0_wait_microprogram();
    vu0_store_rows_vf8_vf10(&matrix);
    func_00433730(&matrix, offset, &rotated);
    *position += rotated;
}

/**
 * @brief Read the followed object's position.
 * @param object Follower.
 * @param target Followed object.
 * @param position Receives the position.
 */
extern "C" void func_001FF740(FieldClass150D00* object, FieldClass151510* target, FieldVec4B* position)
{
    if (target)
    {
        field_target_position(target, position);
    }
}

/**
 * @brief Add the follower's offset, rotated by the followed object's orientation, to a position.
 * @param object Follower.
 * @param target Followed object.
 * @param position Position to move.
 */
extern "C" void func_001FF680(FieldClass150D00* object, FieldClass151510* target, FieldVec4B* position)
{
    field_add_target_offset(object->unk50, target, position);
}

/**
 * @brief Move to the followed object's position, or its offset point in camera mode 3.
 * @param object Follower.
 * @param snap Nonzero to also move the base position.
 */
extern "C" void func_001FF7F0(FieldClass150D00* object, u32 snap)
{
    FieldVec4B position;
    FieldClass151510* target = object->unka0;

    if (target)
    {
        field_target_position(target, &position);
    }

    if (reinterpret_cast<FieldCameraMode36E*>(g_field_context_ref->context->unk14)->mode == 3)
    {
        field_add_target_offset(object->unk50, object->unka0, &position);
    }
    else if (object->unka0->unk78 & 8)
    {
        float height = object->unka0->unkA4;
        position.y -= 0.8f * height;
    }

    // TODO: The game builds this difference and never reads it; it may be left over from a removed distance check.
    FieldVec4B difference;
    difference = reinterpret_cast<const FieldVec4B&>(object->unk30) - position;
    reinterpret_cast<FieldVec4B&>(object->unk30) = position;

    if (snap)
    {
        object->unk10 = object->unk30;
    }
}

/** @brief Advance the timed height change and the selection, update the base motion, then move the transform. */
void FieldClass150D00::func_00208E60()
{
    if (!func_00291110(g_field_context_ref) && unk00 && !unk81_2)
    {
        if (unk70 & 0x4)
        {
            unk74 -= field_frame_ticks();

            if (unk74 <= 0.0f)
            {
                unk30.y = unk7c;
                unk70 &= ~0x4u;
            }
            else
            {
                unk30.y += unk78 * field_frame_ticks();
            }
        }

        if ((unk70 & 0x10) && unka0)
        {
            func_001FF7F0(this, 0);
        }

        FieldClass151460::func_00208E60();
        FieldVec4B difference;
        difference = reinterpret_cast<const FieldVec4B&>(unk30) - reinterpret_cast<const FieldVec4B&>(unk10);

        if (field_length(difference) > 0.0f)
        {
            unkAC = true;
        }
        else
        {
            unkAC = false;
        }

        if (g_field_context_ref->context->unk08->current_object && unk00)
        {
            FieldVec4B position = reinterpret_cast<const FieldVec4B&>(unk10) + reinterpret_cast<const FieldVec4B&>(unk20);
            unk00->set_translation_vector(reinterpret_cast<const LibVector4*>(&position));
        }
    }
}

// TODO: The game inlines this destructor into FieldClass150D30's, but text_001E6C50 still emits its own copy in the
// middle of the unit, which only its explicit definition reproduces until func_001EB6B0 is decompiled.
inline FieldClass150420::~FieldClass150420()
{
}

/** Command node that starts an animation on the list owner's actor, with vtable D_150D30 in main data. */
class FieldClass150D30 : public FieldClass150420
{
public:
    /** @brief Destroy the command node. */
    virtual ~FieldClass150D30();

    /**
     * @brief Start the animation once the actor's current one has no callback.
     * @return Zero while the actor is busy, otherwise one.
     */
    virtual s32 execute();

    u32 unk1c;
    u32 unk20;
    s32 unk24;
    float unk28;
    float unk2c;
    float unk30;
    float unk34;
};

// TODO: The game inlines all five base destructors here, one more than the default inline depth allows.
#pragma push
#pragma inline_depth(5)
/** @brief Destroy the command node. */
FieldClass150D30::~FieldClass150D30()
{
}
#pragma pop

/**
 * @brief Set the value and callback the player reports when its animation finishes.
 * @param player Animation player.
 * @param callback Object to notify.
 * @param value Value to report.
 */
static inline void field_set_finish(FieldClass1502E0* player, FieldClass1DD400* callback, s32 value)
{
    player->unk94 = value;
    player->unk88 = callback;
}

/**
 * @brief Read the callback of the player's current animation.
 * @param player Animation player.
 * @return The callback, or null when nothing is playing.
 */
static inline FieldClass1DD400* field_current_callback(FieldClass1502E0* player)
{
    if (player->unk7c)
    {
        return player->unk7c->unk50;
    }

    return 0;
}

/**
 * @brief Start the animation once the actor's current one has no callback.
 * @return Zero while the actor is busy, otherwise one.
 */
s32 FieldClass150D30::execute()
{
    FieldClass150D50* list = reinterpret_cast<FieldClass150D50*>(owner);
    u32 key;
    FieldClass150EB0* actor = list->unk84;
    FieldClass1502E0* player = actor->unk3a0;

    if (!player || field_current_callback(player) || player->unk88)
    {
        list->unk78 = 1.0f;
        return 0;
    }

    key = unk1c;
    key = (key & 0xFFFF) == 0xFFFF ? (key & 0xFFFF0000) | actor->unk3ac : key;

    list->unk88 = key;
    list->unk04 = unk20;

    if (!func_001E8490(reinterpret_cast<FieldKeyedListNode54*>(player), key)
        && !func_00201EA0(g_field_context_ref->context->unk2c, 'ANIM', key, 0))
    {
        func_00200300(list);
        return 1;
    }

    float start;
    float end;

    if (!(unk2c < 0.0f))
    {
        start = unk2c;
        end = unk34;
    }
    else
    {
        start = 0.0f;
        end = -unk2c;
    }

    u16 flags = 8;

    if (unk24 != -2)
    {
        flags |= 4;
    }

    player->func_001E8E00(key, flags, start, start, end, unk28, unk30);

    if (reinterpret_cast<FieldClass150060*>(owner) == unk08)
    {
        field_set_finish(player, list, unk24);
    }
    else if (unk24)
    {
        field_set_finish(player, list, unk24);
    }

    FieldClass150280* node = player->unk7c;

    if (node && node->unk5c < 0)
    {
        node->unk5c = 0;
    }

    reinterpret_cast<FieldClass150D50*>(owner)->unk78 = 1.0f;
    return 1;
}

/** @brief Count down the delay, apply pending state, then run the queued commands until the actor's motion ends. */
void FieldClass150D50::update_nodes()
{
    if (unk8c != 0)
    {
        unk8c--;
    }
    else
    {
        if (unk8e_4)
        {
            unk8e_4 = 0;
            func_00200120(this);
        }

        if (unk8e_5)
        {
            FieldVec4A position = *reinterpret_cast<const FieldVec4A*>(&unk84->unk3a0->unk7c->unk18->translation);
            position.y = 0.0f;
            func_00433730(static_cast<LibTransformOwner*>(unk84->unk80)->get_transform_matrix(), &position, &position);
            unk84->func_00205710(&position);
            unk8e_5 = 0;
        }
    }

    if (unk8e_3)
    {
        FieldClass152FA0::update_nodes();
        FieldClass1502E0* animation = unk84->unk3a0;

        if (animation && animation->unk7c && animation->unk7c->unk5c < 0 && animation->unk7c->unk66_5)
        {
            if (unk8e_1)
            {
                unk8e_4 = 1;
            }

            if (node_count == 0)
            {
                unk8e_3 = 0;
            }
        }
    }
}

/**
 * @brief Clear the actor's word at 0x3B4, pick its idle table and restart its idle animation with no callback.
 * @param list Command list whose actor to reset.
 */
static inline void field_restart_idle(FieldClass150D50* list)
{
    list->unk84->func_00200110(0);
    FieldClass150EB0* actor = list->unk84;
    actor->unk388 = actor->unk3bb_2 ? D_3014A0 : D_3013A0;
    actor = list->unk84;
    FieldClass1502E0* restart = actor->unk3a0;
    restart->func_001E8E00(actor->unk3ac | ((actor->unk3bb_2 ? 0x20 : 0) << 16), 0xC, 0.0f, 0.0f, 0.0f, 1.0f, -1.0f);
    restart->unk94 = -1;
    restart->unk88 = 0;
}

/**
 * @brief Restart the actor's idle animation.
 * @param list Command list whose actor to reset.
 */
extern "C" void func_00200050(FieldClass150D50* list)
{
    field_restart_idle(list);
}

/**
 * @brief Store the word at offset 0x3B4.
 * @param value Word to store.
 */
void FieldClass150EB0::func_00200110(u32 value)
{
    unk3b4 = value;
}

// TODO: Only level 4 reads the rotation's components straight off the stack like the game does.
#pragma push
#pragma optimization_level 4
/**
 * @brief Turn the actor's current animation rotation a quarter turn about y, then apply the actor's orientation.
 * @param list Command list whose actor to turn.
 */
void func_00200120(FieldClass150D50* list)
{
    FieldVec4B rotation = reinterpret_cast<const FieldVec4B&>(list->unk84->unk3a0->unk7c->unk18->orientation);
    rotation = multiply_rotations(
        multiply_rotations(rotation, FieldVec4B(0.0f, -lib_sine(0.7853982f), 0.0f, lib_cosine(0.7853982f))),
        reinterpret_cast<const FieldVec4B&>(list->unk84->unk30));
    func_002274F0(list->unk84, reinterpret_cast<const FieldVec4A*>(&rotation), 0.0f);
    list->unk84->unk1a0 = FieldVec4A(0.0f);
}
#pragma pop

/**
 * @brief Restart the actor's animation for the queued commands once the list is empty.
 * @param list Command list to refresh.
 */
void func_00200300(FieldClass150D50* list)
{
    if (list->node_count == 0)
    {
        FieldClass1502E0* animation = list->unk84->unk3a0;

        if (list->unk8e_0)
        {
            field_restart_idle(list);
        }
        else
        {
            animation->unk94 = 1;
            animation->unk88 = 0;
        }

        if (list->unk8e_1)
        {
            list->unk8e_4 = 1;
        }

        if (list->unk8e_2)
        {
            list->unk8e_5 = 1;
        }

        list->unk8c = 1;
        animation->restart_current(0);

        animation->unkb4 |= 0x100;
        list->unk8e_3 = 0;
        return;
    }
}

/**
 * @brief Refresh the state, then run the queued commands.
 * @param arg Unused.
 */
void FieldClass150D50::func_001DDB30(void* arg)
{
    func_00200300(this);
    update_nodes();
}

/**
 * @brief Start running the queued commands with the given options.
 * @param list Command list to start.
 * @param flags Options: bit 0 keeps the actor's animation, bit 1 sets animation flag 0x100, bit 2 hands the
 *        animation to the list, bits 3 and 4 select pending state.
 */
void func_002004E0(FieldClass150D50* list, u32 flags)
{
    if (list->node_count != 0)
    {
        list->unk8e_3 = 1;
        list->unk8e_0 = !(flags & 0x1);
        list->unk8e_1 = (flags & 0x8) != 0;
        list->unk8e_2 = (flags & 0x10) != 0;
        list->unk84->func_00200110(0xFF);
        FieldClass1502E0* animation = list->unk84->unk3a0;

        if (flags & 0x2)
        {
            animation->unkb4 |= 0x100;
        }
        else
        {
            animation->unkb4 &= ~0x100;
        }

        if (flags & 0x4)
        {
            animation->restart_current(list);
        }
        else
        {
            animation->restart_current(0);

            animation->unk94 = 1;
            animation->unk88 = 0;

            if (animation->unk7c)
            {
                animation->unk7c->unk66_0 = 0;
            }
        }
    }
}

/** @brief Delete the listed objects and destroy the command list. */
FieldClass150D50::~FieldClass150D50()
{
    func_001DD730();
}

/**
 * @brief Test whether nodes remain.
 * @return One when the list holds nodes.
 */
s32 FieldClass150D50::func_00239880()
{
    return node_count != 0;
}

/**
 * @brief Read the word at offset 0x88.
 * @return The stored word.
 */
u32 FieldClass150D50::func_002006E0()
{
    return unk88;
}


