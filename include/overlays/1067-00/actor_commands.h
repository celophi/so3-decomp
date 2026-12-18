#ifndef SO3_OVERLAYS_1067_00_ACTOR_COMMANDS_H
#define SO3_OVERLAYS_1067_00_ACTOR_COMMANDS_H

#include "types.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/1067-00/field_object.h"
#include "overlays/1067-00/field_sounds.h"
#include "overlays/1067-00/script_windows.h"
#include "overlays/1067-00/timed_command_list.h"

struct FieldCallback22B8F0;
struct FieldCallback22BC30;
struct FieldCallback22BC90;
struct FieldCallback22BCE0;
struct FieldCallback22BDD0;
struct FieldCallback22BDF0;
struct FieldCallback22BEC0;
struct FieldCallback22C7D0;
struct FieldCallback22C860;
struct FieldCallback22C9E0;
struct FieldCallback22CA10;
struct FieldCallback22D150;
struct FieldCallback22D180;
struct FieldCallback22D680;
class FieldIdleCommandList;
class FieldAnimatedActor;
class FieldActor;
class FieldCharacterActor;
class FieldEnemyActor;
class FieldRigidBody;
class FieldProxyActor;
class FieldAttachedActor;
struct FieldFlagCallback22D110;
struct FieldFloatState28F00;
struct FieldObject22DD50;
struct FieldObject2320D0;
struct FieldObject232640;
struct FieldObject233470;
struct FieldObject31E30;
struct FieldSource2A550;
struct FieldFaceBlendState;
struct FieldState2A550;
struct FieldVec4A;
struct FieldVec4B;
struct LibBlendSubTarget;
class LibModel;
struct LibMorphTarget;

/** Partial receiver with a bit flag at byte offset 0x4B5. */
typedef struct FieldFlags4B5
{
    /**
     * @brief Set bit zero of the receiver byte at offset 0x4B5.
     * @param value Value to assign to the bit.
     */
    void func_0023D3C0(u8 value);

    u8 unk00[0x4B5];
    u8 bit0 : 1;
    u8 rest : 7;
} FieldFlags4B5;

/** Partial object that shows one cell of a sheet: the cell index at 0x48 and a pointer to the cell count at 0x54. */
typedef struct FieldCellTarget
{
    u8 unk00[0x48];
    u32 cell;
    u8 unk4c[8];
    const u16* limit;
} FieldCellTarget;

/** Partial target whose vector at offset 0x40 func_0028F710 sets. */
typedef struct FieldBlendTarget28F710
{
    u8 unk00[0x10];
    FieldObject* unk10;
    u8 unk14[4];
    u8 unk18;
    u8 unk19[0x27];
    FieldVec4B unk40;
    s32 unk50;
} FieldBlendTarget28F710;

/**
 * 0x80-byte blend state an actor keeps at offset 0x584, whose mode and rates func_0028F8F0 sets. unk40[i] holds the
 * current coordinates (x, y) and the frames left (w); unk60[i] holds the per-frame rates (x, y) and the goals (z, w).
 */
typedef struct FieldFaceBlendState
{
    /**
     * @brief Move both coordinate pairs toward new goals over a number of frames, or apply them at once.
     * @param second_x Second pair's x goal.
     * @param second_y Second pair's y goal.
     * @param first_x First pair's x goal.
     * @param first_y First pair's y goal.
     * @param frames Frames to take, or zero to apply the goals at once.
     */
    void move_coordinates(float second_x, float second_y, float first_x, float first_y, float frames);

    /**
     * @brief Set the state's mode and rates.
     * @param rate Rate, or zero for one.
     * @param target Target value.
     * @param mode New mode byte.
     */
    void set_mode_and_rates(float rate, float target, s32 mode);

    /**
     * @brief Advance the blend state by a frame: move both coordinate pairs and apply them, pass the stored value to the
     * child, run the blink weight and pick the eye cell.
     */
    void advance_frame();

    /**
     * @brief Construct the blend state for an actor.
     * @param actor Owning actor.
     * @return The constructed state.
     */
    FieldFaceBlendState* init_for_actor(FieldAnimatedActor* actor);

    FieldAnimatedActor* actor;
    struct LibMorphTarget* morph;
    FieldCellTarget* cells;
    LibModel* model;
    FieldBlendTarget28F710* unk10;
    struct LibBlendSubTarget* unk14;
    struct LibBlendSubTarget* unk18;
    FieldCellTarget* child;
    u32 value;
    float unk24;
    float unk28;
    float unk2c;
    float unk30;
    u8 mode;
    u8 unk35[2];
    u8 unk37;
    u8 unk38[8];
    FieldVec4A unk40[2];
    FieldVec4A unk60[2];
} FieldFaceBlendState;

/**
 * @brief Refresh the command list's state from its actor.
 * @param list Command list to refresh.
 */
void refresh_command_list_state(FieldIdleCommandList* list);

/**
 * @brief Start running the queued commands with the given options.
 * @param list Command list to start.
 * @param flags Options: bit 0 keeps the actor's animation, bit 1 sets animation flag 0x100, bit 2 hands the
 *        animation to the list, bits 3 and 4 select pending state.
 */
void start_queued_commands(FieldIdleCommandList* list, u32 flags);

/**
 * @brief Start the actor's selected reaction when it has one.
 * @param actor Actor to update.
 * @return One when the reaction started, otherwise zero.
 */
s32 start_selected_reaction(FieldAnimatedActor* actor);

/**
 * @brief Store three supplied floats and replace the actor's point list.
 * @param actor Actor receiving the points.
 * @param first Value for the float at 0x680.
 * @param second Value for the float at 0x688.
 * @param third Value for the float at 0x68C.
 * @param count Number of three-word integer points.
 * @param points Integer points converted to vectors.
 */
void set_point_list(FieldEnemyActor* actor, float first, float second, float third, s32 count,
                              const u32* points);

/**
 * @brief Copy the actor's position and store three supplied floats.
 * @param actor Actor containing the vector and float fields.
 * @param first Value for the float at 0x680.
 * @param second Value for the float at 0x688.
 * @param third Value for the float at 0x68C.
 */
