#include "include_asm.h"
#include "overlays/1070-00/text_00234310.h"
#include "overlays/1070-00/text_002649B0.h"
#include "overlays/1067-00/particle_effects.h"
#include "overlays/1067-00/script_sound_commands.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/lib/heap_probe.h"
#include "sdk/main/libm_guess_0013F3E0.h"

extern void* __vt__16FieldClass16AB70;
extern u8 D_16CF78[];
extern u8 D_16D0B0[];
extern u8 D_1708B0[];

void func_4DC5C0(void);

extern FieldContextRef* D_001B64B0;

void func_00209330(void* object);

void func_002093C0(void* context, u32 value);

void func_00207050(void* object);

void func_00208F60(void* context, u32 value, u32 flags);

void func_00208FC0(void* context, u32 first, u32 second);

void func_0020A000(void* context, u32 first, u32 second);

void func_00205840(void* context, u32 value, u32 flags);

/** Partial callback interface with a method at offset 0x20. */
class FieldCallbackDispatch20
{
public:
    virtual void slot08();

    virtual void slot0c();

    virtual void slot10();

    virtual void slot14();

    virtual void slot18();

    virtual void slot1c();

    virtual void callback(void* value);
};

/** Partial receiver callback interface with a method at offset 0x58. */
class FieldCallbackDispatch58
{
public:
    virtual void slot08();

    virtual void slot0c();

    virtual void slot10();

    virtual void slot14();

    virtual void slot18();

    virtual void slot1c();

    virtual void slot20();

    virtual void slot24();

    virtual void slot28();

    virtual void slot2c();

    virtual void slot30();

    virtual void slot34();

    virtual void slot38();

    virtual void slot3c();

    virtual void slot40();

    virtual void slot44();

    virtual void slot48();

    virtual void slot4c();

    virtual void slot50();

    virtual void slot54();

    virtual void callback(u32 first, u32 second);
};

/** Partial receiver with a word cursor at offset 0x540. */
struct FieldWordCursor540
{
    u8 unk00[0x540];
    u32* cursor;
};

/** @brief Update the base, then place the target at this object's position. */
void FieldActorBurstEffect::update()
{
    FieldEffect::update();

    if (model_created)
    {
        FieldVec4A position = centre;
        position.w = 10000.0f;
        *reinterpret_cast<FieldVec4B*>(&image_model->bounding_sphere) = position;
        emit_step();
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_00264A20);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_00264AD0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_00264EF0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_00265080);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_002651D0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_00265240);

void FieldSharedCameraImage::release_reference()
{
    users--;

    if (users == 0)
    {
        if (image != 0)
        {
            lib_object_detach_owner(image);
            image->destroy();
            image = 0;
        }
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_00265470);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_002655C0);

void FieldSharedCameraImage::release_held_object()
{
    if (image != 0)
    {
        lib_object_detach_owner(image);
        image->destroy();
        image = 0;
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", __ct__22FieldSharedCameraImageFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_00265800);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_00265860);

/**
 * @brief Claim up to count grid cells at a position and give each a random grey colour, the strength and a random
 * scale.
 * @param position Position of the cells.
 * @param count Cells to claim.
 * @param strength Value stored on each claimed cell.
 */
void FieldParticleEffect::claim_grey_cells(const LibVector4* position, s32 count, float strength)
{
    for (s32 i = 0; i < count; i++)
    {
        LibCommonGridCell* cell;
        s32 index = 0;

        if (image_model->claim_cell(position, &cell, &index) != -1)
        {
            float shade = resident_random_range(0x80, 0xFF);
            reinterpret_cast<FieldVec4A&>(cell->color) = FieldVec4A(shade, shade, shade, 24.0f);
            static_cast<LibGridFadingCell*>(cell)->unk60 = strength;
            static_cast<LibGridFadingCell*>(cell)->unk64 = 0.01f * resident_random_range(50, 100);
        }
    }
}

void func_00265B90(FieldFlagAt20* object)
{
    func_00237FF0(object);

    if (object->unk20_2)
    {
        return;
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_00265BC0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_00265C70);

void func_00265D00(void* object)
{
    func_0026F6A0(object);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_00265D20);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_00266030);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_002660D0);

void func_002662C0(void* object)
{
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_002662D0);

void func_002668D0(FieldFlagAt20* object)
{
    func_00237FF0(object);

    if (object->unk20_2)
    {
        return;
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_00266900);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_002669B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_00266A40);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_00266E40);

void func_00267340(FieldFlagAt20* object)
{
    func_00237FF0(object);

    if (object->unk20_2)
    {
        return;
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_00267370);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_002673E0);

void func_00267470(void* destination, const void* source)
{
    *(unsigned __int128*)((u8*)destination + 0x210) =
        *(const unsigned __int128*)((const u8*)source + 0x210);
    func_4DC5C0();
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_00267490);

