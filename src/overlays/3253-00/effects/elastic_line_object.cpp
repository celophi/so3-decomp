#include "overlays/3253-00/effects/elastic_line_object.h"
#include "overlays/3253-00/characters/stack_guard.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3253-00/effects/inline_methods.h"
#include "overlays/3253-00/interface/battle_interface_input.h"
#include "overlays/3253-00/interface/effect_manager.h"

class Battle3ABA30Object2;
struct Battle3ABBD0Object3;
struct Battle3AC340Object2;

void func_003D14B0(s32 value0, s32 value1);

extern u8 D_166CD0[];
extern u8 D_166D94[];
extern u8 D_166DB0[];
extern u8 D_166E74[];
extern u8 D_166E90[];
extern u8 D_166F54[];
extern u8 D_166F70[];
extern u8 D_167034[];
extern u8 D_167050[];
extern u8 D_167114[];
extern u8 D_167130[];
extern u8 D_1671F4[];

struct Battle3AB0F0Object
{
    FieldVec4A unk00;
    FieldVec4A unk10;
    FieldVec4A unk20;
    s32 unk30;
    s32 unk34;
    s32 unk38;
    float unk3c;
    s32 unk40;
    s32 unk44;
    s32 unk48;
    float unk4c;
    float unk50;
    s32 unk54;
    s32 unk58;
    s32 unk5c;
    s32 unk60;
    float unk64;
    float unk68;
    s32 unk6c;
    s32 unk70;
    s32 unk74;
    s32 unk78;
    s32 unk7c;
};

/**
 * @brief Fill in the default settings of an elastic line emitter.
 * @param self Emitter, not used.
 * @param settings Settings to fill.
 */
void set_default_elastic_line_settings(s32 self, Battle3AB0F0Object* settings)
{
    clear_vector((LibVector4*)&settings->unk00);
    settings->unk38 = 0;
    settings->unk3c = 1.0f;
    settings->unk40 = 0;
    settings->unk44 = 2;
    settings->unk48 = 0;
    settings->unk30 = 0;
    settings->unk34 = 0;
    settings->unk4c = 100.0f;
    settings->unk50 = 100.0f;
    settings->unk54 = 0;
    settings->unk58 = 0;
    settings->unk5c = 0;
    settings->unk60 = 0x12;
    settings->unk64 = 1.0f;
    settings->unk68 = 1.0f;
    settings->unk6c = 0;
    clear_vector((LibVector4*)&settings->unk10);
    clear_vector((LibVector4*)&settings->unk20);
    settings->unk70 = 0;
    settings->unk74 = 0;
    settings->unk78 = 100;
    settings->unk7c = 1;
}

/** Registration state an object keeps after its other data. */
class Battle3AB170Task
{
public:
    Battle3AB170Task()
    {
        unk00 = -1;
        unk04 = -1;
        unk08 = 0;
        unk0c = 0.0f;
        unk10 = -1.0f;
        unk14 = 0;
    }

    s32 unk00;
    s32 unk04;
    s32 unk08;
    float unk0c;
    float unk10;
    s8 unk14;
    s8 unk15;

    void set_range(s32 value, float value2)
    {
        unk08 = value;
        unk0c = value2;
    }

    virtual ~Battle3AB170Task();

    virtual void func_slot0C();
};

class Battle3AB170ModelBase : public LibImageModel, public Battle3AB170Task
{
public:
    Battle3AB170ModelBase();

    void set_scale(float value, float value2)
    {
        unkb1c = value;
        unkb18 = value2;
    }

    void set_blend(s32 value, s32 value2)
    {
        unkb0c = value;
        unkb10 = value2;
    }

    virtual ~Battle3AB170ModelBase();

    s32 unkb0c;
    s32 unkb10;
    s32 unkb14;
    float unkb18;
    float unkb1c;
    s32 unkb20;
    s32 unkb24;
    s32 unkb28;
    float unkb2c;
};

