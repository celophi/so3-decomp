#include "include_asm.h"
#include "main/resident_data.h"
#include "overlays/1067-00/attached_actor.h"
#include "overlays/1067-00/enemy_actor.h"
#include "overlays/1067-00/idle_command_list.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/1067-00/track_actor.h"
#include "overlays/1067-00/field_sounds_inlines.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/light_random.h"
#include "overlays/lib/model.h"
#include "overlays/lib/scene.h"
#include "overlays/1067-00/actor_commands.h"

typedef struct FieldKeyRecord22D6C0
{
    float key;
    float first[3];
    float second[3];
    float third[3];
} FieldKeyRecord22D6C0;

typedef struct FieldTarget22BDD0
{
    u8 unk00[0x580];
    u32 value;
} FieldTarget22BDD0;

typedef struct FieldHandle22BDD0
{
    u8 unk00[0x7C];
    FieldTarget22BDD0* target;
} FieldHandle22BDD0;

typedef struct FieldCallback22BDD0
{
    u8 unk00[0x10];
    FieldHandle22BDD0* handle;
    u8 unk14[8];
    u32 value;
} FieldCallback22BDD0;

typedef struct FieldTarget22BDF0
{
    u8 unk00[0x57C];
    u32 value;
} FieldTarget22BDF0;

typedef struct FieldHandle22BDF0
{
    u8 unk00[0x7C];
    FieldTarget22BDF0* target;
} FieldHandle22BDF0;

typedef struct FieldCallback22BDF0
{
    u8 unk00[0x10];
    FieldHandle22BDF0* handle;
    u8 unk14[8];
    u32 value;
} FieldCallback22BDF0;

typedef struct FieldTarget22C9E0
{
    u8 unk00[0x3AC];
    s32 selected;
    s32 current;
} FieldTarget22C9E0;

typedef struct FieldHandle22C9E0
{
    u8 unk00[0x7C];
    FieldTarget22C9E0* target;
} FieldHandle22C9E0;

typedef struct FieldCallback22C9E0
{
    u8 unk00[0x10];
    FieldHandle22C9E0* handle;
    u8 unk14[8];
    s32 value;
} FieldCallback22C9E0;

typedef struct FieldTarget22BC90
{
    u8 unk00[0x584];
    FieldState28F8F0* node;
} FieldTarget22BC90;

typedef struct FieldHandle22BC90
{
    u8 unk00[0x7C];
    FieldTarget22BC90* target;
} FieldHandle22BC90;

typedef struct FieldCallback22BC90
{
    u8 unk00[0x10];
    FieldHandle22BC90* handle;
    u8 unk14[8];
    u32 value;
} FieldCallback22BC90;

typedef struct FieldTarget22C860
{
    u8 unk00[0x7C];
    FieldFloatState28F00* state;
} FieldTarget22C860;

typedef struct FieldCallback22C860
{
    u8 unk00[0x10];
    FieldTarget22C860* handle;
    u8 unk14[8];
    float target;
    float duration;
} FieldCallback22C860;

typedef struct FieldFlagTarget22D110
{
    u8 unk00[0x204];
    u32 flags;
} FieldFlagTarget22D110;

typedef struct FieldFlagHandle22D110
{
    u8 unk00[0x78];
    float value;
    FieldFlagTarget22D110* target;
} FieldFlagHandle22D110;

typedef struct FieldFlagCallback22D110
{
    u8 unk00[0x10];
    FieldFlagHandle22D110* handle;
} FieldFlagCallback22D110;

typedef struct FieldHandle22D150
{
    u8 unk00[0x7C];
    FieldObject233470* target;
} FieldHandle22D150;

typedef struct FieldCallback22D150
{
    u8 unk00[0x10];
    FieldHandle22D150* handle;
    u8 unk14[8];
    float first;
    float second;
    float third;
} FieldCallback22D150;

typedef struct FieldHandle22B8F0
{
    u8 unk00[0x7C];
    void* target;
} FieldHandle22B8F0;

typedef struct FieldCallback22B8F0
{
    u8 unk00[0x10];
    FieldHandle22B8F0* handle;
    u8 unk14[8];
    u32 value;
} FieldCallback22B8F0;

typedef struct FieldCallback22BC30
{
    u8 unk00[0x10];
    FieldHandle22B8F0* handle;
    u8 unk14[8];
    s32 value;
} FieldCallback22BC30;

typedef struct FieldChild22D680
{
    u8 unk00[0x88];
    u8 value;
} FieldChild22D680;

typedef struct FieldTarget22D680
{
    u8 unk00[0x144];
    FieldChild22D680* child;
} FieldTarget22D680;

typedef struct FieldHandle22D680
{
    u8 unk00[0x78];
    float value;
    FieldTarget22D680* target;
} FieldHandle22D680;

typedef struct FieldCallback22D680
{
    u8 unk00[0x10];
    FieldHandle22D680* handle;
    u8 unk14[8];
    u8 value;
} FieldCallback22D680;

typedef struct FieldCallback22BCE0
{
    u8 unk00[0x10];
    FieldHandle22BC90* handle;
    u8 unk14[8];
    float first;
    float second;
    float third;
    float fourth;
    float fifth;
} FieldCallback22BCE0;

typedef struct FieldTarget22CA10
{
    u8 unk00[0x588];
    FieldLookAt588* node;
} FieldTarget22CA10;

typedef struct FieldHandle22CA10
{
    u8 unk00[0x7C];
    FieldTarget22CA10* target;
} FieldHandle22CA10;

typedef struct FieldCallback22CA10
{
    u8 unk00[0x10];
    FieldHandle22CA10* handle;
    u8 unk14[8];
    u32 packed;
    float x;
    float y;
    float z;
} FieldCallback22CA10;

typedef struct FieldCallback22BEC0
{
    u8 unk00[0x1C];
    s32 id;
    u32 first;
    u32 second;
    u32 third;
} FieldCallback22BEC0;

typedef struct FieldHandle22C7D0
{
    u8 unk00[0x78];
    float value;
    FieldClass155580* actor;
} FieldHandle22C7D0;

typedef struct FieldCallback22C7D0
{
    u8 unk00[0x10];
    FieldHandle22C7D0* handle;
    u8 unk14[8];
    s32 key;
    u8 data[16];
} FieldCallback22C7D0;

typedef struct FieldTarget22D180
{
    u8 unk00[0x70];
    s32 selector;
} FieldTarget22D180;

