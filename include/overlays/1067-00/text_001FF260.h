#ifndef SO3_OVERLAYS_1067_00_TEXT_001FF260_H
#define SO3_OVERLAYS_1067_00_TEXT_001FF260_H

#include "types.h"
#include "overlays/1067-00/text_001FD860.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Clear a matching object pointer when the word flag is set.
 * @param object Receiver containing the pointer and flags.
 * @param value Object pointer to compare.
 */
void func_001FF4A0(FieldFlaggedPointerA0* object, void* value);

/**
 * @brief Restore saved vectors and select the pending index.
 * @param object Receiver to update.
 */
void func_001FF400(u8* object);

/**
 * @brief Save the vector and active index.
 * @param object Receiver to update.
 */
void func_001FF460(u8* object);

/**
 * @brief Store a selected object and update its active flag.
 * @param object Receiver to update.
 * @param value Selected object.
 * @param option Option passed to the selection helper.
 */
void func_001FF530(FieldFlaggedPointerA0* object, void* value, u32 option);

/**
 * @brief Set a float target and its change rate.
 * @param object Receiver to update.
 * @param first Target value.
 * @param second Duration used for the rate.
 */
void func_001FF630(u8* object, float first, float second);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
#include "overlays/1067-00/text_001DD3C0.h"
#include "overlays/1067-00/text_0022DC70.h"

class FieldClass150EB0;

/** FieldClass1DD400 part with vtable D_150E90 in main data: adds one pure slot and a word. */
class FieldClass150E90 : public FieldClass1DD400
{
public:
    FieldClass150E90()
    {
        unk04 = 0;
    }

    /**
     * @brief Report the implementer's value.
     * @return A value whose meaning is not yet known.
     */
    virtual u32 func_002006E0() = 0;

    u32 unk04;
};

/** FieldClass150E90 part with vtable D_150E70 in main data: the actor's packed animation key. */
class FieldClass150E70 : public FieldClass150E90
{
public:
    /** @brief Start with no actor and no key word. */
    FieldClass150E70()
    {
        actor = 0;
        unk0c = 0;
    }

    // Overrides whose bodies are still free functions at the slot addresses (func_00202270, func_00202240).
    virtual void func_001DDB30(void* arg);

    virtual u32 func_002006E0();

    FieldClass150EB0* actor;
    u16* unk0c;
    float unk10;
    u32 unk14;
};

/** Partial command list with vtable D_150D50 in main data and a FieldClass150E90 part at offset 0x7C. */
class FieldClass150D50 : public FieldClass152FA0, public FieldClass150E90
{
public:
    /** @brief Clear the flags and the halfword at offset 0x8C. */
    FieldClass150D50()
    {
        unk8e_0 = 0;
        unk8e_3 = 0;
        unk8e_1 = 0;
        unk8e_2 = 0;
        unk8e_4 = 0;
        unk8e_5 = 0;
        unk8c = 0;
    }

    /** @brief Delete the listed objects and destroy the command list. */
    virtual ~FieldClass150D50();

    /** @brief Run the queued commands. */
    virtual void update_nodes();

    /**
     * @brief Test whether nodes remain.
     * @return One when the list holds nodes.
     */
    virtual s32 func_00239880();

    /**
     * @brief Refresh the state, then run the queued commands.
     * @param arg Unused.
     */
    virtual void func_001DDB30(void* arg);

    /**
     * @brief Read the word at offset 0x88.
     * @return The stored word.
     */
    virtual u32 func_002006E0();

    FieldClass150EB0* unk84;
    u32 unk88;
    s16 unk8c;
    u8 unk8e_0 : 1;
    u8 unk8e_1 : 1;
    u8 unk8e_2 : 1;
    u8 unk8e_3 : 1;
    u8 unk8e_4 : 1;
    u8 unk8e_5 : 1;
    u8 unk8e_6_7 : 2;
};

/**
 * @brief Refresh the command list's state from its actor.
 * @param list Command list to refresh.
 */
extern "C" void func_00200300(FieldClass150D50* list);

/**
 * @brief Apply the command list's pending state to its actor.
 * @param list Command list.
 */
extern "C" void func_00200120(FieldClass150D50* list);

/**
 * @brief Start running the queued commands with the given options.
 * @param list Command list to start.
 * @param flags Options: bit 0 keeps the actor's animation, bit 1 sets animation flag 0x100, bit 2 hands the
 *        animation to the list, bits 3 and 4 select pending state.
 */
extern "C" void func_002004E0(FieldClass150D50* list, u32 flags);
#endif

#endif