/** Settings of the particle effect to create. */
struct Battle3AB170Settings
{
    FieldVec4A unk00;
    FieldVec4A unk10;
    FieldVec4A unk20;
    s32 unk30;
    s32 unk34;
    s32 unk38;
    float unk3c;
    float unk40;
    s32 unk44;
    float unk48;
    float unk4c;
    float unk50;
    float unk54;
    s32 unk58;
    float unk5c;
    s32 unk60;
    float unk64;
    float unk68;
    float unk6c;
    float unk70;
    float unk74;
    s32 unk78;
    s32 unk7c;
};

class Battle3AB170Model : public Battle3AB170ModelBase
{
public:
    Battle3AB170Model()
    {
        unkb30 = unkb34 = 100.0f;
        unkb38 = 0.0f;
        unkb3c = unkb40 = 1.0f;
        unkb44 = 0.0f;
    }

    void set_unkb3c(float value, float value2)
    {
        unkb3c = value;
        unkb40 = value2;
    }

    virtual ~Battle3AB170Model();

    virtual void func_slot0C();

    float unkb30;
    float unkb34;
    float unkb38;
    float unkb3c;
    float unkb40;
    float unkb44;
};

/** Particle grid with its cells and trail elements. */
class BattleElasticLineGridRoot : public LibClass173A28
{
public:
    BattleElasticLineGridRoot();

    virtual ~BattleElasticLineGridRoot();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();

    virtual void func_slot24();

    virtual void func_slot28();

    virtual void func_slot2C();

    virtual void func_slot30();

    virtual void func_slot34();

    virtual void func_slot38();

    virtual void func_slot3C();

    virtual void func_slot40();

    virtual void func_slot44();

    virtual void func_slot48();

    virtual void func_slot4C();

    virtual void func_slot50();

    virtual void func_slot54();

    virtual void resize(s32 cells, s32 columns);

    virtual void func_slot5C();

    virtual void func_slot60();

    virtual void func_slot64();

    virtual void func_slot68();

    virtual void func_slot6C();

    virtual void func_slot70();

    virtual void func_slot74();

    virtual void func_slot78();

    virtual void func_slot7C();

    virtual void func_slot80();

    virtual void func_slot84();

    virtual void func_slot88();

    virtual void func_slot8C();

    virtual void func_slot90();

    virtual void func_slot94();

    virtual void func_slot98();

    virtual void func_slot9C();

    virtual void func_slotA0();

    virtual void func_slotA4();

    virtual void func_slotA8();

    virtual void func_slotAC();

    virtual void func_slotB0();

    virtual void func_slotB4();

    virtual void func_slotB8();

    virtual void func_slotBC();

    virtual s32 func_slotC0();

    u8 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    void* unk14;
    void* unk18;
    void* unk1c;
    void* unk20;
    void* unk24;
};

class BattleElasticLineGridTask : public BattleElasticLineGridRoot, public Battle3AB170Task
{
public:
    BattleElasticLineGridTask()
    {
        unk44 = 0;
    }

    virtual ~BattleElasticLineGridTask();

    s32 unk44;
};

class BattleElasticLineGridBase : public BattleElasticLineGridTask
{
public:
    BattleElasticLineGridBase()
    {
        BattleElasticLineGridRoot::unk04 = 1;
        unk78 = 0x12;
        clear_vector((LibVector4*)&unk50);
        clear_vector((LibVector4*)&unk60);
        unk74 = 0.0f;
        unk70 = 0.0f;
    }

    virtual ~BattleElasticLineGridBase();

    void set_size(float width, float height)
    {
        unk70 = width;
        unk74 = 0.5f * height;
    }

    u8 unk48[0x8];
    FieldVec4A unk50;
    FieldVec4A unk60;
    float unk70;
    float unk74;
    s32 unk78;
};

class BattleElasticLineGrid : public BattleElasticLineGridBase
{
public:
    BattleElasticLineGrid()
    {
    }

    virtual ~BattleElasticLineGrid();
};

/** Particle grid with its cells and trail elements. */
class BattleElasticLineAlternateGridRoot : public LibClass173A28
{
public:
    BattleElasticLineAlternateGridRoot();

    virtual ~BattleElasticLineAlternateGridRoot();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();

    virtual void func_slot24();

    virtual void func_slot28();