typedef struct FieldHandle22D180
{
    u8 unk00[0x78];
    float value;
    FieldTarget22D180* target;
} FieldHandle22D180;

typedef struct FieldCallback22D180
{
    u8 unk00[0x10];
    FieldHandle22D180* handle;
    u8 unk14[8];
    u32 value;
} FieldCallback22D180;

/** Partial scene entry with a flag word at offset 0x6A. */
struct FieldNamedEntry22B850
{
    u8 unk00[0x6A];
    u16 flags;
};

static inline s32 field_has_flag_22d110(FieldFlagTarget22D110* target, u32 mask)
{
    if (target->flags & mask)
    {
        return 1;
    }

    return 0;
}

FieldClass1526C0::~FieldClass1526C0()
{
}

/**
 * @brief Set or clear bit 0 of the named scene entry's flags.
 * @return One once the actor's scene is usable, zero while it is not.
 */
s32 FieldClass1526C0::execute()
{
    FieldClass152430* actor = static_cast<FieldClass152E50*>(owner)->unk7c;
    LibEntryManager* scene = static_cast<LibEntryManager*>(actor->unk7c);

    if (scene != 0 && (actor->unk8c_5 ? false : true))
    {
        FieldNamedEntry22B850* entry = static_cast<FieldNamedEntry22B850*>(lib_find_named_entry(scene, (const char*)unk1c));

        if (entry != 0)
        {
            if (unk2d_0)
            {
                entry->flags &= ~1;
            }
            else
            {
                entry->flags |= 1;
            }
        }

        return 1;
    }

    return 0;
}

/**
 * @brief Pass the command's stored word to its owning actor.
 * @return Always one.
 */
s32 FieldClass152770::execute()
{
    FieldClass152E50* list = static_cast<FieldClass152E50*>(owner);
    func_00204070(list->unk7c, unk1c);
    return 1;
}

/**
 * @brief Pass the command's stored float to its owning actor.
 * @return Always one.
 */
s32 FieldClass152790::execute()
{
    FieldClass152E50* list = static_cast<FieldClass152E50*>(owner);
    func_002040E0(list->unk7c, unk1c);
    return 1;
}

/** Partial owner whose actor is stored at offset 0x7C. */
struct FieldActorOwner22B950
{
    u8 unk00[0x7C];
    FieldClass152430* actor;
};

/** Partial script callback with its owner at offset 0x10 and flags at offset 0x1C. */
struct FieldActorCallback22B950
{
    u8 unk00[0x10];
    FieldActorOwner22B950* owner;
    u8 unk14[8];
    u32 flags;
};

/**
 * @brief Pass the callback's flag word to the owner's actor.
 * @param object Script callback.
 * @return One.
 */
extern "C" s32 func_0022B950(FieldActorCallback22B950* object)
{
    object->owner->actor->func_00226C10(object->flags);
    return 1;
}

s32 func_0022B990(FieldCallback22B8F0* object)
{
    func_00232360(static_cast<FieldClass152F00*>(object->handle->target), object->value);
    return 1;
}

/** @brief Delete the object unless the list took it. */
FieldClass1527F0::~FieldClass1527F0()
{
    if (!appended)
    {
        delete object;
        object = 0;
    }
}

/**
 * @brief Append the object to the actor's update list.
 * @return One once appended, zero while the actor has no list.
 */
s32 FieldClass1527F0::execute()
{
    FieldClass152E50* list = static_cast<FieldClass152E50*>(owner);
    FieldClass1502A0* nodes = static_cast<FieldClass150EB0*>(list->unk7c)->unk384;

    if (nodes != 0)
    {
        nodes->append_node(object, LibUpdateList::DEFAULT_NODE_KIND);
        appended = 1;
        return 1;
    }

    list->unk78 = 1.0f;
    return 0;
}

/**
 * @brief Apply each byte whose mask bit is set and whose target exists.
 * @return Always one.
 */
s32 FieldClass152810::execute()
{
    FieldClass152F00* actor = static_cast<FieldClass152F00*>(static_cast<FieldClass152E50*>(owner)->unk7c);
    FieldState28F8F0* blend = actor->unk584;
    FieldState5A0* part = actor->unk5a0;

    if ((unk20 & 1) && blend != 0)
    {
        blend->unk37 = unk1c;
    }

    if ((unk20 & 2) && part != 0)
    {
        part->unk09 = unk1c >> 8;
    }

    if ((unk20 & 4) && blend != 0)
    {
        func_0028F8F0(blend, 0.0f, (u8)(unk1c >> 16), 9);
    }

    if ((unk20 & 8) && part != 0)
    {
        part->unk0a = unk1c >> 24;
    }

    return 1;
}

s32 func_0022BC30(FieldCallback22BC30* object)
{
    func_00249AB0(object->handle->target, object->value);
    return 1;
}

/**
 * @brief Restore the selected transform parts.
 * @return Always one.
 */
s32 FieldClass152850::execute()
{
    func_00278B70(static_cast<FieldClass152E50*>(owner)->unk7c, unk1c);
    return 1;
}

s32 func_0022BC90(FieldCallback22BC90* object)
{
    FieldState28F8F0* node = object->handle->target->node;
    FieldCellTarget* child;

    if (node != 0)
    {
        node->value = object->value;
        child = node->child;

        if (child != 0 && node->value < *child->limit)
        {
            child->cell = node->value;
        }
    }

    return 1;
}

s32 func_0022BCE0(FieldCallback22BCE0* object)
{
    FieldState28F8F0* node = object->handle->target->node;

    if (node != 0)
    {
        func_0028F710(node, object->first, object->second, object->third, object->fourth, object->fifth);
    }

    return 1;
}

/**
 * @brief Look up the keyed object and attach the actor to it.
 * @return Always one.
 */
s32 FieldClass1528B0::execute()
{
    FieldClass152430* actor = static_cast<FieldClass152E50*>(owner)->unk7c;
    FieldFlaggedListObject* parent;

    if (unk1c == 0xFFFFFFFF)
    {
        parent = 0;
    }
    else
    {
        parent = func_001DEE30(static_cast<FieldFlaggedListObject*>(g_field_context_ref->context->unk04), unk1c & 0x7FFFFFFF, 0xFFFFFFFF);
    }

    s32 keep_offset = (unk1c & 0x80000000) != 0;
    func_00226CC0(actor, parent, name[0] ? name : 0, 0, keep_offset);
    return 1;
}

s32 func_0022BDD0(FieldCallback22BDD0* object)
{
    object->handle->target->value = object->value;
    return 1;
}

