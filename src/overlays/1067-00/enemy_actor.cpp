#include "include_asm.h"
#include "main/resident_data.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/1067-00/enemy_actor.h"
#include "overlays/1067-00/player_actor.h"
#include "vu0.h"
#include "overlays/1067-00/field_delta.h"
#include "overlays/1067-00/field_frame.h"

/**
 * @brief Test bits of the actor's word at offset 0x204.
 * @param actor Actor to test.
 * @param mask Bits to test.
 * @return One when any bit in mask is set, otherwise zero.
 */
static inline u8 has_unk204_bits(FieldClass152F00* actor, u32 mask)
{
    return (actor->unk204 & mask) ? 1 : 0;
}

extern "C" void func_00235E80(FieldClass152F00* actor);

extern "C" void func_00238530(FieldClass152F00* actor, s32 mode);

/**
 * @brief Mark the actor's third flag, then run the base slot 0x24 handler.
 * @param actor Actor receiver.
 * @param mode Mode passed through to the base handler.
 */
extern "C" void func_00239940(FieldClass152FE0* actor, s32 mode)
{
    actor->unk69f_2 = 1;
    func_00238530(actor, mode);
}

/** @brief Destroy the object, clearing the list at unk5d0 first. */
FieldClass152FE0::~FieldClass152FE0()
{
    unk5d0.func_001DD730();
}

/**
 * @brief Set or clear bit 0 of the actor byte at 0x69F.
 * @param actor Actor containing the flag byte.
 * @param enabled Nonzero to set the bit; zero to clear it.
 */
void func_00239A10(FieldClass152FE0* actor, u32 enabled)
{
    actor->unk69f_0 = enabled;
}

/** List node holding one point, with vtable D_153080 in main data. */
class FieldClass153080 : public FieldListObject
{
public:
    /**
     * @brief Allocate the object's storage through the Lib heap.
     * @param size Allocation size.
     * @return Allocated storage or null.
     */
    static void* operator new(u32 size);

    /**
     * @brief Release the object's storage through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);

    /** @brief Destroy the object. */
    virtual ~FieldClass153080();

    u8 unk14[0xC];
    FieldVec4A point;
};

/**
 * @brief Store three supplied floats and replace the actor's point list.
 * @param actor Actor receiving the points.
 * @param first Value for the float at 0x680.
 * @param second Value for the float at 0x688.
 * @param third Value for the float at 0x68C.
 * @param count Number of three-word integer points.
 * @param points Integer points converted to vectors.
 */
void func_00239A30(FieldClass152FE0* actor, float first, float second, float third, s32 count, const u32* points)
{
    actor->unk5d0.func_001DD730();
    actor->unk680 = first;
    actor->unk688 = second;
    actor->unk68c = third;

    for (s32 i = 0; i < count; i++)
    {
        FieldClass153080* node = new FieldClass153080;
        node->point.x = (s32)points[0];
        node->point.y = (s32)points[1];
        node->point.z = (s32)points[2];
        points += 3;
        actor->unk5d0.append_node(node, LibUpdateList::DEFAULT_NODE_KIND);
    }
}

/**
 * @brief Copy the actor's position and store three supplied floats.
 * @param actor Actor containing the vector and float fields.
 * @param first Value for the float at 0x680.
 * @param second Value for the float at 0x688.
 * @param third Value for the float at 0x68C.
 */
void func_00239B60(FieldClass152FE0* actor, float first, float second, float third)
{
    actor->unk650.set(actor->unk20);
    actor->unk680 = first;
    actor->unk688 = second;
    actor->unk68c = third;
}

s32 func_00239B80(void* object, s32 key)
{
    return func_002351F0(object, key) != 0;
}

/** One of the two nearest listed actors behind the receiver, kept while searching. */
struct FieldNearActor20
{
    float distance;
    FieldClass152430* actor;
    FieldVec4B offset;
};

/**
 * @brief Test whether a list walk is back at the list's sentinel.
 * @param list List being walked.
 * @param node Current node.
 * @return True at the sentinel.
 */