    virtual void func_slot2C();

    virtual void func_slot30();

    virtual void func_slot34();

    virtual void func_slot38();

    virtual void func_slot3C();

    virtual void func_slot40();

    virtual void func_slot44();

    virtual void func_slot48();

    virtual void func_slot4C();

    virtual void func_slot50();

    virtual void func_slot54();

    virtual void resize(s32 cells, s32 columns);

    virtual void func_slot5C();

    virtual void func_slot60();

    virtual void func_slot64();

    virtual void func_slot68();

    virtual void func_slot6C();

    virtual void func_slot70();

    virtual void func_slot74();

    virtual void func_slot78();

    virtual void func_slot7C();

    virtual void func_slot80();

    virtual void func_slot84();

    virtual void func_slot88();

    virtual void func_slot8C();

    virtual void func_slot90();

    virtual void func_slot94();

    virtual void func_slot98();

    virtual void func_slot9C();

    virtual void func_slotA0();

    virtual void func_slotA4();

    virtual void func_slotA8();

    virtual void func_slotAC();

    virtual void func_slotB0();

    virtual void func_slotB4();

    virtual void func_slotB8();

    virtual void func_slotBC();

    virtual s32 func_slotC0();

    u8 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    void* unk14;
    void* unk18;
    void* unk1c;
    void* unk20;
    void* unk24;
};

class BattleElasticLineAlternateGridTask : public BattleElasticLineAlternateGridRoot, public Battle3AB170Task
{
public:
    BattleElasticLineAlternateGridTask()
    {
        unk44 = 0;
    }

    virtual ~BattleElasticLineAlternateGridTask();

    s32 unk44;
};

class BattleElasticLineAlternateGridBase : public BattleElasticLineAlternateGridTask
{
public:
    BattleElasticLineAlternateGridBase()
    {
        BattleElasticLineAlternateGridRoot::unk04 = 1;
        unk78 = 0x12;
        clear_vector((LibVector4*)&unk50);
        clear_vector((LibVector4*)&unk60);
        unk74 = 0.0f;
        unk70 = 0.0f;
    }

    virtual ~BattleElasticLineAlternateGridBase();

    void set_size(float width, float height)
    {
        unk70 = width;
        unk74 = 0.5f * height;
    }

    u8 unk48[0x8];
    FieldVec4A unk50;
    FieldVec4A unk60;
    float unk70;
    float unk74;
    s32 unk78;
};

class BattleElasticLineAlternateGrid : public BattleElasticLineAlternateGridBase
{
public:
    BattleElasticLineAlternateGrid()
    {
    }

    virtual ~BattleElasticLineAlternateGrid();
};

struct Battle3AB170Object4
{
    Battle3AB170Model* unk00;
    BattleElasticLineGrid* unk04;
    s8 unk08;
};

/**
 * @brief Divide a value by 60.
 * @param value The value.
 * @return A sixtieth of it.
 */
static inline float to_rate(const float& value)
{
    return (1.0f / 60.0f) * value;
}

/**
 * @brief Create the elastic line model and its particle grid from the settings and add the model to the effect manager. Lines with an image use the other grid.
 * @param self Emitter that keeps the model and the grid.
 * @param settings Settings of the lines.
 * @return One, or zero when something could not be made.
 */
