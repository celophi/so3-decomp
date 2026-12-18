#include "include_asm.h"
#include "overlays/1067-00/paired_actors.h"
#include "overlays/1067-00/enemy_actor.h"
#include "overlays/1067-00/named_actor.h"
#include "overlays/1067-00/glow_effects.h"
#include "main/resident_data.h"
#include "vu0.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/heap_probe.h"
#include "main/utility.h"
#include "overlays/1067-00/field_class_154E20_inlines.h"
#include "overlays/1067-00/named_actor_inlines.h"
#include "overlays/lib/grid_frame_vu0.h"
#include "ee.h"
#include "sdk/main/libc_guess_0013C948.h"

/** Partial receiver with a float at offset 0x48. */
struct FieldFloat48
{
    u8 pad[0x48];
    float value;
};

struct FieldTable14
{
    u8 pad[0x14];
    u8* entries;
};

struct FieldGrid20
{
    u8 pad[0x10];
    u32 rows;
    u8 pad14[0xC];
    u8* entries;
};

/** Flag byte at offset 0x47 of a FieldNode. */
struct FieldNodeFlags47
{
    u8 unk0 : 1;
    u8 unk1 : 1;
    u8 unk2 : 1;
    u8 unk3 : 1;
    u8 unk4 : 1;
    u8 unk5 : 1;
    u8 unk6 : 1;
    u8 unk7 : 1;
};

class FieldVec4A;
class FieldVec4B;

/** Partial node a FieldPair links, with the field object it stands for. */
struct FieldThing
{
    /**
     * @brief Create a node's effect objects at a placement unless the node's flag is set.
     * @param orientation Orientation for the effects.
     * @param position Position for the effects.
     */
    void func_002C5690(const FieldVec4A* orientation, const FieldVec4B* position);

    u8 pad00[0x10];
    LibUpdateList* owner;
    u8 pad14[4];
    FieldObject* target;
    u32 flags;
    u8 pad20[0x10];
    float unk30;
    u8 pad34[0xE];
    u8 unk42;
    u8 pad43[2];
    s8 unk45;
    u8 pad46;
    FieldNodeFlags47 unk47;
};

/** Partial list node linking two FieldThing nodes and the actor copy made for them. */
class FieldPair : public FieldListObject
{
public:
    /**
     * @brief Count down the timer; after 90 ticks either place the effects or make two actor copies, and release the
     * node unless a script record is missing.
     */
    void func_002C4210();

    /**
     * @brief Link two nodes, then make the controller's actor copy for them and post its script event.
     * @param first First linked node; its field object places the copy.
     * @param second Second linked node.
     */
    void func_002C44C0(FieldThing* first, FieldThing* second);

    /**
     * @brief Count down the timer; once the actor copy is ready, wait 80 ticks, then either place the effects or make a
     * second actor copy, and release the node.
     */
    void func_002C4790();

    /**
     * @brief Link two nodes, then make the controller's actor copy for them and post its script event.
     * @param first First linked node; its field object places the copy.
     * @param second Second linked node.
     */
    void func_002C49B0(FieldThing* first, FieldThing* second);

    /**
     * @brief Count down the timer; once the actor copy is ready, wait 37 ticks, then either place the effects or make
     * two more actor copies, and release the node unless a script record is missing.
     */
    void func_002C4B50();

    /**
     * @brief Link two nodes, then make the controller's actor copy for them and post its script event.
     * @param first First linked node; its field object places the copy.
     * @param second Second linked node.
     */
    void func_002C4E20(FieldThing* first, FieldThing* second);

    u8 pad14[4];
    FieldCharacterActor* actor;
    u8 pad1c[0x14];
    FieldVec4A unk30;
    FieldThing* first;
    FieldThing* second;
    float timer;
    s8 state;
    u8 flag0 : 1;
    u8 flag1 : 1;
    u8 flag2 : 1;
    u8 flag3 : 1;
    u8 flag4 : 1;
    u8 flag5 : 1;
    u8 flag6 : 1;
    u8 flag7 : 1;
};

struct FieldMotion
{
    u8 pad00[0x28];
    s32 unk28;
    u8 pad2C[4];
    float unk30;
    u8 pad34[8];
    s16 unk3C;
    s16 unk3E;
    u8 unk40;
    u8 unk41;
    u8 pad42[4];
    u8 unk46;
    u8 flag0 : 1;
    u8 flag1 : 1;
    u8 flag2 : 1;
    u8 flag3 : 1;
    u8 flag4 : 1;
    u8 flag5 : 1;
    u8 flag6 : 1;
    u8 flag7 : 1;
};

/** Partial object a FieldNode attaches to, holding the actor it turns. */
struct FieldNodeTarget
{
    /**
     * @brief Place the target's actor at the target's position, either at once or by easing its list there.
     * @param keep_height Nonzero to keep the position's height; zero raises it by 25.
     * @param snap Nonzero to move the actor at once.
     */
    void func_002C7460(s32 keep_height, s32 snap);

    u8 unk00[0x18];
    FieldActor* actor;
    u8 unk1c[0x14];
    FieldVec4A unk30;
};

/** Partial per-key record of a FieldList, with a heading offset in degrees. */
struct FieldNodeRecord14
{
    float x;
    float y;
    float z;
    float heading;
    u8 kind;
    u8 flag0 : 1;
    u8 flag1_7 : 7;
    u8 unk12[2];
};

/** Partial list object kept in a FieldList, with flags and a signed key. */
class FieldNode : public FieldListObject
{
public:
    /**
     * @brief Park a node's actor at the end of its move: clear its tint's alpha, reset its state, and turn its target to
     *        the record's heading.
     */
    void func_002C5480();

    /**
     * @brief Release a node, or start it fading out unless its bit 2 is set or the release is forced.
     * @param force Nonzero to release the node even when its bit 2 is clear.
     * @param duration Fade value stored at offset 0x34 when the node is kept.
     */
    void func_002C5590(s32 force, float duration);

    /**
     * @brief Read the next node in the list.
     * @return The next node, or the list's sentinel.
     */
    FieldNode* get_next()
    {
        return static_cast<FieldNode*>(next);
    }

    u8 unk14[4];
    void* unk18;
    u32 flags;
    s8 key;
    u8 unk21[3];
    FieldNodeTarget* unk24;
    u8 unk28[0xC];
    float unk34;
    float unk38;
    s16 unk3c;
    u8 unk3e[5];
    u8 unk43;
    u8 unk44;
    u8 unk45[2];
    FieldNodeFlags47 unk47;
    u8 unk48[0x1C];
    u8 unk64;
};

struct FieldList
{
    /**
     * @brief Find the first node with flag 0x10000 and the given key.
     * @param key Signed key at offset 0x20 of the node.
     * @return The node, or null when none matches.
     */
    FieldNode* func_002C76C0(s8 key);

    /**
     * @brief Find the first node with flag 0x20000 and the given key.
     * @param key Signed key at offset 0x20 of the node.
     * @return The node, or null when none matches.
     */
    FieldNode* func_002C7720(s8 key);

    /**
     * @brief Release every node with flag 0x20000 whose bit 2 allows it, and start the others fading out.
     */
    void func_002C77C0();

    /**
     * @brief Release the node with flag 0x20000 and the given key, or start it fading out.
     * @param key Signed key at offset 0x20 of the node.
     * @param force Nonzero to release the node even when its bit 2 is clear.
     * @param duration Fade value stored at offset 0x34 when the node is kept.
     */
    void func_002C78B0(s8 key, s32 force, float duration);

    /**
     * @brief Add one node for each key, taking the keys in order and filling the six slots by their counts.
     * @param counts Key count for each of the six slots.
     * @param keys Keys, all slots back to back.
     * @param flag Mode flag passed to each add.
     */
    void func_002C79C0(const s8* counts, const s8* keys, s32 flag);

    /**
     * @brief Add a node with a slot and key to the list.
     * @param slot Slot index.
     * @param key Signed key.
     * @param flag Mode flag.
     */
    void func_002C7A90(s8 slot, s8 key, s32 flag);

    /**
     * @brief Keep the six slot counts and a copy of the keys for adding later, and mark them pending.
     * @param counts Key count for each of the six slots.
     * @param keys Keys, all slots back to back.
     * @param flag Mode flag for the adds.
     */
    void func_002C7EE0(const s8* counts, const s8* keys, s32 flag);

    /**
     * @brief Keep the value, then rebuild the record table: copy the single records and expand each grid triple (two
     *        corners and a column/row count) into cells with alternating flags.
     * @param records Source records, ended by one whose x is the largest float.
     * @param value Value stored at offset 0x130.
     */
    void func_002C7FD0(FieldNodeRecord14* records, u32 value);

    u8 pad00[0x20];
    FieldNode sentinel;
    u8 pad88[0x10];
    FieldAnimatedActor* unk98[0x1A];
    FieldNodeRecord14* records;
    u8 pad104[8];
    s8* keys;
    float unk110;
    float unk114;
    u8 pad118[8];
    s8 counts[6];
    s8 unk126;
    s8 unk127;
    s8 unk128;
    u8 pad129[3];
    u8 unk12c_0 : 1;
    u8 unk12c_1 : 1;
    u8 unk12c_2 : 1;
    u8 unk12c_3 : 1;
    u8 unk12c_4_7 : 4;
    u8 pad12d[3];
    u32 unk130;
    u8 pad134[5];
    s8 unk139;
};

struct FieldState28
{
    u8 pad00[0x28];
    s32 unk28;
};

struct FieldSelector
{
    u8 pad00[0x2C];
    const u8* unk2C;
    void* unk30;
    u8 unk34;
};

extern s8 D_30EAFC[];

/** Partial FieldParticleEffect object with vtable D_15AA70 in main data. */
class FieldClass15AA70 : public FieldParticleEffect
{
public:
    /** @brief Start with a full 60-tick timer, no row and key 0x12. */
    FieldClass15AA70()
    {
        remaining_ticks = 60.0f;
        unk1c = 0;
        key = 0x12;
    }

    /** @brief Destroy the object. */
    virtual ~FieldClass15AA70();

    /**
     * @brief Set the linked model to blended primitive kind 0 with fog off and a bounding sphere of radius 60000.
     * @param target Linked model.
     */
    virtual void func_slot1c(LibObject1751A0* target);

    /** @brief Start the effect once, then count its time down and add grid cells until it runs out. */
    virtual void update();

    /** @brief Place three grey cells at random spots around the anchor's transformed position. */
    virtual void func_slot20();

    /** @brief Create the grid for this object. */
    virtual void func_slot30();

    u8 unk28[8];
    FieldVec4A unk30;
    LibTransformOwner* anchor;
    float remaining_ticks;
    u8 unk48[8];
};

/** @brief Destroy the object. */
FieldClass15A690::~FieldClass15A690()
{
}

/**
 * @brief Detach the object and add it to the resident release queue.
 * @param object Object to release.
 */
void func_002C3B70(void* object)
{
    lib_object_detach_owner(object);
    resident_enqueue_object(g_resident_release_queues, object);
}

class FieldAnimatedActor;
class FieldCharacterActor;

/** Partial controller with a FieldUpdateList list at offset 0x20, with vtable D_15AAF0 in main data. */
class FieldClass15AAF0 : public FieldController, public FieldUpdateList
{
public:
    /** @brief Free the two arrays and the owned container, then release the listed objects. */
    virtual ~FieldClass15AAF0();

    /**
     * @brief Report this controller's default list kind.
     * @return Always 4.
     */
    virtual s32 get_default_list_kind();

    /** @brief Run the setup steps and the turn states, then update the listed nodes. */
    virtual void update();

    /**
     * @brief Create a copy of an actor, allocated from the field heap when the list asks for it, and add it to the
     *        update list.
     * @param source Actor to copy.
     * @param value Value stored in the copy's unk70.
     * @return The copy.
     */
    FieldCharacterActor* func_002C83A0(FieldAnimatedActor* source, s32 value);

