#include "include_asm.h"
#include "main/resident_data.h"
#include "overlays/lib/vector.h"
#include "overlays/lib/vector_inlines.h"
#include "vu0.h"
#include "overlays/1067-00/idle_command_list.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/lib/quaternion.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/1067-00/animated_actor.h"

union FieldLocalVector4
{
    u32 words[4];
    FieldLocalQword packed;
};

extern "C" bool func_00227280(FieldState3BA*);

u32 func_00202240(const FieldPackedKeySource* object)
{
    return (object->unk14 << 19) | (((u32)*object->unk0c << 16) | object->unk08->unk3ac);
}

/**
 * @brief Start the actor's keyed animation from an optional start time, then store the key's parts on the actor.
 * @param object Packed key source.
 * @param start Start time, or null for zero.
 */
extern "C" void func_00202270(FieldPackedKeySource* object, const float* start)
{
    float time = 0.0f;

    if (start)
    {
        time = *start;
    }

    object->unk08->unk3a0->func_001E8E00((object->unk14 << 19) | (((u32)*object->unk0c << 16) | object->unk08->unk3ac), 4,
                                         0.0f, time, object->unk10, 1.0f, -1.0f);
    object->unk08->unk388 = object->unk0c;
    object->unk08->func_00200110(object->unk14);
}

extern "C" const char D_31A820[];

/**
 * @brief Load the actor's next batch of up to four animations from the -2-terminated key table, then, once the table
 *        is done, start the kept animation node or the idle animation.
 * @param actor Actor whose animations are loaded.
 * @return One once every animation is loaded, zero while some remain or when the actor has no motion list.
 */
extern "C" s32 func_00202310(FieldClass150EB0* actor)
{
    if (!actor->unk3a0)
    {
        return 0;
    }

    s32 index = actor->unk3ba;
    s32 count = 0;
    const s16* entry = &D_301100[index];

    for (; *entry != -2 && count < 4; entry++, index++)
    {
        if (actor->unk3a0->func_001E82B0(actor->unk3ac | ((s16)*entry << 16)))
        {
            count++;
        }
    }

    actor->unk3ba = index;

    if (D_301100[index] == -2)
    {
        actor->unk3bb_0 = 0;
        actor->unk3bb_1 = 1;
        s32 key = actor->unk310.unk54;

        if (key == -1)
        {
            if (func_001E8490(reinterpret_cast<FieldKeyedListNode54*>(actor->unk3a0), actor->unk3ac | 0x200000))
            {
                actor->unk3bb_2 = 1;
                actor->unk388 = D_3014A0;
            }

            actor->unk3a0->func_001E8E00(actor->unk3ac | ((actor->unk3bb_2 ? 0x20 : 0) << 16), 4, 0.0f, 0.0f, 0.0f,
                                         1.0f, -1.0f);
        }
        else if (key != -1)
        {
            void* resource = func_00201EA0(g_field_context_ref->context->unk2c, 0x414E494D, key, 0);
            u16 flags = actor->unk3b8 & ~0xC;
            flags |= (u16)((actor->unk310.flags.bit0 ? 4 : 0) | (actor->unk310.flags.bit4 ? 8 : 0));

            if (resource)
            {
                actor->unk310.unk54 = -1;
                actor->unk3a0->func_001E8E00(key, flags, actor->unk310.unk30, actor->unk310.unk2c, 0.0f,
                                             actor->unk310.unk60, actor->unk310.unk34);

                if (!actor->unk310.unk50)
                {
                    FieldClass1502E0* list = actor->unk3a0;
                    list->unk94 = actor->unk310.unk5c;
                    list->unk88 = 0;
                }
            }
        }

        return 1;
    }

    return 0;
}

/** @brief Reset actor state using its selected resource key. */
void FieldClass150EB0::func_00202580()
{
    unk3a4 = 0.0f;

    if (unk3a0)
    {
        unk3a0->func_001E8E00(unk3ac | ((unk3bb_2 ? 0x20 : 0) << 16), 4, 0.0f, 0.0f, 0.0f, 1.0f, -1.0f);
        FieldClass1502E0* list = unk3a0;
        list->unk94 = -1;
        list->unk88 = 0;
        unk3a0->unkb4 |= 0x100;
    }
}

