#include "include_asm.h"
#include "main/resident_data.h"
#include "overlays/1067-00/text_00207580.h"

typedef unsigned __int128 FieldLocalQword;

extern "C" s32 func_0022A160(void*);

extern "C" void func_00208C30(void*);

extern "C" void func_00209160(void*, void*, u32);

extern "C" void func_001FF5A0(void*, u32, u32);

extern "C" void func_001FF7F0(FieldFlaggedPointerA0*, u32);

union FieldLocalVector4
{
    u32 words[4];
    FieldLocalQword packed;
};

extern "C" void func_00228DD0(FieldTransform*);

extern "C" bool func_00227280(FieldState3BA*);

struct FieldSlot { u8 pad[0x20]; FieldLocalQword unk20; };
struct FieldState704 { u8 pad[0x704]; u32 unk704; };
struct FieldState79C { u8 pad[0x79C]; u8 unk79c; };
struct FieldState794 { u8 pad[0x794]; u8 unk794; };
struct FieldState570 { u8 pad[0x570]; u8 unk570; };
struct FieldNested634 { u8 pad[0x634]; u32 unk634; };
struct FieldOuter870 { u8 pad[0x838]; FieldNested634* unk838; u8 pad83c[0x34]; void* unk870; };
struct FieldFlagTarget { u8 pad[0x6A]; u16 flags; };
struct FieldItem10 {
    FieldFlagTarget* target;
    u8 pad04[8];
    u8 unk0_1 : 2;
    u8 unk2 : 1;
    u8 unk3_7 : 5;
    u8 pad0d[3];
};
struct FieldListAC { u8 pad[0xA4]; FieldItem10* items; s32 count; };
struct FieldStateAD { u8 pad[0xA0]; void* unka0; u8 pad_a4[9]; u8 unkad_0 : 1; u8 unkad_rest : 7; };
struct FieldState820 { u8 pad[0x820]; void* unk820; };
struct FieldState634 { u8 pad[0x5A0]; u8 unk5a0; u8 pad5a1[0x93]; void* unk634; };
struct FieldState2C { u8 pad[0x1C]; u32 unk1c; u32 unk20; float unk24; u8 pad28[4]; u8 unk2c_0 : 1; u8 unk2c_rest : 7; };

extern "C" int func_00206280(void*);

extern "C" void func_4C9010(FieldOuter870*, void*, void*);

extern "C" void func_4A5E60(FieldState820*, void*, void*);

extern "C" void func_4D5C90(void*);

extern "C" void func_448250(FieldState634*);

struct FieldState544 { u8 pad[0x544]; float source; };
struct FieldMotion {
    FieldState544* source;
    u8 pad04[0x6C];
    u32 flags;
    u8 pad74[0x6C];
    float start;
    float target;
    float duration;
    float step;
};
struct FieldMotion2 {
    u8 pad00[0x70]; u32 flags;
    u8 pad74[0x84]; float current;
    u8 padFC[0xC]; float fallback;
    u8 pad10C[0x14]; float duration;
    float change;
    float target;
};
struct FieldMotion3 {
    u8 pad00[0x70]; u32 flags;
    float duration;
    float change;
    float target;
    u8 pad80[0x74]; float current;
    u8 padF8[0xC]; float fallback;
};
struct FieldMotion4 {
    u8 pad00[0x70]; u32 flags;
    u8 pad74[0x3C]; float current;
    float previous;
    u8 padB8[4]; float duration;
    float change;
    float target;
};

struct FieldCallbackBase { u8 pad[0xC]; };
class FieldCallbackObject : FieldCallbackBase
{
public:
    virtual void action(s32);

    virtual void finish();
};

extern "C" void func_00205260(FieldCallbackState*);

extern "C" void func_00204E40(FieldCallbackState*);

extern "C" void* func_00204A10(void*);

extern "C" void func_45B0E0(void*, void*, bool);

/** @brief Destroy the animation. */
FieldClass151240::~FieldClass151240()
{
    if (animation)
    {
        animation->destroy();
        animation = 0;
    }
}

/** @brief Load the animation when it is due, then advance it until it ends. */
void FieldClass151240::update()
{
    if (pending)
    {
        LibAnimation* loaded;
        void* aligned;
        FieldClass150F90* current;

        current = g_field_context_ref->context->unk08->current_object;

        if (current->unk90 <= 0.0f)
        {
            animation = new (0) LibAnimation;
            aligned = (void*)(((u32)data + 0x7F) & ~0x7F);
            loaded = animation;
            loaded->set_resource(aligned);
            lib_animation_bind_channels(animation, current->unk7c, 0);
            pending = false;
        }
        else
        {
            return;
        }
    }

    if (playing)
    {
        frame += g_frame_ticks;
        lib_animation_apply_frame(animation, frame, 1);

        if (!(frame < animation->unk64))
        {
            playing = false;
        }
    }
}

extern "C" void func_002077B0(FieldState2C* object, int value)
{
    object->unk1c = 0;
    object->unk20 = 0;
    object->unk24 = (float)value;
    object->unk2c_0 = 1;
}

/**
 * @brief Start with no animation, waiting to load the given resource.
 * @param data Animation resource, aligned to 128 bytes when loaded.
 * @param key Key the owner looks this entry up by.
 */
FieldClass151240::FieldClass151240(void* data, u32 key)
{
    frame = 0;
    unk20 = 0;
    unk24 = 1.0f;
    animation = 0;
    playing = false;
    pending = false;
    this->key = 0;
    this->data = 0;
    this->data = data;
    this->key = key;
    pending = true;
}

void FieldClass151260::update()
{
    LibUpdateList& list = *this;
    list.update_nodes();

    if (animation)
    {
        frame += g_frame_ticks;
    }
}

/**
 * @brief Load an animation from a resource, bind it to a scene and start playing it.
 * @param data Animation resource, aligned to 128 bytes before use.
 * @param scene Scene the animation channels bind to.
 */
void FieldClass151260::func_002078F0(void* data, void* scene)
{
    animation = new (0) LibAnimation;
    animation->set_resource((void*)(((u32)data + 0x7F) & ~0x7F));
    lib_animation_bind_channels(animation, scene, 0);
    animation->play(g_update_list, &frame);
}

FieldClass151260::~FieldClass151260()
{
    if (animation)
    {
        animation->stop();

        if (animation)
        {
            animation->destroy();
            animation = 0;
        }
    }

    func_001DD730();
}

s32 FieldClass151260::get_default_list_kind()
{
    return 4;
}