    FieldAnimatedActor* unk98[0x1A];
    FieldNodeRecord14* unk100;
    LibContainer* unk104;
    u32 unk108;
    s8* unk10C;
    float unk110;
    float unk114;
    float unk118;
    float unk11C;
    s8 counts[6];
    s8 unk126;
    s8 unk127;
    s8 unk128;
    s8 unk129;
    s8 unk12A;
    s8 unk12B;
    u8 unk12c_0 : 1;
    u8 unk12c_1 : 1;
    u8 unk12c_2 : 1;
    u8 unk12c_3 : 1;
    u8 unk12c_4_7 : 4;
    u8 unk12d[3];
    s8** unk130;
    u8 unk134[5];
    s8 unk139;
    s8 unk13A;
    s8 unk13B;
    u8 unk13c_0 : 1;
    u8 unk13c_1 : 1;
    u8 unk13c_2_7 : 6;
};

/** Named actor with vtable D_15A6B0 in main data. Partial. */
class FieldClass15A6B0 : public FieldNamedActorBase
{
public:
    /** @brief Set type bit 0x8000. */
    FieldClass15A6B0()
    {
        type_flags |= 0x8000;
    }

    /** @brief Destroy the actor. */
    virtual ~FieldClass15A6B0();

    /**
     * @brief Allocate through the Lib heap.
     * @param size Allocation size.
     * @return Storage or null.
     */
    static void* operator new(u32 size);

    u8 unk4e0[0x40];
    FieldActor* unk520;
    LibTransform* unk524;
};

extern const char D_31AFD8[];

s32 func_002CABC0(FieldClass15A6B0* object, FieldActor* current, LibTransform* transform, const char* name,
                             float first, float duration, u32 mask);

/**
 * @brief Once the timer runs out, bind up to five named parts of the actor's model, then on later timeouts send them
 *        flying, queue the actor's fade and removal commands, and release the effect and its parts.
 */
void FieldClass15A690::update()
{
    if (!unk18)
    {
        return;
    }

    if (!(unk58 <= 0.0f))
    {
        unk58 -= g_frame_ticks;
    }

    if (!unk5e_0)
    {
        if (unk58 <= 0.0f && static_cast<FieldShapedObject*>(unk54)->shape_channel)
        {
            FieldClass15AAF0* controller = static_cast<FieldClass15AAF0*>(owner);
            LibEntryManager* entries = static_cast<LibEntryManager*>(static_cast<FieldActor*>(unk18)->scene);
            char name[0x11];
            memset_guess(name, 0, sizeof(name));
            strcpy_guess(name, D_31AFD8);
            s32 count = 0;

            for (s8 digit = '1'; digit < '6' && count < 5; digit++)
            {
                name[7] = digit;
                LibTransform* transform = static_cast<LibTransform*>(lib_find_named_entry(entries, name));

                if (!transform)
                {
                    continue;
                }

                FieldClass15A6B0* part = new FieldClass15A6B0;

                if (!part)
                {
                    continue;
                }

                u32 value = controller->unk108++;

                if (controller->unk108 > 3000)
                {
                    controller->unk108 = 2000;
                }

                part->object_id = value;

                if (func_002CABC0(part, static_cast<FieldActor*>(unk18), transform, name, 0.9f, 180.0f, 0))
                {
                    parts[count++] = part;
                    create_singleton_effects();
                    ((LibUpdateList*)g_field_context_ref->context->object_manager)->append_node(part, -1);

                    if (digit == '1')
                    {
                        part->unk4b5_6 = 1;
                    }
                    else
                    {
                        part->func_0023D3C0(0);
                        part->unk4b5_6 = 0;
                    }
                }
                else
                {
                    delete part;
                }
            }

            unk5e_0 = 1;
            unk5d = 0;
            unk58 = 6.0f;
        }

        return;
    }

    switch ((s8)unk5d)
    {
    case 0:
        if (unk58 <= 0.0f)
        {
            for (s32 i = 0; i < 5; i++)
            {
                FieldClass15A6B0* part = parts[i];

                if (part && part->unk4c4[7] != '1')
                {
                    FieldVec4A normal;
                    FieldVec4A direction = part->position;
                    direction.x -= unk30.x;
                    direction.y -= unk30.y;
                    direction.z -= unk30.z;
                    normal = direction;
                    normal.w = 1.0f;
                    func_004CF640(&normal.x);
                    add_scaled_direction(part, &normal, resident_random_range(15000, 20000));
                }
            }

            unk5d = 1;
            unk58 = 90.0f;
        }

        break;
    case 1:
        if (unk58 <= 0.0f)
        {
            static_cast<FieldActor*>(unk18)->commands.append_node(new FieldScalarInterpolateCommand(0.0f, 2, 60.0f), -1);
            static_cast<FieldActor*>(unk18)->commands.append_node(new FieldWaitStateBitCommand, -1);
            unk5d = 2;
            unk58 = 60.0f;
        }

        break;
    case 2:
        if (unk58 <= 0.0f)
        {
            lib_object_detach_owner(this);
            release();
            static_cast<FieldActor*>(unk18)->commands.append_node(new FieldRemoveActorCommand, -1);
            void* list = g_field_context_ref->context->object_manager;

            for (s32 i = 0; i < 5; i++)
            {
                if (parts[i])
                {
                    field_detach_and_release(list, parts[i]);
                    parts[i] = 0;
                }
            }
        }

        break;
    }
}

/** @brief Destroy the actor. */
FieldClass15A6B0::~FieldClass15A6B0()
{
}

/**
 * @brief Count down the timer; after 90 ticks either place the effects or make two actor copies, and release the
 * node unless a script record is missing.
 */
void FieldPair::func_002C4210()
{
    if (!(timer <= 0.0f))
    {
        timer -= g_frame_ticks;
    }

    switch (state)
    {
    case 0:
        timer = 90.0f;
        state = 1;
        break;
    case 1:
        if (timer <= 0.0f)
        {
            if (flag0)
            {
                unk30.w = 1.0f;
                func_004CF640(&unk30.x);
                FieldObject* target = second->target;
                FieldVec4B position(FieldVec4A(-50.0f, -190.0f, 0.0f, 1.0f));
                func_00433730(static_cast<LibTransformOwner*>(target->transform)->get_transform_matrix(), &position, &position);
                second->func_002C5690(&unk30, &position);
            }
            else
            {
                FieldClass15AAF0* controller;
                FieldCharacterActor* actor;
                FieldScript* script = reinterpret_cast<FieldScript*>(g_field_context_ref->context->script);
                controller = static_cast<FieldClass15AAF0*>(owner);
                s32 value = controller->unk108++;

                if (controller->unk108 > 3000)
                {
                    controller->unk108 = 2000;
                }

                actor = controller->func_002C83A0(controller->unk98[11], value);
                actor->set_position(&second->target->position);
                actor->rotation = second->target->rotation;
                FieldScriptRecord* record = reinterpret_cast<FieldScriptCommandState*>(script)->find_resource_record(0x3F8);

                if (!record)
                {
                    return;
                }

                script->select_packet(record->offset, ((record->packet & 0xFF0000FF) << 8 | actor->object_id << 16) | 2);
                value = controller->unk108++;

                if (controller->unk108 > 3000)
                {
                    controller->unk108 = 2000;
                }

                this->actor = controller->func_002C83A0(controller->unk98[12], value);
                this->actor->set_position(&this->actor->position);
                this->actor->rotation = second->target->rotation;
                record = reinterpret_cast<FieldScriptCommandState*>(script)->find_resource_record(0x3FA);

                if (!record)
                {
                    return;
                }

                script->select_packet(record->offset, ((record->packet & 0xFF0000FF) << 8 | this->actor->object_id << 16) | 2);
            }

            state = 2;
            lib_object_detach_owner(this);
            release();
        }

        break;
    }
}

/**
 * @brief Link two nodes, then make the controller's actor copy for them and post its script event.
 * @param first First linked node; its field object places the copy.
 * @param second Second linked node.
 */
void FieldPair::func_002C44C0(FieldThing* first, FieldThing* second)
{
    this->first = first;
    this->second = second;

    if (this->second->unk45 == D_30EAFC[this->first->unk45 * 16])
    {
        flag0 = 1;
    }
    else
    {
        flag0 = 0;
    }

    FieldClass15AAF0* controller = static_cast<FieldClass15AAF0*>(owner);

    if (controller)
    {
        bool flagged = (first->flags & 0x100) != 0;
        s32 value = controller->unk108++;

        if (controller->unk108 > 3000)
        {
            controller->unk108 = 2000;
        }

        actor = controller->func_002C83A0(controller->unk98[flagged ? 25 : 10], value);
        actor->set_position(&first->target->position);
        actor->rotation = first->target->rotation;
        FieldScript* script = reinterpret_cast<FieldScript*>(g_field_context_ref->context->script);
        FieldScriptRecord* record = reinterpret_cast<FieldScriptCommandState*>(script)->find_resource_record(flagged ? 0x40F : 0x40C);

        if (record)
        {
            script->select_packet(record->offset, ((record->packet & 0xFF0000FF) << 8 | actor->object_id << 16) | 2);
        }
    }
}

/**
 * @brief Count down the timer; once the actor copy is ready, wait 80 ticks, then either place the effects or make a
 * second actor copy, and release the node.
 */
void FieldPair::func_002C4790()
{
    if (!(timer <= 0.0f))
    {
        timer -= g_frame_ticks;
    }

    switch (state)
    {
    case 0:
        if (this->actor->is_active())
        {
            timer = 80.0f;
            state = 1;
        }

        break;
    case 1:
        if (timer <= 0.0f)
        {
            if (flag0)
            {
                unk30.w = 1.0f;
                func_004CF640(&unk30.x);
                FieldVec4B position(FieldVec4A(0.0f, -190.0f, 82.0f, 1.0f));
                func_00433730(static_cast<LibTransformOwner*>(second->target->transform)->get_transform_matrix(), &position, &position);
                second->func_002C5690(&unk30, &position);
            }
            else
            {
                FieldClass15AAF0* controller = static_cast<FieldClass15AAF0*>(owner);
                s32 value = controller->unk108++;

                if (controller->unk108 > 3000)
                {
                    controller->unk108 = 2000;
                }

                FieldCharacterActor* actor = controller->func_002C83A0(controller->unk98[11], value);
                actor->set_position(&second->target->position);
                actor->rotation = second->target->rotation;
                FieldScript* script = reinterpret_cast<FieldScript*>(g_field_context_ref->context->script);
                FieldScriptRecord* record = reinterpret_cast<FieldScriptCommandState*>(script)->find_resource_record(0x3F8);

                if (record)
                {
                    script->select_packet(record->offset, ((record->packet & 0xFF0000FF) << 8 | actor->object_id << 16) | 2);
                }
            }

            state = 2;
            lib_object_detach_owner(this);
            release();
        }

        break;
    }
}

/**
 * @brief Link two nodes, then make the controller's actor copy for them and post its script event.
 * @param first First linked node; its field object places the copy.
 * @param second Second linked node.
 */
void FieldPair::func_002C49B0(FieldThing* first, FieldThing* second)
{
    this->first = first;
    this->second = second;

    if (this->second->unk45 == D_30EAFC[this->first->unk45 * 16])
    {
        flag0 = 1;
    }
    else
    {
        flag0 = 0;
    }

    FieldClass15AAF0* controller = static_cast<FieldClass15AAF0*>(owner);

    if (controller)
    {
        bool flagged = (first->flags & 0x100) != 0;
        s32 value = controller->unk108++;

        if (controller->unk108 > 3000)
        {
            controller->unk108 = 2000;
        }

        actor = controller->func_002C83A0(controller->unk98[flagged ? 24 : 9], value);
        actor->set_position(&first->target->position);
        actor->rotation = first->target->rotation;
        FieldScript* script = reinterpret_cast<FieldScript*>(g_field_context_ref->context->script);
        FieldScriptRecord* record = reinterpret_cast<FieldScriptCommandState*>(script)->find_resource_record(flagged ? 0x40E : 0x40B);

        if (record)
        {
            script->select_packet(record->offset, ((record->packet & 0xFF0000FF) << 8 | actor->object_id << 16) | 2);
        }
    }
}

/**
 * @brief Count down the timer; once the actor copy is ready, wait 37 ticks, then either place the effects or make
 * two more actor copies, and release the node unless a script record is missing.
 */