s32 func_00267510(void* object)
{
    return 3;
}

void func_00267520(void* object)
{
    *(u32*)((u8*)object + 0x28) = 0;
}

float func_00267530(void* object)
{
    return 2500.0f;
}

s32 func_00267550(void* object)
{
    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_00267560);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_002675C0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_00267630);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_00267690);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_00267770);

s32 func_002677E0(void* object)
{
    return 3;
}

void func_002677F0(void* object)
{
    *(u32*)((u8*)object + 0x28) = 0;
}

float func_00267800(void* object)
{
    return 2500.0f;
}

s32 func_00267820(void* object)
{
    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_00267830);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_00267890);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_002678F0);

s32 func_002679D0(void* object)
{
    return 4;
}

void FieldSharedCameraImage::reset_image()
{
    if (image != 0)
    {
        lib_object_detach_owner(image);
        image->destroy();
        image = 0;
    }

    users = 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_00267A40);

s32 func_00267AB0(void* object)
{
    return 3;
}

void func_00267AC0(void* object)
{
    *(u32*)((u8*)object + 0x28) = 0;
}

float func_00267AD0(void* object)
{
    return 2500.0f;
}

s32 func_00267AF0(void* object)
{
    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_00267B00);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_00267B60);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_00267C20);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_00267D20);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_00267D90);

void func_00267DF0(void* object)
{
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_00267E00);

s32 func_00267E80(void* object)
{
    return 3;
}

void func_00267E90(void* object)
{
    *(u32*)((u8*)object + 0x28) = 0;
}

float func_00267EA0(void* object)
{
    return 2500.0f;
}

s32 func_00267EC0(void* object)
{
    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_00267ED0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_00267F30);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_00267FA0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_002680A0);

s32 func_00268110(void* object)
{
    return 3;
}

void func_00268120(void* object)
{
    *(u32*)((u8*)object + 0x28) = 0;
}

float func_00268130(void* object)
{
    return 2500.0f;
}

s32 func_00268150(void* object)
{
    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_00268160);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_002681C0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_002682B0);