void func_00239B60(FieldEnemyActor* actor, float first, float second, float third);

/**
 * @brief Set or clear bit 0 of the actor byte at 0x69F.
 * @param actor Actor containing the flag byte.
 * @param enabled Nonzero to set the bit; zero to clear it.
 */
void func_00239A10(FieldEnemyActor* actor, u32 enabled);

/**
 * @brief Make one of the actor's model nodes current: the one with the key, or with key -1 the last flagged one.
 * @param actor Actor to update.
 * @param key Node key, or -1.
 */
void select_model_node(struct FieldCharacterActor* actor, u32 key);

/**
 * @brief Queue the actor's 0x2E animation on its command list, then switch the list to mode 2, pick the actor's idle
 * table and mark its player.
 * @param actor Actor to update.
 */
void queue_idle_animation(FieldAnimatedActor* actor);

/**
 * @brief Store a float on the receiver and its attached object when present.
 * @param object Receiver containing the float and optional attachment.
 * @param value Float to store.
 */
void func_00231E30(FieldObject31E30* object, float value);

void func_002320D0(FieldObject2320D0* object, bool value);

/**
 * @brief Store three floats when state bit 8 is clear, then set that bit.
 * @param object Receiver holding the state bit and float fields.
 * @param first Value for the float at 0x214.
 * @param second Value for the float at 0x20C.
 * @param third Value for the float at 0x210.
 */
void func_00233470(FieldObject233470* object, float first, float second, float third);

/**
 * @brief Select the field table from the receiver's mode and clear its state when bit 2 is absent.
 * @param object Receiver holding the table and mode bit.
 * @param flags Bits controlling whether to update it.
 */
void select_field_table(FieldObject232640* object, u8 flags);

/**
 * @brief Select the target word, retaining it for sentinel -2.
 * @param object Target receiver.
 * @param value Word to select.
 */
void func_00249AB0(void* object, s32 value);

/**
 * @brief Reset the actor's motion state.
 * @param actor Actor to reset.
 * @param flags Bit 0 selects the full reset.
 */
void reset_motion_state(FieldRigidBody* actor, u32 flags);

/**
 * @brief Add a scaled direction to the vector at offset 0x2F0.
 * @param actor Actor to move.
 * @param direction Direction to add.
 * @param amount Scale, multiplied by the actor's rate at offset 0x4AC over 60.
 */
void add_scaled_direction(FieldRigidBody* actor, const FieldVec4A* direction, float amount);

/**
 * @brief Start or stop the actor's animation over a duration, then refresh its nodes unless it was started.
 * @param actor Actor to update.
 * @param enabled Nonzero to start the animation.
 * @param duration Animation duration; a negative one also sets state bit 3.
 */
void set_animation_running(FieldProxyActor* actor, u8 enabled, float duration);

/**
 * @brief Test a field-context entry by selector.
 * @param context Field-context object.
 * @param selector Entry selector.
 * @return Nonzero when a matching entry is active.
 */
s32 test_context_entry(void* context, s32 selector);

/**
 * @brief Apply a selected field-context entry and callback word.
 * @param context Field-context object.
 * @param selector Entry selector.
 * @param value Callback word.
 * @return Zero.
 */
s32 apply_context_entry(void* context, s32 selector, u32 value);

/**
 * @brief Start the nearest unkeyed element within 300 units of the object with a key.
 * @param context Field-context object.
 * @param selector Entry selector.
 * @param value Callback word.
 * @return 1 when an entry is applied; otherwise 0.
 */
s32 start_nearest_unkeyed_element(void* context, s32 selector, u32 value);

/**
 * @brief Set a float immediately or start a timed change toward it.
 * @param object Receiver with current and target float values.
 * @param target Value to store or move toward.
 * @param duration Time divisor; zero stores the value immediately.
 */
void set_float_timed(FieldFloatState28F00* object, float target, float duration);

/**
 * @brief Follow a list node with an attached transform offset by the data, or release the transform.
 * @param actor Actor to update.
 * @param node List node to follow, or null to release the attached transform.
 * @param data Sixteen-byte offset, also kept in the actor.
 * @return Zero when the actor has no target for a new transform, otherwise 1.
 */
s32 follow_list_node_transform(FieldAttachedActor* actor, FieldObject* node, const void* data);

/**
 * @brief Store caller values, copy or clear 16 bytes, and reset two flags.
 * @param object Receiver to initialize.
 * @param value14 Word stored at offset 0x14.
 * @param source Source for the word stored at offset 0x54.
 * @param data Optional 16-byte source; null clears the destination.
 * @param value18 Word stored at offset 0x18.
 * @param value28 Word stored at offset 0x28.
 * @param value2c Word stored at offset 0x2C.
 * @param value30 Word stored at offset 0x30.
 */
void func_0027A550(FieldState2A550* object, u32 value14, const FieldSource2A550* source,
                   const void* data, u32 value18, u32 value28, u32 value2c, u32 value30);

/**
 * @brief Update the selected entry with four caller values.
 * @param context Resident entry collection.
 * @param id Selected entry identifier.
 * @param first First value to store.
 * @param mode Mode value to store.
 * @param second Second value to store.
 * @param third Third value to store.
 */
void set_selected_entry_values(void* context, s32 id, u32 first, u32 mode, u32 second, u32 third);

/**
 * @brief Update the selected entry with one caller value.
 * @param context Resident entry collection.
 * @param id Selected entry identifier.
 * @param extra Additional caller value.
 */
void set_selected_entry_value(void* context, s32 id, u32 extra);

/** Command node retaining a copied record buffer. */
class FieldRecordBufferCommand : public FieldCommandNode
{
public:
    /** @brief Clear the record buffer and count. */
    FieldRecordBufferCommand()
    {
        unk18 = 0x1001A;
        unk1c = 0;
        unk20 = 0;
    }

    /** @brief Release the retained record buffer and destroy the node. */
    virtual ~FieldRecordBufferCommand();

    /**
     * @brief Apply the retained records.
     * @return One when complete.
     */
    virtual s32 execute();

    void* unk1c;
    s32 unk20;
};