void FieldPair::func_002C4B50()
{
    if (!(timer <= 0.0f))
    {
        timer -= g_frame_ticks;
    }

    switch (state)
    {
    case 0:
        if (this->actor->is_active())
        {
            timer = 37.0f;
            state = 1;
        }

        break;
    case 1:
        if (timer <= 0.0f)
        {
            if (flag0)
            {
                unk30.w = 1.0f;
                func_004CF640(&unk30.x);
                FieldObject* target = second->target;
                FieldVec4B position(FieldVec4A(0.0f, -190.0f, 82.0f, 1.0f));
                func_00433730(static_cast<LibTransformOwner*>(target->transform)->get_transform_matrix(), &position, &position);
                second->func_002C5690(&unk30, &position);
            }
            else
            {
                FieldClass15AAF0* controller;
                FieldCharacterActor* actor;
                FieldScript* script = reinterpret_cast<FieldScript*>(g_field_context_ref->context->script);
                controller = static_cast<FieldClass15AAF0*>(owner);
                s32 value = controller->unk108++;

                if (controller->unk108 > 3000)
                {
                    controller->unk108 = 2000;
                }

                actor = controller->func_002C83A0(controller->unk98[11], value);
                actor->set_position(&second->target->position);
                actor->rotation = second->target->rotation;
                FieldScriptRecord* record = reinterpret_cast<FieldScriptCommandState*>(script)->find_resource_record(0x3F8);

                if (!record)
                {
                    return;
                }

                script->select_packet(record->offset, ((record->packet & 0xFF0000FF) << 8 | actor->object_id << 16) | 2);
                value = controller->unk108++;

                if (controller->unk108 > 3000)
                {
                    controller->unk108 = 2000;
                }

                actor = controller->func_002C83A0(controller->unk98[12], value);
                actor->set_position(&this->actor->position);
                actor->rotation = second->target->rotation;
                record = reinterpret_cast<FieldScriptCommandState*>(script)->find_resource_record(0x3FA);

                if (!record)
                {
                    return;
                }

                script->select_packet(record->offset, ((record->packet & 0xFF0000FF) << 8 | actor->object_id << 16) | 2);
            }

            state = 1;
            lib_object_detach_owner(this);
            release();
        }

        break;
    }
}

/**
 * @brief Link two nodes, then make the controller's actor copy for them and post its script event.
 * @param first First linked node; its field object places the copy.
 * @param second Second linked node.
 */
void FieldPair::func_002C4E20(FieldThing* first, FieldThing* second)
{
    this->first = first;
    this->second = second;

    if (this->second->unk45 == D_30EAFC[this->first->unk45 * 16])
    {
        flag0 = 1;
    }
    else
    {
        flag0 = 0;
    }

    FieldClass15AAF0* controller = static_cast<FieldClass15AAF0*>(owner);

    if (controller)
    {
        bool flagged = (first->flags & 0x100) != 0;
        s32 value = controller->unk108++;

        if (controller->unk108 > 3000)
        {
            controller->unk108 = 2000;
        }

        actor = controller->func_002C83A0(controller->unk98[flagged ? 23 : 8], value);
        actor->set_position(&first->target->position);
        actor->rotation = first->target->rotation;
        FieldScript* script = reinterpret_cast<FieldScript*>(g_field_context_ref->context->script);
        FieldScriptRecord* record = reinterpret_cast<FieldScriptCommandState*>(script)->find_resource_record(flagged ? 0x40D : 0x3F9);

        if (record)
        {
            script->select_packet(record->offset, ((record->packet & 0xFF0000FF) << 8 | actor->object_id << 16) | 2);
        }
    }
}

/**
 * @brief Attach the effect to a node and its partner.
 * @param node Node the effect starts from.
 * @param partner The node's partner.
 */
void FieldClass15A7E0::link(FieldClass15AAB0* node, FieldClass15AAB0* partner)
{
    unk40 = node;
    unk44 = partner;

    if (unk44->unk45 == D_30EAFC[unk40->unk45 * 16])
    {
        unk4d_0 = 1;
    }
    else
    {
        unk4d_0 = 0;
    }
}

/** 64-byte rising cell of FieldClass15A800's grid. */
struct FieldRisingCell15A800
{
    u8 unk00[0x10];
    FieldVec4B position;
    FieldVec4B colour;
    float delay;
    float speed;
    float alpha;
    u8 unk3c[4];
};

/**
 * @brief Raise a cell and count down its delay; once the delay runs out, fade it.
 * @param cell Cell to step.
 * @return False once the cell has faded out.
 */
static inline bool field_rising_cell_step(FieldRisingCell15A800* cell)
{
    cell->position.y += cell->speed;
    float ticks = g_frame_ticks;
    cell->delay -= ticks;

    if (cell->delay < 0.0f)
    {
        cell->alpha -= 2.0f * g_frame_ticks;
        cell->colour.w = cell->alpha;

        if (cell->alpha <= 0.0f)
        {
            return false;
        }
    }

    return true;
}

/**
 * @brief Move the live cells up, copy them into an output batch and grow the vf26/vf27 bounds; once their delay runs
 *        out fade them and retire the transparent ones.
 * @param capacity Output budget, counted in steps of the column count.
 * @param output FieldParticleOutput records.
 * @return Entries used.
 */
s32 FieldClass15A800::func_slot18(s32 capacity, void* output)
{
    FieldParticleOutput* record = static_cast<FieldParticleOutput*>(output);
    s32 processed = 0;

    while (processed < capacity && unk28 < unk0C)
    {
        if (!unk1C->test(unk28))
        {
            unk28++;
            continue;
        }

        FieldRisingCell15A800* cell = reinterpret_cast<FieldRisingCell15A800*>(unk14 + unk28 * 64);
        bool alive = field_rising_cell_step(cell);
        record->unk00.set(cell->position);
        record->unk10.set(cell->colour);
        vu0_load_vf1(&record->unk00);
        vu0_extend_bounds_vf1();

        if (!alive)
        {
            unk1C->reset(unk28);
        }

        processed += unk10;
        record += unk10;
        unk28++;
    }

    return processed;
}

/** @brief Place three grey cells at random spots around the anchor's transformed position. */
void FieldClass15AA70::func_slot20()
{
    if (anchor != 0)
    {
        LibClass174228* cell = 0;
        FieldVec4A origin = unk30;
        func_00433730(anchor->get_transform_matrix(), &origin, &origin);

        for (s32 i = 0; i < 3; i++)
        {
            FieldVec4A position = origin;
            position.x += resident_random_range(-20, 20);
            position.z += resident_random_range(-20, 20);
            cell = 0;
            s32 value = 0;

            if (unk18->claim_cell(reinterpret_cast<LibVector4*>(&position), &cell, &value) != -1)
            {
                float shade = resident_random_range(64, 255);
                reinterpret_cast<FieldVec4B&>(cell->unk20) = FieldVec4A(shade, shade, shade, 128.0f);
                float scale = 0.01f * resident_random_range(100, 200);
                LibClass174228* claimed = cell;
                claimed->unk34 = scale;
                claimed->unk38 = 128.0f;
            }
        }
    }
}

/** @brief Start the effect once, then count its time down and add grid cells until it runs out. */
void FieldClass15AA70::update()
{
    if (!unk20_2)
    {
        func_slot34();
        unk20_2 = 1;
    }
    else
    {
        remaining_ticks -= g_frame_ticks;

        if (remaining_ticks < 0.0f)
        {
            if (!has_set_bits())
            {
                release();
            }
        }
        else
        {
            func_slot20();
        }
    }
}

/**
 * @brief Set the linked model to blended primitive kind 0 with fog off and a bounding sphere of radius 60000.
 * @param target Linked model.
 */
void FieldClass15AA70::func_slot1c(LibObject1751A0* target)
{
    target->set_primitive(0, 0, 1, 0.5f);
    target->set_fog_enabled(0);
    target->unkadf = 0;
    target->unkabc = 0.0f;
    target->unkae0 = 1;
    target->unkaa4 = 1.0f;
    FieldVec4B sphere(0.0f, 0.0f, 0.0f, 60000.0f);
    reinterpret_cast<FieldVec4B&>(target->bounding_sphere) = sphere;
}

// TODO: Every caller leaves out the last argument, so the position output is my guess from the stack slot it leaves.
/**
 * @brief Read a record's heading plus an offset, in radians from -pi.
 * @param controller Controller holding the records.
 * @param key Record index.
 * @param offset Offset in degrees.
 * @param position Optional output for the record's position.
 * @return The heading.
 */
static inline float record_heading(FieldClass15AAF0* controller, const s8& key, s16 offset, FieldVec4A* position = 0)
{
    float angle = offset;
    FieldNodeRecord14* record = &controller->unk100[key];
    angle = 0.017453292f * (angle + record->heading);

    if (angle < -3.1415927f)
    {
        angle += 6.2831855f;
    }

    if (position)
    {
        FieldVec4A point;
        point.x = record->x;
        point.y = record->y;
        point.z = record->z;
        point.w = 1.0f;
        *position = point;
    }

    return angle;
}

/**
 * @brief Park a node's actor at the end of its move: clear its tint's alpha, reset its state, and turn its target to
 *        the record's heading.
 */
void FieldNode::func_002C5480()
{
    unk38 = 10.0f;
    FieldVec4B color = reinterpret_cast<FieldVec4B&>(static_cast<FieldObject*>(unk18)->color);
    color.w = 0.0f;
    reinterpret_cast<FieldVec4B&>(static_cast<FieldObject*>(unk18)->color) = color;
    static_cast<FieldObject*>(unk18)->apply_blend_mode(reinterpret_cast<void*>(2));
    unk47.unk6 = 1;
    unk44 = 0;

    if (unk24 != 0)
    {
        float heading = record_heading(static_cast<FieldClass15AAF0*>(owner), key, unk3c);
        update_heading(unk24->actor, heading, 0.0f);
    }
}

/**
 * @brief Release a node, or start it fading out unless its bit 2 is set or the release is forced.
 * @param force Nonzero to release the node even when its bit 2 is clear.
 * @param duration Fade value stored at offset 0x34 when the node is kept.
 */
void FieldNode::func_002C5590(s32 force, float duration)
{
    if (unk47.unk2 || force)
    {
        if (unk24 != 0)
        {
            unk24->func_002C7460(1, 1);
        }

        if (unk18 != 0)
        {
            field_detach_and_release(g_field_context_ref->context->object_manager, unk18);
            unk18 = 0;
        }

        release();
    }
    else
    {
        unk47.unk5 = 1;
        unk43 = 0;
        unk34 = duration;
    }
}

void set_motion_selector(FieldMotion* object, u8 value, s16 index, float rate)
{
    object->flag4 = 1;

    if (index != -1)
    {
        object->unk3E = index;
    }
    else
    {
        object->unk3E = object->unk3C;
    }

    object->unk46 = value;
    object->unk41 = 0;
    object->unk30 = rate;
}

/**
 * @brief Create a node's effect objects at a placement unless the node's flag is set.
 * @param orientation Orientation for the effects.
 * @param position Position for the effects.
 */
