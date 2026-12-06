#include "include_asm.h"
#include "overlays/1067-00/field_class_154D40.h"
#include "overlays/1067-00/field_class_154EF0.h"
#include "overlays/1067-00/text_0027E520.h"
#include "main/resident_data.h"
#include "overlays/1067-00/text_001DD3C0.h"
#include "overlays/1067-00/text_00212560.h"
#include "overlays/1067-00/text_0021DB80.h"
#include "overlays/1067-00/text_002764D0.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/ui_object.h"
#include "overlays/lib/image_animation.h"
#include "overlays/1067-00/text_0027D380.h"
#include "overlays/1067-00/text_00200710.h"
#include "overlays/lib/image_model.h"

extern "C" s32 resident_random_range(s32 lower, s32 upper);

extern "C" s32 resident_sound_is_music_playing(ResidentSound* request, s32 key);

/** Partial request state used by the resource-count script handler. */
typedef struct ResidentRequestCountView
{
    u8 unk00[0x38];
    s32 unk38;
    u8 unk3c[0x334];
    u8 unk370;
    u8 unk371[0x4B];
    u32 unk3bc;
} ResidentRequestCountView;

void func_0027E520(FieldHeldObject20* object)
{
    object->unk250--;

    if (object->unk250 == 0)
    {
        if (object->unk20 != 0)
        {
            lib_object_detach_owner(object->unk20);
            object->unk20->destroy();
            object->unk20 = 0;
        }
    }
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0027E520", func_0027E580);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0027E520", func_0027E6D0);