void func_002688F0(FieldSourceFlag34* object, const u8* source, u32 value)
{
    object->source = source;
    object->unk30 = value;

    if (*object->source == 1)
    {
        object->unk34 = 1;
    }
    else
    {
        object->unk34 = 0;
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_00268930);

void func_00268F70(FieldSourceFlag34* object, const u8* source, u32 value)
{
    object->source = source;
    object->unk30 = value;

    if (*object->source == 1)
    {
        object->unk34 = 1;
    }
    else
    {
        object->unk34 = 0;
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_00268FB0);

void func_002695F0(FieldSourceFlag34* object, const u8* source, u32 value)
{
    object->source = source;
    object->unk30 = value;

    if (*object->source == 1)
    {
        object->unk34 = 1;
    }
    else
    {
        object->unk34 = 0;
    }
}

s32 func_00269630(void* object)
{
    return 0;
}

void func_00269640(void* object)
{
}

float func_00269650(void* object)
{
    return 100.0f;
}

void func_00269660(void* object)
{
}

void func_00269670(void* object)
{
}

void func_00269680(void* object)
{
}

void func_00269690(void* object)
{
}

void func_002696A0(void* object)
{
}

void func_002696B0(void* object)
{
}

s32 func_002696C0(void* object)
{
    return 0;
}

void func_002696D0(void* object)
{
}

void func_002696E0(void* object)
{
}

void func_002696F0(void* object)
{
}

s32 func_00269700(void* object)
{
    return 0;
}

void func_00269710(void* object)
{
}

void func_00269720(void* object)
{
}

void func_00269730(void* object)
{
}

void func_00269740(void* object)
{
}

void func_00269750(void* object)
{
}

s32 func_00269760(void* object)
{
    return 0;
}

void func_00269770(void* object)
{
}

s32 func_00269780(void* object)
{
    return 0;
}

void func_00269790(void* object)
{
}

float func_002697A0(void* object)
{
    return 0.0f;
}

void func_002697B0(void* object)
{
}

void func_002697C0(void* object)
{
}

s32 func_002697D0(void* object)
{
    return 0;
}

void func_002697E0(void* object)
{
}

s32 func_002697F0(void* object)
{
    return 0;
}

void func_00269800(void* object)
{
}

float func_00269810(void* object)
{
    return 0.0f;
}

void func_00269820(void* object)
{
}

s32 func_00269830(void* object)
{
    return 0;
}

void func_00269840(void* object)
{
}

float func_00269850(void* object)
{
    return 100.0f;
}

void func_00269860(void* object)
{
}

void func_00269870(void* object)
{
}

void func_00269880(void* object)
{
}

void func_00269890(void* object)
{
}

void func_002698A0(void* object)
{
}

void func_002698B0(void* object)
{
}

s32 func_002698C0(void* object)
{
    return 0;
}

void func_002698D0(void* object)
{
}

void func_002698E0(void* object)
{
}

void func_002698F0(void* object)
{
}

s32 func_00269900(void* object)
{
    return 0;
}

void func_00269910(void* object)
{
}

void func_00269920(void* object)
{
}

void func_00269930(void* object)
{
}

void func_00269940(void* object)
{
}

void func_00269950(void* object)
{
}

s32 func_00269960(void* object)
{
    return 0;
}

void func_00269970(void* object)
{
}

s32 func_00269980(void* object)
{
    return 0;
}

void func_00269990(void* object)
{
}

float func_002699A0(void* object)
{
    return 0.0f;
}

void func_002699B0(void* object)
{
}

void func_002699C0(void* object)
{
}

s32 func_002699D0(void* object)
{
    return 0;
}

void func_002699E0(void* object)
{
}

s32 func_002699F0(void* object)
{
    return 0;
}

void func_00269A00(void* object)
{
}

float func_00269A10(void* object)
{
    return 0.0f;
}

void func_00269A20(void* object)
{
}

s32 func_00269A30(void* object)
{
    return 0;
}

void func_00269A40(void* object)
{
}

float func_00269A50(void* object)
{
    return 100.0f;
}

void func_00269A60(void* object)
{
}

void func_00269A70(void* object)
{
}

void func_00269A80(void* object)
{
}

void func_00269A90(void* object)
{
}

void func_00269AA0(void* object)
{
}

void func_00269AB0(void* object)
{
}

s32 func_00269AC0(void* object)
{
    return 0;
}

void func_00269AD0(void* object)
{
}

void func_00269AE0(void* object)
{
}

void func_00269AF0(void* object)
{
}

s32 func_00269B00(void* object)
{
    return 0;
}

void func_00269B10(void* object)
{
}

void func_00269B20(void* object)
{
}

void func_00269B30(void* object)
{
}

void func_00269B40(void* object)
{
}

void func_00269B50(void* object)
{
}

s32 func_00269B60(void* object)
{
    return 0;
}

void func_00269B70(void* object)
{
}

s32 func_00269B80(void* object)
{
    return 0;
}

void func_00269B90(void* object)
{
}

float func_00269BA0(void* object)
{
    return 0.0f;
}

void func_00269BB0(void* object)
{
}

void func_00269BC0(void* object)
{
}

s32 func_00269BD0(void* object)
{
    return 0;
}

void func_00269BE0(void* object)
{
}

s32 func_00269BF0(void* object)
{
    return 0;
}

void func_00269C00(void* object)
{
}

float func_00269C10(void* object)
{
    return 0.0f;
}

void func_00269C20(void* object)
{
}

s32 func_00269C30(void* object)
{
    return 0;
}

void func_00269C40(void* object)
{
}

float func_00269C50(void* object)
{
    return 100.0f;
}

void func_00269C60(void* object)
{
}

void func_00269C70(void* object)
{
}

void func_00269C80(void* object)
{
}

void func_00269C90(void* object)
{
}

void func_00269CA0(void* object)
{
}

void func_00269CB0(void* object)
{
}

s32 func_00269CC0(void* object)
{
    return 0;
}

void func_00269CD0(void* object)
{
}

void func_00269CE0(void* object)
{
}

void func_00269CF0(void* object)
{
}

s32 func_00269D00(void* object)
{
    return 0;
}

void func_00269D10(void* object)
{
}

void func_00269D20(void* object)
{
}

void func_00269D30(void* object)
{
}

void func_00269D40(void* object)
{
}

void func_00269D50(void* object)
{
}

s32 func_00269D60(void* object)
{
    return 0;
}

void func_00269D70(void* object)
{
}

s32 func_00269D80(void* object)
{
    return 0;
}

void func_00269D90(void* object)
{
}

float func_00269DA0(void* object)
{
    return 0.0f;
}

void func_00269DB0(void* object)
{
}

void func_00269DC0(void* object)
{
}

s32 func_00269DD0(void* object)
{
    return 0;
}

void func_00269DE0(void* object)
{
}

s32 func_00269DF0(void* object)
{
    return 0;
}

void func_00269E00(void* object)
{
}

float func_00269E10(void* object)
{
    return 0.0f;
}

void func_00269E20(void* object)
{
}

s32 func_00269E30(void* object)
{
    return 0;
}

void func_00269E40(void* object)
{
}

float func_00269E50(void* object)
{
    return 100.0f;
}

void func_00269E60(void* object)
{
}

void func_00269E70(void* object)
{
}

void func_00269E80(void* object)
{
}

void func_00269E90(void* object)
{
}

void func_00269EA0(void* object)
{
}

void func_00269EB0(void* object)
{
}

s32 func_00269EC0(void* object)
{
    return 0;
}

void func_00269ED0(void* object)
{
}

void func_00269EE0(void* object)
{
}

void func_00269EF0(void* object)
{
}

s32 func_00269F00(void* object)
{
    return 0;
}

void func_00269F10(void* object)
{
}

void func_00269F20(void* object)
{
}

void func_00269F30(void* object)
{
}

void func_00269F40(void* object)
{
}

void func_00269F50(void* object)
{
}

s32 func_00269F60(void* object)
{
    return 0;
}

void func_00269F70(void* object)
{
}

s32 func_00269F80(void* object)
{
    return 0;
}

void func_00269F90(void* object)
{
}

float func_00269FA0(void* object)
{
    return 0.0f;
}

void func_00269FB0(void* object)
{
}

void func_00269FC0(void* object)
{
}

s32 func_00269FD0(void* object)
{
    return 0;
}

void func_00269FE0(void* object)
{
}

s32 func_00269FF0(void* object)
{
    return 0;
}

void func_0026A000(void* object)
{
}

float func_0026A010(void* object)
{
    return 0.0f;
}

void func_0026A020(void* object)
{
}

s32 func_0026A030(void* object)
{
    return 0;
}

void func_0026A040(void* object)
{
}

float func_0026A050(void* object)
{
    return 100.0f;
}

void func_0026A060(void* object)
{
}

void func_0026A070(void* object)
{
}

void func_0026A080(void* object)
{
}

void func_0026A090(void* object)
{
}

void func_0026A0A0(void* object)
{
}

void func_0026A0B0(void* object)
{
}

s32 func_0026A0C0(void* object)
{
    return 0;
}

void func_0026A0D0(void* object)
{
}

void func_0026A0E0(void* object)
{
}

void func_0026A0F0(void* object)
{
}

s32 func_0026A100(void* object)
{
    return 0;
}

void func_0026A110(void* object)
{
}

void func_0026A120(void* object)
{
}

void func_0026A130(void* object)
{
}

void func_0026A140(void* object)
{
}

void func_0026A150(void* object)
{
}

s32 func_0026A160(void* object)
{
    return 0;
}

void func_0026A170(void* object)
{
}

s32 func_0026A180(void* object)
{
    return 0;
}

void func_0026A190(void* object)
{
}

float func_0026A1A0(void* object)
{
    return 0.0f;
}

void func_0026A1B0(void* object)
{
}

void func_0026A1C0(void* object)
{
}

s32 func_0026A1D0(void* object)
{
    return 0;
}

void func_0026A1E0(void* object)
{
}

s32 func_0026A1F0(void* object)
{
    return 0;
}

void func_0026A200(void* object)
{
}

float func_0026A210(void* object)
{
    return 0.0f;
}

void func_0026A220(void* object)
{
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_0026A230);

void* func_0026A290(const void* object, u32 index)
{
    const u32* table = (const u32*)((const u8*)object + 0x14);
    return (void*)(*table + (index << 7));
}

FieldTableEntry40* func_0026A2A0(const FieldIndexedRows40* object, s32 index, s32 entry_index)
{
    return &object->table[index * (object->unk10 - 1) + entry_index];
}

u32 func_0026A2C0(const void* object)
{
    return *(const u32*)((const u8*)object + 0x1C);
}

u32 func_0026A2D0(const void* object)
{
    return *(const u32*)((const u8*)object + 0xC);
}

u32 func_0026A2E0(const void* object)
{
    return *(const u32*)((const u8*)object + 0x10);
}

s32 func_0026A2F0(void* object)
{
    return 32;
}

s32 func_0026A300(const void* object)
{
    const u32* value = (const u32*)((const u8*)object + 0x14);
    return *value != 0;
}

/**
 * @brief Copy two words to the receiver, then pass them to its callback.
 * @param object Receiver with words at offsets 0x0C and 0x10.
 * @param source Source of the words to copy.
 */
void func_0026A310(void* object, const void* source)
{
    u32* destinationWords = (u32*)object;
    const u32* sourceWords = (const u32*)source;
    destinationWords[3] = sourceWords[3];
    destinationWords[4] = sourceWords[4];
    ((FieldCallbackDispatch58*)object)->callback(destinationWords[3], destinationWords[4]);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_0026A350);

void* func_0026A3B0(const void* object, u32 index)
{
    const u32* table = (const u32*)((const u8*)object + 0x14);
    return (void*)(*table + (index * 5 << 4));
}

FieldTableEntry40* func_0026A3D0(const FieldIndexedRows40* object, s32 index, s32 entry_index)
{
    return &object->table[index * (object->unk10 - 1) + entry_index];
}

u32 func_0026A3F0(const void* object)
{
    return *(const u32*)((const u8*)object + 0x1C);
}

u32 func_0026A400(const void* object)
{
    return *(const u32*)((const u8*)object + 0xC);
}

u32 func_0026A410(const void* object)
{
    return *(const u32*)((const u8*)object + 0x10);
}

s32 func_0026A420(void* object)
{
    return 1;
}

s32 func_0026A430(const void* object)
{
    const u32* value = (const u32*)((const u8*)object + 0x14);
    return *value != 0;
}

void func_0026A440(void* object, const void* source)
{
    u32* destinationWords = (u32*)object;
    const u32* sourceWords = (const u32*)source;
    destinationWords[3] = sourceWords[3];
    destinationWords[4] = sourceWords[4];
    ((FieldCallbackDispatch58*)object)->callback(destinationWords[3], destinationWords[4]);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_0026A480);

void* func_0026A4E0(const void* object, u32 index)
{
    const u32* table = (const u32*)((const u8*)object + 0x14);
    return (void*)(*table + (index * 7 << 4));
}

FieldTableEntry40* func_0026A500(const FieldIndexedRows40* object, s32 index, s32 entry_index)
{
    return &object->table[index * (object->unk10 - 1) + entry_index];
}

u32 func_0026A520(const void* object)
{
    return *(const u32*)((const u8*)object + 0x1C);
}

u32 func_0026A530(const void* object)
{
    return *(const u32*)((const u8*)object + 0xC);
}

u32 func_0026A540(const void* object)
{
    return *(const u32*)((const u8*)object + 0x10);
}

s32 func_0026A550(void* object)
{
    return 32;
}

s32 func_0026A560(const void* object)
{
    const u32* value = (const u32*)((const u8*)object + 0x14);
    return *value != 0;
}

void func_0026A570(void* object, const void* source)
{
    u32* destinationWords = (u32*)object;
    const u32* sourceWords = (const u32*)source;
    destinationWords[3] = sourceWords[3];
    destinationWords[4] = sourceWords[4];
    ((FieldCallbackDispatch58*)object)->callback(destinationWords[3], destinationWords[4]);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_0026A5B0);

void* func_0026A610(const void* object, u32 index)
{
    const u32* table = (const u32*)((const u8*)object + 0x14);
    return (void*)(*table + (index << 7));
}

FieldTableEntry40* func_0026A620(const FieldIndexedRows40* object, s32 index, s32 entry_index)
{
    return &object->table[index * (object->unk10 - 1) + entry_index];
}

u32 func_0026A640(const void* object)
{
    return *(const u32*)((const u8*)object + 0x1C);
}

u32 func_0026A650(const void* object)
{
    return *(const u32*)((const u8*)object + 0xC);
}

u32 func_0026A660(const void* object)
{
    return *(const u32*)((const u8*)object + 0x10);
}

s32 func_0026A670(void* object)
{
    return 32;
}

s32 func_0026A680(const void* object)
{
    const u32* value = (const u32*)((const u8*)object + 0x14);
    return *value != 0;
}

void func_0026A690(void* object, const void* source)
{
    u32* destinationWords = (u32*)object;
    const u32* sourceWords = (const u32*)source;
    destinationWords[3] = sourceWords[3];
    destinationWords[4] = sourceWords[4];
    ((FieldCallbackDispatch58*)object)->callback(destinationWords[3], destinationWords[4]);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_0026A6D0);

void* func_0026A730(const void* object, u32 index)
{
    const u32* table = (const u32*)((const u8*)object + 0x14);
    return (void*)(*table + (index * 3 << 5));
}

FieldTableEntry40* func_0026A750(const FieldIndexedRows40* object, s32 index, s32 entry_index)
{
    return &object->table[index * (object->unk10 - 1) + entry_index];
}

u32 func_0026A770(const void* object)
{
    return *(const u32*)((const u8*)object + 0x1C);
}

u32 func_0026A780(const void* object)
{
    return *(const u32*)((const u8*)object + 0xC);
}

u32 func_0026A790(const void* object)
{
    return *(const u32*)((const u8*)object + 0x10);
}

s32 func_0026A7A0(void* object)
{
    return 1;
}

s32 func_0026A7B0(const void* object)
{
    const u32* value = (const u32*)((const u8*)object + 0x14);
    return *value != 0;
}

void func_0026A7C0(void* object, const void* source)
{
    u32* destinationWords = (u32*)object;
    const u32* sourceWords = (const u32*)source;
    destinationWords[3] = sourceWords[3];
    destinationWords[4] = sourceWords[4];
    ((FieldCallbackDispatch58*)object)->callback(destinationWords[3], destinationWords[4]);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_0026A800);

void* func_0026A860(const void* object, u32 index)
{
    const u32* table = (const u32*)((const u8*)object + 0x14);
    return (void*)(*table + (index << 7));
}

FieldTableEntry40* func_0026A870(const FieldIndexedRows40* object, s32 index, s32 entry_index)
{
    return &object->table[index * (object->unk10 - 1) + entry_index];
}

u32 func_0026A890(const void* object)
{
    return *(const u32*)((const u8*)object + 0x1C);
}

u32 func_0026A8A0(const void* object)
{
    return *(const u32*)((const u8*)object + 0xC);
}

u32 func_0026A8B0(const void* object)
{
    return *(const u32*)((const u8*)object + 0x10);
}

s32 func_0026A8C0(void* object)
{
    return 32;
}

s32 func_0026A8D0(const void* object)
{
    const u32* value = (const u32*)((const u8*)object + 0x14);
    return *value != 0;
}

void func_0026A8E0(void* object, const void* source)
{
    u32* destinationWords = (u32*)object;
    const u32* sourceWords = (const u32*)source;
    destinationWords[3] = sourceWords[3];
    destinationWords[4] = sourceWords[4];
    ((FieldCallbackDispatch58*)object)->callback(destinationWords[3], destinationWords[4]);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_0026A920);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", __ct__18FieldSparkParticleFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_0026AED0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_0026AF50);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_0026B030);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", __ct__19FieldDebrisParticleFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_0026B620);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_0026B6A0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_0026B780);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", __ct__18FieldSmokeParticleFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_0026BD20);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_0026BDA0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_0026BE80);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", __ct__17FieldDustParticleFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_0026C440);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_0026C4C0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_0026C5A0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", __ct__18FieldTrailParticleFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_0026CB70);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_0026CBF0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_0026CCD0);

