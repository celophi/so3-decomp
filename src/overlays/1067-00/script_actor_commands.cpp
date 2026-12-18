#include "include_asm.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/light.h"
#include "overlays/1067-00/attached_actor.h"
#include "overlays/1067-00/enemy_actor.h"
#include "overlays/1067-00/resource_loader_list.h"
#include "overlays/1067-00/idle_command_list.h"
#include "overlays/1067-00/track_actor.h"
#include "sdk/main/libkernl_00121940.h"
#include "sdk/main/libc_guess_00137290.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "sdk/main/libc_guess_0013CD50.h"
#include "overlays/lib/heap_probe.h"
#include "main/resident_data.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/lib/quaternion.h"
#include "overlays/1067-00/field_light.h"
#include "overlays/1067-00/script_field_commands_inlines.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/1067-00/script_actor_commands.h"
#include "overlays/1067-00/retained_field.h"

void func_4D9F40(FieldWordAt210*, const FieldWordAt210*);

extern u32 D_001B65B4;

/** Named-actor base with table 0x15AC40 and native extent 0x4E0. */
class FieldNamedActorBase : public FieldRigidBody
{
public:
    /** @brief Destroy the inherited actor. */
    virtual ~FieldNamedActorBase();

    u32 unk4c0;
    char unk4c4[17];
    u8 unk4d5;
};

/** Actor created by the native 0x0024C0B0 constructor. */
class FieldNamedActor : public FieldNamedActorBase
{
public:
    /**
     * @brief Allocate through the Lib heap.
     * @param size Allocation size.
     * @return Storage or null.
     */
    static void* operator new(u32 size);

    /**
     * @brief Release through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);

    /** @brief Initialize the actor and its named resource state. */
    FieldNamedActor();

    /** @brief Release the named resource state and inherited actor. */
    virtual ~FieldNamedActor();

    /**
     * @brief Bind a named resident object and its settings.
     * @param name Object name.
     * @param first First scalar setting.
     * @param mask Setting mask.
     * @param duration Duration setting.
     * @return One when found, zero otherwise.
     */
    s32 bind_resident_object(const char* name, float first, u32 mask, float duration);

    u8 unk4e0[0xB2];
    u8 unk592;
};

/** Partial owner of two deferred-release queues. */
struct FieldDeferredQueues
{
    u8 unk00[0x14];
    s32 unk14;
    s32 unk18;
    u8 unk1c[0x204];
    s32 unk220;
    s32 unk224;

    /**
     * @brief Test whether either queue contains pending entries.
     * @return Whether an entry remains.
     */
    bool has_pending() const
    {
        s32 next = unk18 + 1;

        if (next >= 128)
        {
            next = 0;
        }

        if (unk14 != next)
        {
            return true;
        }

        next = unk224 + 1;

        if (next >= 128)
        {
            next = 0;
        }

        if (unk220 != next)
        {
            return true;
        }

        return false;
    }
};

/** Partial context containing the resource and callback managers. */
struct FieldContextResourceManagers
{
    u8 unk00[0x2C];
    FieldResourceList14* resources;
    void* unk30;
    void* callbacks;
};

/** Packed coordinates whose fourth word identifies the actor. */
struct FieldRuntimePosition16
{
    float x;
    float y;
    float z;
    s32 key;

    /**
     * @brief View the four raw slots as vector data.
     * @return Reference to the packed data.
     */
    const FieldVec4A& vector() const
    {
        return *(const FieldVec4A*)this;
    }
} __attribute__((aligned(16)));

/** Partial resource section containing the table of packed actor positions. */
struct FieldRuntimePositions
{
    u8 unk00[0x7E0];
    FieldRuntimePosition16 positions[256];
    u8 count;
    u8 unk17e1[2];
    u8 mode;
};

/** Partial resident receiver tested before the actor is created. */
struct FieldResidentTimer90
{
    u8 unk00[0x90];
    float unk90;
};

struct FieldScriptCursorS8 { u8 pad[0x548]; s8* current; };
struct FieldScriptCursorU32
{
    s32 func_001F2420();

    /**
     * @brief Queue a FieldClass1527B0 command with the operand word on the selected object.
     * @return Always one.
     */
    s32 func_001F2750();

    /**
     * @brief Wait while the selected callback or a matching byte-buffer loader requires suspension.
     * @return Zero while waiting, otherwise one.
     */
    s32 func_001F29A0();

    /**
     * @brief Queue a FieldClass1527D0 command with the operand word on the selected object.
     * @return Always one.
     */
    s32 func_001F2F30();

    /**
     * @brief Move the selected actor to a keyed object's position and heading, optionally syncing their animation frames.
     * @return Always one.
     */
    s32 func_001F3020();

    /**
     * @brief Queue a packed byte command on the selected object.
     * @param count Number of operand words; the mask defaults to 3 without a second word.
     * @return Always one.
     */
    s32 func_001F31D0(u32 count);

    /**
     * @brief Queue a FieldClass152830 command with the operand word on the selected object.
     * @return Always one.
     */
    s32 func_001F32F0();

    /**
     * @brief Queue a transform restore on the selected object's command list.
     * @return Always one.
     */
    s32 func_001F3AD0();

    /**
     * @brief Queue a FieldClass152870 command with the operand word on the selected object.
     * @return Always one.
     */
    s32 func_001F3BA0();

    /**
     * @brief Queue a FieldClass152890 command with four scalars and a converted word on the selected object.
     * @return Always one.
     */
    s32 func_001F3C70();

    /**
     * @brief Queue an attach-to-keyed-object command on the selected object.
     * @param count Number of operand words; without a name the name is cleared.
     * @return Always one.
     */
    s32 func_001F3DE0(u32 count);

    /**
     * @brief Queue a FieldClass1528D0 command with the operand word on the selected object.
     * @return Always one.
     */
    s32 func_001F3F20();

    /**
     * @brief Queue a FieldClass1528F0 command with the operand word on the selected object.
     * @return Always one.
     */
    s32 func_001F3FF0();

    /**
     * @brief Clear the selected actor's animation key and second command list, then reset its state.
     * @return Always one.
     */
    s32 func_001F40C0();

    /**
     * @brief Queue a FieldClass152910 command on the selected object.
     * @return Always one.
     */
    s32 func_001F4120();

    /**
     * @brief Queue a FieldWaitThenReactCommand reaction command on the selected object.
     * @return Always one.
     */
    s32 func_001F41D0();

    /**
     * @brief Queue a FieldClass152950 command with four operand words on the selected object.
     * @return Always one.
     */
    s32 func_001F4280();

    /**
     * @brief Queue a FieldClass152970 command with two operand words on the selected object.
     * @return Always one.
     */
    s32 func_001F43B0();

    /**
     * @brief Queue a FieldClass152990 command with five operand words and an optional name on the selected object.
     * @param count Number of operand words.
     * @return Always one.
     */
    s32 func_001F44A0(u32 count);

    /**
     * @brief Queue a FieldClass1529B0 rate command on the selected object.
     * @param count Number of operand words.
     * @return Always one.
     */
    s32 func_001F4640(u32 count);

    /**
     * @brief Set the selected actor's word at offset 0x5C0, or reset it and set its two bytes.
     * @param count Number of operand words.
     * @return Always one.
     */
    s32 func_001F4770(u32 count);

    /**
     * @brief Queue a FieldClass1529D0 command with a word and two scalars on the selected object.
     * @return Always one.
     */
    s32 func_001F4880();

    /**
     * @brief Queue a FieldClass1529F0 command with a word and a vector on the selected object.
     * @return Always one.
     */
    s32 func_001F4A40();

    /**
     * @brief Queue a FieldClass152A10 command on the selected object, defaulting its scalar to the object's.
     * @param count Number of operand words.
     * @return Always one.
     */
    s32 func_001F4B60(u32 count);

    /**
     * @brief Queue a FieldFlagPushCommand push command on the selected object.
     * @param count Number of operand words.
     * @return Always one.
     */
    s32 func_001F4CF0(u32 count);

    /**
     * @brief Queue a FieldResetMotionCommand command with the operand flags on the selected object.
     * @return Always one.
     */
    s32 func_001F4E60();

    /**
     * @brief Queue a FieldClass152A70 command with the operand word on the selected object.
     * @return Always one.
     */
    s32 func_001F4F30();

    /**
     * @brief Queue a FieldClass152A90 command on the selected object; a zero duration becomes effectively endless.
     * @param count Number of operand words.
     * @return Always one.
     */
    s32 func_001F5000(u32 count);

    /**
     * @brief Queue a FieldClass152AD0 command on the selected object.
     * @return Always one.
     */
    s32 func_001F51B0();

    /**
     * @brief Queue a FieldClass152AF0 colour fade on the selected object.
     * @param count Number of operand words; fewer than three starts from the object's colour.
     * @return Always one.
     */
    s32 func_001F5260(u32 count);

    /**
     * @brief Queue a FieldClass152B50 command with the optional operand word on the selected object.
     * @param count Number of operand words.
     * @return Always one.
     */
    s32 func_001F5650(u32 count);

    /**
     * @brief Queue a FieldClass152B70 command on the selected object.
     * @return Always one.
     */
    s32 func_001F5730();

    /**
     * @brief Queue a FieldClass152B90 command with the optional operand word on the selected object.
     * @param count Number of operand words.
     * @return Always one.
     */
    s32 func_001F57E0(u32 count);

    /**
     * @brief Queue a FieldClass152BB0 command with the operand word on the selected object.
     * @return Always one.
     */
    s32 func_001F58C0();

    /**
     * @brief Queue a FieldClass152BD0 command with the operand word on the selected object.
     * @return Always one.
     */
    s32 func_001F5990();

    /**
     * @brief Queue a FieldClass152B10 command on the selected object.
     * @return Always one.
     */
    s32 func_001F5A60();

    /**
     * @brief Queue a FieldClass152B30 command with an angle in degrees and two scalars on the selected object.
     * @return Always one.
     */
    s32 func_001F5B10();

    /**
     * @brief Queue a FieldClass152BF0 command on the selected object.
     * @return Always one.
     */
    s32 func_001F5C70();

    /**
     * @brief Queue a FieldSetTimerCommand timer command on the selected object's second command list.
     * @return Always one.
     */
    s32 func_001F5D20();

    /**
     * @brief Queue a FieldClass152C10 command on the selected object.
     * @return Always one.
     */
    s32 func_001F5E20();

    /**
     * @brief Clear the selected actor's second list, then queue one command per five operand words that adds an
     *        animation command to it.
     * @param count Number of operand words.
     * @return Zero while the actor is busy or has no animation list, otherwise one.
     */
    s32 func_001F5FB0(u32 count);

    /**
     * @brief Queue a FieldClass152AB0 command with a word, a flag and an optional scalar on the selected object.
     * @param count Number of operand words.
     * @return Always one.
     */
    s32 func_001F6270(u32 count);