s32 func_0022BDF0(FieldCallback22BDF0* object)
{
    object->handle->target->value = object->value;
    return 1;
}

s32 func_0022BE10(FieldCallback22B8F0* object)
{
    func_00232730(static_cast<FieldClass150EB0*>(object->handle->target));
    return 1;
}

/**
 * @brief Wait until the actor stops turning, then start its reaction.
 * @return Zero while waiting or when the reaction does not start, otherwise one.
 */
s32 FieldClass152930::execute()
{
    FieldClass152E50* list = static_cast<FieldClass152E50*>(owner);
    FieldClass150EB0* actor = static_cast<FieldClass150EB0*>(list->unk7c);

    if (actor->is_turning())
    {
        list->unk78 = 1.0f;
        return 0;
    }

    if (!func_00232890(actor))
    {
        list->unk78 = 1.0f;
        return 0;
    }

    return 1;
}

s32 func_0022BEC0(FieldCallback22BEC0* object)
{
    func_0027C0D0(g_field_context_ref->context->unk58, object->id, object->first, 0x40,
                  object->second, object->third);
    return 1;
}

s32 func_0022BF00(FieldCallback22BEC0* object)
{
    func_0027C130(g_field_context_ref->context->unk58, object->id, object->first);
    return 1;
}

#pragma push
#pragma inline_bottom_up on
#pragma inline_depth(8)
/**
 * @brief Start the command's sound on the owning actor: a positioned sound for map actors, otherwise a sound that
 * follows the actor, named by the command unless the actor is a plain one.
 * @return Always one.
 */
s32 FieldClass152990::execute()
{
    FieldClass152430* actor = static_cast<FieldClass152E50*>(owner)->unk7c;

    if (actor->unk78 & 0x2000)
    {
        FieldClass152710* sound = new (0) FieldClass152710;

        if (!sound)
        {
            return 1;
        }

        func_0027A9D0(sound, unk1c, &actor->unk20, unk20, unk24, unk28, unk2c);
        sound->unk270 = actor->unk70;
        reinterpret_cast<FieldClass1557B0*>(g_field_context_ref->context->unk58)->append_node(sound, -1);
    }
    else if (actor->unk78 & 0x100)
    {
        FieldClass155690* sound = new (0) FieldClass155690;

        if (!sound)
        {
            return 1;
        }

        func_0027A550(reinterpret_cast<FieldState2A550*>(sound), unk1c, reinterpret_cast<const FieldSource2A550*>(actor), 0,
                      unk20, unk24, unk28, unk2c);
        reinterpret_cast<FieldClass1557B0*>(g_field_context_ref->context->unk58)->append_node(sound, -1);
    }
    else
    {
        FieldClass1526E0* sound = new FieldClass1526E0;

        if (!sound)
        {
            return 1;
        }

        func_0027A550(reinterpret_cast<FieldState2A550*>(sound), unk1c, reinterpret_cast<const FieldSource2A550*>(actor), name,
                      unk20, unk24, unk28, unk2c);
        reinterpret_cast<FieldClass1557B0*>(g_field_context_ref->context->unk58)->append_node(sound, -1);
    }

    return 1;
}
#pragma pop

/**
 * @brief Set the owning actor's blend mode and rates when it has a blend state.
 * @return Always one.
 */
s32 FieldClass1529B0::execute()
{
    FieldClass152F00* actor = static_cast<FieldClass152F00*>(static_cast<FieldClass152E50*>(owner)->unk7c);
    FieldState28F8F0* blend = actor->unk584;

    if (blend != 0)
    {
        func_0028F8F0(blend, rate, target, mode);
    }

    return 1;
}

/** Object the actor keeps in a numbered slot, with its vtable pointer after 0x14 bytes of data. */
class FieldSlotObject22C730
{
public:
    u8 unk00[0x14];

    /**
     * @brief Apply the two scalars.
     * @param first First scalar.
     * @param second Second scalar.
     */
    virtual void func_slot08(float first, float second);
};

/**
 * @brief Pass the two scalars to the actor's object in the numbered slot, or check the actor when the slot is empty.
 * @return One when the slot had an object, otherwise the actor's check.
 */
s32 FieldClass1529D0::execute()
{
    FieldClass152F00* actor = static_cast<FieldClass152F00*>(static_cast<FieldClass152E50*>(owner)->unk7c);
    FieldSlotObject22C730* slot;

    u32 index = unk1c;

    if (index < 5)
    {
        index -= 1;
        slot = static_cast<FieldSlotObject22C730*>(actor->unk590[index]);
    }
    else
    {
        index -= 5;
        slot = static_cast<FieldSlotObject22C730*>(actor->unk5a4[index]);
    }

    if (!slot)
    {
        return !!actor->func_00204420();
    }

    slot->func_slot08(unk20, unk24);
    return 1;
}

s32 func_0022C7D0(FieldCallback22C7D0* object)
{
    FieldHandle22C7D0* handle = object->handle;
    FieldClass155580* actor = handle->actor;
    FieldFlaggedListObject* node;

    if (object->key < 0)
    {
        node = 0;
    }
    else
    {
        node = func_001DEE30((FieldFlaggedListObject*)g_field_context_ref->context->unk04,
                              object->key, (u32)-1);
    }

    if (!func_00278D90(actor, node, object->data))
    {
        handle->value = 1.0f;
        return 0;
    }

    return 1;
}

s32 func_0022C860(FieldCallback22C860* object)
{
    func_00278F00(object->handle->state, object->target, object->duration);
    return 1;
}

/**
 * @brief Apply the flag and the push.
 * @return Always one.
 */
s32 FieldClass152A30::execute()
{
    FieldClass153330* actor = static_cast<FieldClass153330*>(static_cast<FieldClass152E50*>(owner)->unk7c);

    actor->func_0023D3C0(flag);
    actor->unk4b5_6 = flag;

    if (!flag)
    {
        func_0023DE30(actor, &direction, amount);
    }

    return 1;
}

extern "C" void func_00249FE0(void* object);

/** Partial object with its active bit in the byte at offset 0x4B5. */
struct FieldObject22C920
{
    u8 unk00[0x4B5];
    u8 active : 1;
    u8 unk4b5_1_7 : 7;
};

/**
 * @brief Set the active bit, calling func_00249FE0 first when it is being cleared.
 * @param object Receiver holding the active bit.
 * @param value New active bit in bit 0.
 */
extern "C" void func_0022C920(FieldObject22C920* object, u32 value)
{
    if (object->active && value == 0)
    {
        func_00249FE0(object);
    }

    object->active = value;
}