void* func_0026D230(void* receiver)
{
    *(void**)receiver = &__vt__16FieldClass16AB70;
    *(void**)receiver = D_16CF78;
    *(void**)receiver = D_16D0B0;
    *(void**)receiver = D_1708B0;
    return receiver;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_0026D270);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_0026D2F0);

float func_0026D3D0(void* object)
{
    return 1.0f;
}

float func_0026D3E0(void* object)
{
    return 1.0f;
}

float func_0026D3F0(void* object)
{
    return 1.0f;
}

float func_0026D400(void* object)
{
    return 1.0f;
}

float func_0026D410(void* object)
{
    return 1.0f;
}

float func_0026D420(void* object)
{
    return 1.0f;
}

/**
 * @brief Advance the receiver's word cursor and pass two values to the helper.
 * @param object Receiver containing the cursor at offset 0x540.
 * @return One after the helper call.
 */
s32 func_0026D430(void* object)
{
    FieldWordCursor540* state = (FieldWordCursor540*)object;
    u32* cursor = state->cursor;
    state->cursor = cursor + 1;
    u32 first = cursor[0];
    u32 second = state->cursor[0];
    func_00208FC0(D_001B64B0->context->unk58, first, second);
    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_0026D470);

/**
 * @brief Pass the receiver's source word and shared context to its helper.
 * @param object Receiver with a pointer to the source word at offset 0x540.
 * @return One after the helper call.
 */