void FieldThing::func_002C5690(const FieldVec4A* orientation, const FieldVec4B* position)
{
    if (unk47.unk2)
    {
        return;
    }

    FieldClass156E60* effect = new (0) FieldClass156E60;

    if (effect == 0)
    {
        return;
    }

    effect->unk30 = *orientation;
    FieldVec4A point(0.0f, -190.0f, 20.0f, 1.0f);
    func_00433730(static_cast<LibTransformOwner*>(this->target->transform)->get_transform_matrix(), &point, &point);
    effect->unk20 = point;
    g_update_list->append_node(effect, -1);
    bool clear = !(flags & 0x100);
    FieldClass15AAF0* controller = static_cast<FieldClass15AAF0*>(owner);
    s32 value = controller->unk108++;

    if (controller->unk108 > 3000)
    {
        controller->unk108 = 2000;
    }

    FieldCharacterActor* actor = controller->func_002C83A0(controller->unk98[clear ? 15 : 16], value);
    actor->set_position(&this->target->position);
    FieldScript* script = reinterpret_cast<FieldScript*>(g_field_context_ref->context->script);
    FieldScriptRecord* record = reinterpret_cast<FieldScriptCommandState*>(script)->find_resource_record(clear ? 0x3F6 : 0x3F7);

    if (record == 0)
    {
        return;
    }

    script->select_packet(record->offset, ((record->packet & 0xFF0000FF) << 8 | actor->object_id << 16) | 2);
    FieldClass15A690* spark = new FieldClass15A690;

    if (spark == 0)
    {
        return;
    }

    owner->append_node(spark, -1);
    FieldObject* target;
    s8 key;
    key = unk45;
    target = this->target;
    controller = static_cast<FieldClass15AAF0*>(spark->owner);
    value = controller->unk108++;

    if (controller->unk108 > 3000)
    {
        controller->unk108 = 2000;
    }

    actor = controller->func_002C83A0(controller->unk98[key + 17], value);
    actor->set_position(&target->position);
    actor->rotation = target->rotation;
    spark->unk18 = actor;
    spark->unk54 = target;
    spark->unk5c = key;
    spark->unk30 = *reinterpret_cast<const FieldVec4A*>(position);
    spark->unk30.y += 50.0f;
    spark->unk58 = 8.0f;
    spark->unk1c = (flags & ~0x20000) | 0x80000;
    unk47.unk2 = 1;
    unk30 = 12.0f;
    unk42 = 0;
}

void func_002C5A10(FieldMotion* object, s32 value, s32 mode, float rate)
{
    if (object->flag2 || object->flag0)
    {
        return;
    }

    object->flag0 = 1;
    object->flag1 = mode;
    object->unk40 = 0;
    object->unk28 = value;
    object->unk30 = rate;
}

