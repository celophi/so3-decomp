#include "include_asm.h"
#include "main/sound.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/light.h"
#include "overlays/1067-00/text_001E6C50.h"
#include "sdk/main/libkernl_00121940.h"
#include "sdk/main/libc_0013C6D0.h"
#include "sdk/main/libc_guess_00137290.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "sdk/main/libc_guess_0013CD50.h"
#include "overlays/lib/render_channels.h"
#include "overlays/lib/disc_effects.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/lib/panel.h"
#include "overlays/lib/text_widget.h"
#include "main/resident_data.h"
#include "overlays/1067-00/text_001ED7E0.h"
#include "overlays/1067-00/text_0020E4B0.h"
#include "overlays/1067-00/text_001DED80_callbacks.h"
#include "overlays/1067-00/text_002CEAF0.h"
#include "overlays/1067-00/text_0022DC70.h"
#include "overlays/1067-00/text_0021FB80.h"
#include "overlays/1067-00/text_001FF260.h"
#include "overlays/1067-00/text_002DBC50.h"
#include "overlays/1067-00/text_00207AF0.h"
#include "overlays/1067-00/text_00212560.h"
#include "overlays/1067-00/text_00202240.h"
#include "overlays/1067-00/text_0022B490.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/1067-00/text_00200710.h"
#include "overlays/1067-00/text_0021DB80.h"
#include "overlays/1067-00/text_002CABC0.h"
#include "vu0.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "angle.h"
#include "overlays/lib/quaternion.h"
#include "overlays/1067-00/text_002607B0.h"
#include "overlays/1067-00/field_light.h"


extern "C" void func_4D9F40(FieldWordAt210*, const FieldWordAt210*);

extern "C" u32 D_001B65B4;
extern "C" u8 g_default_bounding_sphere[];
extern "C" LibDisplayManager* g_display_manager;
extern "C" u8 D_001B6510;


/** Script callback view over the current packed operand bytes. */
struct FieldScriptCursorBytes
{
    u8 unk00[0x548];
    u8* current;
};


/** Named-actor base with table 0x15AC40 and native extent 0x4E0. */
class FieldClass15AC40 : public FieldClass153330
{
public:
    /** @brief Destroy the inherited actor. */
    virtual ~FieldClass15AC40();

    u32 unk4c0;
    char unk4c4[17];
    u8 unk4d5;
};

/** Actor created by the native 0x0024C0B0 constructor. */
class FieldClass153400 : public FieldClass15AC40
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
    FieldClass153400();

    /** @brief Release the named resource state and inherited actor. */
    virtual ~FieldClass153400();

    /**
     * @brief Bind a named resident object and its settings.
     * @param name Object name.
     * @param first First scalar setting.
     * @param mask Setting mask.
     * @param duration Duration setting.
     * @return One when found, zero otherwise.
     */
    s32 func_0024BE00(const char* name, float first, u32 mask, float duration);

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

struct FieldScriptCursorF32 { u8 pad[0x548]; float* current; };
struct FieldScriptCursorS8 { u8 pad[0x548]; s8* current; };
struct FieldScriptCursorS32 { u8 pad[0x548]; s32* current; };
struct FieldScriptCursorU32
{
    u8 unk00[0x14];
    float unk14;
    u8 unk18[0x408];
    u32 unk420;
    u8 unk424[0x124];
    u32* current;
};

/** Partial command holder and its containing context object. */
struct FieldCommandList8
{
    u8 unk00[4];
    LibUpdateList* list;
};
struct FieldContext14Commands
{
    u8 unk00[0x30];
    FieldCommandList8 unk30;
    u8 unk38[0x218];
    FieldCommandList8 unk250;
};
struct FieldState3D3
{
    u8 unk00[0x24C];
    float unk24c;
    u8 unk250[0x183];
    u8 unk3d3;
};
struct FieldPosition30 { u8 unk00[0x20]; FieldVec4A position; };
struct FieldRangeContext371
{
    u8 unk00[0x30];
    FieldMotionRange motion;
    u8 unk1d0[0x130];
    FieldListObject* unk300;
    u8 unk304[4];
    FieldState3D3* unk308;
    u8 unk30c[0x28];
    float current;
    float target;
    float change;
    float duration;
    u8 unk344[0x2C];
    u8 unk370_0 : 1;
    u8 unk370_1_7 : 7;
};

/** Partial motion state containing its saved vector and active index. */
struct FieldMotionCaptureAC
{
    u8 unk00[0x10];
    FieldVec4A unk10;
    u8 unk20[0x50];
    u32 unk70;
    u8 unk74[0x1C];
    FieldVec4A unk90;
    u32 unkA0;
    s32 unkA4;
    s32 unkA8;
};
/** Partial context containing both motion states and its copied name. */
struct FieldContextName36E
{
    u8 unk00[0x30];
    FieldCopyState unk30;
    u8 unk190[0xC0];
    FieldMotionCaptureAC unk250;
    u8 unk300[0x5D];
    char unk35d[17];
};
extern "C" const char D_31A7E0[];

struct FieldContextMotionChannels
{
    u8 unk00[0x30];
    FieldClass151460 unk30;
    u8 unkC0[0x190];
    FieldClass151460 unk250;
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
    FieldClass152FA0 commands;
    u8 unk140[0x244];
    FieldClass1502A0* unk384;
    u8 unk388[8];
    float unk390;
    u8 unk394[0x16C];
    FieldFlaggedListObject* unk500[24];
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
struct FieldContext14F0E40 { u8 unk00[0x14]; u8* object; };
struct FieldObjectBit240
{
    u8 pad[0x240];
    u8 unk240_0_1 : 2;
    u8 unk240_2 : 1;
    u8 unk240_3_7 : 5;
};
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

extern "C" void* func_0020F520(void*);



extern "C" void func_00222840(void*, void*);

extern "C" void func_00238530(void*, void*);

struct FieldLatePointer40
{
    char unused00[0x38];
    FieldLatePointer40* unk38;
    void* unk3C;
    void* unk40;
    char unused44[5];
    unsigned char unk49_0 : 1;
};

struct FieldLateRecord20
{
    u8 unk00[4];
    s32 unk04;
    u8 unk08_0 : 1;
    u8 unk08_rest : 7;
    u8 unk09[3];
    s32 unk0C;
    s32 unk10;
    u8 unk14;
    u8 unk15;
    u8 unk16_0 : 1;
    u8 unk16_1 : 1;
    u8 unk16_2 : 1;
    u8 unk16_rest : 5;
    u8 unk17[9];
};

struct FieldLateRecords
{
    u8 unk00[0x1C];
    FieldLateRecord20* records;
    s32 unk20;
    s32 count;
    u8 unk28[5];
    u8 unk2D;
    u8 unk2E;
    u8 unk2F;
    u8 unk30[8];
    void* unk38;
    s32 unk3C;
    u8 unk40[4];
    u8 unk44;
    u8 unk45_0 : 1;
};

struct FieldLateFloatArgs
{
    u8 unk00[0x548];
    u32* args;
};

extern "C" void func_0020F050(FieldLateFloatArgs*, u32, float, float, float, float);

class FieldLateDeleting
{
public:
    virtual void unk00(s32);
};



class FieldLateIndexedObject
{
public:
    virtual void unk00();

    virtual void unk04();

    virtual void unk08();