/** @brief Release the retained record buffer and destroy the command node. */
inline FieldRecordBufferCommand::~FieldRecordBufferCommand()
{
    if (unk1c)
    {
        resident_heap_release(unk1c);
    }
}

/** Command node waiting for the owning actor's state bit. */
class FieldWaitStateBitCommand : public FieldCommandNode
{
public:
    /** @brief Set the command kind. */
    FieldWaitStateBitCommand()
    {
        unk18 = 0x10014;
    }

    virtual ~FieldWaitStateBitCommand();

    /**
     * @brief Wait for the owning actor's state.
     * @return Zero while waiting, otherwise one.
     */
    virtual s32 execute();
};

/** Command interpolating a scalar component of its owning actor. */
class FieldScalarInterpolateCommand : public FieldCommandNode
{
public:
    /**
     * @brief Initialize the scalar command.
     * @param value Target value.
     * @param word Word passed to the actor callback.
     * @param duration Duration.
     */
    FieldScalarInterpolateCommand(float value, u32 word, float duration);

    virtual ~FieldScalarInterpolateCommand();

    /**
     * @brief Update the owning actor.
     * @return One when complete, otherwise zero.
     */
    virtual s32 execute();

    float unk1c;
    float unk20;
    u32 unk24;
    float unk28;
    float unk2c;
};

/** Command node requesting removal of its owning actor. */
class FieldRemoveActorCommand : public FieldCommandNode
{
public:
    /** @brief Set the command kind. */
    FieldRemoveActorCommand()
    {
        unk18 = 0x10012;
    }

    virtual ~FieldRemoveActorCommand();

    /**
     * @brief Remove the owning actor.
     * @return Always one.
     */
    virtual s32 execute();
};

/** Command node that sets its owning command-list timer. */
class FieldSetTimerCommand : public FieldCommandNode
{
public:
    /**
     * @brief Set the command kind and timer.
     * @param timer Timer value.
     */
    FieldSetTimerCommand(float timer)
    {
        unk18 = 0x10011;
        unk1c = timer;
    }

    virtual ~FieldSetTimerCommand();

    /**
     * @brief Set the owning command-list timer.
     * @return Always one.
     */
    virtual s32 execute();

    float unk1c;
};

/** Actor command list retaining its owning receiver. */
class FieldActorCommandList : public FieldCommandList
{
public:
    virtual ~FieldActorCommandList();

    /**
     * @brief Test the timer and remaining nodes, ignoring a lone command 0x100AB.
     * @return One when the timer is active or a node other than a lone 0x100AB command remains.
     */
    virtual s32 is_finished();

    FieldActor* unk7c;
};

/** FieldSoundObject variant with vtable D_1526E0, allocated from the Lib heap. */
class FieldClass1526E0 : public FieldSoundObject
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

    /** @brief Set state bit 5. */
    FieldClass1526E0()
    {
        unk4c_5 = 1;
    }

    virtual ~FieldClass1526E0();

    u8 unk6c[4];
};

/** FieldClass152740 variant with vtable D_152710. */
class FieldClass152710 : public FieldClass152740
{
public:
    /** @brief Set flag bit 3. */
    FieldClass152710()
    {
        unk1c |= 8;
    }

    virtual ~FieldClass152710();

    u32 unk270;
    u8 unk274[0xC];
};

/** Command retaining a byte setting, a float and the current context mode. */
class FieldByteSettingCommand : public FieldCommandNode
{
public:
    /**
     * @brief Initialize the actor setting command.
     * @param setting Byte setting to apply.
     * @param value Scalar passed to the actor.
     */
    FieldByteSettingCommand(u8 setting, float value);

    virtual ~FieldByteSettingCommand();

    /**
     * @brief Apply the actor setting when ready.
     * @return One on completion, zero while waiting.
     */
    virtual s32 execute();

    u8 unk1c;
    u8 unk1d[3];
    float unk20;
    u8 unk24_0 : 1;
    u8 unk24_1_7 : 7;
};

/** Queued command copying a 16-byte resource key and one enable bit. */
class FieldResourceKeyCommand : public FieldCommandNode
{
public:
    /**
     * @brief Copy the resource key and initialize the setting.
     * @param enable Setting to apply.
     * @param words Resource key bytes.
     */
    FieldResourceKeyCommand(bool enable, const u32* words)
    {
        unk18 = 0x100EC;
        unk2d_0 = enable;
        memcpy_guess(unk1c, words, sizeof(unk1c));
        unk2c = 0;
    }

    virtual ~FieldResourceKeyCommand();

    /**
     * @brief Apply the resource setting.
     * @return Whether the command completed.
     */
    virtual s32 execute();

    u8 unk1c[16];
    u8 unk2c;
    u8 unk2d_0 : 1;
    u8 unk2d_1_7 : 7;
};

/** Queued command storing a word for the selected target. */
class FieldStoreWordCommand : public FieldCommandNode
{
public:
    /**
     * @brief Store the target word.
     * @param value Word to apply.
     */
    FieldStoreWordCommand(u32 value)
    {
        unk18 = 0x100E1;
        unk1c = value;
    }

    virtual ~FieldStoreWordCommand();

    /**
     * @brief Apply the stored word.
     * @return Always one.
     */
    virtual s32 execute();

    u32 unk1c;
};

/** Queued command storing a float for the selected target. */
class FieldStoreFloatCommand : public FieldCommandNode
{
public:
    /**
     * @brief Store the target float.
     * @param value Float to apply.
     */
    FieldStoreFloatCommand(float value)
    {
        unk18 = 0x100E0;
        unk1c = value;
    }

    virtual ~FieldStoreFloatCommand();

    /**
     * @brief Apply the stored float.
     * @return Always one.
     */
    virtual s32 execute();

    float unk1c;
};

/** Partial FieldCommandNode command with vtable D_1527B0 in main data. */
class FieldClass1527B0 : public FieldCommandNode
{
public:
    /**
     * @brief Store the operand word.
     * @param value Word to store.
     */
    FieldClass1527B0(u32 value)
    {
        unk18 = 0x100D5;
        unk1c = value;
    }

    virtual ~FieldClass1527B0();

    /**
     * @brief Run the command.
     * @return Nonzero once the command has finished.
     */
    virtual s32 execute();

