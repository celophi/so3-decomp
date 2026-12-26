#include "overlays/3253-00/effects/thunder_object.h"
#include "overlays/3253-00/effects/pool_resize.h"
#include "overlays/3253-00/characters/stack_guard.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3253-00/effects/inline_methods.h"
#include "overlays/3253-00/interface/effect_manager.h"

class Battle398170Object2;
struct Battle243E90Object3;
struct Battle398260Object3;
struct Battle398260Object4;
struct Battle398340Object4;
struct Battle398340Object5;
struct Battle3984E0Object6;
struct Battle3984E0Object7;
struct Battle3984E0Object9;
struct Battle3993A0Object4;
struct Battle3ADD30Object;

extern u8 D_167AB0[];
extern u8 D_167B74[];
extern u8 D_167B90[];
extern u8 D_167C54[];
extern u8 D_167F00[];
extern u8 D_167F20[];
extern u8 D_167FE4[];

struct Battle397870Object
{
    FieldVec4A unk00;
    FieldVec4A unk10;
    FieldVec4A unk20;
    FieldVec4A unk30;
    float unk40;
    float unk44;
    float unk48;
    float unk4c;
    s32 unk50;
    s32 unk54;
    s32 unk58;
    float unk5c;
    s32 unk60;
    s32 unk64;
    s32 unk68;
    s32 unk6c;
    s32 unk70;
    s32 unk74;
    s32 unk78;
    s32 unk7c;
    s32 unk80;
    float unk84;
    s32 unk88;
    float unk8c;
    s32 unk90;
    s32 unk94;
    s32 unk98;
    float unk9c;
    s32 unka0;
    s32 unka4;
    s32 unka8;
    s8 unkac;
};

/**
 * @brief Fill in the default settings of a thunder emitter.
 * @param self Emitter, not used.
 * @param settings Settings to fill.
 */
void set_default_thunder_settings(s32 self, Battle397870Object* settings)
{
    clear_vector((LibVector4*)&settings->unk00);
    settings->unk58 = 0;
    settings->unk5c = 1.0f;
    settings->unk60 = 2;
    settings->unk64 = 0;
    settings->unk50 = 0;
    settings->unk54 = 0;
    settings->unkac = 0;
    clear_vector((LibVector4*)&settings->unk20);
    settings->unk68 = 0;
    clear_vector((LibVector4*)&settings->unk30);
    settings->unk6c = 0;
    settings->unk70 = 0;
    settings->unk74 = 0;
    settings->unk78 = 0;
    settings->unk40 = 128.0f;
    settings->unk44 = 128.0f;
    settings->unk48 = 128.0f;
    settings->unk4c = 128.0f;
    settings->unk7c = 0;
    settings->unk80 = 0;
    settings->unk84 = 128.0f;
    settings->unk88 = 1;
    settings->unk8c = 10.0f;
    settings->unk90 = 0;
    settings->unk94 = 0;
    settings->unk98 = 0;
    settings->unk9c = 1.0f;
    settings->unka0 = 0;
    settings->unka4 = 1;
    clear_vector((LibVector4*)&settings->unk10);
    settings->unka8 = 100;
}

/** Registration state an object keeps after its other data. */
class Battle397910Task
{
public:
    Battle397910Task()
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

    virtual ~Battle397910Task();

    virtual void func_slot0C();
};

class Battle397910ModelBase : public LibImageModel, public Battle397910Task
{
public:
    Battle397910ModelBase();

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

    virtual ~Battle397910ModelBase();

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

/** Particle grid with its cells and trail elements. */
class BattleThunderGridRoot : public LibClass173A28
{
public:
    BattleThunderGridRoot();

    virtual ~BattleThunderGridRoot();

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

class BattleThunderGridTask : public BattleThunderGridRoot, public Battle397910Task
{
public:
    BattleThunderGridTask()
    {
        unk44 = 0;
    }

    virtual ~BattleThunderGridTask();

    s32 unk44;
};

class BattleThunderGridBase : public BattleThunderGridTask
{
public:
    BattleThunderGridBase()
    {
        unk48 = 0;
        unk4c = 0;
        unk50 = 0;
    }

    virtual ~BattleThunderGridBase();

    s32 unk48;
    s32 unk4c;
    s8 unk50;
    u8 unk51[0x3];
};

// TODO: The constructor and clear only match when the compiler knows they don't throw; the original probably saw their
// bodies.
struct Battle397910Vector : LibVector4
{
    Battle397910Vector() throw();

    Battle397910Vector& operator=(const Battle397910Vector& other)
    {
        *(unsigned __int128*)this = *(const unsigned __int128*)&other;
        return *this;
    }

    void clear() throw();
};

/** Settings of the particle effect to create. */
struct Battle397910Settings
{
    Battle397910Vector unk00;
    Battle397910Vector unk10;
    Battle397910Vector unk20;
    Battle397910Vector unk30;
    Battle397910Vector unk40;
    s32 unk50;
    s32 unk54;
    s32 unk58;
    float unk5c;
    s32 unk60;
    float unk64;
    float unk68;
    float unk6c;
    float unk70;
    float unk74;
    float unk78;
    float unk7c;
    float unk80;
    float unk84;
    s32 unk88;
    float unk8c;
    float unk90;
    float unk94;
    float unk98;
    float unk9c;
    float unka0;
    s32 unka4;
    s32 unka8;
    u8 unkac;
};

class Battle397910Model : public Battle397910ModelBase
{
public:
    Battle397910Model()
    {
        unkb94 = 0;
        unkb30.clear();
        unkb60 = 0.0f;
        unkb64 = 0.0f;
        unkb68 = 0.0f;
        unkb6c = 0.0f;
        unkb70 = 128.0f;
        unkb90 = 1;
        unkb80 = 0.0f;
        unkb84 = 0.0f;
        unkb88 = 1.0f;
    }