    /**
     * @brief Queue a FieldClass152CB0 command with optional scalars and point list on the selected object.
     * @param count Number of operand words.
     * @return Always one.
     */
    s32 func_001F63A0(u32 count);

    /**
     * @brief Queue a FieldClass152CD0 move-to-point command on the selected object.
     * @return Always one.
     */
    s32 func_001F65A0();

    /**
     * @brief Queue a FieldClass152CF0 command with a word, a duration and an optional vector on the selected object.
     * @param count Number of operand words.
     * @return Always one.
     */
    s32 func_001F66D0(u32 count);

    /**
     * @brief Queue a FieldTurnCommand turn towards a heading or a direction on the selected object.
     * @param count Number of operand words; two selects the heading form.
     * @return Always one.
     */
    s32 func_001F6870(u32 count);

    /**
     * @brief Queue a FieldClass152D30 timed command on the selected object.
     * @return Always one.
     */
    s32 func_001F6B30();

    /**
     * @brief Queue a FieldSetVectorCommand command with three integer components on the selected object.
     * @return Always one.
     */
    s32 func_001F6C50();

    /**
     * @brief Queue a FieldSelectEventCommand command with the operand offset on the selected object.
     * @return Always one.
     */
    s32 func_001F6D40();

    /**
     * @brief Queue a FieldMovementModeCommand mode command with the parameters its mode uses on the selected object.
     * @param count Number of operand words.
     * @return Always one.
     */
    s32 func_001F6E10(u32 count);

    /**
     * @brief Queue a FieldWaitMovementCommand command with the optional operand flags on the selected object.
     * @param count Number of operand words.
     * @return Always one.
     */
    s32 func_001F72A0(u32 count);

    /**
     * @brief Queue a FieldClass152C50 command with the operand byte on the selected object.
     * @return Always one.
     */
    s32 func_001F73A0();

    /**
     * @brief Create a FieldEnemyActor actor unless its event flag is set or a previously selected actor is waiting.
     * @param count Number of operands supplied; a ninth operand selects the event flag.
     * @return Zero while the previous actor is waiting, otherwise one.
     */
    s32 func_001F87F0(u32 count);

    u8 unk00[0x14];
    float unk14;
    u8 unk18[0x408];
    u32 unk420;
    u8 unk424[0x124];
    u32* current;
};

/** Partial actor view containing its command list and status flags. */
struct FieldActorCommandState
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x1D];
    u8 unk8d_0 : 1;
    u8 unk8d_1 : 1;
    u8 unk8d_2_7 : 6;
    u8 unk8e[0x36];
    FieldCommandList commands;
    u8 unk140[0x244];
    FieldUpdateList* unk384;
    u8 unk388[8];
    float unk390;
    u8 unk394[0x16C];
    FieldObject* unk500[24];
    u8 unk560[0x30];
    u8 unk590_0_6 : 7;
    u8 unk590_7 : 1;
    u8 unk591[0x33];
    u8 unk5c4;
    u8 unk5c5[8];
    u8 unk5cd_0 : 1;
    u8 unk5cd_1 : 1;
    u8 unk5cd_2 : 1;
    u8 unk5cd_3 : 1;
    u8 unk5cd_4_7 : 4;

    /**
     * @brief Test the command-wait flags.
     * @return True when bit two is clear or bit three is set.
     */
    bool test_unk5cd() const
    {
        if (!unk5cd_2)
        {
            return true;
        }

        if (unk5cd_3)
        {
            return true;
        }

        return false;
    }
};

struct FieldContext18F2420 { u8 unk00[0x18]; void* target; };
struct FieldFloatA4 { u8 pad[0xA4]; float value; };
struct FieldPair57C { u8 pad[0x57C]; FieldFloatA4* first; FieldFloatA4* second; };
struct FieldFloat1F8 { u8 pad[0x1F8]; float value; };
struct FieldByte5C8 { u8 pad[0x5C8]; u8 value; };
struct FieldFlags208 { u8 pad[0x208]; u32 flags; };
struct FieldScriptVec { u8 pad[0x428]; float x; float y; float z; u32 flags; };
struct FieldSourceVec { u8 pad[0x20]; float x; float y; float z; u8 rest[0x44]; u32 flags; };
struct FieldRecord20 {
    u32 unk0;
    u32 value4;
    u8 flag8 : 1;
    u8 other8 : 7;
    u8 pad9[3];
    s32 indexC;
    u32 value10;
    u8 byte14;
    u8 byte15;
    u8 flag160 : 1;
    u8 flag161 : 1;
    u8 flag162 : 1;
    u8 other16 : 5;
    u8 pad17[9];
};

struct FieldRecords {
    u8 pad0[0x1C];
    FieldRecord20* records;
    u32 value20;
    s32 count;
    u8 pad28[5];
    u8 byte2D;
    u8 byte2E;
    u8 byte2F;
};

/**
 * @brief Test whether a resident actor still has pending commands.
 * @return True when a matching actor has pending commands.
 */
static inline bool field_actor_commands_pending()
{
    FieldListLinks* list = (FieldListLinks*)g_field_context_ref->context->object_manager;
    FieldListLinks* node = list;

    for (;;)
    {
        node = node->next;

        if (list == node)
        {
            break;
        }

        FieldObject* actor = static_cast<FieldObject*>(node);

        if (actor->type_flags & 8)
        {
            FieldActorCommandState* state = (FieldActorCommandState*)actor;

            if (state->test_unk5cd() && state->commands.is_finished())
            {
                return true;
            }
        }
    }

    return false;
}

/**
 * @brief Read the buffer address, aligning it to 128 bytes unless a record flag exempts it.
 * @param record Resource record.
 * @return Buffer address.
 */
static inline u32 field_record_buffer_address(FieldRecord20* record)
{
    if (record->flag8 || record->flag162)
    {
        return record->value4;
    }

    return (record->value4 + 127) & ~0x7F;
}

/** @brief Destroy the callback object. */
FieldClass150630::~FieldClass150630()
{
}

/** @brief Apply the packed callback fields, then unlink and release this object. */
void FieldClass150630::update()
{
    g_display_manager->set_display_effect(g_display, unk18 != 0, unk19 != 0, unk1a != 0, unk1c, 0xFFFFFF);
    lib_object_detach_owner(this);
    release();
}

/**
 * @brief Report this object's default list kind.
 * @return Always 16.
 */
s32 FieldClass150630::get_default_list_kind()
{
    return 16;
}

/** @brief Unlink the callback and add it to the resident queue. */
void FieldClass150630::release()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

/** @brief Destroy the queue object. */
FieldClass150650::~FieldClass150650()
{
}

/** @brief Unlink and add this object to the resident queue. */
void FieldClass150650::release()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

s32 func_001F2070(FieldScriptCursorF32* cursor)
{
    FieldPair57C* pair = (FieldPair57C*)reinterpret_cast<FieldScriptContext*>(cursor)->find_owner();
    float value = *cursor->current;
    pair->first->value = value;
    pair->second->value = value;
    return 1;
}

/**
 * @brief Apply the script setting to each listed object with type bit 0x20.
 * @param cursor Script operands.
 * @return Always one.
 */
s32 apply_flag_to_selected(FieldScriptCursorU32* cursor)
{
    FieldListLinks* head = (FieldListLinks*)g_field_context_ref->context->object_manager;
    FieldListLinks* current = head;

    while (true)
    {
        current = current->next;

        if (head == current)
        {
            break;
        }

        FieldObject* object = static_cast<FieldObject*>(current);

        if (object->type_flags & 0x20)
        {
            object->set_models_visible((*cursor->current & 1) != 0);
        }
    }

    return 1;
}

/**
 * @brief Queue the selected channel with the script value and flags.
 * @param cursor Script operands and channel selection.
 * @return Always one.
 */
s32 queue_selected_channel(FieldScriptCursorU32* cursor)
{
    reinterpret_cast<FieldScriptContext*>(cursor)->find_owner();
    float value = *(float*)cursor->current++;
    u32 flags = *cursor->current;
    FieldClass150F50* object = new(0) FieldClass150F50;

    if (object == 0)
    {
        cursor->unk14 = 1.0f;
        return 1;
    }

    object->unk14 = (cursor->unk420 >> 16) & 0xFFFF;
    object->unk18 = value;
    object->unk1c = flags;
    g_update_list->append_node(object, -1);
    return 1;
}

/**
 * @brief Apply and store the script setting for each listed object with type bit 0x20.
 * @param cursor Script operands.
 * @return Always one.
 */
s32 apply_flag_to_each_selected(FieldScriptCursorU32* cursor)
{
    FieldListLinks* head = (FieldListLinks*)g_field_context_ref->context->object_manager;
    FieldListLinks* current = head;

    while (true)
    {
        current = current->next;

        if (head == current)
        {
            break;
        }

        FieldObject* object = static_cast<FieldObject*>(current);

        if (object->type_flags & 0x20)
        {
            object->set_visible((*cursor->current & 1) != 0, 1);
        }
    }

    return 1;
}

/**
 * @brief Queue the resource-key setting on the selected object's command list.
 * @param cursor Script operands and object selection.
 * @return Always one.
 */
s32 queue_resource_key(FieldScriptCursorU32* cursor)
{
    FieldActorCommandState* owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(cursor)->find_owner();
    FieldResourceKeyCommand* object = new FieldResourceKeyCommand((*cursor->current & 1) != 0, cursor->current + 1);

    if (object == 0)
    {
        cursor->unk14 = 1.0f;
        return 1;
    }

    owner->commands.append_node(object, -1);
    return 1;
}

s32 func_001F23E0(FieldScriptCursorF32* cursor)
{
    FieldFloat1F8* state = (FieldFloat1F8*)reinterpret_cast<FieldScriptContext*>(cursor)->find_owner();
    state->value = *cursor->current;
    return 1;
}

s32 FieldScriptCursorU32::func_001F2420()
{
    FieldContext18F2420* context = (FieldContext18F2420*)g_field_context_ref->context;

    if (context->target != 0)
    {
        func_00220150(context->target, (*current & 1) != 0);
    }

    return 1;
}

/**
 * @brief Queue the target word on the selected object's command list.
 * @param cursor Script operands and object selection.
 * @return Always one.
 */
s32 queue_script_word(FieldScriptCursorU32* cursor)
{
    FieldActorCommandState* owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(cursor)->find_owner();
    FieldStoreWordCommand* object = new FieldStoreWordCommand(*cursor->current);

    if (object == 0)
    {
        cursor->unk14 = 1.0f;
        return 1;
    }

    owner->commands.append_node(object, -1);
    return 1;
}

/**
 * @brief Queue the target float on the selected object's command list.
 * @param cursor Script operands and object selection.
 * @return Always one.
 */
s32 queue_script_float(FieldScriptCursorU32* cursor)
{
    FieldActorCommandState* owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(cursor)->find_owner();
    FieldStoreFloatCommand* object = new FieldStoreFloatCommand(*(float*)cursor->current);

    if (object == 0)
    {
        cursor->unk14 = 1.0f;
        return 1;
    }

    owner->commands.append_node(object, -1);
    return 1;
}