s32 create_elastic_line_model(Battle3AB170Object4* self, const Battle3AB170Settings* settings)
{
    Battle3AB170Model* model = new (308, D_3EA2A0) Battle3AB170Model;

    if (model != 0)
    {
        if (settings->unk30 != 0)
        {
            self->unk08 = 1;
            BattleElasticLineAlternateGrid* made_grid = new (313, D_3EA2A0) BattleElasticLineAlternateGrid;

            if (made_grid != 0)
            {
                self->unk04 = (BattleElasticLineGrid*)made_grid;
            }
            else
            {
                delete model;
                func_0013DAA0(0);
                return 0;
            }
        }
        else
        {
            BattleElasticLineGrid* made_grid = new (325, D_3EA2A0) BattleElasticLineGrid;

            if (made_grid != 0)
            {
                self->unk04 = made_grid;
            }
            else
            {
                delete model;
                func_0013DAA0(0);
                return 0;
            }
        }
    }
    else
    {
        return 0;
    }

    BattleElasticLineGrid* grid = self->unk04;
    grid->set_range(settings->unk58, settings->unk5c);
    grid->unk78 = settings->unk60;
    grid->unk50 = settings->unk10;
    grid->unk60 = settings->unk20;
    grid->set_size(settings->unk70, settings->unk74);
    grid->resize(settings->unk78, settings->unk7c);
    s32 slot = -1;

    if (grid->func_slotC0())
    {
        model->set_translation_vector((const LibVector4*)&settings->unk00);
        model->unkb14 = settings->unk38;
        model->set_scale(settings->unk3c, settings->unk40);
        model->unkb28 = settings->unk44;
        model->unkb2c = settings->unk48;
        model->set_blend(settings->unk30, settings->unk34);
        float head_speed = to_rate(settings->unk4c);
        float tail_speed = to_rate(settings->unk50);
        model->unkb30 = head_speed;
        model->unkb34 = tail_speed;
        model->unkb38 = settings->unk54;
        model->set_unkb3c(settings->unk64, settings->unk68);
        model->unkb44 = settings->unk6c;
        slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, model, 0, 3);
    }

    if (slot >= 0)
    {
        func_00466A40(model, grid);
        model->Battle3AB170Task::unk00 = 3;
        model->Battle3AB170Task::unk04 = slot;
        model->func_slot0C();
        self->unk00 = model;
    }
    else
    {
        delete model;
        delete grid;
        self->unk04 = 0;
        func_0013DAA0(0);
        return 0;
    }

    return 1;
}

struct Battle3AB6A0Object
{
    s32 unk00;
    u8 unk04[0x3C];
    s32 unk40;
};

/**
 * @brief Destroy the base part of an elastic line grid.
 * @param self Grid part to destroy.
 * @param flags Positive to also free the memory.
 * @return The grid part.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003A6520(Battle3AB6A0Object* self, s16 flags)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_166DB0;
        self->unk40 = (s32)D_166E74;

        if (self != 0)
        {
            self->unk00 = (s32)D_166E90;
            self->unk40 = (s32)D_166F54;
            func_003D14B0((s32)self, 0);
        }

        if (flags > 0)
        {
            func_00446630(self);
        }
    }

    return self;
}

struct Battle3AB730Object
{
    s32 unk00;
    u8 unk04[0x3C];
    s32 unk40;
};

/**
 * @brief Destroy the task part of an elastic line grid.
 * @param self Grid part to destroy.
 * @param flags Positive to also free the memory.
 * @return The grid part.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003A65B0(Battle3AB730Object* self, s16 flags)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_166E90;
        self->unk40 = (s32)D_166F54;
        func_003D14B0((s32)self, 0);

        if (flags > 0)
        {
            func_00446630(self);
        }
    }

    return self;
}

struct Battle3AB7A0Object
{
    s32 unk00;
    u8 unk04[0x3C];
    s32 unk40;
};

/**
 * @brief Destroy the base part of an elastic line grid with images.
 * @param self Grid part to destroy.
 * @param flags Positive to also free the memory.
 * @return The grid part.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003A6620(Battle3AB7A0Object* self, s16 flags)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_167050;
        self->unk40 = (s32)D_167114;

        if (self != 0)
        {
            self->unk00 = (s32)D_167130;
            self->unk40 = (s32)D_1671F4;
            func_003D1C00((Battle3D60E0Object2*)self, 0);
        }

        if (flags > 0)
        {
            func_00446630(self);
        }
    }

    return self;
}

struct Battle3AB830Object
{
    s32 unk00;
    u8 unk04[0x3C];
    s32 unk40;
};

/**
 * @brief Destroy the task part of an elastic line grid with images.
 * @param self Grid part to destroy.
 * @param flags Positive to also free the memory.
 * @return The grid part.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003A66B0(Battle3AB830Object* self, s16 flags)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_167130;
        self->unk40 = (s32)D_1671F4;
        func_003D1C00((Battle3D60E0Object2*)self, 0);

        if (flags > 0)
        {
            func_00446630(self);
        }
    }

    return self;
}

struct Battle3AB8A0Object
{
    s32 unk00;
    u8 unk04[0x3C];
    s32 unk40;
};

/**
 * @brief Destroy an elastic line grid.
 * @param self Grid to destroy.
 * @param flags Positive to also free the memory.
 * @return The grid.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003A6720(Battle3AB8A0Object* self, s16 flags)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_166CD0;
        self->unk40 = (s32)D_166D94;

        if (self != 0)
        {
            self->unk00 = (s32)D_166DB0;
            self->unk40 = (s32)D_166E74;

            if (self != 0)
            {
                self->unk00 = (s32)D_166E90;
                self->unk40 = (s32)D_166F54;
                func_003D14B0((s32)self, 0);
            }
        }

        if (flags > 0)
        {
            func_00446630(self);
        }
    }

    return self;
}

/**
 * @brief Test whether the cells of an elastic line grid could be allocated.
 * @return One when the grid has cells.
 */