/**
 * @brief Run the list handler, then make sure the motion and command lists exist and bind the motion to 'POS'.
 * @param other Other object.
 * @return One on success, zero when the list handler fails.
 */
s32 FieldClass150EB0::func_00204480(void* other)
{
    if (!FieldClass151510::func_00204480(other))
    {
        return 0;
    }

    if (!unk3a0)
    {
        unk3a0 = new (0) FieldClass1502E0;
    }

    unk3a0->unk78 = this;
    unk380 = reinterpret_cast<u32>(lib_find_named_entry(static_cast<LibEntryManager*>(unk7c), D_31A820));
    bind_motion_target(unk3a0, unk380);
    unk3a0->unkb4 = unk3b8;

    if (!unk384)
    {
        unk384 = new (0) FieldClass150D50;
        static_cast<FieldClass150D50*>(unk384)->unk84 = this;
    }

    return 1;
}

// TODO: The game calls FieldVec4B's assignment out of line inside the inlined node copy, which only an inline depth
// of one reproduces; I don't know what the original did here.
#pragma push
#pragma inline_depth(1)
/**
 * @brief Mark the actor unloaded, keep its current animation node for the reload and delete its lists.
 * @param value Release mode; the release ring passes zero.
 */
void FieldClass150EB0::func_00204E40(s32 value)
{
    FieldClass152430::func_00204E40(value);

    if (unk3a0)
    {
        unk3b8 = unk3a0->unkb4;
        FieldClass150280* node = unk3a0->unk7c;

        if (node)
        {
            unk310 = *node;
            unk310.func_001E7560();
        }
        else
        {
            unk310.unk54 = -1;
        }
    }

    delete unk384;
    unk384 = 0;
    delete unk3a0;
    unk3a0 = 0;
    unk380 = 0;
}
#pragma pop

/**
 * @brief Load the actor resource through the base, then make sure the motion and command lists exist and bind the
 *        motion to 'POS'.
 * @param key Resource key, or -1.
 * @return One on success, zero when the base load fails.
 */
s32 FieldClass150EB0::func_00204A10(s32 key)
{
    if (!FieldClass152430::func_00204A10(key))
    {
        return 0;
    }

    if (!unk3a0)
    {
        unk3a0 = new (0) FieldClass1502E0;
    }

    unk3a0->unk78 = this;
    unk380 = reinterpret_cast<u32>(lib_find_named_entry(static_cast<LibEntryManager*>(unk7c), D_31A820));
    bind_motion_target(unk3a0, unk380);
    unk3a0->unkb4 = unk3b8;

    if (!unk384)
    {
        unk384 = new (0) FieldClass150D50;
        static_cast<FieldClass150D50*>(unk384)->unk84 = this;
    }

    return 1;
}

extern "C" void func_00202BF0(FieldTransform* obj)
{
    reinterpret_cast<FieldClass152430*>(obj)->FieldClass152430::func_00228DD0();
    FieldLocalVector4 first;
    first.words[0] = 0;
    first.words[1] = 0;
    first.words[2] = 0;
    first.words[3] = 0x3F800000;
    obj->unk1a0 = first.packed;
    FieldLocalVector4 second;
    second.words[0] = 0;
    second.words[1] = 0;
    second.words[2] = 0;
    second.words[3] = 0x3F800000;
    obj->unk1c0 = second.packed;
    obj->unk3a8 = 0;
    obj->unk3a4 = 0;
}

/** Entry of an actor's key table: a key, its value and the table it leads to. */
struct FieldKeyTableEntry
{
    u16 key;
    u16 value;
    void* next;
};

/**
 * @brief Look a key up in the actor's current key table.
 * @param actor Actor whose table to search.
 * @param key Key to find.
 * @param value Receives the entry's value.
 * @param unused Unused.
 * @param fallback Nonzero to use the table's first entry when the key is missing.
 * @return The table the entry leads to, or null when it is missing or leads back to the current table.
 */