/** @brief Release the attached object, then queue this object for release. */
void FieldClass15AAB0::release()
{
    if (unk2C != 0)
    {
        unk2C->release();
        unk2C = 0;
    }

    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

/**
 * @brief Find the first node holding a key with bit 16 of its kind set.
 * @param list Controller whose list is searched.
 * @param key Key to find.
 * @return The node, or null.
 */
static inline FieldNode* find_node_key(FieldClass15AAF0* list, s8 key)
{
    FieldNode* node = reinterpret_cast<FieldNode*>(&list->sentinel);

    for (;;)
    {
        node = node->get_next();

        if (reinterpret_cast<FieldNode*>(&list->sentinel) == node)
        {
            break;
        }

        if ((node->flags & 0x10000) && key == node->key)
        {
            return node;
        }
    }

    return 0;
}

/**
 * @brief Turn a node's actor, and its target's actor, to face another node's actor.
 * @param node Node to turn.
 * @param other Node to face.
 */
static inline void face_node(FieldClass15AAB0* node, FieldClass15AAB0* other)
{
    FieldVec4B direction;
    direction = reinterpret_cast<const FieldVec4B&>(static_cast<FieldCharacterActor*>(other->unk18)->position) -
                reinterpret_cast<const FieldVec4B&>(static_cast<FieldCharacterActor*>(node->unk18)->position);
    direction.w = 1.0f;
    func_004CF640(&direction.x);
    direction.w = 0.0f;
    static_cast<FieldCharacterActor*>(node->unk18)->apply_scaled_vector(&direction, 0.5f);

    if (node->unk24)
    {
        static_cast<FieldCharacterActor*>(node->unk24->unk18)->apply_scaled_vector(&direction, 0.5f);
    }
}

/**
 * @brief Make a marker copy for a node above its target and post the marker's script record.
 * @param node Node the marker is made for.
 */
static inline void spawn_marker(FieldClass15AAB0* node)
{
    bool clear = !(node->unk1c & 0x100);
    FieldClass15AAF0* controller = static_cast<FieldClass15AAF0*>(node->owner);
    s32 value = controller->unk108++;

    if (controller->unk108 > 3000)
    {
        controller->unk108 = 2000;
    }

    FieldCharacterActor* actor = controller->func_002C83A0(controller->unk98[clear ? 13 : 14], value);
    FieldVec4A position = node->unk24->unk30;
    position.y += 25.0f;
    actor->set_position(&position);
    FieldScript* script = reinterpret_cast<FieldScript*>(g_field_context_ref->context->script);
    FieldScriptRecord* record = reinterpret_cast<FieldScriptCommandState*>(script)->find_resource_record(clear ? 0x3FB : 0x3FC);

    if (record)
    {
        script->select_packet(record->offset, ((record->packet & 0xFF0000FF) << 8 | actor->object_id << 16) | 2);
    }
}

/**
 * @brief Attach a glow to an anchor for a limited time.
 * @param glow Glow to place.
 * @param offset Offset from the anchor.
 * @param ticks Time the glow stays, in ticks.
 * @param anchor Transform the glow follows.
 */
static inline void place_glow(FieldClass15AA70* glow, const FieldVec4A& offset, float ticks, LibTransformOwner* anchor)
{
    glow->remaining_ticks = ticks;
    glow->anchor = anchor;
    glow->unk30 = offset;
}

/**
 * @brief Set an actor's velocity.
 * @param actor Actor to change.
 * @param velocity New velocity.
 */
static inline void set_velocity(FieldCharacterActor* actor, const FieldVec4B& velocity)
{
    reinterpret_cast<FieldVec4B&>(actor->color) = velocity;
}

extern s32 D_30EAF0[];

extern float D_30EAF4[];

extern const char D_31AFE0[];

// TODO: The game inlines the six-level effect constructor chains here, one more than the unit allows.
#pragma push
#pragma inline_depth(6)
/** @brief Run the node's turn, swap, lift, drop and return steps, then count its timer down. */
void FieldClass15AAB0::update()
{
    if (!unk18)
    {
        return;
    }

    if (unk38 <= 0.0f)
    {
        FieldVec4A position = static_cast<FieldCharacterActor*>(unk24->unk18)->position;
        position.y -= 52.0f;
        static_cast<FieldCharacterActor*>(unk18)->set_position(&position);
    }

    if (unk47_0)
    {
        FieldClass15AAB0* partner;
        FieldScript* script = reinterpret_cast<FieldScript*>(g_field_context_ref->context->script);

        switch (unk40)
        {
        case 0:
            if (unk30 <= 0.0f)
            {
                if (!unk47_1)
                {
                    face_node(this, unk28);
                    partner = unk28;
                    face_node(partner, this);
                }

                FieldScriptRecord* record = reinterpret_cast<FieldScriptCommandState*>(script)->find_resource_record(10000);

                if (!record)
                {
                    break;
                }

                script->select_packet(record->offset,
                                      (((s32)record->packet & 0xFF0000FF) << 8 | static_cast<FieldCharacterActor*>(unk18)->object_id << 16) | 2);
                unk30 = 30.0f;
                unk40 = 1;
            }

            break;
        case 1:
            if (unk30 <= 0.0f)
            {
                reinterpret_cast<FieldNodeTarget*>(unk24)->func_002C7460(1, 0);
                unk40 = 2;
            }

            break;
        case 2:
            if (!static_cast<FieldCharacterActor*>(unk18)->is_moving())
            {
                unk40 = 3;
            }

            break;
        case 3:
        {
            FieldScriptRecord* record = reinterpret_cast<FieldScriptCommandState*>(script)->find_resource_record(D_30EAF0[unk45 * 4]);

            if (record)
            {
                script->select_packet(record->offset,
                                      (((s32)record->packet & 0xFF0000FF) << 8 | static_cast<FieldCharacterActor*>(unk18)->object_id << 16) | 2);
            }

            unk30 = D_30EAF4[unk45 * 4];
            unk40 = 4;
            unk47_3 = false;

            switch (unk45)
            {
            case 0:
            case 3:
            {
                FieldClass15A7C0* effect = new FieldClass15A7C0;

                if (!effect)
                {
                    break;
                }

                owner->append_node(effect, -1);
                effect->link(this, unk28);
                break;
            }
            case 1:
            case 4:
            {
                FieldClass15AA70* glow = new FieldClass15AA70;

                if (glow)
                {
                    LibTransformOwner* anchor = static_cast<LibTransformOwner*>(
                        lib_find_named_entry(static_cast<LibEntryManager*>(static_cast<FieldCharacterActor*>(unk18)->scene), D_31AFE0));

                    if (unk45 == 1)
                    {
                        place_glow(glow, FieldVec4A(0.0f, 0.0f, 60.0f, 1.0f), 60.0f, anchor);
                    }
                    else
                    {
                        place_glow(glow, FieldVec4A(-6.0f, 0.0f, 34.0f, 1.0f), 59.0f, anchor);
                    }

                    static_cast<FieldEffectList*>(g_field_context_ref->context->effects)->append_node(glow, -1);
                    FieldClass15A7A0* effect = new FieldClass15A7A0;

                    if (!effect)
                    {
                        break;
                    }

                    owner->append_node(effect, -1);
                    effect->link(this, unk28);
                }

                unk47_3 = false;
                break;
            }
            case 2:
            case 5:
            {
                FieldClass15A780* effect = new FieldClass15A780;

                if (!effect)
                {
                    break;
                }

                owner->append_node(effect, -1);
                effect->link(this, unk28);
                break;
            }
            }

            break;
        }
        case 4:
        {
            float duration = D_30EAF4[unk45 * 4];

            switch (unk45)
            {
            case 0:
            case 3:
                if (!unk47_3 && unk30 <= duration - 21.0f)
                {
                    unk47_3 = 1;
                }

                break;
            case 1:
            case 4:
                if (!unk47_3 && unk30 <= duration - 66.0f)
                {
                    unk47_3 = 1;
                }

                break;
            }

            if (unk30 <= 0.0f)
            {
                reinterpret_cast<FieldNodeTarget*>(unk24)->func_002C7460(0, 0);
                unk30 = 90.0f;

                const s8* kind = &D_30EAFC[unk45 * 16];

                if (*kind == unk28->unk45)
                {
                    unk40 = 6;
                }
                else
                {
                    unk40 = 5;
                }
            }

            break;
        }
        case 5:
            if (unk30 <= 0.0f)
            {
                if (!unk47_1)
                {
                    partner = unk28;

                    if (!partner->unk47_2 && !partner->unk47_0)
                    {
                        partner->unk47_0 = 1;
                        partner->unk47_1 = 1;
                        partner->unk40 = 0;
                        partner->unk28 = this;
                        partner->unk30 = 0.0f;
                    }
                }

                unk47_0 = false;
            }

            break;
        case 6:
            if (unk30 <= 0.0f)
            {
                unk47_0 = false;
            }

            break;
        }
    }

    if (unk47_4)
    {
        switch (unk41)
        {
        case 0:
            if (unk30 <= 0.0f)
            {
                unk30 = 15.0f;

                if (!unk47_2)
                {
                    spawn_marker(this);
                }

                unk41 = 1;
                static_cast<FieldCharacterActor*>(unk18)->commands.append_node(new FieldScalarInterpolateCommand(0.0f, 2, 30.0f), -1);
                static_cast<FieldCharacterActor*>(unk18)->commands.append_node(new FieldWaitStateBitCommand, -1);
            }

            break;
        case 1:
            if (unk30 <= 0.0f)
            {
                reinterpret_cast<FieldNodeTarget*>(unk24)->func_002C7460(1, 0);
                float angle = record_heading(static_cast<FieldClass15AAF0*>(owner), unk24->unk20, 0);
                update_heading((*reinterpret_cast<FieldNodeTarget**>(&unk24))->actor, angle, 0.0f);
                unk30 = 15.0f;
                unk41 = 2;
            }

            break;
        case 2:
            if (unk30 <= 0.0f)
            {
                FieldClass15AAF0* controller = static_cast<FieldClass15AAF0*>(owner);
                float angle = record_heading(controller, unk46, unk3e);
                unk24 = reinterpret_cast<FieldClass15AAD0*>(find_node_key(controller, unk46));
                reinterpret_cast<FieldNodeTarget*>(unk24)->func_002C7460(0, 0);
                update_heading(static_cast<FieldCharacterActor*>(unk24->unk18), angle, 0.0f);
                update_heading(static_cast<FieldCharacterActor*>(unk18), angle, 0.0f);
                unk20 = unk46;
                static_cast<FieldCharacterActor*>(unk18)->commands.append_node(new FieldScalarInterpolateCommand(1.0f, 2, 30.0f), -1);
                static_cast<FieldCharacterActor*>(unk18)->commands.append_node(new FieldWaitStateBitCommand, -1);
                static_cast<FieldCharacterActor*>(unk18)->commands.append_node(new FieldScalarInterpolateCommand(1.0f, 0, 0.0f), -1);
                spawn_marker(this);
                unk30 = 30.0f;
                unk41 = 3;
            }

            break;
        case 3:
            if (unk30 <= 0.0f)
            {
                unk47_2 = false;
                unk47_4 = false;
                unk3c = unk3e;
            }

            break;
        }
    }

    if (unk47_2)
    {
        switch (unk42)
        {
        case 0:
            if (unk30 <= 0.0f)
            {
                FieldVec4B velocity = static_cast<FieldCharacterActor*>(unk18)->color;
                velocity.w = 0.0f;
                set_velocity(static_cast<FieldCharacterActor*>(unk18), velocity);
                static_cast<FieldCharacterActor*>(unk18)->apply_blend_mode((void*)2);
                unk30 = 110.0f;

                if (unk2C)
                {
                    unk2C->release();
                    unk2C = 0;
                }

                unk42 = 1;
            }

            break;
        case 1:
            if (unk30 <= 0.0f)
            {
                update_heading(static_cast<FieldCharacterActor*>(unk24->unk18), record_heading(static_cast<FieldClass15AAF0*>(owner), unk20, 0), 0.0f);
                reinterpret_cast<FieldNodeTarget*>(unk24)->func_002C7460(1, 0);
                unk42 = 2;
            }

            break;
        case 2:
            break;
        }
    }

    if (unk47_5)
    {
        switch (unk43)
        {
        case 0:
            if (!(unk34 <= 0.0f))
            {
                unk34 -= g_frame_ticks;
                break;
            }

            unk43 = 1;
        case 1:
            unk30 = 60.0f;

            if (!unk47_2)
            {
                spawn_marker(this);
            }

            unk43 = 2;
            static_cast<FieldCharacterActor*>(unk18)->commands.append_node(new FieldScalarInterpolateCommand(0.0f, 2, 60.0f), -1);
            static_cast<FieldCharacterActor*>(unk18)->commands.append_node(new FieldWaitStateBitCommand, -1);
            break;
        case 2:
            if (unk30 <= 0.0f)
            {
                update_heading(static_cast<FieldCharacterActor*>(unk24->unk18), record_heading(static_cast<FieldClass15AAF0*>(owner), unk20, 0), 0.5f);
                reinterpret_cast<FieldNodeTarget*>(unk24)->func_002C7460(1, 0);

                if (unk18)
                {
                    field_detach_and_release(g_field_context_ref->context->object_manager, unk18);
                    unk18 = 0;
                }

                release();
                return;
            }

            break;
        }
    }

    if (unk47_6)
    {
        switch (unk44)
        {
        case 0:
        {
            if (!(unk38 <= 0.0f))
            {
                unk38 -= g_frame_ticks;
                break;
            }

            FieldScript* script = reinterpret_cast<FieldScript*>(g_field_context_ref->context->script);
            FieldScriptRecord* record = reinterpret_cast<FieldScriptCommandState*>(script)->find_resource_record(unk45 + 0x3FD);

            if (!record)
            {
                break;
            }

            script->select_packet(record->offset, (((s32)record->packet & 0xFF0000FF) << 8 | static_cast<FieldCharacterActor*>(unk18)->object_id << 16) | 2);
            unk44 = 1;
            unk30 = 2.0f;
            break;
        }
        case 1:
            if (unk30 <= 0.0f)
            {
                spawn_marker(this);
                reinterpret_cast<FieldNodeTarget*>(unk24)->func_002C7460(0, 0);
                static_cast<FieldCharacterActor*>(unk18)->commands.append_node(new FieldScalarInterpolateCommand(1.0f, 2, 60.0f), -1);
                static_cast<FieldCharacterActor*>(unk18)->commands.append_node(new FieldWaitStateBitCommand, -1);
                static_cast<FieldCharacterActor*>(unk18)->commands.append_node(new FieldScalarInterpolateCommand(1.0f, 0, 0.0f), -1);
                unk47_6 = false;
                unk44 = 1;
            }

            break;
        }
    }

    if (!(unk30 <= 0.0f))
    {
        unk30 -= g_frame_ticks;
    }
}
#pragma pop

/** Object owned at offset 0x50 of FieldCountdown5C, with its vtable pointer after one word. */
class FieldOwned5C50
{
public:
    u32 unk00;

    virtual ~FieldOwned5C50();
};

/** Partial receiver with a countdown at offset 0x5C and state flags after it. */
struct FieldCountdown5C
{
    /**
     * @brief Destroy the display object, then delete the owned object unless it is shared.
     */
    void func_002C7330();

    /**
     * @brief Release the receiver's objects, then queue the receiver for release.
     */
    void func_002C73C0();

    /**
     * @brief Count the delay down; once it has run out, run the handler its state flags pick.
     */
    void func_002C7600();

    u8 pad00[0x50];
    FieldOwned5C50* owned;
    LibListObject* display;
    u8 pad58[4];
    float countdown;
    u8 pad60[4];
    s8 unk64;
    u8 unk65_0 : 1;
    u8 unk65_1 : 1;
    u8 unk65_2 : 1;
    u8 shared : 1;
    u8 unk65_4_7 : 4;
};

/**
 * @brief Destroy the display object, then delete the owned object unless it is shared.
 * @param object Receiver to clear.
 */
static inline void release_countdown_objects(FieldCountdown5C* object)
{
    if (object->display)
    {
        object->display->destroy();
        object->display = 0;
    }

    if (!object->shared && object->owned)
    {
        delete object->owned;
        object->owned = 0;
    }

    object->owned = 0;
}

/**
 * @brief Destroy the display object, then delete the owned object unless it is shared.
 */
void FieldCountdown5C::func_002C7330()
{
    release_countdown_objects(this);
}

/**
 * @brief Release the receiver's objects, then queue the receiver for release.
 */
void FieldCountdown5C::func_002C73C0()
{
    release_countdown_objects(this);
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

/**
 * @brief Append a keyed node holding three vectors to the list, taking the vectors by reference.
 * @param list List to append to.
 * @param position First vector.
 * @param second Second vector.
 * @param third Third vector.
 * @param key Node key.
 */
static inline void append_key(FieldMotionTrack* list, const FieldVec4A& position, const FieldVec4A& second,
                              const FieldVec4A& third, float key)
{
    list->field_motion_track_append(&position, &second, &third, key);
}

/**
 * @brief Place the target's actor at the target's position, either at once or by easing its list there.
 * @param keep_height Nonzero to keep the position's height; zero raises it by 25.
 * @param snap Nonzero to move the actor at once.
 */
void FieldNodeTarget::func_002C7460(s32 keep_height, s32 snap)
{
    FieldActorMotionTrack* list = static_cast<FieldActorMotionTrack*>(actor->motion_track);

    if (list)
    {
        list->clear();
    }

    if (snap)
    {
        FieldVec4A position = unk30;

        if (!keep_height)
        {
            position.y += 25.0f;
        }

        actor->set_position(&position);
        return;
    }

    FieldVec4A position = actor->position;
    append_key(list, position, FieldVec4A(1.0f), FieldVec4A(1.0f), 0.25f);
    position = unk30;

    if (!keep_height)
    {
        position.y += 25.0f;
    }

    append_key(list, position, FieldVec4A(1.0f), FieldVec4A(1.0f), 0.25f);
    list->rebuild(&actor->position.x, 0);
    list->reach_scale = 0.5f;
    actor->set_motion_state(1, 0.0f);
}

void func_3303A0(FieldCountdown5C* object);

void func_330580(FieldCountdown5C* object);

/**
 * @brief Count the delay down; once it has run out, run the handler its state flags pick.
 */
void FieldCountdown5C::func_002C7600()
{
    if (countdown > 0.0f)
    {
        countdown -= g_frame_ticks;
    }
    else if (unk64 != 0)
    {
        func_3303A0(this);
    }
    else if (unk65_1)
    {
        func_330580(this);
    }
}

/** Partial receiver holding a registered object at offset 0x18. */
struct FieldRegistered18
{
    /**
     * @brief Remove the held object from the field context's list and forget it.
     */
    void func_002C7680();

    u8 pad00[0x18];
    void* object;
};

/**
 * @brief Remove the held object from the field context's list and forget it.
 */
void FieldRegistered18::func_002C7680()
{
    if (this->object != 0)
    {
        field_detach_and_release(g_field_context_ref->context->object_manager, this->object);
        this->object = 0;
    }
}

/**
 * @brief Find the first node with flag 0x10000 and the given key.
 * @param key Signed key at offset 0x20 of the node.
 * @return The node, or null when none matches.
 */
FieldNode* FieldList::func_002C76C0(s8 key)
{
    FieldNode* node = &sentinel;

    for (;;)
    {
        node = node->get_next();

        if (&sentinel == node)
        {
            break;
        }

        if ((node->flags & 0x10000) && key == node->key)
        {
            return node;
        }
    }

    return 0;
}

/**
 * @brief Find the first node with flag 0x20000 and the given key.
 * @param object List to search.
 * @param key Signed key at offset 0x20 of the node.
 * @return The node, or null when none matches.
 */
static inline FieldNode* find_fading_node(FieldList* object, s8 key)
{
    FieldNode* node = &object->sentinel;

    for (;;)
    {
        node = node->get_next();

        if (&object->sentinel == node)
        {
            break;
        }

        if ((node->flags & 0x20000) && key == node->key)
        {
            return node;
        }
    }

    return 0;
}

/**
 * @brief Find the first node with flag 0x20000 and the given key.
 * @param key Signed key at offset 0x20 of the node.
 * @return The node, or null when none matches.
 */
FieldNode* FieldList::func_002C7720(s8 key)
{
    return find_fading_node(this, key);
}

void mark_matching_nodes(FieldList* object)
{
    FieldNode* node = &object->sentinel;

    for (;;)
    {
        node = node->get_next();

        if (&object->sentinel == node)
        {
            break;
        }

        if (node->flags & 0x10000)
        {
            node->unk64 = 1;
        }
    }

    object->unk126 = 0;
}

/**
 * @brief Release every node with flag 0x20000 whose bit 2 allows it, and start the others fading out.
 */
void FieldList::func_002C77C0()
{
    FieldNode* node = &sentinel;

    for (;;)
    {
        node = node->get_next();

        if (&sentinel == node)
        {
            break;
        }

        if (!(node->flags & 0x20000))
        {
            continue;
        }

        FieldNodeFlags47* bits = &node->unk47;

        if (bits->unk2)
        {
            if (node->unk24 != 0)
            {
                node->unk24->func_002C7460(1, 1);
            }

            void** held = &node->unk18;

            if (*held != 0)
            {
                field_detach_and_release(g_field_context_ref->context->object_manager, *held);
                *held = 0;
            }

            node->release();
        }
        else
        {
            bits->unk5 = 1;
            node->unk43 = 0;
            node->unk34 = 0.0f;
        }
    }

    unk126 = 0;
}

/**
 * @brief Release the node with flag 0x20000 and the given key, or start it fading out.
 * @param key Signed key at offset 0x20 of the node.
 * @param force Nonzero to release the node even when its bit 2 is clear.
 * @param duration Fade value stored at offset 0x34 when the node is kept.
 */
void FieldList::func_002C78B0(s8 key, s32 force, float duration)
{
    FieldNode* node = find_fading_node(this, key);

    if (node == 0)
    {
        return;
    }

    unk126--;

    if (node->unk47.unk2 || force)
    {
        if (node->unk24 != 0)
        {
            node->unk24->func_002C7460(1, 1);
        }

        if (node->unk18 != 0)
        {
            field_detach_and_release(g_field_context_ref->context->object_manager, node->unk18);
            node->unk18 = 0;
        }

        node->release();
    }
    else
    {
        node->unk47.unk5 = 1;
        node->unk43 = 0;
        node->unk34 = duration;
    }
}

/**
 * @brief Place an actor at a point.
 * @param actor Actor to place.
 * @param position Point; its w is set to one.
 */
static inline void place_actor(FieldCharacterActor* actor, FieldVec4B position)
{
    position.w = 1.0f;
    actor->set_position(reinterpret_cast<FieldVec4A*>(&position));
}

/**
 * @brief Find the first node holding a key with bit 16 of its kind set.
 * @param list List to search.
 * @param key Key to find.
 * @return The node, or null.
 */
static inline FieldNode* find_key(FieldList* list, s8 key)
{
    FieldNode* node = &list->sentinel;

    for (;;)
    {
        node = node->get_next();

        if (&list->sentinel == node)
        {
            break;
        }

        if ((node->flags & 0x10000) && key == node->key)
        {
            return node;
        }
    }

    return 0;
}

/**
 * @brief Copy a slot's actor for a list.
 * @param list List the copy is made for.
 * @param slot Slot whose actor is copied.
 * @param value Value stored in the copy.
 * @return The copy.
 */
static inline FieldCharacterActor* copy_slot_actor(FieldList* list, s8 slot, u32 value)
{
    return reinterpret_cast<FieldClass15AAF0*>(list)->func_002C83A0(list->unk98[slot], value);
}

/**
 * @brief Add one node for each key, taking the keys in order and filling the six slots by their counts.
 * @param counts Key count for each of the six slots.
 * @param keys Keys, all slots back to back.
 * @param flag Mode flag passed to each add.
 */
void FieldList::func_002C79C0(const s8* counts, const s8* keys, s32 flag)
{
    s32 k = 0;

    for (s32 i = 0; i < 6; i++)
    {
        for (s32 j = 0; j < counts[i]; j++)
        {
            func_002C7A90(i, keys[k], flag);
            k++;
        }
    }
}

extern ResidentHeap* D_001B6698;

/** Node kind table entry, one per slot. */
struct FieldSlotKind
{
    u32 flags;
    u32 unk04;
};

extern FieldSlotKind D_30EA14[];

void func_32FDF0(FieldNode* node, u8 flag);

/**
 * @brief Add a node with a slot and key to the list: copy the slot's actor with the next free value, place and turn
 *        it at the key's record, then link a new node to it and to the first node already holding the key.
 * @param slot Slot index.
 * @param key Signed key.
 * @param flag Nonzero to turn the actor round.
 */
void FieldList::func_002C7A90(s8 slot, s8 key, s32 flag)
{
    unk126++;
    FieldNode* node = &sentinel;
    u32 value = 1000;

    for (;;)
    {
        node = node->get_next();

        if (&sentinel == node)
        {
            break;
        }

        u32 next = static_cast<FieldCharacterActor*>(node->unk18)->object_id;

        if (value < next)
        {
            value = next;
        }
    }

    u32 kind = D_30EA14[slot].flags;
    FieldCharacterActor* actor = copy_slot_actor(this, slot, value + 1);
    actor->actor_flags = 0x880000E;
    FieldNodeRecord14* record = &records[key];
    place_actor(actor, FieldVec4A(100000.0f, record->y - 52.0f, record->z, 1.0f));
    s16 angle = flag ? 180 : 0;
    update_heading(actor, 3.1415927f * (2.0f * (record->heading + angle)) / 360.0f, 0.0f);

    if (unk12c_3)
    {
        D_001B6698 = static_cast<ResidentHeap*>(g_field_context_ref->context->resident_heap);
    }

    FieldClass15AAB0* added = new FieldClass15AAB0;

    if (unk12c_3)
    {
        D_001B6698 = static_cast<ResidentHeap*>(g_field_context_ref->context->field_heap);
    }

    if (added)
    {
        reinterpret_cast<FieldUpdateList*>(&sentinel)->append_node(added, -1);
        FieldNode* found = find_key(this, key);
        FieldNode* fresh = reinterpret_cast<FieldNode*>(added);
        fresh->unk18 = actor;
        fresh->flags = kind;
        fresh->key = key;
        fresh->unk3c = angle;

        switch (fresh->flags)
        {
        case 0x20001:
            fresh->unk45[0] = 0;
            break;
        case 0x20002:
            fresh->unk45[0] = 1;
            break;
        case 0x20004:
            fresh->unk45[0] = 2;
            break;
        case 0x20101:
            fresh->unk45[0] = 3;
            break;
        case 0x20102:
            fresh->unk45[0] = 4;
            break;
        case 0x20104:
            fresh->unk45[0] = 5;
            break;
        }

        fresh->unk24 = reinterpret_cast<FieldNodeTarget*>(found);
        fresh->func_002C5480();
        u8 linked = unk12c_2;

        if (linked)
        {
            func_32FDF0(fresh, linked);
        }
    }
}

/**
 * @brief Keep the six slot counts and a copy of the keys for adding later, and mark them pending.
 * @param counts Key count for each of the six slots.
 * @param keys Keys, all slots back to back.
 * @param flag Mode flag for the adds.
 */
void FieldList::func_002C7EE0(const s8* counts, const s8* keys, s32 flag)
{
    unk12c_1 = flag;
    memcpy_guess(this->counts, counts, 6);
    unk126 = 0;

    for (s32 i = 0; i < 6; i++)
    {
        unk126 += this->counts[i];
    }

    this->keys = new (0) s8[unk126];
    memcpy_guess(this->keys, keys, unk126);
    unk12c_0 = 1;
}

/**
 * @brief Keep the value, then rebuild the record table: copy the single records and expand each grid triple (two
 *        corners and a column/row count) into cells with alternating flags.
 * @param records Source records, ended by one whose x is the largest float.
 * @param value Value stored at offset 0x130.
 */
void FieldList::func_002C7FD0(FieldNodeRecord14* records, u32 value)
{
    unk130 = value;
    s8 clear = 0;
    s8 set = 0;
    FieldNodeRecord14* first = records;

    while (records->x != 3.4028235e38f)
    {
        switch (records->kind)
        {
        case 0:
            if (records->flag0)
            {
                set++;
            }
            else
            {
                clear++;
            }

            records++;
            break;
        case 1:
        {
            records += 2;
            s8 count = (u32)(records->x * records->z);
            clear += count / 2;
            set += count / 2;

            if (count & 1)
            {
                if (records->flag0)
                {
                    set++;
                }
                else
                {
                    clear++;
                }
            }

            records++;
            break;
        }
        }
    }

    unk139 = clear + set;
    s32 total = unk139;
    void* heap = resident_exchange_allocation_heap(g_field_context_ref->context->field_heap);
    this->records = new (0) FieldNodeRecord14[total];
    resident_exchange_allocation_heap(heap);
    FieldNodeRecord14* cell = this->records;

    if (cell)
    {
        records = first;

        while (records->x != 3.4028235e38f)
        {
            switch (records->kind)
            {
            case 0:
                memcpy_guess(cell, records, sizeof(FieldNodeRecord14));
                cell++;
                records++;
                break;
            case 1:
            {
                float step_x = (records[1].x - records[0].x) / records[2].x;
                unk110 = step_x;
                unk110 = ee_abs(step_x);
                float step_z = (records[1].z - records[0].z) / records[2].z;
                unk114 = step_z;
                unk114 = ee_abs(unk114);
                float base_z = records->z;
                float half_z = 0.5f * step_z;
                s32 columns = records[2].x;
                s32 rows = records[2].z;
                u8 start = records->flag0;
                float z = base_z + half_z;

                for (s32 row = 0; row < rows; row++)
                {
                    u8 flag = start;
                    float x = records->x + 0.5f * step_x;

                    for (s32 column = 0; column < columns; column++)
                    {
                        cell->x = x;
                        cell->y = records->y;
                        cell->z = z;
                        cell->heading = records->heading;
                        cell->kind = 0;
                        cell->flag0 = flag;
                        flag = !flag;
                        x += step_x;
                        cell++;
                    }

                    z += step_z;

                    if (!((s32)records[2].x & 1))
                    {
                        start = !start;
                    }
                }

                unk127 = columns;
                unk128 = rows;
                records += 3;
                break;
            }
            }
        }
    }
}

/**
 * @brief Create a copy of an actor, allocated from the field heap when the list asks for it, and add it to the
 *        update list.
 * @param source Actor to copy.
 * @param value Value stored in the copy's unk70.
 * @return The copy.
 */
FieldCharacterActor* FieldClass15AAF0::func_002C83A0(FieldAnimatedActor* source, s32 value)
{
    if (unk12c_3)
    {
        D_001B6698 = static_cast<ResidentHeap*>(g_field_context_ref->context->resident_heap);
    }

    FieldCharacterActor* actor = new FieldCharacterActor;

    if (unk12c_3)
    {
        D_001B6698 = static_cast<ResidentHeap*>(g_field_context_ref->context->field_heap);
    }

    actor->object_id = value;
    actor->motion_set = source->motion_set;
    actor->shared_motion_set = source->motion_set;
    actor->load_resource(source->resource_key);
    actor->actor_flags = source->actor_flags;
    actor->play_idle_motion();
    const FieldVec4A& position = source->scale;
    actor->set_scale(position);
    actor->set_models_visible(!source->models_hidden);
    ((LibUpdateList*)g_field_context_ref->context->object_manager)->append_node(actor, -1);
    return actor;
}

/** Node kinds the turn looks for. */
enum FieldNodeKind
{
    FIELD_NODE_RAISED = 0x10100
};

/**
 * @brief Test whether a node is a raised piece.
 * @param node Node to test.
 * @return True for kind FIELD_NODE_RAISED.
 */
static inline bool node_raised(FieldNode* node)
{
    // TODO: I keep the kind in an enum local; compared as a literal it takes the register the load needs.
    FieldNodeKind kind = FIELD_NODE_RAISED;
    return node->flags == kind;
}

/**
 * @brief Read the end of a controller's node list.
 * @param list Controller.
 * @return The list's sentinel.
 */
static inline FieldNode* list_end(FieldClass15AAF0* list)
{
    // TODO: The local is needed; returned directly, the end copy is coloured after the kind.
    FieldNode* end = reinterpret_cast<FieldNode*>(&list->sentinel);
    return end;
}

/** Partial resident entry 4 with the flag the field turn sets once its pieces are placed. */
struct FieldTurnEntry4
{
    u8 unk00[0xAC];
    u8 unkac;
};

/** Slot table entry: the actor kind for the slot and the node flags. */
struct FieldSlotActorKind
{
    s32 kind;
    u32 flags;
};

extern FieldSlotActorKind D_30EA10[];

s32 func_32FAF0(FieldClass15AAF0* object);

s32 func_32FA90(FieldClass15AAF0* object);

s32 func_32FA00(FieldClass15AAF0* object);

s32 func_32DCA0(LibContainer* container, s32 side, s32 flag);

void func_32F700(LibContainer* container, s32 flag);

void func_32F8A0(LibContainer* container);

s32 func_32EC20(LibContainer* container, s32 side);

void func_32F550(LibContainer* container);

/** @brief Run the setup steps and the turn states, then update the listed nodes. */
void FieldClass15AAF0::update()
{
    float ticks = g_frame_ticks;

    if (0.0f == ticks)
    {
        return;
    }

    ResidentContext* context = g_field_context_ref->context;

    if (!context->loader || !context->loader->map_ready)
    {
        return;
    }

    ResidentContextScript* script = context->script;

    if (!(unk118 <= 0.0f))
    {
        unk118 -= ticks;

        if (unk13c_1 && !unk12c_0)
        {
            update_nodes();
        }

        return;
    }

    FieldTurnEntry4* entry =
        reinterpret_cast<FieldTurnEntry4*>(resident_find_entry(resident_get_entry_table(resident_get_system()), 4));

    if (!unk13c_1)
    {
        switch (unk129)
        {
        case 0:
        {
            if (!func_00217600(script, 0x546))
            {
                return;
            }

            for (s32 i = 0; i < 8; i++)
            {
                unk98[i] = 0;
            }

            FieldAnimatedActor* head = static_cast<FieldAnimatedActor*>(g_field_context_ref->context->object_manager);
            FieldAnimatedActor* node = head;

            for (;;)
            {
                node = static_cast<FieldAnimatedActor*>(node->next);

                if (head == node)
                {
                    break;
                }

                if (!(node->type_flags & 8))
                {
                    continue;
                }

                for (s32 k = 0; D_30EA10[k].kind != -1; k++)
                {
                    FieldSlotActorKind* kind = &D_30EA10[k];

                    if (kind->kind == node->resource_key)
                    {
                        unk98[k] = node;
                        break;
                    }
                }
            }

            for (s32 i = 0; i < 8; i++)
            {
                if (!unk98[i])
                {
                    return;
                }
            }

            unk129 = 1;
            unk11C = 5.0f;
            break;
        }
        case 1:
        {
            if (!(unk11C <= 0.0f))
            {
                unk11C -= g_frame_ticks;
                return;
            }

            FieldNodeRecord14* record = unk100;

            if (!record)
            {
                return;
            }

            s32 value = 1000;
            s8* enabled = 0;

            if (unk130)
            {
                enabled = *unk130;
            }

            for (s32 i = 0; i < unk139; i++, record++)
            {
                if (enabled && !enabled[i])
                {
                    continue;
                }

                FieldAnimatedActor* source = record->flag0 ? unk98[7] : unk98[6];
                FieldCharacterActor* actor;

                if (!i)
                {
                    actor = reinterpret_cast<FieldCharacterActor*>(source);
                }
                else
                {
                    actor = func_002C83A0(source, value);
                    value++;
                }

                actor->actor_flags = 0x880000E;
                FieldVec4B position(FieldVec4A(record->x, record->y - 30.0f, record->z, 1.0f));
                position.w = 1.0f;
                actor->set_position(reinterpret_cast<FieldVec4A*>(&position));
                update_heading(actor, 3.1415927f * (2.0f * record->heading) / 360.0f, 0.0f);

                if (unk12c_3)
                {
                    D_001B6698 = static_cast<ResidentHeap*>(g_field_context_ref->context->resident_heap);
                }

                FieldClass15AAD0* added = new FieldClass15AAD0;

                if (unk12c_3)
                {
                    D_001B6698 = static_cast<ResidentHeap*>(g_field_context_ref->context->field_heap);
                }

                if (!added)
                {
                    return;
                }

                added->unk30 = reinterpret_cast<FieldVec4A&>(position);
                u32 kind = (record->flag0 ? 0x100 : 0) | 0x10000;
                added->unk18 = actor;
                added->unk1c = kind;
                added->unk20 = i;
                FieldScriptRecord* posted = reinterpret_cast<FieldScriptCommandState*>(script)->find_resource_record(0x403 + (record->flag0 != 0));

                if (posted)
                {
                    reinterpret_cast<FieldScript*>(script)->select_packet(
                        posted->offset, ((posted->packet & 0xFF0000FF) << 8 | actor->object_id << 16) | 2);
                }

                append_node(added, -1);
            }

            unk129 = 2;
            unk11C = 5.0f;
            break;
        }
        case 2:
        {
            if (!(unk11C <= 0.0f))
            {
                unk11C -= g_frame_ticks;
                return;
            }

            FieldNode* node = reinterpret_cast<FieldNode*>(&sentinel);

            for (;;)
            {
                node = node->get_next();

                if (list_end(this) == node)
                {
                    break;
                }

                if (!node_raised(node))
                {
                    continue;
                }

                FieldCharacterActor* actor = static_cast<FieldCharacterActor*>(node->unk18);

                if (!actor->motion_list)
                {
                    return;
                }

                if (!actor->motion_list->unk7c)
                {
                    return;
                }

                actor->motion_list->unk7c->unk2c = 30.0f;
            }

            unk129 = 3;
            // TODO: Written as a bitfield store this builds 0x80 with daddiu instead of ori.
            entry->unkac = (entry->unkac & ~0x80) | 0x80;
            unk13c_1 = 1;
            break;
        }
        }

        return;
    }

    if (unk12c_0)
    {
        ResidentContextScript* poster = g_field_context_ref->context->script;
        s32 key_index = 0;
        s32 value = 1000;

        for (s32 g = 0; g < 6; g++)
        {
            FieldAnimatedActor* base = unk98[g];
            u32 flags = D_30EA10[g].flags;

            for (s32 j = 0; j < counts[g]; j++, key_index++)
            {
                FieldCharacterActor* actor;

                if (!j)
                {
                    actor = reinterpret_cast<FieldCharacterActor*>(base);
                }
                else
                {
                    actor = func_002C83A0(base, value);
                    value++;
                    actor->actor_flags = 0x880000E;
                }

                FieldNodeRecord14* record = &unk100[unk10C[key_index]];
                FieldVec4B position(FieldVec4A(record->x, record->y - 52.0f, record->z, 1.0f));
                position.w = 1.0f;
                actor->set_position(reinterpret_cast<FieldVec4A*>(&position));
                s16 tilt = unk12c_1 ? 180 : 0;
                update_heading(actor, 3.1415927f * (2.0f * (record->heading + tilt)) / 360.0f, 0.0f);

                if (unk12c_3)
                {
                    D_001B6698 = static_cast<ResidentHeap*>(g_field_context_ref->context->resident_heap);
                }

                FieldClass15AAB0* added = new FieldClass15AAB0;

                if (unk12c_3)
                {
                    D_001B6698 = static_cast<ResidentHeap*>(g_field_context_ref->context->field_heap);
                }

                if (!added)
                {
                    return;
                }

                s8 key = unk10C[key_index];
                FieldNode* found = find_node_key(this, key);

                added->unk18 = actor;
                added->unk1c = flags;
                added->unk20 = key;
                added->unk3c = tilt;

                switch (added->unk1c)
                {
                case 0x20001:
                    added->unk45 = 0;
                    break;
                case 0x20002:
                    added->unk45 = 1;
                    break;
                case 0x20004:
                    added->unk45 = 2;
                    break;
                case 0x20101:
                    added->unk45 = 3;
                    break;
                case 0x20102:
                    added->unk45 = 4;
                    break;
                case 0x20104:
                    added->unk45 = 5;
                    break;
                }

                added->unk24 = reinterpret_cast<FieldClass15AAD0*>(found);
                reinterpret_cast<FieldNodeTarget*>(found)->func_002C7460(0, 1);
                append_node(added, -1);

                if (j)
                {
                    FieldScriptRecord* posted =
                        reinterpret_cast<FieldScriptCommandState*>(poster)->find_resource_record(g + 0x3FD);

                    if (!posted)
                    {
                        break;
                    }

                    reinterpret_cast<FieldScript*>(poster)->select_packet(
                        posted->offset, ((posted->packet & 0xFF0000FF) << 8 | actor->object_id << 16) | 2);
                }
            }
        }

        delete[] unk10C;
        unk10C = 0;
        unk12c_0 = 0;
    }

    if (unk13c_0)
    {
        switch (unk12A)
        {
        case 0:
            unk13B++;

            if (func_32FAF0(this))
            {
                break;
            }

            unk12A = 2;

            switch (func_32DCA0(unk104, 0, 0))
            {
            case 0:
                unk118 = 180.0f;
                break;
            case 1:
                unk118 = 90.0f;
                break;
            case 2:
                unk12A = 1;
                unk13B--;
                break;
            }

            func_32F700(unk104, 0);
            break;
        case 1:
            unk13B++;

            if (func_32FAF0(this))
            {
                break;
            }

            unk12A = 3;

            switch (func_32DCA0(unk104, 1, 0))
            {
            case 0:
                unk118 = 180.0f;
                break;
            case 1:
                unk118 = 90.0f;
                break;
            case 2:
                unk12A = 0;
                func_32F8A0(unk104);
                unk13B--;
                break;
            }

            func_32F700(unk104, 0);
            break;
        case 2:
            if (func_32FA90(this))
            {
                break;
            }

            if (func_32EC20(unk104, 0))
            {
                func_32F700(unk104, 1);
                unk12A = 4;
            }
            else
            {
                unk12A = 0;
            }

            break;
        case 3:
            if (func_32FA90(this))
            {
                break;
            }

            if (func_32EC20(unk104, 1))
            {
                func_32F700(unk104, 1);
                unk12A = 5;
            }
            else
            {
                unk12A = 1;
            }

            break;
        case 4:
        {
            if (func_32FA00(this))
            {
                break;
            }

            func_32F550(unk104);
            FieldScriptRecord* posted =
                reinterpret_cast<FieldScriptCommandState*>(script)->find_resource_record(unk12B + (unk13A * 5 + 0x42E));

            if (posted)
            {
                reinterpret_cast<FieldScript*>(script)->select_packet(posted->offset, posted->packet);
            }

            if (!func_32FAF0(this))
            {
                unk12A = 0;
                unk118 = 30.0f;
            }

            break;
        }
        case 5:
        {
            if (func_32FA00(this))
            {
                break;
            }

            func_32F550(unk104);
            FieldScriptRecord* posted =
                reinterpret_cast<FieldScriptCommandState*>(script)->find_resource_record(unk12B + (unk13A * 5 + 0x42E));

            if (posted)
            {
                reinterpret_cast<FieldScript*>(script)->select_packet(posted->offset, posted->packet);
            }

            if (!func_32FAF0(this))
            {
                unk12A = 1;
                unk118 = 30.0f;
            }

            break;
        }
        }
    }

    update_nodes();
}

/** @brief Destroy the object. */
FieldClass15A780::~FieldClass15A780()
{
}

/** @brief Destroy the object. */
FieldClass15A7A0::~FieldClass15A7A0()
{
}

/** @brief Destroy the object. */
FieldClass15A7C0::~FieldClass15A7C0()
{
}

void decrease_by_time_step(FieldFloat48* object)
{
    if (object->value > 0.0f)
    {
        object->value -= g_frame_ticks;
    }
}

/** @brief Destroy the object. */
FieldClass15A800::~FieldClass15A800()
{
}

int func_002C9660(void* object)
{
    return 3;
}

void func_002C9670(FieldState28* object)
{
    object->unk28 = 0;
}

void func_002C9680(void* object)
{
}

float func_002C9690(void* object)
{
    return 2500.0f;
}

int func_002C96B0(void* object)
{
    return 1;
}

/** @brief Destroy the object. */
FieldClass15AA70::~FieldClass15AA70()
{
}

/** @brief Create the grid for this object. */
void FieldClass15AA70::func_slot30()
{
    FieldClass15A800* grid = new (0) FieldClass15A800;

    if (grid)
    {
        grid->resize(100, 1);
        unk1c = grid;
    }
}

/** @brief Destroy the object. */
FieldClass15AAB0::~FieldClass15AAB0()
{
}

/** @brief Destroy the object. */
FieldClass15AAD0::~FieldClass15AAD0()
{
}

/**
 * @brief Report this controller's default list kind.
 * @return Always 4.
 */
s32 FieldClass15AAF0::get_default_list_kind()
{
    return 4;
}

/** @brief Free the two arrays and the owned container, then release the listed objects. */
FieldClass15AAF0::~FieldClass15AAF0()
{
    delete[] unk100;
    unk100 = 0;
    delete[] unk10C;
    unk10C = 0;
    delete unk104;
    unk104 = 0;
    release_nodes();
}

/**
 * The motion state FieldClass15A9A0's frame pass reads from each 0x40-byte cell.
 *
 * TODO: The game reads the motion state at the start of each FieldClass15AB58 cell, over its vtable pointer; I don't
 * know what the cells really hold here.
 */
struct FieldGridCell15AB58
{
    FieldGridFrameMotion motion;
    u8 unk30[0x10];
};

/**
 * @brief Advance the active cells' frame vectors and playback state into an output batch.
 * @param capacity Output budget, counted in steps of the column count.
 * @param output FieldGridOutputRecord records, each cell written at the start of its row.
 * @param preserve_row_vector Nonzero to keep the first secondary element's vector.
 */
void FieldClass15A9A0::advance_into_batch(s32 capacity, void* output, s32 preserve_row_vector)
{
    if (frame_header == 0)
    {
        return;
    }

    FieldGridOutputRecord* record = static_cast<FieldGridOutputRecord*>(output);
    s32 columns = unk10;
    s32 index = unk28;
    s32 cells = unk0C;
    u64* words = unk1C->unk08;
    u64 mask = (u64)1 << (index & 63);
    s32 word_index = index / 64;
    u64 active_word = words[word_index++];

    if (skip_frame_playback != 0)
    {
        s32 consumed = 0;
        vu0_set_grid_frame_delta(g_frame_seconds);

        if (columns == 1)
        {
            while (consumed < capacity && index < cells)
            {
                u64 active = active_word & mask;
                mask <<= 1;

                if (mask == 0)
                {
                    mask = 1;
                    active_word = words[word_index++];
                }

                if (active == 0)
                {
                    index++;
                    continue;
                }

                FieldGridFrameMotion* state = &reinterpret_cast<FieldGridCell15AB58*>(unk14)[index].motion;
                vu0_load_grid_frame_vectors(&state->value, &state->rate);
                index++;
                ee_prefetch(&reinterpret_cast<FieldGridCell15AB58*>(unk14)[index]);
                vu0_advance_grid_frame_vector();
                consumed += columns;
                vu0_store_grid_frame_vector(&record->frame_vector);
                vu0_store_grid_frame_vector(&state->value);
                record += columns;
            }
        }
        else
        {
            while (consumed < capacity && index < cells)
            {
                u64 active = active_word & mask;
                mask <<= 1;

                if (mask == 0)
                {
                    mask = 1;
                    active_word = words[word_index++];
                }

                if (active == 0)
                {
                    index++;
                    continue;
                }

                FieldGridFrameMotion* state = &reinterpret_cast<FieldGridCell15AB58*>(unk14)[index].motion;

                if (unk20 != 0)
                {
                    FieldGridFrameVector* previous = &reinterpret_cast<FieldObject154E60*>(unk20)[index * (columns - 1)].unk30;

                    if (preserve_row_vector == 0)
                    {
                        previous->packed = state->value.packed;
                    }

                    previous->components.frame_index = 0;
                }

                vu0_load_grid_frame_vectors(&state->value, &state->rate);
                index++;
                ee_prefetch(&reinterpret_cast<FieldGridCell15AB58*>(unk14)[index]);
                vu0_advance_grid_frame_vector();
                consumed += columns;
                vu0_store_grid_frame_vector(&record->frame_vector);
                vu0_store_grid_frame_vector(&state->value);
                record += columns;
            }
        }
    }
    else
    {
        s32 consumed = 0;
        s32 frame_count = frame_header->frame_count;
        s32 loop_mode = frame_header->loop_mode;
        float frame_seconds = 1.0f / 60.0f;
        vu0_set_grid_frame_delta(g_frame_seconds);

        if (columns == 1)
        {
            while (consumed < capacity && index < cells)
            {
                u64 active = active_word & mask;
                mask <<= 1;

                if (mask == 0)
                {
                    mask = 1;
                    active_word = words[word_index++];
                }

                if (active == 0)
                {
                    index++;
                    continue;
                }

                FieldGridFrameMotion* state = &reinterpret_cast<FieldGridCell15AB58*>(unk14)[index].motion;
                FieldGridFrameState* frame = &state->frame;
                frame->remaining_time -= g_frame_seconds;
                s32 frame_index = frame->frame_index;
                vu0_load_grid_frame_vectors(&state->value, &state->rate);

                while (frame->remaining_time <= 0.0f)
                {
                    frame_index += frame->reverse != 0 ? -1 : 1;

                    if (frame_index >= frame_count)
                    {
                        switch (loop_mode)
                        {
                        case FIELD_GRID_FRAME_WRAP:
                            frame_index = 0;
                            break;

                        case FIELD_GRID_FRAME_PING_PONG:
                            frame->reverse = 1;
                            frame_index--;
                            break;

                        case FIELD_GRID_FRAME_HOLD_LAST:
                            frame_index--;
                            break;
                        }

                        frame->boundary_count++;
                    }
                    else if (frame_index < 0)
                    {
                        frame->reverse = 0;
                        frame_index = 0;
                        frame->boundary_count++;
                    }

                    frame->frame_index = frame_index;
                    frame->remaining_time += frame_seconds * frame_records[frame_index].duration_frames;
                }

                index++;
                ee_prefetch(&reinterpret_cast<FieldGridCell15AB58*>(unk14)[index]);
                vu0_advance_grid_frame_vector();
                consumed += columns;
                vu0_store_grid_frame_vector(&record->frame_vector);
                record->frame_vector.components.frame_index = frame_index;
                vu0_store_grid_frame_vector(&state->value);
                record += columns;
            }
        }
        else
        {
            while (consumed < capacity && index < cells)
            {
                u64 active = active_word & mask;
                mask <<= 1;

                if (mask == 0)
                {
                    mask = 1;
                    active_word = words[word_index++];
                }

                if (active == 0)
                {
                    index++;
                    continue;
                }

                FieldGridFrameMotion* state = &reinterpret_cast<FieldGridCell15AB58*>(unk14)[index].motion;
                FieldGridFrameState* frame = &state->frame;
                frame->remaining_time -= g_frame_seconds;
                s32 frame_index = frame->frame_index;

                if (unk20 != 0)
                {
                    FieldGridFrameVector* previous = &reinterpret_cast<FieldObject154E60*>(unk20)[index * (columns - 1)].unk30;

                    if (preserve_row_vector == 0)
                    {
                        previous->packed = state->value.packed;
                    }

                    previous->components.frame_index = frame_index;
                }

                vu0_load_grid_frame_vectors(&state->value, &state->rate);

                while (frame->remaining_time <= 0.0f)
                {
                    frame_index += frame->reverse != 0 ? -1 : 1;

                    if (frame_index >= frame_count)
                    {
                        switch (loop_mode)
                        {
                        case FIELD_GRID_FRAME_WRAP:
                            frame_index = 0;
                            break;

                        case FIELD_GRID_FRAME_PING_PONG:
                            frame->reverse = 1;
                            frame_index--;
                            break;

                        case FIELD_GRID_FRAME_HOLD_LAST:
                            frame_index--;
                            break;
                        }

                        frame->boundary_count++;
                    }
                    else if (frame_index < 0)
                    {
                        frame->reverse = 0;
                        frame_index = 0;
                        frame->boundary_count++;
                    }

                    frame->frame_index = frame_index;
                    frame->remaining_time += frame_seconds * frame_records[frame_index].duration_frames;
                }

                index++;
                ee_prefetch(&reinterpret_cast<FieldGridCell15AB58*>(unk14)[index]);
                vu0_advance_grid_frame_vector();
                consumed += columns;
                vu0_store_grid_frame_vector(&record->frame_vector);
                record->frame_vector.components.frame_index = frame_index;
                vu0_store_grid_frame_vector(&state->value);
                record += columns;
            }
        }
    }
}

void func_002CA150(FieldSelector* object, const u8* value, void* context)
{
    object->unk2C = value;
    object->unk30 = context;

    if (*object->unk2C == 1)
    {
        object->unk34 = 1;
    }
    else
    {
        object->unk34 = 0;
    }
}

void* func_002CA190(void* object)
{
    return 0;
}

void func_002CA1A0(void* object)
{
}

float func_002CA1B0(void* object)
{
    return 100.0f;
}

void func_002CA1C0(void* object)
{
}

void func_002CA1D0(void* object)
{
}

void func_002CA1E0(void* object)
{
}

void func_002CA1F0(void* object)
{
}

void func_002CA200(void* object)
{
}

void func_002CA210(void* object)
{
}

int func_002CA220(void* object)
{
    return 0;
}

void func_002CA230(void* object)
{
}

void func_002CA240(void* object)
{
}

void func_002CA250(void* object)
{
}

int func_002CA260(void* object)
{
    return 0;
}

void func_002CA270(void* object)
{
}

void func_002CA280(void* object)
{
}

void func_002CA290(void* object)
{
}

void func_002CA2A0(void* object)
{
}

void func_002CA2B0(void* object)
{
}

int func_002CA2C0(void* object)
{
    return 0;
}

void func_002CA2D0(void* object)
{
}

int func_002CA2E0(void* object)
{
    return 0;
}

void func_002CA2F0(void* object)
{
}

float func_002CA300(void* object)
{
    return 0.0f;
}

void func_002CA310(void* object)
{
}

void func_002CA320(void* object)
{
}

int func_002CA330(void* object)
{
    return 0;
}

void func_002CA340(void* object)
{
}

int func_002CA350(void* object)
{
    return 0;
}

void func_002CA360(void* object)
{
}

float func_002CA370(void* object)
{
    return 0.0f;
}

void func_002CA380(void* object)
{
}

/** @brief Clear the links, owner and buffers. */
FieldClass15AB70::FieldClass15AB70()
{
    unk04 = 0;
    unk14 = 0;
    unk18 = 0;
    unk1C = 0;
    unk20 = 0;
    unk24 = 0;
}

void* func_002CA3F0(FieldTable14* object, u32 index) { return object->entries + index * 0x40; }

void* func_002CA400(FieldGrid20* object, u32 column, u32 row) { return object->entries + (column * (object->rows - 1) + row) * 0x40; }

u32 FieldWord1C::func_002CA420() const
{ return value; }

u32 FieldWord0C::func_002CA430() const
{ return value; }

u32 FieldWord10::func_002CA440() const
{ return value; }

int func_002CA450(void* object) { return 1; }

bool FieldWord14::func_002CA460() const
{ return value != 0; }

/**
 * @brief Copy another grid's size and reallocate this grid to match.
 * @param other Grid whose size is copied.
 */
void FieldClass15AB70::copy_settings(const FieldClass15AB70* other)
{
    unk0C = other->unk0C;
    unk10 = other->unk10;
    resize(unk0C, unk10);
}

/**
 * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
 * @param rows Cell count.
 * @param columns Secondary elements per cell plus one.
 */
void FieldClass15AB70::resize(s32 rows, s32 columns)
{
    unk14 = 0;
    unk20 = 0;
    delete[] unk18;
    unk18 = new (0) FieldClass15AB58[rows + 2];

    if (unk18 == 0)
    {
        return;
    }

    delete unk1C;

    if (g_field_allocation_heap != 0)
    {
        void* heap = resident_exchange_allocation_heap(g_field_allocation_heap);
        unk1C = new (0) FieldGridBitset(rows);

        if (unk1C == 0)
        {
            delete[] unk18;
            unk18 = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        if (unk1C->unk08 == 0)
        {
            delete[] unk18;
            unk18 = 0;
            delete unk1C;
            unk1C = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        resident_exchange_allocation_heap(heap);
    }
    else
    {
        unk1C = new (0) FieldGridBitset(rows);

        if (unk1C == 0)
        {
            delete[] unk18;
            unk18 = 0;
            return;
        }

        if (unk1C->unk08 == 0)
        {
            delete[] unk18;
            unk18 = 0;
            delete unk1C;
            unk1C = 0;
            return;
        }
    }

    if (columns > 1)
    {
        delete[] unk24;
        unk24 = new (0) FieldGridSubElement[rows * (columns - 1) + 2];

        if (unk24 == 0)
        {
            delete[] unk18;
            unk18 = 0;
            delete unk1C;
            unk1C = 0;
            return;
        }
    }
    else
    {
        delete[] unk24;
        unk24 = 0;
    }

    if (unk18 != 0)
    {
        unk14 = (u8*)(unk18 + 1);
    }

    if (unk24 != 0)
    {
        unk20 = (u8*)(unk24 + 1);
    }

    unk0C = rows;
    unk10 = columns;
    unk1C->clear();
}

/** @brief Start with a 60-frame delay. */
FieldClass15AB58::FieldClass15AB58()
{
    unk30 = 60.0f;
}

/** @brief Destroy the object. */
FieldClass15AB58::~FieldClass15AB58()
{
}

/** @brief Free the buffers, then destroy the object. */
FieldClass15AB70::~FieldClass15AB70()
{
    delete[] unk18;
    delete unk1C;
    delete[] unk24;
}

float func_002CABA0(void* object) { return 1.0f; }