    void set_direction(const Battle397910Vector* direction, float value, float value2)
    {
        unkb40 = *direction;
        unkb6c = value;
        unkb70 = value2;
    }

    void set_unkb80(float value, float value2)
    {
        unkb80 = value;
        unkb84 = value2;
    }

    void set_unkb88(float value, float value2)
    {
        unkb88 = value;
        unkb8c = value2;
    }

    virtual ~Battle397910Model();

    virtual void func_slot0C();

    Battle397910Vector unkb30;
    Battle397910Vector unkb40;
    Battle397910Vector unkb50;
    float unkb60;
    float unkb64;
    float unkb68;
    float unkb6c;
    float unkb70;
    float unkb74;
    float unkb78;
    float unkb7c;
    float unkb80;
    float unkb84;
    float unkb88;
    float unkb8c;
    s16 unkb90;
    s16 unkb92;
    u8 unkb94;
};

class BattleThunderGrid : public BattleThunderGridBase
{
public:
    BattleThunderGrid()
    {
        BattleThunderGridRoot::unk04 = 1;
    }

    virtual ~BattleThunderGrid();

    void set_size(float width, float height)
    {
        unk54 = width;
        unk58 = 0.5f * height;
    }

    float unk54;
    float unk58;
    float unk5c;
};

struct Battle397910Object4
{
    Battle397910Model* unk00;
    BattleThunderGrid* unk04;
    s8 unk08;
};

/**
 * @brief Create the thunder model and its particle grid from the settings and add the model to the effect manager.
 * @param self Emitter that keeps the model and the grid.
 * @param settings Settings of the thunder.
 * @return One, or zero when something could not be made.
 */
s32 create_thunder_model(Battle397910Object4* self, const Battle397910Settings* settings)
{
    Battle397910Model* model = new (928, D_3E9D70) Battle397910Model;

    if (model != 0)
    {
        self->unk08 = 1;
        BattleThunderGrid* made_grid = new (931, D_3E9D70) BattleThunderGrid;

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
    else
    {
        return 0;
    }

    BattleThunderGrid* grid = self->unk04;
    grid->set_size(settings->unk74, settings->unk78);
    grid->resize(settings->unka8, 2);
    s32 slot = -1;

    if (grid->func_slotC0())
    {
        model->set_translation_vector(&settings->unk00);
        model->unkb14 = settings->unk58;
        model->set_scale(settings->unk5c, 0.0f);
        model->unkb28 = settings->unk60;
        model->unkb2c = settings->unk64;
        model->set_blend(settings->unk50, settings->unk54);
        model->unkb94 = settings->unkac;

        float length = settings->unk68;

        if (length > 0.0f)
        {
            model->unkb30 = settings->unk20;
            model->unkb60 = length;
        }
        else
        {
            set_thunder_direction((Battle399320Object*)model, (void*)&settings->unk20, (void*)&settings->unk30);
        }

        model->unkb64 = (1.0f / 60.0f) * settings->unk6c;
        model->unkb68 = settings->unk70;
        model->set_direction(&settings->unk40, settings->unk80, settings->unk84);
        model->unkb74 = settings->unk7c;
        model->unkb90 = settings->unk88;
        model->unkb78 = settings->unk8c;
        model->unkb7c = settings->unk90;
        model->set_unkb80(settings->unk94, settings->unk98);
        model->set_unkb88(settings->unk9c, settings->unka0);
        model->unkb92 = settings->unka4;
        model->unkb50 = settings->unk10;
        slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, model, 0, 3);
    }

    if (slot >= 0)
    {
        func_00466A40(model, grid);
        model->Battle397910Task::unk00 = 3;
        model->Battle397910Task::unk04 = slot;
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

struct Battle397D80Object
{
    s32 unk00;
    u8 unk04[0x3C];
    s32 unk40;
};

/**
 * @brief Destroy the base part of a thunder grid.
 * @param self Grid part to destroy.
 * @param flags Positive to also free the memory.
 * @return The grid part.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003918C0(Battle397D80Object* self, s16 flags)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_167AB0;
        self->unk40 = (s32)D_167B74;

        if (self != 0)
        {
            self->unk00 = (s32)D_167B90;
            self->unk40 = (s32)D_167C54;
            func_003CEFD0((Battle3D2410Object2*)self, 0);
        }

        if (flags > 0)
        {
            func_00446630(self);
        }
    }

    return self;
}

struct Battle397E10Object
{
    s32 unk00;
    u8 unk04[0x3C];
    s32 unk40;
};

/**
 * @brief Destroy the task part of a thunder grid.
 * @param self Grid part to destroy.
 * @param flags Positive to also free the memory.
 * @return The grid part.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00391950(Battle397E10Object* self, s16 flags)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_167B90;
        self->unk40 = (s32)D_167C54;
        func_003CEFD0((Battle3D2410Object2*)self, 0);

        if (flags > 0)
        {
            func_00446630(self);
        }
    }

    return self;
}

struct Battle397F10Object
{
    s32 unk00;
    u8 unk04[0x3C];
    s32 unk40;
};

/**
 * @brief Destroy a thunder grid.
 * @param self Grid to destroy.
 * @param flags Positive to also free the memory.
 * @return The grid.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003919C0(Battle397F10Object* self, s16 flags)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_167F20;
        self->unk40 = (s32)D_167FE4;

        if (self != 0)
        {
            self->unk00 = (s32)D_167AB0;
            self->unk40 = (s32)D_167B74;

            if (self != 0)
            {
                self->unk00 = (s32)D_167B90;
                self->unk40 = (s32)D_167C54;
                func_003CEFD0((Battle3D2410Object2*)self, 0);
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
 * @brief Test whether the cells of a thunder grid could be allocated.
 * @return Nonzero when the grid has cells.
 */
s32 BattleThunderGridRoot::func_slotC0()
{
    WordNonzeroOwnertext_003906F0* self = (WordNonzeroOwnertext_003906F0*)this;
    return self->unk14 != 0;
}

/** @brief Destroy the model. */
BattleThunderModel::~BattleThunderModel()
{
}

/**
 * @brief Set a vector to zero.
 * @param object Vector to clear.
 */
void clear_quadword(void* object)
{
    *(unsigned __int128*)object = 0;
}

struct Battle3980B0Object
{
    s32 unk00;
    u8 unk04[0x59C];
    s32 unk5a0;
    u8 unk5a4[0x4];
    s32 unk5a8;
    s32 unk5ac;
    u8 unk5b0[0x540];
    s32 unkaf0;
    s32 unkaf4;
    s32 unkaf8;
    float unkafc;
    float unkb00;
    s8 unkb04;
    u8 unkb05[0x3];
    s32 unkb08;
    s32 unkb0c;
    s32 unkb10;
    s32 unkb14;
    s32 unkb18;
    float unkb1c;
    s32 unkb20;
    s32 unkb24;
    s32 unkb28;
    s32 unkb2c;
};

/**
 * @brief Construct the settings part of a thunder model. It starts without an image and without emission.
 * @param self Model to construct.
 * @return The model.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00391130(Battle3980B0Object* self)
{
    func_00466BE0(self);
    self->unkb08 = (s32)D_16F670;
    self->unkaf0 = -1;
    self->unkaf4 = -1;
    self->unkaf8 = 0;
    self->unkafc = 0;
    self->unkb00 = -1.0f;
    self->unkb04 = 0;
    self->unk00 = (s32)D_16DD20;
    self->unk5a0 = (s32)D_167D48;
    self->unk5a8 = (s32)D_167D58;
    self->unk5ac = (s32)D_167D70;
    self->unkb08 = (s32)D_167D90;
    self->unkb14 = 0;
    self->unkb18 = 0;
    self->unkb1c = 1.0f;
    self->unkb20 = 0;
    self->unkb24 = 0;
    self->unkb28 = 2;
    self->unkb2c = 0;
    self->unkb0c = 0;
    self->unkb10 = 0;
    return self;
}

struct Battle398170Object3
{
    s32 unk00;
    Battle398170Object2* unk04;
    u8 unk08[0x4];
    s32 unk0c;
};

struct Battle398170ObjectBase
{
    u8 unk00[0x18];
};

class Battle398170Object : public Battle398170ObjectBase
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();
};

class Battle398170Object2
{
public:
    virtual void func_slot08(s32 value0);
};

/**
 * @brief Destroy a thunder emitter and release its model and its grid.
 * @param self Emitter to destroy.
 * @param flags Positive to also free the memory.
 * @return The emitter.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00391B50(Battle398170Object3* self, s16 flags)
{
    if (self != 0)
    {
        self->unk0c = (s32)D_167F00;
        void* model = (void*)self->unk00;

        if (model != 0)
        {
            lib_image_model_release((LibImageModel*)model);
            ((Battle398170Object*)(self->unk00 + 0xAF0))->func_slot0C();
        }

        Battle398170Object2* grid = self->unk04;

        if (grid != 0)
        {
            grid->func_slot08(1);
        }

        self->unk04 = 0;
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

/**
 * @brief Create the thunder part of an effect without a model.
 * @param self Effect to work on.
 */
void* func_00391C10(FieldArgumentStore12* self)
{
    self->unk0c = D_15EDA0;
    self->unk00 = 0;
    self->unk04 = 0;
    self->unk08 = 0;
    self->unk0c = D_167F00;
    return self;
}

struct Battle398260Object2
{
    u8 unk00[0xC];
    s32 unk0c;
    u8 unk10[0x4];
    s32 unk14;
    u8 unk18[0x4];
    Battle398260Object3* unk1c;
    u8 unk20[0x34];
    float unk54;
    float unk58;
};

struct Battle398260Object3
{
    u8 unk00[0x8];
    Battle398260Object4* unk08;
};

struct Battle398260Object4
{
    u64 unk00[1];
};

struct Battle398260Object
{
    u8 unk00[0x30];
    float unk30;
    u8 unk34[0x40];
    Battle398260Object* unk74;
    u8 unk78[0x54];
    float unkcc;
    u8 unkd0[0x18];
    s16 unke8;
    s8 unkea;
};

/** @brief Mark all segments of a thunder strand as ended once its first segment has become transparent. */
void BattleThunderGridRoot::func_slot28()
{
    Battle398260Object2* self = (Battle398260Object2*)this;

    for (s32 index = 0; index < self->unk0c; index++)
    {
        if ((self->unk1c->unk08->unk00[(u32)index >> 6] >> (index & 0x3F)) & 1)
        {
            Battle398260Object* link = (Battle398260Object*)(self->unk14 + index * 240);

            if (link->unke8 == 1)
            {
                float age = link->unk30;
                float seconds = 0.016666668f * age;
                age = seconds;
                float alpha_change = age;
                alpha_change = self->unk54 * alpha_change + self->unk58 * (alpha_change * alpha_change);

                if (alpha_change + link->unkcc <= 0.0f && link != 0)
                {
                    do
                    {
                        link->unkea = 1;
                        link = link->unk74;
                    } while (link != 0);
                }
            }
        }
    }
}

struct Battle398340Row
{
    u8 unk00[0xE4];
    float unke4;
    u8 unke8[0x8];
};

struct Battle398340Object
{
    s32 unk00;
    u8 unk04[0x8];
    s32 unk0c;
    s32 unk10;
    Battle398340Row* unk14;
    u8 unk18[0x4];
    Battle398340Object4* unk1c;
    u8 unk20[0x24];
    s32 unk44;
};

struct Battle398340Object4
{
    u8 unk00[0x8];
    Battle398340Object5* unk08;
};

struct Battle398340Object5
{
    u64 unk00[1];
};

struct Battle398340Object3
{
    u8 unk00[0x20];
    float unk20;
    s32 unk24;
    s32 unk28;
    u8 unk2c[0x4];
};

/**
 * @brief Fill in the per-vertex values of a batch of thunder segments, among them the width.
 * @param self Grid to read.
 * @param limit Largest number of vertices to fill.
 * @param vertex Vertices to fill.
 * @param batch_kind Passed on to the filler of the pool.
 */
void fill_thunder_sizes(Battle398340Object* self, s32 limit, Battle398340Object3* vertex, s32 batch_kind)
{
    advance_thunder_grid_output((BattleAnimatedPool<BattlePoolCell16DCC8>*)self, limit, vertex, batch_kind);
    s32 vertices_per_cell = self->unk10;
    s32 index = self->unk44;
    s32 cell_count = self->unk0c;
    s32 vertex_count = 0;

    while (vertex_count < limit && index < cell_count)
    {
        if (!((self->unk1c->unk08->unk00[(u32)index >> 6] >> (index & 0x3F)) & 1))
        {
            index++;
        }
        else
        {
            Battle398340Row* row = &self->unk14[index];

            for (s32 i = 0; i < vertices_per_cell; i++)
            {
                vertex->unk20 = row->unke4;
                vertex->unk24 = 0;
                vertex->unk28 = 0;
                vertex++;
            }

            index++;
            vertex_count += vertices_per_cell;
        }
    }
}

struct Battle3984E0Object2
{
    u8 unk00[0x10];
    FieldVec4A unk10;
    FieldVec4A unk20;
    float unk30;
    u8 unk34[0x3C];
    Battle3984E0Object6* unk70;
    u8 unk74[0xC];
    FieldVec4A unk80;
    FieldVec4A unk90;
    FieldVec4A unka0;
    FieldVec4A unkb0;
    float unkc0;
    float unkc4;
    float unkc8;
    float unkcc;
    float unkd0;
    u8 unkd4[0x8];
    float unkdc;
    float unke0;
    u8 unke4[0x4];
    s16 unke8;
    u8 unkea;
    u8 unkeb[0x5];
};

struct Battle3984E0Object5
{
    u8 unk00[0xC];
    s32 unk0c;
    s32 unk10;
    Battle3984E0Object2* unk14;
    u8 unk18[0x4];
    Battle3984E0Object7* unk1c;
    u8 unk20[0x1C];
    u8 unk3c;
    u8 unk3d[0x7];
    s32 unk44;
    u8 unk48[0xC];
    float unk54;
    float unk58;
};

struct Battle3984E0Object7
{
    u8 unk00[0x8];
    Battle3984E0Object9* unk08;
};

struct Battle3984E0Object9
{
    u64 unk00[1];
};

struct Battle3984E0Object4
{
    FieldVec4A unk00;
    FieldVec4A unk10;
    u8 unk20[0x10];
};

struct Battle3984E0Object6
{
    u8 unk00[0x20];
    FieldVec4A unk20;
    u8 unk30[0x60];
    FieldVec4A unk90;
    u8 unka0[0x20];
    float unkc0;
};

/**
 * @brief Get the float at 0xCC of an entry.
 * @param entry The entry.
 * @return The value.
 */
static inline float get_start(const Battle3984E0Object2* entry)
{
    return entry->unkcc;
}

/**
 * @brief Check a bit of a list.
 * @param list The list.
 * @param index Number of the bit.
 * @return Whether it is set.
 */
static inline bool is_set(const Battle3984E0Object7* list, u32 index)
{
    u32 word = index >> 6;
    u32 bit = index & 63;
    return (list->unk08->unk00[word] >> bit) & 1;
}

/**
 * @brief Write the two end points of every live thunder segment with their colors, and advance the age of the segments. A segment starts where the previous one
 * of its strand ends.
 * @param self Grid to read.
 * @param limit Largest number of vertices to write.
 * @param vertex Vertices to write.
 * @return Number of vertices written.
 */
s32 fill_thunder_vertices(Battle3984E0Object5* self, s32 limit, Battle3984E0Object4* vertex)
{
    s32 index = self->unk44;
    bool is_running = !has_missing_bits(g_battle->status->pause_flags, self->unk3c);
    s32 count = 0;

    while (count < limit && index < self->unk0c)
    {
        if (!is_set(self->unk1c, index))
        {
            index++;
        }
        else
        {
            Battle3984E0Object2* cell = &self->unk14[index];
            Battle3984E0Object6* previous = cell->unk70;
            float age = cell->unk30;
            FieldVec4A color;

            if (previous != 0)
            {
                vertex->unk00 = previous->unk90;
                vu0_load_vf1(vertex);
                const FieldVec4A* from1 = &previous->unk20;
                color = *from1;
                color.w = previous->unkc0;
            }
            else
            {
                const FieldVec4A* from2 = &cell->unk10;
                vertex->unk00 = *from2;
                vu0_load_vf1(vertex);
                float seconds = 0.016666668f * age;
                const FieldVec4A* from3 = &cell->unk20;
                color = *from3;
                float seconds_squared = seconds * seconds;
                float alpha = self->unk54 * seconds + self->unk58 * seconds_squared;
                alpha += get_start(cell);
                color.w = ee_min(ee_max(alpha, 0.0f), 255.0f);
            }

            vertex->unk10 = color;
            vu0_extend_bounds_vf1();
            vertex++;
            const FieldVec4A* from4 = &cell->unk90;
            vertex->unk00 = *from4;
            vu0_load_vf1(vertex);
            const FieldVec4A* from5 = &cell->unk20;
            color = *from5;
            color.w = cell->unkc0;
            vertex->unk10 = color;
            vu0_extend_bounds_vf1();
            vertex++;

            if (is_running)
            {
                cell->unk30 = 1.0f + age;
                cell->unkc4 += 1.0f;
            }

            index++;
            count += self->unk10;
        }
    }

    self->unk44 = index;
    return count;
}

struct Battle3986D0Object4
{
    u8 unk00[0xC];
    s32 unk0c;
    u8 unk10[0x4];
    Battle3984E0Object2* unk14;
    u8 unk18[0x4];
    Battle3984E0Object7* unk1c;
    u8 unk20[0x24];
    s32 unk44;
    u8 unk48[0xC];
    float unk54;
    float unk58;
    float unk5c;
};

struct Battle3986D0Object5
{
    u8 unk00[0xB92];
    s16 unkb92;
};

/**
 * @brief Get the float at 0xC8 of an entry.
 * @param entry The entry.
 * @return The value.
 */
static inline float get_fade(const Battle3984E0Object2* entry)
{
    return entry->unkc8;
}

/**
 * @brief Check a bit of a list.
 * @param list The list.
 * @param index Number of the bit.
 * @return Whether it is set.
 */
static inline bool is_set(const Battle3984E0Object7* list, s32 index)
{
    u32 word = (u32)index >> 6;
    u32 bit = index & 63;
    return (((u64*)list->unk08)[word] >> bit) & 1;
}

/**
 * @brief Clear a bit of a list.
 * @param list The list.
 * @param index Number of the bit.
 */
static inline void clear_bit(Battle3984E0Object7* list, s32 index)
{
    u32 word = (u32)index >> 6;
    u32 bit = index & 63;
    ((u64*)list->unk08)[word] &= ~((u64)1 << bit);
}

/**
 * @brief Advance all thunder strands. A strand grows along its direction, every segment moves toward a new random offset, and the alpha falls off toward the
 * tip.
 * @param self Grid to advance.
 * @param model Thunder model that owns the grid.
 */
void advance_thunder_strands(Battle3986D0Object4* self, Battle3986D0Object5* model)
{
    s32 index = 0;
    self->unk44 = index;
    s32 segment_count = model->unkb92;
    float segment_share = 1.0f / segment_count;
    float longest_reach = 0.0f;

    while (index < self->unk0c)
    {
        if (is_set(self->unk1c, index))
        {
            Battle3984E0Object2* cell = &self->unk14[index];

            if (cell->unkea != 0)
            {
                clear_bit(self->unk1c, index);
                continue;
            }

            float age = cell->unk30;
            float length = cell->unkd0;
            float reach = age * cell->unkdc;
            reach = ee_min(reach, length);
            longest_reach = ee_max(longest_reach, reach);
            float segment_length = length * segment_share;
            s32 reached_segment = (s32)(reach / segment_length);
            s32 segment = (s16)cell->unke8;
            float segment_position = segment;
            vu0_load_bounds_vf1_vf2(&cell->unk10, &cell->unk80);

            if (segment <= reached_segment)
            {
                vu0_set_vf3_vf4(segment_length, segment_position);
                vu0_mul_x_vf5_vf3_vf4_mulaw_xyz_acc_vf1_one();
                vu0_maddx_xyz_vf1_vf2_vf5x();
            }
            else
            {
                vu0_set_vf6(reach);
                vu0_mulaw_xyz_acc_vf1_one_maddx_xyz_vf1_vf2_vf6x();
            }

            if (segment < segment_count)
            {
                float jitter_interval = cell->unke0;

                if (!(cell->unkc4 < jitter_interval))
                {
                    choose_thunder_offset((Battle399010Object2*)cell);
                    cell->unkc4 = 0.0f;
                }

                vu0_set_vf7_vf8(cell->unkc4, jitter_interval);
                vu0_div_q_vf7x_vf8x();
                vu0_load_vf9_and_vf10(&cell->unka0, &cell->unkb0);
                vu0_link_wait_q();
                vu0_battle_step47();
            }

            vu0_store_grid_frame_vector(&cell->unk90);
            float seconds = 0.016666668f * age;
            float seconds_squared = seconds * seconds;
            float alpha = self->unk54 * seconds + self->unk58 * seconds_squared + get_start(cell);
            float fade = 0.0078125f * get_fade(cell);
            alpha *= 1.0f + fade - segment_length * segment_position / reach;
            alpha = ee_max(alpha, 0.0f);
            alpha = ee_min(alpha, 255.0f);
            cell->unkc0 = alpha;
        }

        index++;
    }

    self->unk5c = longest_reach;
}

/**
 * @brief Reallocate the pool's cells and bit set for a new size.
 * @param self Pool.
 * @param cell_count Cell count.
 * @param columns Column count to record; the pool has no rows.
 */
void resize_thunder_grid(BattlePool<BattlePoolCell16DCC8>* self, s32 cell_count, s32 columns)
{
    resize_pool_cells(self, cell_count, columns, D_3E9D70, 567, 575, 578);
}

/** @brief Destroy the row. */
BattlePoolRowElement::~BattlePoolRowElement()
{
}

/** @brief Create a cell of the thunder grid. */
BattlePoolCell16DCC8::BattlePoolCell16DCC8()
{
}

#pragma push
#pragma inline_depth(7)
/** @brief Destroy the cell. */
BattlePoolCell16DCC8::~BattlePoolCell16DCC8()
{
}
#pragma pop

struct Battle399010Object2
{
    u8 unk00[0xA0];
    FieldVec4A unka0;
    u8 unkb0[36];
    float unkd4;
    float unkd8;
};

struct Battle399010Object
{
    FieldVec4A unk00;
};

/**
 * @brief Choose the next random offset of a thunder segment and store the way to it.
 * @param segment Segment to change.
 */
void choose_thunder_offset(Battle399010Object2* segment)
{
    FieldVec4A random_values;
    FieldVec4A current_offset;
    float smallest_offset;
    float offset_range = segment->unkd8;

    if (offset_range != 0.0f)
    {
        smallest_offset = segment->unkd4;
        random_values.x = battle_random_fraction();
        offset_range -= smallest_offset;
        random_values.y = battle_random_fraction();
        random_values.z = battle_random_fraction();
        vu0_load_grid_color_limit(&random_values);
        vu0_set_vf30_vf31(smallest_offset, offset_range);

        if ((battle_random() & 0x7F) <= 0x3F)
        {
            vu0_addw_x_vf28_vf0_one();
        }
        else
        {
            vu0_subw_x_vf28_vf0_one();
        }

        if ((battle_random() & 0x7F) <= 0x3F)
        {
            vu0_addw_y_vf28_vf0_one();
        }
        else
        {
            vu0_subw_y_vf28_vf0_one();
        }

        if ((battle_random() & 0x7F) <= 0x3F)
        {
            vu0_addw_z_vf28_vf0_one();
        }
        else
        {
            vu0_subw_z_vf28_vf0_one();
        }

        vu0_addax_xyz_acc_vf0_vf30x_maddx_xyz_vf30_vf29_vf31x();
        current_offset = segment->unka0;
        vu0_load_vf31(&current_offset);
        vu0_mul_xyz_vf30_vf30_vf28();
        segment->unka0 = *(FieldVec4A*)segment->unkb0;
        Battle399010Object* change = (Battle399010Object*)segment->unkb0;
        vu0_sub_xyz_vf30_vf30_vf31();
        vu0_store_vf30(change);
    }
}

struct Battle399320Object
{
    u8 unk00[0xB30];
    FieldVec4A unkb30;
    u8 unkb40[0x20];
    float unkb60;
};

/**
 * @brief Point a thunder model from one place to another. The distance becomes the length of its strands.
 * @param self Thunder model to change.
 * @param start Place where the strands start.
 * @param end Place that the strands reach.
 */
void set_thunder_direction(Battle399320Object* self, void* start, void* end)
{
    FieldVec4A distance;
    FieldVec4A difference;
    vu0_difference_and_distance_xyz(&difference, &distance, start, end);
    self->unkb60 = distance.x;
    func_004EA000(&difference);
    self->unkb30 = difference;
}

struct Battle3993A0Range
{
    float unk00;
    float unk04;
};

struct Battle3993A0Object2
{
    u8 unk00[0xB0C];
    Battle3993A0Object4* unkb0c;
    s32 unkb10;
    s32 unkb14;
    u8 unkb18[0x4];
    float unkb1c;
    float unkb20;
    u8 unkb24[0x8];
    float unkb2c;
    FieldVec4A unkb30;
    FieldVec4A unkb40;
    FieldVec4A unkb50;
    float unkb60;
    float unkb64;
    float unkb68;
    Battle3993A0Range unkb6c;
    float unkb74;
    float unkb78;
    float unkb7c;
    Battle3993A0Range unkb80;
    float unkb88;
    float unkb8c;
    s16 unkb90;
    s16 unkb92;
    u8 unkb94;
};

struct Battle3993A0Object4
{
    s32 unk00;
    u8 unk04[0x8];
    s32 unk0c;
    u8 unk10[1];
};

struct Battle3993A0Object
{
    u8 unk00[4];
    s32 unk04[1];
};

struct Battle3993A0Object3
{
    u8 unk00[0x20];
    FieldVec4A unk20;
    float unk30;
    u8 unk34[0x2C];
    float unk60;
    s32 unk64;
    u8 unk68[0x8];
    Battle3993A0Object3* unk70;
    Battle3993A0Object3* unk74;
    u8 unk78[0x8];
    u8 unk80[32];
    FieldVec4A unka0;
    FieldVec4A unkb0;
    u8 unkc0[0x4];
    s32 unkc4;
    Battle3993A0Range unkc8;
    float unkd0;
    Battle3993A0Range unkd4;
    float unkdc;
    float unke0;
    float unke4;
    s16 unke8;
    s8 unkea;
};

void turn_direction_toward(void* self, void* object, Battle3ADD30Object* object2, float amount, s32 value);

/**
 * @brief Block that follows another in a file.
 * @param block Block.
 * @return Next one, or zero after the last.
 */
static inline Battle3993A0Object4* next_block(Battle3993A0Object4* block)
{
    if (block->unk0c == 0)
    {
        return 0;
    }

    return (Battle3993A0Object4*)((u8*)block + block->unk0c);
}

/**
 * @brief Random part of a range around zero.
 * @param range Size of the range.
 * @return Value from minus half of it to half of it.
 */
static inline float random_spread(float range)
{
    return range * (0.5f - battle_random_unit());
}

/**
 * @brief Pick a random direction.
 * @param out Direction, not of unit length.
 */
static inline void random_direction(FieldVec4A* out)
{
    out->z = 0.5f - battle_random_fraction();
    out->y = 0.5f - battle_random_fraction();
    out->x = 0.5f - battle_random_fraction();
}

/**
 * @brief Number of frames of a picture.
 * @param data Picture table.
 * @param index Picture.
 * @return Its number of frames.
 */
static inline u8 get_frame_count(Battle3993A0Object* data, s32 index)
{
    s32* offsets = data->unk04;

    u8* bytes = (u8*)data;

    return bytes[offsets[index]];
}

/**
 * @brief Pick a random frame.
 * @param count Number of frames.
 * @return Frame below the count.
 */
static inline s32 random_frame(u8 count)
{
    return count * battle_random_fraction();
}

/**
 * @brief Set a particle's scale range.
 * @param particle Particle.
 * @param start Value at the start.
 * @param end Value at the end.
 */
static inline void set_scale(Battle3993A0Object3* particle, float start, float end)
{
    particle->unkc8.unk00 = start;
    particle->unkc8.unk04 = end;
}

/**
 * @brief Set a particle's alpha range.
 * @param particle Particle.
 * @param start Value at the start.
 * @param end Value at the end.
 */
static inline void set_alpha(Battle3993A0Object3* particle, float start, float end)
{
    particle->unkd4.unk00 = start;
    particle->unkd4.unk04 = end;
}

/**
 * @brief Set a particle's place in its strand.
 * @param particle Particle.
 * @param order Place, from one.
 */
static inline void set_order(Battle3993A0Object3* particle, s32 order)
{
    particle->unke8 = order;
}

/**
 * @brief Clear a particle's forces.
 * @param particle Particle.
 */
static inline void clear_forces(Battle3993A0Object3* particle)
{
    clear_vector((LibVector4*)&particle->unka0);
    clear_vector((LibVector4*)&particle->unkb0);
}

/**
 * @brief Emit the thunder strands that are due in this frame. Every strand is a chain of segments with random direction, width, speed and picture.
 * @param self Thunder model that emits.
 */
void emit_thunder_strands(Battle3993A0Object2* self)
{
    float emitted = self->unkb1c;

    if (!(self->unkb14 & 1))
    {
        emitted *= g_frame_ticks;
    }

    bool spreads_outward = true;
    float emission_count = self->unkb20;
    float next_emission_count = emission_count + emitted;
    self->unkb20 = next_emission_count;
    Battle3993A0Object3* cell = 0;
    s32 index = 0;
    float start_radius = self->unkb2c;
    s32 strand_groups = (s32)next_emission_count - (s32)emission_count;

    if (start_radius < 0.0f)
    {
        spreads_outward = false;
        start_radius = -start_radius;
    }

    float inverse_start_radius = 1.0f / start_radius;
    float interval_spread = self->unkb8c;
    bool has_interval_spread = false;

    if (interval_spread > 0.0f)
    {
        has_interval_spread = true;
    }

    Battle3993A0Object4* block = self->unkb0c;

    while (true)
    {
        if (block->unk00 == 0x50534946)
        {
            break;
        }

        block = next_block(block);

        if (block == 0)
        {
            return;
        }
    }

    Battle3993A0Object* images = (Battle3993A0Object*)block->unk10;
    u8 frame_count = get_frame_count(images, self->unkb10);
    s32 segment_count = self->unkb92;
    s32 strand_count = self->unkb90;
    float position_spread = self->unkb74;
    bool has_position_spread = position_spread > 0.0f;
    float width_spread = self->unkb7c;
    bool has_width_spread = width_spread > 0.0f;
    float speed_spread = self->unkb68;
    bool has_speed_spread = speed_spread > 0.0f;
    FieldVec4A direction = self->unkb30;
    bool any_direction = (direction.x == 0.0f && direction.y == 0.0f) && direction.z == 0.0f;
    float angle_spread;
    bool has_angle_spread;

    if (!any_direction)
    {
        angle_spread = direction.w;
        has_angle_spread = angle_spread != 0.0f;
    }

    FieldVec4A end_offset = self->unkb50;
    bool has_end_offset = (end_offset.x != 0.0f || end_offset.y != 0.0f) || end_offset.z != 0.0f;
    vu0_load_position_vf5(&end_offset);

    for (s32 burst = 0; burst < strand_groups; burst++)
    {
        if (any_direction)
        {
            random_direction(&direction);
            func_004EA000(&direction);
        }
        else
        {
            direction = self->unkb30;

            if (has_angle_spread)
            {
                FieldVec4A origin;
                FieldVec4A axis;

                clear_vector((LibVector4*)&origin);
                random_direction(&axis);
                origin.w = 1.0f;
                turn_direction_toward(&origin, &axis, (Battle3ADD30Object*)&direction, angle_spread, 0);
            }
        }

        direction.w = 1.0f;
        vu0_load_vf1(&direction);
        vu0_set_vf3(start_radius);
        float length_now = self->unkb60;

        if (spreads_outward)
        {
            vu0_mulx_xyz_vf2_vf1_vf3x();
        }
        else
        {
            FieldVec4A velocity;

            random_direction(&velocity);
            func_004EA000(&velocity);
            vu0_particle_load_force(&velocity);
            vu0_mulx_xyz_vf2_vf10_vf3x();
        }

        if (self->unkb94 != 0)
        {
            vu0_subw_x_vf3_vf0_one_mulx_xyz_vf1_vf1_vf3x();
        }

        if (has_end_offset)
        {
            if (self->unkb94 == 0)
            {
                vu0_set_vf6(length_now);
                vu0_add_xyz_vf3_vf2_vf5_mulaw_xyz_acc_vf2_one();
                vu0_maddx_xyz_vf4_vf1_vf6x();
            }
            else
            {
                vu0_mulw_xyz_vf3_vf2_one_mulw_xyz_vf4_vf5_one();
            }

            float old_length = length_now;
            FieldVec4A start;
            FieldVec4A end;

            vu0_particle_load_color_velocity(&self->unkb30);
            vu0_store_vf3_vf4(&start, &end);
            set_thunder_direction((Battle399320Object*)self, &start, &end);
            length_now = self->unkb60;
            self->unkb60 = old_length;

            if (self->unkb94 != 0)
            {
                length_now = old_length * (length_now * inverse_start_radius);
            }

            vu0_load_vf1(&self->unkb30);
            vu0_particle_store_color_velocity(&self->unkb30);
        }

        FieldVec4A position = self->unkb40;

        if (has_position_spread)
        {
            FieldVec4A offset;

            random_direction(&offset);
            offset.w = 1.0f;
            vu0_add_spread_xyz(&position, &offset, position_spread);
        }

        float width = self->unkb78;

        if (has_width_spread)
        {
            width += random_spread(width_spread);
        }

        float growth_speed = self->unkb64;

        if (has_speed_spread)
        {
            growth_speed += speed_spread * random_spread(growth_speed);
        }

        FieldVec4A velocity;

        vu0_store_decoded_quaternion_second(&velocity);

        for (s32 strand = 0; strand < strand_count; strand++)
        {
            Battle3993A0Object3* previous = 0;

            for (s32 i = 0; i < segment_count; i++)
            {
                cell = 0;
                ((LibImageModel*)self)->claim_cell((LibVector4*)&velocity, (LibCommonGridCell**)&cell, &index);

                if (cell != 0)
                {
                    clear_vector((LibVector4*)&cell->unk60);
                    cell->unkea = 0;
                    cell->unk70 = previous;
                    cell->unk74 = 0;
                    cell->unk30 = 0.0f;
                    cell->unkdc = growth_speed;
                    cell->unk20 = position;
                    vu0_store_grid_frame_vector(cell->unk80);
                    cell->unkd0 = length_now;
                    set_scale(cell, self->unkb6c.unk00, self->unkb6c.unk04);
                    set_alpha(cell, self->unkb80.unk00, self->unkb80.unk04);

                    float jitter_interval = self->unkb88;

                    if (has_interval_spread)
                    {
                        jitter_interval += random_spread(interval_spread);
                    }

                    cell->unke0 = jitter_interval;
                    set_order(cell, i + 1);
                    cell->unke4 = width;
                    clear_forces(cell);
                    cell->unkc4 = 0;
                    choose_thunder_offset((Battle399010Object2*)cell);
                    Battle3993A0Object3* new_cell;
                    s32 frame = random_frame(frame_count);

                    new_cell = cell;
                    new_cell->unk64 = frame;

                    if (previous != 0)
                    {
                        previous->unk74 = cell;
                    }

                    previous = cell;
                }
            }
        }
    }
}

/**
 * @brief Emit thunder strands with the stack on the scratchpad.
 * @param self Thunder model that emits.
 */
void emit_thunder_strands_on_scratchpad(void* self)
{
    u32 stack;
    u64* guard = (u64*)SCRATCHPAD_STACK_GUARD_ADDRESS;
    u64 mark = SCRATCHPAD_STACK_GUARD;
    set_scratchpad_guard(guard, mark);
    stack = ee_use_scratchpad_stack();
    emit_thunder_strands((Battle3993A0Object2*)self);
    ee_restore_stack(stack);
    check_scratchpad_guard(guard, mark, 93, D_3E9D70, 1103);
}

/**
 * @brief Emit the strands of a thunder model if its grid is ready. The scratchpad holds the stack when it is free.
 * @param self Thunder model to update.
 */
void update_thunder_emission(LibImageModel* self)
{
    LibGridBase* grid = self->reference;

    if (grid != 0 && grid->func_slotc0() != 0)
    {
        if (g_battle->unk2c_bits.bit3 == 0)
        {
            g_battle->unk2c_bits.bit3 = 1;
            emit_thunder_strands_on_scratchpad(self);
            g_battle->unk2c_bits.bit3 = 0;
            return;
        }

        emit_thunder_strands((Battle3993A0Object2*)self);
    }
}

struct Battle39A2D0Object
{
    u8 unk00[0x6E];
    s16 unk6c;
    u8 unk6e[0xA34];
    float unkaa4;
    u8 unkaa8[0x14];
    s32 unkabc;
    u8 unkac0[0x1F];
    s8 unkadf;
    s8 unkae0;
    u8 unkae1[0x2B];
    void* unkb0c;
    void* unkb10;
    u8 unkb14[0x14];
    s32 unkb28;
};

/**
 * @brief Set the primitive, blend mode and image of a thunder model.
 * @param self Thunder model to set up.
 */
void set_up_thunder_model(Battle39A2D0Object* self)
{
    self->unk6c = 0x5103;
    func_004643F0(self, 4, 0, self->unkb28, 0.5f);
    func_004663C0(self, self->unkb0c, self->unkb10);
    self->unkadf = 0;
    self->unkabc = 0;
    self->unkae0 = 1;
    self->unkaa4 = 1.0f;
}