extern "C" void* func_00202C50(FieldClass150EB0* actor, s32 key, u16* value, s32 unused, s32 fallback)
{
    FieldKeyTableEntry* table = static_cast<FieldKeyTableEntry*>(actor->unk388);
    s32 i;

    for (i = 1; table[i].key != 0xFFFF; i++)
    {
        if (key == table[i].key)
        {
            break;
        }
    }

    if (table[i].key == 0xFFFF)
    {
        if (fallback)
        {
            i = 0;
        }
        else
        {
            return 0;
        }
    }

    void* next = table[i].next;
    *value = table[i].value;

    if (actor->unk388 == next)
    {
        return 0;
    }

    return next;
}

// TODO: Guessed. The compares put the component before a zero held in a register, which only a zero that comes in as
// a parameter gives; the component has to stay a plain load.
/**
 * @brief Test a float in memory against zero passed as a value.
 * @param value Value to test.
 * @param zero Zero.
 * @return True when the value is nonzero.
 */
static inline bool component_differs(const float& value, float zero)
{
    return value != zero;
}

/**
 * @brief Point an actor's animation key at a key table.
 * @param key Key to set up.
 * @param actor Actor that owns the key.
 * @param table Key table to use.
 * @param flags Movement flags.
 * @param turn Turn amount.
 * @param state Movement state word.
 */
static inline void set_key(FieldClass150E70& key, FieldClass150EB0* actor, u16* table, u32 flags, float turn, s32 state)
{
    key.actor = actor;
    key.unk0c = table;
    key.unk04 = flags;
    key.unk10 = turn;
    key.unk14 = state;
}

/**
 * @brief Return the field object that owns the screen effects.
 * @return Field display object.
 */
static inline FieldClass1516A0* field_display()
{
    return reinterpret_cast<FieldClass1516A0*>(g_field_context_ref->context->unk38);
}

/**
 * @brief Length of a vector's x, y and z.
 * @param v Vector to measure.
 * @return The length.
 */
static inline float vector_length(const FieldVec4B& v)
{
    FieldVec4A out;
    vu0_length_xyz(&out, &v);
    return out.x;
}

/**
 * @brief Move the actor by a velocity for this frame.
 * @param velocity Requested velocity.
 * @param mode Movement mode; the player's input passes one.
 * @return The velocity actually applied.
 */