s32 func_0026D500(void* object)
{
    u32 value = **(u32**)((u8*)object + 0x540);
    func_00208F60(D_001B64B0->context->unk58, value, 0);
    return 1;
}

s32 func_0026D540(void)
{
    func_00209330(D_001B64B0->context->unk58);
    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_0026D570);

/**
 * @brief Pass the receiver's first source word and shared context to the helper.
 * @param object Receiver with the source pointer at offset 0x540.
 * @return One after the helper call.
 */
s32 func_0026D5C0(void* object)
{
    const u32* values = ((FieldWordSource540*)object)->unk540;
    func_002093C0(D_001B64B0->context->unk58, values[0]);
    return 1;
}

s32 func_0026D5F0(void* object)
{
    return 1;
}

/**
 * @brief Advance the receiver's word cursor and pass its value to shared state.
 * @param object Receiver containing the cursor at offset 0x540.
 * @return One after the helper call.
 */
s32 func_0026D600(void* object)
{
    FieldWordCursor540* state = (FieldWordCursor540*)object;
    u32* cursor = state->cursor;
    state->cursor = cursor + 1;
    FieldContextRef* contextRef = D_001B64B0;
    u32 value = cursor[0];
    FieldContext* context = contextRef->context;
    void* target = *(void**)((u8*)context + 0x34);
    func_00205840(target, value, 3);
    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_0026D640);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_0026D740);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_0026D820);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_0026D940);