    u32 unk1c;
};

/** Partial FieldCommandNode command with vtable D_1527D0 in main data. */
class FieldClass1527D0 : public FieldCommandNode
{
public:
    /**
     * @brief Store the operand word.
     * @param value Word to store.
     */
    FieldClass1527D0(u32 value)
    {
        unk18 = 0x100CE;
        unk1c = value;
    }

    virtual ~FieldClass1527D0();

    /**
     * @brief Run the command.
     * @return Nonzero once the command has finished.
     */
    virtual s32 execute();

    u32 unk1c;
};

/** Queued command handing an object to the actor's update list once the list exists. */
class FieldHandToUpdateListCommand : public FieldCommandNode
{
public:
    /**
     * @brief Hold an object to append to the actor's update list.
     * @param object Object the command appends.
     */
    FieldHandToUpdateListCommand(FieldListObject* object)
    {
        unk18 = 0x10024;
        this->object = object;
        appended = 0;
    }

    /** @brief Delete the object unless the list took it. */
    virtual ~FieldHandToUpdateListCommand();

    /**
     * @brief Append the object to the actor's update list.
     * @return One once appended, zero while the actor has no list.
     */
    virtual s32 execute();

    FieldListObject* object;
    u8 appended : 1;
    u8 unk20_1_7 : 7;
};

/** Queued command storing four packed bytes into the actor's sub-objects, selected by a mask. */
class FieldPackedBytesCommand : public FieldCommandNode
{
public:
    /**
     * @brief Store the packed bytes and the mask that selects them.
     * @param value Four packed bytes, lowest first.
     * @param mask Bits selecting which bytes to apply.
     */
    FieldPackedBytesCommand(u32 value, u32 mask)
    {
        unk18 = 0x1009F;
        unk1c = value;
        unk20 = mask;
    }

    virtual ~FieldPackedBytesCommand();

    /**
     * @brief Apply each byte whose mask bit is set and whose target exists.
     * @return Always one.
     */
    virtual s32 execute();

    u32 unk1c;
    u32 unk20;
};

/** Partial FieldCommandNode command with vtable D_152830 in main data. */
class FieldClass152830 : public FieldCommandNode
{
public:
    /**
     * @brief Store the operand word.
     * @param value Word to store.
     */
    FieldClass152830(u32 value)
    {
        unk18 = 0x1009E;
        unk1c = value;
    }

    virtual ~FieldClass152830();

    /**
     * @brief Run the command.
     * @return Nonzero once the command has finished.
     */
    virtual s32 execute();

    u32 unk1c;
};

/** Queued command restoring the actor's saved transform parts. */
class FieldRestoreTransformCommand : public FieldCommandNode
{
public:
    /**
     * @brief Store the restore mask.
     * @param mask Bits selecting the transform parts to restore.
     */
    FieldRestoreTransformCommand(u32 mask)
    {
        unk18 = 0x100BF;
        unk1c = mask;
    }

    virtual ~FieldRestoreTransformCommand();

    /**
     * @brief Restore the selected transform parts.
     * @return Always one.
     */
    virtual s32 execute();

    u32 unk1c;
};

/** Partial FieldCommandNode command with vtable D_152870 in main data. */
class FieldClass152870 : public FieldCommandNode
{
public:
    /**
     * @brief Store the operand word.
     * @param value Word to store.
     */
    FieldClass152870(u32 value)
    {
        unk18 = 0x100B9;
        unk1c = value;
    }

    virtual ~FieldClass152870();

    /**
     * @brief Run the command.
     * @return Nonzero once the command has finished.
     */
    virtual s32 execute();

    u32 unk1c;
};

/** Partial FieldCommandNode command with vtable D_152890 in main data. */
class FieldClass152890 : public FieldCommandNode
{
public:
    /**
     * @brief Store the four scalars and the converted fifth operand.
     * @param first First scalar.
     * @param second Second scalar.
     * @param third Third scalar.
     * @param fourth Fourth scalar.
     * @param fifth Fifth operand, converted from an unsigned word.
     */
    FieldClass152890(float first, float second, float third, float fourth, float fifth)
    {
        unk18 = 0x100B8;
        unk1c = first;
        unk20 = second;
        unk24 = third;
        unk28 = fourth;
        unk2c = fifth;
    }

    virtual ~FieldClass152890();

    /**
     * @brief Run the command.
     * @return Nonzero once the command has finished.
     */
    virtual s32 execute();

    float unk1c;
    float unk20;
    float unk24;
    float unk28;
    float unk2c;
};

/** Queued command attaching the actor to a keyed object, optionally by name. */
class FieldAttachActorCommand : public FieldCommandNode
{
public:
    /**
     * @brief Store the key and copy the name, or clear it.
     * @param key Key word.
     * @param source Name bytes, or null to clear the name.
     */
    FieldAttachActorCommand(u32 key, const char* source)
    {
        unk18 = 0x100B6;
        unk1c = key;

        if (source == 0)
        {
            memset_guess(name, 0, sizeof(name));
        }
        else
        {
            memcpy_guess(name, source, sizeof(name));
        }
    }

    virtual ~FieldAttachActorCommand();

    /**
     * @brief Look up the keyed object and attach the actor to it.
     * @return Always one.
     */
    virtual s32 execute();

    u32 unk1c;
    char name[0x11];
    u8 unk31[3];
};

/** Partial FieldCommandNode command with vtable D_1528D0 in main data. */
class FieldClass1528D0 : public FieldCommandNode
{
public:
    /**
     * @brief Store the operand word.
     * @param value Word to store.
     */
    FieldClass1528D0(u32 value)
    {
        unk18 = 0x100BA;
        unk1c = value;
    }

    virtual ~FieldClass1528D0();

    /**
     * @brief Run the command.
     * @return Nonzero once the command has finished.
     */
    virtual s32 execute();

    u32 unk1c;
};

/** Partial FieldCommandNode command with vtable D_1528F0 in main data. */
class FieldClass1528F0 : public FieldCommandNode
{
public:
    /**
     * @brief Store the operand word.
     * @param value Word to store.
     */
    FieldClass1528F0(u32 value)
    {
        unk18 = 0x100B5;
        unk1c = value;
    }