FieldVec4B FieldClass150EB0::func_00202CF0(const FieldVec4B& velocity, s32 mode)
{
    u16 value;
    s32 state;
    float turn;

    if (!unk3a0)
    {
        return FieldVec4B(0.0f, 0.0f, 0.0f, 1.0f);
    }

    if (component_differs(velocity.x, 0.0f) || component_differs(velocity.y, 0.0f) || component_differs(velocity.z, 0.0f))
    {
        func_002276F0(this, &velocity, reinterpret_cast<float*>(&unk390), 0.0f);
    }

    if (unk3b4 == 0xFF)
    {
        FieldVec4B step = unk3a0->func_001E81D0(0, 1.0f);
        FieldVec4B moved(0.0f, 0.0f, 0.0f, 0.0f);

        if (unk308 & 2)
        {
            LibMatrix44Value rotation = func_004CE930(reinterpret_cast<FieldVec4B&>(unk30));
            func_00433730(&rotation, &step, &moved);
        }

        return moved;
    }

    float speed = vector_length(velocity);
    u16 flags = 0;
    state = unk3b4;
    void* home_next = static_cast<FieldKeyTableEntry*>(unk388)->next;
    bool turned = false;
    u8* home = unk3bb_2 ? D_3014A0 : D_3013A0;

    if (unk3b4 != 0x10000)
    {
        if (speed == 0.0f)
        {
            if (!actor_flags_set(this, 0x100000) && unk1f0 != 0.0f && !g_field_context_ref->context->unkde_2)
            {
                LibMatrix44Value rotation = func_004CE930(reinterpret_cast<FieldVec4B&>(unk30));
                LibMatrix44Value target_rotation = func_004CE930(reinterpret_cast<FieldVec4B&>(unk1d0));
                FieldVec4B forward(0.0f, 0.0f, 1.0f, 1.0f);
                FieldVec4B target_forward(0.0f, 0.0f, 1.0f, 1.0f);
                func_00433730(&rotation, &forward, &forward);
                func_00433730(&target_rotation, &target_forward, &target_forward);
                float heading = func_00142148(forward.z, forward.x);
                float difference = heading - func_00142148(target_forward.z, target_forward.x);
                difference = __s_abs(difference);

                if (difference < 0.7853982f)
                {
                    flags |= 1;
                }
                else
                {
                    state = 0;

                    if (home_next == home)
                    {
                        flags |= 2;
                    }

                    turned = true;
                }
            }
            else
            {
                flags |= 1;
            }
        }
        else
        {
            if (speed > 1.25f)
            {
                state = 1;
            }
            else
            {
                state = 0;
            }

            if (component_differs(speed, 0.0f) && home_next == home)
            {
                flags |= 2;
            }

            func_00203500(&state);
        }
    }
    else
    {
        state = 0x10000;

        if (resident_random_range(0, 0xFFF6) & 1)
        {
            flags |= 4;
        }
        else
        {
            flags |= 8;
        }
    }

    if (!flags)
    {
        flags |= 0x4000;
    }

    FieldClass150E90* animation = unk3a0->unk7c ? static_cast<FieldClass150E90*>(unk3a0->unk7c->unk50) : 0;
    u32 current = 0xFFFF;
    u16 animation_flags;

    if (animation)
    {
        current = animation->func_002006E0();
        animation_flags = animation->unk04;
    }

    if (unk80 && (!home_next || !animation || (animation_flags & 0x4001)))
    {
        u16* next = static_cast<u16*>(func_00202C50(this, flags, &value, state, 1));

        if (next)
        {
            u32 key = (state << 19) | (unk3ac | (*next << 16));

            if (key != current)
            {
                if (unk3a0->unk7c)
                {
                    unk3a0->unk7c->flags.bit0 = 0;
                }

                turn = 0.0f;

                // TODO: The target tests unk2e0 twice in a row, which is what this redundant form compiles to.
                if ((value & 2) || turned ||
                    (*static_cast<u16*>(home_next) && unk3b4 != state && (unk2e0 || !(unk2e0 || field_display()->unk4c8_0)) && !(unk204 & 0x40000000)) ||
                    ((static_cast<FieldKeyTableEntry*>(unk388)->value & 4) && !(next[1] & 4)))
                {
                    turn = 8.0f;
                }

                if (*next == *reinterpret_cast<u16*>(home))
                {
                    state = 0;
                }

                set_key(unk2f0, this, next, flags, turn, state);

                if (value & 1)
                {
                    // TODO: Guessed. The call sets up the turn's address before its this pointer, which a pointer local
                    // gives.
                    float* amount = &turn;
                    turn = -turn;
                    unk2f0.func_001DDB30(amount);

                    FieldClass150280* node = unk3a0->unk7c;

                    if (node)
                    {
                        node->unk5c = 1;
                        node->unk50 = 0;
                    }
                }
                else
                {
                    s32 delay = 1;

                    if (value & 8)
                    {
                        delay = resident_random_range(4, 10);
                    }

                    FieldClass150280* node = unk3a0->unk7c;

                    if (node)
                    {
                        node->unk5c = delay;
                        node->unk50 = &unk2f0;
                    }
                }
            }
        }
    }
    else if (flags & 2)
    {
        speed = 0.0f;
    }

    unk3a4 = speed;
    FieldVec4B moved = vector_ref(FieldVec4A(0.0f, 0.0f, 0.0f, 1.0f));

    if (speed == 0.0f)
    {
        speed = 1.0f;
    }
    else
    {
        s32 motion_key = unk3a0->unk7c ? unk3a0->unk7c->unk54 : -1;
        u8 kind = (u32)motion_key >> 16;

        if (kind != 0xFF && (kind & 8))
        {
            speed -= 1.0f;

            if (speed < 0.5f)
            {
                speed = 0.5f;
            }
        }
    }

    FieldVec4B step = unk3a0->func_001E81D0(0, speed);

    if (!(__s_abs(step.z) < 0.001f))
    {
        if (unk3a4 == 0.0f)
        {
            float ticks = g_frame_ticks;
            step.z = unk3a8 = unk3a8 - unk3a8 / 8.0f * ticks;

            if (unk3a8 < 0.001f)
            {
                unk3a8 = 0.0f;
            }
        }

        LibMatrix44Value rotation = func_004CE930(reinterpret_cast<FieldVec4B&>(unk390));
        step.w = 1.0f;
        step.y = 0.0f;
        step.x = 0.0f;
        func_00433730(&rotation, &step, &moved);
        moved.y = step.z * (velocity.y / unk3a4);

        if (!(unk3a4 <= 0.0f))
        {
            unk1a0 = reinterpret_cast<const FieldVec4A&>(velocity);
        }
        else if (!(step.z < 0.001f))
        {
            unk1a0 = reinterpret_cast<FieldVec4A&>(moved);
        }
    }
    else if (!(unk3a4 <= 0.0f))
    {
        unk1a0 = reinterpret_cast<const FieldVec4A&>(velocity);
    }

    return moved;
}

