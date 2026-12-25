#ifndef SO3_OVERLAYS_3454_00_BATTLE_MODELS_H
#define SO3_OVERLAYS_3454_00_BATTLE_MODELS_H

#include "types.h"
#include "overlays/lib/emission.h"
#include "overlays/lib/image_model.h"
#include "overlays/lib/model.h"
#include "overlays/lib/render_buffer.h"
#include "sdk/main/libkernl_00121940.h"

/** Image model whose update can be suspended, with vtable D_15D3E0 in main data. */
class BattleClass15D3E0 : public LibImageModel
{
public:
    virtual ~BattleClass15D3E0();

    /** @brief Advance the model when unk02 is clear apart from the bits this object allows. */
    virtual void update();

    u8 unkaf0;
};

/** Image model whose update can be suspended, with vtable D_15D4D0 in main data. */
class BattleClass15D4D0 : public LibImageModel
{
public:
    virtual ~BattleClass15D4D0();

    /** @brief Advance the model when unk02 is clear. */
    virtual void update();
};

/** Particle emitter whose update can be suspended, with vtable D_15D5C0 in main data. */
class BattleClass15D5C0 : public LibParticleEmitter
{
public:
    virtual ~BattleClass15D5C0();

    /** @brief Advance the emitter when unk02 is clear apart from the bits this object allows. */
    virtual void update();

    u8 unk4a0;
};

/** Particle emitter whose update can be suspended, with vtable D_15D660 in main data. */
class BattleClass15D660 : public LibParticleEmitter
{
public:
    virtual ~BattleClass15D660();

    /** @brief Advance the emitter when unk02 is clear. */
    virtual void update();
};

/** Transform that applies an extra matrix after its own, with vtable D_15D700 in main data. */
class BattleClass15D700 : public LibTransform
{
public:
    BattleClass15D700()
    {
        extra_matrix.set_identity();
        extra_enabled = 0;
        type_id = 0x4000;
    }

    virtual ~BattleClass15D700();

    /** @brief Update the matrices, then apply the extra matrix once if it is enabled. */
    virtual void update_transform_matrix();

    LibMatrix44Value extra_matrix;
    u8 extra_enabled;
};

/** Model with vtable D_15E490 in main data. */
class BattleClass15E490 : public LibModel
{
public:
    virtual ~BattleClass15E490();

    /**
     * @brief Build the camera's stepped matrices once per frame, then build the model's packet.
     * @param matrix Matrix supplied by the caller; a LibCamera.
     * @param context Opaque caller context.
     */
    virtual void build_packet(const void* matrix, void* context);

    /**
     * @brief Write the stepped matrices before the draw packet unless unk80 is set.
     * @param block Block address (uncached).
     * @param address Address of the model's draw packet.
     * @return End of what was written.
     */
    virtual s32 build_before_packet(s32 block, s32 address);

    /**
     * @brief Write a jump into the draw packet after it unless unk80 is set.
     * @param block Block address (uncached).
     * @param address Address of the model's draw packet.
     * @return End of what was written.
     */
    virtual s32 build_after_packet(s32 block, s32 address);
};

/** Texture that a model puts in place of the one in its mesh. */
struct BattleModelTexture
{
    void* image;
    u8 unk04[0x8];
    LibImageHeader* replacement;
    u8 unk10[0x10];
};

/** Textures a model supplies for one texture record. */
struct BattleModelTextureSet
{
    s32 count;
    BattleModelTexture* textures;
};

/** Model that supplies its own textures, with vtable D_15E590 in main data. */
class BattleClass15E590 : public LibModel
{
public:
    virtual ~BattleClass15E590();

    /**
     * @brief Find a texture of the model and its palette.
     * @param image Image header the record draws.
     * @param index Record's index.
     * @param palette Receives the palette packet.
     * @return VRAM address, or zero to skip the texture.
     */
    virtual s32 place_texture(void* image, s16 index, void** palette);

    /**
     * @brief Swap a texture record for the one the model supplies.
     * @param image Image header the record draws.
     * @param index Record's index.
     * @return The replacement, or zero for none.
     */
    virtual s32 replace_texture(void* image, s32 index);

    BattleModelTextureSet* texture_sets[8];
};

/** Entry of a model that marks itself for BattleClass16E480, with vtable D_16BC50 in main data. */
class BattleClass16BC50 : public LibClass1734B0
{
public:
    BattleClass16BC50()
    {
    }