/**
 * @brief Reset the motion through slot 37 when bit 1 is set, otherwise through func_0024A750.
 * @return Always one.
 */
s32 FieldClass152A50::execute()
{
    FieldClass153330* actor = static_cast<FieldClass153330*>(static_cast<FieldClass152E50*>(owner)->unk7c);

    if (flags & 2)
    {
        actor->func_0023DE90(0);
    }
    else
    {
        func_0024A750(actor, flags);
    }

    return 1;
}

s32 func_0022C9E0(FieldCallback22C9E0* object)
{
    FieldTarget22C9E0* target = object->handle->target;
    s32 value = object->value;

    if (value == -1)
    {
        value = target->current;
    }

    target->selected = value;
    return 1;
}

s32 func_0022CA10(FieldCallback22CA10* object)
{
    FieldLookAt588* node = object->handle->target->node;
    u32 packed;
    s32 index;

    if (node == 0)
    {
        return 1;
    }

    packed = object->packed;
    index = packed & 0xFFFF;

    if (index == 0xFFFF)
    {
        index = -1;
    }

    func_0028F5B0(node, index, (packed >> 16) & 0xFF, packed >> 24, object->x, object->y, object->z);
    return 1;
}

/** Partial object a renderable link points at. */
struct FieldLinkTarget22CA90
{
    u8 unk00[0x8D];
    u8 unk8d_0 : 1;
    u8 unk8d_1 : 1;
    u8 unk8d_2_7 : 6;
};

/** Partial circular link in a renderable entry's list at offset 0x5A4. */
struct FieldLink22CA90
{
    u8 unk00[8];
    FieldLink22CA90* next;
    u8 unk0c;
    u8 unk0d;
    u8 unk0e;
    u8 unk0f;
    FieldLinkTarget22CA90* target;
};

/** Partial renderable entry of kinds 0x100 and 0x120. */
struct FieldRenderable22CA90
{
    u8 unk00[0x6C];
    u16 kind;
    u8 unk6e[0x52F];
    u8 unk59d_0 : 1;
    u8 unk59d_1 : 1;
    u8 unk59d_2_7 : 6;
    u8 unk59e[6];
    FieldLink22CA90 unk5a4;
    u8 unk5b8[0x80];
    u32 unk638;
    u8 unk63c[0x208];
    float unk844;
};

/**
 * @brief Set or clear the selected actor features.
 *
 * Each bit of the mask picks a feature: actor flag bits, visibility, motion and renderable entry settings.
 * @return One on completion, zero while the actor is not ready.
 */
s32 FieldClass152AB0::execute()
{
    FieldClass152E50* list = static_cast<FieldClass152E50*>(owner);
    FieldClass152430* actor = list->unk7c;
    u32 mask = unk1c & 0xFF9E003E;

    if (mask)
    {
        if (unk24)
        {
            actor->unk204 |= mask;
        }
        else
        {
            actor->unk204 &= ~mask;
        }
    }

    if ((unk1c & 8) && unk24)
    {
        actor->unk204 &= ~0x20003000;
    }

    if (unk1c & 1)
    {
        if (!actor->func_00204420())
        {
            list->unk78 = 1.0f;
            return 0;
        }

        actor->func_00204370(unk24, 1);
    }

    if ((unk1c & 0x10000000) && (actor->unk78 & 8))
    {
        func_002320D0(reinterpret_cast<FieldObject2320D0*>(actor), !unk24);
    }

    if ((unk1c & 0x40) && (actor->unk78 & 0x100))
    {
        func_0024DE80(reinterpret_cast<FieldClass1535B0*>(actor), unk24, unk20);
    }

    if ((unk1c & 0x80) && (actor->unk78 & 4))
    {
        FieldClass1502E0* motion = static_cast<FieldClass150EB0*>(actor)->unk3a0;

        if (motion == 0)
        {
            list->unk78 = 1.0f;
            return 0;
        }

        if (unk24)
        {
            motion->unkb4 |= 0x200;
        }
        else
        {
            motion->unkb4 &= ~0x200;
        }
    }

    if (unk1c & 0x100)
    {
        func_00203E20(reinterpret_cast<FieldItemOwner*>(actor), unk24 != 0);
    }

    if (unk1c & 0x400)
    {
        actor->func_002042A0(unk24);
    }

    if (unk1c & 0x800)
    {
        LibEntryManager* table = static_cast<LibEntryManager*>(actor->unk7c);

        if (table != 0)
        {
            for (FieldRenderable22CA90* entry = static_cast<FieldRenderable22CA90*>(lib_find_renderable_entry(table, 0));
                 entry != 0;
                 entry = static_cast<FieldRenderable22CA90*>(lib_find_next_renderable_entry(table, entry)))
            {
                if (entry->kind == 0x100)
                {
                    bool enabled = unk24 != 0;

                    if (!D_001B6550)
                    {
                        entry->unk59d_1 = enabled;
                        entry->unk59d_0 = 1;
                    }
                }
            }
        }
    }

    if (unk1c & 0x1000)
    {
        func_00203F30(actor, unk24 != 0);
    }

    if ((unk1c & 0x2000) && (actor->unk78 & 8))
    {
        LibEntryManager* table = static_cast<LibEntryManager*>(actor->unk7c);

        if (table != 0)
        {
            FieldRenderable22CA90* entry = static_cast<FieldRenderable22CA90*>(lib_find_renderable_entry(table, 0));

            while (entry != 0)
            {
                if (entry->kind == 0x100)
                {
                    FieldLink22CA90* link;
                    FieldLink22CA90* links = &entry->unk5a4;

                    if (links == 0)
                    {
                        continue;
                    }

                    entry->unk638 = 0;
                    entry->unk59d_0 = 1;

                    link = links;

                    for (;;)
                    {
                        link = link->next;

                        if (links == link)
                        {
                            break;
                        }

                        if (link->unk0f == 1)
                        {
                            link->unk0d = 1;
                            link->target->unk8d_1 = 1;
                        }
                    }
                }

                entry = static_cast<FieldRenderable22CA90*>(lib_find_next_renderable_entry(table, entry));
            }
        }
    }

    if ((unk1c & 0x4000) && (actor->unk78 & 0x20))
    {
        func_00239A10(static_cast<FieldClass152FE0*>(actor), unk24 != 0);
    }

    if ((unk1c & 0x8000) && (actor->unk78 & 8))
    {
        static_cast<FieldClass152F00*>(actor)->unk488 = unk20;
    }

    if (unk1c & 0x10000)
    {
        actor->unk8d_0 = unk24 != 0;
    }

    if (unk1c & 0x200000)
    {
        func_00203EB0(actor, unk24 ? 2 : 4);
    }

    if (unk1c & 0x400000)
    {
        LibEntryManager* table = static_cast<LibEntryManager*>(static_cast<FieldClass150F90*>(g_field_context_ref->context->unk18)->unk7c);

        if (table != 0)
        {
            for (FieldRenderable22CA90* entry = static_cast<FieldRenderable22CA90*>(lib_find_renderable_entry(table, 0));
                 entry != 0;
                 entry = static_cast<FieldRenderable22CA90*>(lib_find_next_renderable_entry(table, entry)))
            {
                if (entry->kind == 0x120)
                {
                    if (unk24)
                    {
                        entry->unk844 = unk20;
                    }
                    else
                    {
                        entry->unk844 = 10.0f;
                    }
                }
            }
        }
    }

    return 1;
}