void func_0027E7D0(FieldHeldObject20* object)
{
    if (object->unk20 != 0)
    {
        lib_object_detach_owner(object->unk20);
        object->unk20->destroy();
        object->unk20 = 0;
    }
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0027E520", func_0027E820);

/** Partial LibTransform with vtable D_155840 in main data. */
class FieldClass155840 : public LibTransform
{
public:
    /** @brief Destroy the object. */
    virtual ~FieldClass155840();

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
     * @brief Copy the extra vector, then the offset translation, rotation and scale, from another object.
     * @param source Object to copy from.
     */
    virtual void copy_offset_transform_state(const FieldClass155840* source);

    FieldVec4A unk210;
};

FieldClass155840::~FieldClass155840()
{
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0027E520", func_0027E970);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0027E520", func_0027EB80);

/** Partial FieldClass154E20 object with vtable D_155F30 in main data, tracked by g_field_class_155f30. */
class FieldClass155F30 : public FieldClass154E20
{
public:
    /** @brief Clear g_field_class_155f30 if it refers to this object, then destroy the object. */
    virtual ~FieldClass155F30();

    /**
     * @brief Set up the linked image model: primitive, fog off, flags, and the field's FISP image 3.
     * @param target Linked image model.
     */
    virtual void func_slot1c(LibObject1751A0* target);

    /** @brief Create the grid for this object. */
    virtual void func_slot30();

    /** @brief Run the base update. */
    virtual void update();
};

/** @brief Run the base update. */
void FieldClass155F30::update()
{
    FieldClass154EF0::update();

    if (unk20_2)
    {
        return;
    }
}

/**
 * @brief Set up the linked image model: primitive, fog off, flags, and the field's FISP image 3.
 * @param target Linked image model.
 */
void FieldClass155F30::func_slot1c(LibObject1751A0* target)
{
    target->set_primitive(3, 1, 1, 0.5f);
    target->set_fog_enabled(0);
    target->unkadf = 0;
    target->unkabc = 0.0f;
    target->unkae0 = 1;
    target->unkaa4 = 1.0f;

    void* data = func_00201EA0(g_field_context_ref->context->unk2c, LIB_IMAGE_SET_CHUNK_MAGIC, 0, 0);

    if (data)
    {
        target->set_image(reinterpret_cast<LibResourceChunkHeader*>((reinterpret_cast<u32>(data) + 0x7F) & ~0x7F), 3);
    }
}

FieldClass155F30::~FieldClass155F30()
{
    if (g_field_class_155f30 == this)
    {
        g_field_class_155f30 = 0;
    }
}

/** Partial FieldClass154E20 object with vtable D_156C40 in main data. */
class FieldClass156C40 : public FieldClass154E20
{
public:
    virtual ~FieldClass156C40()
    {
    }

    /** @brief Run the base update, then slot 0x20 while bit 2 is set. */
    virtual void update();

    /**
     * @brief Set up the linked image model: primitive, fog off, flags, and the field's FISP image 2.
     * @param target Linked image model.
     */
    virtual void func_slot1c(LibObject1751A0* target);

    /** @brief Do nothing. */
    virtual void func_slot20();

    /** @brief Create the grid for this object. */
    virtual void func_slot30();
};

extern "C" void* D_001B6454;

/** Partial FieldClass156C40 with vtable D_155F70 in main data, tracked by D_001B6454. */
class FieldClass155F70 : public FieldClass156C40
{
public:
    /** @brief Clear D_001B6454 if it refers to this object, then destroy the object. */
    virtual ~FieldClass155F70();

    /** @brief Run the FieldClass156C40 update. */
    virtual void update();
};


/** @brief Run the FieldClass156C40 update. */
void FieldClass155F70::update()
{
    FieldClass156C40::update();
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0027E520", func_0027EE30);

/** @brief Clear D_001B6454 if it refers to this object, then destroy the object. */
FieldClass155F70::~FieldClass155F70()
{
    if (D_001B6454 == this)
    {
        D_001B6454 = 0;
    }
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0027E520", func_0027F1E0);

void func_0027F3D0(void* object)
{
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0027E520", func_0027F3E0);

/** Partial FieldClass154E20 object with vtable D_1563C0 in main data, tracked by g_field_class_1563c0. */
class FieldClass1563C0 : public FieldClass154E20
{
public:
    /** @brief Clear g_field_class_1563c0 if it refers to this object, then destroy the object. */
    virtual ~FieldClass1563C0();

    /**
     * @brief Set up the linked image model: primitive, fog off, flags, and the field's FISP image 1.
     * @param target Linked image model.
     */
    virtual void func_slot1c(LibObject1751A0* target);

    /** @brief Create the grid for this object. */
    virtual void func_slot30();

    /** @brief Run the base update. */
    virtual void update();
};

/** @brief Run the base update. */
void FieldClass1563C0::update()
{
    FieldClass154EF0::update();

    if (unk20_2)
    {
        return;
    }
}

/**
 * @brief Set up the linked image model: primitive, fog off, flags, and the field's FISP image 1.
 * @param target Linked image model.
 */
void FieldClass1563C0::func_slot1c(LibObject1751A0* target)
{
    target->set_primitive(3, 1, 1, 0.5f);
    target->set_fog_enabled(0);
    target->unkadf = 0;
    target->unkabc = 0.0f;
    target->unkae0 = 1;
    target->unkaa4 = 1.0f;

    void* data = func_00201EA0(g_field_context_ref->context->unk2c, LIB_IMAGE_SET_CHUNK_MAGIC, 0, 0);

    if (data)
    {
        target->set_image(reinterpret_cast<LibResourceChunkHeader*>((reinterpret_cast<u32>(data) + 0x7F) & ~0x7F), 1);
    }
}

/** @brief Clear g_field_class_1563c0 if it refers to this object, then destroy the object. */
FieldClass1563C0::~FieldClass1563C0()
{
    if (g_field_class_1563c0 == this)
    {
        g_field_class_1563c0 = 0;
    }
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0027E520", func_0027FB50);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0027E520", func_0027FF50);

/** Partial FieldClass154E20 object with vtable D_1565A0 in main data, tracked by g_field_class_1565a0. */
class FieldClass1565A0 : public FieldClass154E20
{
public:
    /** @brief Clear g_field_class_1565a0 if it refers to this object, then destroy the object. */
    virtual ~FieldClass1565A0();

    /**
     * @brief Set up the linked image model: primitive 2, fog off, flags.
     * @param target Linked image model.
     */
    virtual void func_slot1c(LibObject1751A0* target);

    /** @brief Create the grid for this object. */
    virtual void func_slot30();

    /** @brief Run the base update. */
    virtual void update();
};

/** @brief Run the base update. */
void FieldClass1565A0::update()
{
    FieldClass154EF0::update();

    if (unk20_2)
    {
        return;
    }
}

/**
 * @brief Set up the linked image model: primitive 2, fog off, flags.
 * @param target Linked image model.
 */
void FieldClass1565A0::func_slot1c(LibObject1751A0* target)
{
    target->set_primitive(2, 1, 1, 0.5f);
    target->set_fog_enabled(0);
    target->unkadf = 0;
    target->unkabc = 0.0f;
    target->unkae0 = 1;
    target->unkaa4 = 1.0f;
}

/** @brief Clear g_field_class_1565a0 if it refers to this object, then destroy the object. */
FieldClass1565A0::~FieldClass1565A0()
{
    if (g_field_class_1565a0 == this)
    {
        g_field_class_1565a0 = 0;
    }
}

/**
 * @brief Copy the extra vector, then the offset translation, rotation and scale, from another object.
 * @param source Object to copy from.
 */
void FieldClass155840::copy_offset_transform_state(const FieldClass155840* source)
{
    unk210 = source->unk210;
    LibTransform::copy_offset_transform_state(source);
}

FieldClass1558D0::~FieldClass1558D0()
{
}

u32 func_00280620(FieldObject1559A0* object)
{
    return 3;
}

void func_00280630(FieldObject1559A0* object, FieldFloatSourceAF0* actor)
{
    object->unk28 = 0;
}

float func_00280640(FieldObject1559A0* object)
{
    return 2500.0f;
}

s32 func_00280660(void* object)
{
    return 1;
}

/** @brief Destroy the object. */
FieldClass155B40::~FieldClass155B40()
{
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0027E520", func_slot30__16FieldClass155B40Fv);

FieldClass155B80::~FieldClass155B80()
{
}

u32 func_002808F0(FieldObject155B80* object)
{
    return 3;
}

void func_00280900(FieldObject155B80* object, FieldFloatSourceAF0* actor)
{
    object->unk28 = 0;
}

float func_00280910(FieldObject155B80* object)
{
    return 2500.0f;
}

s32 func_00280930(void* object)
{
    return 1;
}

/** @brief Destroy the object. */
FieldClass155D20::~FieldClass155D20()
{
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0027E520", func_slot30__16FieldClass155D20Fv);

s32 func_00280AE0(void* object)
{
    return 4;
}

void func_00280AF0(FieldHeldObject20* object)
{
    if (object->unk20 != 0)
    {
        lib_object_detach_owner(object->unk20);
        object->unk20->destroy();
        object->unk20 = 0;
    }

    object->unk250 = 0;
}

FieldClass155D90::~FieldClass155D90()
{
}

u32 func_00280BC0(FieldObject155D90* object)
{
    return 3;
}

void func_00280BD0(FieldObject155D90* object, FieldFloatSourceAF0* actor)
{
    object->unk28 = 0;
}

float func_00280BE0(FieldObject155D90* object)
{
    return 2500.0f;
}

s32 func_00280C00(void* object)
{
    return 1;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0027E520", func_slot30__16FieldClass155F30Fv);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0027E520", func_slot30__16FieldClass156C40Fv);

/** @brief Do nothing. */
void FieldClass156C40::func_slot20()
{
}

FieldClass156150::~FieldClass156150()
{
}

u32 func_00280F70(FieldObject156150* object)
{
    return 3;
}

void func_00280F80(FieldObject156150* object, FieldFloatSourceAF0* actor)
{
    object->unk28 = 0;
}

float func_00280F90(FieldObject156150* object)
{
    return 2500.0f;
}

s32 func_00280FB0(void* object)
{
    return 1;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0027E520", func_slot30__16FieldClass1563C0Fv);

FieldClass156400::~FieldClass156400()
{
}

u32 func_002811D0(FieldObject156400* object)
{
    return 3;
}

void func_002811E0(FieldObject156400* object, FieldFloatSourceAF0* actor)
{
    object->unk28 = 0;
}

float func_002811F0(FieldObject156400* object)
{
    return 2500.0f;
}

s32 func_00281210(void* object)
{
    return 1;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0027E520", func_slot30__16FieldClass1565A0Fv);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0027E520", func_00281340);

/** Partial receiver holding a byte pointer, a word and a flag byte. */
struct FieldState281980
{
    u8 unk00[0x2C];
    const u8* unk2C;
    s32 unk30;
    u8 unk34;
};

/**
 * @brief Store the byte pointer and word, then record whether the pointed byte is one.
 * @param object Receiver.
 * @param bytes Byte pointer to store.
 * @param value Word to store.
 */
extern "C" void func_00281980(FieldState281980* object, const u8* bytes, s32 value)
{
    object->unk2C = bytes;
    object->unk30 = value;

    if (*object->unk2C == 1)
    {
        object->unk34 = 1;
    }
    else
    {
        object->unk34 = 0;
    }
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0027E520", func_002819C0);

/**
 * @brief Store the byte pointer and word, then record whether the pointed byte is one.
 * @param object Receiver.
 * @param bytes Byte pointer to store.
 * @param value Word to store.
 */
extern "C" void func_00282000(FieldState281980* object, const u8* bytes, s32 value)
{
    object->unk2C = bytes;
    object->unk30 = value;

    if (*object->unk2C == 1)
    {
        object->unk34 = 1;
    }
    else
    {
        object->unk34 = 0;
    }
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0027E520", func_00282040);

/**
 * @brief Store the byte pointer and word, then record whether the pointed byte is one.
 * @param object Receiver.
 * @param bytes Byte pointer to store.
 * @param value Word to store.
 */
extern "C" void func_00282680(FieldState281980* object, const u8* bytes, s32 value)
{
    object->unk2C = bytes;
    object->unk30 = value;

    if (*object->unk2C == 1)
    {
        object->unk34 = 1;
    }
    else
    {
        object->unk34 = 0;
    }
}

s32 func_002826C0(void* object)
{
    return 0;
}

void func_002826D0(FieldObject1559A0* object)
{
}

float func_002826E0(FieldObject1559A0* object)
{
    return 100.0f;
}

void func_002826F0(void* object)
{
}

void func_00282700(FieldObject1559A0* object, FieldResourceHeader273720* header, FieldResourceRecord273720* records)
{
}

void func_00282710(void* object)
{
}

void func_00282720(void* object)
{
}

void func_00282730(void* object)
{
}

void func_00282740(void* object)
{
}

s32 func_00282750(FieldObject1559A0* object)
{
    return 0;
}

void func_00282760(void* object)
{
}

void func_00282770(void* object)
{
}

void func_00282780(void* object)
{
}

s32 func_00282790(FieldObject1559A0* object)
{
    return 0;
}

void func_002827A0(void* object)
{
}

void func_002827B0(void* object)
{
}

void func_002827C0(void* object)
{
}

void func_002827D0(void* object)
{
}

void func_002827E0(void* object)
{
}

s32 func_002827F0(void* object)
{
    return 0;
}

void func_00282800(void* object)
{
}

s32 func_00282810(void* object)
{
    return 0;
}

void func_00282820(FieldObject1559A0* object, float value)
{
}

float func_00282830(FieldObject1559A0* object)
{
    return 0.0f;
}

void func_00282840(void* object)
{
}

void func_00282850(void* object)
{
}

u8 func_00282860(FieldObject1559A0* object)
{
    return 0;
}

void func_00282870(void* object)
{
}

s32 func_00282880(void* object)
{
    return 0;
}

void func_00282890(void* object)
{
}

float func_002828A0(FieldObject1559A0* object)
{
    return 0.0f;
}

void func_002828B0(void* object)
{
}

s32 func_002828C0(void* object)
{
    return 0;
}

void func_002828D0(FieldObject155C50* object)
{

}

float func_002828E0(FieldObject155C50* object)
{
    return 100.0f;
}

void func_002828F0(void* object)
{
}

void func_00282900(FieldObject155C50* object, FieldResourceHeader273720* header, FieldResourceRecord273720* records)
{

}

void func_00282910(void* object)
{
}

void func_00282920(void* object)
{
}

void func_00282930(void* object)
{
}

void func_00282940(void* object)
{
}

s32 func_00282950(FieldObject155C50* object)
{
    return 0;
}

void func_00282960(void* object)
{
}

void func_00282970(void* object)
{
}

void func_00282980(void* object)
{
}

s32 func_00282990(FieldObject155C50* object)
{
    return 0;
}

void func_002829A0(void* object)
{
}

void func_002829B0(void* object)
{
}

void func_002829C0(void* object)
{
}

void func_002829D0(void* object)
{
}

void func_002829E0(void* object)
{
}

s32 func_002829F0(void* object)
{
    return 0;
}

void func_00282A00(void* object)
{
}

s32 func_00282A10(void* object)
{
    return 0;
}

void func_00282A20(FieldObject155C50* object, float value)
{

}

float func_00282A30(FieldObject155C50* object)
{
    return 0.0f;
}

void func_00282A40(void* object)
{
}

void func_00282A50(void* object)
{
}

u8 func_00282A60(FieldObject155C50* object)
{
    return 0;
}

void func_00282A70(void* object)
{
}

s32 func_00282A80(void* object)
{
    return 0;
}

void func_00282A90(void* object)
{
}

float func_00282AA0(FieldObject155C50* object)
{
    return 0.0f;
}

void func_00282AB0(void* object)
{
}

s32 func_00282AC0(void* object)
{
    return 0;
}

void func_00282AD0(FieldObject155E60* object)
{

}

float func_00282AE0(FieldObject155E60* object)
{
    return 100.0f;
}

void func_00282AF0(void* object)
{
}

void func_00282B00(FieldObject155E60* object, FieldResourceHeader273720* header, FieldResourceRecord273720* records)
{

}

void func_00282B10(void* object)
{
}

void func_00282B20(void* object)
{
}

void func_00282B30(void* object)
{
}

void func_00282B40(void* object)
{
}

s32 func_00282B50(FieldObject155E60* object)
{
    return 0;
}

void func_00282B60(void* object)
{
}

void func_00282B70(void* object)
{
}

void func_00282B80(void* object)
{
}

s32 func_00282B90(FieldObject155E60* object)
{
    return 0;
}

void func_00282BA0(void* object)
{
}

void func_00282BB0(void* object)
{
}

void func_00282BC0(void* object)
{
}

void func_00282BD0(void* object)
{
}

void func_00282BE0(void* object)
{
}

s32 func_00282BF0(void* object)
{
    return 0;
}

void func_00282C00(void* object)
{
}

s32 func_00282C10(void* object)
{
    return 0;
}

void func_00282C20(FieldObject155E60* object, float value)
{

}

float func_00282C30(FieldObject155E60* object)
{
    return 0.0f;
}

void func_00282C40(void* object)
{
}

void func_00282C50(void* object)
{
}

u8 func_00282C60(FieldObject155E60* object)
{
    return 0;
}

void func_00282C70(void* object)
{
}

s32 func_00282C80(void* object)
{
    return 0;
}

void func_00282C90(void* object)
{
}

float func_00282CA0(FieldObject155E60* object)
{
    return 0.0f;
}

void func_00282CB0(void* object)
{
}

s32 func_00282CC0(void* object)
{
    return 0;
}

void func_00282CD0(FieldObject156220* object)
{

}

float func_00282CE0(FieldObject156220* object)
{
    return 100.0f;
}

void func_00282CF0(void* object)
{
}

void func_00282D00(FieldObject156220* object, FieldResourceHeader273720* header, FieldResourceRecord273720* records)
{

}

void func_00282D10(void* object)
{
}

void func_00282D20(void* object)
{
}

void func_00282D30(void* object)
{
}

void func_00282D40(void* object)
{
}

s32 func_00282D50(FieldObject156220* object)
{
    return 0;
}

void func_00282D60(void* object)
{
}

void func_00282D70(void* object)
{
}

void func_00282D80(void* object)
{
}

s32 func_00282D90(FieldObject156220* object)
{
    return 0;
}

void func_00282DA0(void* object)
{
}

void func_00282DB0(void* object)
{
}

void func_00282DC0(void* object)
{
}

void func_00282DD0(void* object)
{
}

void func_00282DE0(void* object)
{
}

s32 func_00282DF0(void* object)
{
    return 0;
}

void func_00282E00(void* object)
{
}

s32 func_00282E10(void* object)
{
    return 0;
}

void func_00282E20(FieldObject156220* object, float value)
{

}

float func_00282E30(FieldObject156220* object)
{
    return 0.0f;
}

void func_00282E40(void* object)
{
}

void func_00282E50(void* object)
{
}

u8 func_00282E60(FieldObject156220* object)
{
    return 0;
}

void func_00282E70(void* object)
{
}

s32 func_00282E80(void* object)
{
    return 0;
}

void func_00282E90(void* object)
{
}

float func_00282EA0(FieldObject156220* object)
{
    return 0.0f;
}

void func_00282EB0(void* object)
{
}

s32 func_00282EC0(void* object)
{
    return 0;
}

void func_00282ED0(FieldObject1564D0* object)
{

}

float func_00282EE0(FieldObject1564D0* object)
{
    return 100.0f;
}

void func_00282EF0(void* object)
{
}

void func_00282F00(FieldObject1564D0* object, FieldResourceHeader273720* header, FieldResourceRecord273720* records)
{

}

void func_00282F10(void* object)
{
}

void func_00282F20(void* object)
{
}

void func_00282F30(void* object)
{
}

void func_00282F40(void* object)
{
}

s32 func_00282F50(FieldObject1564D0* object)
{
    return 0;
}

void func_00282F60(void* object)
{
}

void func_00282F70(void* object)
{
}

void func_00282F80(void* object)
{
}

s32 func_00282F90(FieldObject1564D0* object)
{
    return 0;
}

void func_00282FA0(void* object)
{
}

void func_00282FB0(void* object)
{
}

void func_00282FC0(void* object)
{
}

void func_00282FD0(void* object)
{
}

void func_00282FE0(void* object)
{
}

s32 func_00282FF0(void* object)
{
    return 0;
}

void func_00283000(void* object)
{
}

s32 func_00283010(void* object)
{
    return 0;
}

void func_00283020(FieldObject1564D0* object, float value)
{

}

float func_00283030(FieldObject1564D0* object)
{
    return 0.0f;
}

void func_00283040(void* object)
{
}

void func_00283050(void* object)
{
}

u8 func_00283060(FieldObject1564D0* object)
{
    return 0;
}

void func_00283070(void* object)
{
}

s32 func_00283080(void* object)
{
    return 0;
}

void func_00283090(void* object)
{
}

float func_002830A0(FieldObject1564D0* object)
{
    return 0.0f;
}

void func_002830B0(void* object)
{
}

s32 func_002830C0(void* object)
{
    return 0;
}

void func_002830D0(FieldObject156080* object)
{

}

float func_002830E0(FieldObject156080* object)
{
    return 100.0f;
}

void func_002830F0(void* object)
{
}

void func_00283100(FieldObject156080* object, FieldResourceHeader273720* header, FieldResourceRecord273720* records)
{

}

void func_00283110(void* object)
{
}

void func_00283120(void* object)
{
}

void func_00283130(void* object)
{
}

void func_00283140(void* object)
{
}

s32 func_00283150(FieldObject156080* object)
{
    return 0;
}

void func_00283160(void* object)
{
}

void func_00283170(void* object)
{
}

void func_00283180(void* object)
{
}

s32 func_00283190(FieldObject156080* object)
{
    return 0;
}

void func_002831A0(void* object)
{
}

void func_002831B0(void* object)
{
}

void func_002831C0(void* object)
{
}

void func_002831D0(void* object)
{
}

void func_002831E0(void* object)
{
}

s32 func_002831F0(void* object)
{
    return 0;
}

void func_00283200(void* object)
{
}

s32 func_00283210(void* object)
{
    return 0;
}

void func_00283220(FieldObject156080* object, float value)
{

}

float func_00283230(FieldObject156080* object)
{
    return 0.0f;
}

void func_00283240(void* object)
{
}

void func_00283250(void* object)
{
}

u8 func_00283260(FieldObject156080* object)
{
    return 0;
}

void func_00283270(void* object)
{
}

s32 func_00283280(void* object)
{
    return 0;
}

void func_00283290(void* object)
{
}

float func_002832A0(FieldObject156080* object)
{
    return 0.0f;
}

void func_002832B0(void* object)
{
}

FieldClass156A50::FieldClass156A50()
{
    unk04 = 0;
    base14 = 0;
    unk18 = 0;
    unk1C = 0;
    base20 = 0;
    unk24 = 0;
}

void* func_00283320(FieldClass156A50* object, s32 index)
{
    return object->base14 + index * 128;
}

void* func_00283330(FieldClass156A50* object, s32 row, s32 column)
{
    return object->base20 + (row * (object->unk10 - 1) + column) * 0x40;
}

FieldBitset154E80* func_00283350(FieldClass156A50* object)
{
    return object->unk1C;
}

s32 func_00283360(FieldClass156A50* object)
{
    return object->unk0C;
}

s32 func_00283370(FieldClass156A50* object)
{
    return object->unk10;
}

u32 func_00283380(FieldClass156A50* object)
{
    return 0x20;
}

s32 func_00283390(FieldClass156A50* object)
{
    return object->base14 != 0;
}

/**
 * @brief Copy another grid's size and reallocate this grid to match.
 * @param object Grid to resize.
 * @param other Grid whose size is copied.
 */
void func_002833A0(FieldClass156A50* object, const FieldClass156A50* other)
{
    object->unk0C = other->unk0C;
    object->unk10 = other->unk10;
    object->resize(object->unk0C, object->unk10);
}

FieldClass156980::FieldClass156980()
{
    unk04 = 0;
    base14 = 0;
    unk18 = 0;
    unk1C = 0;
    base20 = 0;
    unk24 = 0;
}

void* func_00283440(FieldClass156980* object, s32 index)
{
    return object->base14 + index * 80;
}

void* func_00283460(FieldClass156980* object, s32 row, s32 column)
{
    return object->base20 + (row * (object->unk10 - 1) + column) * 0x40;
}

FieldBitset154E80* func_00283480(FieldClass156980* object)
{
    return object->unk1C;
}

s32 func_00283490(FieldClass156980* object)
{
    return object->unk0C;
}

s32 func_002834A0(FieldClass156980* object)
{
    return object->unk10;
}

u32 func_002834B0(FieldClass156980* object)
{
    return 1;
}

s32 func_002834C0(FieldClass156980* object)
{
    return object->base14 != 0;
}

/**
 * @brief Copy another grid's size and reallocate this grid to match.
 * @param object Grid to resize.
 * @param other Grid whose size is copied.
 */
void func_002834D0(FieldClass156980* object, const FieldClass156980* other)
{
    object->unk0C = other->unk0C;
    object->unk10 = other->unk10;
    object->resize(object->unk0C, object->unk10);
}

FieldClass1568B0::FieldClass1568B0()
{
    unk04 = 0;
    base14 = 0;
    unk18 = 0;
    unk1C = 0;
    base20 = 0;
    unk24 = 0;
}

void* func_00283570(FieldClass1568B0* object, s32 index)
{
    return object->base14 + index * 112;
}

void* func_00283590(FieldClass1568B0* object, s32 row, s32 column)
{
    return object->base20 + (row * (object->unk10 - 1) + column) * 0x40;
}

FieldBitset154E80* func_002835B0(FieldClass1568B0* object)
{
    return object->unk1C;
}

s32 func_002835C0(FieldClass1568B0* object)
{
    return object->unk0C;
}

s32 func_002835D0(FieldClass1568B0* object)
{
    return object->unk10;
}

u32 func_002835E0(FieldClass1568B0* object)
{
    return 0x20;
}

s32 func_002835F0(FieldClass1568B0* object)
{
    return object->base14 != 0;
}

/**
 * @brief Copy another grid's size and reallocate this grid to match.
 * @param object Grid to resize.
 * @param other Grid whose size is copied.
 */
void func_00283600(FieldClass1568B0* object, const FieldClass1568B0* other)
{
    object->unk0C = other->unk0C;
    object->unk10 = other->unk10;
    object->resize(object->unk0C, object->unk10);
}

FieldClass1567E0::FieldClass1567E0()
{
    unk04 = 0;
    base14 = 0;
    unk18 = 0;
    unk1C = 0;
    base20 = 0;
    unk24 = 0;
}

void* func_002836A0(FieldClass1567E0* object, s32 index)
{
    return object->base14 + index * 128;
}

void* func_002836B0(FieldClass1567E0* object, s32 row, s32 column)
{
    return object->base20 + (row * (object->unk10 - 1) + column) * 0x40;
}

FieldBitset154E80* func_002836D0(FieldClass1567E0* object)
{
    return object->unk1C;
}

s32 func_002836E0(FieldClass1567E0* object)
{
    return object->unk0C;
}

s32 func_002836F0(FieldClass1567E0* object)
{
    return object->unk10;
}

u32 func_00283700(FieldClass1567E0* object)
{
    return 0x20;
}

s32 func_00283710(FieldClass1567E0* object)
{
    return object->base14 != 0;
}

/**
 * @brief Copy another grid's size and reallocate this grid to match.
 * @param object Grid to resize.
 * @param other Grid whose size is copied.
 */
void func_00283720(FieldClass1567E0* object, const FieldClass1567E0* other)
{
    object->unk0C = other->unk0C;
    object->unk10 = other->unk10;
    object->resize(object->unk0C, object->unk10);
}

FieldClass156710::FieldClass156710()
{
    unk04 = 0;
    base14 = 0;
    unk18 = 0;
    unk1C = 0;
    base20 = 0;
    unk24 = 0;
}

void* func_002837C0(FieldClass156710* object, s32 index)
{
    return object->base14 + index * 96;
}

void* func_002837E0(FieldClass156710* object, s32 row, s32 column)
{
    return object->base20 + (row * (object->unk10 - 1) + column) * 0x40;
}

FieldBitset154E80* func_00283800(FieldClass156710* object)
{
    return object->unk1C;
}

s32 func_00283810(FieldClass156710* object)
{
    return object->unk0C;
}

s32 func_00283820(FieldClass156710* object)
{
    return object->unk10;
}

u32 func_00283830(FieldClass156710* object)
{
    return 1;
}

s32 func_00283840(FieldClass156710* object)
{
    return object->base14 != 0;
}

/**
 * @brief Copy another grid's size and reallocate this grid to match.
 * @param object Grid to resize.
 * @param other Grid whose size is copied.
 */
void func_00283850(FieldClass156710* object, const FieldClass156710* other)
{
    object->unk0C = other->unk0C;
    object->unk10 = other->unk10;
    object->resize(object->unk0C, object->unk10);
}

FieldClass156640::FieldClass156640()
{
    unk04 = 0;
    base14 = 0;
    unk18 = 0;
    unk1C = 0;
    base20 = 0;
    unk24 = 0;
}

void* func_002838F0(FieldClass156640* object, s32 index)
{
    return object->base14 + index * 128;
}

void* func_00283900(FieldClass156640* object, s32 row, s32 column)
{
    return object->base20 + (row * (object->unk10 - 1) + column) * 0x40;
}

FieldBitset154E80* func_00283920(FieldClass156640* object)
{
    return object->unk1C;
}

s32 func_00283930(FieldClass156640* object)
{
    return object->unk0C;
}

s32 func_00283940(FieldClass156640* object)
{
    return object->unk10;
}

u32 func_00283950(FieldClass156640* object)
{
    return 0x20;
}

s32 func_00283960(FieldClass156640* object)
{
    return object->base14 != 0;
}

/**
 * @brief Copy another grid's size and reallocate this grid to match.
 * @param object Grid to resize.
 * @param other Grid whose size is copied.
 */
void func_00283970(FieldClass156640* object, const FieldClass156640* other)
{
    object->unk0C = other->unk0C;
    object->unk10 = other->unk10;
    object->resize(object->unk0C, object->unk10);
}

/**
 * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
 * @param object Grid to resize.
 * @param rows Cell count.
 * @param columns Secondary elements per cell plus one.
 */
void func_002839B0(FieldClass156640* object, s32 rows, s32 columns)
{
    object->base14 = 0;
    object->base20 = 0;
    delete[] object->unk18;
    object->unk18 = new (0) FieldClass156630[rows + 2];

    if (object->unk18 == 0)
    {
        return;
    }

    delete object->unk1C;

    if (g_field_allocation_heap != 0)
    {
        void* heap = resident_exchange_allocation_heap(g_field_allocation_heap);
        object->unk1C = new (0) FieldBitset154E80(rows);

        if (object->unk1C == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        if (object->unk1C->unk08 == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            delete object->unk1C;
            object->unk1C = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        resident_exchange_allocation_heap(heap);
    }
    else
    {
        object->unk1C = new (0) FieldBitset154E80(rows);

        if (object->unk1C == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            return;
        }

        if (object->unk1C->unk08 == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            delete object->unk1C;
            object->unk1C = 0;
            return;
        }
    }

    if (columns > 1)
    {
        delete[] object->unk24;
        object->unk24 = new (0) FieldClass154E60[rows * (columns - 1) + 2];

        if (object->unk24 == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            delete object->unk1C;
            object->unk1C = 0;
            return;
        }
    }
    else
    {
        delete[] object->unk24;
        object->unk24 = 0;
    }

    if (object->unk18 != 0)
    {
        object->base14 = (u8*)(object->unk18 + 1);
    }

    if (object->unk24 != 0)
    {
        object->base20 = (u8*)(object->unk24 + 1);
    }

    object->unk0C = rows;
    object->unk10 = columns;
    object->unk1C->clear();
}

FieldClass156630::FieldClass156630()
{
    unk60 = 1.0f;
    unk64 = 0;
}

FieldClass156630::~FieldClass156630()
{
}

FieldClass156640::~FieldClass156640()
{
    delete[] unk18;
    delete unk1C;
    delete[] unk24;
}

/**
 * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
 * @param object Grid to resize.
 * @param rows Cell count.
 * @param columns Secondary elements per cell plus one.
 */
void func_002840B0(FieldClass156710* object, s32 rows, s32 columns)
{
    object->base14 = 0;
    object->base20 = 0;
    delete[] object->unk18;
    object->unk18 = new (0) FieldClass156620[rows + 2];

    if (object->unk18 == 0)
    {
        return;
    }

    delete object->unk1C;

    if (g_field_allocation_heap != 0)
    {
        void* heap = resident_exchange_allocation_heap(g_field_allocation_heap);
        object->unk1C = new (0) FieldBitset154E80(rows);

        if (object->unk1C == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        if (object->unk1C->unk08 == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            delete object->unk1C;
            object->unk1C = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        resident_exchange_allocation_heap(heap);
    }
    else
    {
        object->unk1C = new (0) FieldBitset154E80(rows);

        if (object->unk1C == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            return;
        }

        if (object->unk1C->unk08 == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            delete object->unk1C;
            object->unk1C = 0;
            return;
        }
    }

    if (columns > 1)
    {
        delete[] object->unk24;
        object->unk24 = new (0) FieldClass154E60[rows * (columns - 1) + 2];

        if (object->unk24 == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            delete object->unk1C;
            object->unk1C = 0;
            return;
        }
    }
    else
    {
        delete[] object->unk24;
        object->unk24 = 0;
    }

    if (object->unk18 != 0)
    {
        object->base14 = (u8*)(object->unk18 + 1);
    }

    if (object->unk24 != 0)
    {
        object->base20 = (u8*)(object->unk24 + 1);
    }

    object->unk0C = rows;
    object->unk10 = columns;
    object->unk1C->clear();
}

FieldClass156620::FieldClass156620()
{
    unk30 = resident_random_range(0x3C, 0x78);
    unk50 = 0;
    unk38 = 0;
}

FieldClass156620::~FieldClass156620()
{
}

FieldClass156710::~FieldClass156710()
{
    delete[] unk18;
    delete unk1C;
    delete[] unk24;
}

/**
 * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
 * @param object Grid to resize.
 * @param rows Cell count.
 * @param columns Secondary elements per cell plus one.
 */
void func_002847F0(FieldClass1567E0* object, s32 rows, s32 columns)
{
    object->base14 = 0;
    object->base20 = 0;
    delete[] object->unk18;
    object->unk18 = new (0) FieldClass156610[rows + 2];

    if (object->unk18 == 0)
    {
        return;
    }

    delete object->unk1C;

    if (g_field_allocation_heap != 0)
    {
        void* heap = resident_exchange_allocation_heap(g_field_allocation_heap);
        object->unk1C = new (0) FieldBitset154E80(rows);

        if (object->unk1C == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        if (object->unk1C->unk08 == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            delete object->unk1C;
            object->unk1C = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        resident_exchange_allocation_heap(heap);
    }
    else
    {
        object->unk1C = new (0) FieldBitset154E80(rows);

        if (object->unk1C == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            return;
        }

        if (object->unk1C->unk08 == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            delete object->unk1C;
            object->unk1C = 0;
            return;
        }
    }

    if (columns > 1)
    {
        delete[] object->unk24;
        object->unk24 = new (0) FieldClass154E60[rows * (columns - 1) + 2];

        if (object->unk24 == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            delete object->unk1C;
            object->unk1C = 0;
            return;
        }
    }
    else
    {
        delete[] object->unk24;
        object->unk24 = 0;
    }

    if (object->unk18 != 0)
    {
        object->base14 = (u8*)(object->unk18 + 1);
    }

    if (object->unk24 != 0)
    {
        object->base20 = (u8*)(object->unk24 + 1);
    }

    object->unk0C = rows;
    object->unk10 = columns;
    object->unk1C->clear();
}

FieldClass156610::FieldClass156610()
{
    unk60 = 1.0f;
}

FieldClass156610::~FieldClass156610()
{
}

FieldClass1567E0::~FieldClass1567E0()
{
    delete[] unk18;
    delete unk1C;
    delete[] unk24;
}

/**
 * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
 * @param object Grid to resize.
 * @param rows Cell count.
 * @param columns Secondary elements per cell plus one.
 */
void func_00284EE0(FieldClass1568B0* object, s32 rows, s32 columns)
{
    object->base14 = 0;
    object->base20 = 0;
    delete[] object->unk18;
    object->unk18 = new (0) FieldClass156600[rows + 2];

    if (object->unk18 == 0)
    {
        return;
    }

    delete object->unk1C;

    if (g_field_allocation_heap != 0)
    {
        void* heap = resident_exchange_allocation_heap(g_field_allocation_heap);
        object->unk1C = new (0) FieldBitset154E80(rows);

        if (object->unk1C == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        if (object->unk1C->unk08 == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            delete object->unk1C;
            object->unk1C = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        resident_exchange_allocation_heap(heap);
    }
    else
    {
        object->unk1C = new (0) FieldBitset154E80(rows);

        if (object->unk1C == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            return;
        }

        if (object->unk1C->unk08 == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            delete object->unk1C;
            object->unk1C = 0;
            return;
        }
    }

    if (columns > 1)
    {
        delete[] object->unk24;
        object->unk24 = new (0) FieldClass154E60[rows * (columns - 1) + 2];

        if (object->unk24 == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            delete object->unk1C;
            object->unk1C = 0;
            return;
        }
    }
    else
    {
        delete[] object->unk24;
        object->unk24 = 0;
    }

    if (object->unk18 != 0)
    {
        object->base14 = (u8*)(object->unk18 + 1);
    }

    if (object->unk24 != 0)
    {
        object->base20 = (u8*)(object->unk24 + 1);
    }

    object->unk0C = rows;
    object->unk10 = columns;
    object->unk1C->clear();
}

FieldClass156600::FieldClass156600()
{
    unk60 = 0;
    unk64 = 1.0f;
}

FieldClass156600::~FieldClass156600()
{
}

FieldClass1568B0::~FieldClass1568B0()
{
    delete[] unk18;
    delete unk1C;
    delete[] unk24;
}

/**
 * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
 * @param object Grid to resize.
 * @param rows Cell count.
 * @param columns Secondary elements per cell plus one.
 */
void func_002855F0(FieldClass156980* object, s32 rows, s32 columns)
{
    object->base14 = 0;
    object->base20 = 0;
    delete[] object->unk18;
    object->unk18 = new (0) FieldClass1565F0[rows + 2];

    if (object->unk18 == 0)
    {
        return;
    }

    delete object->unk1C;

    if (g_field_allocation_heap != 0)
    {
        void* heap = resident_exchange_allocation_heap(g_field_allocation_heap);
        object->unk1C = new (0) FieldBitset154E80(rows);

        if (object->unk1C == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        if (object->unk1C->unk08 == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            delete object->unk1C;
            object->unk1C = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        resident_exchange_allocation_heap(heap);
    }
    else
    {
        object->unk1C = new (0) FieldBitset154E80(rows);

        if (object->unk1C == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            return;
        }

        if (object->unk1C->unk08 == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            delete object->unk1C;
            object->unk1C = 0;
            return;
        }
    }

    if (columns > 1)
    {
        delete[] object->unk24;
        object->unk24 = new (0) FieldClass154E60[rows * (columns - 1) + 2];

        if (object->unk24 == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            delete object->unk1C;
            object->unk1C = 0;
            return;
        }
    }
    else
    {
        delete[] object->unk24;
        object->unk24 = 0;
    }

    if (object->unk18 != 0)
    {
        object->base14 = (u8*)(object->unk18 + 1);
    }

    if (object->unk24 != 0)
    {
        object->base20 = (u8*)(object->unk24 + 1);
    }

    object->unk0C = rows;
    object->unk10 = columns;
    object->unk1C->clear();
}

FieldClass1565F0::FieldClass1565F0()
{
    unk40 = 64.0f;
    unk44_0 = 1;
}

FieldClass1565F0::~FieldClass1565F0()
{
}

FieldClass156980::~FieldClass156980()
{
    delete[] unk18;
    delete unk1C;
    delete[] unk24;
}

/**
 * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
 * @param object Grid to resize.
 * @param rows Cell count.
 * @param columns Secondary elements per cell plus one.
 */
void func_00285D10(FieldClass156A50* object, s32 rows, s32 columns)
{
    object->base14 = 0;
    object->base20 = 0;
    delete[] object->unk18;
    object->unk18 = new (0) FieldClass1565E0[rows + 2];

    if (object->unk18 == 0)
    {
        return;
    }

    delete object->unk1C;

    if (g_field_allocation_heap != 0)
    {
        void* heap = resident_exchange_allocation_heap(g_field_allocation_heap);
        object->unk1C = new (0) FieldBitset154E80(rows);

        if (object->unk1C == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        if (object->unk1C->unk08 == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            delete object->unk1C;
            object->unk1C = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        resident_exchange_allocation_heap(heap);
    }
    else
    {
        object->unk1C = new (0) FieldBitset154E80(rows);

        if (object->unk1C == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            return;
        }

        if (object->unk1C->unk08 == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            delete object->unk1C;
            object->unk1C = 0;
            return;
        }
    }

    if (columns > 1)
    {
        delete[] object->unk24;
        object->unk24 = new (0) FieldClass154E60[rows * (columns - 1) + 2];

        if (object->unk24 == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            delete object->unk1C;
            object->unk1C = 0;
            return;
        }
    }
    else
    {
        delete[] object->unk24;
        object->unk24 = 0;
    }

    if (object->unk18 != 0)
    {
        object->base14 = (u8*)(object->unk18 + 1);
    }

    if (object->unk24 != 0)
    {
        object->base20 = (u8*)(object->unk24 + 1);
    }

    object->unk0C = rows;
    object->unk10 = columns;
    object->unk1C->clear();
}

FieldClass1565E0::FieldClass1565E0()
{
}

FieldClass1565E0::~FieldClass1565E0()
{
}

FieldClass156A50::~FieldClass156A50()
{
    delete[] unk18;
    delete unk1C;
    delete[] unk24;
}

float func_00286400(FieldClass156A50* object)
{
    return 1.0f;
}

float func_00286410(FieldClass156980* object)
{
    return 1.0f;
}

float func_00286420(FieldClass1568B0* object)
{
    return 1.0f;
}

float func_00286430(FieldClass1567E0* object)
{
    return 1.0f;
}

float func_00286440(FieldClass156710* object)
{
    return 1.0f;
}

float func_00286450(FieldClass156640* object)
{
    return 1.0f;
}

/**
 * @brief Apply two script words to the field-context state.
 * @param object Script command receiver.
 * @return One to advance to the following command.
 */
s32 func_00286460(FieldScriptObject151D40* object)
{
    const u32* cursor = object->unk548;
    object->unk548 = cursor + 1;
    func_0027B3D0(g_field_context_ref->context->unk58, *cursor, *object->unk548);
    return 1;
}

/** @brief Compare the resident resource count with the current script word. */
s32 func_002864A0(FieldScriptObject151D40* object)
{
    if (resident_sound_is_music_playing(g_sound, -1) != 0)
    {
        ResidentRequestCountView* request = (ResidentRequestCountView*)g_sound;
        u32 resource_count = request->unk370 != 0
                                 ? 1
                                 : (request->unk38 >= 0 ? request->unk3bc : 0);

        if (resource_count < *object->unk548)
        {
            object->unk14 = 1.0f;
            return 0;
        }
    }

    return 1;
}

/**
 * @brief Store the current script word in the field-context state.
 * @param object Script command receiver.
 * @param count Number of command operand words; unused.
 * @return One to advance to the following command.
 */
s32 func_00286530(FieldScriptObject151D40* object, u32 count)
{
    func_0027B390(g_field_context_ref->context->unk58, *object->unk548, 0);
    return 1;
}

/**
 * @brief Release the current field-context attachment.
 * @param object Script command receiver.
 * @param count Number of command operand words; unused.
 * @return One to advance to the following command.
 */
s32 func_00286570(FieldScriptObject151D40* object, u32 count)
{
    func_0027B740(reinterpret_cast<FieldClass1557B0*>(g_field_context_ref->context->unk58));
    return 1;
}

/**
 * @brief Check the field-context attachment and set the receiver value on failure.
 * @param object Script command receiver.
 * @param count Number of command operand words; unused.
 * @return One when the attachment state matches, otherwise zero.
 */
s32 func_002865A0(FieldScriptObject151D40* object, u32 count)
{
    if (func_0027B710(g_field_context_ref->context->unk58) == 0)
    {
        object->unk14 = 1.0f;
        return 0;
    }

    return 1;
}

/**
 * @brief Apply the current script index to the field-context object.
 * @param object Script command receiver.
 * @param count Number of command operand words; unused.
 * @return One to advance to the following command.
 */
s32 func_002865F0(FieldScriptObject151D40* object, u32 count)
{
    func_0027B7D0(g_field_context_ref->context->unk58, *object->unk548);
    return 1;
}

s32 func_00286620(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

/**
 * @brief Consume one script word and invoke the matching node's release handler.
 * @param object Script command receiver.
 * @param count Number of command operand words; unused.
 * @return One to advance to the following command.
 */
s32 func_00286630(FieldScriptObject151D40* object, u32 count)
{
    const u32* cursor = object->unk548;
    object->unk548 = cursor + 1;
    func_0021F900(g_field_context_ref->context->unk34, *cursor, 3);
    return 1;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0027E520", func_00286670);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0027E520", func_00286770);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0027E520", func_00286810);

s32 func_00286880(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00286890(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_002868A0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

/**
 * @brief Read five script words and update the selected field-context entry.
 * @param object Script command receiver.
 * @return One to advance to the following command.
 */
s32 func_002868B0(FieldScriptObject151D40* object)
{
    const u32* cursor = object->unk548;
    object->unk548 = cursor + 1;
    s32 id = *cursor;
    cursor = object->unk548;
    object->unk548 = cursor + 1;
    u32 first = *cursor;
    cursor = object->unk548;
    object->unk548 = cursor + 1;
    u32 mode = *cursor;
    cursor = object->unk548;
    object->unk548 = cursor + 1;
    u32 second = *cursor;
    u32 third = *object->unk548;
    func_0027C0D0(g_field_context_ref->context->unk58, id, first, mode, second, third);
    return 1;
}

/**
 * @brief Read two script words and apply them to the field context.
 * @param object Script command receiver.
 * @return One to advance to the following command.
 */
s32 func_00286920(FieldScriptObject151D40* object)
{
    const u32* cursor = object->unk548;
    object->unk548 = cursor + 1;
    func_0027C130(g_field_context_ref->context->unk58, *cursor, *object->unk548);
    return 1;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0027E520", func_00286960);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0027E520", func_00286B70);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0027E520", func_00286DB0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0027E520", func_00286F50);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0027E520", func_002870C0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0027E520", func_00287340);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0027E520", func_002873C0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0027E520", func_00287410);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0027E520", func_00287490);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0027E520", func_00287520);

s32 func_00287600(void* object)
{
    return 3;
}

FieldClass156B50::~FieldClass156B50()
{
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0027E520", func_002876A0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0027E520", func_00287770);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0027E520", func_00287830);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0027E520", func_00287B00);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0027E520", __ct__16FieldClass156B50Fv);

FieldClass156B70::~FieldClass156B70()
{
}

u32 func_00288220(FieldObject156B70* object)
{
    return 3;
}

void func_00288230(FieldObject156B70* object, FieldFloatSourceAF0* actor)
{
    object->unk28 = 0;
}

float func_00288240(FieldObject156B70* object)
{
    return 2500.0f;
}

s32 func_00288260(void* object)
{
    return 1;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0027E520", func_00288270);

void func_00288450(void* object)
{
}

/** @brief Run the base update, then slot 0x20 while bit 2 is set. */
void FieldClass156C40::update()
{
    FieldClass154EF0::update();

    if (unk20_2)
    {
        func_slot20();
    }
}

/**
 * @brief Set up the linked image model: primitive, fog off, flags, and the field's FISP image 2.
 * @param target Linked image model.
 */
void FieldClass156C40::func_slot1c(LibObject1751A0* target)
{
    target->set_primitive(3, 1, 1, 0.5f);
    target->set_fog_enabled(0);
    target->unkadf = 0;
    target->unkabc = 0.0f;
    target->unkae0 = 1;
    target->unkaa4 = 1.0f;

    void* data = func_00201EA0(g_field_context_ref->context->unk2c, LIB_IMAGE_SET_CHUNK_MAGIC, 0, 0);

    if (data)
    {
        target->set_image(reinterpret_cast<LibResourceChunkHeader*>((reinterpret_cast<u32>(data) + 0x7F) & ~0x7F), 2);
    }
}

FieldClass156C80::~FieldClass156C80()
{
}

u32 func_00288640(FieldObject156C80* object)
{
    return 3;
}

void func_00288650(FieldObject156C80* object, FieldFloatSourceAF0* actor)
{
    object->unk28 = 0;
}

float func_00288660(FieldObject156C80* object)
{
    return 2500.0f;
}

s32 func_00288680(FieldObject156C80* object)
{
    return 1;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0027E520", func_00288690);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0027E520", func_00288990);

/** Partial FieldClass154E20 object with vtable D_156E20 in main data. */
class FieldClass156E20 : public FieldClass154E20
{
public:
    /** @brief Destroy the object. */
    virtual ~FieldClass156E20();

    /**
     * @brief Set up the linked image model: primitive 2, fog off, flags.
     * @param target Linked image model.
     */
    virtual void func_slot1c(LibObject1751A0* target);

    /** @brief Create the grid for this object. */
    virtual void func_slot30();

    /** @brief Run the base update. */
    virtual void update();
};

/** @brief Run the base update. */
void FieldClass156E20::update()
{
    FieldClass154EF0::update();

    if (unk20_2)
    {
        return;
    }
}

/**
 * @brief Set up the linked image model: primitive 2, fog off, flags.
 * @param target Linked image model.
 */
void FieldClass156E20::func_slot1c(LibObject1751A0* target)
{
    target->set_primitive(2, 1, 1, 0.5f);
    target->set_fog_enabled(0);
    target->unkadf = 0;
    target->unkabc = 0.0f;
    target->unkae0 = 1;
    target->unkaa4 = 1.0f;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0027E520", func_00288D70);

void FieldClass156E60::func_001DD7B0()
{
    if (unk40 != 0)
    {
        lib_object_detach_owner(unk40);
        unk40->func_001DD7B0();
        unk40 = 0;
    }

    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0027E520", func_002890B0);


FieldClass156E20::~FieldClass156E20()
{
}

void func_002892C0(void* object)
{
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0027E520", func_slot30__16FieldClass156E20Fv);

FieldClass156E60::~FieldClass156E60()
{
}

s32 func_00289430(void* object)
{
    return 4;
}

s32 func_00289440(void* object)
{
    return 0;
}

void func_00289450(FieldObject156D50* object)
{

}

float func_00289460(FieldObject156D50* object)
{
    return 100.0f;
}

void func_00289470(FieldObject156D50* object)
{

}

void func_00289480(FieldObject156D50* object, FieldResourceHeader273720* resource, FieldResourceRecord273720* records)
{

}

void func_00289490(void* object)
{
}

void func_002894A0(void* object)
{
}

void func_002894B0(void* object)
{
}

void func_002894C0(void* object)
{
}

s32 func_002894D0(FieldObject156D50* object)
{
    return 0;
}

void func_002894E0(void* object)
{
}

void func_002894F0(void* object)
{
}

void func_00289500(void* object)
{
}

s32 func_00289510(FieldObject156D50* object)
{
    return 0;
}

void func_00289520(void* object)
{
}

void func_00289530(void* object)
{
}

void func_00289540(void* object)
{
}

void func_00289550(void* object)
{
}

void func_00289560(void* object)
{
}

s32 func_00289570(void* object)
{
    return 0;
}

void func_00289580(void* object)
{
}

s32 func_00289590(void* object)
{
    return 0;
}

void func_002895A0(FieldObject156D50* object, float value)
{

}

float func_002895B0(FieldObject156D50* object)
{
    return 0.0f;
}

void func_002895C0(void* object)
{
}

void func_002895D0(void* object)
{
}

u8 func_002895E0(FieldObject156D50* object)
{
    return 0;
}

void func_002895F0(void* object)
{
}

s32 func_00289600(void* object)
{
    return 0;
}

void func_00289610(void* object)
{
}

float func_00289620(FieldObject156D50* object)
{
    return 0.0f;
}

void func_00289630(void* object)
{
}

FieldClass156E90::FieldClass156E90()
{
    unk04 = 0;
    base14 = 0;
    unk18 = 0;
    unk1C = 0;
    base20 = 0;
    unk24 = 0;
}

void* func_002896A0(FieldClass156E90* object, s32 index)
{
    return object->base14 + index * 112;
}

void* func_002896C0(FieldClass156E90* object, s32 row, s32 column)
{
    return object->base20 + (row * (object->unk10 - 1) + column) * 0x40;
}

FieldBitset154E80* func_002896E0(FieldClass156E90* object)
{
    return object->unk1C;
}

s32 func_002896F0(FieldClass156E90* object)
{
    return object->unk0C;
}

s32 func_00289700(FieldClass156E90* object)
{
    return object->unk10;
}

u32 func_00289710(FieldClass156E90* object)
{
    return 1;
}

s32 func_00289720(FieldClass156E90* object)
{
    return object->base14 != 0;
}

/**
 * @brief Copy another grid's size and reallocate this grid to match.
 * @param object Grid to resize.
 * @param other Grid whose size is copied.
 */
void func_00289730(FieldClass156E90* object, const FieldClass156E90* other)
{
    object->unk0C = other->unk0C;
    object->unk10 = other->unk10;
    object->resize(object->unk0C, object->unk10);
}

/**
 * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
 * @param object Grid to resize.
 * @param rows Cell count.
 * @param columns Secondary elements per cell plus one.
 */
void func_00289770(FieldClass156E90* object, s32 rows, s32 columns)
{
    object->base14 = 0;
    object->base20 = 0;
    delete[] object->unk18;
    object->unk18 = new (0) FieldClass156E80[rows + 2];

    if (object->unk18 == 0)
    {
        return;
    }

    delete object->unk1C;

    if (g_field_allocation_heap != 0)
    {
        void* heap = resident_exchange_allocation_heap(g_field_allocation_heap);
        object->unk1C = new (0) FieldBitset154E80(rows);

        if (object->unk1C == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        if (object->unk1C->unk08 == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            delete object->unk1C;
            object->unk1C = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        resident_exchange_allocation_heap(heap);
    }
    else
    {
        object->unk1C = new (0) FieldBitset154E80(rows);

        if (object->unk1C == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            return;
        }

        if (object->unk1C->unk08 == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            delete object->unk1C;
            object->unk1C = 0;
            return;
        }
    }

    if (columns > 1)
    {
        delete[] object->unk24;
        object->unk24 = new (0) FieldClass154E60[rows * (columns - 1) + 2];

        if (object->unk24 == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            delete object->unk1C;
            object->unk1C = 0;
            return;
        }
    }
    else
    {
        delete[] object->unk24;
        object->unk24 = 0;
    }

    if (object->unk18 != 0)
    {
        object->base14 = (u8*)(object->unk18 + 1);
    }

    if (object->unk24 != 0)
    {
        object->base20 = (u8*)(object->unk24 + 1);
    }

    object->unk0C = rows;
    object->unk10 = columns;
    object->unk1C->clear();
}

FieldClass156E80::FieldClass156E80()
{
    unk60 = 15.0f;
    unk64 = 15.0f;
    unk6C_0 = 0;
    unk6C_1 = 0;
}

FieldClass156E80::~FieldClass156E80()
{
}

FieldClass156E90::~FieldClass156E90()
{
    delete[] unk18;
    delete unk1C;
    delete[] unk24;
}

float func_00289EB0(FieldClass156E90* object)
{
    return 1.0f;
}

/**
 * @brief Detach the object and add it to the resident release queue.
 * @param object Object to release.
 */
extern "C" void func_00289EC0(void* object)
{
    lib_object_detach_owner(object);
    resident_enqueue_object(g_resident_release_queues, object);
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0027E520", func_00289EF0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0027E520", func_00289FB0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0027E520", func_0028A030);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0027E520", func_0028A260);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0027E520", func_0028A410);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0027E520", func_0028A6C0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0027E520", func_0028A970);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0027E520", func_0028B0E0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0027E520", func_0028BA70);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0027E520", func_0028BCA0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0027E520", func_0028BD20);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0027E520", func_0028C8D0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0027E520", func_0028CA60);

/**
 * @brief Detach the object and add it to the resident release queue.
 * @param object Object to release.
 */
extern "C" void func_0028CCE0(void* object)
{
    lib_object_detach_owner(object);
    resident_enqueue_object(g_resident_release_queues, object);
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0027E520", func_0028CD10);

/** @brief Destroy the movie player. */
FieldClass156F90::~FieldClass156F90()
{
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0027E520", func_0028D270);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0027E520", func_0028D350);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0027E520", update__16FieldClass157040Fv);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0027E520", func_0028DF10);

FieldClass157040::FieldClass157040()
{
    unk28 = 0;
    unk20 = -1;
    unk30_1 = 0;
    unk30_0 = 0;
    unk30_2 = 1;
    unk30_4 = 0;
    unk30_5 = 0;
    stop_requested = 0;
    unk30_7 = 0;
    unk18 = 0;
    unk1c = 0;
}

s32 func_0028E090(void* object)
{
    return 4;
}

/** Partial FieldListObject subclass with vtable D_157020 in main data. */
class FieldClass157020 : public FieldListObject
{
public:
    /** @brief Destroy the object. */
    virtual ~FieldClass157020();
};

FieldClass157020::~FieldClass157020()
{
}

s32 func_0028E130(FieldObject157020* object)
{
    return 4;
}

FieldClass157040::~FieldClass157040()
{
}

s32 FieldClass157040::get_default_list_kind()
{
    return 2;
}

void FieldClass157040::func_001DDB30(void* arg)
{
    stop_requested = 1;
}