    virtual ~BattleClass16BC50()
    {
    }
};

/** Entry that BattleClass16E010 attaches to itself, with vtable D_16DFE0 in main data. */
class BattleClass16DFE0 : public BattleClass16BC50
{
public:
    BattleClass16DFE0(LibModel* owner)
    {
        unk19 = 1;
        kind = 0x80;
        unk30 = owner;
        unk3c = 0;
        unk38 = 0;
        unk34 = 0;
        unk40 = 0;
        unk41 = 0;
        unk42 = 1;
    }

    virtual ~BattleClass16DFE0()
    {
    }

    virtual void func_slot10(LibEntryOutput* output, s32 index);

    virtual s32 func_slot14();

    virtual s32 func_slot1C(LibTransform* root);

    LibModel* unk30;
    s32 unk34;
    s32 unk38;
    s32 unk3c;
    s8 unk40;
    s8 unk41;
    s8 unk42;
    u8 unk43;
};

/** Entry that BattleClass16BB20 attaches to itself, with vtable D_16BC70 in main data. */
class BattleClass16BC70 : public BattleClass16DFE0
{
public:
    BattleClass16BC70(LibModel* owner) : BattleClass16DFE0(owner)
    {
        kind = 130;
    }

    virtual ~BattleClass16BC70()
    {
    }
};

/** Entry that BattleClass16E370 attaches to itself, with vtable D_16E340 in main data. */
class BattleClass16E340 : public BattleClass16BC50
{
public:
    BattleClass16E340()
    {
        unk19 = 1;
        kind = 0x87;
        unk38 = 0;
        unk39 = 0;
    }

    virtual ~BattleClass16E340();

    virtual void func_slot10(LibEntryOutput* output, s32 index);

    virtual s32 func_slot14();

    virtual s32 func_slot1C(LibTransform* root);

    u8 unk30[0x8];
    s8 unk38;
    s8 unk39;
    u8 unk3a[0x2];
};

/** Entry that BattleClass16EE50 attaches to itself, with vtable D_16EE20 in main data. */
class BattleClass16EE20 : public BattleClass16BC50
{
public:
    BattleClass16EE20()
    {
        unk19 = 1;
        kind = 0x84;
        unk3c = 0;
        unk3d = 0;
    }

    virtual ~BattleClass16EE20();

    virtual void func_slot10(LibEntryOutput* output, s32 index);

    virtual s32 func_slot14();

    virtual s32 func_slot1C(LibTransform* root);

    u8 unk30[0xC];
    s8 unk3c;
    s8 unk3d;
    u8 unk3e[0x2];
};

/** Members of BattleClass16F670 in front of its vtable pointer. */
struct BattleClass16F670Data
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    float unk10;
    u8 unk14;
    u8 unk15;
    u8 unk16[0x2];
};

/** Second base of BattleClass16E480 and BattleClass16DD20, with vtable D_16F670 in main data. */
class BattleClass16F670 : public BattleClass16F670Data
{
public:
    BattleClass16F670()
    {
        unk00 = -1;
        unk04 = -1;
        unk08 = 0;
        unk0c = 0;
        unk10 = -1.0f;
        unk14 = 0;
        unk15 = 0;
    }

    virtual s32 func_slot08();

    virtual void func_slot0C();
};

/** Model that draws from its own buffer, with vtable D_16E480 in main data. */
class BattleClass16E480 : public LibModel, public BattleClass16F670
{
public:
    BattleClass16E480();

    /** @brief Delete the entry, then destroy the buffer and the model. */
    virtual ~BattleClass16E480()
    {
        if (unk920 != 0)
        {
            delete unk920;
            unk920 = 0;
            FlushCache(0);
        }
    }

    virtual s32 get_default_list_kind()
    {
        return (s16)(unk949 != 0 ? 9 : 3);
    }

    virtual void update();

    virtual s32 func_slot08();

    LibDrawBuffer unk83c;
    FieldVec4A unk910;
    LibModelEntry* unk920;
    void* unk924;
    float unk928;
    float unk92c;
    s32 unk930;
    s32 unk934;
    s32 unk938;
    s32 unk93c;
    s32 unk940;
    s8 unk944;
    s8 unk945;
    s8 unk946;
    s8 unk947;
    s8 unk948;
    u8 unk949;
    u8 unk94a;
    u8 unk94b[0x5];
};