s32 func_0022CF90(FieldFlagCallback22D110* object)
{
    FieldFlagHandle22D110* handle = object->handle;

    if (field_has_flag_22d110(handle->target, 0x400))
    {
        handle->value = 1.0f;
        return 0;
    }

    return 1;
}

/**
 * @brief Store the actor's position.
 * @param actor Actor to move.
 * @param position New position.
 */
static inline void move_actor(FieldClass152430* actor, const FieldVec4B& position)
{
    reinterpret_cast<FieldVec4B&>(actor->unk50) = position;
}

/**
 * @brief Move the actor along the line from the start to the end position over the duration.
 * @return One once the end is reached, zero while moving.
 */
s32 FieldClass152AF0::execute()
{
    FieldClass152430* actor = static_cast<FieldClass152E50*>(owner)->unk7c;

    elapsed += g_frame_ticks;

    if (!(elapsed < duration))
    {
        end.w = actor->unk50.w;
        move_actor(actor, end);
        actor->unk204 &= ~0x400;
        return 1;
    }

    FieldVec4B position;
    position = delta * (elapsed / duration);
    position += start;
    position.w = actor->unk50.w;
    move_actor(actor, position);
    actor->func_00204EC0((void*)-1);
    actor->unk204 |= 0x400;
    return 0;
}

s32 func_0022D110(FieldFlagCallback22D110* object)
{
    FieldFlagHandle22D110* handle = object->handle;

    if (field_has_flag_22d110(handle->target, 0x100))
    {
        handle->value = 1.0f;
        return 0;
    }

    return 1;
}

s32 func_0022D150(FieldCallback22D150* object)
{
    func_00233470(object->handle->target, object->first, object->second, object->third);
    return 1;
}

s32 func_0022D180(FieldCallback22D180* object)
{
    func_0026F8F0(g_field_context_ref->context->unk08->current_object, object->handle->target->selector, object->value);
    return 1;
}

s32 func_0022D1C0(FieldCallback22D180* object)
{
    if (func_0026F870(g_field_context_ref->context->unk08->current_object, object->handle->target->selector))
    {
        object->handle->value = 1.0f;
        return 0;
    }

    return 1;
}

s32 func_0022D230(FieldCallback22D180* object)
{
    func_0026FA40(g_field_context_ref->context->unk08->current_object, object->handle->target->selector, object->value);
    return 1;
}

/**
 * @brief Store the script offset on the actor and, once per FieldClass152FE0 actor, read its kind-0x38 record.
 *
 * Records with three or more words choose one of up to four listed entries at random and write the choice back.
 * @return Always one.
 */
s32 FieldClass152BB0::execute()
{
    FieldClass152430* actor = static_cast<FieldClass152E50*>(owner)->unk7c;

    actor->unk200 = unk1c;

    if (actor->unk78 & 0x20)
    {
        FieldClass152FE0* target = static_cast<FieldClass152FE0*>(actor);

        if (!target->unk69f_1)
        {
            u32* record = const_cast<u32*>(func_0020EF20(
                reinterpret_cast<FieldClass151D40*>(g_field_context_ref->context->unk38), unk1c, 0x38));

            if (record != 0)
            {
                u32 count = *(u8*)record;
                s32 key = record[1] >> 16;

                if (key == 0xFFFF)
                {
                    key = -1;
                }

                u32 id = record[1] & 0xFFFF;
                u8 extra = 0;

                if (count > 1)
                {
                    extra = record[2] >> 24;
                }

                if (count > 2)
                {
                    u8 extras[4];
                    u32 ids[4];
                    u32 n = 0;
                    u32 choice;

                    u32 low = record[3];

                    if ((low & 0xFFFF) != 0xFFFF)
                    {
                        ids[n] = low & 0xFFFF;
                        extras[n++] = record[5];
                    }

                    if ((low >> 16 & 0xFFFF) != 0xFFFF)
                    {
                        ids[n] = low >> 16 & 0xFFFF;
                        extras[n++] = record[5] >> 8;
                    }

                    u32 high = record[4];

                    if ((high & 0xFFFF) != 0xFFFF)
                    {
                        ids[n] = high & 0xFFFF;
                        extras[n++] = record[5] >> 16;
                    }

                    if ((high >> 16 & 0xFFFF) != 0xFFFF)
                    {
                        ids[n] = high >> 16 & 0xFFFF;
                        extras[n++] = record[5] >> 24;
                    }

                    u32 pick = (D_001B65B8 = 1664525L * D_001B65B8 + 1013904223L) % n;
                    id = ids[pick];
                    extra = extras[pick];
                    record[1] = (record[1] & 0xFFFF0000) | (id & 0xFFFF);
                    record[2] = (record[2] & 0xFFFFFF) | (extra << 24);
                }

                target->unk690 = id;
                target->unk694 = key;
                target->unk69c = extra;
                target->unk69f_1 = 1;
            }
        }
    }

    return 1;
}

/**
 * @brief Store the operand word at the actor's offset 0x1FC.
 * @return Always one.
 */
s32 FieldClass152BD0::execute()
{
    static_cast<FieldClass152E50*>(owner)->unk7c->unk1fc = unk1c;
    return 1;
}

/**
 * @brief Once the actor can be used, mark its node list, clear and restart it, and refresh a flagged actor.
 * @return One once applied, zero while waiting.
 */