s32 func_0026D9B0(void* object)
{
    return 1;
}

s32 func_0026D9C0(void* object)
{
    return 1;
}

s32 func_0026D9D0(void* object)
{
    return 1;
}

/**
 * @brief Advance the receiver cursor four times and pass five words to shared state.
 * @param object Receiver containing the word cursor at offset 0x540.
 * @return One after the helper call.
 */
s32 func_0026D9E0(void* object)
{
    FieldWordCursor540* state = (FieldWordCursor540*)object;
    u32* cursor = state->cursor;
    state->cursor = cursor + 1;
    u32 key = cursor[0];
    cursor = state->cursor;
    state->cursor = cursor + 1;
    u32 value38 = cursor[0];
    cursor = state->cursor;
    state->cursor = cursor + 1;
    u32 value44 = cursor[0];
    cursor = state->cursor;
    state->cursor = cursor + 1;
    u32 value3c = cursor[0];
    func_00209FA0(D_001B64B0->context->unk58, key, value38, value44, value3c,
                  state->cursor[0]);
    return 1;
}

/**
 * @brief Advance the receiver's word cursor and update shared context.
 * @param object Receiver containing the cursor at offset 0x540.
 * @return One after the helper call.
 */
s32 func_0026DA50(void* object)
{
    FieldWordCursor540* state = (FieldWordCursor540*)object;
    u32* cursor = state->cursor;
    state->cursor = cursor + 1;
    u32 first = cursor[0];
    u32 second = state->cursor[0];
    func_0020A000(D_001B64B0->context->unk58, first, second);
    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_0026DA90);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_0026DCD0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_0026DF10);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_0026E0B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_0026E200);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_0026E4B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_0026E530);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_0026E580);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_0026E600);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_0026E690);