/**
 * @brief Fill the selected actor resource slots.
 * @param cursor Script key operands.
 * @param count Number of operands to consume.
 * @return Always one.
 */
s32 fill_actor_resource_slots(FieldScriptCursorU32* cursor, u32 count)
{
    FieldObjectManager* list;
    FieldActorCommandState* owner;
    owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(cursor)->find_owner();
    s32 enabled = (*cursor->current & 0x80000000) != 0;
    s32 index = 0;
    list = static_cast<FieldObjectManager*>(g_field_context_ref->context->object_manager);

    while (index < count)
    {
        FieldObject* found = list->find_object_by_id(*(u16*)cursor->current, 0x800);

        if (found && index < 24)
        {
            owner->unk500[index] = found;
            owner->unk590_7 = enabled != 0;
        }

        index++;
        cursor->current++;
    }

    return 1;
}

/**
 * @brief Queue a FieldClass1527B0 command with the operand word on the selected object.
 * @return Always one.
 */
s32 FieldScriptCursorU32::func_001F2750()
{
    FieldActorCommandState* owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();
    FieldClass1527B0* command = new FieldClass1527B0(*current);

    if (command == 0)
    {
        unk14 = 1.0f;
        return 1;
    }

    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Wait for pending releases, then remove the requested resource entries.
 * @param cursor Script resource operands.
 * @param count Operand count.
 * @return Zero while waiting, otherwise one.
 */
s32 remove_resource_entries(FieldScriptCursorU32* cursor, u32 count)
{
    FieldDeferredQueues* queues = (FieldDeferredQueues*)g_field_context_ref->context->release_rings;

    if (queues->has_pending())
    {
        cursor->unk14 = 1.0f;
        return 0;
    }

    u32 key = *cursor->current++;
    FieldContextResourceManagers* context = (FieldContextResourceManagers*)g_field_context_ref->context;
    FieldResourceList14* resources = context->resources;

    if (count > 1)
    {
        s32 remaining = count - 1;

        while (remaining > 0)
        {
            u32 first = *cursor->current++;
            u32 second = *cursor->current++;
            destroy_matching_listed(resources, first, second, key);
            remaining -= 2;
        }
    }
    else if (key != 0xFFFFFFFF)
    {
        release_node_by_key(context->callbacks, key, 0);
    }

    return 1;
}

/**
 * @brief Wait while the selected callback or a matching byte-buffer loader requires suspension.
 * @return Zero while waiting, otherwise one.
 */
s32 FieldScriptCursorU32::func_001F29A0()
{
    u32 key = *current;
    FieldContextResourceManagers* context = (FieldContextResourceManagers*)g_field_context_ref->context;
    u8 status = callback_state_for_key(context->callbacks, key, 0);

    switch (status)
    {
    case 0xFE:
    {
        FieldResourceLoaderList* manager = static_cast<FieldResourceLoaderList*>(g_field_context_ref->context->loader_list);
        FieldListLinks* node = reinterpret_cast<FieldListLinks*>(&static_cast<LibUpdateList&>(*manager));

        while (true)
        {
            node = node->next;

            if (reinterpret_cast<FieldListLinks*>(&static_cast<LibUpdateList&>(*manager)) == node)
            {
                break;
            }

            FieldClass152270* loader = static_cast<FieldClass152270*>(node);
            u8 kind = loader->get_load_kind();

            if (!kind && key == loader->unk38)
            {
                unk14 = 1.0f;
                return 0;
            }
        }

        return 1;
    }
    case 5:
        return 1;
    case 0xFF:
    {
        FieldResourceLoaderList* manager = static_cast<FieldResourceLoaderList*>(g_field_context_ref->context->loader_list);
        FieldListLinks* node = reinterpret_cast<FieldListLinks*>(&static_cast<LibUpdateList&>(*manager));

        while (true)
        {
            node = node->next;

            if (reinterpret_cast<FieldListLinks*>(&static_cast<LibUpdateList&>(*manager)) == node)
            {
                break;
            }

            FieldClass152270* loader = static_cast<FieldClass152270*>(node);
            u8 kind = loader->get_load_kind();

            if (!kind && key == loader->unk38)
            {
                unk14 = 1.0f;
                return 0;
            }
        }
    }

        break;
    default:
        unk14 = 1.0f;
        return 0;
    }

    return 1;
}

/**
 * @brief Create and register the selected resource loader without advancing the operand.
 * @param cursor Script key operand.
 * @return Always one.
 */
s32 create_resource_loader(FieldScriptCursorU32* cursor)
{
    s32 key = *cursor->current;
    FieldScriptResourceLoader* loader = new FieldScriptResourceLoader;
    point_loader_at_file(loader, key);
    FieldResourceLoaderList* manager = (FieldResourceLoaderList*)g_field_context_ref->context->loader_list;
    LibUpdateList& list = *manager;
    list.append_node(loader, -1);
    return 1;
}

/** @brief Release the scene-resource records and destroy the inherited loader. */
FieldClass152270::~FieldClass152270()
{
    release_requests();
}

/** @brief Construct the common resource-loader state and clear its scene descriptor. */
FieldClass152270::FieldClass152270()
{
    unk3c = 0;
    load_kind = 4;
}

/**
 * @brief Reset request slots, counts, and the completion callback.
 * Existing buffer addresses are cleared without freeing their storage.
 * @param state Loader view containing the allocated slots and their capacity.
 */
void field_reset_scene_resource_requests(FieldRecords* state)
{
    if (state->records != 0)
    {
        for (s32 i = 0; i < state->count; ++i)
        {
            FieldRecord20& record = state->records[i];
            record.indexC = -1;
            record.value4 = 0;
            record.value10 = 0;
            record.flag160 = 0;
            record.flag161 = 1;
            record.flag8 = 0;
            record.flag162 = 0;
            record.byte14 = 0;
            record.byte15 = 0;
        }
    }

    state->value20 = 0;
    state->byte2F = 0;
    state->byte2D = 0;
    state->byte2E = 0;
}

s32 func_001F2EB0(FieldScriptCursorU32* cursor, u32 count)
{
    D_001B65B4 = *cursor->current;
    g_field_context_ref->context->unkd4 = *cursor->current;
    return 1;
}

s32 func_001F2EE0(void* object) { return 1; }

s32 func_001F2EF0(FieldScriptCursorS8* cursor)
{
    void* state = reinterpret_cast<FieldScriptContext*>(cursor)->find_owner();
    func_00232090((FieldObject232090*)state, *cursor->current);
    return 1;
}

/**
 * @brief Queue a FieldClass1527D0 command with the operand word on the selected object.
 * @return Always one.
 */
s32 FieldScriptCursorU32::func_001F2F30()
{
    FieldActorCommandState* owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();
    FieldClass1527D0* command = new FieldClass1527D0(*current);

    if (command == 0)
    {
        unk14 = 1.0f;
        return 1;
    }

    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Move the selected actor to a keyed object's position and heading, optionally syncing their animation frames.
 * @return Always one.
 */
s32 FieldScriptCursorU32::func_001F3020()
{
    FieldAnimatedActor* actor = (FieldAnimatedActor*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();
    u32 key = *current++;
    u32 flags = *current;
    FieldAnimatedActor* other =
        (FieldAnimatedActor*)static_cast<FieldObjectManager*>(g_field_context_ref->context->object_manager)->find_object_by_id(key, 2);

    actor->set_position(&other->position);
    set_rotation_and_facing(actor, &other->rotation, 0.0f);

    if ((flags & 1) && (actor->type_flags & 8) && (other->type_flags & 8))
    {
        FieldMotionNode* source = other->motion_list->unk7c;
        FieldMotionNode* target = actor->motion_list->unk7c;
        float length = source->unk14->unk64;
        target->unk2c = field_wrap(source->unk2c, length);
    }

    return 1;
}

s32 func_001F3120(FieldScriptCursorS32* cursor, u32 count)
{
    void* state = reinterpret_cast<FieldScriptContext*>(cursor)->find_owner();

    if (*cursor->current == -1) {
        release_attached_resources(static_cast<FieldCharacterActor*>(state));
    } else {
        for (u32 i = 0; i < count; ++i) {
            s32 value = *cursor->current++;
            load_alternative_model(static_cast<FieldCharacterActor*>(state), value);
        }
    }

    return 1;
}

/**
 * @brief Queue a packed byte command on the selected object.
 * @param count Number of operand words; the mask defaults to 3 without a second word.
 * @return Always one.
 */
s32 FieldScriptCursorU32::func_001F31D0(u32 count)
{
    FieldActorCommandState* owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();
    u32 value = *current++;
    u32 mask = 3;

    if (count > 1)
    {
        mask = *current;
    }

    FieldPackedBytesCommand* command = new FieldPackedBytesCommand(value, mask);

    if (command == 0)
    {
        unk14 = 1.0f;
        return 1;
    }

    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a FieldClass152830 command with the operand word on the selected object.
 * @return Always one.
 */
s32 FieldScriptCursorU32::func_001F32F0()
{
    FieldActorCommandState* owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();
    FieldClass152830* command = new FieldClass152830(*current);

    if (command == 0)
    {
        unk14 = 1.0f;
        return 1;
    }

    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * Light with vtable D_150670 in main data, created by the script command at 0x1F33E0. Its transform slots point at
 * this overlay's copies.
 */
class FieldClass150670 : public LibLight
{
public:
    virtual ~FieldClass150670();

    /**
     * @brief Allocate through the Lib heap.
     * @param size Allocation size.
     * @return Storage or null.
     */
    static void* operator new(u32 size);

    /**
     * @brief Release storage through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);

    /**
     * @brief Default transform hook that performs no work.
     */
    virtual void render();

    /**
     * @brief Store the translation coordinates and mark the transform dirty.
     * @param x Horizontal translation.
     * @param y Vertical translation.
     * @param z Third translation component.
     */
    virtual void set_translation(float x, float y, float z);

    /**
     * @brief Copy the translation vector and mark the transform dirty.
     * @param value Translation vector to copy.
     */
    virtual void set_translation_vector(const LibVector4* value);

    /**
     * @brief Copy the translation vector and mark the transform dirty.
     * @param value Translation vector to copy.
     */
    virtual void copy_translation(const LibVector4* value);

    /**
     * @brief Build the rotation quaternion from three angles and mark the transform dirty.
     * @param x First rotation angle.
     * @param y Second rotation angle.
     * @param z Third rotation angle.
     */
    virtual void set_rotation(float x, float y, float z);

    /**
     * @brief Build the rotation quaternion from an angle vector and mark the transform dirty.
     * @param value Rotation angles to convert.
     */
    virtual void set_rotation_vector(const LibVector4* value);

    /**
     * @brief Build the rotation quaternion from an angle vector and mark the transform dirty.
     * @param value Rotation angles to convert.
     */
    virtual void convert_rotation(const LibVector4* value);

    /**
     * @brief Copy the rotation quaternion and mark the transform dirty.
     * @param value Quaternion to copy.
     */
    virtual void set_orientation(const LibVector4* value);

    /**
     * @brief Copy the rotation quaternion and mark the transform dirty.
     * @param value Quaternion to copy.
     */
    virtual void copy_orientation(const LibVector4* value);

    /**
     * @brief Store the quaternion components and mark the transform dirty.
     * @param x First quaternion component.
     * @param y Second quaternion component.
     * @param z Third quaternion component.
     * @param w Scalar quaternion component.
     */
    virtual void set_orientation_components(float x, float y, float z, float w);

    /**
     * @brief Store the scale components and mark the transform dirty.
     * @param x Horizontal scale factor.
     * @param y Vertical scale factor.
     * @param z Third scale factor.
     */
    virtual void set_scale(float x, float y, float z);

    /**
     * @brief Copy the scale vector and mark the transform dirty.
     * @param value Scale vector to copy.
     */
    virtual void set_scale_vector(const LibVector4* value);

    /**
     * @brief Copy the scale vector and mark the transform dirty.
     * @param value Scale vector to copy.
     */
    virtual void copy_scale(const LibVector4* value);

    /**
     * @brief Clear the inherited state byte.
     */
    virtual void set_default_draw_bucket();

    /**
     * @brief Default output hook that returns zero.
     * @param output Caller output; unused.
     * @return Zero.
     */
    virtual s32 get_box_cull_center(void* output);

    /**
     * @brief Test whether the supplied value is negative.
     * @param value Value to test.
     * @param mode Additional caller mode; unused.
     * @return One if the value is negative, otherwise zero.
     */
    virtual s32 set_fade_alpha(float value, float mode);

    /**
     * @brief Read the stored translation vector.
     * @return Pointer to the translation vector.
     */
    virtual const LibVector4* get_bounding_sphere();

    /**
     * @brief Default matrix hook that performs no work.
     * @param matrix Caller matrix; unused.
     * @param context Caller context; unused.
     */
    virtual void build_packet(const void* matrix, void* context);

    /**
     * @brief Return the default transform creation result.
     * @return Null.
     */
    virtual LibTransformOwner* clone();

    /**
     * @brief Default receiver hook that performs no work.
     */
    virtual void release_clone();

    /**
     * @brief Read the additional local translation.
     * @return Stored translation vector; only xyz is used to build the offset matrix.
     */
    virtual const LibVector4* get_offset_translation() const;

    /**
     * @brief Read the additional local rotation.
     * @return Stored quaternion in x, y, z, w order.
     */
    virtual const LibVector4* get_offset_rotation() const;

    /**
     * @brief Read the additional local scale.
     * @return Stored scale vector; only xyz is used to build the offset matrix.
     */
    virtual const LibVector4* get_offset_scale() const;

    /**
     * @brief Return the object transformation matrix.
     * @return Transformation matrix.
     */
    virtual const LibMatrix44Value* get_transform_matrix();

    /**
     * @brief Copy the look-at target and inherited transform state.
     * @param source Transform to copy.
     */
    virtual void copy_look_at_state(const LibLookAtTransform* source);

    u8 unk2a0[0x10];
};

/**
 * @brief Create a light-following actor and its light from the script operands.
 * @return Always one.
 */
s32 FieldScriptCommandState::create_light_actor()
{
    FieldAttachedActor* actor = new FieldAttachedActor;

    if (!actor)
    {
        return 1;
    }

    LibLight* light = new FieldClass150670;

    if (!light)
    {
        return 1;
    }

    actor->object_id = *unk548++;
    LibVector4 position;
    position.x = (float)(s32)*unk548++;
    position.y = (float)(s32)*unk548++;
    position.z = (float)(s32)*unk548++;
    light->set_translation_vector(&position);
    light->kind = *(const u8*)unk548;
    light->unk28b = *unk548++ >> 8;
    field_light_update_attenuation(light);
    light->mask = *unk548++;
    u32 flags = *unk548++;

    if (flags & 0x1)
    {
        light->unk28d = 1;
    }
    else
    {
        light->unk28d = 0;
    }

    if (flags & 0x4)
    {
        light->unk290 = 1;
    }
    else
    {
        light->unk290 = 0;
    }

    if (flags & 0x10)
    {
        light->unk288 = 1;
    }
    else
    {
        light->unk288 = 0;
    }

    if (flags & 0x20)
    {
        light->unk289 = 1;
    }
    else
    {
        light->unk289 = 0;
    }

    if (flags & 0x40)
    {
        light->unk28e = 1;
    }
    else
    {
        light->unk28e = 0;
    }

    if (flags & 0x80)
    {
        light->unk28a = 1;
    }
    else
    {
        light->unk28a = 0;
    }

    if (flags & 0x100)
    {
        light->unk28c = 1;
    }
    else
    {
        light->unk28c = 0;
    }

    light->color.w = *(const float*)unk548++;
    u32 color = *unk548++;
    light->color.x = (float)(color & 0xFF) / 255.0f;
    light->color.y = (float)((color >> 8) & 0xFF) / 255.0f;
    light->color.z = (float)((color >> 16) & 0xFF) / 255.0f;
    float near = *(const float*)unk548++;
    light->unk268 = *(const float*)unk548++;
    field_light_update_attenuation(light);
    float range = *(const float*)unk548++;
    light->unk284 = *(const float*)unk548++;
    light->cone_angle = *(const float*)unk548++;
    func_004C9BA0(light);
    light->unk278 = *(const float*)unk548++;
    func_004C9BA0(light);
    light->unk274 = near;
    light->unk27c = range;
    field_light_update_attenuation(light);
    g_light_list->append_node(light, -1);
    actor->unk3a0 = light;
    actor->bind_transform(light);
    ((LibUpdateList*)g_field_context_ref->context->object_manager)->append_node(actor, -1);
    return 1;
}

/** @brief Leave the element uninitialized. */
inline LibClass173490Entry::LibClass173490Entry()
{
}

/**
 * @brief Set all four components to one value.
 * @param value Value for every component.
 */
inline LibClass173490Entry::LibClass173490Entry(float value)
{
    x = value;
    y = value;
    z = value;
    w = value;
}

/** @brief Set the vector to (0, 0, 0, 1). */
inline void LibClass173490Entry::set_identity()
{
    *(unsigned __int128*)this = 0;
    w = 1.0f;
}

/**
 * @brief Set the light's transform type ID.
 * @param type Type ID.
 */
inline void LibLight::set_light_type(u32 type)
{
    type_id = type;
}

// TODO: Lib keeps this constructor out of line, but the light constructor copy here inlines it, so it is only inline
// in this unit.
/** @brief Initialize the transform without a look-at target or roll. */
inline LibLookAtTransform::LibLookAtTransform()
{
    look_at_target = 0;
    roll_angle = 0.0f;
}

// TODO: The game calls this constructor from func_001F33E0 and keeps this copy after it, so its body only follows
// that caller here.
/** @brief Start as a white type-3 light with the default cone and ranges, every mask bit and no direction. */
inline LibLight::LibLight() : color(1.0f)
{
    cone_angle = 40.0f;
    packed_intensity = 0.0f;
    unk268 = 480.0f;
    unk274 = 0.0f;
    unk278 = 44.0f;
    unk27c = 1.0f;
    unk288 = 0;
    unk289 = 0;
    unk28a = 0;
    unk28b = 0;
    unk28c = 0;
    unk28d = 0;
    unk28e = 0;
    enabled = 0;
    unk290 = 0;
    unk291 = 0;
    kind = 0;
    mask = 7;
    set_light_type(3);
    direction.set_identity();
}

/** @brief Destroy the look-at transform and its transform base. */
inline LibLookAtTransform::~LibLookAtTransform()
{
}

/**
 * @brief Queue a transform restore on the selected object's command list.
 * @return Always one.
 */
s32 FieldScriptCursorU32::func_001F3AD0()
{
    FieldActorCommandState* owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();
    FieldRestoreTransformCommand* command = new FieldRestoreTransformCommand(*current);
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a FieldClass152870 command with the operand word on the selected object.
 * @return Always one.
 */
s32 FieldScriptCursorU32::func_001F3BA0()
{
    FieldActorCommandState* owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();
    FieldClass152870* command = new FieldClass152870(*current);
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a FieldClass152890 command with four scalars and a converted word on the selected object.
 * @return Always one.
 */
s32 FieldScriptCursorU32::func_001F3C70()
{
    FieldActorCommandState* owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();
    float first = *(float*)current++;
    float second = *(float*)current++;
    float third = *(float*)current++;
    float fourth = *(float*)current++;
    float fifth = *current;
    FieldClass152890* command = new FieldClass152890(first, second, third, fourth, fifth);
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue an attach-to-keyed-object command on the selected object.
 * @param count Number of operand words; without a name the name is cleared.
 * @return Always one.
 */
s32 FieldScriptCursorU32::func_001F3DE0(u32 count)
{
    FieldObject* owner = (FieldObject*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();
    u32 key = *current++;

    if (owner->type_flags & 0x2000)
    {
        key |= 0x80000000;
    }

    FieldAttachActorCommand* command = new FieldAttachActorCommand(key, count > 1 ? (const char*)current : 0);
    ((FieldActorCommandState*)owner)->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a FieldClass1528D0 command with the operand word on the selected object.
 * @return Always one.
 */
s32 FieldScriptCursorU32::func_001F3F20()
{
    FieldActorCommandState* owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();
    FieldClass1528D0* command = new FieldClass1528D0(*current);
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a FieldClass1528F0 command with the operand word on the selected object.
 * @return Always one.
 */
s32 FieldScriptCursorU32::func_001F3FF0()
{
    FieldActorCommandState* owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();
    FieldClass1528F0* command = new FieldClass1528F0(*current);
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Clear the selected actor's animation key and second command list, then reset its state.
 * @return Always one.
 */
s32 FieldScriptCursorU32::func_001F40C0()
{
    FieldCharacterActor* actor = (FieldCharacterActor*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();
    actor->saved_motion.unk54 = -1;

    if (actor->idle_commands != 0)
    {
        actor->idle_commands->release_nodes();
    }

    actor->play_idle_motion();
    return 1;
}

/**
 * @brief Queue a FieldClass152910 command on the selected object.
 * @return Always one.
 */
s32 FieldScriptCursorU32::func_001F4120()
{
    FieldActorCommandState* owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();
    FieldClass152910* command = new FieldClass152910;
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a FieldWaitThenReactCommand reaction command on the selected object.
 * @return Always one.
 */
s32 FieldScriptCursorU32::func_001F41D0()
{
    FieldActorCommandState* owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();
    FieldWaitThenReactCommand* command = new FieldWaitThenReactCommand;
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a FieldClass152950 command with four operand words on the selected object.
 * @return Always one.
 */
s32 FieldScriptCursorU32::func_001F4280()
{
    FieldActorCommandState* owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();
    u32 first = *current++;
    u32 second = *current++;
    u32 third = *current++;
    u32 fourth = *current++;
    FieldClass152950* command = new FieldClass152950(first, second, third, fourth);
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a FieldClass152970 command with two operand words on the selected object.
 * @return Always one.
 */
s32 FieldScriptCursorU32::func_001F43B0()
{
    FieldActorCommandState* owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();
    u32 first = *current++;
    u32 second = *current++;
    FieldClass152970* command = new FieldClass152970(first, second);
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a FieldClass152990 command with five operand words and an optional name on the selected object.
 * @param count Number of operand words.
 * @return Always one.
 */
s32 FieldScriptCursorU32::func_001F44A0(u32 count)
{
    FieldActorCommandState* owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();
    u32 first = *current++;
    u32 second = *current++;
    u32 third = *current++;
    u32 fourth = *current++;
    u32 fifth = *current++;
    const char* name = 0;

    if (count > 5)
    {
        name = (const char*)current;
    }

    FieldClass152990* command = new FieldClass152990(first, second, third, fourth, fifth, name);
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a FieldClass1529B0 rate command on the selected object.
 * @param count Number of operand words.
 * @return Always one.
 */
s32 FieldScriptCursorU32::func_001F4640(u32 count)
{
    FieldActorCommandState* owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();
    float rate = *(float*)current++;
    s32 mode = *current++;
    float target = count > 2 ? *(float*)current : 0.0f;
    FieldClass1529B0* command = new FieldClass1529B0(rate, mode, target);
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Set the selected actor's word at offset 0x5C0, or reset it and set its two bytes.
 * @param count Number of operand words.
 * @return Always one.
 */
s32 FieldScriptCursorU32::func_001F4770(u32 count)
{
    FieldCharacterActor* actor = (FieldCharacterActor*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();

    if (actor == 0 || !(actor->type_flags & 8))
    {
        return 1;
    }

    s32 first = *current++;
    s32 second = *current++;
    s32 word = -1;

    if (count > 2)
    {
        word = *current;
    }

    if (word != -1)
    {
        actor->step_sound = word;
    }
    else
    {
        actor->step_sound = -1;

        if (first >= 0)
        {
            actor->step_ground_kind = first;
        }

        if (second >= 0)
        {
            actor->step_sound_bank = second;
        }
    }

    return 1;
}

s32 func_001F4840(FieldScriptCursorS32* cursor)
{
    FieldByte5C8* state = (FieldByte5C8*)reinterpret_cast<FieldScriptContext*>(cursor)->find_owner();
    state->value = *cursor->current;
    return 1;
}

/**
 * @brief Queue a FieldClass1529D0 command with a word and two scalars on the selected object.
 * @return Always one.
 */
s32 FieldScriptCursorU32::func_001F4880()
{
    FieldActorCommandState* owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();
    u32 value = *current++;
    float first = *(float*)current++;
    float second = *current;
    FieldClass1529D0* command = new FieldClass1529D0(value, first, second);
    owner->commands.append_node(command, -1);
    return 1;
}

s32 func_001F49C0(FieldScriptCursorU32* cursor)
{
    FieldFlags208* state = (FieldFlags208*)reinterpret_cast<FieldScriptContext*>(cursor)->find_owner();

    if (state == 0) {
        return 1;
    }

    u32* operand = cursor->current++;
    u32 mask = *operand;

    if (*cursor->current & 1) {
        state->flags |= mask;
    } else {
        state->flags &= ~mask;
    }

    return 1;
}

/**
 * @brief Queue a FieldClass1529F0 command with a word and a vector on the selected object.
 * @return Always one.
 */
s32 FieldScriptCursorU32::func_001F4A40()
{
    FieldActorCommandState* owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();
    u32 value = *current++;
    FieldVec4A vector;
    vector.x = *(float*)current++;
    vector.y = *(float*)current++;
    vector.z = *(float*)current;
    FieldClass1529F0* command = new FieldClass1529F0(value, vector);
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a FieldClass152A10 command on the selected object, defaulting its scalar to the object's.
 * @param count Number of operand words.
 * @return Always one.
 */
s32 FieldScriptCursorU32::func_001F4B60(u32 count)
{
    FieldActorCommandState* owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();
    float second = *current++;
    float first;

    if (count > 1)
    {
        first = *(float*)current++;
    }
    else
    {
        first = owner->unk390;
    }

    FieldClass152A10* command = new FieldClass152A10(first, second);
    owner->commands.append_node(command, -1);
    return 1;
}

s32 func_001F4CA0(FieldScriptVec* cursor)
{
    FieldSourceVec* state = (FieldSourceVec*)reinterpret_cast<FieldScriptContext*>(cursor)->find_owner();
    cursor->x = state->x;
    cursor->y = state->y;
    cursor->z = state->z;
    cursor->flags = state->flags;
    return 1;
}

/**
 * @brief Store the flag and the push, normalising the direction with a fourth component of one.
 * @param flag Flag.
 * @param amount Push amount.
 * @param direction Push direction.
 */
inline FieldFlagPushCommand::FieldFlagPushCommand(bool flag, float amount, const FieldVec4A& direction)
{
    unk18 = 0x100A6;
    this->flag = flag;
    this->amount = amount;
    this->direction = direction;
    this->direction.w = 1.0f;
    func_004CF640(&this->direction.x);
}

/**
 * @brief Queue a FieldFlagPushCommand push command on the selected object.
 * @param count Number of operand words.
 * @return Always one.
 */
s32 FieldScriptCursorU32::func_001F4CF0(u32 count)
{
    FieldActorCommandState* owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();
    bool flag = *current++ != 0;
    float amount = 0.0f;
    FieldVec4A direction(0.0f, 0.0f, 0.0f, 0.0f);

    if (count > 1)
    {
        float* operands = (float*)current;
        amount = operands[0];
        direction.x = operands[1];
        direction.y = operands[2];
        direction.z = operands[3];
    }

    FieldFlagPushCommand* command = new FieldFlagPushCommand(flag, amount, direction);
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a FieldResetMotionCommand command with the operand flags on the selected object.
 * @return Always one.
 */
s32 FieldScriptCursorU32::func_001F4E60()
{
    FieldActorCommandState* owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();
    FieldResetMotionCommand* command = new FieldResetMotionCommand(*current);
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a FieldClass152A70 command with the operand word on the selected object.
 * @return Always one.
 */
s32 FieldScriptCursorU32::func_001F4F30()
{
    FieldActorCommandState* owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();
    FieldClass152A70* command = new FieldClass152A70(*current);
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a FieldClass152A90 command on the selected object; a zero duration becomes effectively endless.
 * @param count Number of operand words.
 * @return Always one.
 */
s32 FieldScriptCursorU32::func_001F5000(u32 count)
{
    FieldActorCommandState* owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();
    u32 value = *current++;
    float duration = 500.0f;
    float first = 1.0f;
    float second = first;

    if (count > 1)
    {
        duration = *current++;

        if (duration == 0.0f)
        {
            duration = 9999999.0f;
        }

        if (count > 2)
        {
            first = *(float*)current++;

            if (count > 3)
            {
                second = *(float*)current;
            }
        }
    }

    FieldClass152A90* command = new FieldClass152A90(value, duration, first, second);
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a FieldClass152AD0 command on the selected object.
 * @return Always one.
 */
s32 FieldScriptCursorU32::func_001F51B0()
{
    FieldActorCommandState* owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();
    FieldClass152AD0* command = new FieldClass152AD0;
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Read three packed colour bytes as a vector of fractions of 256.
 * @param cursor Cursor whose next word supplies the bytes.
 * @param vector Receives the three components.
 */
static inline void read_packed_color(FieldScriptCursorU32* cursor, FieldVec4A& vector)
{
    u32 packed = *cursor->current++;
    vector.x = (packed & 0xFF) / 256.0f;
    vector.y = ((packed >> 8) & 0xFF) / 256.0f;
    vector.z = ((packed >> 16) & 0xFF) / 256.0f;
}

// TODO: The game calls FieldVec4B's and the command base's inline helpers here instead of inlining them, which only
// an inline depth of one reproduces; I don't know what the original did here.
#pragma push
#pragma inline_depth(1)
/**
 * @brief Queue a FieldClass152AF0 colour fade on the selected object.
 * @param count Number of operand words; fewer than three starts from the object's colour.
 * @return Always one.
 */
s32 FieldScriptCursorU32::func_001F5260(u32 count)
{
    FieldActorCommandState* owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();
    FieldVec4A from;
    FieldVec4A to;

    if (count > 2)
    {
        read_packed_color(this, from);
    }
    else
    {
        from = owner->unk60;
    }

    read_packed_color(this, to);
    float duration = *current;
    FieldClass152AF0* command = new FieldClass152AF0(from, to, duration);
    owner->commands.append_node(command, -1);
    return 1;
}
#pragma pop

/**
 * @brief Queue a FieldClass152B50 command with the optional operand word on the selected object.
 * @param count Number of operand words.
 * @return Always one.
 */
s32 FieldScriptCursorU32::func_001F5650(u32 count)
{
    FieldActorCommandState* owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();
    u32 value = 0;

    if (count)
    {
        value = *current;
    }

    FieldClass152B50* command = new FieldClass152B50(value);
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a FieldClass152B70 command on the selected object.
 * @return Always one.
 */
s32 FieldScriptCursorU32::func_001F5730()
{
    FieldActorCommandState* owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();
    FieldClass152B70* command = new FieldClass152B70;
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a FieldClass152B90 command with the optional operand word on the selected object.
 * @param count Number of operand words.
 * @return Always one.
 */
s32 FieldScriptCursorU32::func_001F57E0(u32 count)
{
    FieldActorCommandState* owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();
    u32 value = 0;

    if (count)
    {
        value = *current;
    }

    FieldClass152B90* command = new FieldClass152B90(value);
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a FieldClass152BB0 command with the operand word on the selected object.
 * @return Always one.
 */
s32 FieldScriptCursorU32::func_001F58C0()
{
    FieldActorCommandState* owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();
    FieldClass152BB0* command = new FieldClass152BB0(*current);
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a FieldClass152BD0 command with the operand word on the selected object.
 * @return Always one.
 */
s32 FieldScriptCursorU32::func_001F5990()
{
    FieldActorCommandState* owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();
    FieldClass152BD0* command = new FieldClass152BD0(*current);
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a FieldClass152B10 command on the selected object.
 * @return Always one.
 */
s32 FieldScriptCursorU32::func_001F5A60()
{
    FieldActorCommandState* owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();
    FieldClass152B10* command = new FieldClass152B10;
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a FieldClass152B30 command with an angle in degrees and two scalars on the selected object.
 * @return Always one.
 */
s32 FieldScriptCursorU32::func_001F5B10()
{
    FieldActorCommandState* owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();
    float angle = *current++ * 6.2831855f / 360.0f;
    float first = *(float*)current++;
    float second = *(float*)current;
    FieldClass152B30* command = new FieldClass152B30(angle, first, second);
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a FieldClass152BF0 command on the selected object.
 * @return Always one.
 */
s32 FieldScriptCursorU32::func_001F5C70()
{
    FieldActorCommandState* owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();
    FieldClass152BF0* command = new FieldClass152BF0;
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a FieldSetTimerCommand timer command on the selected object's second command list.
 * @return Always one.
 */
s32 FieldScriptCursorU32::func_001F5D20()
{
    FieldActorCommandState* owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();
    FieldSetTimerCommand* command = new FieldSetTimerCommand(*current);
    owner->unk384->append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a FieldClass152C10 command on the selected object.
 * @return Always one.
 */
s32 FieldScriptCursorU32::func_001F5E20()
{
    FieldActorCommandState* owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();
    FieldClass152C10* command = new FieldClass152C10;
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a FieldClass152C30 command with the optional operand word on the selected object.
 * @param cursor Operands and object selection.
 * @param count Number of operand words.
 * @return Always one.
 */
s32 func_001F5ED0(FieldScriptCursorU32* cursor, u32 count)
{
    FieldActorCommandState* owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(cursor)->find_owner();
    u32 value = 0;

    if (count)
    {
        value = *cursor->current;
    }

    FieldClass152C30* command = new FieldClass152C30(value);
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Clear the selected actor's second list, then queue one command per five operand words that adds an
 *        animation command to it.
 * @param count Number of operand words.
 * @return Zero while the actor is busy or has no animation list, otherwise one.
 */
s32 FieldScriptCursorU32::func_001F5FB0(u32 count)
{
    FieldCharacterActor* owner = (FieldCharacterActor*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();

    if (!owner->is_active() && !owner->is_streamed)
    {
        unk14 = 1.0f;
        return 0;
    }

    if (!owner->idle_commands)
    {
        unk14 = 1.0f;
        return 0;
    }

    owner->idle_commands->release_nodes();
    count /= 5;

    for (u32 i = 0; i < count; i++)
    {
        s32 mode = *current++;
        u32 key = *current++;
        float speed = *(float*)current++;
        float start = *(float*)current++;
        float blend = *(float*)current++;
        FieldStartAnimationCommand* animation = new FieldStartAnimationCommand(key, mode, speed, start, blend, 0.0f, 0);
        FieldHandToUpdateListCommand* command = new FieldHandToUpdateListCommand(animation);

        if (!command)
        {
            return 1;
        }

        owner->commands.append_node(command, -1);
    }

    return 1;
}

/**
 * @brief Queue a FieldClass152AB0 command with a word, a flag and an optional scalar on the selected object.
 * @param count Number of operand words.
 * @return Always one.
 */
s32 FieldScriptCursorU32::func_001F6270(u32 count)
{
    FieldActorCommandState* owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();
    u32 value = *current++;
    bool flag = *current++ != 0;
    float scalar = 0.0f;

    if (count > 2)
    {
        scalar = *(float*)current++;
    }

    FieldClass152AB0* command = new FieldClass152AB0(value, scalar, flag);
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a FieldClass152CB0 command with optional scalars and point list on the selected object.
 * @param count Number of operand words.
 * @return Always one.
 */
s32 FieldScriptCursorU32::func_001F63A0(u32 count)
{
    FieldActorCommandState* owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();
    u32 value = *current++;
    float first = 0.0f;
    float second = first;
    float third = first;
    u32 point_count = 0;
    u32* points = 0;

    if (count > 1)
    {
        first = *current++;
        second = *(float*)current++;
        third = *current++;

        if (count > 4)
        {
            points = current;
            point_count = (count - 4) / 3;
        }
    }

    FieldClass152CB0* command = new FieldClass152CB0(value, first, second, third, point_count, points);
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a FieldClass152CD0 move-to-point command on the selected object.
 * @return Always one.
 */
s32 FieldScriptCursorU32::func_001F65A0()
{
    FieldActorCommandState* owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();
    float* operands = (float*)current;
    float duration = ((u32*)operands)[3];
    FieldClass152CD0* command = new FieldClass152CD0(operands[0], operands[1], operands[2], duration);
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a FieldClass152CF0 command with a word, a duration and an optional vector on the selected object.
 * @param count Number of operand words.
 * @return Always one.
 */
s32 FieldScriptCursorU32::func_001F66D0(u32 count)
{
    FieldActorCommandState* owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();
    u32 value = *current++;
    float duration = *current++ / 60.0f;
    FieldVec4A vector(0.0f, 0.0f, 0.0f, 0.0f);

    if (count > 2)
    {
        vector.x = *(float*)current++;
        vector.y = *(float*)current++;
        vector.z = *(float*)current;
    }

    FieldClass152CF0* command = new FieldClass152CF0(value, duration, vector);
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a FieldTurnCommand turn towards a heading or a direction on the selected object.
 * @param count Number of operand words; two selects the heading form.
 * @return Always one.
 */
s32 FieldScriptCursorU32::func_001F6870(u32 count)
{
    FieldActorCommandState* owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();
    FieldTurnCommand* command;

    if (count == 2)
    {
        float heading = (3.1415927f * (2.0f * (float)*(s32*)current++)) / 360.0f;
        float duration = *current;
        command = new FieldTurnCommand(heading, duration);
    }
    else
    {
        FieldVec4A direction;
        direction.x = *(float*)current++;
        direction.y = *(float*)current++;
        direction.z = *(float*)current++;
        direction.w = 0.0f;
        float duration = *current++;

        if (count > 4)
        {
            direction.w = *(float*)current++;
        }

        command = new FieldTurnCommand(direction, duration);
    }

    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Read a frame step through a pointer.
 * @param step Frame step to read.
 * @return The step.
 */
static inline float frame_seconds_at(const float* step)
{
    return *step;
}

/**
 * @brief Queue a FieldClass152D30 timed command on the selected object.
 * @return Always one.
 */
s32 FieldScriptCursorU32::func_001F6B30()
{
    FieldActorCommandState* owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();
    FieldClass152D30* command = new FieldClass152D30((*current * 100) / 3600.0f * frame_seconds_at(&g_frame_seconds));
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a FieldSetVectorCommand command with three integer components on the selected object.
 * @return Always one.
 */
s32 FieldScriptCursorU32::func_001F6C50()
{
    FieldActorCommandState* owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();
    FieldSetVectorCommand* command = new FieldSetVectorCommand(((s32*)current)[0], ((s32*)current)[1], ((s32*)current)[2]);
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a FieldSelectEventCommand command with the operand offset on the selected object.
 * @return Always one.
 */
s32 FieldScriptCursorU32::func_001F6D40()
{
    FieldActorCommandState* owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();
    FieldSelectEventCommand* command = new FieldSelectEventCommand(*current);
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a FieldMovementModeCommand mode command with the parameters its mode uses on the selected object.
 * @param count Number of operand words.
 * @return Always one.
 */
s32 FieldScriptCursorU32::func_001F6E10(u32 count)
{
    FieldActorCommandState* owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();
    FieldMovementModeCommand* command;
    s32 mode = *current++;

    switch (mode)
    {
    case 0:
        command = new FieldMovementModeCommand(mode);
        break;
    case 1:
    {
        float scalar = *(float*)current++;
        float x = *(s32*)current++;
        float y = *(s32*)current++;
        float z = *(s32*)current++;
        float w = *current++;
        float first = 0.0f;
        float second = -30.0f;

        if (count > 6)
        {
            first = *current++;

            if (count > 7)
            {
                second = *(s32*)current;
            }
        }

        command = new FieldMovementModeCommand(mode, scalar, x, y, z, w, first, second);
        break;
    }
    case 2:
    {
        float scalar = *(float*)current++;
        u32 word = *current++;
        float first = *current++;
        FieldVec4A vector(0.0f, 0.0f, 0.0f, 0.0f);
        float second = 3.4028235e+38f;

        if (count > 4)
        {
            second = *current++;

            if (count > 5)
            {
                vector.x = *(float*)current++;
                vector.y = *(float*)current++;
                vector.z = *(float*)current++;
            }
        }

        command = new FieldMovementModeCommand(mode, scalar, word, first, second, vector);
        break;
    }
    }

    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a FieldWaitMovementCommand command with the optional operand flags on the selected object.
 * @param count Number of operand words.
 * @return Always one.
 */
s32 FieldScriptCursorU32::func_001F72A0(u32 count)
{
    FieldActorCommandState* owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();
    u32 flags;

    if (count)
    {
        flags = *current;
    }
    else
    {
        flags = 1;
    }

    FieldWaitMovementCommand* command = new FieldWaitMovementCommand(flags);
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a FieldClass152C50 command with the operand byte on the selected object.
 * @return Always one.
 */
s32 FieldScriptCursorU32::func_001F73A0()
{
    FieldActorCommandState* owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();
    FieldClass152C50* command = new FieldClass152C50(*current);
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Copy scripted records into a command attached to the selected actor.
 * @param cursor Script cursor and actor-selection state.
 * @param word_count Number of record words to copy.
 * @return Always one.
 */
s32 append_command(FieldScriptCursorU32* cursor, s32 word_count)
{
    FieldActorCommandState* actor = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(cursor)->find_owner();
    FieldRecordBufferCommand* command = new FieldRecordBufferCommand;
    u32* source = cursor->current;
    s32 byte_count = word_count * 4;
    command->unk1c = resident_heap_allocate(g_field_context_ref->context->field_heap, byte_count);

    if (command->unk1c != 0)
    {
        memcpy_guess(command->unk1c, source, byte_count);
        command->unk20 = word_count / 10;
    }

    actor->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue an actor command with optional byte and scalar settings.
 * @param cursor Script cursor supplying the optional settings.
 * @param count Number of supplied operands.
 * @return Always one.
 */
s32 queue_actor_command(FieldScriptCursorU32* cursor, u32 count)
{
    FieldActorCommandState* actor = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(cursor)->find_owner();
    u8 setting = 0;
    float value = 0.0f;

    if (count)
    {
        setting = (u8)*cursor->current++;
    }

    if (count > 1)
    {
        value = *(float*)cursor->current++;
    }

    FieldByteSettingCommand* command = new FieldByteSettingCommand(setting, value);
    actor->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Clear the actor's commands and attached scalar track.
 * @param cursor Script cursor selecting the actor.
 * @return Always one.
 */
s32 reset_actor_command_queue(FieldScriptCursorU32* cursor)
{
    FieldActor* actor = (FieldActor*)reinterpret_cast<FieldScriptContext*>(cursor)->find_owner();
    actor->clear_commands();

    if (actor->motion_track)
    {
        actor->motion_track->clear();
    }

    return 1;
}

/**
 * @brief Clear the actor command queue and mark its state flag when required.
 * @param actor Actor command state.
 */
void clear_actor_command_queue(FieldActorCommandState* actor)
{
    actor->commands.release_nodes();
    actor->commands.unk78 = 0;

    if (actor->unk5c4 == 3)
    {
        actor->unk5cd_0 = 1;
    }
}

/** @brief Keep the resident script waiting until actor commands finish, then unlink and queue this object. */
void FieldClass150650::update()
{
    if (field_actor_commands_pending())
    {
        ((FieldScriptCursorU32*)g_field_context_ref->context->script)->unk14 = 1.0f;
    }
    else
    {
        lib_object_detach_owner(this);
        release();
    }
}

/**
 * @brief Queue a callback while resident actors have pending commands.
 * @param cursor Script cursor supplying the callback scalar and receiving the wait value.
 * @return Always one.
 */
s32 queue_callback_while_pending(FieldScriptCursorU32* cursor)
{
    FieldClass150650* command = new FieldClass150650;
    command->unk1c = (float)*cursor->current;

    if (field_actor_commands_pending())
    {
        ((FieldScript*)cursor)->append_node(command, -1);
        cursor->unk14 = 1.0f;
    }
    else
    {
        command->release();
    }

    return 1;
}

/**
 * @brief Wait while the selected actor has command-list activity.
 * @param cursor Script cursor selecting the actor.
 * @return Zero while waiting, otherwise one.
 */
s32 wait_for_actor(FieldScriptCursorU32* cursor)
{
    FieldActorCommandState* actor = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(cursor)->find_owner();

    if (!actor)
    {
        return 1;
    }

    if (actor->test_unk5cd() && actor->commands.is_finished())
    {
        cursor->unk14 = 1.0f;
        return 0;
    }

    return 1;
}

s32 func_001F7B40(void* cursor)
{
    void* object = static_cast<FieldScriptContext*>(cursor)->find_owner();
    field_detach_and_release(g_field_context_ref->context->object_manager, object);
    return 1;
}

/**
 * @brief Queue a command waiting for the selected actor's state bit.
 * @param cursor Script cursor selecting the actor.
 * @return Always one.
 */
s32 queue_wait(FieldScriptCursorU32* cursor)
{
    FieldActorCommandState* actor = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(cursor)->find_owner();
    FieldWaitStateBitCommand* command = new FieldWaitStateBitCommand;
    actor->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a scalar interpolation command for the selected actor.
 * @param cursor Script cursor selecting the actor and supplying the command words.
 * @return Always one.
 */
s32 queue_scalar_interpolation(FieldScriptCursorU32* cursor)
{
    FieldActorCommandState* actor = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(cursor)->find_owner();
    float value = *(float*)cursor->current++;
    u32 word = *cursor->current++;
    float duration = *cursor->current;
    FieldScalarInterpolateCommand* command = new FieldScalarInterpolateCommand(value, word, duration);
    actor->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue removal of the selected actor and set its request flag.
 * @param cursor Script cursor selecting the actor.
 * @return Always one.
 */
s32 queue_actor_removal(FieldScriptCursorU32* cursor)
{
    FieldActorCommandState* actor = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(cursor)->find_owner();
    FieldRemoveActorCommand* command = new FieldRemoveActorCommand;
    actor->commands.append_node(command, -1);
    actor->unk8d_1 = 1;
    return 1;
}

/**
 * @brief Queue a timer update for the selected actor's command list.
 * @param cursor Script cursor selecting the actor and supplying the timer word.
 * @return Always one.
 */
s32 queue_timer(FieldScriptCursorU32* cursor)
{
    FieldActorCommandState* actor = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(cursor)->find_owner();
    FieldSetTimerCommand* command = new FieldSetTimerCommand((float)*cursor->current);
    actor->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Create an actor at the script coordinates or a matching resident position.
 * @param cursor Script cursor supplying the actor key and coordinates.
 * @return Always one.
 */
s32 create_actor_at(FieldScriptCursorU32* cursor)
{
    s32 count;
    FieldTrackActor* actor = new FieldTrackActor;

    if (!actor)
    {
        return 1;
    }

    actor->object_id = *cursor->current++;
    FieldVec4A position;
    position.x = (float)(s32)*cursor->current++;
    position.y = (float)(s32)*cursor->current++;
    position.z = (float)(s32)*cursor->current;
    FieldRuntimePositions* section = (FieldRuntimePositions*)resident_find_entry(resident_get_entry_table(resident_get_system()), 6);

    if (section->mode == 1)
    {
        count = section->count;

        for (s32 index = 0; index < count; ++index)
        {
            const FieldRuntimePosition16& entry = section->positions[index];

            if (entry.key == actor->object_id)
            {
                position = entry.vector();
                position.w = 1.0f;
                break;
            }
        }
    }

    actor->set_position(&position);
    ((LibUpdateList*)g_field_context_ref->context->object_manager)->append_node(actor, -1);
    return 1;
}

/**
 * @brief Create a named actor once the resident timer allows the operation.
 * @param cursor Script cursor supplying the key and name.
 * @return One when the actor was queued, zero while waiting.
 */
s32 create_named_actor_when_timer_allows(FieldScriptCursorU32* cursor)
{
    FieldResidentTimer90* state = (FieldResidentTimer90*)g_field_context_ref->context->loader->current_object;

    if (state && state->unk90 <= 0.0f)
    {
        u32 key = *cursor->current++;
        char name[17];
        strncpy_guess(name, (const char*)cursor->current, 16);
        name[16] = 0;
        FieldAttachedActor* actor = new FieldAttachedActor;
        actor->object_id = key;
        actor->func_0024D1C0(name);
        ((LibUpdateList*)g_field_context_ref->context->object_manager)->append_node(actor, -1);
        return 1;
    }

    cursor->unk14 = 1.0f;
    return 0;
}

/**
 * @brief Create a named actor once the resident focus is ready.
 * @param cursor Script cursor supplying the key, scalar settings, mask and name.
 * @return Zero while waiting for the focus, otherwise one.
 */
s32 create_actor_when_focused(FieldScriptCursorU32* cursor)
{
    FieldObject* focus = g_field_context_ref->context->loader->current_object;

    if (!focus || !focus->is_active())
    {
        cursor->unk14 = 1.0f;
        return 0;
    }

    u32 key = *cursor->current++;
    float first = *(float*)cursor->current++;
    float duration = (float)(s32)*cursor->current++;
    u32 mask = *cursor->current++;
    const char* name = (const char*)cursor->current;
    FieldNamedActor* actor = new FieldNamedActor;
    actor->object_id = key;

    if (actor->bind_resident_object(name, first, mask, duration))
    {
        if (!create_singleton_effects())
        {
            cursor->unk14 = 1.0f;
            return 1;
        }

        ((LibUpdateList*)g_field_context_ref->context->object_manager)->append_node(actor, -1);
    }
    else
    {
        actor->release();
    }

    return 1;
}

/**
 * @brief Create a named actor when the resident timer allows it.
 * @param cursor Script cursor supplying the actor key, name and optional flags.
 * @param count Number of script operands.
 * @return One when the actor was queued, zero while waiting.
 */
s32 create_actor_when_timer_allows(FieldScriptCursorU32* cursor, u32 count)
{
    FieldObject* focus = g_field_context_ref->context->loader->current_object;

    if (focus && focus->activation_delay <= 0.0f)
    {
        u32 key = *cursor->current++;
        char name[17];
        u32 flags = 0;
        strncpy_guess(name, (const char*)cursor->current, 16);
        name[16] = 0;

        if (count > 5)
        {
            cursor->current += 4;
            flags = *cursor->current;
        }

        FieldProxyActor* actor = new FieldProxyActor;
        actor->func_0024D1C0(name);
        actor->object_id = key;

        if (flags & 0x1)
        {
            actor->unk334_2 = 1;
        }

        ((LibUpdateList*)g_field_context_ref->context->object_manager)->append_node(actor, -1);
        return 1;
    }

    cursor->unk14 = 1.0f;
    return 0;
}

/**
 * @brief Initialize an actor from script operands and queue it after loading its resources.
 * @param cursor Script cursor supplying actor keys, coordinates, heading and flags.
 * @param actor Actor to initialize.
 * @param count Number of supplied operands.
 * @param previous Previously selected actor; unused.
 * @return One when queued, zero when actor resource loading fails.
 */
s32 init_actor_from_script(FieldScriptCursorU32* cursor, FieldCharacterActor* actor, u32 count, FieldObject* previous)
{
    actor->object_id = *cursor->current++;
    s32 key = *cursor->current++;
    actor->resource_key = key;
    FieldVec4A position;
    position.x = (float)(s32)*cursor->current++;
    position.y = (float)(s32)*cursor->current++;
    position.z = (float)(s32)*cursor->current++;
    float heading = (3.1415927f * (2.0f * (float)*cursor->current++)) / 360.0f;
    s32 selected = count > 6 ? *cursor->current++ : key;
    actor->motion_set = selected;
    actor->shared_motion_set = selected;
    u32 flags = count > 7 ? *cursor->current++ : 0;

    if (flags & 0x1)
    {
        actor->is_streamed = 1;
    }
    else
    {
        load_character_resources(g_field_context_ref->context->archives, key, key, 1);

        if (flags & 0x20)
        {
            D_001B6510 = 1;
        }

        if (!actor->load_resource(key))
        {
            D_001B6510 = 0;
            return 0;
        }

        D_001B6510 = 0;
        actor->play_idle_motion();
    }

    if (flags & 0x4)
    {
        actor->actor_flags |= 0x4;
    }

    if (flags & 0x8)
    {
        actor->actor_flags |= 0x80000;
    }

    if (flags & 0x10)
    {
        actor->transform_locked = 1;
    }

    FieldRuntimePositions* section = (FieldRuntimePositions*)resident_find_entry(resident_get_entry_table(resident_get_system()), 6);

    if (section->mode == 1)
    {
        s32 size = section->count;

        for (s32 index = 0; index < size; ++index)
        {
            const FieldRuntimePosition16& entry = section->positions[index];

            if (entry.key == actor->object_id)
            {
                position = entry.vector();
                position.w = 1.0f;
                break;
            }
        }
    }

    actor->set_position(&position);
    update_heading(actor, heading, 0.0f);
    ((LibUpdateList*)g_field_context_ref->context->object_manager)->append_node(actor, -1);
    return 1;
}

// TODO: The game calls the constructor's inline helpers here instead of inlining them, which only an inline depth of
// one reproduces.
#pragma push
#pragma inline_depth(1)
/**
 * @brief Create a FieldEnemyActor actor unless its event flag is set or a previously selected actor is waiting.
 * @param count Number of operands supplied; a ninth operand selects the event flag.
 * @return Zero while the previous actor is waiting, otherwise one.
 */
s32 FieldScriptCursorU32::func_001F87F0(u32 count)
{
    s32 flag = -1;

    if (count > 8)
    {
        flag = current[8];
    }

    FieldRuntimeValues* values = (FieldRuntimeValues*)resident_find_entry(resident_get_entry_table(resident_get_system()), 4);

    if (values && flag != -1)
    {
        s32 result = (values->flags_5000[flag / 8] & (1 << (flag % 8))) != 0;

        if (result != 0)
        {
            return 1;
        }
    }

    FieldObject* previous =
        (FieldObject*)static_cast<FieldObjectManager*>(g_field_context_ref->context->object_manager)->find_loaded_object_by_resource(current[1]);

    if (previous && !(previous->activation_delay <= 0.0f))
    {
        unk14 = 1.0f;
        return 0;
    }

    FieldEnemyActor* actor = new FieldEnemyActor;

    if (!init_actor_from_script(this, actor, count, previous))
    {
        actor->release();
    }

    actor->actor_flags |= 0x80;
    actor->battle_flag = flag;
    actor->spawn_position.set(actor->position);
    return 1;
}
#pragma pop

/**
 * @brief Create an actor once a previously selected actor is ready.
 * @param cursor Script cursor supplying the actor setup operands.
 * @param count Number of operands supplied.
 * @return Zero while the previous actor is waiting, otherwise one.
 */
s32 create_actor_after_previous(FieldScriptCursorU32* cursor, u32 count)
{
    FieldObject* previous =
        (FieldObject*)static_cast<FieldObjectManager*>(g_field_context_ref->context->object_manager)->find_loaded_object_by_resource(cursor->current[1]);

    if (previous && !(previous->activation_delay <= 0.0f))
    {
        cursor->unk14 = 1.0f;
        return 0;
    }

    FieldCharacterActor* actor = new FieldCharacterActor;

    if (!init_actor_from_script(cursor, actor, count, previous))
    {
        actor->release();
    }

    return 1;
}

/** @brief Destroy the light and its look-at base. */
inline LibLight::~LibLight()
{
}

/** @brief Destroy the light. */
FieldClass150670::~FieldClass150670()
{
}

void func_001F8C40(FieldWordAt210* destination, const FieldWordAt210* source)
{
    destination->value = source->value;
    func_4D9F40(destination, source);
}

void* func_001F8C60(void* object)
{
    return (u8*)object + 0x1D0;
}

void* func_001F8C70(void* object)
{
    return (u8*)object + 0x1E0;
}

void* func_001F8C80(void* object)
{
    return (char*)object + 0x1F0;
}

/** @brief Add this object to the resident queue. */
void FieldClass1507A0::release()
{
    resident_enqueue_object(g_resident_release_queues, this);
}

/** @brief Start the request for the current record when its buffer address is nonzero. */
void FieldSceneResourceLoader::start_current_read()
{
    FieldSceneResourceRequest* record = &requests[current_request];

    if (record->buffer_address())
    {
        FieldCallback* owner = this;
        u32 submitted_byte_count = record->byte_capacity;
        resident_queue_resource_request(g_resource_queue, record->file_key, (void*)record->buffer_address(), 0x80000000, unk28, owner, submitted_byte_count, 0, 1);
        u32 byte_count = record->byte_capacity;
        u32 buffer_address = record->buffer_address();
        record->request_address = resident_find_resource_request(g_resource_queue, record->file_key, buffer_address, 0x80000000, byte_count, 0);
        request_state = 1;
        callback_ready = 0;
    }
}

/** @brief Release the retained record array and destroy the common loader. */
FieldSceneResourceLoader::~FieldSceneResourceLoader()
{
    if (requests)
    {
        release_requests();
        delete[] requests;
        requests = 0;
    }
}

/**
 * @brief Cancel pending reads or detach the loader, according to its state.
 * @return One after detaching, otherwise zero.
 */
s32 FieldSceneResourceLoader::request_removal()
{
    switch (request_state)
    {
    case 1:
    {
        FieldRecord20* record = (FieldRecord20*)requests;

        for (s32 i = 0; i < request_count; ++i, ++record)
        {
            if (!record->flag8)
            {
                u32 byte_count = record->unk0;
                u32 buffer_address = field_record_buffer_address(record);
                resident_cancel_resource_requests(g_resource_queue, record->indexC, buffer_address, 0x80000000, byte_count, 0);
            }
        }

        request_state = 7;
        break;
    }

    case 9:
    case 10:
        request_state = 7;
        break;
    case 7:
        break;
    default:
        release();
        return 1;
    }

    return 0;
}

/**
 * @brief Release resources in every allocated request slot.
 */
void FieldLateNodes::field_release_scene_resource_requests()
{
    for (int i = 0; i < count; i++)
    {
        FieldLateNode20* node = &nodes[i];
        node->unk00();
    }
}

/**
 * @brief Flush the cache once and mark the request callback ready.
 */
void FieldLateFlag30::field_mark_scene_resource_ready()
{
    if (!unk30_1)
    {
        FlushCache(0);
        unk30_1 = 1;
    }
}

/**
 * @brief Finish or cancel pending records.
 * @return One if a buffer was present before cleanup, two if a buffer remains pending, otherwise zero.
 */
s32 FieldSceneResourceLoader::poll_request_release()
{
    s32 result = 0;
    FieldSceneResourceRequest* records = requests;

    switch (request_state)
    {
    case 1:
    {
        for (s32 i = 0; i < request_count; i++)
        {
            const FieldResourceRequest* record = records + i;

            if (!record->borrows_buffer)
            {
                u32 byte_count = record->byte_capacity;
                u32 buffer_address = record->buffer_address();
                resident_cancel_resource_requests(g_resource_queue, record->file_key, buffer_address, 0x80000000, byte_count, 0);
            }
        }

        request_state = 10;
        break;
    }

    case 10:
        break;
    case 9:
        if (field_records_blocked())
        {
            break;
        }
    default:
    {
        for (s32 i = 0; i < request_count; i++)
        {
            FieldSceneResourceRequest* record = records + i;

            if (record->buffer_address())
            {
                result = 1;
                break;
            }
        }

        for (s32 i = 0; i < request_capacity; i++)
        {
            records[i].release_buffer();
        }

        request_state = 0;
        current_request = 0;
        break;
    }
    }

    if (result != 1)
    {
        for (s32 i = 0; i < request_count; i++)
        {
            FieldSceneResourceRequest* record = records + i;

            if (record->buffer_address())
            {
                result = 2;
                break;
            }
        }
    }

    return result;
}

/**
 * @brief Advance record requests or handle a requested cancellation.
 * @param cancel_request One requests cancellation; zero advances reads.
 */
void FieldSceneResourceLoader::update_requests(s32 cancel_request)
{
    switch (request_state)
    {
    case 0:
        if (!cancel_request && requests)
        {
            FlushCache(0);
            FieldSceneResourceRequest* record = &requests[current_request];
            void* buffer = field_allocate_scene_buffer((record->byte_capacity + 0x7FF) & ~0x7FF, 1);

            if (buffer)
            {
                record->buffer_base = (u32)buffer;
                record->borrows_buffer = 0;
                start_current_read();
            }
        }

        break;
    case 1:
        if (cancel_request == 1)
        {
            for (s32 i = 0; i < request_count; i++)
            {
                FieldSceneResourceRequest* record = &requests[i];
                u32 byte_count = record->byte_capacity;
                u32 buffer_address = record->buffer_address();
                resident_cancel_resource_requests(g_resource_queue, record->file_key, buffer_address, 0x80000000, byte_count, 0);
            }

            request_state = 9;
        }
        else
        {
            FieldSceneResourceRequest* record = &requests[current_request];
            u32 byte_count = record->byte_capacity;
            u32 buffer_address = record->buffer_address();

            if (!resident_find_resource_request(g_resource_queue, record->file_key, buffer_address, 0x80000000, byte_count, 0) && !field_records_blocked())
            {
                on_notify(0);
            }
        }

        break;
    case 9:
        if (!cancel_request)
        {
            start_current_read();
        }

        break;
    case 10:
    {
        bool done = true;
        FieldSceneResourceRequest* records = requests;

        for (s32 i = 0; i < request_count; i++)
        {
            FieldSceneResourceRequest* record = &records[i];
            u32 byte_count = record->byte_capacity;
            u32 buffer_address = record->buffer_address();
            record->request_address = resident_find_resource_request(g_resource_queue, record->file_key, buffer_address, 0x80000000, byte_count, 0);

            if (record->request_address)
            {
                done = false;
            }
        }

        if (field_records_blocked())
        {
            done = false;
        }

        if (done)
        {
            for (s32 i = 0; i < request_capacity; i++, records++)
            {
                records->release_buffer();
            }

            current_request = 0;
            request_state = 0;
        }

        break;
    }

    case 7:
    {
        bool done = true;
        FieldSceneResourceRequest* record = requests;

        for (s32 i = 0; i < request_count; i++, record++)
        {
            u32 byte_count = record->byte_capacity;
            u32 buffer_address = record->buffer_address();
            record->request_address = resident_find_resource_request(g_resource_queue, record->file_key, buffer_address, 0x80000000, byte_count, 0);

            if (record->request_address)
            {
                done = false;
            }
        }

        if (field_records_blocked())
        {
            done = false;
        }

        if (done)
        {
            release();
        }

        break;
    }
    }

    advance_requests();
}

/** @brief Advance the current request and skip marked records after it finishes. */
void FieldSceneResourceLoader::advance_requests()
{
    if (!request_ready())
    {
        return;
    }

    if (request_state == 1)
    {
        if (field_records_blocked())
        {
            return;
        }

        FieldSceneResourceRequest* record = &requests[current_request];
        u32 byte_count = record->byte_capacity;
        u32 buffer_address = record->buffer_address();

        if (resident_find_resource_request(g_resource_queue, record->file_key, buffer_address, 0x80000000, byte_count, 0))
        {
            return;
        }

        for (; current_request < request_count; )
        {
            current_request++;

            if (!requests[current_request].is_loaded)
            {
                break;
            }
        }

        if (current_request >= request_count)
        {
            request_state = 5;
        }
        else
        {
            request_state = 0;
        }
    }

    callback_ready = 0;
}

/**
 * @brief Allocate a 128-byte-aligned buffer, retrying after other listed loaders release storage.
 * @param size Requested buffer size in bytes.
 * @param mode Nonzero to use the Lib allocation path, zero to use the resident allocator.
 * @return Allocated buffer, or null when allocation or recovery fails after at most eight attempts.
 */
void* FieldListObject::field_allocate_scene_buffer(u32 size, s32 mode)
{
    FieldResourceLoaderList* manager = static_cast<FieldResourceLoaderList*>(owner);

    for (s32 attempt = 0; attempt < 8; attempt++)
    {
        void* result;

        if (mode)
        {
            func_00433AA0();
            result = func_00433880(size, 128);
        }
        else
        {
            result = memalign(128, size);
        }

        if (result)
        {
            return result;
        }

        if (manager->node_count == 1 || !field_reclaim_loader_buffers(manager, this))
        {
            break;
        }
    }

    return 0;
}