s32 FieldClass152BF0::execute()
{
    FieldClass152E50* list = static_cast<FieldClass152E50*>(owner);
    FieldClass150EB0* actor = static_cast<FieldClass150EB0*>(list->unk7c);
    FieldClass150D50* nodes = static_cast<FieldClass150D50*>(actor->unk384);

    if (!actor->func_00204420() || !nodes)
    {
        list->unk78 = 1.0f;
        return 0;
    }

    nodes->unk8e_0 = 1;
    nodes->func_001DD730();
    func_00200300(nodes);

    if (actor->unk78 & 8)
    {
        func_00232640(reinterpret_cast<FieldObject232640*>(actor), 0);
    }

    return 1;
}

/**
 * @brief Wait until the actor can be used and its node list isn't held.
 * @return One once ready, zero while waiting.
 */
s32 FieldClass152C10::execute()
{
    FieldClass152E50* list = static_cast<FieldClass152E50*>(owner);
    FieldClass150EB0* actor = static_cast<FieldClass150EB0*>(list->unk7c);
    FieldClass150D50* nodes = static_cast<FieldClass150D50*>(actor->unk384);

    if (!actor->func_00204420() || !nodes || nodes->unk8e_3)
    {
        list->unk78 = 1.0f;
        return 0;
    }

    return 1;
}

/**
 * @brief Once the actor can be used, pass the operand to its node list and keep its low byte.
 * @return One once applied, zero while waiting.
 */
s32 FieldClass152C30::execute()
{
    FieldClass152E50* list = static_cast<FieldClass152E50*>(owner);
    FieldClass150EB0* actor = static_cast<FieldClass150EB0*>(list->unk7c);

    if (!actor->func_00204420())
    {
        list->unk78 = 1.0f;
        return 0;
    }

    func_002004E0(static_cast<FieldClass150D50*>(actor->unk384), unk1c);
    actor->unk308 = unk1c;
    return 1;
}

s32 func_0022D680(FieldCallback22D680* object)
{
    FieldHandle22D680* handle = object->handle;
    FieldChild22D680* child = handle->target->child;

    if (child != 0)
    {
        child->value = object->value;
        return 1;
    }

    handle->value = 1.0f;
    return 0;
}

/**
 * @brief Append each retained record to the actor's keyed vector list.
 * @return One on completion, zero while the actor has no list.
 */
s32 FieldClass152C70::execute()
{
    FieldClass152E50* list = static_cast<FieldClass152E50*>(owner);
    FieldClass15B950* track = static_cast<FieldClass152430*>(list->unk7c)->unk144;

    if (track != 0)
    {
        FieldKeyRecord22D6C0* record = static_cast<FieldKeyRecord22D6C0*>(unk1c);
        FieldVec4A first;
        FieldVec4A second;
        FieldVec4A third;

        first.w = 1.0f;
        second.w = 1.0f;
        third.w = 1.0f;

        for (s32 i = 0; i < unk20; i++)
        {
            float key = record->key;

            first.x = record->first[0];
            first.y = record->first[1];
            first.z = record->first[2];
            second.x = record->second[0];
            second.y = record->second[1];
            second.z = record->second[2];
            third.x = record->third[0];
            third.y = record->third[1];
            third.z = record->third[2];
            record++;
            func_002DD990(track, &first, &second, &third, key);
        }

        return 1;
    }

    list->unk78 = 1.0f;
    return 0;
}

/**
 * @brief Reset the actor's track and apply the setting once the actor allows it.
 * @return One on completion, zero while waiting.
 */
s32 FieldClass152C90::execute()
{
    FieldClass152E50* list = static_cast<FieldClass152E50*>(owner);
    FieldClass152430* actor = static_cast<FieldClass152430*>(list->unk7c);
    FieldClass15B950* track = actor->unk144;

    if (track != 0)
    {
        bool busy = actor->test_unk204(0x40);

        if (!busy || (busy && unk24_0))
        {
            track->func_002DD870(&actor->unk20.x, (unk1c & 4) != 0);
            actor->func_002039B0(unk1c, unk20);
            return 1;
        }
    }

    list->unk78 = 1.0f;
    return 0;
}

/**
 * @brief Initialize the actor setting command.
 * @param setting Byte setting to apply.
 * @param value Scalar passed to the actor.
 */
FieldClass152C90::FieldClass152C90(u8 setting, float value)
{
    unk18 = 0x10018;
    unk1c = setting;
    unk20 = value;
    unk24_0 = g_field_context_ref->context->unk38->unk4c8_0 != 0;
}

/**
 * @brief Store the mode on a FieldClass152FE0 actor and apply its scalars and optional points.
 * @return Always one.
 */
s32 FieldClass152CB0::execute()
{
    FieldClass152430* actor = static_cast<FieldClass152430*>(static_cast<FieldClass152E50*>(owner)->unk7c);

    if (actor != 0)
    {
        if (!(actor->unk78 & 0x20))
        {
            return 1;
        }

        FieldClass152FE0* target = static_cast<FieldClass152FE0*>(actor);
        target->unk69d = unk1c;

        switch (unk1c)
        {
        case 1:
            func_00239B60(target, unk20, unk28, unk24);
            break;
        case 2:
            func_00239A30(target, unk20, unk28, unk24, unk2c, unk30);
            break;
        }
    }

    return 1;
}

/**
 * @brief Move the actor from its starting position to the target over the duration.
 * @return One once the target is reached, zero while moving.
 */
s32 FieldClass152CD0::execute()
{
    FieldClass152430* actor = static_cast<FieldClass152430*>(static_cast<FieldClass152E50*>(owner)->unk7c);

    if (unk44 == 0.0f)
    {
        unk30 = actor->unk40;
        unk30.w = 1.0f;
    }

    unk44 += g_frame_ticks;

    if (!(unk44 < unk40))
    {
        actor->set_position(unk20);
        return 1;
    }

    FieldVec4A position;
    position.x = unk30.x + unk44 * (unk20.x - unk30.x) / unk40;
    position.y = unk30.y + unk44 * (unk20.y - unk30.y) / unk40;
    position.z = unk30.z + unk44 * (unk20.z - unk30.z) / unk40;
    position.w = 1.0f;
    actor->set_position(position);
    return 0;
}

/**
 * @brief Turn the actor towards the keyed object, offset by the stored vector.
 * @return Always 1.
 */