s32 func_0026E770(void* object)
{
    return 3;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_0026E780);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_0026E810);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_0026E8E0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_0026EBF0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", __ct__15FieldDiscNoticeFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_0026F3E0);

s32 func_0026F460(void* object)
{
    return 3;
}

void func_0026F470(void* object)
{
    *(u32*)((u8*)object + 0x28) = 0;
}

float func_0026F480(void* object)
{
    return 2500.0f;
}

s32 func_0026F4A0(void* object)
{
    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_0026F4B0);

void func_0026F690(void* object)
{
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", update__20FieldSparkEffectBaseFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_0026F6F0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_0026F7A0);

/**
 * @brief Combine the actor's motion set with the halfword and word key fragments.
 * @return The combined packed key.
 */
u32 FieldMotionKeyCallback::animation_key()
{
    return (move_state << 19) | (((u32)*next_table << 16) | actor->motion_set);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_0026F840);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_0026F8E0);

void func_0026FB50(FieldKeyedFloatOwner3A0* object)
{
    object->unk3a4 = 0.0f;

    if (object->unk3a0 != 0)
    {
        u32 flags = object->unk3bb_2 ? 0x20 : 0;
        func_00263B20(object->unk3a0, object->unk3ac | (flags << 16), 4, 0.0f, 0.0f, 0.0f, 1.0f, -1.0f);
        FieldKeyedFloatState98* state = object->unk3a0;
        state->unk94 = -1;
        state->unk88 = 0;
        object->unk3a0->unkb4 |= 0x100;
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_0026FBF0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_0026FEB0);

FieldCopyValue14* func_00270000(FieldCopyValue14* destination, const FieldCopyValue14* source)
{
    destination->unk04 = source->unk04;
    destination->unk08 = source->unk08;
    destination->unk0c = source->unk0c;
    destination->unk0e = source->unk0e;
    destination->unk0f = source->unk0f;
    destination->unk10 = source->unk10;
    return destination;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_00270040);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_00270300);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_00270360);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_00270400);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_00270D70);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", __dt__18FieldAnimatedActorFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_00270F50);

/**
 * @brief Run the base reload, then mark the actor started with its reload state cleared.
 * @return Zero when the base reload fails, otherwise one.
 */
s32 FieldAnimatedActor::reload()
{
    if (!FieldActor::reload())
    {
        return 0;
    }

    motions_pending = 1;
    next_load_index = 0;
    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_00271230);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_002712E0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_00271420);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_002714A0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_00271550);

/** Partial callback interface with a two-argument method at vtable offset 0x64. */
class FieldCallbackDispatch64TwoArgs
{
public:
    virtual void slot08();

    virtual void slot0c();

    virtual void slot10();

    virtual void slot14();

    virtual void slot18();

    virtual void slot1c();

    virtual void slot20();

    virtual void slot24();

    virtual void slot28();

    virtual void slot2c();

    virtual void slot30();

    virtual void slot34();

    virtual void slot38();

    virtual void slot3c();

    virtual void slot40();

    virtual void slot44();

    virtual void slot48();

    virtual void slot4c();

    virtual void slot50();

    virtual void slot54();

    virtual void slot58();

    virtual void slot5c();

    virtual void slot60();

    virtual void dispatch(void* object, u32 value);
};

/** Partial shared context containing this callback at offset 0x38. */
struct FieldCallbackContext38TwoArgs
{
    u8 unk00[0x38];
    FieldCallbackDispatch64TwoArgs* callback;
};

/** Receiver values forwarded by func_00271940. */
struct FieldCallbackInput71940
{
    u8 unk00[0x70];
    u32 index;
    u8 unk74[0x18C];
    void* object;
};

