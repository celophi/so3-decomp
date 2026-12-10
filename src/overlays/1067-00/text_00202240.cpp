#include "include_asm.h"
#include "main/resident_data.h"
#include "overlays/lib/vector.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/model.h"
#include "overlays/lib/scene_objects.h"
#include "vu0.h"
#include "overlays/1067-00/text_00202240.h"
#include "overlays/1067-00/text_0021FB80.h"
#include "overlays/1067-00/text_0024C4B0.h"
#include "overlays/1067-00/text_00293610.h"
#include "overlays/1067-00/text_002764D0.h"
#include "overlays/1067-00/text_002D5260.h"
#include "overlays/lib/renderer.h"
#include "overlays/lib/scene.h"
#include "overlays/lib/light_list.h"
#include "overlays/1067-00/field_class_154C10.h"
#include "main/decode.h"
#include "main/heap.h"
#include "main/object.h"
#include "sdk/main/libkernl_00121940.h"

typedef unsigned __int128 FieldLocalQword;

extern "C" s32 func_0022A160(void*);



extern "C" void func_001FF5A0(void*, u32, u32);

extern "C" void func_001FF7F0(FieldFlaggedPointerA0*, u32);

union FieldLocalVector4
{
    u32 words[4];
    FieldLocalQword packed;
};


extern "C" bool func_00227280(FieldState3BA*);

/** List object whose halfword at 0x6A holds a hidden bit. */
struct FieldFlagTarget : public FieldListObject
{
    u8 unk14[0x56];
    u16 flags;
};

struct FieldItem10Flags {
    s8 unk0_1 : 2;
    u8 unk2 : 1;
    u8 unk3_7 : 5;

    /**
     * @brief Read the signed two-bit mode.
     * @return The mode.
     */
    s32 mode() const
    {
        return unk0_1;
    }
};
struct FieldItem10 {
    FieldFlagTarget* target;
    void* handle;
    s32 index;
    FieldItem10Flags state;
    u8 pad0d[3];
};
struct FieldListAC { u8 pad[0xA4]; FieldItem10* items; s32 count; };
struct FieldState2C { u8 pad[0x1C]; u32 unk1c; u32 unk20; float unk24; u8 pad28[4]; u8 unk2c_0 : 1; u8 unk2c_rest : 7; };

extern "C" int func_00206280(void*);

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
 * @brief Point a motion list at its animation target, loop it, and rebind the current node's channel.
 * @param motion Motion list to update.
 * @param target Animation target.
 */
static inline void bind_motion_target(FieldClass1502E0* motion, u32 target)
{
    motion->unk8c = target;
    motion->unkb4 |= 0x100;

    FieldClass150280* node = motion->unk7c;

    if (node && motion->unk8c)
    {
        if (node->unk14 && motion->unk8c)
        {
            node->unk28 = lib_animation_find_channel(node->unk14, reinterpret_cast<const void*>(motion->unk8c), 10, 0);
        }
        else
        {
            node->unk28 = 0;
        }
    }
}

extern u8 D_3014A0[];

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

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_00202240", func_00202CF0);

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

extern u8 D_3013A0[];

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

// TODO: Nothing calls this slot, so only the sixth argument (stored through, in t2) is known; the other types are my guess.
/**
 * @brief Default query that reports nothing: clear the result and return zero.
 * @param first Unused.
 * @param second Unused.
 * @param third Unused.
 * @param fourth Unused.
 * @param fifth Unused.
 * @param result Receives zero.
 * @return Always zero.
 */