s32 FieldClass152CF0::execute()
{
    FieldClass150F90* target = reinterpret_cast<FieldClass150F90*>(
        func_001DEE30(static_cast<FieldFlaggedListObject*>(g_field_context_ref->context->unk04), unk1c, (u32)-1));
    FieldClass152430* actor = static_cast<FieldClass152E50*>(owner)->unk7c;

    if (target != 0)
    {
        const FieldVec4B& position = reinterpret_cast<const FieldVec4B&>(actor->unk20);
        FieldVec4B direction(target->unk20);
        direction = direction - position + reinterpret_cast<const FieldVec4B&>(unk30);

        if (!actor->test_unk204(2))
        {
            direction.y = 0.0f;
        }

        direction.w = 0.0f;
        func_00227740(actor, &direction, unk20);
    }

    return 1;
}

typedef struct FieldObject22E3A0
{
    u8 unk00[0x78];
    float unk78;
    FieldObject31E30* nested;
} FieldObject22E3A0;

struct FieldObject22DD50
{
    u8 unk00[0x10];
    FieldObject22E3A0* target;
    u8 unk14[8];
    float unk1c;
};

/**
 * @brief Start the turn and clear the actor's vector at offset 0x1A0.
 * @return Always one.
 */
s32 FieldClass152D10::execute()
{
    FieldClass152430* actor = static_cast<FieldClass152E50*>(owner)->unk7c;

    if (use_direction)
    {
        if (!actor->test_unk204(2))
        {
            direction.y = 0.0f;
        }

        func_00227740(actor, &direction, duration / 60.0f);
        actor->unk1a0 = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    }
    else
    {
        func_00227610(actor, heading, duration / 60.0f);
        actor->unk1a0 = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    }

    return 1;
}

s32 func_0022DD50(FieldObject22DD50* object)
{
    func_00231E30(object->target->nested, object->unk1c);
    return 1;
}

/**
 * @brief Pass the vector to the actor; FieldClass152F00 actors also get the value 10.
 * @return Always one.
 */
s32 FieldClass152D50::execute()
{
    FieldClass152430* actor = static_cast<FieldClass152E50*>(owner)->unk7c;

    actor->func_00205710(&value);

    if (actor->unk78 & 8)
    {
        func_002040E0(actor, 10.0f);
        static_cast<FieldClass152F00*>(actor)->unk568 = 10.0f;
    }

    return 1;
}

/**
 * @brief Pass the script offset and the actor's event word to the field script.
 * @return Always one.
 */
s32 FieldClass152D70::execute()
{
    FieldClass152430* actor = static_cast<FieldClass152E50*>(owner)->unk7c;

    reinterpret_cast<FieldClass151D40*>(g_field_context_ref->context->unk38)->func_0021DC60(offset, (actor->unk70 << 16) | 0x201);
    return 1;
}

/**
 * @brief Store the vector and the two floats that movement mode 1 uses.
 * @param actor Actor to update.
 * @param target Vector stored at offset 0x4F0.
 * @param first Float stored at offset 0x48C.
 * @param second Float stored at offset 0x490.
 */
static inline void set_mode1_parameters(FieldClass152F00* actor, const FieldVec4A& target, float first, float second)
{
    actor->unk4f0 = target;
    actor->unk48c = first;
    actor->unk490 = second;
}

/**
 * @brief Store the mode and copy the parameters that mode uses.
 * @return Always one.
 */
s32 FieldClass152D90::execute()
{
    FieldClass152F00* actor = static_cast<FieldClass152F00*>(static_cast<FieldClass152E50*>(owner)->unk7c);

    actor->unk5c4 = mode;

    if (actor->unk5c4 == 1)
    {
        actor->unk500.w = 0.0f;
    }

    switch (mode)
    {
    case 1:
        set_mode1_parameters(actor, unk20, unk54, unk58);
        func_00231E30(reinterpret_cast<FieldObject31E30*>(actor), unk44);
        break;
    case 2:
        actor->unk468 = unk48;
        actor->unk46c = unk4c;
        actor->unk470 = unk50;
        func_00231E30(reinterpret_cast<FieldObject31E30*>(actor), unk44);
        actor->unk3e0 = unk30;
        break;
    }

    return 1;
}

/**
 * @brief Test the states selected by the flags.
 * @return Zero while the actor is still busy, otherwise one.
 */
s32 FieldClass152DB0::execute()
{
    FieldClass152E50* list = static_cast<FieldClass152E50*>(owner);
    FieldClass152430* actor = list->unk7c;

    if (actor->unk78 & 8)
    {
        FieldClass152F00* mover = static_cast<FieldClass152F00*>(actor);
        u32 busy;
        u32 wanted;

        if (!unk20_0)
        {
            if (mover->test_unk204(0x40))
            {
                started_with_0x40 = 1;
            }
            else
            {
                started_with_0x40 = 0;
            }
        }

        if (!started_with_0x40 && mover->test_unk204(0x40))
        {
            list->unk78 = 10.0f;
            return 0;
        }

        wanted = 0;
        busy = 0;

        if (flags & 1)
        {
            wanted |= 1;

            if (mover->unk5c4 != 0)
            {
                busy |= 1;
            }
        }

        if (flags & 2)
        {
            wanted |= 2;

            if (mover->unk5c4 == 2 && mover->test_unk204(0x8000))
            {
                busy |= 2;
            }
        }

        if (flags & 4)
        {
            wanted |= 4;

            if (!mover->test_unk204(0x20003000))
            {
                busy |= 4;
            }
        }

        if (flags & 8)
        {
            wanted |= 8;

            if (!mover->test_unk204(0x4000))
            {
                busy |= 8;
            }
        }

        if (flags & 0x10)
        {
            wanted |= 0x10;

            const FieldVec4A* motion = &mover->unk180;

            if (motion->x != 0.0f || motion->y != 0.0f || motion->z != 0.0f)
            {
                busy |= 0x10;
            }
        }

        if (flags & 0x80000000)
        {
            if (busy != 0)
            {
                list->unk78 = 1.0f;
                return 0;
            }
        }
        else if (wanted != 0 && busy == wanted)
        {
            list->unk78 = 1.0f;
            return 0;
        }
    }
    else if (actor->unk78 & 0x2000)
    {
        if (actor->func_002039C0())
        {
            list->unk78 = 1.0f;
            return 0;
        }
    }

    return 1;
}

bool FieldClass1570D0::func_002039C0() const
{
    return unk2f0;
}

/**
 * @brief Wait for bit zero of the owning actor's state word to clear.
 *
 * Keep the command-list timer at one while waiting.
 * @return Zero while the bit is set, otherwise one.
 */