/** BattleClass16E480 with vtable D_16E370 in main data. */
class BattleClass16E370 : public BattleClass16E480
{
public:
    BattleClass16E370();

    virtual ~BattleClass16E370();

    virtual void update();

    virtual s32 func_slot08();

    u8 unk950[0x8];
    s32 unk958;
    s32 unk95c;
    s8 unk960;
    s8 unk961;
    u8 unk962;
    s8 unk963;
    u8 unk964[0xC];
};

/** BattleClass16E480 with vtable D_16E780 in main data. */
class BattleClass16E780 : public BattleClass16E480
{
public:
    BattleClass16E780();

    virtual ~BattleClass16E780();

    virtual void update();

    virtual s32 func_slot08();

    FieldVec4A* unk950;
    void* unk954;
    void* unk958;
    float unk95c;
    s32 unk960;
    float unk964;
    s32 unk968;
    float unk96c;
    s8 unk970;
    s8 unk971;
    s8 unk972;
    u8 unk973;
    s8 unk974;
    u8 unk975[0xB];
};

/** BattleClass16E480 with vtable D_16E8C0 in main data. */
class BattleClass16E8C0 : public BattleClass16E480
{
public:
    BattleClass16E8C0();

    virtual ~BattleClass16E8C0();

    virtual void update();

    virtual s32 func_slot08();

    FieldVec4A unk950;
    FieldVec4A unk960;
    u8 unk970[0x98];
    s32 unka08;
    u8 unka0c[0x30];
    FieldVec4A* unka3c;
    FieldVec4A* unka40;
    void* unka44;
    void* unka48;
    FieldVec4A* unka4c;
    u8 unka50[0x4];
    s8 unka54;
    s8 unka55;
    s8 unka56;
    s8 unka57;
    s8 unka58;
    s8 unka59;
    u8 unka5a[0x6];
};

/** BattleClass16E480 with vtable D_16EA00 in main data. */
class BattleClass16EA00 : public BattleClass16E480
{
public:
    BattleClass16EA00();

    virtual ~BattleClass16EA00();

    virtual void update();

    virtual s32 func_slot08();

    FieldVec4A* unk950;
    s32 unk954;
    float unk958;
    s32 unk95c;
    s32 unk960;
    s32 unk964;
    u8 unk968[0x8];
    float unk970;
    s32 unk974;
    float unk978;
    float unk97c;
};

/** BattleClass16E480 with vtable D_16F240 in main data. */
class BattleClass16F240 : public BattleClass16E480
{
public:
    BattleClass16F240()
    {
        unk950 = 0;
        unk954 = 0;
        unk958 = 0;
        unk95c = 0x10;
    }

    virtual ~BattleClass16F240()
    {
    }

    virtual s32 func_slot08();

    virtual void func_slot10C();

    s32 unk950;
    s32 unk954;
    s32 unk958;
    s32 unk95c;
};

/** BattleClass16F240 with vtable D_16EE50 in main data. */
class BattleClass16EE50 : public BattleClass16F240
{
public:
    BattleClass16EE50();

    virtual ~BattleClass16EE50();

    virtual void update();

    virtual s32 func_slot08();
};

/** BattleClass16E480 with vtable D_16F0B0 in main data. */
class BattleClass16F0B0 : public BattleClass16E480
{
public:
    BattleClass16F0B0();

    virtual ~BattleClass16F0B0()
    {
    }

    virtual s32 func_slot08();

    virtual void func_slot10C();

    virtual void func_slot110();

    virtual s32 func_slot114();

    s32 unk950;
    s32 unk954;
    s32 unk958;
    s32 unk95c;
    s32 unk960;
    s32 unk964;
    s32 unk968;
    s8 unk96c;
    u8 unk96d;
    s8 unk96e;
    u8 unk96f;
};

/** BattleClass16F0B0 with vtable D_16E010 in main data. */
class BattleClass16E010 : public BattleClass16F0B0
{
public:
    BattleClass16E010();

    virtual ~BattleClass16E010();

    virtual void update();

    virtual s32 func_slot08();

    virtual void func_slot118();

    virtual void func_slot11C();

    virtual float func_slot120();