/**
 * @brief Dispatch receiver fields through the shared callback.
 * @param object Receiver containing the callback arguments.
 */
void func_00271940(const FieldCallbackInput71940* object)
{
    FieldCallbackContext38TwoArgs* context =
        (FieldCallbackContext38TwoArgs*)D_001B64B0->context;
    context->callback->dispatch(object->object,
                                (object->index << 16) | 0x204);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_00271980);

/**
 * @brief Pass the receiver's value at offset 0x74 to its callback at 0x20.
 * @param object Receiver with the callback value at offset 0x74.
 */
void func_002719E0(void* object)
{
    ((FieldCallbackDispatch20*)object)->callback(*(void**)((u8*)object + 0x74));
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_00271A10);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_00271B50);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_00271BD0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_00271C90);

/**
 * @brief Return the receiver's heading.
 * @return Heading in radians, from its rotation applied to the x axis.
 */
float FieldActor::get_heading()
{
    LibMatrix44Value matrix;

    vu0_start_microprogram_720_vf5(&rotation);
    matrix_row_vector(matrix, 3).x = 0.0f;
    matrix_row_vector(matrix, 3).y = 0.0f;
    matrix_row_vector(matrix, 3).z = 0.0f;
    matrix_row_vector(matrix, 3).w = 1.0f;
    vu0_wait_microprogram();
    vu0_store_rows_vf8_vf10(&matrix);
    FieldVec4B forward(1.0f, 0.0f, 0.0f, 1.0f);
    lib_transform_vector(&matrix, &forward, &forward);
    return atan2f(forward.z, forward.x);
}

/**
 * @brief Copy the position, drop it to the ground unless held, then reset the cached position and motion.
 * @param value Vector to copy, or null to keep the current one.
 */
void FieldActor::set_position(const FieldVec4A* value)
{
    if (value)
    {
        position = *value;
    }

    if (!has_actor_flags(0x202))
    {
        position.y = query_ground_height();
    }

    previous_position = position;
    displacement = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    correction = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_00271E60);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_00271F80);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_00272060);

/**
 * @brief Turn the actor to face a direction, optionally interpolating it.
 * @param vector Direction to face.
 * @param duration Interpolation duration; zero updates immediately.
 */
void FieldActor::face_direction(const FieldVec4B* vector, float duration)
{
    FieldVec4A direction = *reinterpret_cast<const FieldVec4A*>(vector);
    FieldVec4A angles;
    direction.w = 1.0f;

    if (has_actor_flags(0x2) && has_actor_flags(0x800000))
    {
        direction.y = 0.0f;
    }

    float z_angle = vector->w;
    angles.x = 0.0f;
    angles.y = 0.0f;
    angles.z = 0.0f;
    angles.w = 1.0f;
    lib_direction_angles_xz(reinterpret_cast<LibVector4*>(&angles), reinterpret_cast<LibVector4*>(&direction), z_angle);
    lib_quaternion_from_euler(reinterpret_cast<FieldVec4B*>(&turn_target), &angles.x);
    facing = *reinterpret_cast<const FieldVec4A*>(vector);

    if (duration == 0.0f)
    {
        turn_duration = 0.0f;
        rotation = turn_target;
        set_physics_delay(this, 2.0f);
    }
    else
    {
        turn_start = rotation;
        turn_duration = duration * turn_duration_scale;
        turn_time = 0.0f;
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_002721B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_00272260);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_00272630);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_00273620);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_002736C0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_00273750);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", __ct__10FieldActorFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_002739B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_00273A10);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_00273A70);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_00273B00);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_00273B90);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_00273C80);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_00273D20);

void func_00273E80(FieldVectorAssignmentState300* object)
{
    object->target->value = object->value;
}

void func_00273EA0(FieldFloatTransition330* object, float value, float duration)
{
    if (duration == 0.0f)
    {
        object->unk330 = value;
    }
    else
    {
        object->unk33c = value;
        object->unk338 = duration;
        object->unk334 = (value - object->unk330) / duration;
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_00273EE0);

/**
 * @brief Copy the receiver's float into its optional vector target and refresh it.
 * @param object Receiver with a target pointer at offset 0x300 and a float at 0x330.
 */
void func_00273FB0(void* object)
{
    FieldVectorAssignmentState300* state = (FieldVectorAssignmentState300*)object;

    if (state->target != 0)
    {
        *(float*)((u8*)state->target + 0x22C) = *(float*)((u8*)object + 0x330);
    }

    func_00207050(object);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_00273FF0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_002740D0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_002746B0);

s32 func_00274720(void* object)
{
    return 3;
}

void func_00274730(void* object)
{
    *(u32*)((u8*)object + 0x28) = 0;
}

float func_00274740(void* object)
{
    return 2500.0f;
}

s32 func_00274760(void* object)
{
    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_00274770);