s32 FieldClass152DD0::execute()
{
    FieldClass152E50* owner = static_cast<FieldClass152E50*>(this->owner);
    s32 enabled = (owner->unk7c->unk204 & 1) ? 1 : 0;

    if (enabled)
    {
        owner->unk78 = 1.0f;
        return 0;
    }

    return 1;
}

/**
 * @brief Move the w component of the actor's vector at offset 0x50 towards the target over the duration.
 * @return One when complete, otherwise zero.
 */
s32 FieldClass152DF0::execute()
{
    FieldClass152430* actor = static_cast<FieldClass152E50*>(owner)->unk7c;
    FieldVec4B value(actor->unk50);
    float w;

    if (unk2c == 0.0f)
    {
        unk20 = value.w;
    }

    actor->unk204 |= 1;
    unk2c += g_frame_ticks;

    if (unk28 != 0.0f && !(unk28 <= unk2c))
    {
        w = unk20 + (unk2c * (unk1c - unk20)) / unk28;
    }
    else
    {
        w = unk1c;
    }

    value.w = w;
    // TODO: the copy's dead stack store says the vector at 0x50 is a FieldVec4B here, but FieldClass150F90 declares it
    // FieldVec4A (its constructor's chained assignment needs that).
    reinterpret_cast<FieldVec4B&>(actor->unk50) = value;
    actor->func_00204EC0((void*)unk24);

    if (unk28 <= unk2c)
    {
        actor->unk204 &= ~1;
        return 1;
    }

    return 0;
}

/**
 * @brief Initialize the scalar command.
 * @param value Target value.
 * @param word Word passed to the actor callback.
 * @param duration Duration.
 */
FieldClass152DF0::FieldClass152DF0(float value, u32 word, float duration)
{
    unk18 = 0x10013;
    unk28 = duration;
    unk2c = 0.0f;
    unk24 = word;
    unk1c = value;
}

/**
 * @brief Detach the command list's actor and invoke its removal handler.
 * @return Always one.
 */
s32 FieldClass152E10::execute()
{
    func_001DEDF0(g_field_context_ref->context->unk04, static_cast<FieldClass152E50*>(owner)->unk7c);
    return 1;
}

/**
 * @brief Store the command's value in the owning list's timer.
 * @return Always one.
 */
s32 FieldClass152E30::execute()
{
    static_cast<FieldClass152E50*>(owner)->unk78 = unk1c;
    return 1;
}

/**
 * @brief Test the timer and remaining nodes, ignoring a lone command 0x100AB.
 * @return One when the timer is active or a node other than a lone 0x100AB command remains.
 */
s32 FieldClass152E50::func_00239880()
{
    s32 count = node_count;

    if (1 < count)
    {
        return FieldClass152FA0::func_00239880();
    }

    if (unk78 > 0.0f)
    {
        return 1;
    }

    if (count == 0)
    {
        return 0;
    }

    return static_cast<FieldClass150440*>(reinterpret_cast<FieldClass150060*>(sentinel.next))->unk18 != 0x100AB;
}

inline FieldClass155690::~FieldClass155690()
{
}

FieldClass1526E0::~FieldClass1526E0()
{
}

FieldClass152710::~FieldClass152710()
{
}

/** @brief Point offset 0x50 at the embedded Lib object, clear state bit 3 and set the handle to -3. */
void FieldClass152740::func_slot24()
{
    unk50 = &unk60;
    unk4c_3 = 0;
    unk24 = -3;
}

FieldClass152770::~FieldClass152770()
{
}

FieldClass152790::~FieldClass152790()
{
}

FieldClass1527B0::~FieldClass1527B0()
{
}

FieldClass1527D0::~FieldClass1527D0()
{
}

FieldClass152810::~FieldClass152810()
{
}

FieldClass152830::~FieldClass152830()
{
}

FieldClass152850::~FieldClass152850()
{
}

FieldClass152870::~FieldClass152870()
{
}

FieldClass152890::~FieldClass152890()
{
}

FieldClass1528B0::~FieldClass1528B0()
{
}

FieldClass1528D0::~FieldClass1528D0()
{
}

FieldClass1528F0::~FieldClass1528F0()
{
}

FieldClass152910::~FieldClass152910()
{
}

FieldClass152930::~FieldClass152930()
{
}

FieldClass152950::~FieldClass152950()
{
}

FieldClass152970::~FieldClass152970()
{
}

FieldClass152990::~FieldClass152990()
{
}

FieldClass1529B0::~FieldClass1529B0()
{
}

FieldClass1529D0::~FieldClass1529D0()
{
}

FieldClass1529F0::~FieldClass1529F0()
{
}

FieldClass152A10::~FieldClass152A10()
{
}

FieldClass152A30::~FieldClass152A30()
{
}

FieldClass152A50::~FieldClass152A50()
{
}

FieldClass152A70::~FieldClass152A70()
{
}

FieldClass152A90::~FieldClass152A90()
{
}

FieldClass152AB0::~FieldClass152AB0()
{
}

FieldClass152AD0::~FieldClass152AD0()
{
}

FieldClass152AF0::~FieldClass152AF0()
{
}

FieldClass152B10::~FieldClass152B10()
{
}

FieldClass152B30::~FieldClass152B30()
{
}

FieldClass152B50::~FieldClass152B50()
{
}

FieldClass152B70::~FieldClass152B70()
{
}

FieldClass152B90::~FieldClass152B90()
{
}

FieldClass152BB0::~FieldClass152BB0()
{
}

FieldClass152BD0::~FieldClass152BD0()
{
}

FieldClass152BF0::~FieldClass152BF0()
{
}

FieldClass152C10::~FieldClass152C10()
{
}

FieldClass152C30::~FieldClass152C30()
{
}

FieldClass152C50::~FieldClass152C50()
{
}

FieldClass152C90::~FieldClass152C90()
{
}

FieldClass152CB0::~FieldClass152CB0()
{
}

FieldClass152CD0::~FieldClass152CD0()
{
}

FieldClass152CF0::~FieldClass152CF0()
{
}

FieldClass152D10::~FieldClass152D10()
{
}

FieldClass152D30::~FieldClass152D30()
{
}

FieldClass152D50::~FieldClass152D50()
{
}

FieldClass152D70::~FieldClass152D70()
{
}

FieldClass152D90::~FieldClass152D90()
{
}

FieldClass152DB0::~FieldClass152DB0()
{
}

FieldClass152DD0::~FieldClass152DD0()
{
}

FieldClass152DF0::~FieldClass152DF0()
{
}

FieldClass152E10::~FieldClass152E10()
{
}

FieldClass152E30::~FieldClass152E30()
{
}