    virtual ~FieldClass1528F0();

    /**
     * @brief Run the command.
     * @return Nonzero once the command has finished.
     */
    virtual s32 execute();

    u32 unk1c;
};

/** Partial FieldCommandNode command with vtable D_152910 in main data. */
class FieldClass152910 : public FieldCommandNode
{
public:
    FieldClass152910()
    {
        unk18 = 0x100B3;
    }

    virtual ~FieldClass152910();

    /**
     * @brief Run the command.
     * @return Nonzero once the command has finished.
     */
    virtual s32 execute();
};

/** Queued command waiting for the actor to stop, then starting its reaction. */
class FieldWaitThenReactCommand : public FieldCommandNode
{
public:
    /** @brief Set the command kind. */
    FieldWaitThenReactCommand()
    {
        unk18 = 0x100B2;
    }

    virtual ~FieldWaitThenReactCommand();

    /**
     * @brief Wait until the actor stops turning, then start its reaction.
     * @return Zero while waiting or when the reaction does not start, otherwise one.
     */
    virtual s32 execute();
};

/** Partial FieldCommandNode command with vtable D_152950 in main data. */
class FieldClass152950 : public FieldCommandNode
{
public:
    /**
     * @brief Store the four operand words.
     * @param first First word.
     * @param second Second word.
     * @param third Third word.
     * @param fourth Fourth word.
     */
    FieldClass152950(u32 first, u32 second, u32 third, u32 fourth)
    {
        unk18 = 0x100B1;
        unk1c = first;
        unk20 = second;
        unk24 = third;
        unk28 = fourth;
    }

    virtual ~FieldClass152950();

    /**
     * @brief Run the command.
     * @return Nonzero once the command has finished.
     */
    virtual s32 execute();

    u32 unk1c;
    u32 unk20;
    u32 unk24;
    u32 unk28;
};

/** Partial FieldCommandNode command with vtable D_152970 in main data. */
class FieldClass152970 : public FieldCommandNode
{
public:
    /**
     * @brief Store the two operand words.
     * @param first First word.
     * @param second Second word.
     */
    FieldClass152970(u32 first, u32 second)
    {
        unk18 = 0x1002C;
        unk1c = first;
        unk20 = second;
    }

    virtual ~FieldClass152970();

    /**
     * @brief Run the command.
     * @return Nonzero once the command has finished.
     */
    virtual s32 execute();

    u32 unk1c;
    u32 unk20;
};

/** Partial FieldCommandNode command with vtable D_152990 in main data. */
class FieldClass152990 : public FieldCommandNode
{
public:
    /**
     * @brief Store the five operand words and copy the name, or clear it.
     * @param first First word.
     * @param second Second word.
     * @param third Third word.
     * @param fourth Fourth word.
     * @param fifth Fifth word.
     * @param source Name bytes, or null to clear the name.
     */
    FieldClass152990(u32 first, u32 second, u32 third, u32 fourth, u32 fifth, const char* source)
    {
        unk18 = 0x1002B;
        unk1c = first;
        unk20 = second;
        unk24 = third;
        unk28 = fourth;
        unk2c = fifth;

        if (source)
        {
            memcpy_guess(name, source, 16);
            name[16] = 0;
        }
        else
        {
            memset_guess(name, 0, sizeof(name));
        }
    }

    virtual ~FieldClass152990();

    /**
     * @brief Run the command.
     * @return Nonzero once the command has finished.
     */
    virtual s32 execute();

    u32 unk1c;
    u32 unk20;
    s32 unk24;
    u32 unk28;
    u32 unk2c;
    char name[17];
};

/** Partial FieldCommandNode command with vtable D_1529B0 in main data. */
class FieldClass1529B0 : public FieldCommandNode
{
public:
    /**
     * @brief Store the rate, mode and target.
     * @param rate Rate.
     * @param mode Mode.
     * @param target Target, stored as a float.
     */
    FieldClass1529B0(float rate, s32 mode, s32 target)
    {
        unk18 = 0x100AF;
        this->rate = rate;
        this->mode = mode;
        this->target = target;
    }

    virtual ~FieldClass1529B0();

    /**
     * @brief Set the owning actor's blend mode and rates when it has a blend state.
     * @return Always one.
     */
    virtual s32 execute();

    float rate;
    s32 mode;
    float target;
};

/** Partial FieldCommandNode command with vtable D_1529D0 in main data. */
class FieldClass1529D0 : public FieldCommandNode
{
public:
    /**
     * @brief Store the word and the two scalars.
     * @param value Word.
     * @param first First scalar.
     * @param second Second scalar.
     */
    FieldClass1529D0(u32 value, float first, float second)
    {
        unk18 = 0x100AC;
        unk1c = value;
        unk20 = first;
        unk24 = second;
    }

    virtual ~FieldClass1529D0();

    /**
     * @brief Run the command.
     * @return Nonzero once the command has finished.
     */
    virtual s32 execute();

    u32 unk1c;
    float unk20;
    float unk24;
};

/** Partial FieldCommandNode command with vtable D_1529F0 in main data. */
class FieldClass1529F0 : public FieldCommandNode
{
public:
    /**
     * @brief Store the word and the vector.
     * @param value Word.
     * @param vector Vector to copy.
     */
    FieldClass1529F0(u32 value, const FieldVec4A& vector)
    {
        unk18 = 0x100AA;
        unk1c = value;
        unk20 = vector;
    }

    virtual ~FieldClass1529F0();

    /**
     * @brief Run the command.
     * @return Nonzero once the command has finished.
     */
    virtual s32 execute();

    u32 unk1c;
    FieldVec4A unk20;
};

/** Partial FieldCommandNode command with vtable D_152A10 in main data. */
class FieldClass152A10 : public FieldCommandNode
{
public:
    /**
     * @brief Store the two scalars.
     * @param first First scalar.
     * @param second Second scalar.
     */
    FieldClass152A10(float first, float second)
    {
        unk18 = 0x100A9;
        unk1c = first;
        unk20 = second;
    }

    virtual ~FieldClass152A10();