s32 BattleElasticLineGridRoot::func_slotC0()
{
    u8* self = (u8*)this;
    return *(u32*)(self + 0x14) != 0;
}

/** @brief Destroy the model. */
BattleElasticLineModel::~BattleElasticLineModel()
{
}

struct Battle3ABA30Object3
{
    s32 unk00;
    Battle3ABA30Object2* unk04;
    u8 unk08;
    u8 unk09[0x3];
    s32 unk0c;
};

struct Battle3ABA30ObjectBase
{
    u8 unk00[0x18];
};

class Battle3ABA30Object : public Battle3ABA30ObjectBase
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();
};

class Battle3ABA30Object2
{
public:
    virtual void func_slot08(s32 value0);
};

/**
 * @brief Destroy an elastic line emitter and release its model and its grid.
 * @param self Emitter to destroy.
 * @param flags Positive to also free the memory.
 * @return The emitter.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003A68B0(Battle3ABA30Object3* self, s16 flags)
{
    if (self != 0)
    {
        self->unk0c = (s32)D_168D50;
        void* model = (void*)self->unk00;

        if (model != 0)
        {
            lib_image_model_release((LibImageModel*)model);
            ((Battle3ABA30Object*)(self->unk00 + 0xAF0))->func_slot0C();
        }

        if (self->unk08 != 0)
        {
            Battle3ABA30Object2* grid = self->unk04;

            if (grid != 0)
            {
                grid->func_slot08(1);
            }

            self->unk04 = 0;
        }
        else
        {
            Battle3ABA30Object2* other_grid = self->unk04;

            if (other_grid != 0)
            {
                other_grid->func_slot08(1);
            }

            self->unk04 = 0;
        }

        FlushCache(0);

        if (self != 0)
        {
            self->unk0c = (s32)D_15EDA0;
        }

        if (flags > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle3ABB20Object
{
    s32 unk00;
    u8 unk04[0x3C];
    s32 unk40;
};

/**
 * @brief Destroy an elastic line grid with images.
 * @param self Grid to destroy.
 * @param flags Positive to also free the memory.
 * @return The grid.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003A69A0(Battle3ABB20Object* self, s16 flags)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_166F70;
        self->unk40 = (s32)D_167034;

        if (self != 0)
        {
            self->unk00 = (s32)D_167050;
            self->unk40 = (s32)D_167114;

            if (self != 0)
            {
                self->unk00 = (s32)D_167130;
                self->unk40 = (s32)D_1671F4;
                func_003D1C00((Battle3D60E0Object2*)self, 0);
            }
        }

        if (flags > 0)
        {
            func_00446630(self);
        }
    }

    return self;
}

struct Battle3ABBD0Object
{
    u8 unk00[0x20];
    u8 unk20[2656];
    Battle3ABBD0Object3* unka80;
    u8 unka84[0x88];
    s32 unkb0c;
    u8 unkb10[0x4];
    s32 unkb14;
    float unkb18;
    float unkb1c;
    float unkb20;
    u8 unkb24[0x8];
    float unkb2c;
    float unkb30;
    float unkb34;
    float unkb38;
    float unkb3c;
    float unkb40;
    float unkb44;
};

struct Battle3ABBD0Object3
{
    u8 unk00[0x78];
    s32 unk78;
};

struct Battle3ABBD0Object2
{
    u8 unk00[0x30];
    s32 unk30;
    u8 unk34[0xC];
    FieldVec4A unk40;
    FieldVec4A unk50;
    FieldVec4A unk60;
    float unk70;
    float unk74;
    float unk78;
    float unk7c;
    s8 unk80;
    u8 unk81[0x2F];
    FieldVec4A unkb0;
};

/**
 * @brief Set the two values at 0x70.
 * @param target The target.
 * @param first First value.
 * @param second Second value.
 */