s32 FieldClass152430::func_002039A0(s32 first, s32 second, s32 third, s32 fourth, s32 fifth, s32* result)
{
    *result = 0;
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

/**
 * @brief Report this object's default list kind.
 * @return Always 4.
 */
s32 FieldClass150F90::get_default_list_kind()
{
    return 4;
}

FieldClass150F50::~FieldClass150F50()
{
}

/**
 * @brief Report this object's default list kind.
 * @return Always 5.
 */
s32 FieldClass150F50::get_default_list_kind()
{
    return 5;
}

/** Partial scene entry metadata with its kind byte at offset 0xF. */
struct LibEntryMetadata
{
    u8 unk00[0xF];
    u8 kind;
};

/** Partial scene entry handle with the float each entry kind takes from func_002040E0. */
struct FieldEntryValues2040E0
{
    u8 unk00[0x50];
    float unk50;
    u8 unk54[0x1DC];
    float unk230;
    u8 unk234[0xC];
    float unk240;
    u8 unk244[0x2C];
    float unk270;
};

/**
 * @brief Advance the keyed object's kind-0x17 scene entries by the stored time at 30 or 60 frames a second, then
 * detach and destroy this object; a non-negative float at 0x90 leaves it in place.
 */
void FieldClass150F50::update()
{
    FieldClass150F90* object = reinterpret_cast<FieldClass150F90*>(
        func_001DEE30(static_cast<FieldFlaggedListObject*>(g_field_context_ref->context->unk04), unk14, -1));

    if (object)
    {
        if (!(object->unk90 < 0.0f))
        {
            return;
        }

        LibEntryManager* manager = static_cast<LibEntryManager*>(object->unk7c);

        if (manager)
        {
            s32 count = manager->header->count;
            float frame_seconds = g_frame_seconds;

            if (unk1c & 1)
            {
                g_frame_seconds = 1.0f / 60.0f;
            }
            else
            {
                g_frame_seconds = 1.0f / 30.0f;
            }

            for (s32 i = 0; i < count; i++)
            {
                LibManagedEntry* entries = manager->entries;

                if (entries[i].metadata->kind == 0x17)
                {
                    FieldListObject* entry = static_cast<FieldListObject*>(entries[i].handle);
                    static_cast<FieldEntryValues2040E0*>(entries[i].handle)->unk50 = 0.0f;

                    for (float remaining = unk18; remaining > 0.0f; remaining -= 60.0f * g_frame_seconds)
                    {
                        entry->update();
                    }
                }
            }

            g_frame_seconds = frame_seconds;
        }
    }

    lib_object_detach_owner(this);
    func_001DD7B0();
}

/** Request that reloads its owner object once the field allows it, with vtable D_150F70 in main data. */
class FieldClass150F70 : public FieldListObject
{
public:
    /** @brief Destroy the request. */
    virtual ~FieldClass150F70();

    /**
     * @brief Report this request's list kind.
     * @return Fourteen.
     */
    virtual s32 get_default_list_kind();

    /** @brief Detach the request and queue it for release. */
    virtual void func_001DD7B0();

    /** @brief Reload the owner when it is still listed and the field allows it, then release the request. */
    virtual void update();

    FieldClass150F90* unk14;
};

/** @brief Reload the owner when it is still listed and the field allows it, then release the request. */
void FieldClass150F70::update()
{
    bool found;
    FieldClass150060* head;
    ResidentContext* context = g_field_context_ref->context;
    ResidentContextFlagsDD* flags = &context->unkdd;
    u8 held = flags->unk4;
    FieldClass150060* node;

    if (!held)
    {
        head = static_cast<FieldClass150060*>(context->unk04);
        node = head;
        found = false;

        for (;;)
        {
            node = node->unk08;

            if (head == node)
            {
                break;
            }

            if (node == unk14)
            {
                found = true;
                break;
            }
        }

        if (found)
        {
            if (unk14->unk8c_0)
            {
                if (!held && !flags->unk6 && context->unk08->unkf5_5)
                {
                    if (!unk14->func_00205140())
                    {
                        return;
                    }

                    resident_drain_release_queues(g_resident_release_queues);
                }
                else
                {
                    return;
                }
            }

            FieldClass150F90* owner = unk14;
            owner->unk8c_0 = false;
            owner->unk8c_1 = false;
        }
    }

    lib_object_detach_owner(this);
    func_001DD7B0();
}

/** @brief Detach the request and queue it for release. */
void FieldClass150F70::func_001DD7B0()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

/** Partial item flags with the enable bit word at offset 0x6A. */
struct FieldItemFlags
{
    u8 unk00[0x6A];
    u16 unk6a;
};

/** Partial item kind with its mode byte at offset 0xF. */
struct FieldItemKind
{
    u8 unk00[0xF];
    u8 unk0f;
};

/** Sixteen-byte item record. */
struct FieldItemRecord
{
    u8 unk00;
    u8 unk01[7];
    FieldItemFlags* unk08;
    FieldItemKind* unk0c;
};

/** Partial item count holder. */
struct FieldItemCount
{
    u32 unk00;
    s32 unk04;
};

/** Partial item table: records at offset 0x18 and their count holder at offset 0x20. */
struct FieldItemState
{
    u8 unk00[0x18];
    FieldItemRecord* unk18;
    u32 unk1c;
    FieldItemCount* unk20;
};

/** Partial owner of the item table at offset 0x7C (FieldClass150F90 layout). */
struct FieldItemOwner
{
    u8 unk00[0x7C];
    FieldItemState* unk7c;
};

/**
 * @brief Set or clear bit 12 of the flags of every unused mode-one item.
 * @param object Owner of the item table.
 * @param enabled True to set the bit, false to clear it.
 */
extern "C" void func_00203E20(FieldItemOwner* object, bool enabled)
{
    if (!object->unk7c)
    {
        return;
    }

    s32 count = object->unk7c->unk20->unk04;

    for (s32 index = 0; index < count; ++index)
    {
        FieldItemRecord* records = object->unk7c->unk18;
        FieldItemFlags* flags = records[index].unk08;

        if (records[index].unk00 == 0 && records[index].unk0c->unk0f == 1)
        {
            if (enabled)
            {
                flags->unk6a |= 0x1000;
            }
            else
            {
                flags->unk6a &= 0xEFFF;
            }
        }
    }
}

/**
 * @brief Store a byte at offset 0x83C of every kind-0x120 renderable entry of the object.
 * @param object Object owning the renderable entries.
 * @param value Byte to store.
 */
extern "C" void func_00203EB0(FieldClass150F90* object, u8 value)
{
    for (LibTransformOwner* entry =
             static_cast<LibTransformOwner*>(lib_find_renderable_entry(static_cast<LibEntryManager*>(object->unk7c), 0));
         entry != 0;
         entry = static_cast<LibTransformOwner*>(
             lib_find_next_renderable_entry(static_cast<LibEntryManager*>(object->unk7c), entry)))
    {
        if (entry->type_id == 0x120)
        {
            static_cast<LibClass173380*>(entry)->unk83c = value;
        }
    }
}

/**
 * @brief Store a flag at offset 0x83E of every kind-0x120 renderable entry of the object, and make each rebuild.
 * @param object Object owning the renderable entries.
 * @param enabled Flag to store.
 */
extern "C" void func_00203F30(FieldClass150F90* object, u8 enabled)
{
    if (object->unk7c == 0)
    {
        return;
    }

    for (LibTransformOwner* entry =
             static_cast<LibTransformOwner*>(lib_find_renderable_entry(static_cast<LibEntryManager*>(object->unk7c), 0));
         entry != 0;
         entry = static_cast<LibTransformOwner*>(
             lib_find_next_renderable_entry(static_cast<LibEntryManager*>(object->unk7c), entry)))
    {
        if (entry->type_id == 0x120)
        {
            LibClass173380* model = static_cast<LibClass173380*>(entry);
            model->unk83e = enabled;

            if (model->unk793 < 4)
            {
                model->unk793++;
            }

            model->unk795 = 1;

            for (s32 i = 0; i < 0x20; i++)
            {
                model->unk728[i] = 0;
            }

            model->unk797_1 = 1;
        }
    }
}

/** @brief Detach the object and drop its pending requests from the field context. */
void FieldClass150F90::func_001DD7B0()
{
    lib_object_detach_owner(this);
    func_0027B640(g_field_context_ref->context->unk58, unk70);
    func_0024CE80(g_field_context_ref->context->unk40, this);
}

/**
 * @brief Set the light mask of every renderable entry of the object.
 * @param object Object owning the renderable entries.
 * @param value Light mask.
 */
extern "C" void func_00204070(FieldClass150F90* object, u32 value)
{
    if (object->unk7c == 0)
    {
        return;
    }

    for (LibColorModel* entry =
             static_cast<LibColorModel*>(lib_find_renderable_entry(static_cast<LibEntryManager*>(object->unk7c), 0));
         entry != 0;
         entry = static_cast<LibColorModel*>(
             lib_find_next_renderable_entry(static_cast<LibEntryManager*>(object->unk7c), entry)))
    {
        entry->light_mask = value;
    }
}

/**
 * @brief Store a float on the scene entries of kinds 0x17-0x1A and 0x1E, recording in bit 7 at 0x8C whether it is
 * negative.
 * @param object FieldClass150F90 receiver with the scene.
 * @param value Float to apply.
 */
void func_002040E0(void* object, float value)
{
    FieldClass150F90* owner = static_cast<FieldClass150F90*>(object);
    LibEntryManager* manager = static_cast<LibEntryManager*>(owner->unk7c);

    if (!manager)
    {
        return;
    }

    if (value < 0.0f)
    {
        owner->unk8c_7 = 1;
    }
    else
    {
        owner->unk8c_7 = 0;
    }

    s32 count = manager->header->count;

    for (s32 i = 0; i < count; i++)
    {
        switch (manager->entries[i].metadata->kind)
        {
        case 0x17:
            static_cast<FieldEntryValues2040E0*>(manager->entries[i].handle)->unk50 = value;
            break;
        case 0x18:
            static_cast<FieldEntryValues2040E0*>(manager->entries[i].handle)->unk270 = value;
            break;
        case 0x19:
            static_cast<FieldEntryValues2040E0*>(manager->entries[i].handle)->unk240 = value;
            break;
        case 0x1A:
            static_cast<FieldEntryValues2040E0*>(manager->entries[i].handle)->unk240 = value;
            break;
        case 0x1E:
            static_cast<FieldEntryValues2040E0*>(manager->entries[i].handle)->unk230 = value;
            break;
        }
    }
}

/** @brief Re-apply the enable state stored in bits 5 and 6 at offset 0x8C to a loaded scene. */
void FieldClass150F90::func_00204210()
{
    if (unk7c && unk78 != 0x80)
    {
        if (!unk8c_5)
        {
            func_00204370(1, 0);
        }

        if (unk8c_6)
        {
            func_002042A0(0);
        }
    }
}

/**
 * @brief Store !enable in bit 6 at offset 0x8C, then show or hide the scene's kind-1 models of type 0x110 or 0x120.
 * @param enable Nonzero to show.
 */
void FieldClass150F90::func_002042A0(u8 enable)
{
    unk8c_6 = !enable;

    if (unk7c)
    {
        s32 count = static_cast<LibEntryManager*>(unk7c)->header->count;

        for (s32 i = 0; i < count; i++)
        {
            LibManagedEntry* entries = static_cast<LibEntryManager*>(unk7c)->entries;

            if (entries[i].metadata->kind == 1)
            {
                LibTransformOwner* object = static_cast<LibTransformOwner*>(entries[i].handle);

                if (object->type_id == 0x110 || object->type_id == 0x120)
                {
                    if (!enable)
                    {
                        object->draw_flags |= 1;
                    }
                    else
                    {
                        object->draw_flags &= ~1;
                    }
                }
            }
        }
    }
}

/**
 * @brief Show or hide the scene and, when showing, re-apply bit 6 at offset 0x8C; optionally store the setting in bit 5.
 * @param enable Nonzero to show.
 * @param update Nonzero to store !enable in bit 5 at offset 0x8C.
 */
void FieldClass150F90::func_00204370(u8 enable, s32 update)
{
    if (unk7c)
    {
        func_00472A00(static_cast<LibEntryManager*>(unk7c), !enable);

        if (enable)
        {
            func_002042A0(!unk8c_6);
        }
    }

    if (update)
    {
        unk8c_5 = !enable;
    }
}

bool FieldClass150F90::func_00204420()
{
    if (unk7c == 0)
    {
        return false;
    }

    if (unk8c_0)
    {
        return false;
    }

    return !(unk90 > 0.0f);
}

extern "C" s32 func_46F910(LibEntryManager* scene, LibEntryManager* source, s32 flag);

extern "C" void func_4A3A30(LibTransformOwner* object);

extern "C" const char D_31A828[];

/**
 * @brief Create the object's scene if it has none.
 * @param object Object to check.
 * @return True when the object has a scene.
 */
static inline bool field_object_ensure_scene(FieldClass150F90* object)
{
    if (!object->unk7c)
    {
        object->unk7c = new (0) FieldClass158820;

        if (!object->unk7c)
        {
            return false;
        }
    }

    return true;
}

/**
 * @brief Bind the object to its scene's 'POS' transform and push its orientation and position to it.
 * @param object Object to bind.
 * @return True when the scene has the transform.
 */
static inline bool field_object_bind_transform(FieldClass150F90* object)
{
    object->unk80 = lib_find_transform_entry(static_cast<LibEntryManager*>(object->unk7c), D_31A828);

    if (object->unk80)
    {
        static_cast<LibTransformOwner*>(object->unk80)->set_orientation(
            reinterpret_cast<const LibVector4*>(&object->unk30));
        object->unk20.w = 1.0f;
        static_cast<LibTransformOwner*>(object->unk80)->set_translation_vector(
            reinterpret_cast<const LibVector4*>(&object->unk20));

        if (object->unk40.x != 1.0f || object->unk40.y != 1.0f || object->unk40.z != 1.0f)
        {
            object->unk8c_4 = 1;
        }

        static_cast<LibTransformOwner*>(object->unk80)->update_transform_matrix();
    }
    else
    {
        return false;
    }

    return true;
}

/**
 * @brief Copy another object's scene into this one through a temporary renderer and bind the copy.
 * @param other Object whose scene is copied.
 * @return One on success, zero when the scene cannot be created, copied or bound.
 */
s32 FieldClass150F90::func_00204480(void* other)
{
    FieldClass150F90* source = static_cast<FieldClass150F90*>(other);

    if (!field_object_ensure_scene(this))
    {
        return 0;
    }

    unk74 = source->unk74;
    LibRenderer* renderer = new (0) LibRenderer(g_display);
    static_cast<LibScene*>(source->unk7c)->renderer = renderer;

    if (!func_46F910(static_cast<LibEntryManager*>(unk7c), static_cast<LibEntryManager*>(source->unk7c), 1))
    {
        return 0;
    }

    LibListSentinel* entry;
    LibListSentinel* next = renderer->sentinel.previous;

    for (;;)
    {
        if (&renderer->sentinel == next)
        {
            break;
        }

        entry = next;
        next = next->previous;
        lib_object_detach_owner(entry);
        static_cast<LibRenderer*>(g_renderer)->insert_node_after(g_renderer, entry, -1);
    }

    delete renderer;
    static_cast<LibScene*>(unk7c)->renderer = static_cast<LibRenderer*>(g_renderer);
    static_cast<LibScene*>(source->unk7c)->renderer = static_cast<LibRenderer*>(g_renderer);

    s32 count = static_cast<LibEntryManager*>(unk7c)->header->count;

    for (s32 i = 0; i < count; i++)
    {
        LibTransformOwner* object =
            static_cast<LibTransformOwner*>(static_cast<LibEntryManager*>(unk7c)->entries[i].handle);

        if (object && object->type_id == 0x100)
        {
            func_4A3A30(object);
        }
    }

    for (LibTransformOwner* object = static_cast<LibTransformOwner*>(
             lib_find_renderable_entry(static_cast<LibEntryManager*>(unk7c), 0));
         object != 0;
         object = static_cast<LibTransformOwner*>(
             lib_find_next_renderable_entry(static_cast<LibEntryManager*>(unk7c), object)))
    {
        func_4A3A30(object);
    }

    unk84 = source;
    unk8c_2 = 1;
    unk8c_3 = 1;
    func_004728A0(static_cast<LibEntryManager*>(unk7c),
                  static_cast<FieldClass152410*>(g_field_context_ref->context->unk14)->unk308->fog_enabled, 0);

    if (!field_object_bind_transform(this))
    {
        return 0;
    }

    return 1;
}

extern LibRenderer* D_001B6598;

extern "C" void func_472720(LibEntryManager* manager, s32 enable);

/**
 * @brief Build an object's scene objects, either straight into the main renderer or through a temporary one.
 *
 * With a temporary renderer the build runs in the resident heap when the field heap has less than 256 KB free, and
 * the built objects are moved into the main renderer afterwards. Kind-0x120 entries then get mode 2.
 * @param object Object whose scene is built.
 * @param separate True to build through a temporary renderer.
 * @param flag Build flag.
 * @return 1 on success, 0 when the renderer or the build fails.
 */
extern "C" s32 func_002047D0(FieldClass150F90* object, bool separate, s32 flag)
{
    FlushCache(0);

    if (separate)
    {
        void* heap = resident_exchange_allocation_heap(0);
        LibRenderer* renderer = new (0) LibRenderer(g_display);
        resident_exchange_allocation_heap(heap);

        if (!renderer)
        {
            return 0;
        }

        heap = resident_get_allocation_heap();
        s32 free_bytes;
        s32 used_bytes;
        resident_heap_measure(static_cast<ResidentHeap*>(g_field_context_ref->context->unk70), &free_bytes, &used_bytes);

        if (free_bytes < 0x40000)
        {
            resident_exchange_allocation_heap(0);
        }

        D_001B6598 = renderer;

        if (!lib_scene_build_objects(static_cast<LibScene*>(object->unk7c), g_display, g_update_list, g_light_list,
                                     g_display_manager, renderer, flag != 0))
        {
            D_001B6598 = 0;
            resident_exchange_allocation_heap(heap);
            return 0;
        }

        resident_exchange_allocation_heap(heap);
        D_001B6598 = 0;

        LibListSentinel* entry;
        LibListSentinel* next = renderer->sentinel.previous;

        for (;;)
        {
            if (&renderer->sentinel == next)
            {
                break;
            }

            entry = next;
            next = next->previous;
            lib_object_detach_owner(entry);
            static_cast<LibRenderer*>(g_renderer)->insert_node_after(g_renderer, entry, -1);
        }

        static_cast<LibScene*>(object->unk7c)->renderer = static_cast<LibRenderer*>(g_renderer);
        delete renderer;
    }
    else if (!lib_scene_build_objects(static_cast<LibScene*>(object->unk7c), g_display, g_update_list, g_light_list,
                                      g_display_manager, static_cast<LibRenderer*>(g_renderer), flag != 0))
    {
        return 0;
    }

    func_472720(static_cast<LibEntryManager*>(object->unk7c), 1);

    for (LibColorModel* model =
             static_cast<LibColorModel*>(lib_find_renderable_entry(static_cast<LibEntryManager*>(object->unk7c), 0));
         model != 0;
         model = static_cast<LibColorModel*>(
             lib_find_next_renderable_entry(static_cast<LibEntryManager*>(object->unk7c), model)))
    {
        if (model->type_id == 0x120)
        {
            model->unk59c = 2;
            model->unk59d_0 = 1;
        }
    }

    return 1;
}

extern "C" void func_473AA0(LibEntryManager* scene);

extern FieldClass150F90* D_001B6434;

/**
 * @brief Set the scene's fog setting, when the object has a scene.
 * @param object Object to update.
 * @param enabled Nonzero to enable fog.
 */
static inline void field_object_apply_fog(FieldClass150F90* object, s32 enabled)
{
    if (object->unk7c)
    {
        func_004728A0(static_cast<LibEntryManager*>(object->unk7c), enabled != 0, 0);
    }
}

/**
 * @brief Load the actor resource selected by its key into a fresh scene and bind the scene.
 *
 * The global light colour is kept across the build, clamped to non-negative values.
 * @param key Resource key, or -1 for no resource.
 * @return One on success or for key -1, zero when the resource, the scene build or the binding fails.
 */
s32 FieldClass150F90::func_00204A10(s32 key)
{
    if (unk7c)
    {
        func_473AA0(static_cast<LibEntryManager*>(unk7c));
    }

    unk74 = key;

    if (unk74 == -1)
    {
        return 1;
    }

    void* resource = func_00201EA0(g_field_context_ref->context->unk2c, 0x43484152, key, 0);

    if (!resource)
    {
        return 0;
    }

    if (!field_object_ensure_scene(this))
    {
        return 0;
    }

    lib_scene_use_data(static_cast<LibEntryManager*>(unk7c), (u8*)RESIDENT_ALIGN_RESOURCE(resource));
    float red = g_light_list->unk310.x;
    float green = g_light_list->unk310.y;
    float blue = g_light_list->unk310.z;
    u8 saved = D_001B655C;
    s32 flag = (unk78 & 0x90) != 0;
    D_001B6434 = this;

    if (!func_002047D0(this, !(unk78 & 0x10), flag))
    {
        return 0;
    }

    if (!(unk78 & 0x10))
    {
        func_00204370(0, 0);
    }

    D_001B6434 = 0;
    unk8c_3 = 1;
    LibLightList* lights = g_light_list;

    if (red < 0.0f)
    {
        red = 0.0f;
    }

    if (green < 0.0f)
    {
        green = 0.0f;
    }

    if (blue < 0.0f)
    {
        blue = 0.0f;
    }

    lights->unk310.x = red;
    lights->unk310.y = green;
    lights->unk310.z = blue;
    static_cast<LibRenderer*>(g_renderer)->unk4458->unk9d = saved;
    field_object_apply_fog(this, static_cast<FieldClass152410*>(g_field_context_ref->context->unk14)->unk308->fog_enabled);

    FieldClass154C10* focus = static_cast<FieldClass154C10*>(g_field_context_ref->context->unk08->current_object);

    if (focus && (focus->unk1e0 & 0x10) && !(unk78 & 0x10))
    {
        func_004724A0(static_cast<LibEntryManager*>(unk7c));
    }

    ResidentContext* context = g_field_context_ref->context;

    if (context->wait_skip_count < 2)
    {
        context->wait_skip_count = 2;
    }

    func_004728A0(static_cast<LibEntryManager*>(unk7c),
                  static_cast<FieldClass152410*>(g_field_context_ref->context->unk14)->unk308->fog_enabled, 0);

    if (!field_object_bind_transform(this))
    {
        return 0;
    }

    return 1;
}

/** @brief Create the object's scene if it has none. */
extern "C" u32 func_00204DC0(void* object)
{
    FieldClass150F90* owner = static_cast<FieldClass150F90*>(object);

    if (!owner->unk7c)
    {
        owner->unk7c = new (0) FieldClass158820;

        if (!owner->unk7c)
        {
            return 0;
        }
    }

    return 1;
}

/**
 * @brief Destroy the scene, mark the object as unloaded, clear bit 3 and reset the timer to 3.0.
 * @param value Release mode; the release ring passes zero.
 */
void FieldClass150F90::func_00204E40(s32 value)
{
    if (unk7c)
    {
        static_cast<LibEntryManager*>(unk7c)->destroy();
        unk7c = 0;
    }

    unk8c_0 = 1;
    unk8c_3 = false;
    unk80 = 0;
    unk90 = 3.0f;
}

/**
 * @brief Store the blend mode unless it is -1, then apply the blend mode and color at offset 0x50 to every renderable
 *        entry of the scene; LibClass1788B0 entries only take the color's w.
 * @param arg Blend mode, or -1 to keep the stored one.
 */
void FieldClass150F90::func_00204EC0(void* arg)
{
    if ((s32)arg != -1)
    {
        unk88 = (u32)arg;
    }

    if (unk7c)
    {
        for (LibColorModel* model =
                 static_cast<LibColorModel*>(lib_find_renderable_entry(static_cast<LibEntryManager*>(unk7c), 0));
             model;
             model = static_cast<LibColorModel*>(
                 lib_find_next_renderable_entry(static_cast<LibEntryManager*>(unk7c), model)))
        {
            if (model->type_id == 0x110)
            {
                static_cast<LibClass1788B0*>(model)->unk834 = unk50.w;
            }
            else
            {
                model->set_blend_mode(unk88);
                copy_vector(&model->color_modulation, reinterpret_cast<const LibVector4*>(&unk50));
                model->update_combined_color_factor();
            }
        }
    }
}

/** @brief Store the component product of the base color factor and the modulation. */
void LibColorModel::update_combined_color_factor()
{
    vu0_multiply_xyzw(&combined_color_factor, &base_color_factor, &color_modulation);
}

/**
 * @brief Push the object's position, rotation and scale to its bound transform.
 * @param object Object to sync.
 */
void func_00204FC0(FieldClass150F90* object)
{
    if (object->unk80)
    {
        static_cast<LibTransformOwner*>(object->unk80)->set_orientation(
            reinterpret_cast<const LibVector4*>(&object->unk30));
        object->unk20.w = 1.0f;
        static_cast<LibTransformOwner*>(object->unk80)->set_translation_vector(
            reinterpret_cast<const LibVector4*>(&object->unk20));

        if (object->unk8d_0)
        {
            static_cast<LibTransformOwner*>(object->unk80)->set_scale_vector(
                reinterpret_cast<const LibVector4*>(&object->unk40));
        }
        else if (object->unk8c_4 && object->unk7c)
        {
            if (object->unk40.x == 1.0f && object->unk40.y == 1.0f && object->unk40.z == 1.0f)
            {
                object->unk8c_4 = 0;
            }

            s32 count = static_cast<LibEntryManager*>(object->unk7c)->header->count;

            for (s32 i = 0; i < count; i++)
            {
                LibManagedEntry* entries = static_cast<LibEntryManager*>(object->unk7c)->entries;

                if (entries[i].metadata->kind == 1)
                {
                    LibTransformOwner* entry = static_cast<LibTransformOwner*>(entries[i].handle);

                    if (entry)
                    {
                        entry->set_scale_vector(reinterpret_cast<const LibVector4*>(&object->unk40));
                    }
                }
            }
        }
    }
}

/**
 * @brief Load the object again, from the source object at offset 0x84 when bit 2 at offset 0x8C is set or from its
 *        resource key otherwise, then re-apply the stored blend mode and visibility settings.
 * @return One on success, zero when the source is not ready or loading fails.
 */
s32 FieldClass150F90::func_00205140()
{
    if (unk8c_2)
    {
        if (!(unk84->unk90 <= 0.0f))
        {
            return 0;
        }

        if (!func_00204480(unk84))
        {
            return 0;
        }
    }
    else if (!func_00204A10(unk74))
    {
        return 0;
    }

    func_00204EC0((void*)unk88);

    if (unk8c_5)
    {
        func_00204370(0, 0);
    }

    if (unk8c_6)
    {
        func_002042A0(0);
    }

    if (unk8c_7)
    {
        func_002040E0(this, -1.0f);
    }

    return 1;
}

/**
 * @brief Queue a reload request once the object is marked unloaded, then count the timer at offset 0x90 down and run
 *        slot 5 when it runs out.
 */
void FieldClass150F90::update()
{
    if (unk8c_0 && !unk8c_1 && !unk8d_1 && !g_field_context_ref->context->unkdd.unk6 &&
        !g_field_context_ref->context->unkdd.unk5)
    {
        unk8c_1 = 1;
        FieldClass150F70* request = new (0) FieldClass150F70;
        request->unk14 = this;
        g_update_list->append_node(request, -1);
    }

    if (unk8c_3)
    {
        if (unk90 > 0.0f)
        {
            unk90 -= g_frame_ticks;

            if (unk90 <= 0.0f)
            {
                unk90 = 0.0f;
                func_00204210();
            }
        }
        else
        {
            unk90 -= g_frame_ticks;
        }
    }
}

/** @brief Destroy the scene, then the list object. */
FieldClass150F90::~FieldClass150F90()
{
    if (unk7c)
    {
        static_cast<LibEntryManager*>(unk7c)->destroy();
        unk7c = 0;
    }
}

FieldClass150F90::FieldClass150F90()
{
    unk7c = 0;
    unk80 = 0;
    unk84 = 0;
    unk20 = FieldVec4A(0.0f, 0.0f, 0.0f, 1.0f);
    unk40 = FieldVec4A(1.0f, 1.0f, 1.0f, 1.0f);
    unk30 = FieldVec4A(0.0f, 0.0f, 0.0f, 1.0f);
    unk60 = unk50 = FieldVec4A(1.0f, 1.0f, 1.0f, 1.0f);
    unk88 = 0;
    unk78 = 0;
    unk74 = -1;
    unk90 = 3.0f;
    unk8c_2 = 0;
    unk8c_0 = 0;
    unk8c_1 = 0;
    unk8c_3 = false;
    unk8c_4 = 0;
    unk8c_5 = 0;
    unk8c_6 = 0;
    unk8c_7 = 0;
    unk8d_0 = 0;
    unk8d_1 = 0;
}

/** @brief Destroy the request. */
FieldClass150F70::~FieldClass150F70()
{
}

/**
 * @brief Report this request's list kind.
 * @return Fourteen.
 */
s32 FieldClass150F70::get_default_list_kind()
{
    return 14;
}

/**
 * @brief Copy a vector to offset 0x20.
 * @param value Vector to copy.
 */
void FieldClass150F90::func_00205710(const FieldVec4A* value)
{
    unk20 = *value;
}

/** Model drawn only while its source is ready, with vtables D_150FE0 and D_151094 in main data. */
class FieldClass150FE0 : public LibClass1788B0
{
public:
    /** @brief Destroy the model. */
    virtual ~FieldClass150FE0();

    /**
     * @brief Build the model's packet when the shared model has a resource and the source is ready.
     * @param matrix Camera the model is drawn with.
     * @param context Draw context.
     */
    virtual void build_packet(const void* matrix, void* context);

    /**
     * @brief Virtual slot 0x100.
     * @param index Index.
     * @param matrix Matrix.
     * @param context Context.
     * @param scale Scale.
     */
    virtual void func_004C8860(s32 index, void* matrix, void* context, float scale);

    void* unk870;
    u8 unk874[0xC];
    LibMatrix44Value unk880;
};

// TODO: The original calls the LibClass1788B0 destructor here instead of inlining it like Lib does.
#pragma push
#pragma dont_inline on
/** @brief Destroy the model. */
FieldClass150FE0::~FieldClass150FE0()
{
}
#pragma pop

/**
 * @brief Report no box-culling centre.
 * @param output Unused.
 * @return Zero.
 */
s32 LibClass1788B0::get_box_cull_center(void* output)
{
    return 0;
}

/**
 * @brief Return the before packet's size.
 * @return Eleven.
 */
s32 LibClass1788B0::get_before_packet_size()
{
    return 11;
}

/**
 * @brief Return the after packet's size.
 * @return One.
 */
s32 LibClass1788B0::get_after_packet_size()
{
    return 1;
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

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_00202240", func_004C8860__16FieldClass150FE0FiPvPvf);

/**
 * @brief Build the model's packet when the shared model has a resource and the source is ready.
 * @param matrix Camera the model is drawn with.
 * @param context Draw context.
 */
void FieldClass150FE0::build_packet(const void* matrix, void* context)
{
    if (unk838->resource && func_00206280(unk870))
    {
        LibClass1788B0::build_packet(matrix, context);
    }
}

/**
 * @brief Set the blend mode, then apply it and the modulation color to every active item's model.
 * @param arg New blend mode, or -1 to keep the current one.
 */
void FieldClass1511F0::func_00204EC0(void* arg)
{
    if ((s32)arg != -1)
    {
        unk88 = (u32)arg;
    }

    for (int i = 0; i < count; i++)
    {
        if (items[i].state.unk2)
        {
            LibColorModel* model = reinterpret_cast<LibColorModel*>(items[i].target);

            if (model->type_id == 0x4008)
            {
                static_cast<LibClass1788B0*>(model)->unk834 = unk50.w;
            }
            else
            {
                model->set_blend_mode(unk88);
                copy_vector(&model->color_modulation, reinterpret_cast<const LibVector4*>(&unk50));
                model->update_combined_color_factor();
            }
        }
    }
}

/**
 * @brief Show or hide the targets of the active items with a mode.
 * @param enable Nonzero clears the targets' hidden bit; zero sets it.
 */
void FieldClass1511F0::func_002042A0(u8 enable)
{
    for (int i = 0; i < count; i++)
    {
        if (items[i].state.unk2 && items[i].state.mode())
        {
            FieldFlagTarget* target = items[i].target;

            if (enable)
            {
                target->flags &= ~1;
            }
            else
            {
                target->flags |= 1;
            }
        }
    }
}

extern "C" void func_00206200(FieldListAC* object, bool value)
{
    for (int i = 0; i < object->count; i++)
    {
        FieldItem10* item = &object->items[i];

        if (item->state.unk2)
        {
            if (value)
            {
                item->target->flags &= ~1;
            }
            else
            {
                item->target->flags |= 1;
            }
        }
    }
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_00202240", func_00206280);

/** @brief Run the item helper and clear the pending bit when an item source is present. */
void FieldClass1511F0::update()
{
    if (unka0)
    {
        func_00206280(this);
        unkad_0 = 0;
    }
}

/**
 * @brief Add a scene entry and its children to the item table, depth first, skipping unnamed entries and kinds
 * 0x17-0x1E.
 * @param owner Owner of the item table.
 * @param manager Scene whose entries to walk.
 * @param handle Entry to add, or null.
 * @param count Items already in the table.
 * @return Items in the table afterwards.
 */
extern "C" s32 func_00206840(FieldClass1511F0* owner, LibEntryManager* manager, void* handle, s32 count)
{
    if (!handle)
    {
        return count;
    }

    s32 index = lib_find_entry_index(manager, handle);

    if (index < 0)
    {
        return count;
    }

    char name[0x11];
    lib_copy_handle_entry_name(manager, handle, name);

    if (name[0] == 0)
    {
        return count;
    }

    u8 kind = manager->entries[index].metadata->kind;

    if (kind >= 0x17 && kind < 0x1F)
    {
        return count;
    }

    owner->items[count].handle = handle;
    owner->items[count].target = reinterpret_cast<FieldFlagTarget*>(new (0) FieldClass15B270);
    owner->items[count].index = index;
    s32 children = lib_get_entry_child_count(manager, owner->items[count].index);
    count++;

    for (s32 i = 0; i < children; i++)
    {
        count = func_00206840(owner, manager, lib_get_entry_child(manager, index, i), count);
    }

    return count;
}

// TODO: The game inlines this function into itself four levels deep, so I think auto-inlining was on for it.
#pragma push
#pragma auto_inline on
/**
 * @brief Count an entry's descendants.
 * @param object Unused; passed down the recursion.
 * @param manager Entry table.
 * @param entry Entry whose descendants are counted.
 * @return Number of entries below the entry.
 */
extern "C" s32 func_002069D0(void* object, LibEntryManager* manager, s32 entry)
{
    s32 total = lib_get_entry_child_count(manager, entry);
    s32 count = total;

    for (s32 i = 0; i < count; i++)
    {
        total += func_002069D0(object, manager, lib_get_entry_child_index(manager, entry, i));
    }

    return total;
}
#pragma pop

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_00202240", func_00206C10);

/** Model drawn only while its source is ready, with vtables D_1510F0 and D_1511A4 in main data. */
class FieldClass1510F0 : public LibModel
{
public:
    /** @brief Destroy the model. */
    virtual ~FieldClass1510F0();

    /**
     * @brief Build the model's packet when the source is ready.
     * @param matrix Camera the model is drawn with.
     * @param context Draw context.
     */
    virtual void build_packet(const void* matrix, void* context);

    void* unk820;
    u8 unk824[0xC];
};

/** @brief Destroy the model. */
FieldClass1510F0::~FieldClass1510F0()
{
}

/**
 * @brief Build the model's packet when the source is ready.
 * @param matrix Camera the model is drawn with.
 * @param context Draw context.
 */
void FieldClass1510F0::build_packet(const void* matrix, void* context)
{
    if (func_00206280(unk820))
    {
        LibModel::build_packet(matrix, context);
    }
}

/** @brief Destroy the model. */
FieldClass1511F0::~FieldClass1511F0()
{
}

/** @brief Release the base object, then release every item target and free the item array. */
void FieldClass1511F0::func_001DD7B0()
{
    FieldClass150F90::func_001DD7B0();

    for (int i = 0; i < count; i++)
    {
        if (items[i].target)
        {
            items[i].target->func_001DD7B0();
            items[i].target = 0;
        }
    }

    if (items)
    {
        delete[] items;
        items = 0;
    }
}