    /**
     * @brief Run the command.
     * @return Nonzero once the command has finished.
     */
    virtual s32 execute();

    float unk1c;
    float unk20;
};

/** Queued command setting an actor flag and, when clearing it, pushing the actor along a direction. */
class FieldFlagPushCommand : public FieldCommandNode
{
public:
    inline FieldFlagPushCommand(bool flag, float amount, const FieldVec4A& direction);

    virtual ~FieldFlagPushCommand();

    /**
     * @brief Apply the flag and the push.
     * @return Always one.
     */
    virtual s32 execute();

    float amount;
    FieldVec4A direction;
    u8 flag : 1;
    u8 unk30_1_7 : 7;
};

/** Queued command resetting an actor's motion state. */
class FieldResetMotionCommand : public FieldCommandNode
{
public:
    /**
     * @brief Store the flags.
     * @param flags Flag word.
     */
    FieldResetMotionCommand(u32 flags)
    {
        unk18 = 0x100A5;
        this->flags = flags;
    }

    virtual ~FieldResetMotionCommand();

    /**
     * @brief Reset the motion through slot 37 when bit 1 is set, otherwise through func_0024A750.
     * @return Always one.
     */
    virtual s32 execute();

    u32 flags;
};

/** Partial FieldCommandNode command with vtable D_152A70 in main data. */
class FieldClass152A70 : public FieldCommandNode
{
public:
    /**
     * @brief Store the operand word.
     * @param value Word to store.
     */
    FieldClass152A70(u32 value)
    {
        unk18 = 0x100A4;
        unk1c = value;
    }

    virtual ~FieldClass152A70();

    /**
     * @brief Run the command.
     * @return Nonzero once the command has finished.
     */
    virtual s32 execute();

    u32 unk1c;
};

/** Partial FieldCommandNode command with vtable D_152A90 in main data. */
class FieldClass152A90 : public FieldCommandNode
{
public:
    /**
     * @brief Store the word, the duration and the two scalars.
     * @param value Word.
     * @param duration Duration.
     * @param first First scalar.
     * @param second Second scalar.
     */
    FieldClass152A90(u32 value, float duration, float first, float second)
    {
        unk18 = 0x100A1;
        unk1c = value;
        unk20 = duration;
        unk24 = first;
        unk28 = second;
    }

    virtual ~FieldClass152A90();

    /**
     * @brief Run the command.
     * @return Nonzero once the command has finished.
     */
    virtual s32 execute();

    u32 unk1c;
    float unk20;
    float unk24;
    float unk28;
};

/** Partial FieldCommandNode command with vtable D_152AB0 in main data. */
class FieldClass152AB0 : public FieldCommandNode
{
public:
    /**
     * @brief Store the word, the flag and the scalar.
     * @param value Word.
     * @param scalar Scalar.
     * @param flag Flag byte.
     */
    FieldClass152AB0(u32 value, float scalar, bool flag)
    {
        unk18 = 0x10025;
        unk1c = value;
        unk24 = flag;
        unk20 = scalar;
    }

    virtual ~FieldClass152AB0();

    /**
     * @brief Run the command.
     * @return Nonzero once the command has finished.
     */
    virtual s32 execute();

    u32 unk1c;
    float unk20;
    bool unk24;
};

/** Partial FieldCommandNode command with vtable D_152AD0 in main data. */
class FieldClass152AD0 : public FieldCommandNode
{
public:
    FieldClass152AD0()
    {
        unk18 = 0x100A0;
    }

    virtual ~FieldClass152AD0();

    /**
     * @brief Run the command.
     * @return Nonzero once the command has finished.
     */
    virtual s32 execute();
};

/** Partial FieldCommandNode command with vtable D_152AF0 in main data. */
class FieldClass152AF0 : public FieldCommandNode
{
public:
    /**
     * @brief Move from one vector to another over a duration.
     * @param from Start vector.
     * @param to End vector.
     * @param duration Duration.
     */
    FieldClass152AF0(const FieldVec4A& from, const FieldVec4A& to, float duration)
    {
        set_code(0x10037);
        start.set(from);
        end.set(to);
        delta = end - start;
        this->duration = duration;
        elapsed = 0.0f;
    }

    virtual ~FieldClass152AF0();

    /**
     * @brief Run the command.
     * @return Nonzero once the command has finished.
     */
    virtual s32 execute();

    FieldVec4B start;
    FieldVec4B end;
    FieldVec4B delta;
    float duration;
    float elapsed;
};

/** Partial FieldCommandNode command with vtable D_152B10 in main data. */
class FieldClass152B10 : public FieldCommandNode
{
public:
    FieldClass152B10()
    {
        unk18 = 0x10036;
    }

    virtual ~FieldClass152B10();

    /**
     * @brief Run the command.
     * @return Nonzero once the command has finished.
     */
    virtual s32 execute();
};

/** Partial FieldCommandNode command with vtable D_152B30 in main data. */
class FieldClass152B30 : public FieldCommandNode
{
public:
    /**
     * @brief Store the angle and the two scalars.
     * @param angle Angle in radians.
     * @param first First scalar.
     * @param second Second scalar.
     */
    FieldClass152B30(float angle, float first, float second)
    {
        unk18 = 0x1002D;
        unk1c = angle;
        unk20 = first;
        unk24 = second;
    }

    virtual ~FieldClass152B30();

    /**
     * @brief Run the command.
     * @return Nonzero once the command has finished.
     */
    virtual s32 execute();

    float unk1c;
    float unk20;
    float unk24;
};

/** Partial FieldCommandNode command with vtable D_152B50 in main data. */
class FieldClass152B50 : public FieldCommandNode
{
public:
    /**
     * @brief Store the operand word.
     * @param value Word to store.
     */
    FieldClass152B50(u32 value)
    {
        unk18 = 0x10035;
        unk1c = value;
    }

    virtual ~FieldClass152B50();

    /**
     * @brief Run the command.
     * @return Nonzero once the command has finished.
     */
    virtual s32 execute();

    u32 unk1c;
};

/** Partial FieldCommandNode command with vtable D_152B70 in main data. */
class FieldClass152B70 : public FieldCommandNode
{
public:
    FieldClass152B70()
    {
        unk18 = 0x10034;
    }