static inline void set_life(Battle3ABBD0Object2* target, float first, float second)
{
    target->unk70 = first;
    target->unk74 = second;
}

/**
 * @brief Set the two sizes.
 * @param target The target.
 * @param first First size.
 * @param second Second size.
 */
static inline void set_size(Battle3ABBD0Object2* target, float first, float second)
{
    target->unk78 = first;
    target->unk7c = second;
}

/**
 * @brief Set the direction and clear the word at 0x80.
 * @param target The target.
 * @param direction New direction.
 */
static inline void set_direction(Battle3ABBD0Object2* target, const FieldVec4A& direction)
{
    target->unk40 = direction;
    target->unk80 = 0;
}

/**
 * @brief Emit the elastic lines that are due in this frame. They start around the center, either in random directions or evenly on a circle, and fly outward or
 * inward.
 * @param self Line model that emits.
 */
void emit_elastic_lines(Battle3ABBD0Object* self)
{
    float emission_rate = self->unkb1c;
    s32 line_flags = self->unka80->unk78;
    float angle_step;
    float angle;

    if (self->unkb14 & 2 && is_off_screen(g_battle, (const FieldVec4A*)self->unk20) == 1)
    {
        emission_rate = self->unkb18;
    }

    if (!(self->unkb14 & 1))
    {
        emission_rate *= g_frame_ticks;
    }

    if (line_flags & 0x100)
    {
        angle = 0.0f;
        angle_step = 6.2831855f / emission_rate;
    }

    float emission_count = self->unkb20;
    float next_emission_count = emission_count + emission_rate;
    self->unkb20 = next_emission_count;
    s32 line_count = (s32)next_emission_count - (s32)emission_count;
    Battle3ABBD0Object2* line = 0;
    s32 cell_value = 0;
    float start_radius = self->unkb2c;
    s32 has_speed_spread = self->unkb38 > 0.0f;
    s32 has_size_spread = self->unkb44 > 0.0f;

    for (s32 i = 0; i < line_count; i++)
    {
        FieldVec4A direction;
        FieldVec4A sine_and_cosine;
        FieldVec4A start;
        line = 0;

        if (line_flags & 0x100)
        {
            clear_vector((LibVector4*)&direction);
            direction.w = 1.0f;
            func_004E6CF0(angle + angle_step * battle_random_fraction(), &sine_and_cosine);
            angle += angle_step;
            direction.x = 0.5f * sine_and_cosine.z;
            direction.y = 0.5f * sine_and_cosine.w;

            if (line_flags & 2)
            {
                direction.z = 1.0f - 2.0f * battle_random_fraction();
            }
        }
        else
        {
            clear_vector((LibVector4*)&direction);
            direction.w = 1.0f;
            direction.x = 0.5f - battle_random_fraction();
            direction.y = 0.5f - battle_random_fraction();

            if (line_flags & 2)
            {
                direction.z = 0.5f - battle_random_fraction();
            }
        }

        func_004EA000(&direction);
        vu0_load_vf1(&direction);
        vu0_set_vf2(start_radius);
        vu0_mulx_xyz_vf1_vf1_vf2x();
        vu0_store_grid_frame_vector(&start);
        ((LibImageModel*)self)->claim_cell((LibVector4*)&start, (LibCommonGridCell**)&line, &cell_value);

        if (line != 0)
        {
            if (self->unkb0c != 0)
            {
                clear_vector((LibVector4*)&line->unkb0);
            }

            line->unk50 = start;
            line->unk60 = start;
            float first_speed = self->unkb30;
            float second_speed = self->unkb34;

            if (has_speed_spread != 0)
            {
                float rate = self->unkb38;
                float range = first_speed * rate;
                first_speed += range - (range + range) * battle_random_fraction();
                range = second_speed * rate;
                second_speed += range - (range + range) * battle_random_fraction();
            }

            set_life(line, first_speed, second_speed);
            float width = self->unkb3c;
            float height = self->unkb40;

            if (has_size_spread != 0)
            {
                float rate = self->unkb44;
                float scale = 1.0f - (0.5f * rate - rate * battle_random_fraction());
                width *= scale;
                height *= scale;
            }

            set_size(line, width, height);

            if (line_flags & 0x20)
            {
                vu0_load_vf1(&direction);
                vu0_subw_xyz_vf2_vf0_one_mul_xyz_vf1_vf1_vf2();
                vu0_store_grid_frame_vector(&direction);
            }

            set_direction(line, direction);
            line->unk30 = 0;
        }
    }
}