    FieldVec4A unk970;
    FieldVec4A unk980;
    FieldVec4A unk990;
    float unk9a0;
    float unk9a4;
    u8 unk9a8[0x8];
    FieldVec4A unk9b0;
    FieldVec4A unk9c0;
    FieldVec4A unk9d0;
    float unk9e0;
    float unk9e4;
    u8 unk9e8[0x8];
    FieldVec4A unk9f0;
    FieldVec4A unka00;
    u8 unka10[0x98];
    float unkaa8;
    s32 unkaac;
    u8 unkab0[0x4];
    u8 unkab4;
    u8 unkab5;
    u8 unkab6;
    u8 unkab7;
    u8 unkab8;
    u8 unkab9[0x7];
};

/** BattleClass16E010 with vtable D_16C9E0 in main data. */
class BattleClass16C9E0 : public BattleClass16E010
{
public:
    BattleClass16C9E0()
    {
        type_id = 0x5001;
    }

    virtual ~BattleClass16C9E0()
    {
    }

    virtual void func_slot10C();
};

/** BattleClass16C9E0 with vtable D_16BB20 in main data. */
class BattleClass16BB20 : public BattleClass16C9E0
{
public:
    BattleClass16BB20()
    {
        type_id = 0x5002;
        unkac0 = 0.0f;
        unkac4 = 0.0f;
        unk96c = 20;
        unk938 = 2;
        FieldVec4A zero;
        clear_vector((LibVector4*)&zero);
        *(FieldVec4A*)&base_color_factor = zero;
        update_combined_color_factor();
        unkac8 = 1;
    }

    virtual ~BattleClass16BB20();

    virtual void func_slot118();

    virtual void func_slot11C();

    virtual float func_slot120();

    float unkac0;
    float unkac4;
    s8 unkac8;
    u8 unkac9[0x7];
};

/** Image model with the settings of BattleClass16F670, with vtable D_16DD20 in main data. */
class BattleClass16DD20 : public LibImageModel, public BattleClass16F670
{
public:
    BattleClass16DD20()
    {
        unkb14 = 0;
        unkb18 = 0;
        unkb1c = 1.0f;
        unkb20 = 0;
        unkb24 = 0;
        unkb28 = 2;
        unkb2c = 0;
        unkb0c = 0;
        unkb10 = 0;
    }

    virtual ~BattleClass16DD20()
    {
    }

    virtual void copy_image_state(LibImageModel* source);

    virtual void settings_slot10() = 0;

    virtual void settings_slot14() = 0;

    s32 unkb0c;
    s32 unkb10;
    s32 unkb14;
    s32 unkb18;
    float unkb1c;
    float unkb20;
    s32 unkb24;
    s32 unkb28;
    float unkb2c;
};

/** BattleClass16DD20 with vtable D_16E240 in main data. */
class BattleClass16E240 : public BattleClass16DD20
{
public:
    virtual ~BattleClass16E240();

    virtual void settings_slot10();

    virtual void settings_slot14();
};

/** BattleClass16DD20 with vtable D_16E5C0 in main data. */
class BattleClass16E5C0 : public BattleClass16DD20
{
public:
    virtual ~BattleClass16E5C0();

    virtual void set_scale(float x, float y, float z);

    virtual void settings_slot10();

    virtual void settings_slot14();

    u8 unkb30[0x70];
    float unkba0;
    float unkba4;
    float unkba8;
    u8 unkbac[0x4];
};

/** BattleClass16DD20 with vtable D_16EC10 in main data. */
class BattleClass16EC10 : public BattleClass16DD20
{
public:
    virtual ~BattleClass16EC10();

    virtual void settings_slot10();

    virtual void settings_slot14();
};

/** BattleClass16DD20 with vtable D_16EFB0 in main data. */
class BattleClass16EFB0 : public BattleClass16DD20
{
public:
    virtual ~BattleClass16EFB0();

    virtual void settings_slot10();

    virtual void settings_slot14();
};

/** BattleClass16DD20 with vtable D_16F7B0 in main data. */
class BattleClass16F7B0 : public BattleClass16DD20
{
public:
    virtual ~BattleClass16F7B0();

    virtual void settings_slot10();

    virtual void settings_slot14();
};

/** BattleClass16DD20 with vtable D_16FC60 in main data. */
class BattleClass16FC60 : public BattleClass16DD20
{
public:
    virtual ~BattleClass16FC60();

    virtual void settings_slot10();

    virtual void settings_slot14();
};

#endif