    virtual ~FieldClass152B70();

    /**
     * @brief Run the command.
     * @return Nonzero once the command has finished.
     */
    virtual s32 execute();
};

/** Partial FieldCommandNode command with vtable D_152B90 in main data. */
class FieldClass152B90 : public FieldCommandNode
{
public:
    /**
     * @brief Store the operand word.
     * @param value Word to store.
     */
    FieldClass152B90(u32 value)
    {
        unk18 = 0x10033;
        unk1c = value;
    }

    virtual ~FieldClass152B90();

    /**
     * @brief Run the command.
     * @return Nonzero once the command has finished.
     */
    virtual s32 execute();

    u32 unk1c;
};

/** Partial FieldCommandNode command with vtable D_152BB0 in main data. */
class FieldClass152BB0 : public FieldCommandNode
{
public:
    /**
     * @brief Store the operand word.
     * @param value Word to store.
     */
    FieldClass152BB0(u32 value)
    {
        unk18 = 0x1002F;
        unk1c = value;
    }

    virtual ~FieldClass152BB0();

    /**
     * @brief Run the command.
     * @return Nonzero once the command has finished.
     */
    virtual s32 execute();

    u32 unk1c;
};

/** Partial FieldCommandNode command with vtable D_152BD0 in main data. */
class FieldClass152BD0 : public FieldCommandNode
{
public:
    /**
     * @brief Store the operand word.
     * @param value Word to store.
     */
    FieldClass152BD0(u32 value)
    {
        unk18 = 0x1002E;
        unk1c = value;
    }

    virtual ~FieldClass152BD0();

    /**
     * @brief Run the command.
     * @return Nonzero once the command has finished.
     */
    virtual s32 execute();

    u32 unk1c;
};

/** Partial FieldCommandNode command with vtable D_152BF0 in main data. */
class FieldClass152BF0 : public FieldCommandNode
{
public:
    FieldClass152BF0()
    {
        unk18 = 0x10032;
    }

    virtual ~FieldClass152BF0();

    /**
     * @brief Run the command.
     * @return Nonzero once the command has finished.
     */
    virtual s32 execute();
};

/** Partial FieldCommandNode command with vtable D_152C10 in main data. */
class FieldClass152C10 : public FieldCommandNode
{
public:
    FieldClass152C10()
    {
        unk18 = 0x1002A;
    }

    virtual ~FieldClass152C10();

    /**
     * @brief Run the command.
     * @return Nonzero once the command has finished.
     */
    virtual s32 execute();
};

/** Partial FieldCommandNode command with vtable D_152C30 in main data. */
class FieldClass152C30 : public FieldCommandNode
{
public:
    /**
     * @brief Store the operand word.
     * @param value Word to store.
     */
    FieldClass152C30(u32 value)
    {
        unk18 = 0x10024;
        unk1c = value;
    }

    virtual ~FieldClass152C30();

    /**
     * @brief Run the command.
     * @return Nonzero once the command has finished.
     */
    virtual s32 execute();

    u32 unk1c;
};

/** Partial FieldCommandNode command with vtable D_152C50 in main data. */
class FieldClass152C50 : public FieldCommandNode
{
public:
    /**
     * @brief Store the operand byte.
     * @param value Byte to store.
     */
    FieldClass152C50(u8 value)
    {
        unk18 = 0x10029;
        unk1c = value;
    }

    virtual ~FieldClass152C50();

    /**
     * @brief Run the command.
     * @return Nonzero once the command has finished.
     */
    virtual s32 execute();

    u8 unk1c;
};

/** Partial FieldCommandNode command with vtable D_152CB0 in main data. */
class FieldClass152CB0 : public FieldCommandNode
{
public:
    /**
     * @brief Store the word, the three scalars and the optional point list.
     * @param value Word.
     * @param first First scalar.
     * @param second Second scalar.
     * @param third Third scalar.
     * @param point_count Number of three-word points in the list.
     * @param points Point list, or null.
     */
    FieldClass152CB0(u32 value, float first, float second, float third, u32 point_count, u32* points)
    {
        unk18 = 0x10023;
        unk1c = value;
        unk20 = first;
        unk24 = second;
        unk28 = third;
        unk2c = point_count;
        unk30 = points;
    }

    virtual ~FieldClass152CB0();

    /**
     * @brief Run the command.
     * @return Nonzero once the command has finished.
     */
    virtual s32 execute();

    u32 unk1c;
    float unk20;
    float unk24;
    float unk28;
    u32 unk2c;
    u32* unk30;
};

/** Partial FieldCommandNode command with vtable D_152CD0 in main data. */
class FieldClass152CD0 : public FieldCommandNode
{
public:
    /**
     * @brief Store the position as a point and the duration.
     * @param x Position x.
     * @param y Position y.
     * @param z Position z.
     * @param duration Duration.
     */
    FieldClass152CD0(float x, float y, float z, float duration)
    {
        unk18 = 0x10022;
        unk20.x = x;
        unk20.y = y;
        unk20.z = z;
        unk20.w = 1.0f;
        unk40 = duration;
        unk44 = 0;
    }

    virtual ~FieldClass152CD0();

    /**
     * @brief Run the command.
     * @return Nonzero once the command has finished.
     */
    virtual s32 execute();

    FieldVec4A unk20;
    FieldVec4B unk30;
    float unk40;
    float unk44;
};

/** Partial FieldCommandNode command with vtable D_152CF0 in main data. */
class FieldClass152CF0 : public FieldCommandNode
{
public:
    /**
     * @brief Store the word, the duration and the vector.
     * @param value Word.
     * @param duration Duration.
     * @param vector Vector to copy.
     */
    FieldClass152CF0(s32 value, float duration, const FieldVec4A& vector)
    {
        unk18 = 0x10021;
        unk1c = value;
        unk20 = duration;
        unk30 = vector;
    }

    virtual ~FieldClass152CF0();

    /**
     * @brief Run the command.
     * @return Nonzero once the command has finished.
     */
    virtual s32 execute();

    s32 unk1c;
    float unk20;
    FieldVec4A unk30;
};