static inline bool at_sentinel(const FieldClass1502A0* list, const LibListSentinel* node)
{
    return (&list->sentinel == node) ? true : false;
}

/**
 * @brief Set a vector to (0, 0, 0, 1).
 * @param out Vector to set.
 */
static inline void reset_unit(FieldVec4A* out)
{
    const FieldVec4A* unit = &FieldVec4A(0.0f, 0.0f, 0.0f, 1.0f);
    *out = *unit;
}

/**
 * @brief Get the actor's position.
 * @param actor Actor to read.
 * @return Position.
 */
static inline const FieldVec4B& actor_position(const FieldClass152FE0* actor)
{
    return reinterpret_cast<const FieldVec4B&>(actor->unk20);
}

/**
 * @brief Length of an offset's x, y and z through the VU0 helper.
 * @param offset Offset to measure.
 * @return Length.
 */
static inline float offset_length(const FieldVec4A& offset)
{
    FieldVec4A out;
    // TODO: Same as field_vector_length, but the registers only match with this pointer.
    FieldVec4A* length = &out;
    vu0_length_xyz(length, &offset);
    return out.x;
}

/**
 * @brief Chase or flee the player while it is within range, otherwise run FieldClass152F00's movement.
 * @param actor Actor receiver.
 */
extern "C" void func_00239BA0(FieldClass152FE0* actor)
{
    FieldVec4B velocity;

    if (actor->unk5cd_2 && (!actor->unk5cd_3 || !actor->unk5cd_4))
    {
        return;
    }

    if (((ResidentHudSection1B4*)resident_find_entry(resident_get_entry_table(resident_get_system()), 4))->unk1bc > 0)
    {
        const FieldVec4A* still = &FieldVec4A(0.0f);
        velocity.set(*still);
        actor->unk1c0 = reinterpret_cast<const FieldVec4A&>(velocity);
        reinterpret_cast<FieldVec4B&>(actor->unk190) = actor->func_00202CF0(velocity, 0) - reinterpret_cast<const FieldVec4B&>(actor->unk180);
        return;
    }

    ResidentContext* context = g_field_context_ref->context;

    if (context->unk38->unk4c8_0)
    {
        func_00235E80(actor);
        return;
    }

    FieldClass152350* player = static_cast<FieldClass152350*>(context->unk18);
    u8 active = 0;

    if (actor->unk69d && player->unk638 <= 0.0f)
    {
        u8 busy = has_unk204_bits(player, 0x200);

        if (!busy)
        {
            if ((actor->unk684 -= field_frame_ticks()) <= 0.0f)
            {
                actor->unk660.set(player->unk20);
                actor->unk684 = actor->unk688;

                switch (actor->unk69d)
                {
                case 1:
                    velocity = actor->unk660 - actor->unk650;
                    break;
                case 2:
                    velocity = actor->unk660 - reinterpret_cast<const FieldVec4B&>(actor->unk20);
                    break;
                }

                if (field_vector_length(reinterpret_cast<const FieldVec4A&>(velocity)) <= actor->unk680)
                {
                    if (actor->unk5c4 != 4)
                    {
                        actor->unk69e = actor->unk5c4;
                        actor->unk5c4 = 4;
                    }

                    active = 1;
                }
            }
            else
            {
                active = 1;
            }
        }
    }

    if (!active && actor->unk5c4 == 4)
    {
        actor->unk5c4 = actor->unk69e;
    }

    if (actor->unk5c4 != 4)
    {
        func_00235E80(actor);
        return;
    }

    actor->unk170 = actor->unk20;
    reset_unit(&actor->unk190);
    const FieldVec4A* zero = &FieldVec4A(0.0f);
    velocity.set(*zero);

    switch (actor->unk69d)
    {
    case 1:
    {
        velocity = actor->unk660 - actor_position(actor);

        if (offset_length(reinterpret_cast<const FieldVec4A&>(velocity)) < 50.0f)
        {
            const FieldVec4A* stop = &FieldVec4A(0.0f);
            velocity.set(*stop);
        }
        else
        {
            velocity.w = 1.0f;
            func_004CF640(&velocity.x);
            velocity *= actor->unk68c;
        }

        break;
    }
    case 2:
        if (actor->unk5d0.node_count)
        {
            FieldNearActor20 nearest[2];
            LibListSentinel* node = &actor->unk5d0.sentinel;

            for (s32 i = 0; i < 2; i++)
            {
                nearest[i].distance = 3.4028235e38f;
                nearest[i].actor = 0;
            }

            FieldVec4B to_player;
            to_player = actor->unk660 - reinterpret_cast<const FieldVec4B&>(actor->unk20);

            for (;;)
            {
                node = node->next;

                if (at_sentinel(&actor->unk5d0, node))
                {
                    break;
                }

                FieldClass152430* other = reinterpret_cast<FieldClass152430*>(node);
                FieldVec4B offset;
                offset = reinterpret_cast<const FieldVec4B&>(other->unk20) - reinterpret_cast<const FieldVec4B&>(actor->unk20);

                if (dot_xyz(offset, to_player) <= 0.0f)
                {
                    float distance = field_vector_length(reinterpret_cast<const FieldVec4A&>(offset));

                    for (s32 i = 0; i < 2; i++)
                    {
                        if (!(nearest[i].distance <= distance))
                        {
                            nearest[i].distance = distance;
                            nearest[i].actor = other;
                            nearest[i].offset.set(offset);
                            break;
                        }
                    }
                }
            }

            s32 count = 0;

            for (s32 i = 0; i < 2; i++)
            {
                if (!nearest[i].actor)
                {
                    break;
                }

                count++;
            }

            if (count)
            {
                s32 pick;

                if (count == 2)
                {
                    if (!(nearest[0].distance <= nearest[1].distance))
                    {
                        FieldNearActor20 swap;
                        swap = nearest[0];
                        nearest[0] = nearest[1];
                        nearest[1] = swap;
                    }

                    if (1.5f * nearest[0].distance < nearest[1].distance)
                    {
                        pick = 0;
                    }
                    else
                    {
                        count = resident_random_range(0, count);
                        pick = count;
                    }
                }
                else
                {
                    pick = 0;
                }

                velocity.set(nearest[pick].offset);
                velocity.w = 1.0f;
                func_004CF640(&velocity.x);
                velocity *= actor->unk68c;
            }
        }

        if (field_vector_length(reinterpret_cast<const FieldVec4A&>(velocity)) == 0.0f)
        {
            velocity = reinterpret_cast<const FieldVec4B&>(actor->unk20) - actor->unk660;
            velocity.w = 1.0f;
            func_004CF640(&velocity.x);
            velocity *= actor->unk68c;
        }

        break;
    }

    if (!has_unk204_bits(actor, 2))
    {
        velocity.y = 0.0f;
    }

    reinterpret_cast<FieldVec4B&>(actor->unk1c0) = velocity;
    reinterpret_cast<FieldVec4B&>(actor->unk190) = actor->func_00202CF0(velocity, 0) - reinterpret_cast<const FieldVec4B&>(actor->unk180);
}

/**
 * @brief Update the actor, then while it can act: write its pending key and level back to its script record
 * once, and mark its animation.
 */
void FieldClass152FE0::update()
{
    FieldClass152F00::update();

    if (func_002377D0(this) && unk7c != 0 && !unk3bb_0)
    {
        if (unk69f_2 && unk69f_1)
        {
            unk69f_2 = 0;

            u32* record = const_cast<u32*>(func_0020EF20(
                reinterpret_cast<FieldClass151D40*>(g_field_context_ref->context->unk38), unk200, 0x38));

            if (record != 0)
            {
                record[1] = (record[1] & 0xFFFF0000) | (u16)unk690;
                record[2] = (record[2] & 0xFFFFFF) | (unk69c << 24);
            }
        }

        if (unk3a0 != 0)
        {
            unk3a0->unkb4 |= 0x200;
        }
    }
}

FieldClass153080::~FieldClass153080()
{
}
