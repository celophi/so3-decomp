#include "include_asm.h"
#include "overlays/1067-00/text_0024DE80.h"
#include "overlays/1067-00/text_001DD3C0.h"
#include "overlays/lib/render_channels.h"
#include "overlays/lib/disc_effects.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/lib/panel.h"
#include "main/resident_data.h"
#include "overlays/1067-00/text_0021FB80.h"
#include "overlays/1067-00/field_packet.h"
#include "overlays/lib/model_base.h"
#include "overlays/lib/transitions.h"

/** Image file the overlay draws from: the texture key sits 0x24 bytes in. */
typedef struct FieldValues24
{
    u8 pad[0x24];
    u32 first;
    u32 second;
} FieldValues24;

/** Packet batch drawn from one image file, with its completion callback at 0x90 (0x13E0 bytes). */
class FieldClass153730 : public LibClass172000, public FieldClass1DD400
{
public:
    FieldClass153730();

    /** @brief Free the buffer and the packet buffer. */
    virtual ~FieldClass153730();

    /**
     * @brief Report this object's default list kind.
     * @return Always 3.
     */
    virtual s32 get_default_list_kind();

    virtual void destroy();

    virtual void update();

    virtual void render();

    /** @brief Draw in bucket 9. */
    virtual void set_default_draw_bucket();

    virtual void build_packet(const void* matrix, void* context);

    /**
     * @brief Release the image's texture and finish the packet.
     * @param argument Unused.
     */
    virtual void func_001DDB30(void* argument);

    u8 unk94[0x84];
    u8* unk118;
    FieldValues24* values;
    FieldClass1525F0* packet;
    u8 unk124[0x12BC];
};

/** Completion receiver with vtable D_153720 in main data and a request flag. */
class FieldClass153720 : public FieldClass1DD400
{
public:
    /** @brief Start with the request flag clear. */
    FieldClass153720();

    /**
     * @brief Flag the request.
     * @param argument Unused.
     */
    virtual void func_001DDB30(void* argument);

    u8 requested : 1;
    u8 unk04_1 : 7;
};




INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0024DE80", func_0024DE80);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0024DE80", func_0024DF50);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0024DE80", func_0024E2B0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0024DE80", func_0024E310);

FieldClass1535B0::~FieldClass1535B0()
{
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0024DE80", __ct__16FieldClass1535B0Fv);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0024DE80", func_0024E530);

void func_0024E610(void* object)
{
}

void func_0024E620(void* object)
{
}

void func_0024E630(void* object)
{
}

void func_0024E640(void* object)
{
}

void func_0024E650(void* object)
{
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0024DE80", func_0024E660);

extern "C" void func_0024E720(void* object, const void* matrix, void* context)
{
    ((LibCallbackTransform*)((u8*)object + 0x20))->LibCallbackTransform::build_packet(matrix, context);
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0024DE80", func_0024E740);

/** Partial state object with a flag halfword. */
struct FieldFlags24E830
{
    u8 unk00[0x14];
    u16 flags;
};

/** Partial field target with its owned container, child and effect handle. */
struct FieldOwner24E860
{
    u8 unk00[0x11C];
    FieldFlags24E830* unk11c;
    u8 unk120[0xC];
    LibContainer* unk12c;
    FieldListObject* child;
    u32 unk134;
    u8 unk138[0x10D4];
    s32 unk120c;
    u32 unk1210;
    u8 unk1214[4];
    s32 unk1218;
};

/**
 * @brief Release the target's container and effect handle and set its state to five.
 * @param owner Target receiver.
 */
extern "C" void func_0024E7C0(FieldOwner24E860* owner)
{
    owner->child = 0;
    owner->unk134 = 0;

    if (owner->unk12c != 0)
    {
        owner->unk12c->destroy();
        owner->unk12c = 0;
    }

    if (owner->unk120c >= 0)
    {
        lib_release_resource_slot(g_field_runtime, owner->unk120c);
    }

    owner->unk120c = -1;
    owner->unk1218 = 5;
}

/**
 * @brief Test the first flag of the target's state object.
 * @param owner Target receiver.
 * @return One when the state object exists and its first flag is set.
 */
extern "C" s32 func_0024E830(FieldOwner24E860* owner)
{
    FieldFlags24E830* state = owner->unk11c;

    if (state == 0)
    {
        return 0;
    }

    if (state->flags & 1)
    {
        return 1;
    }

    return 0;
}

void func_0024E860(FieldOwner24E860* owner, u32 value)
{
    if (owner->child != 0)
    {
        owner->child->func_001DD7B0();
        owner->child = 0;
    }

    owner->unk1210 = value;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0024DE80", func_0024E8B0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0024DE80", func_0024EDD0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0024DE80", func_0024FBB0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0024DE80", func_00250600);

/**
 * @brief Release the image's texture and finish the packet.
 * @param argument Unused.
 */
void FieldClass153730::func_001DDB30(void* argument)
{
    g_texture_cache->release_texture(values->first, values->second);
    lib_finish_packet(this);
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0024DE80", render__16FieldClass153730Fv);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0024DE80", func_00250920);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0024DE80", func_002516D0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0024DE80", build_packet__16FieldClass153730FPCvPv);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0024DE80", update__16FieldClass153730Fv);

/** @brief Start with the request flag clear. */
FieldClass153720::FieldClass153720()
{
    requested = 0;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0024DE80", func_00253380);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0024DE80", func_00253580);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0024DE80", func_00253600);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0024DE80", destroy__16FieldClass153730Fv);

// TODO: The target inlines all seven base destructors, more levels than the default depth allows.
#pragma push
#pragma inline_depth(7)

/** @brief Free the buffer and the packet buffer. */
FieldClass153730::~FieldClass153730()
{
    delete[] unk118;
    unk118 = 0;
    delete packet;
    packet = 0;
}

#pragma pop

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0024DE80", __ct__16FieldClass153730Fv);

/**
 * @brief Flag the request.
 * @param argument Unused.
 */
void FieldClass153720::func_001DDB30(void* argument)
{
    requested = 1;
}

/**
 * @brief Report this object's default list kind.
 * @return Always 3.
 */
s32 FieldClass153730::get_default_list_kind()
{
    return 3;
}

/** @brief Draw in bucket 9. */
void FieldClass153730::set_default_draw_bucket()
{
    draw_bucket = 9;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0024DE80", func_002541D0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0024DE80", func_002541E0);