    u8 pad04[0x68];
    u16 kind;
    u8 unk6E[0x1D6];
    u32 key244;
    u8 unk248[0xC];
    u32 key254;
    u8 unk258[0x1C];
    u32 key274;
};

struct FieldLateCommandStream
{
    u8 unk00[0x548];
    u32* args;
};

extern "C" void func_4289B0(FieldLateIndexedObject*);

extern "C" void func_428C80(FieldLateIndexedObject*);

/** @brief Initialize the inherited resource loader. */
inline FieldHeapSceneResourceLoader::FieldHeapSceneResourceLoader()
{
}

/** @brief Destroy the inherited resource-loader state. */
inline FieldHeapSceneResourceLoader::~FieldHeapSceneResourceLoader()
{
}

/**
 * @brief Test whether a resident actor still has pending commands.
 * @return True when a matching actor has pending commands.
 */
static inline bool field_actor_commands_pending()
{
    FieldClass150060* list = (FieldClass150060*)g_field_context_ref->context->unk04;
    FieldClass150060* node = list;

    for (;;)
    {
        node = node->unk08;

        if (list == node)
        {
            break;
        }

        FieldClass150F90* actor = static_cast<FieldClass150F90*>(node);

        if (actor->unk78 & 8)
        {
            FieldActorCommandState* state = (FieldActorCommandState*)actor;

            if (state->test_unk5cd() && state->commands.func_00239880())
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

// FieldClass1504F0 constructor; needs recovered classes and global state.
/** @brief Initialize the field interface and attach its container and widgets. */
FieldClass1504F0::FieldClass1504F0()
{
    unk14 = 0;
    unk40 = 0;
    unk4c = 0;
    unk3c = -1;
    unk4d_0 = 1;
    unk4d_1 = 0;
    unk4d_2 = 0;
    unk4d_3 = 0;
    unk4d_4 = 0;
    unk4d_5 = 0;
    unk4d_6 = 0;
    unk4d_7 = 0;
    unk48 = 1.0f;

    for (s32 i = 0; i < 2; i++)
    {
        unk24[i] = 0;
        unk2c[i] = 0;
        unk34[i] = 0;
    }

    g_field_context_ref->context->unk64->unk48 = this;
    g_field_context_ref->context->unkde_3 = 1;
    unk18 = new (0) LibContainer(24.0f, 368.0f, 0.0f);

    if (!unk18)
    {
        return;
    }

    lib_queue_display_object(g_field_runtime, unk18);
    unk1c = new(0) LibPanel;

    if (!unk1c)
    {
        return;
    }

    if (!lib_panel_init_rectangle(unk1c, 0, 0.0f, 52.0f, 528.0f, 48.0f, 88.0f))
    {
        return;
    }

    unk1c->unk3d = 1;
    lib_container_attach_widget(unk18, unk1c);

    for (s32 i = 0; i < 2; i++)
    {
        unk24[i] = new(0) LibPanel;

        if (unk24[i])
        {
            if (lib_panel_init_rectangle(unk24[i], 0, 0.0f, 20.0f, i == 0 ? 132.0f : 120.0f, 40.0f, 88.0f))
            {
                unk24[i]->unk3d = 0;
            }

            lib_container_attach_widget(unk18, unk24[i]);
        }
    }

    void* data = func_00201EA0(g_field_context_ref->context->unk2c, 0x535953, 0, 0);

    if (data)
    {
        unk3c = lib_load_resource_slot(g_field_runtime, (void*)(((u32)data + 127) & ~127));
        unk20 = new(0) LibTextWidget;

        if (unk20 && lib_text_init_resource_rectangle(unk20, unk3c, 1, 0, 16.0f, 56.0f, 352.0f, 48.0f))
        {
            lib_container_attach_widget(unk18, unk20);
            func_001ED160();
        }
    }

    if (D_001B6428)
    {
        D_001B6428->func_001DD7B0();
    }

    D_001B6428 = this;
}

// TODO: This copy inlines its whole base chain down to LibLink, one level more than the unit's inline level.
#pragma push
#pragma inline_depth(7)
/** @brief Destroy the transform and callback interface. */
LibCallbackTransform::~LibCallbackTransform()
{
}
#pragma pop

/** @brief Destroy the list receiver. */
LibListReceiver::~LibListReceiver()
{
}

void func_001EDE60(FieldVectorState50* state, const FieldQword* input)
{
    state->transform_dirty = 1;
    state->unk20.packed = *input;
}

void func_001EDE80(FieldVectorState50* state, float x, float y, float z)
{
    state->transform_dirty = 1;
    state->unk20.floats[0] = x;
    state->unk20.floats[1] = y;
    state->unk20.floats[2] = z;
    state->unk20.floats[3] = 1.0f;
}

void func_001EDEA0(FieldVectorState50* state, float x, float y, float z, float w)
{
    state->transform_dirty = 1;
    state->unk30.floats[0] = x;
    state->unk30.floats[1] = y;
    state->unk30.floats[2] = z;
    state->unk30.floats[3] = w;
}

void func_001EDEC0(FieldVectorState50* state, const FieldQword* input)
{
    state->transform_dirty = 1;
    state->unk30.packed = *input;
}

void func_001EDEE0(FieldVectorState50* state, const float* input)
{
    state->transform_dirty = 1;
    lib_quaternion_from_euler(reinterpret_cast<FieldVec4B*>(state->unk30.floats), input);
}

void func_001EDF10(FieldVectorState50* state, const float* input)
{
    state->transform_dirty = 1;
    lib_quaternion_from_euler(reinterpret_cast<FieldVec4B*>(state->unk30.floats), input);
}

void func_001EDF40(FieldVectorState50* state, float x, float y, float z)
{
    float value[4];
    state->transform_dirty = 1;
    value[0] = x;
    value[1] = y;
    value[2] = z;
    value[3] = 1.0f;
    lib_quaternion_from_euler(reinterpret_cast<FieldVec4B*>(state->unk30.floats), value);
}

void func_001EDF80(FieldVectorState50* state, const FieldQword* input)
{
    state->transform_dirty = 1;
    state->unk40.packed = *input;
}

void func_001EDFA0(FieldVectorState50* state, float x, float y, float z)
{
    state->transform_dirty = 1;
    state->unk40.floats[0] = x;
    state->unk40.floats[1] = y;
    state->unk40.floats[2] = z;
}

/** @brief Clear the inherited transform mask and detach the object. */
FieldClass1503A0::~FieldClass1503A0()
{
}

void func_001EE150(FieldByteState60* state)
{
    state->unk60 = 0;
}

void func_001EE160(void* object)
{
}

s32 func_001EE170(void* object)
{
    return 0;
}

bool func_001EE180(void* object, float value)
{
    return value < 0.0f;
}

void* func_001EE1A0()
{
    return g_default_bounding_sphere;
}

void func_001EE1B0(void* object)
{
}

s32 func_001EE1C0(void* object)
{
    return 0;
}

void func_001EE1D0(void* object)
{
}


void func_001EE210(FieldVectorState50* state, const FieldQword* input)
{
    state->unk20.packed = *input;
}

void func_001EE220(FieldVectorState50* state, const FieldQword* input)
{
    state->unk20.packed = *input;
}

void func_001EE230(FieldFloat4At20* state, float x, float y, float z)
{
    state->unk20[0] = x;
    state->unk20[1] = y;
    state->unk20[2] = z;
    state->unk20[3] = 1.0f;
}

void FieldClass150490::func_001EAC90(ResidentPacket* packet)
{
}

s32 func_001EE260(void* object)
{
    return 3;
}

void func_001EE270(void* object)
{
    lib_object_detach_owner(object);
    resident_enqueue_object(g_resident_release_queues, object);
}

/** @brief Subtract position components while preserving the left vector's fourth component. */
static inline FieldVec4A field_difference(const FieldVec4B& left, const FieldVec4B& right)
{
    FieldVec4A value;
    *(unsigned __int128*)&value = *(const unsigned __int128*)&left;
    value.x -= right.x;
    value.y -= right.y;
    value.z -= right.z;
    return value;
}

/** @brief Subtract the position components of vectors with different value representations. */
static inline FieldVec4A field_difference(const FieldVec4B& left, const FieldVec4A& right)
{
    FieldVec4A value;
    *(unsigned __int128*)&value = *(const unsigned __int128*)&left;
    float x = value.x;
    value.x = x - right.x;
    value.y -= right.y;
    value.z -= right.z;
    return value;
}

/**
 * @brief Update the context flag and its linked receiver.
 * @param object Context receiver.
 * @param value New flag value.
 */
static inline void field_range_flag(FieldRangeContext371* object, u8 value)
{
    object->unk370_0 = value;

    if (object->unk308)
    {
        object->unk308->unk3d3 = value;
    }
}

/**
 * @brief Subtract xyz coordinates and return the updated copy.
 * @param value Vector to update.
 * @param other Coordinates to subtract.
 * @return Updated vector.
 */
static inline FieldVec4B field_subtract(FieldVec4B& value, const FieldVec4A& other)
{
    float x = value.x;
    value.x = x - other.x;
    value.y -= other.y;
    value.z -= other.z;
    FieldVec4B updated(value);
    return updated;
}

/** @brief Return the xyz length computed by the shared VU helper. */
/** @brief Test vertical overlap and the expanded bounds of a transformed rectangle. */
static inline bool field_inside_geometry(FieldClass150510* object, const FieldVec4B* input, float tolerance)
{
    float center_y = object->unk20.y;
    float y = input->y;

    if (center_y < y - tolerance || center_y - object->unk30 > y)
    {
        return false;
    }

    FieldVec4B transformed;
    transformed = field_difference(*input, object->unk20);
    transformed.w = 1.0f;
    func_00433730(&object->unk50, &transformed, &transformed);
    float diameter = 2.0f * input->w;
    float bound_x = (object->unk40 + diameter) / 2.0f;
    float bound_z = (object->unk44 + diameter) / 2.0f;
    float z;

    if (transformed.x < -bound_x || !(transformed.x < bound_x) ||
        (z = transformed.z) < -bound_z || !(z < bound_z))
    {
        return false;
    }
    else
    {
        return true;
    }
}

/**
 * @brief Test the shape condition and its expanded rectangular bounds.
 * @param object Conditional rectangular shape.
 * @param input Position and radius to test.
 * @param mask Selected condition bits.
 * @param direction Direction used by the angle condition.
 * @param tolerance Vertical overlap allowance.
 * @return Whether the condition and geometry tests succeed.
 */
extern "C" bool func_001EE2A0(FieldClass150590* object, const FieldVec4B* input, u32 mask, float direction, float tolerance)
{
    if (func_001EEDB0(&object->unk90, mask, input, &object->unk20, direction))
    {
        return field_inside_geometry(object, input, tolerance);
    }

    return false;
}

/**
 * @brief Initialize the fields shared by the shape families.
 * @param object Shape to initialize.
 * @param owner Associated owner.
 * @param position Shape position.
 * @param height Vertical extent.
 * @param word38 Word stored at offset 0x38.
 * @param word34 Word stored at offset 0x34.
 * @param kind Shape family mask.
 */
static inline void field_initialize_shape(FieldClass1505B0* object, void* owner, FieldVec4A position, float height, u32 word38, u32 word34, u8 kind)
{
    object->unk18 = owner;
    object->unk20 = position;
    object->unk30 = height;
    object->unk1c = kind;
    object->unk38 = word38;
    object->unk34 = word34;
}

FieldClass150590::FieldClass150590(void* owner, FieldVec4A position, FieldVec4A dimensions, FieldVec4A angles, u32 word38, u32 word34, u32 mask, u8 flags)
{
    field_initialize_shape(this, owner, position, dimensions.z, word38, word34, 3);
    unk40 = dimensions.x;
    unk44 = dimensions.y;
    unk48 = dimensions.w;
    unk90.unk04 = angles.x;
    unk90.unk08 = angles.y;
    unk90.unk00 = mask;
    unk90.unk0c = flags;
    float cosine = lib_cosine(0.5f * unk48);
    FieldVec4B quaternion(0.0f, -lib_sine(0.5f * unk48), 0.0f, cosine);
    lib_normalize_quaternion(&quaternion);
    unk50 = func_004CE930(quaternion);
}

/**
 * @brief Test the flag selected by a shape evaluation kind.
 * @param object Rectangular shape supplying the flags.
 * @param kind Flag selector; values above two are unrestricted.
 * @return Whether the selected flag allows the evaluation.
 */
static inline bool field_shape_accepts_kind(FieldClass150570* object, u8 kind)
{
    switch (kind)
    {
    case 0:
        if (!(object->unk90 & 2))
        {
            return false;
        }

        break;
    case 1:
        if (!(object->unk90 & 4))
        {
            return false;
        }

        break;
    case 2:
        if (!(object->unk90 & 8))
        {
            return false;
        }

        break;
    }

    return true;
}

/**
 * @brief Test the selected shape flag and its expanded rectangular bounds.
 * @param object Rectangular shape.
 * @param input Position and radius to test.
 * @param kind Flag selector.
 * @param tolerance Vertical overlap allowance.
 * @return Whether the flag and geometry tests succeed.
 */
extern "C" bool func_001EE630(FieldClass150570* object, const FieldVec4B* input, u8 kind, float tolerance)
{
    if (field_shape_accepts_kind(object, kind))
    {
        return field_inside_geometry(object, input, tolerance);
    }

    return false;
}

/** @brief Initialize the rectangular shape and its optional script condition. */
FieldClass150570::FieldClass150570(void* owner, FieldVec4A position, FieldVec4A dimensions, u8 flags, u32 word38, u32 word34)
{
    u8 mode = flags;
    field_initialize_shape(this, owner, position, dimensions.z, word38, word34, 2);
    unkb4_0 = 0;
    unk91 = 0;

    if (mode & 0x10)
    {
        mode = (mode & ~0xC) | 3;
        u32 packed;
        func_0020EF90(g_field_context_ref->context->unk38, word34, &unka0.x, &unkb0, &packed);
        unk91 = packed;
        unkb4_0 = (packed & 0xFF000000) != 0;
    }

    unk90 = mode;
    unk40 = dimensions.x;
    unk44 = dimensions.y;
    unk48 = dimensions.w;
    float cosine = lib_cosine(0.5f * unk48);
    FieldVec4B quaternion(0.0f, -lib_sine(0.5f * unk48), 0.0f, cosine);
    lib_normalize_quaternion(&quaternion);
    unk50 = func_004CE930(quaternion);
}

/** @brief Initialize the cylindrical shape and its angular condition. */
FieldClass150550::FieldClass150550(void* owner, FieldVec4A position, FieldVec4A dimensions, u32 word38, u32 word34, u32 mask, u8 flags)
{
    field_initialize_shape(this, owner, position, dimensions.y, word38, word34, 1);
    unk40 = dimensions.x;
    unk50.unk00 = mask;
    unk50.unk0c = flags;
    unk50.unk04 = dimensions.z;
    unk50.unk08 = dimensions.w;
}

/**
 * @brief Test the flag selected by a shape evaluation kind.
 * @param object Cylindrical shape supplying the flags.
 * @param kind Flag selector; values above two are unrestricted.
 * @return Whether the selected flag allows the evaluation.
 */
static inline bool field_shape_accepts_kind(FieldClass150530* object, u8 kind)
{
    switch (kind)
    {
    case 0:
        if (!(object->unk50 & 2))
        {
            return false;
        }

        break;
    case 1:
        if (!(object->unk50 & 4))
        {
            return false;
        }

        break;
    case 2:
        if (!(object->unk50 & 8))
        {
            return false;
        }

        break;
    }

    return true;
}

/** @brief Return the xyz length computed by the shared VU helper. */
static inline float field_length_xyz(const FieldVec4B& value)
{
    FieldVec4A result;
    vu0_length_xyz(&result, &value);
    return result.x;
}

/** @brief Test vertical overlap and the radius bound against full xyz distance. */
static inline bool field_inside_cylinder(FieldClass1505D0* object, const FieldVec4B* input, float tolerance)
{
    float center_y = object->unk20.y;
    float y = input->y;

    if (center_y < y - tolerance || center_y - object->unk30 > y)
    {
        return false;
    }

    FieldVec4B difference;
    difference = field_difference(object->unk20, *input);

    if (field_length_xyz(difference) < object->unk40 + input->w)
    {
        return true;
    }
    else
    {
        return false;
    }
}

/**
 * @brief Test the selected shape flag, vertical overlap and xyz radius bound.
 * @param object Cylindrical shape.
 * @param input Position and radius to test.
 * @param kind Flag selector; values above two are unrestricted.
 * @param tolerance Vertical overlap allowance.
 * @return Whether the flag and geometry tests succeed.
 */
extern "C" bool func_001EEAE0(FieldClass150530* object, const FieldVec4B* input, u8 kind, float tolerance)
{
    if (field_shape_accepts_kind(object, kind))
    {
        return field_inside_cylinder(object, input, tolerance);
    }

    return false;
}

/** @brief Initialize the cylinder and its optional script condition. */
FieldClass150530::FieldClass150530(void* owner, FieldVec4A position, FieldVec4A dimensions, u8 flags, u32 word38, u32 word34)
{
    u8 mode = flags;
    field_initialize_shape(this, owner, position, dimensions.y, word38, word34, 0);
    unk74_0 = 0;
    unk51 = 0;

    if (mode & 0x10)
    {
        mode = (mode & ~0xC) | 3;
        u32 packed;
        func_0020EF90(g_field_context_ref->context->unk38, word34, &unk60.x, &unk70, &packed);
        unk51 = packed;
        unk74_0 = (packed & 0xFF000000) != 0;
    }

    unk50 = mode;
    unk40 = dimensions.x;
}

/**
 * @brief Test a shape condition's mask selector and its angle range.
 * @param condition Mask selector and angle range.
 * @param mask Selected condition bits.
 * @param position Position used by relative angle conditions.
 * @param center Center used by relative angle conditions.
 * @param direction Direction in radians.
 * @return One when the condition succeeds, otherwise zero.
 */
extern "C" s32 func_001EEDB0(FieldCondition16* condition, u32 mask, const FieldVec4B* position, const FieldVec4B* center,
                             float direction)
{
    u32 bits;

    if ((condition->unk00 & 0xFFFF0000) == 0)
    {
        bits = condition->unk00 & 0xFFFF;
    }
    else
    {
        switch (condition->unk00 >> 16)
        {
        case 1:
            bits = g_field_context_ref->unk04->unk00;
            break;
        case 2:
            bits = g_field_context_ref->unk04->unk02;
            break;
        case 3:
            bits = g_field_context_ref->unk04->unk04;
            break;
        case 4:
            bits = g_field_context_ref->unk04->unk06;
            break;
        }
    }

    if (!(mask & bits))
    {
        return 0;
    }

    if (condition->unk0c & 2)
    {
        float start = direction - condition->unk08 / 2.0f;
        float angle = func_00142148(center->z - position->z, center->x - position->x) - HALF_PI;

        for (;;)
        {
            float delta = direction - angle;

            if (ee_abs(delta) <= PI)
            {
                break;
            }

            if (!(delta <= 0.0f))
            {
                angle += TWO_PI;
            }
            else
            {
                angle -= TWO_PI;
            }
        }

        if (start <= angle && !(start + condition->unk08 <= angle))
        {
            return 1;
        }
    }
    else
    {
        float delta = direction - condition->unk04;

        if (ee_abs(delta) > PI)
        {
            if (delta < 0.0f)
            {
                direction += TWO_PI;
            }
            else
            {
                direction -= TWO_PI;
            }
        }

        float half = condition->unk08 / 2.0f;
        float center = condition->unk04;

        if (center - half <= direction && !(center + half <= direction))
        {
            return 1;
        }
    }

    return 0;
}


/** @brief Test a cylinder condition and its expanded radius bound. */
static inline bool field_inside_conditional_cylinder(FieldClass150550* object, const FieldVec4B* input, u32 mask, float heading, float tolerance)
{
    if (func_001EEDB0(&object->unk50, mask, input, &object->unk20, heading))
    {
        return field_inside_cylinder(object, input, tolerance);
    }

    return false;
}

/**
 * @brief Clear the actor vector at offset 0x1C0.
 * @param actor Actor to clear.
 */
static inline void field_clear_actor_vector(FieldClass152430* actor)
{
    const FieldVec4A& zero = FieldVec4A(0, 0, 0, 0);
    actor->unk1c0 = zero;
}

/** @brief Test whether traversal has returned to the circular list sentinel. */
/** @brief Test whether traversal has reached the circular list sentinel. */
static inline bool field_at_sentinel(FieldClass150060* head, FieldClass150060* node)
{
    if (head == node)
    {
        return true;
    }

    return false;
}

/** @brief Test the flag requesting the shape direction response. */
/** @brief Test the condition flag that enables the direction response. */
static inline bool field_condition_moves(const FieldCondition16* condition)
{
    if (condition->unk0c & 1)
    {
        return true;
    }

    return false;
}

/**
 * @brief Dispatch the first accepted conditional shape and apply its optional direction response.
 * @param head Circular shape-list sentinel.
 * @param actor Actor supplying position, radius, height and direction.
 * @param mask Selected shape condition bits.
 * @return One when an uncached shape is accepted, otherwise zero.
 */
extern "C" s32 func_001EF150(FieldClass150060* head, FieldClass152430* actor, u32 mask)
{
    FieldClass150060* current = head;

    for (;;)
    {
        current = current->unk08;

        if (field_at_sentinel(head, current))
        {
            break;
        }

        FieldClass1505B0* shape = static_cast<FieldClass1505B0*>(current);

        if (!(shape->unk1c & 1))
        {
            continue;
        }

        FieldVec4B input(actor->unk20);
        input.w = actor->unkA0;
        float tolerance = actor->unkA4;
        float heading = func_002273B0(actor);
        bool hit;
        bool moves;
        FieldVec4B* position;
        void* receiver = shape;

        if (shape->unk1c & 2)
        {
            FieldClass150590* rectangle = static_cast<FieldClass150590*>(receiver);
            hit = func_001EE2A0(rectangle, &input, mask, heading, tolerance);
            moves = field_condition_moves(&rectangle->unk90);
            position = &rectangle->unk20;
        }
        else
        {
            FieldClass150550* cylinder = static_cast<FieldClass150550*>(receiver);
            hit = field_inside_conditional_cylinder(cylinder, &input, mask, heading, tolerance);
            moves = field_condition_moves(&cylinder->unk50);
            position = &cylinder->unk20;
        }

        if (!hit)
        {
            continue;
        }

        if (!func_00237420(static_cast<FieldClass152F00*>(actor), shape))
        {
            continue;
        }

        u32 packet;

        if ((shape->unk38 & 0xFF) == 2)
        {
            packet = (actor->unk70 << 16) | 0x202;
        }
        else
        {
            packet = (shape->unk38 << 8) | 2;
        }

        FieldClass151D40* context = reinterpret_cast<FieldClass151D40*>(g_field_context_ref->context->unk38);
        context->func_0021DC60(shape->unk34, packet);

        if (moves)
        {
            input = field_difference(*position, actor->unk20);
            input.y = 0;
            input.w = 0;
            func_00227740(actor, &input, 0.25f);
            field_clear_actor_vector(actor);
        }

        return 1;
    }

    return 0;
}

/**
 * @brief Test the listed script shapes and dispatch commands for newly overlapping entries.
 * @param list Circular shape list.
 * @param actor Actor whose position, radius and height supply the query.
 * @param kind Shape flag selector.
 * @return Whether a new overlapping entry dispatched a command.
 */
extern "C" bool func_001EF4A0(LibUpdateList* list, FieldClass152430* actor, u8 kind)
{
    FieldClass1505B0* current = reinterpret_cast<FieldClass1505B0*>(list);
    bool result = false;

    while (true)
    {
        current = static_cast<FieldClass1505B0*>(current->unk08);

        if (reinterpret_cast<FieldClass1505B0*>(list) == current)
        {
            break;
        }

        if (current->unk1c & 1)
        {
            continue;
        }

        FieldVec4B input(actor->unk20);
        input.w = actor->unkA0;
        float tolerance = actor->unkA4;
        void* receiver = current;
        bool inside;

        if (current->unk1c & 2)
        {
            FieldClass150570* rectangle = static_cast<FieldClass150570*>(receiver);

            if ((rectangle->unk90 & 0xE) == 2 && g_field_context_ref->context->unk38->unk4c8_0)
            {
                continue;
            }

            inside = func_001EE630(rectangle, &input, kind, tolerance);
        }
        else
        {
            FieldClass150530* cylinder = static_cast<FieldClass150530*>(receiver);

            if ((cylinder->unk50 & 0xE) == 2 && g_field_context_ref->context->unk38->unk4c8_0)
            {
                continue;
            }

            inside = func_001EEAE0(cylinder, &input, kind, tolerance);
        }

        if (inside && func_00237420(static_cast<FieldClass152F00*>(actor), current))
        {
            reinterpret_cast<FieldClass151D40*>(g_field_context_ref->context->unk38)->func_0021DC60(
                current->unk34,
                (current->unk38 & 0xFF) == 2 ? (actor->unk70 << 16) | 0x201 : (current->unk38 << 8) | 1);
            result = true;
        }
    }

    return result;
}

/** @brief Delete the listed shapes and destroy the inherited list. */
FieldClass1505F0::~FieldClass1505F0()
{
    func_001DD730();
}

/** @brief Remove and queue shapes associated with the script's current owner word. */
extern "C" s32 func_001EF6C0(FieldScriptCursorU32* cursor)
{
    LibUpdateList* list;
    void* owner = (void*)*cursor->current;
    list = (LibUpdateList*)g_field_context_ref->context->unk3c;
    LibListNode* node;
    LibListNode* next = ((LibListNode*)list)->next;

    for (;;)
    {
        node = next;

        if (!next || (LibListNode*)list == next)
        {
            break;
        }

        next = next->next;

        if (owner == ((FieldClass1505B0*)node)->unk18)
        {
            list->remove_node(node);
            resident_enqueue_object(g_resident_release_queues, node);
        }
    }

    return 1;
}

/**
 * @brief Create a conditional rectangular shape and append it to the script shape list.
 * @param cursor Operand cursor supplying owner, coordinates, dimensions, angles and condition.
 * @return Always one.
 */
extern "C" s32 func_001EF760(FieldScriptCursorU32* cursor)
{
    void* owner = (void*)*cursor->current++;
    u32 word34;
    u32 mask;
    u32 word38;
    u8 flags;
    FieldVec4A position;
    position.x = (float)(s32)*cursor->current++;
    position.y = (float)(s32)*cursor->current++;
    position.z = (float)(s32)*cursor->current++;
    position.w = 1.0f;
    FieldVec4A dimensions;
    dimensions.x = (float)(s32)*cursor->current++;
    dimensions.y = (float)(s32)*cursor->current++;
    dimensions.z = (float)(s32)*cursor->current++;
    dimensions.w = (6.2831855f * (float)*cursor->current++) / 360.0f;
    FieldVec4A angles;
    angles.x = (6.2831855f * (float)*cursor->current++) / 360.0f;
    angles.y = (6.2831855f * (float)*cursor->current++) / 360.0f;
    mask = *cursor->current & 0xFFFFFF;
    flags = *cursor->current++ >> 24;
    word38 = *cursor->current++;
    word34 = *cursor->current;
    FieldClass150590* shape = new FieldClass150590(owner, position, dimensions, angles, word38, word34, mask, flags);
    LibUpdateList* list = (LibUpdateList*)g_field_context_ref->context->unk3c;
    list->append_node(shape, -1);
    return 1;
}

/**
 * @brief Create a rectangular script shape and append it to the shape list.
 * @param cursor Operand cursor supplying the owner, coordinates, dimensions and condition.
 * @return Always one.
 */
extern "C" s32 func_001EFA20(FieldScriptCursorU32* cursor)
{
    void* owner = (void*)*cursor->current++;
    FieldVec4A position;
    position.x = (float)(s32)*cursor->current++;
    position.y = (float)(s32)*cursor->current++;
    position.z = (float)(s32)*cursor->current++;
    position.w = 1.0f;
    FieldVec4A dimensions;
    dimensions.x = (float)*cursor->current++;
    dimensions.y = (float)*cursor->current++;
    dimensions.z = (float)*cursor->current++;
    dimensions.w = (3.1415927f * (2.0f * (float)*cursor->current++)) / 360.0f;
    u8 flags = *(u8*)cursor->current++;
    u32 word34;
    u32 word38 = *cursor->current++;
    word34 = *cursor->current;
    FieldClass150570* shape = new FieldClass150570(owner, position, dimensions, flags, word38, word34);
    LibUpdateList* list = (LibUpdateList*)g_field_context_ref->context->unk3c;
    list->append_node(shape, -1);
    return 1;
}

/**
 * @brief Create a conditional cylindrical shape and append it to the script shape list.
 * @param cursor Operand cursor supplying owner, coordinates, dimensions and condition.
 * @return Always one.
 */
extern "C" s32 func_001EFC80(FieldScriptCursorU32* cursor)
{
    void* owner = (void*)*cursor->current++;
    u32 word34;
    u32 mask;
    u32 word38;
    u8 flags;
    FieldVec4A position;
    position.x = (float)(s32)*cursor->current++;
    position.y = (float)(s32)*cursor->current++;
    position.z = (float)(s32)*cursor->current++;
    position.w = 1.0f;
    FieldVec4A dimensions;
    dimensions.x = (float)(s32)*cursor->current++;
    dimensions.y = (float)(s32)*cursor->current++;
    dimensions.z = (6.2831855f * (float)*cursor->current++) / 360.0f;
    dimensions.w = (6.2831855f * (float)*cursor->current++) / 360.0f;
    mask = *cursor->current & 0xFFFFFF;
    flags = *cursor->current++ >> 24;
    word38 = *cursor->current++;
    word34 = *cursor->current;
    FieldClass150550* shape = new FieldClass150550(owner, position, dimensions, word38, word34, mask, flags);
    LibUpdateList* list = (LibUpdateList*)g_field_context_ref->context->unk3c;
    list->append_node(shape, -1);
    return 1;
}

/**
 * @brief Create a cylindrical script shape and append it to the shape list.
 * @param cursor Operand cursor supplying the owner, coordinates, dimensions and condition.
 * @return Always one.
 */
extern "C" s32 func_001EFEC0(FieldScriptCursorU32* cursor)
{
    void* owner = (void*)*cursor->current++;
    FieldVec4A position;
    position.x = (float)(s32)*cursor->current++;
    position.y = (float)(s32)*cursor->current++;
    position.z = (float)(s32)*cursor->current++;
    position.w = 1.0f;
    FieldVec4A dimensions;
    dimensions.x = (float)(s32)*cursor->current++;
    dimensions.y = (float)(s32)*cursor->current++;
    u8 flags = *(u8*)cursor->current++;
    u32 word34;
    u32 word38 = *cursor->current++;
    word34 = *cursor->current;
    FieldClass150530* shape = new FieldClass150530(owner, position, dimensions, flags, word38, word34);
    LibUpdateList* list = (LibUpdateList*)g_field_context_ref->context->unk3c;
    list->append_node(shape, -1);
    return 1;
}

/** @brief Destroy the cylinder and detach its inherited node. */
FieldClass150530::~FieldClass150530()
{
}

/** @brief Destroy the cylinder and its inherited state. */
FieldClass150550::~FieldClass150550()
{
}

/** @brief Destroy the script-conditioned shape and detach it from its owner. */
FieldClass150570::~FieldClass150570()
{
}

/** @brief Destroy the conditional shape and its inherited state. */
FieldClass150590::~FieldClass150590()
{
}

/**
 * @brief Set two float bounds for the context object, optionally selecting a named entry.
 * @param cursor Float operand cursor followed by the optional entry name.
 * @param count Number of command operands; the second bound defaults to one million.
 * @return Always one.
 */
extern "C" s32 func_001F02E0(FieldScriptCursorF32* cursor, u32 count)
{
    float first = *cursor->current++;
    float second = 1000000.0f;
    const char* name = 0;

    if (count > 1)
    {
        second = *cursor->current++;

        if (count > 2)
        {
            name = (const char*)cursor->current;
        }
    }

    func_00225150(static_cast<FieldClass152410*>(g_field_context_ref->context->unk14), name, first, second);
    return 1;
}

/**
 * @brief Queue a curve command borrowing the remaining pairs from the script.
 * @param cursor Script operands and channel-selection state.
 * @param count Number of operand words.
 * @return Always one.
 */
extern "C" s32 func_001F0360(FieldScriptCursorU32* cursor, u32 count)
{
    u32 pair_count = (count - 2) >> 1;

    if (pair_count == 0)
    {
        return 1;
    }

    FieldClass1512C0* command = new FieldClass1512C0;

    if (command == 0)
    {
        cursor->unk14 = 1.0f;
        return 1;
    }

    float first = *(float*)cursor->current++;
    float second = (float)*cursor->current++;
    FieldFloatPair8* pairs = (FieldFloatPair8*)cursor->current;
    command->unk1c = pair_count;
    command->unk20 = first;
    command->unk24 = second;
    command->unk28 = pairs;
    FieldContext14Commands* object = (FieldContext14Commands*)g_field_context_ref->context->unk14;
    FieldCommandList8* channel;

    if (((cursor->unk420 >> 16) & 0xFFFF) == 0)
    {
        channel = &object->unk30;
    }
    else
    {
        channel = &object->unk250;
    }

    channel->list->append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a command with a float value and an unsigned duration.
 * @param cursor Script operands and channel-selection state.
 * @return Always one; allocation failure sets the cursor wait value to one.
 */
extern "C" s32 func_001F04D0(FieldScriptCursorU32* cursor)
{
    float first = *(float*)cursor->current++;
    float second = (float)*cursor->current;
    FieldClass1512E0* command = new FieldClass1512E0(first, second);

    if (command == 0)
    {
        cursor->unk14 = 1.0f;
        return 1;
    }

    FieldContext14Commands* object = (FieldContext14Commands*)g_field_context_ref->context->unk14;
    FieldCommandList8* channel;

    if (((cursor->unk420 >> 16) & 0xFFFF) == 0)
    {
        channel = &object->unk30;
    }
    else
    {
        channel = &object->unk250;
    }

    channel->list->append_node(command, -1);
    return 1;
}

extern "C" s32 func_001F0620(FieldScriptCursorF32* cursor)
{
    float first = *cursor->current++;
    float second = *cursor->current;
    FieldContext14F0E40* context = (FieldContext14F0E40*)g_field_context_ref->context;
    func_002097F0(reinterpret_cast<FieldClass1514D0*>(context->object + 0x30), first, second);
    return 1;
}

/**
 * @brief Set the camera motion's two-bit mode; going from a nonzero mode to zero eases its angle to zero.
 * @param cursor Script operands.
 * @return Always one.
 */
extern "C" s32 func_001F0670(FieldScriptCursorU32* cursor)
{
    u8 mode = *cursor->current;
    FieldClass1514D0* motion = &static_cast<FieldClass152410*>(g_field_context_ref->context->unk14)->unk30;
    u8 previous = motion->unk210_0_1;

    motion->unk210_0_1 = mode;

    if (previous != 0 && mode == 0)
    {
        func_00209CF0(reinterpret_cast<FieldMotionAngle*>(motion), 0.0f, 30.0f);
    }

    return 1;
}

/**
 * @brief Select a range mode and update its transition.
 * @param cursor Script operands.
 * @param count Operand count.
 * @return Always one.
 */
extern "C" s32 func_001F06E0(FieldScriptCursorU32* cursor, u32 count)
{
    float duration = 0.0f;
    FieldRangeContext371* object = (FieldRangeContext371*)g_field_context_ref->context->unk14;
    FieldMotionRange* motion;
    u32 mode = *cursor->current++;
    motion = &object->motion;

    if (mode != 2 && object->unk300)
    {
        lib_object_detach_owner(object->unk300);
        object->unk300->func_001DD7B0();
        object->unk300 = 0;
    }

    switch (mode)
    {
    case 0:
        if (count > 1)
        {
            duration = *(float*)cursor->current++;
        }

        field_range_flag(object, 1);
        func_002098C0(motion, 0.0f, duration);
        break;
    case 1:
    {
        s32 key = *cursor->current++;
        float height = *(float*)cursor->current++;

        if (count > 3)
        {
            duration = *(float*)cursor->current++;
        }

        FieldFlaggedListObject* found = func_001DEE30((FieldFlaggedListObject*)g_field_context_ref->context->unk04, key, 0xFFFFFFFF);

        if (found)
        {
            FieldVec4B position = ((FieldPosition30*)found)->position;
            position.y += height;
            field_subtract(position, object->motion.position);
            field_range_flag(object, 0);
            func_002098C0(motion, field_length_xyz(position), duration);
        }

        break;
    }
    case 2:
    {
        float first = *(float*)cursor->current++;
        u32 value = *cursor->current;
        func_00225550(reinterpret_cast<FieldClass152410*>(object), value, first);
        break;
    }
    default:
        if (count > 1)
        {
            duration = *(float*)cursor->current++;
        }

        field_range_flag(object, 1);
        func_002098C0(motion, 0.0f, duration);
        break;
    }

    return 1;
}

/**
 * @brief Queue a callback using the packed script word.
 * @param cursor Script operand cursor.
 * @return Always one.
 */
extern "C" s32 func_001F09C0(FieldScriptCursorU32* cursor)
{
    u32 operand = *cursor->current;
    u32 value = operand & 0xFF;
    bool mode = (operand & 0x100) != 0;
    FieldClass150630* command = new FieldClass150630;
    command->unk18 = 1;
    command->unk19 = 1;
    command->unk1a = mode;
    command->unk1c = value;
    g_update_list->append_node(command, -1);
    return 1;
}

/**
 * @brief Set a range bound or its transition rate.
 * @param cursor Script operands.
 * @param count Operand count.
 * @return One.
 */
extern "C" s32 func_001F0A80(FieldScriptCursorU32* cursor, u32 count)
{
    float target = *(float*)cursor->current++;
    s32 steps = 15;

    if (count > 1)
    {
        steps = (s32)*cursor->current;
    }

    FieldRangeContext371* object = (FieldRangeContext371*)g_field_context_ref->context->unk14;

    if ((float)steps == 0.0f)
    {
        object->current = target;

        if (object->unk308)
        {
            float value = object->current;

            if (value < 1.0f)
            {
                value = 1.0f;
            }

            if (!(value <= 44.0f))
            {
                value = 44.0f;
            }

            object->unk308->unk24c = value;
        }
    }
    else
    {
        object->target = target;
        object->change = (target - object->current) / (float)steps;
        object->duration = (float)steps;
    }

    return 1;
}

s32 func_001F0B40(FieldScriptCursorU32* cursor)
{
    FieldContext14F0E40* context = (FieldContext14F0E40*)g_field_context_ref->context;
    FieldObjectBit240* object = (FieldObjectBit240*)context->object;
    object->unk240_2 = (*cursor->current & 1) != 0;
    return 1;
}

/**
 * @brief Wait while the selected command list has a timer or queued nodes.
 * @param cursor Script channel-selection and wait state.
 * @return Zero while waiting, otherwise one.
 */
extern "C" s32 func_001F0B80(FieldScriptCursorU32* cursor)
{
    FieldContext14Commands* object = (FieldContext14Commands*)g_field_context_ref->context->unk14;
    FieldCommandList8* channel;

    if (((cursor->unk420 >> 16) & 0xFFFF) == 0)
    {
        channel = &object->unk30;
    }
    else
    {
        channel = &object->unk250;
    }

    if (static_cast<FieldClass151490*>(channel->list)->func_00239880())
    {
        cursor->unk14 = 1.0f;
        return 0;
    }

    return 1;
}

/**
 * @brief Queue a motion target with the script duration.
 * @param cursor Script operands and channel-selection state.
 * @return Always one.
 */
extern "C" s32 func_001F0C00(FieldScriptCursorU32* cursor)
{
    float target = ((float*)cursor->current)[1];
    FieldClass151300* command = new FieldClass151300((float)*cursor->current, target);
    FieldContext14Commands* object = (FieldContext14Commands*)g_field_context_ref->context->unk14;
    FieldCommandList8* channel;

    if (((cursor->unk420 >> 16) & 0xFFFF) == 0)
    {
        channel = &object->unk30;
    }
    else
    {
        channel = &object->unk250;
    }

    channel->list->append_node(command, -1);
    return 1;
}

/**
 * @brief Queue planar movement from the script duration and magnitude.
 * @param cursor Script operands and channel-selection state.
 * @return Always one.
 */
extern "C" s32 func_001F0D20(FieldScriptCursorU32* cursor)
{
    float magnitude = ((float*)cursor->current)[1];
    FieldClass151320* command = new FieldClass151320((float)*cursor->current, magnitude);
    FieldContext14Commands* object = (FieldContext14Commands*)g_field_context_ref->context->unk14;
    FieldCommandList8* channel;

    if (((cursor->unk420 >> 16) & 0xFFFF) == 0)
    {
        channel = &object->unk30;
    }
    else
    {
        channel = &object->unk250;
    }

    channel->list->append_node(command, -1);
    return 1;
}

s32 func_001F0E40(void* unused)
{
    FieldContext14F0E40* context = (FieldContext14F0E40*)g_field_context_ref->context;
    u8* object = context->object;
    func_001FF400(object + 0x250);
    func_002099B0(reinterpret_cast<FieldClass1514D0*>(object + 0x30));
    return 1;
}

/**
 * @brief Test the default camera name and save motion state for other names.
 * @param cursor Script wait state.
 * @return Zero when the default name is active, otherwise one.
 */
extern "C" s32 func_001F0E80(FieldScriptCursorU32* cursor)
{
    FieldContextName36E* object = (FieldContextName36E*)g_field_context_ref->context->unk14;

    if (strcmp(object->unk35d, D_31A7E0) == 0)
    {
        cursor->unk14 = 1.0f;
        return 0;
    }

    func_00209B30(&object->unk30);
    func_001FF460((u8*)&object->unk250);
    return 1;
}

/**
 * @brief Clear the selected command list and motion track.
 * @param cursor Channel selection.
 * @return One.
 */
extern "C" s32 func_001F0F00(FieldScriptCursorU32* cursor)
{
    FieldContextMotionChannels* context = (FieldContextMotionChannels*)g_field_context_ref->context->unk14;
    FieldClass151460* channel;

    if (((cursor->unk420 >> 16) & 0xFFFF) == 0)
    {
        channel = &context->unk30;
    }
    else
    {
        channel = &context->unk250;
    }

    channel->unk04->func_001DD730();
    channel->unk04->unk78 = 0.0f;
    channel->unk81_0 = 0;
    channel->unk08->func_002DDA70();
    return 1;
}

void FieldClass15B900::func_002DDA70()
{
    FieldClass15B950::func_002DDA70();
    func_002DCD20();
}

/**
 * @brief Queue a command waiting to set the selected owner timer.
 * @param cursor Duration and channel selection.
 * @return One.
 */
extern "C" s32 func_001F0FC0(FieldScriptCursorU32* cursor)
{
    FieldClass1513E0* command = new FieldClass1513E0(*cursor->current);
    FieldContext14Commands* object = (FieldContext14Commands*)g_field_context_ref->context->unk14;
    FieldCommandList8* channel;

    if (((cursor->unk420 >> 16) & 0xFFFF) == 0)
    {
        channel = &object->unk30;
    }
    else
    {
        channel = &object->unk250;
    }

    channel->list->append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a command waiting for the selected motion receiver.
 * @param cursor Script operands and channel-selection state.
 * @return Always one.
 */
extern "C" s32 func_001F10B0(FieldScriptCursorU32* cursor)
{
    FieldClass151340* command = new FieldClass151340;
    FieldContext14Commands* object = (FieldContext14Commands*)g_field_context_ref->context->unk14;
    FieldCommandList8* channel;

    if (((cursor->unk420 >> 16) & 0xFFFF) == 0)
    {
        channel = &object->unk30;
    }
    else
    {
        channel = &object->unk250;
    }

    channel->list->append_node(command, -1);
    return 1;
}

extern "C" void func_001FF5A0(void* object, u32 key, u32 option);

extern "C" void func_001FF740(FieldClass150D00* object, FieldClass152430* target, FieldVec4B* position);

extern "C" void func_001FF680(FieldClass150D00* object, FieldClass152430* target, FieldVec4B* position);

/**
 * @brief Script command: set what the camera follows and how.
 * @param cursor Script operands.
 * @param count Operand count.
 * @return Always one.
 */
extern "C" s32 func_001F1190(FieldScriptCursorU32* cursor, u32 count)
{
    u32 key = *cursor->current++;
    u32 flags = *cursor->current++;
    FieldClass152410* camera = static_cast<FieldClass152410*>(g_field_context_ref->context->unk14);
    FieldClass1514D0* motion = &camera->unk30;
    FieldClass150D00* follow = &camera->unk250;
    u32 snap = flags & 2;

    func_001FF5A0(follow, key, snap != 0);

    switch (flags & 5)
    {
    case 1:
        camera->unk36e = 1;
        break;
    case 4:
    {
        camera->unk36e = 3;
        FieldVec4A motion_offset(0.0f, 0.0f, 0.0f, 0.0f);
        FieldVec4A follow_offset(0.0f, 0.0f, 0.0f, 0.0f);

        if (count > 2)
        {
            motion_offset.x = (float)(s32)*cursor->current++;
            motion_offset.y = (float)(s32)*cursor->current++;
            motion_offset.z = (float)(s32)*cursor->current++;
            follow_offset.x = (float)(s32)*cursor->current++;
            follow_offset.y = (float)(s32)*cursor->current++;
            follow_offset.z = (float)(s32)*cursor->current++;
        }

        motion->unk50 = motion_offset;
        follow->unk50 = follow_offset;

        if (snap)
        {
            FieldClass152430* target = follow->unka0;
            FieldVec4B position;
            func_001FF740(follow, target, &position);
            func_001FF680(follow, target, &position);
            follow->unk30 = reinterpret_cast<const FieldVec4A&>(position);
            follow->unk10 = reinterpret_cast<const FieldVec4A&>(position);
            func_0020A790(motion, target, &position);
            motion->unk30 = reinterpret_cast<const FieldVec4A&>(position);
            motion->unk10 = reinterpret_cast<const FieldVec4A&>(position);
            const FieldVec4B* base = reinterpret_cast<const FieldVec4B*>(&follow->unk10);
            FieldVec4B offset = reinterpret_cast<const FieldVec4B&>(motion->unk10) - *base;
            resident_sound_set_listener(g_sound, camera->unk308, 300.0f, 1000.0f);
        }

        break;
    }
    default:
        camera->unk36e = 0;
        resident_sound_set_listener(g_sound, motion->unk00, 300.0f, 1000.0f);
        break;
    }

    return 1;
}

/**
 * @brief Queue a command waiting to invoke the selected motion callback.
 * @param cursor Script operands and channel-selection state.
 * @return Always one.
 */
extern "C" s32 func_001F1410(FieldScriptCursorU32* cursor)
{
    FieldClass151400* command = new FieldClass151400;
    FieldContext14Commands* object = (FieldContext14Commands*)g_field_context_ref->context->unk14;
    FieldCommandList8* channel;

    if (((cursor->unk420 >> 16) & 0xFFFF) == 0)
    {
        channel = &object->unk30;
    }
    else
    {
        channel = &object->unk250;
    }

    channel->list->append_node(command, -1);
    return 1;
}

/**
 * @brief Queue scalar motion from the script duration and target.
 * @param cursor Script operands and channel-selection state.
 * @return Always one.
 */
extern "C" s32 func_001F14F0(FieldScriptCursorU32* cursor)
{
    float target = ((float*)cursor->current)[1];
    FieldClass151360* command = new FieldClass151360((float)*cursor->current, target);
    FieldContext14Commands* object = (FieldContext14Commands*)g_field_context_ref->context->unk14;
    FieldCommandList8* channel;

    if (((cursor->unk420 >> 16) & 0xFFFF) == 0)
    {
        channel = &object->unk30;
    }
    else
    {
        channel = &object->unk250;
    }

    channel->list->append_node(command, -1);
    return 1;
}

/**
 * @brief Queue scalar motion from the script duration and target.
 * @param cursor Script operands and channel-selection state.
 * @return Always one.
 */
extern "C" s32 func_001F1610(FieldScriptCursorU32* cursor)
{
    float target = ((float*)cursor->current)[1];
    FieldClass151380* command = new FieldClass151380((float)*cursor->current, target);
    FieldContext14Commands* object = (FieldContext14Commands*)g_field_context_ref->context->unk14;
    FieldCommandList8* channel;

    if (((cursor->unk420 >> 16) & 0xFFFF) == 0)
    {
        channel = &object->unk30;
    }
    else
    {
        channel = &object->unk250;
    }

    channel->list->append_node(command, -1);
    return 1;
}

/**
 * @brief Queue angular motion from the script duration and target.
 * @param cursor Script operands and channel-selection state.
 * @return Always one.
 */
extern "C" s32 func_001F1730(FieldScriptCursorU32* cursor)
{
    float target = 6.2831854820251465f * ((float)(s32)cursor->current[1] / 360.0f);
    FieldClass1513A0* command = new FieldClass1513A0((float)*cursor->current, target);
    FieldContext14Commands* object = (FieldContext14Commands*)g_field_context_ref->context->unk14;
    FieldCommandList8* channel;

    if (((cursor->unk420 >> 16) & 0xFFFF) == 0)
    {
        channel = &object->unk30;
    }
    else
    {
        channel = &object->unk250;
    }

    channel->list->append_node(command, -1);
    return 1;
}

/**
 * @brief Queue rotation from the script duration and target.
 * @param cursor Script operands and channel-selection state.
 * @return Always one.
 */
extern "C" s32 func_001F1880(FieldScriptCursorU32* cursor)
{
    float target = 6.2831854820251465f * ((float)(s32)cursor->current[1] / 360.0f);
    FieldClass1513C0* command = new FieldClass1513C0((float)*cursor->current, target);
    FieldContext14Commands* object = (FieldContext14Commands*)g_field_context_ref->context->unk14;
    FieldCommandList8* channel;

    if (((cursor->unk420 >> 16) & 0xFFFF) == 0)
    {
        channel = &object->unk30;
    }
    else
    {
        channel = &object->unk250;
    }

    channel->list->append_node(command, -1);
    return 1;
}

/**
 * @brief Copy scripted record and pair buffers into a queued command.
 * @param cursor Script operands and channel-selection state.
 * @return Always one.
 */
extern "C" s32 func_001F19D0(FieldScriptCursorU32* cursor)
{
    FieldClass151420* command = new FieldClass151420;
    s32 word_count = (s32)*cursor->current++;
    u32* source = cursor->current;
    s32 byte_count = word_count * sizeof(u32);
    command->unk1c = resident_heap_allocate(g_field_context_ref->context->unk6c, byte_count);

    if (command->unk1c != 0)
    {
        memcpy_guess(command->unk1c, source, byte_count);
        command->unk20 = word_count / 10;
    }

    cursor->current += word_count;
    u32* pairs;
    s32 pair_byte_count;
    s32 pair_word_count = (s32)*cursor->current++;

    if (pair_word_count > 0)
    {
        pair_byte_count = pair_word_count * sizeof(u32);
        float first = *(float*)cursor->current++;
        float second = *(float*)cursor->current++;
        pairs = cursor->current;
        command->unk24 = resident_heap_allocate(g_field_context_ref->context->unk6c, pair_byte_count);

        if (command->unk24 != 0)
        {
            memcpy_guess(command->unk24, pairs, pair_byte_count);
            command->unk30 = pair_word_count / 2;
            command->unk28 = first;
            command->unk2c = second;
        }
    }

    FieldContext14Commands* object = (FieldContext14Commands*)g_field_context_ref->context->unk14;
    FieldCommandList8* channel;

    if (((cursor->unk420 >> 16) & 0xFFFF) == 0)
    {
        channel = &object->unk30;
    }
    else
    {
        channel = &object->unk250;
    }

    channel->list->append_node(command, -1);
    return 1;
}



/**
 * @brief Queue a motion vector and its command flags.
 * @param cursor Script coordinates, flags, and channel selection.
 * @return Always one.
 */
extern "C" s32 func_001F1CD0(FieldScriptCursorU32* cursor)
{
    u8 flags = *(u8*)cursor->current++;
    FieldVec4A value;
    value.x = (float)*(s32*)cursor->current++;
    value.y = (float)*(s32*)cursor->current++;
    value.z = (float)*(s32*)cursor->current;
    FieldClass151440* command = new FieldClass151440(flags, value);
    FieldContext14Commands* object = (FieldContext14Commands*)g_field_context_ref->context->unk14;
    FieldCommandList8* channel;

    if (((cursor->unk420 >> 16) & 0xFFFF) == 0)
    {
        channel = &object->unk30;
    }
    else
    {
        channel = &object->unk250;
    }

    channel->list->append_node(command, -1);
    return 1;
}

/**
 * @brief Retain the operand record and its optional trailing flag.
 * @param cursor Current packed operand record.
 * @param count Operand count supplied by the dispatcher.
 * @return Always one.
 */
extern "C" s32 func_001F1E10(FieldScriptCursorBytes* cursor, u32 count)
{
    u32 value = 0;

    if (count > 4)
    {
        value = cursor->current[16];
    }

    u32 flags = (value != 0) | 0x2;
    func_00225790(g_field_context_ref->context->unk14, cursor->current, flags);
    return 1;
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
    func_001DD7B0();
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
void FieldClass150630::func_001DD7B0()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

/** @brief Destroy the queue object. */
FieldClass150650::~FieldClass150650()
{
}

/** @brief Unlink and add this object to the resident queue. */
void FieldClass150650::func_001DD7B0()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

extern "C" s32 func_001F2070(FieldScriptCursorF32* cursor)
{
    FieldPair57C* pair = (FieldPair57C*)func_0020F520(cursor);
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
extern "C" s32 func_001F20B0(FieldScriptCursorU32* cursor)
{
    FieldClass150060* head = (FieldClass150060*)g_field_context_ref->context->unk04;
    FieldClass150060* current = head;

    while (true)
    {
        current = current->unk08;

        if (head == current)
        {
            break;
        }

        FieldClass150F90* object = static_cast<FieldClass150F90*>(current);

        if (object->unk78 & 0x20)
        {
            object->func_002042A0((*cursor->current & 1) != 0);
        }
    }

    return 1;
}

/**
 * @brief Queue the selected channel with the script value and flags.
 * @param cursor Script operands and channel selection.
 * @return Always one.
 */
extern "C" s32 func_001F2140(FieldScriptCursorU32* cursor)
{
    func_0020F520(cursor);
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
extern "C" s32 func_001F2230(FieldScriptCursorU32* cursor)
{
    FieldClass150060* head = (FieldClass150060*)g_field_context_ref->context->unk04;
    FieldClass150060* current = head;

    while (true)
    {
        current = current->unk08;

        if (head == current)
        {
            break;
        }

        FieldClass150F90* object = static_cast<FieldClass150F90*>(current);

        if (object->unk78 & 0x20)
        {
            object->func_00204370((*cursor->current & 1) != 0, 1);
        }
    }

    return 1;
}

/**
 * @brief Queue the resource-key setting on the selected object's command list.
 * @param cursor Script operands and object selection.
 * @return Always one.
 */
extern "C" s32 func_001F22C0(FieldScriptCursorU32* cursor)
{
    FieldActorCommandState* owner = (FieldActorCommandState*)func_0020F520(cursor);
    FieldClass1526C0* object = new FieldClass1526C0((*cursor->current & 1) != 0, cursor->current + 1);

    if (object == 0)
    {
        cursor->unk14 = 1.0f;
        return 1;
    }

    owner->commands.append_node(object, -1);
    return 1;
}

extern "C" s32 func_001F23E0(FieldScriptCursorF32* cursor)
{
    FieldFloat1F8* state = (FieldFloat1F8*)func_0020F520(cursor);
    state->value = *cursor->current;
    return 1;
}

s32 func_001F2420(FieldScriptCursorU32* cursor)
{
    FieldContext18F2420* context = (FieldContext18F2420*)g_field_context_ref->context;

    if (context->target != 0)
    {
        func_00220150(context->target, (*cursor->current & 1) != 0);
    }

    return 1;
}

/**
 * @brief Queue the target word on the selected object's command list.
 * @param cursor Script operands and object selection.
 * @return Always one.
 */
extern "C" s32 func_001F2470(FieldScriptCursorU32* cursor)
{
    FieldActorCommandState* owner = (FieldActorCommandState*)func_0020F520(cursor);
    FieldClass152770* object = new FieldClass152770(*cursor->current);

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
extern "C" s32 func_001F2560(FieldScriptCursorU32* cursor)
{
    FieldActorCommandState* owner = (FieldActorCommandState*)func_0020F520(cursor);
    FieldClass152790* object = new FieldClass152790(*(float*)cursor->current);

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
extern "C" s32 func_001F2650(FieldScriptCursorU32* cursor, u32 count)
{
    FieldFlaggedListObject* list;
    FieldActorCommandState* owner;
    owner = (FieldActorCommandState*)func_0020F520(cursor);
    s32 enabled = (*cursor->current & 0x80000000) != 0;
    s32 index = 0;
    list = (FieldFlaggedListObject*)g_field_context_ref->context->unk04;

    while (index < count)
    {
        FieldFlaggedListObject* found = func_001DEE30(list, *(u16*)cursor->current, 0x800);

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
 * @param cursor Operand word and object selection.
 * @return Always one.
 */
extern "C" s32 func_001F2750(FieldScriptCursorU32* cursor)
{
    FieldActorCommandState* owner = (FieldActorCommandState*)func_0020F520(cursor);
    FieldClass1527B0* command = new FieldClass1527B0(*cursor->current);

    if (command == 0)
    {
        cursor->unk14 = 1.0f;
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
extern "C" s32 func_001F2840(FieldScriptCursorU32* cursor, u32 count)
{
    FieldDeferredQueues* queues = (FieldDeferredQueues*)g_field_context_ref->context->unk40;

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
            func_00201D70(resources, first, second, key);
            remaining -= 2;
        }
    }
    else if (key != 0xFFFFFFFF)
    {
        func_0021F900(context->callbacks, key, 0);
    }

    return 1;
}

/**
 * @brief Wait while the selected callback or a matching byte-buffer loader requires suspension.
 * @param cursor Script key operand.
 * @return Zero while waiting, otherwise one.
 */
extern "C" s32 func_001F29A0(FieldScriptCursorU32* cursor)
{
    u32 key = *cursor->current;
    FieldContextResourceManagers* context = (FieldContextResourceManagers*)g_field_context_ref->context;
    u8 status = func_0021F960(context->callbacks, key, 0);

    switch (status)
    {
    case 0xFE:
    {
        FieldResourceLoaderList* manager = static_cast<FieldResourceLoaderList*>(g_field_context_ref->context->unk30);
        FieldClass150060* node = reinterpret_cast<FieldClass150060*>(&static_cast<LibUpdateList&>(*manager));

        while (true)
        {
            node = node->unk08;

            if (reinterpret_cast<FieldClass150060*>(&static_cast<LibUpdateList&>(*manager)) == node)
            {
                break;
            }

            FieldClass152270* loader = static_cast<FieldClass152270*>(node);
            u8 kind = loader->get_load_kind();

            if (!kind && key == loader->unk38)
            {
                cursor->unk14 = 1.0f;
                return 0;
            }
        }

        return 1;
    }
    case 5:
        return 1;
    case 0xFF:
    {
        FieldResourceLoaderList* manager = static_cast<FieldResourceLoaderList*>(g_field_context_ref->context->unk30);
        FieldClass150060* node = reinterpret_cast<FieldClass150060*>(&static_cast<LibUpdateList&>(*manager));

        while (true)
        {
            node = node->unk08;

            if (reinterpret_cast<FieldClass150060*>(&static_cast<LibUpdateList&>(*manager)) == node)
            {
                break;
            }

            FieldClass152270* loader = static_cast<FieldClass152270*>(node);
            u8 kind = loader->get_load_kind();

            if (!kind && key == loader->unk38)
            {
                cursor->unk14 = 1.0f;
                return 0;
            }
        }
    }

        break;
    default:
        cursor->unk14 = 1.0f;
        return 0;
    }

    return 1;
}

/**
 * @brief Create and register the selected resource loader without advancing the operand.
 * @param cursor Script key operand.
 * @return Always one.
 */
extern "C" s32 func_001F2B00(FieldScriptCursorU32* cursor)
{
    s32 key = *cursor->current;
    FieldClass152220* loader = new FieldClass152220;
    func_0021F530(loader, key);
    FieldResourceLoaderList* manager = (FieldResourceLoaderList*)g_field_context_ref->context->unk30;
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
extern "C" void field_reset_scene_resource_requests(FieldRecords* state)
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

extern "C" s32 func_001F2EB0(FieldScriptCursorU32* cursor, u32 count)
{
    D_001B65B4 = *cursor->current;
    g_field_context_ref->context->unkd4 = *cursor->current;
    return 1;
}

extern "C" s32 func_001F2EE0(void* object) { return 1; }

extern "C" s32 func_001F2EF0(FieldScriptCursorS8* cursor)
{
    void* state = func_0020F520(cursor);
    func_00232090((FieldObject232090*)state, *cursor->current);
    return 1;
}

/**
 * @brief Queue a FieldClass1527D0 command with the operand word on the selected object.
 * @param cursor Operand word and object selection.
 * @return Always one.
 */
extern "C" s32 func_001F2F30(FieldScriptCursorU32* cursor)
{
    FieldActorCommandState* owner = (FieldActorCommandState*)func_0020F520(cursor);
    FieldClass1527D0* command = new FieldClass1527D0(*cursor->current);

    if (command == 0)
    {
        cursor->unk14 = 1.0f;
        return 1;
    }

    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Wrap a value into one period, keeping its sign.
 * @param value Value to wrap.
 * @param period Period length.
 * @return The value less its whole periods.
 */
static inline float field_wrap(float value, float period)
{
    s32 turns = value / period;
    return value - turns * period;
}

/**
 * @brief Move the selected actor to a keyed object's position and heading, optionally syncing their animation frames.
 * @param cursor Object key, flags, and object selection.
 * @return Always one.
 */
extern "C" s32 func_001F3020(FieldScriptCursorU32* cursor)
{
    FieldClass150EB0* actor = (FieldClass150EB0*)func_0020F520(cursor);
    u32 key = *cursor->current++;
    u32 flags = *cursor->current;
    FieldClass150EB0* other =
        (FieldClass150EB0*)func_001DEE30((FieldFlaggedListObject*)g_field_context_ref->context->unk04, key, 2);

    actor->func_00205710(&other->unk20);
    func_002274F0(actor, &other->unk30, 0.0f);

    if ((flags & 1) && (actor->unk78 & 8) && (other->unk78 & 8))
    {
        FieldClass150280* source = other->unk3a0->unk7c;
        FieldClass150280* target = actor->unk3a0->unk7c;
        float length = source->unk14->unk64;
        target->unk2c = field_wrap(source->unk2c, length);
    }

    return 1;
}

extern "C" s32 func_001F3120(FieldScriptCursorS32* cursor, u32 count)
{
    void* state = func_0020F520(cursor);

    if (*cursor->current == -1) {
        func_00232450(static_cast<FieldClass152F00*>(state));
    } else {
        for (u32 i = 0; i < count; ++i) {
            s32 value = *cursor->current++;
            func_00232520(static_cast<FieldClass152F00*>(state), value);
        }
    }

    return 1;
}

/**
 * @brief Queue a packed byte command on the selected object.
 * @param cursor Packed bytes and optional mask operands, and object selection.
 * @param count Number of operand words; the mask defaults to 3 without a second word.
 * @return Always one.
 */
extern "C" s32 func_001F31D0(FieldScriptCursorU32* cursor, u32 count)
{
    FieldActorCommandState* owner = (FieldActorCommandState*)func_0020F520(cursor);
    u32 value = *cursor->current++;
    u32 mask = 3;

    if (count > 1)
    {
        mask = *cursor->current;
    }

    FieldClass152810* command = new FieldClass152810(value, mask);

    if (command == 0)
    {
        cursor->unk14 = 1.0f;
        return 1;
    }

    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a FieldClass152830 command with the operand word on the selected object.
 * @param cursor Operand word and object selection.
 * @return Always one.
 */
extern "C" s32 func_001F32F0(FieldScriptCursorU32* cursor)
{
    FieldActorCommandState* owner = (FieldActorCommandState*)func_0020F520(cursor);
    FieldClass152830* command = new FieldClass152830(*cursor->current);

    if (command == 0)
    {
        cursor->unk14 = 1.0f;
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
 * @param script Script whose operand stream supplies the key, position, kind, flags, colour, ranges and cone.
 * @return Always one.
 */
extern "C" s32 func_001F33E0(FieldScriptObject151D40* script)
{
    FieldClass155580* actor = new FieldClass155580;

    if (!actor)
    {
        return 1;
    }

    LibLight* light = new FieldClass150670;

    if (!light)
    {
        return 1;
    }

    actor->unk70 = *script->unk548++;
    LibVector4 position;
    position.x = (float)(s32)*script->unk548++;
    position.y = (float)(s32)*script->unk548++;
    position.z = (float)(s32)*script->unk548++;
    light->set_translation_vector(&position);
    light->kind = *(const u8*)script->unk548;
    light->unk28b = *script->unk548++ >> 8;
    field_light_update_attenuation(light);
    light->mask = *script->unk548++;
    u32 flags = *script->unk548++;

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

    light->color.w = *(const float*)script->unk548++;
    u32 color = *script->unk548++;
    light->color.x = (float)(color & 0xFF) / 255.0f;
    light->color.y = (float)((color >> 8) & 0xFF) / 255.0f;
    light->color.z = (float)((color >> 16) & 0xFF) / 255.0f;
    float near = *(const float*)script->unk548++;
    light->unk268 = *(const float*)script->unk548++;
    field_light_update_attenuation(light);
    float range = *(const float*)script->unk548++;
    light->unk284 = *(const float*)script->unk548++;
    light->cone_angle = *(const float*)script->unk548++;
    func_004C9BA0(light);
    light->unk278 = *(const float*)script->unk548++;
    func_004C9BA0(light);
    light->unk274 = near;
    light->unk27c = range;
    field_light_update_attenuation(light);
    g_light_list->append_node(light, -1);
    actor->unk3a0 = light;
    actor->func_0024D730(light);
    ((LibUpdateList*)g_field_context_ref->context->unk04)->append_node(actor, -1);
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
 * @param cursor Restore mask operand and object selection.
 * @return Always one.
 */
extern "C" s32 func_001F3AD0(FieldScriptCursorU32* cursor)
{
    FieldActorCommandState* owner = (FieldActorCommandState*)func_0020F520(cursor);
    FieldClass152850* command = new FieldClass152850(*cursor->current);
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a FieldClass152870 command with the operand word on the selected object.
 * @param cursor Operand word and object selection.
 * @return Always one.
 */
extern "C" s32 func_001F3BA0(FieldScriptCursorU32* cursor)
{
    FieldActorCommandState* owner = (FieldActorCommandState*)func_0020F520(cursor);
    FieldClass152870* command = new FieldClass152870(*cursor->current);
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a FieldClass152890 command with four scalars and a converted word on the selected object.
 * @param cursor Scalar operands and object selection.
 * @return Always one.
 */
extern "C" s32 func_001F3C70(FieldScriptCursorU32* cursor)
{
    FieldActorCommandState* owner = (FieldActorCommandState*)func_0020F520(cursor);
    float first = *(float*)cursor->current++;
    float second = *(float*)cursor->current++;
    float third = *(float*)cursor->current++;
    float fourth = *(float*)cursor->current++;
    float fifth = *cursor->current;
    FieldClass152890* command = new FieldClass152890(first, second, third, fourth, fifth);
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue an attach-to-keyed-object command on the selected object.
 * @param cursor Key and name operands, and object selection.
 * @param count Number of operand words; without a name the name is cleared.
 * @return Always one.
 */
extern "C" s32 func_001F3DE0(FieldScriptCursorU32* cursor, u32 count)
{
    FieldClass150F90* owner = (FieldClass150F90*)func_0020F520(cursor);
    u32 key = *cursor->current++;

    if (owner->unk78 & 0x2000)
    {
        key |= 0x80000000;
    }

    FieldClass1528B0* command = new FieldClass1528B0(key, count > 1 ? (const char*)cursor->current : 0);
    ((FieldActorCommandState*)owner)->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a FieldClass1528D0 command with the operand word on the selected object.
 * @param cursor Operand word and object selection.
 * @return Always one.
 */
extern "C" s32 func_001F3F20(FieldScriptCursorU32* cursor)
{
    FieldActorCommandState* owner = (FieldActorCommandState*)func_0020F520(cursor);
    FieldClass1528D0* command = new FieldClass1528D0(*cursor->current);
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a FieldClass1528F0 command with the operand word on the selected object.
 * @param cursor Operand word and object selection.
 * @return Always one.
 */
extern "C" s32 func_001F3FF0(FieldScriptCursorU32* cursor)
{
    FieldActorCommandState* owner = (FieldActorCommandState*)func_0020F520(cursor);
    FieldClass1528F0* command = new FieldClass1528F0(*cursor->current);
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Clear the selected actor's animation key and second command list, then reset its state.
 * @param cursor Object selection.
 * @return Always one.
 */
extern "C" s32 func_001F40C0(FieldScriptCursorU32* cursor)
{
    FieldClass152F00* actor = (FieldClass152F00*)func_0020F520(cursor);
    actor->unk310.unk54 = -1;

    if (actor->unk384 != 0)
    {
        actor->unk384->func_001DD730();
    }

    actor->func_00202580();
    return 1;
}

/**
 * @brief Queue a FieldClass152910 command on the selected object.
 * @param cursor Operand word and object selection.
 * @return Always one.
 */
extern "C" s32 func_001F4120(FieldScriptCursorU32* cursor)
{
    FieldActorCommandState* owner = (FieldActorCommandState*)func_0020F520(cursor);
    FieldClass152910* command = new FieldClass152910;
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a FieldClass152930 reaction command on the selected object.
 * @param cursor Object selection.
 * @return Always one.
 */
extern "C" s32 func_001F41D0(FieldScriptCursorU32* cursor)
{
    FieldActorCommandState* owner = (FieldActorCommandState*)func_0020F520(cursor);
    FieldClass152930* command = new FieldClass152930;
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a FieldClass152950 command with four operand words on the selected object.
 * @param cursor Operands and object selection.
 * @return Always one.
 */
extern "C" s32 func_001F4280(FieldScriptCursorU32* cursor)
{
    FieldActorCommandState* owner = (FieldActorCommandState*)func_0020F520(cursor);
    u32 first = *cursor->current++;
    u32 second = *cursor->current++;
    u32 third = *cursor->current++;
    u32 fourth = *cursor->current++;
    FieldClass152950* command = new FieldClass152950(first, second, third, fourth);
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a FieldClass152970 command with two operand words on the selected object.
 * @param cursor Operands and object selection.
 * @return Always one.
 */
extern "C" s32 func_001F43B0(FieldScriptCursorU32* cursor)
{
    FieldActorCommandState* owner = (FieldActorCommandState*)func_0020F520(cursor);
    u32 first = *cursor->current++;
    u32 second = *cursor->current++;
    FieldClass152970* command = new FieldClass152970(first, second);
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a FieldClass152990 command with five operand words and an optional name on the selected object.
 * @param cursor Operands and object selection.
 * @param count Number of operand words.
 * @return Always one.
 */
extern "C" s32 func_001F44A0(FieldScriptCursorU32* cursor, u32 count)
{
    FieldActorCommandState* owner = (FieldActorCommandState*)func_0020F520(cursor);
    u32 first = *cursor->current++;
    u32 second = *cursor->current++;
    u32 third = *cursor->current++;
    u32 fourth = *cursor->current++;
    u32 fifth = *cursor->current++;
    const char* name = 0;

    if (count > 5)
    {
        name = (const char*)cursor->current;
    }

    FieldClass152990* command = new FieldClass152990(first, second, third, fourth, fifth, name);
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a FieldClass1529B0 rate command on the selected object.
 * @param cursor Operands and object selection.
 * @param count Number of operand words.
 * @return Always one.
 */
extern "C" s32 func_001F4640(FieldScriptCursorU32* cursor, u32 count)
{
    FieldActorCommandState* owner = (FieldActorCommandState*)func_0020F520(cursor);
    float rate = *(float*)cursor->current++;
    s32 mode = *cursor->current++;
    float target = count > 2 ? *(float*)cursor->current : 0.0f;
    FieldClass1529B0* command = new FieldClass1529B0(rate, mode, target);
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Set the selected actor's word at offset 0x5C0, or reset it and set its two bytes.
 * @param cursor First byte, second byte, optional word, and object selection.
 * @param count Number of operand words.
 * @return Always one.
 */
extern "C" s32 func_001F4770(FieldScriptCursorU32* cursor, u32 count)
{
    FieldClass152F00* actor = (FieldClass152F00*)func_0020F520(cursor);

    if (actor == 0 || !(actor->unk78 & 8))
    {
        return 1;
    }

    s32 first = *cursor->current++;
    s32 second = *cursor->current++;
    s32 word = -1;

    if (count > 2)
    {
        word = *cursor->current;
    }

    if (word != -1)
    {
        actor->unk5c0 = word;
    }
    else
    {
        actor->unk5c0 = -1;

        if (first >= 0)
        {
            actor->unk5c9 = first;
        }

        if (second >= 0)
        {
            actor->unk5ca = second;
        }
    }

    return 1;
}

extern "C" s32 func_001F4840(FieldScriptCursorS32* cursor)
{
    FieldByte5C8* state = (FieldByte5C8*)func_0020F520(cursor);
    state->value = *cursor->current;
    return 1;
}

/**
 * @brief Queue a FieldClass1529D0 command with a word and two scalars on the selected object.
 * @param cursor Operands and object selection.
 * @return Always one.
 */
extern "C" s32 func_001F4880(FieldScriptCursorU32* cursor)
{
    FieldActorCommandState* owner = (FieldActorCommandState*)func_0020F520(cursor);
    u32 value = *cursor->current++;
    float first = *(float*)cursor->current++;
    float second = *cursor->current;
    FieldClass1529D0* command = new FieldClass1529D0(value, first, second);
    owner->commands.append_node(command, -1);
    return 1;
}

extern "C" s32 func_001F49C0(FieldScriptCursorU32* cursor)
{
    FieldFlags208* state = (FieldFlags208*)func_0020F520(cursor);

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
 * @param cursor Operands and object selection.
 * @return Always one.
 */
extern "C" s32 func_001F4A40(FieldScriptCursorU32* cursor)
{
    FieldActorCommandState* owner = (FieldActorCommandState*)func_0020F520(cursor);
    u32 value = *cursor->current++;
    FieldVec4A vector;
    vector.x = *(float*)cursor->current++;
    vector.y = *(float*)cursor->current++;
    vector.z = *(float*)cursor->current;
    FieldClass1529F0* command = new FieldClass1529F0(value, vector);
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a FieldClass152A10 command on the selected object, defaulting its scalar to the object's.
 * @param cursor Operands and object selection.
 * @param count Number of operand words.
 * @return Always one.
 */
extern "C" s32 func_001F4B60(FieldScriptCursorU32* cursor, u32 count)
{
    FieldActorCommandState* owner = (FieldActorCommandState*)func_0020F520(cursor);
    float second = *cursor->current++;
    float first;

    if (count > 1)
    {
        first = *(float*)cursor->current++;
    }
    else
    {
        first = owner->unk390;
    }

    FieldClass152A10* command = new FieldClass152A10(first, second);
    owner->commands.append_node(command, -1);
    return 1;
}

extern "C" s32 func_001F4CA0(FieldScriptVec* cursor)
{
    FieldSourceVec* state = (FieldSourceVec*)func_0020F520(cursor);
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
inline FieldClass152A30::FieldClass152A30(bool flag, float amount, const FieldVec4A& direction)
{
    unk18 = 0x100A6;
    this->flag = flag;
    this->amount = amount;
    this->direction = direction;
    this->direction.w = 1.0f;
    func_004CF640(&this->direction.x);
}

/**
 * @brief Queue a FieldClass152A30 push command on the selected object.
 * @param cursor Flag, optional amount and direction, and object selection.
 * @param count Number of operand words.
 * @return Always one.
 */
extern "C" s32 func_001F4CF0(FieldScriptCursorU32* cursor, u32 count)
{
    FieldActorCommandState* owner = (FieldActorCommandState*)func_0020F520(cursor);
    bool flag = *cursor->current++ != 0;
    float amount = 0.0f;
    FieldVec4A direction(0.0f, 0.0f, 0.0f, 0.0f);

    if (count > 1)
    {
        float* operands = (float*)cursor->current;
        amount = operands[0];
        direction.x = operands[1];
        direction.y = operands[2];
        direction.z = operands[3];
    }

    FieldClass152A30* command = new FieldClass152A30(flag, amount, direction);
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a FieldClass152A50 command with the operand flags on the selected object.
 * @param cursor Operands and object selection.
 * @return Always one.
 */
extern "C" s32 func_001F4E60(FieldScriptCursorU32* cursor)
{
    FieldActorCommandState* owner = (FieldActorCommandState*)func_0020F520(cursor);
    FieldClass152A50* command = new FieldClass152A50(*cursor->current);
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a FieldClass152A70 command with the operand word on the selected object.
 * @param cursor Operands and object selection.
 * @return Always one.
 */
extern "C" s32 func_001F4F30(FieldScriptCursorU32* cursor)
{
    FieldActorCommandState* owner = (FieldActorCommandState*)func_0020F520(cursor);
    FieldClass152A70* command = new FieldClass152A70(*cursor->current);
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a FieldClass152A90 command on the selected object; a zero duration becomes effectively endless.
 * @param cursor Operands and object selection.
 * @param count Number of operand words.
 * @return Always one.
 */
extern "C" s32 func_001F5000(FieldScriptCursorU32* cursor, u32 count)
{
    FieldActorCommandState* owner = (FieldActorCommandState*)func_0020F520(cursor);
    u32 value = *cursor->current++;
    float duration = 500.0f;
    float first = 1.0f;
    float second = first;

    if (count > 1)
    {
        duration = *cursor->current++;

        if (duration == 0.0f)
        {
            duration = 9999999.0f;
        }

        if (count > 2)
        {
            first = *(float*)cursor->current++;

            if (count > 3)
            {
                second = *(float*)cursor->current;
            }
        }
    }

    FieldClass152A90* command = new FieldClass152A90(value, duration, first, second);
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a FieldClass152AD0 command on the selected object.
 * @param cursor Object selection.
 * @return Always one.
 */
extern "C" s32 func_001F51B0(FieldScriptCursorU32* cursor)
{
    FieldActorCommandState* owner = (FieldActorCommandState*)func_0020F520(cursor);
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
 * @param cursor Optional start colour, end colour, duration, and object selection.
 * @param count Number of operand words; fewer than three starts from the object's colour.
 * @return Always one.
 */
extern "C" s32 func_001F5260(FieldScriptCursorU32* cursor, u32 count)
{
    FieldActorCommandState* owner = (FieldActorCommandState*)func_0020F520(cursor);
    FieldVec4A from;
    FieldVec4A to;

    if (count > 2)
    {
        read_packed_color(cursor, from);
    }
    else
    {
        from = owner->unk60;
    }

    read_packed_color(cursor, to);
    float duration = *cursor->current;
    FieldClass152AF0* command = new FieldClass152AF0(from, to, duration);
    owner->commands.append_node(command, -1);
    return 1;
}
#pragma pop

/**
 * @brief Queue a FieldClass152B50 command with the optional operand word on the selected object.
 * @param cursor Operands and object selection.
 * @param count Number of operand words.
 * @return Always one.
 */
extern "C" s32 func_001F5650(FieldScriptCursorU32* cursor, u32 count)
{
    FieldActorCommandState* owner = (FieldActorCommandState*)func_0020F520(cursor);
    u32 value = 0;

    if (count)
    {
        value = *cursor->current;
    }

    FieldClass152B50* command = new FieldClass152B50(value);
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a FieldClass152B70 command on the selected object.
 * @param cursor Object selection.
 * @return Always one.
 */
extern "C" s32 func_001F5730(FieldScriptCursorU32* cursor)
{
    FieldActorCommandState* owner = (FieldActorCommandState*)func_0020F520(cursor);
    FieldClass152B70* command = new FieldClass152B70;
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a FieldClass152B90 command with the optional operand word on the selected object.
 * @param cursor Operands and object selection.
 * @param count Number of operand words.
 * @return Always one.
 */
extern "C" s32 func_001F57E0(FieldScriptCursorU32* cursor, u32 count)
{
    FieldActorCommandState* owner = (FieldActorCommandState*)func_0020F520(cursor);
    u32 value = 0;

    if (count)
    {
        value = *cursor->current;
    }

    FieldClass152B90* command = new FieldClass152B90(value);
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a FieldClass152BB0 command with the operand word on the selected object.
 * @param cursor Operands and object selection.
 * @return Always one.
 */
extern "C" s32 func_001F58C0(FieldScriptCursorU32* cursor)
{
    FieldActorCommandState* owner = (FieldActorCommandState*)func_0020F520(cursor);
    FieldClass152BB0* command = new FieldClass152BB0(*cursor->current);
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a FieldClass152BD0 command with the operand word on the selected object.
 * @param cursor Operands and object selection.
 * @return Always one.
 */
extern "C" s32 func_001F5990(FieldScriptCursorU32* cursor)
{
    FieldActorCommandState* owner = (FieldActorCommandState*)func_0020F520(cursor);
    FieldClass152BD0* command = new FieldClass152BD0(*cursor->current);
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a FieldClass152B10 command on the selected object.
 * @param cursor Object selection.
 * @return Always one.
 */
extern "C" s32 func_001F5A60(FieldScriptCursorU32* cursor)
{
    FieldActorCommandState* owner = (FieldActorCommandState*)func_0020F520(cursor);
    FieldClass152B10* command = new FieldClass152B10;
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a FieldClass152B30 command with an angle in degrees and two scalars on the selected object.
 * @param cursor Operands and object selection.
 * @return Always one.
 */
extern "C" s32 func_001F5B10(FieldScriptCursorU32* cursor)
{
    FieldActorCommandState* owner = (FieldActorCommandState*)func_0020F520(cursor);
    float angle = *cursor->current++ * 6.2831855f / 360.0f;
    float first = *(float*)cursor->current++;
    float second = *(float*)cursor->current;
    FieldClass152B30* command = new FieldClass152B30(angle, first, second);
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a FieldClass152BF0 command on the selected object.
 * @param cursor Object selection.
 * @return Always one.
 */
extern "C" s32 func_001F5C70(FieldScriptCursorU32* cursor)
{
    FieldActorCommandState* owner = (FieldActorCommandState*)func_0020F520(cursor);
    FieldClass152BF0* command = new FieldClass152BF0;
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a FieldClass152E30 timer command on the selected object's second command list.
 * @param cursor Timer operand and object selection.
 * @return Always one.
 */
extern "C" s32 func_001F5D20(FieldScriptCursorU32* cursor)
{
    FieldActorCommandState* owner = (FieldActorCommandState*)func_0020F520(cursor);
    FieldClass152E30* command = new FieldClass152E30(*cursor->current);
    owner->unk384->append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a FieldClass152C10 command on the selected object.
 * @param cursor Object selection.
 * @return Always one.
 */
extern "C" s32 func_001F5E20(FieldScriptCursorU32* cursor)
{
    FieldActorCommandState* owner = (FieldActorCommandState*)func_0020F520(cursor);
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
extern "C" s32 func_001F5ED0(FieldScriptCursorU32* cursor, u32 count)
{
    FieldActorCommandState* owner = (FieldActorCommandState*)func_0020F520(cursor);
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
 * @param cursor Operands and object selection.
 * @param count Number of operand words.
 * @return Zero while the actor is busy or has no animation list, otherwise one.
 */
extern "C" s32 func_001F5FB0(FieldScriptCursorU32* cursor, u32 count)
{
    FieldClass152F00* owner = (FieldClass152F00*)func_0020F520(cursor);

    if (!owner->func_00204420() && !owner->unk5cd_2)
    {
        cursor->unk14 = 1.0f;
        return 0;
    }

    if (!owner->unk384)
    {
        cursor->unk14 = 1.0f;
        return 0;
    }

    owner->unk384->func_001DD730();
    count /= 5;

    for (u32 i = 0; i < count; i++)
    {
        s32 mode = *cursor->current++;
        u32 key = *cursor->current++;
        float speed = *(float*)cursor->current++;
        float start = *(float*)cursor->current++;
        float blend = *(float*)cursor->current++;
        FieldClass150D30* animation = new FieldClass150D30(key, mode, speed, start, blend, 0.0f, 0);
        FieldClass1527F0* command = new FieldClass1527F0(animation);

        if (!command)
        {
            return 1;
        }

        owner->unkc4.append_node(command, -1);
    }

    return 1;
}

/**
 * @brief Queue a FieldClass152AB0 command with a word, a flag and an optional scalar on the selected object.
 * @param cursor Operands and object selection.
 * @param count Number of operand words.
 * @return Always one.
 */
extern "C" s32 func_001F6270(FieldScriptCursorU32* cursor, u32 count)
{
    FieldActorCommandState* owner = (FieldActorCommandState*)func_0020F520(cursor);
    u32 value = *cursor->current++;
    bool flag = *cursor->current++ != 0;
    float scalar = 0.0f;

    if (count > 2)
    {
        scalar = *(float*)cursor->current++;
    }

    FieldClass152AB0* command = new FieldClass152AB0(value, scalar, flag);
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a FieldClass152CB0 command with optional scalars and point list on the selected object.
 * @param cursor Operands and object selection.
 * @param count Number of operand words.
 * @return Always one.
 */
extern "C" s32 func_001F63A0(FieldScriptCursorU32* cursor, u32 count)
{
    FieldActorCommandState* owner = (FieldActorCommandState*)func_0020F520(cursor);
    u32 value = *cursor->current++;
    float first = 0.0f;
    float second = first;
    float third = first;
    u32 point_count = 0;
    u32* points = 0;

    if (count > 1)
    {
        first = *cursor->current++;
        second = *(float*)cursor->current++;
        third = *cursor->current++;

        if (count > 4)
        {
            points = cursor->current;
            point_count = (count - 4) / 3;
        }
    }

    FieldClass152CB0* command = new FieldClass152CB0(value, first, second, third, point_count, points);
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a FieldClass152CD0 move-to-point command on the selected object.
 * @param cursor Operands and object selection.
 * @return Always one.
 */
extern "C" s32 func_001F65A0(FieldScriptCursorU32* cursor)
{
    FieldActorCommandState* owner = (FieldActorCommandState*)func_0020F520(cursor);
    float* operands = (float*)cursor->current;
    float duration = ((u32*)operands)[3];
    FieldClass152CD0* command = new FieldClass152CD0(operands[0], operands[1], operands[2], duration);
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a FieldClass152CF0 command with a word, a duration and an optional vector on the selected object.
 * @param cursor Operands and object selection.
 * @param count Number of operand words.
 * @return Always one.
 */
extern "C" s32 func_001F66D0(FieldScriptCursorU32* cursor, u32 count)
{
    FieldActorCommandState* owner = (FieldActorCommandState*)func_0020F520(cursor);
    u32 value = *cursor->current++;
    float duration = *cursor->current++ / 60.0f;
    FieldVec4A vector(0.0f, 0.0f, 0.0f, 0.0f);

    if (count > 2)
    {
        vector.x = *(float*)cursor->current++;
        vector.y = *(float*)cursor->current++;
        vector.z = *(float*)cursor->current;
    }

    FieldClass152CF0* command = new FieldClass152CF0(value, duration, vector);
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a FieldClass152D10 turn towards a heading or a direction on the selected object.
 * @param cursor Heading or direction, duration, and object selection.
 * @param count Number of operand words; two selects the heading form.
 * @return Always one.
 */
extern "C" s32 func_001F6870(FieldScriptCursorU32* cursor, u32 count)
{
    FieldActorCommandState* owner = (FieldActorCommandState*)func_0020F520(cursor);
    FieldClass152D10* command;

    if (count == 2)
    {
        float heading = (3.1415927f * (2.0f * (float)*(s32*)cursor->current++)) / 360.0f;
        float duration = *cursor->current;
        command = new FieldClass152D10(heading, duration);
    }
    else
    {
        FieldVec4A direction;
        direction.x = *(float*)cursor->current++;
        direction.y = *(float*)cursor->current++;
        direction.z = *(float*)cursor->current++;
        direction.w = 0.0f;
        float duration = *cursor->current++;

        if (count > 4)
        {
            direction.w = *(float*)cursor->current++;
        }

        command = new FieldClass152D10(direction, duration);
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
 * @param cursor Operands and object selection.
 * @return Always one.
 */
extern "C" s32 func_001F6B30(FieldScriptCursorU32* cursor)
{
    FieldActorCommandState* owner = (FieldActorCommandState*)func_0020F520(cursor);
    FieldClass152D30* command = new FieldClass152D30((*cursor->current * 100) / 3600.0f * frame_seconds_at(&g_frame_seconds));
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a FieldClass152D50 command with three integer components on the selected object.
 * @param cursor Operands and object selection.
 * @return Always one.
 */
extern "C" s32 func_001F6C50(FieldScriptCursorU32* cursor)
{
    FieldActorCommandState* owner = (FieldActorCommandState*)func_0020F520(cursor);
    FieldClass152D50* command = new FieldClass152D50(((s32*)cursor->current)[0], ((s32*)cursor->current)[1], ((s32*)cursor->current)[2]);
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a FieldClass152D70 command with the operand offset on the selected object.
 * @param cursor Operands and object selection.
 * @return Always one.
 */
extern "C" s32 func_001F6D40(FieldScriptCursorU32* cursor)
{
    FieldActorCommandState* owner = (FieldActorCommandState*)func_0020F520(cursor);
    FieldClass152D70* command = new FieldClass152D70(*cursor->current);
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a FieldClass152D90 mode command with the parameters its mode uses on the selected object.
 * @param cursor Mode, its parameters, and object selection.
 * @param count Number of operand words.
 * @return Always one.
 */
extern "C" s32 func_001F6E10(FieldScriptCursorU32* cursor, u32 count)
{
    FieldActorCommandState* owner = (FieldActorCommandState*)func_0020F520(cursor);
    FieldClass152D90* command;
    s32 mode = *cursor->current++;

    switch (mode)
    {
    case 0:
        command = new FieldClass152D90(mode);
        break;
    case 1:
    {
        float scalar = *(float*)cursor->current++;
        float x = *(s32*)cursor->current++;
        float y = *(s32*)cursor->current++;
        float z = *(s32*)cursor->current++;
        float w = *cursor->current++;
        float first = 0.0f;
        float second = -30.0f;

        if (count > 6)
        {
            first = *cursor->current++;

            if (count > 7)
            {
                second = *(s32*)cursor->current;
            }
        }

        command = new FieldClass152D90(mode, scalar, x, y, z, w, first, second);
        break;
    }
    case 2:
    {
        float scalar = *(float*)cursor->current++;
        u32 word = *cursor->current++;
        float first = *cursor->current++;
        FieldVec4A vector(0.0f, 0.0f, 0.0f, 0.0f);
        float second = 3.4028235e+38f;

        if (count > 4)
        {
            second = *cursor->current++;

            if (count > 5)
            {
                vector.x = *(float*)cursor->current++;
                vector.y = *(float*)cursor->current++;
                vector.z = *(float*)cursor->current++;
            }
        }

        command = new FieldClass152D90(mode, scalar, word, first, second, vector);
        break;
    }
    }

    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a FieldClass152DB0 command with the optional operand flags on the selected object.
 * @param cursor Operands and object selection.
 * @param count Number of operand words.
 * @return Always one.
 */
extern "C" s32 func_001F72A0(FieldScriptCursorU32* cursor, u32 count)
{
    FieldActorCommandState* owner = (FieldActorCommandState*)func_0020F520(cursor);
    u32 flags;

    if (count)
    {
        flags = *cursor->current;
    }
    else
    {
        flags = 1;
    }

    FieldClass152DB0* command = new FieldClass152DB0(flags);
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a FieldClass152C50 command with the operand byte on the selected object.
 * @param cursor Operands and object selection.
 * @return Always one.
 */
extern "C" s32 func_001F73A0(FieldScriptCursorU32* cursor)
{
    FieldActorCommandState* owner = (FieldActorCommandState*)func_0020F520(cursor);
    FieldClass152C50* command = new FieldClass152C50(*cursor->current);
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Copy scripted records into a command attached to the selected actor.
 * @param cursor Script cursor and actor-selection state.
 * @param word_count Number of record words to copy.
 * @return Always one.
 */
extern "C" s32 func_001F7470(FieldScriptCursorU32* cursor, s32 word_count)
{
    FieldActorCommandState* actor = (FieldActorCommandState*)func_0020F520(cursor);
    FieldClass152C70* command = new FieldClass152C70;
    u32* source = cursor->current;
    s32 byte_count = word_count * 4;
    command->unk1c = resident_heap_allocate(g_field_context_ref->context->unk6c, byte_count);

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
extern "C" s32 func_001F75C0(FieldScriptCursorU32* cursor, u32 count)
{
    FieldActorCommandState* actor = (FieldActorCommandState*)func_0020F520(cursor);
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

    FieldClass152C90* command = new FieldClass152C90(setting, value);
    actor->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Clear the actor's commands and attached scalar track.
 * @param cursor Script cursor selecting the actor.
 * @return Always one.
 */
extern "C" s32 func_001F7690(FieldScriptCursorU32* cursor)
{
    FieldClass152430* actor = (FieldClass152430*)func_0020F520(cursor);
    actor->func_00203A30();

    if (actor->unk144)
    {
        actor->unk144->func_002DDA70();
    }

    return 1;
}

/**
 * @brief Clear the actor command queue and mark its state flag when required.
 * @param actor Actor command state.
 */
extern "C" void func_001F76F0(FieldActorCommandState* actor)
{
    actor->commands.func_001DD730();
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
        ((FieldScriptCursorU32*)g_field_context_ref->context->unk38)->unk14 = 1.0f;
    }
    else
    {
        lib_object_detach_owner(this);
        func_001DD7B0();
    }
}

/**
 * @brief Queue a callback while resident actors have pending commands.
 * @param cursor Script cursor supplying the callback scalar and receiving the wait value.
 * @return Always one.
 */
extern "C" s32 func_001F7850(FieldScriptCursorU32* cursor)
{
    FieldClass150650* command = new FieldClass150650;
    command->unk1c = (float)*cursor->current;

    if (field_actor_commands_pending())
    {
        ((FieldClass151D40*)cursor)->append_node(command, -1);
        cursor->unk14 = 1.0f;
    }
    else
    {
        command->func_001DD7B0();
    }

    return 1;
}



/**
 * @brief Wait while the selected actor has command-list activity.
 * @param cursor Script cursor selecting the actor.
 * @return Zero while waiting, otherwise one.
 */
extern "C" s32 func_001F7A90(FieldScriptCursorU32* cursor)
{
    FieldActorCommandState* actor = (FieldActorCommandState*)func_0020F520(cursor);

    if (!actor)
    {
        return 1;
    }

    if (actor->test_unk5cd() && actor->commands.func_00239880())
    {
        cursor->unk14 = 1.0f;
        return 0;
    }

    return 1;
}

s32 func_001F7B40(void* cursor)
{
    void* object = func_0020F520(cursor);
    func_001DEDF0(g_field_context_ref->context->unk04, object);
    return 1;
}

/**
 * @brief Queue a command waiting for the selected actor's state bit.
 * @param cursor Script cursor selecting the actor.
 * @return Always one.
 */
extern "C" s32 func_001F7B80(FieldScriptCursorU32* cursor)
{
    FieldActorCommandState* actor = (FieldActorCommandState*)func_0020F520(cursor);
    FieldClass152DD0* command = new FieldClass152DD0;
    actor->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a scalar interpolation command for the selected actor.
 * @param cursor Script cursor selecting the actor and supplying the command words.
 * @return Always one.
 */
extern "C" s32 func_001F7C30(FieldScriptCursorU32* cursor)
{
    FieldActorCommandState* actor = (FieldActorCommandState*)func_0020F520(cursor);
    float value = *(float*)cursor->current++;
    u32 word = *cursor->current++;
    float duration = *cursor->current;
    FieldClass152DF0* command = new FieldClass152DF0(value, word, duration);
    actor->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue removal of the selected actor and set its request flag.
 * @param cursor Script cursor selecting the actor.
 * @return Always one.
 */
extern "C" s32 func_001F7D10(FieldScriptCursorU32* cursor)
{
    FieldActorCommandState* actor = (FieldActorCommandState*)func_0020F520(cursor);
    FieldClass152E10* command = new FieldClass152E10;
    actor->commands.append_node(command, -1);
    actor->unk8d_1 = 1;
    return 1;
}

/**
 * @brief Queue a timer update for the selected actor's command list.
 * @param cursor Script cursor selecting the actor and supplying the timer word.
 * @return Always one.
 */
extern "C" s32 func_001F7DE0(FieldScriptCursorU32* cursor)
{
    FieldActorCommandState* actor = (FieldActorCommandState*)func_0020F520(cursor);
    FieldClass152E30* command = new FieldClass152E30((float)*cursor->current);
    actor->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Create an actor at the script coordinates or a matching resident position.
 * @param cursor Script cursor supplying the actor key and coordinates.
 * @return Always one.
 */
extern "C" s32 func_001F7EE0(FieldScriptCursorU32* cursor)
{
    s32 count;
    FieldClass1570D0* actor = new FieldClass1570D0;

    if (!actor)
    {
        return 1;
    }

    actor->unk70 = *cursor->current++;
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

            if (entry.key == actor->unk70)
            {
                position = entry.vector();
                position.w = 1.0f;
                break;
            }
        }
    }

    actor->func_00205710(&position);
    ((LibUpdateList*)g_field_context_ref->context->unk04)->append_node(actor, -1);
    return 1;
}

/**
 * @brief Create a named actor once the resident timer allows the operation.
 * @param cursor Script cursor supplying the key and name.
 * @return One when the actor was queued, zero while waiting.
 */
extern "C" s32 func_001F80E0(FieldScriptCursorU32* cursor)
{
    FieldResidentTimer90* state = (FieldResidentTimer90*)g_field_context_ref->context->unk08->current_object;

    if (state && state->unk90 <= 0.0f)
    {
        u32 key = *cursor->current++;
        char name[17];
        strncpy_guess(name, (const char*)cursor->current, 16);
        name[16] = 0;
        FieldClass155580* actor = new FieldClass155580;
        actor->unk70 = key;
        actor->func_0024D1C0(name);
        ((LibUpdateList*)g_field_context_ref->context->unk04)->append_node(actor, -1);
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
extern "C" s32 func_001F8230(FieldScriptCursorU32* cursor)
{
    FieldClass150F90* focus = g_field_context_ref->context->unk08->current_object;

    if (!focus || !focus->func_00204420())
    {
        cursor->unk14 = 1.0f;
        return 0;
    }

    u32 key = *cursor->current++;
    float first = *(float*)cursor->current++;
    float duration = (float)(s32)*cursor->current++;
    u32 mask = *cursor->current++;
    const char* name = (const char*)cursor->current;
    FieldClass153400* actor = new FieldClass153400;
    actor->unk70 = key;

    if (actor->func_0024BE00(name, first, mask, duration))
    {
        if (!func_002CAE30())
        {
            cursor->unk14 = 1.0f;
            return 1;
        }

        ((LibUpdateList*)g_field_context_ref->context->unk04)->append_node(actor, -1);
    }
    else
    {
        actor->func_001DD7B0();
    }

    return 1;
}

/**
 * @brief Create a named actor when the resident timer allows it.
 * @param cursor Script cursor supplying the actor key, name and optional flags.
 * @param count Number of script operands.
 * @return One when the actor was queued, zero while waiting.
 */
extern "C" s32 func_001F83A0(FieldScriptCursorU32* cursor, u32 count)
{
    FieldClass150F90* focus = g_field_context_ref->context->unk08->current_object;

    if (focus && focus->unk90 <= 0.0f)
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

        FieldClass1535B0* actor = new FieldClass1535B0;
        actor->func_0024D1C0(name);
        actor->unk70 = key;

        if (flags & 0x1)
        {
            actor->unk334_2 = 1;
        }

        ((LibUpdateList*)g_field_context_ref->context->unk04)->append_node(actor, -1);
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
extern "C" s32 func_001F84D0(FieldScriptCursorU32* cursor, FieldClass152F00* actor, u32 count, FieldClass150F90* previous)
{
    actor->unk70 = *cursor->current++;
    s32 key = *cursor->current++;
    actor->unk74 = key;
    FieldVec4A position;
    position.x = (float)(s32)*cursor->current++;
    position.y = (float)(s32)*cursor->current++;
    position.z = (float)(s32)*cursor->current++;
    float heading = (3.1415927f * (2.0f * (float)*cursor->current++)) / 360.0f;
    s32 selected = count > 6 ? *cursor->current++ : key;
    actor->unk3ac = selected;
    actor->unk3b0 = selected;
    u32 flags = count > 7 ? *cursor->current++ : 0;

    if (flags & 0x1)
    {
        actor->unk5cd_2 = 1;
    }
    else
    {
        func_002019C0(g_field_context_ref->context->unk2c, key, key, 1);

        if (flags & 0x20)
        {
            D_001B6510 = 1;
        }

        if (!actor->func_00204A10(key))
        {
            D_001B6510 = 0;
            return 0;
        }

        D_001B6510 = 0;
        actor->func_00202580();
    }

    if (flags & 0x4)
    {
        actor->unk204 |= 0x4;
    }

    if (flags & 0x8)
    {
        actor->unk204 |= 0x80000;
    }

    if (flags & 0x10)
    {
        actor->unk8d_0 = 1;
    }

    FieldRuntimePositions* section = (FieldRuntimePositions*)resident_find_entry(resident_get_entry_table(resident_get_system()), 6);

    if (section->mode == 1)
    {
        s32 size = section->count;

        for (s32 index = 0; index < size; ++index)
        {
            const FieldRuntimePosition16& entry = section->positions[index];

            if (entry.key == actor->unk70)
            {
                position = entry.vector();
                position.w = 1.0f;
                break;
            }
        }
    }

    actor->func_00205710(&position);
    func_00227610(actor, heading, 0.0f);
    ((LibUpdateList*)g_field_context_ref->context->unk04)->append_node(actor, -1);
    return 1;
}

// TODO: The game calls the constructor's inline helpers here instead of inlining them, which only an inline depth of
// one reproduces.
#pragma push
#pragma inline_depth(1)
/**
 * @brief Create a FieldClass152FE0 actor unless its event flag is set or a previously selected actor is waiting.
 * @param cursor Script cursor supplying the actor setup operands.
 * @param count Number of operands supplied; a ninth operand selects the event flag.
 * @return Zero while the previous actor is waiting, otherwise one.
 */
extern "C" s32 func_001F87F0(FieldScriptCursorU32* cursor, u32 count)
{
    s32 flag = -1;

    if (count > 8)
    {
        flag = cursor->current[8];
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

    FieldClass150F90* previous = (FieldClass150F90*)func_001DDF50((FieldFlaggedListObject*)g_field_context_ref->context->unk04, cursor->current[1]);

    if (previous && !(previous->unk90 <= 0.0f))
    {
        cursor->unk14 = 1.0f;
        return 0;
    }

    FieldClass152FE0* actor = new FieldClass152FE0;

    if (!func_001F84D0(cursor, actor, count, previous))
    {
        actor->func_001DD7B0();
    }

    actor->unk204 |= 0x80;
    actor->unk698 = flag;
    actor->unk670.set(actor->unk20);
    return 1;
}
#pragma pop

/**
 * @brief Create an actor once a previously selected actor is ready.
 * @param cursor Script cursor supplying the actor setup operands.
 * @param count Number of operands supplied.
 * @return Zero while the previous actor is waiting, otherwise one.
 */
extern "C" s32 func_001F8AE0(FieldScriptCursorU32* cursor, u32 count)
{
    FieldClass150F90* previous = (FieldClass150F90*)func_001DDF50((FieldFlaggedListObject*)g_field_context_ref->context->unk04, cursor->current[1]);

    if (previous && !(previous->unk90 <= 0.0f))
    {
        cursor->unk14 = 1.0f;
        return 0;
    }

    FieldClass152F00* actor = new FieldClass152F00;

    if (!func_001F84D0(cursor, actor, count, previous))
    {
        actor->func_001DD7B0();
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

extern "C" void* func_001F8C80(void* object)
{
    return (char*)object + 0x1F0;
}

/** @brief Add this object to the resident queue. */
void FieldClass1507A0::func_001DD7B0()
{
    resident_enqueue_object(g_resident_release_queues, this);
}

/** @brief Start the request for the current record when its buffer address is nonzero. */
void FieldSceneResourceLoader::start_current_read()
{
    FieldSceneResourceRequest* record = &requests[current_request];

    if (record->buffer_address())
    {
        FieldClass1DD400* owner = this;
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
        func_001DD7B0();
        return 1;
    }

    return 0;
}

/**
 * @brief Release resources in every allocated request slot.
 * @param object Loader view containing the request array and slot capacity.
 */
extern "C" void field_release_scene_resource_requests(FieldLateNodes* object)
{
    for (int i = 0; i < object->count; i++)
    {
        FieldLateNode20* node = &object->nodes[i];
        node->unk00();
    }
}

/**
 * @brief Flush the cache once and mark the request callback ready.
 * @param object Loader view containing the callback-ready flag.
 */
extern "C" void field_mark_scene_resource_ready(FieldLateFlag30* object)
{
    if (!object->unk30_1)
    {
        FlushCache(0);
        object->unk30_1 = 1;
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

            if (!record->unk08_0)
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
            void* buffer = field_allocate_scene_buffer(this, (record->byte_capacity + 0x7FF) & ~0x7FF, 1);

            if (buffer)
            {
                record->buffer_base = (u32)buffer;
                record->unk08_0 = 0;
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
                func_001DDB30(0);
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
            func_001DD7B0();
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

            if (!requests[current_request].unk16_0)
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
 * @param loader Loader attached to the resource list.
 * @param size Requested buffer size in bytes.
 * @param mode Nonzero to use the Lib allocation path, zero to use the resident allocator.
 * @return Allocated buffer, or null when allocation or recovery fails after at most eight attempts.
 */
extern "C" void* field_allocate_scene_buffer(FieldListObject* loader, u32 size, s32 mode)
{
    FieldResourceLoaderList* manager = static_cast<FieldResourceLoaderList*>(loader->owner);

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

        if (manager->node_count == 1 || !field_reclaim_loader_buffers(manager, loader))
        {
            break;
        }
    }

    return 0;
}