/**
 * @brief Emit elastic lines with the stack on the scratchpad.
 * @param self Line model that emits.
 */
void emit_elastic_lines_on_scratchpad(void* self)
{
    u32 stack;
    u64* guard = (u64*)SCRATCHPAD_STACK_GUARD_ADDRESS;
    u64 mark = SCRATCHPAD_STACK_GUARD;
    set_scratchpad_guard(guard, mark);
    stack = ee_use_scratchpad_stack();
    emit_elastic_lines((Battle3ABBD0Object*)self);
    ee_restore_stack(stack);
    check_scratchpad_guard(guard, mark, 96, D_3EA2A0, 1101);
}

/**
 * @brief Emit the lines of a model if its grid is ready. The scratchpad holds the stack when it is free.
 * @param self Line model to update.
 */
void update_elastic_line_emission(LibImageModel* self)
{
    LibGridBase* grid = self->reference;

    if (grid != 0 && grid->func_slotc0() != 0)
    {
        if (g_battle->unk2c_bits.is_scratchpad_in_use == 0)
        {
            g_battle->unk2c_bits.is_scratchpad_in_use = 1;
            emit_elastic_lines_on_scratchpad(self);
            g_battle->unk2c_bits.is_scratchpad_in_use = 0;
            return;
        }

        emit_elastic_lines((Battle3ABBD0Object*)self);
    }
}

struct Battle3AC340Object
{
    u8 unk00[0x6C];
    u16 unk6a;
    s16 unk6c;
    u8 unk6e[0xA10];
    Battle3AC340Object2* unka80;
    u8 unka84[0x20];
    float unkaa4;
    u8 unkaa8[0x14];
    s32 unkabc;
    u8 unkac0[0x1F];
    s8 unkadf;
    s8 unkae0;
    u8 unkae1[0x2B];
    u32 unkb0c;

    u32 get_unkb0c() const
    {
        return unkb0c;
    }

    u32 unkb10;
    u8 unkb14[0x14];
    s32 unkb28;
};

struct Battle3AC340Object2
{
    u8 unk00[0x78];
    s32 unk78;
};

/**
 * @brief Set the primitive, blend mode and image of an elastic line model.
 * @param self Line model to set up.
 */
void set_up_elastic_line_model(Battle3AC340Object* self)
{
    self->unk6c = 0x5101;

    if ((s32)self->unkb0c == 0)
    {
        ((LibImageModel*)self)->set_primitive(2, 0, self->unkb28, 0.5f);
    }
    else
    {
        ((LibImageModel*)self)->set_primitive(4, 0, self->unkb28, 0.5f);
        ((LibImageModel*)self)->set_image((LibResourceChunkHeader*)self->get_unkb0c(), (s32)self->unkb10);
    }

    self->unkadf = 0;
    self->unkabc = 0;
    self->unkae0 = 1;
    self->unkaa4 = 1.0f;

    if (self->unka80->unk78 & 1)
    {
        self->unk6a |= 0x380;
    }
}
