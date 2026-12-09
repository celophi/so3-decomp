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
#include "overlays/lib/label_widgets.h"
#include "overlays/lib/message_window.h"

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

/** Message window that sets the loader's batch state when it closes, with vtables D_153640, D_15365C and D_1536D0 in main data. */
class FieldClass153640 : public LibMessageWindow
{
public:
    /** @brief Destroy the window. */
    virtual ~FieldClass153640();

    /**
     * @brief Build the transform's packet.
     * @param matrix Packet matrix.
     * @param context Packet context.
     */
    virtual void build_packet(const void* matrix, void* context);

    /** @brief Cut the text short the first time the field or the window asks for it, then run the window's states. */
    virtual void func_00412C40();

    /** @brief Destroy the window, clear the context flag when asked to and set the loader's batch state to 3. */
    virtual void func_004619B0();

    u8 unk1070[4];
    u8 cut_requested : 1;
    u8 unk1074_1 : 7;
    u8 unk1075[7];
    u8 cut : 1;
    u8 clear_context_flag : 1;
};




INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0024DE80", func_0024DE80);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0024DE80", func_001DE3D0__16FieldClass1535B0Fv);

/**
 * @brief Report whether the actor can be shown: the scene has a current object with a model and the actor has its
 *        entries and target.
 * @return True when all four are present.
 */
bool FieldClass1535B0::func_00204420()
{
    FieldClass150F90* current = g_field_context_ref->context->unk08->current_object;

    if (!current)
    {
        return false;
    }

    if (!current->unk7c)
    {
        return false;
    }

    if (!unk314)
    {
        return false;
    }

    if (!unk310)
    {
        return false;
    }

    return true;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0024DE80", update__16FieldClass1535B0Fv);

/** @brief Destroy the object. */
FieldClass1535B0::~FieldClass1535B0()
{
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0024DE80", __ct__16FieldClass1535B0Fv);

/** @brief Destroy the window base; its members are destroyed by out-of-line calls. */
inline LibMessageWindow::~LibMessageWindow()
{
}

/** @brief Destroy the list item. */
inline ItemCreationClass1746A0::~ItemCreationClass1746A0()
{
}

// TODO: The game calls the member destructors here instead of inlining them, which only an inline depth of one
// reproduces; I don't know what the original did here.
#pragma push
#pragma inline_depth(1)
/** @brief Destroy the window. */
FieldClass153640::~FieldClass153640()
{
}
#pragma pop

/**
 * @brief Hook for a text control code with three values; the base window does nothing.
 * @param first First value.
 * @param second Second value.
 * @param third Third value.
 */
inline void LibMessageWindow::func_00461980(s16 first, s16 second, u32 third)
{
}

/** @brief Hook for the event flagged at 0x105F; the base window does nothing. */
inline void LibMessageWindow::func_00461990()
{
}

/**
 * @brief Hook for a text control code with one value; the base window does nothing.
 * @param value Control value.
 */
inline void LibMessageWindow::func_004619C0(u32 value)
{
}

/**
 * @brief Hook for a second text control code with one value; the base window does nothing.
 * @param value Control value.
 */
inline void LibMessageWindow::func_004619D0(u32 value)
{
}

/** @brief Hook for a text control code; the base window does nothing. */
inline void LibMessageWindow::func_004619E0()
{
}

/** @brief Cut the text short the first time the field or the window asks for it, then run the window's states. */
void FieldClass153640::func_00412C40()
{
    if (g_field_context_ref->context->unkde_2 || cut_requested)
    {
        if (!cut)
        {
            cut = true;

            if (unkab && state >= 3)
            {
                text.unk3d = 0;
                state = 7;
                mode &= ~0x80000;
                mode |= 0x80000000;
            }
        }
    }

    LibMessageWindow::func_00412C40();
}

/**
 * @brief Build the transform's packet.
 * @param matrix Packet matrix.
 * @param context Packet context.
 */
void FieldClass153640::build_packet(const void* matrix, void* context)
{
    LibCallbackTransform::build_packet(matrix, context);
}

/** @brief Destroy the window, clear the context flag when asked to and set the loader's batch state to 3. */
void FieldClass153640::func_004619B0()
{
    destroy();

    if (clear_context_flag)
    {
        g_field_context_ref->context->unk38->unk4c8_0 = 0;
    }

    g_field_context_ref->context->unk08->unke0->unk13c4 = 3;
}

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

/**
 * @brief Release the owner's child, then store a value.
 * @param owner Owner to update.
 * @param value Value to store at offset 0x1210.
 */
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

/**
 * @brief Set the packet size and allocate the packet buffer.
 * @param quadwords Packet size in quadwords.
 */
void FieldClass153730::func_00253580(s32 quadwords)
{
    unk138 = quadwords;
    packet = new (0) FieldClass1525F0(quadwords);
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0024DE80", func_00253600__16FieldClass153730FPvUi);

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

