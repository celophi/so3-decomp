#ifndef SO3_OVERLAYS_1067_00_FIELD_CLASS_155780_H
#define SO3_OVERLAYS_1067_00_FIELD_CLASS_155780_H

#include "types.h"
#include "overlays/1067-00/text_001DD3C0.h"
#include "overlays/lib/transform.h"
#include "main/resident_data.h"
#include "main/sound.h"

#ifdef __cplusplus
/**
 * Partial Field object with vtable D_155780 in main data. Its destructor
 * releases the resource handle at offset 0x24. It adds the vtable slots at
 * 0x1C, 0x20 and 0x24.
 */
class FieldClass155780 : public FieldListObject
{
public:
    /** @brief Clear the handle, state bits and word at offset 0x20, and set flag bit 0. */
    FieldClass155780()
    {
        unk24 = -1;
        unk1c = 1;
        unk4c_0 = 0;
        unk4c_1 = 0;
        unk4c_3 = 0;
        unk4c_4 = 0;
        unk4c_2 = 0;
        unk4c_5 = 0;
        unk20 = 0;
    }

    /** @brief Release the handle at offset 0x24, then destroy the object. */
    virtual ~FieldClass155780()
    {
        if (unk24 != -1 && resident_sound_is_active(g_sound, unk24))
        {
            resident_sound_stop(g_sound, unk24, 0);
            unk24 = -1;
        }
    }

    // Placeholder virtuals in their vtable order (byte offset in the name); only
    // their positions are known.
    /**
     * @brief Start the sound selected by offset 0x18 at the volume at offset 0x28.
     * @return True when a sound was started.
     */
    virtual bool func_slot1c();

    virtual void func_slot20();

    virtual void func_slot24();

    /** @brief Update the object's sound. */
    virtual void update();

    /**
     * @brief Split offset 0x18 into a sound kind and number, and find the field's data for kind other than 1.
     * @param kind Receives the kind from the top byte.
     * @param number Receives the number from the low 24 bits, then the found entry's index.
     * @param data Receives the found entry's sound data.
     * @return 1 when the sound can be played, otherwise 0.
     */
    s32 find_sound_data(s32* kind, s32* number, u8** data);

    u32 unk14;
    u32 unk18;
    u32 unk1c;
    float unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2c;
    s32 unk30;
    s32 unk34;
    s32 unk38;
    s32 unk3c;
    s32 unk40;
    s32 unk44;
    s32 unk48;
    u8 unk4c_0 : 1;
    u8 unk4c_1 : 1;
    u8 unk4c_2 : 1;
    u8 unk4c_3 : 1;
    u8 unk4c_4 : 1;
    u8 unk4c_5 : 1;
    u8 unk4c_6_7 : 2;
    u8 unk4d[3];
    void* unk50;
};

/** FieldClass155780 variant with vtable D_156B20 in main data, created by a script command. */
class FieldClass156B20 : public FieldClass155780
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
    FieldClass156B20()
    {
        unk4c_5 = 1;
    }

    virtual ~FieldClass156B20();
};

/** Partial Field object with vtable D_155750 in main data. */
class FieldClass155750 : public FieldClass155780
{
public:
    /** @brief Clear the object at offset 0x50 and set flag bit 2. */
    FieldClass155750()
    {
        unk50 = 0;
        unk1c |= 4;
    }

    /** @brief Call slot 0x20, then destroy the object. */
    virtual ~FieldClass155750()
    {
        func_slot20();
    }

    /** @brief Release the object at offset 0x50 and update the state bits at offset 0x4C. */
    virtual void func_slot20();

    /**
     * @brief Start the sound selected by offset 0x18 on the object at offset 0x50.
     * @return True when a sound was started.
     */
    virtual bool func_slot1c();

    u32 unk54;
};

/** Partial Field object with vtable D_152740 in main data and an embedded Lib object. */
class FieldClass152740 : public FieldClass155750
{
public:
    /** @brief Point offset 0x50 at the embedded Lib object. */
    FieldClass152740()
    {
        unk50 = &unk60;
    }

    virtual ~FieldClass152740();

    /** @brief Run the base handler, then point offset 0x50 at the embedded Lib object. */
    virtual void func_slot20()
    {
        FieldClass155750::func_slot20();
        unk50 = &unk60;
    }

    /** @brief Point offset 0x50 at the embedded Lib object, clear state bit 3 and set the handle to -3. */
    virtual void func_slot24();

    LibTransform unk60;
};
#endif

#endif