/**
 * @brief Leave the movement state unchanged; the base actor has no state rules.
 * @param state Movement state word.
 */
void FieldClass150EB0::func_00203500(s32* state)
{
}

/** @brief Advance the actor and its lists, then start the pending animation once its resource is loaded. */
void FieldClass150EB0::update()
{
    FieldClass152430::update();

    if (unk384)
    {
        unk384->update_nodes();
    }

    if (unk3a0)
    {
        unk3a0->func_001E84E0();
    }

    s32 key = unk310.unk54;

    if (key != -1)
    {
        void* resource = func_00201EA0(g_field_context_ref->context->unk2c, 0x414E494D, key, 0);
        u16 flags = unk3b8 & ~0xC;
        flags |= (u16)((unk310.flags.bit0 ? 4 : 0) | (unk310.flags.bit4 ? 8 : 0));

        if (resource)
        {
            unk310.unk54 = -1;
            unk3a0->func_001E8E00(key, flags, unk310.unk30, unk310.unk2c, 0.0f, unk310.unk60, unk310.unk34);

            if (!unk310.unk50)
            {
                FieldClass1502E0* list = unk3a0;
                list->unk94 = unk310.unk5c;
                list->unk88 = 0;
            }
        }
    }
}

FieldClass150EB0::~FieldClass150EB0()
{
    delete unk384;
    unk384 = 0;
    delete unk3a0;
    unk3a0 = 0;
}

/** @brief Set type bit 0x4. */
FieldClass150EB0::FieldClass150EB0()
{
    unk3a0 = 0;
    unk384 = 0;
    unk3a4 = 0.0f;
    unk3a8 = 0;
    unk390 = FieldVec4B(0.0f, 0.0f, 0.0f, 1.0f);
    unk388 = D_3013A0;
    unk3b4 = 0;
    unk380 = 0;
    unk3bb_2 = 0;
    unk3bb_0 = 1;
    unk3bb_1 = 0;
    unk308 = 0;
    unk3ba = 0;
    unk3b8 = 0x100;

    if (!unk384)
    {
        unk384 = new (0) FieldClass150D50;
        static_cast<FieldClass150D50*>(unk384)->unk84 = this;
    }

    set_type_bits(4);
}

extern "C" bool func_00203930(FieldState3BA* obj)
{
    if (!func_00227280(obj)) { return false; }

    obj->unk3bb_0 = 1;
    obj->unk3ba = 0;
    return true;
}

s32 FieldClass152430::func_00203990()
{
    return 0;
}

/**
 * @brief Default move query: report no free move and no actor touched.
 * @param channel Unused.
 * @param other Unused.
 * @param position Unused.
 * @param offset Unused.
 * @param out Unused.
 * @param target Receives null.
 * @return Always zero.
 */
s32 FieldClass152430::func_002039A0(FieldClass154D20* channel, FieldClass1515D0* other, const FieldVec4A* position,
                                    const FieldVec4A* offset, FieldVec4A* out, FieldClass152430** target)
{
    *target = 0;
    return 0;
}

void FieldClass152430::func_002039B0(u8 setting, float value)
{
}

bool FieldClass152430::func_002039C0() const
{
    return unk180.x != 0.0f || unk180.y != 0.0f || unk180.z != 0.0f;
}

// TODO: The ctor never builds a list at 0xC4, but this calls through a vtable there, so I've left it as raw bytes
// viewed as a FieldClass1502A0 until I find what fills it in.
/** @brief Clear the list at offset 0xC4 and the word after it. */
void FieldClass152430::func_00203A30()
{
    reinterpret_cast<FieldClass1502A0*>(&unkc4)->func_001DD730();
    unkc4.unk78 = 0;
}