/** Queued command turning the actor towards a heading or a direction. */
class FieldTurnCommand : public FieldCommandNode
{
public:
    /**
     * @brief Turn towards a heading.
     * @param heading Heading in radians.
     * @param duration Turn duration.
     */
    FieldTurnCommand(float heading, float duration)
    {
        unk18 = 0x10020;
        this->heading = heading;
        this->duration = duration;
        use_direction = 0;
    }

    /**
     * @brief Turn towards a direction.
     * @param direction Direction to copy.
     * @param duration Turn duration.
     */
    FieldTurnCommand(const FieldVec4A& direction, float duration)
    {
        unk18 = 0x10020;
        this->direction.set(direction);
        this->duration = duration;
        use_direction = 1;
    }

    virtual ~FieldTurnCommand();

    /**
     * @brief Start the turn and clear the actor's vector at offset 0x1A0.
     * @return Always one.
     */
    virtual s32 execute();

    float heading;
    float duration;
    u8 unk24[0xC];
    FieldVec4B direction;
    u8 use_direction : 1;
    u8 unk40_1_7 : 7;
};

/** Partial FieldCommandNode command with vtable D_152D30 in main data. */
class FieldClass152D30 : public FieldCommandNode
{
public:
    /**
     * @brief Store the duration.
     * @param duration Duration.
     */
    FieldClass152D30(float duration)
    {
        unk18 = 0x1001F;
        unk1c = duration;
    }

    virtual ~FieldClass152D30();

    /**
     * @brief Run the command.
     * @return Nonzero once the command has finished.
     */
    virtual s32 execute();

    float unk1c;
};

/** Queued command setting the actor's vector through slot 0x44. */
class FieldSetVectorCommand : public FieldCommandNode
{
public:
    /**
     * @brief Store the three components as a vector.
     * @param x First component.
     * @param y Second component.
     * @param z Third component.
     */
    FieldSetVectorCommand(float x, float y, float z)
    {
        unk18 = 0x1001E;
        value.x = x;
        value.y = y;
        value.z = z;
    }

    virtual ~FieldSetVectorCommand();

    /**
     * @brief Pass the vector to the actor; FieldCharacterActor actors also get the value 10.
     * @return Always one.
     */
    virtual s32 execute();

    FieldVec4A value;
};

/** Queued command selecting a script event for the actor. */
class FieldSelectEventCommand : public FieldCommandNode
{
public:
    /**
     * @brief Store the offset.
     * @param offset Offset word.
     */
    FieldSelectEventCommand(u32 offset)
    {
        unk18 = 0x1001D;
        this->offset = offset;
    }

    virtual ~FieldSelectEventCommand();

    /**
     * @brief Pass the script offset and the actor's event word to the field script.
     * @return Always one.
     */
    virtual s32 execute();

    u32 offset;
};

/** Queued command switching the actor's movement mode and its parameters. */
class FieldMovementModeCommand : public FieldCommandNode
{
public:
    /**
     * @brief Select a mode without parameters.
     * @param mode Mode.
     */
    FieldMovementModeCommand(s32 mode)
    {
        unk18 = 0x1001C;
        this->mode = mode;
    }

    /**
     * @brief Select mode one and its parameters.
     * @param mode Mode.
     * @param scalar Mode-one scalar.
     * @param x Vector x.
     * @param y Vector y.
     * @param z Vector z.
     * @param w Vector w.
     * @param first First optional scalar.
     * @param second Second optional scalar.
     */
    FieldMovementModeCommand(s32 mode, float scalar, float x, float y, float z, float w, float first, float second)
    {
        unk18 = 0x1001C;
        this->mode = mode;
        unk44 = scalar;
        // TODO: The game keeps a copy of the assignment's result, which only FieldVec4B's operator= returns; unk20 is probably a FieldVec4B.
        reinterpret_cast<FieldVec4B&>(unk20) = FieldVec4A(x, y, z, w);
        unk54 = first;
        unk58 = second;
    }

    /**
     * @brief Select mode two and its parameters.
     * @param mode Mode.
     * @param scalar Scalar passed to func_00231E30.
     * @param word Mode-two word.
     * @param first First mode-two scalar.
     * @param second Second mode-two scalar.
     * @param vector Mode-two vector.
     */
    FieldMovementModeCommand(s32 mode, float scalar, u32 word, float first, float second, const FieldVec4A& vector)
    {
        unk18 = 0x1001C;
        this->mode = mode;
        unk44 = scalar;
        unk48 = word;
        unk4c = first;
        unk50 = second;
        unk30 = vector;
    }

    virtual ~FieldMovementModeCommand();

    /**
     * @brief Store the mode and copy the parameters that mode uses.
     * @return Always one.
     */
    virtual s32 execute();

    FieldVec4A unk20;
    FieldVec4A unk30;
    s32 mode;
    float unk44;
    u32 unk48;
    float unk4c;
    float unk50;
    float unk54;
    float unk58;
};

/** Queued command waiting until the actor's selected movement states have ended. */
class FieldWaitMovementCommand : public FieldCommandNode
{
public:
    /**
     * @brief Store the flags and clear the started bit.
     * @param flags Flag word.
     */
    FieldWaitMovementCommand(u32 flags)
    {
        unk18 = 0x1001B;
        this->flags = flags;
        unk20_0 = 0;
    }

    virtual ~FieldWaitMovementCommand();

    /**
     * @brief Test the states selected by the flags.
     * @return Zero while the actor is still busy, otherwise one.
     */
    virtual s32 execute();

    u32 flags;
    u8 unk20_0 : 1;
    u8 started_with_0x40 : 1;
    u8 unk20_2_7 : 6;
};

/** Actor sub-object at 0x5A0 that picks a cell for its target from a mode, a row and an expression. */
struct FieldState5A0
{
    /**
     * @brief Store the cell the face state's mode, row, expression and blink stage select into its target.
     */
    void apply_face_cell();

    struct FieldCellTarget* target;
    float timer;
    u8 mode;
    u8 unk09;
    u8 unk0a;
    u8 stage;
    u8 unk0c;
    u8 unk0d_0 : 1;
    u8 unk0d_1 : 1;
    u8 unk0d_2_7 : 6;
};

#endif
