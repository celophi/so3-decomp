#include "overlays/3253-00/effects/spark_object.h"
#include "overlays/3253-00/characters/stack_guard.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_emitters.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3253-00/effects/inline_methods.h"
#include "overlays/3253-00/effects/tail_line_object.h"
#include "overlays/3253-00/interface/battle_interface_input.h"
#include "overlays/3253-00/interface/effect_manager.h"

class Battle39C0E0Object2;
class Battle3BE670Object2;
class LibImageModel;
struct Battle39C3A0Object;
struct Battle39C420Object7;
struct Battle3CD610Object2;
struct Battle3CD610Object3;
struct Battle3CF430Object3;
struct Battle3D44C0Object2;
struct Battle3D5280Object2;
struct FieldArgumentStore12;
struct WordNonzeroOwnertext_003906F0;

struct Battle39B420Object
{
    FieldVec4A unk00;
    FieldVec4A unk10;
    float unk20;
    float unk24;
    float unk28;
    float unk2c;
    FieldVec4A unk30;
    FieldVec4A unk40;
    FieldVec4A unk50;
    FieldVec4A unk60;
    FieldVec4A unk70;
    s32 unk80;
    s32 unk84;
    s32 unk88;
    float unk8c;
    s32 unk90;
    s32 unk94;
    s32 unk98;
    s32 unk9c;
    s32 unka0;
    s32 unka4;
    s32 unka8;
    s32 unkac;
    s32 unkb0;
    s32 unkb4;
    s32 unkb8;
    float unkbc;
    float unkc0;
    s32 unkc4;
    s32 unkc8;
    float unkcc;
    s32 unkd0;
    s32 unkd4;
    float unkd8;
    s32 unkdc;
    s32 unke0;
    s32 unke4;
    u8 unke8[0x38];
    s8 unk120;
    s8 unk121;
    s8 unk122;
    s8 unk123;
    s8 unk124;
    s8 unk125;
    s8 unk126;
    s8 unk127;
};

/**
 * @brief Fill in the default settings of a spark emitter.
 * @param self Emitter, not used.
 * @param settings Settings to fill.
 */
void set_default_spark_settings(s32 self, Battle39B420Object* settings)
{
    clear_vector((LibVector4*)&settings->unk00);
    settings->unk88 = 0;
    settings->unk8c = 1.0f;
    settings->unk90 = 0;
    settings->unk94 = 0;
    settings->unk98 = 2;
    settings->unk9c = 0;
    settings->unk80 = 0;
    settings->unka0 = 0;
    settings->unk84 = 7;
    clear_vector((LibVector4*)&settings->unk10);
    settings->unka4 = 0;
    settings->unka8 = 0;
    settings->unkac = 0;
    settings->unkb0 = 0;
    clear_vector((LibVector4*)&settings->unk30);
    clear_vector((LibVector4*)&settings->unk40);
    settings->unkb4 = 0;
    settings->unkb8 = 0;
    clear_vector((LibVector4*)&settings->unk50);
    clear_vector((LibVector4*)&settings->unk60);
    clear_vector((LibVector4*)&settings->unk70);
    settings->unk20 = 128.0f;
    settings->unk24 = 128.0f;
    settings->unk28 = 128.0f;
    settings->unk2c = 128.0f;
    settings->unkbc = 1.0f;
    settings->unkc0 = 1.0f;
    settings->unkc4 = 0;
    settings->unkc8 = 0;
    settings->unkd8 = -1.0f;
    settings->unkd0 = 0;
    settings->unkd4 = 0;
    settings->unkcc = 1.0f;
    settings->unkdc = 100;
    settings->unke0 = 1;
    settings->unke4 = 0;
    settings->unk120 = 0;
    settings->unk121 = 0;
    settings->unk122 = 1;
    settings->unk123 = 0;
    settings->unk124 = 0;
    settings->unk125 = 0;
    settings->unk126 = 0;
    settings->unk127 = 0;
}

extern u8 D_167480[];
extern u8 D_167544[];
extern u8 D_167560[];
extern u8 D_167624[];
extern u8 D_167640[];
extern u8 D_167704[];
extern u8 D_167720[];
extern u8 D_1677E4[];
extern u8 D_167800[];
extern u8 D_1678C4[];
extern u8 D_1678E0[];
extern u8 D_1679A4[];
extern u8 D_1679C0[];
extern u8 D_167A84[];

/** Registration state an object keeps after its other data. */
class Battle39B500Task
{
public:
    Battle39B500Task()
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

    virtual ~Battle39B500Task();

    virtual void func_slot0C();
};

class Battle39B500ModelBase : public LibImageModel, public Battle39B500Task
{
public:
    Battle39B500ModelBase();

    void set_uv_scale(float value, float value2)
    {
        unkb1c = value;
        unkb18 = value2;
    }

    void set_blend(s32 value, s32 value2)
    {
        unkb0c = value;
        unkb10 = value2;
    }

    virtual ~Battle39B500ModelBase();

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

// TODO: The constructor and clear only match when the compiler knows they don't throw; the original probably saw their
// bodies.
struct Battle39B500Vector : LibVector4
{
    Battle39B500Vector() throw();

    Battle39B500Vector& operator=(const Battle39B500Vector& other)
    {
        *(unsigned __int128*)this = *(const unsigned __int128*)&other;
        return *this;
    }

    void clear() throw();
};

/** Settings of the particle effect to create. */
struct Battle39B500Settings
{
    Battle39B500Vector unk00;
    Battle39B500Vector unk10;
    Battle39B500Vector unk20;
    Battle39B500Vector unk30;
    Battle39B500Vector unk40;
    FieldVec4A unk50;
    FieldVec4A unk60;
    FieldVec4A unk70;
    s32 unk80;
    s32 unk84;
    s32 unk88;
    float unk8c;
    float unk90;
    s32 unk94;
    s32 unk98;
    float unk9c;
    s32 unka0;
    float unka4;
    float unka8;
    s32 unkac;
    float unkb0;
    float unkb4;
    float unkb8;
    float unkbc;
    float unkc0;
    float unkc4;
    float unkc8;
    float unkcc;
    s32 unkd0;
    float unkd4;
    float unkd8;
    s32 unkdc;
    s32 unke0;
    float unke4;
    u8 unke8[0x8];
    u8 unkf0[0x30];
    u8 unk120;
    u8 unk121;
    u8 unk122;
    u8 unk123;
    u8 unk124;
    u8 unk125;
    u8 unk126;
    u8 unk127;
};

struct Battle39B500Part
{
    Battle39B500Part() throw();

    u8 unk00[0x30];
};

class Battle39B500Model : public Battle39B500ModelBase
{
public:
    Battle39B500Model()
    {
        unkb94 = 7;
        unkb40.clear();
        unkb90 = 0;
        unkb9c = 0.0f;
        unkb98 = 0.0f;
        unkbb4 = -1;
        unkbb8 = -1;
        unkbf0 = 0;
    }

    void set_unkb9c(float value)
    {
        unkb9c = 60.0f * value;
    }

    virtual ~Battle39B500Model();

    virtual void func_slot0C();

    Battle39B500Vector unkb30;
    Battle39B500Vector unkb40;
    Battle39B500Vector unkb50;
    Battle39B500Vector unkb60;
    Battle39B500Vector unkb70;
    Battle39B500Vector unkb80;
    s32 unkb90;
    s32 unkb94;
    float unkb98;
    float unkb9c;
    float unkba0;
    float unkba4;
    float unkba8;
    float unkbac;
    float unkbb0;
    s32 unkbb4;
    s32 unkbb8;
    u8 unkbbc[0x4];
    Battle39B500Part unkbc0;
    u8 unkbf0;
    u8 unkbf1;
};

/** Particle grid with its cells and trail elements. */
class BattleSparkGridRoot : public LibClass173A28
{
public:
    BattleSparkGridRoot();

    virtual ~BattleSparkGridRoot();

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

class BattleSparkGridTask : public BattleSparkGridRoot, public Battle39B500Task
{
public:
    BattleSparkGridTask()
    {
        unk44 = 0;
    }

    virtual ~BattleSparkGridTask();

    s32 unk44;
};

class BattleSparkGridBase : public BattleSparkGridTask
{
public:
    BattleSparkGridBase()
    {
        unk9c = 1.0f;
        BattleSparkGridRoot::unk04 = 1;
        unka3 = unka4 = unka5 = unka6 = false;
        unka7 = 0;
        unka8 = 0;
    }

    virtual ~BattleSparkGridBase();

    void set_size(float width, float height, float half)
    {
        unk80 = width;
        unk84 = half * height;
    }

    void set_unk8c(float value)
    {
        unk8c = 490.0f * value;
    }

    void set_shape(float width, float height, const FieldVec4A* angles, const FieldVec4A* speeds)
    {
        float half = 0.5f;
        set_size(width, height, half);
        set_rotation(angles, speeds, half);
    }

    void set_unk90(s32 value, float value2)
    {
        unk94 = value;
        unk90 = value2;
    }

    void set_rotation(const FieldVec4A* angles, const FieldVec4A* speeds, float half)
    {
        unk50 = *angles;
        vu0_load_vf1(speeds);
        vu0_set_vf2(half);

        if (angles->x != 0.0f || speeds->x != 0.0f)
        {
            unka4 = 1;
        }

        if (angles->y != 0.0f || speeds->y != 0.0f)
        {
            unka5 = 1;
        }

        if (angles->z != 0.0f || speeds->z != 0.0f)
        {
            unka6 = 1;
        }

        vu0_mulx_xyz_vf1_vf1_vf2x();

        if (unka4 || unka5 || unka6)
        {
            unka3 = 1;
        }
        else
        {
            unka3 = 0;
        }

        vu0_store_grid_frame_vector(&unk60);
    }

    void set_unk70(const FieldVec4A* value)
    {
        unk70 = *value;

        if (value->w != 0.0f)
        {
            unka7 = 1;
        }
        else
        {
            unka7 = 0;
        }
    }

    u8 unk48[0x8];
    FieldVec4A unk50;
    FieldVec4A unk60;
    FieldVec4A unk70;
    float unk80;
    float unk84;
    float unk88;
    float unk8c;
    float unk90;
    s32 unk94;
    float unk98;
    float unk9c;
    u8 unka0;
    u8 unka1;
    u8 unka2;
    bool unka3;
    bool unka4;
    bool unka5;
    bool unka6;
    bool unka7;
    u8 unka8;
    u8 unka9;
    u8 unkaa;
};

class BattleSparkGrid : public BattleSparkGridBase
{
public:
    BattleSparkGrid()
    {
    }

    virtual ~BattleSparkGrid();
};

/** Particle grid with its cells and trail elements. */
class BattleSparkTiledGridRoot : public LibClass173A28
{
public:
    BattleSparkTiledGridRoot();

    virtual ~BattleSparkTiledGridRoot();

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

class BattleSparkTiledGridTask : public BattleSparkTiledGridRoot, public Battle39B500Task
{
public:
    BattleSparkTiledGridTask()
    {
        unk44 = 0;
    }

    virtual ~BattleSparkTiledGridTask();

    s32 unk44;
};

class BattleSparkTiledGridBase : public BattleSparkTiledGridTask
{
public:
    BattleSparkTiledGridBase()
    {
        unk9c = 1.0f;
        BattleSparkTiledGridRoot::unk04 = 1;
        unka3 = unka4 = unka5 = unka6 = false;
        unka7 = 0;
        unka8 = 0;
    }

    virtual ~BattleSparkTiledGridBase();

    void set_size(float width, float height, float half)
    {
        unk80 = width;
        unk84 = half * height;
    }

    void set_unk8c(float value)
    {
        unk8c = 490.0f * value;
    }

    void set_shape(float width, float height, const FieldVec4A* angles, const FieldVec4A* speeds)
    {
        float half = 0.5f;
        set_size(width, height, half);
        set_rotation(angles, speeds, half);
    }

    void set_unk90(s32 value, float value2)
    {
        unk94 = value;
        unk90 = value2;
    }

    void set_rotation(const FieldVec4A* angles, const FieldVec4A* speeds, float half)
    {
        unk50 = *angles;
        vu0_load_vf1(speeds);
        vu0_set_vf2(half);

        if (angles->x != 0.0f || speeds->x != 0.0f)
        {
            unka4 = 1;
        }

        if (angles->y != 0.0f || speeds->y != 0.0f)
        {
            unka5 = 1;
        }

        if (angles->z != 0.0f || speeds->z != 0.0f)
        {
            unka6 = 1;
        }

        vu0_mulx_xyz_vf1_vf1_vf2x();

        if (unka4 || unka5 || unka6)
        {
            unka3 = 1;
        }
        else
        {
            unka3 = 0;
        }

        vu0_store_grid_frame_vector(&unk60);
    }

    void set_unk70(const FieldVec4A* value)
    {
        unk70 = *value;

        if (value->w != 0.0f)
        {
            unka7 = 1;
        }
        else
        {
            unka7 = 0;
        }
    }

    u8 unk48[0x8];
    FieldVec4A unk50;
    FieldVec4A unk60;
    FieldVec4A unk70;
    float unk80;
    float unk84;
    float unk88;
    float unk8c;
    float unk90;
    s32 unk94;
    float unk98;
    float unk9c;
    u8 unka0;
    u8 unka1;
    u8 unka2;
    bool unka3;
    bool unka4;
    bool unka5;
    bool unka6;
    bool unka7;
    u8 unka8;
    u8 unka9;
    u8 unkaa;
};

class BattleSparkTiledGridMiddle : public BattleSparkTiledGridBase
{
public:
    virtual ~BattleSparkTiledGridMiddle();
};

class BattleSparkTiledGrid : public BattleSparkTiledGridMiddle
{
public:
    virtual ~BattleSparkTiledGrid();

    u8 unkb0[0x10];
};

struct Battle39B500Object4
{
    Battle39B500Model* unk00;
    BattleSparkGrid* unk04;
    s8 unk08;
};

/**
 * @brief Create the spark model and its particle grid from the settings and add the model to the effect manager. Sparks with an image use the tiled grid.
 * @param settings Settings of the sparks.
 * @return One, or zero when something could not be made.
 */
s32 BattleSparkEmitter::create_model(const void* settings)
{
    Battle39B500Object4* self = (Battle39B500Object4*)this;
    Battle39B500Model* model = new (559, D_3E9DB0) Battle39B500Model;

    if (model != 0)
    {
        if (((const Battle39B500Settings*)settings)->unk80 != 0)
        {
            self->unk08 = 1;
            BattleSparkTiledGrid* made_grid = new (564, D_3E9DB0) BattleSparkTiledGrid;

            if (made_grid != 0)
            {
                self->unk04 = (BattleSparkGrid*)made_grid;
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
            BattleSparkGrid* made_grid = new (576, D_3E9DB0) BattleSparkGrid;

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

    BattleSparkGrid* grid = self->unk04;
    grid->set_range(((const Battle39B500Settings*)settings)->unkac, ((const Battle39B500Settings*)settings)->unkb0);
    grid->set_shape(((const Battle39B500Settings*)settings)->unkb4, ((const Battle39B500Settings*)settings)->unkb8,
                    &((const Battle39B500Settings*)settings)->unk50, &((const Battle39B500Settings*)settings)->unk60);
    grid->set_unk70(&((const Battle39B500Settings*)settings)->unk70);
    grid->set_unk8c(((const Battle39B500Settings*)settings)->unke4);
    grid->unk88 = ((const Battle39B500Settings*)settings)->unkd8;
    grid->set_unk90(((const Battle39B500Settings*)settings)->unkd0, ((const Battle39B500Settings*)settings)->unkd4);
    grid->unk98 = ((const Battle39B500Settings*)settings)->unkcc;
    grid->unka0 = ((const Battle39B500Settings*)settings)->unk121;
    grid->unka1 = ((const Battle39B500Settings*)settings)->unk122;
    grid->unka2 = ((const Battle39B500Settings*)settings)->unk123;
    grid->unka8 = ((const Battle39B500Settings*)settings)->unk124;
    grid->unka9 = ((const Battle39B500Settings*)settings)->unk125;
    grid->resize(((const Battle39B500Settings*)settings)->unkdc, ((const Battle39B500Settings*)settings)->unke0);
    grid->unkaa = ((const Battle39B500Settings*)settings)->unk126;
    grid->Battle39B500Task::unk14 = ((const Battle39B500Settings*)settings)->unk127;
    s32 slot = -1;

    if (grid->func_slotC0())
    {
        model->set_translation_vector(&((const Battle39B500Settings*)settings)->unk00);
        model->unkb14 = ((const Battle39B500Settings*)settings)->unk88;
        model->set_uv_scale(((const Battle39B500Settings*)settings)->unk8c, ((const Battle39B500Settings*)settings)->unk90);
        model->unkb24 = ((const Battle39B500Settings*)settings)->unk94;
        model->unkb28 = ((const Battle39B500Settings*)settings)->unk98;
        model->unkb2c = ((const Battle39B500Settings*)settings)->unk9c;
        model->set_blend(((const Battle39B500Settings*)settings)->unk80, ((const Battle39B500Settings*)settings)->unka0);
        model->unkb94 = ((const Battle39B500Settings*)settings)->unk84;
        model->unkb40 = ((const Battle39B500Settings*)settings)->unk10;
        set_spark_velocity((Battle39C3A0Object*)model, (FieldVec4A*)&((const Battle39B500Settings*)settings)->unk30,
                           (void*)&((const Battle39B500Settings*)settings)->unk40, 0);
        model->unkb70 = ((const Battle39B500Settings*)settings)->unk20;
        float frames_per_second = 60.0f;
        model->unkb9c = frames_per_second * -((const Battle39B500Settings*)settings)->unka4;
        model->unkb98 = ((const Battle39B500Settings*)settings)->unka8;
        model->unkbf0 = ((const Battle39B500Settings*)settings)->unk120;
        model->unkbf1 = ((const Battle39B500Settings*)settings)->unk126;

        if (((const Battle39B500Settings*)settings)->unk120 != 0)
        {
            memcpy(&model->unkbc0, ((const Battle39B500Settings*)settings)->unkf0, 0x30);
        }

        model->set_scale(((const Battle39B500Settings*)settings)->unkbc, ((const Battle39B500Settings*)settings)->unkc0,
                         ((const Battle39B500Settings*)settings)->unkc4);
        model->unkbac = ((const Battle39B500Settings*)settings)->unkc8;
        slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, model, 0, 3);
    }

    if (slot >= 0)
    {
        func_00466A40(model, grid);
        model->Battle39B500Task::unk00 = 3;
        model->Battle39B500Task::unk04 = slot;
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

struct Battle39BC80Object
{
    s32 unk00;
    u8 unk04[0x3C];
    s32 unk40;
};

/**
 * @brief Destroy the base part of a spark grid.
 * @param self Grid part to destroy.
 * @param flags Positive to also free the memory.
 * @return The grid part.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003954D0(Battle39BC80Object* self, s16 flags)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_167560;
        self->unk40 = (s32)D_167624;

        if (self != 0)
        {
            self->unk00 = (s32)D_167640;
            self->unk40 = (s32)D_167704;
            func_003CFFB0((Battle3D44C0Object2*)self, 0);
        }

        if (flags > 0)
        {
            func_00446630(self);
        }
    }

    return self;
}

struct Battle39BD10Object
{
    s32 unk00;
    u8 unk04[0x3C];
    s32 unk40;
};

/**
 * @brief Destroy the task part of a spark grid.
 * @param self Grid part to destroy.
 * @param flags Positive to also free the memory.
 * @return The grid part.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00395560(Battle39BD10Object* self, s16 flags)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_167640;
        self->unk40 = (s32)D_167704;
        func_003CFFB0((Battle3D44C0Object2*)self, 0);

        if (flags > 0)
        {
            func_00446630(self);
        }
    }

    return self;
}

struct Battle39BD80Object
{
    s32 unk00;
    u8 unk04[0x3C];
    s32 unk40;
};

/**
 * @brief Destroy the middle part of a tiled spark grid.
 * @param self Grid part to destroy.
 * @param flags Positive to also free the memory.
 * @return The grid part.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003955D0(Battle39BD80Object* self, s16 flags)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_167800;
        self->unk40 = (s32)D_1678C4;

        if (self != 0)
        {
            self->unk00 = (s32)D_1678E0;
            self->unk40 = (s32)D_1679A4;

            if (self != 0)
            {
                self->unk00 = (s32)D_1679C0;
                self->unk40 = (s32)D_167A84;
                func_003D0D80((Battle3D5280Object2*)self, 0);
            }
        }

        if (flags > 0)
        {
            func_00446630(self);
        }
    }

    return self;
}

struct Battle39BE30Object
{
    s32 unk00;
    u8 unk04[0x3C];
    s32 unk40;
};

/**
 * @brief Destroy the base part of a tiled spark grid.
 * @param self Grid part to destroy.
 * @param flags Positive to also free the memory.
 * @return The grid part.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00395680(Battle39BE30Object* self, s16 flags)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_1678E0;
        self->unk40 = (s32)D_1679A4;

        if (self != 0)
        {
            self->unk00 = (s32)D_1679C0;
            self->unk40 = (s32)D_167A84;
            func_003D0D80((Battle3D5280Object2*)self, 0);
        }

        if (flags > 0)
        {
            func_00446630(self);
        }
    }

    return self;
}

struct Battle39BEC0Object
{
    s32 unk00;
    u8 unk04[0x3C];
    s32 unk40;
};

/**
 * @brief Destroy the task part of a tiled spark grid.
 * @param self Grid part to destroy.
 * @param flags Positive to also free the memory.
 * @return The grid part.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00395710(Battle39BEC0Object* self, s16 flags)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_1679C0;
        self->unk40 = (s32)D_167A84;
        func_003D0D80((Battle3D5280Object2*)self, 0);

        if (flags > 0)
        {
            func_00446630(self);
        }
    }

    return self;
}

struct Battle39BF30Object
{
    s32 unk00;
    u8 unk04[0x3C];
    s32 unk40;
};

/**
 * @brief Destroy a spark grid.
 * @param self Grid to destroy.
 * @param flags Positive to also free the memory.
 * @return The grid.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00395780(Battle39BF30Object* self, s16 flags)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_167480;
        self->unk40 = (s32)D_167544;

        if (self != 0)
        {
            self->unk00 = (s32)D_167560;
            self->unk40 = (s32)D_167624;

            if (self != 0)
            {
                self->unk00 = (s32)D_167640;
                self->unk40 = (s32)D_167704;
                func_003CFFB0((Battle3D44C0Object2*)self, 0);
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
 * @brief Keep a scale of the class's own.
 * @param x Scale along X.
 * @param y Scale along Y.
 * @param z Scale along Z.
 */
void BattleSparkModel::set_scale(float x, float y, float z)
{
    unkba0 = x;
    unkba4 = y;
    unkba8 = z;
}

/**
 * @brief Test whether the cells of a spark grid could be allocated.
 * @return Nonzero when the grid has cells.
 */
s32 BattleSparkGridRoot::func_slotC0()
{
    WordNonzeroOwnertext_003906F0* self = (WordNonzeroOwnertext_003906F0*)this;
    return self->unk14 != 0;
}

/** @brief Destroy the model. */
BattleSparkModel::~BattleSparkModel()
{
}

/**
 * @brief Return the value that was passed in.
 * @param value Any pointer.
 * @return The same pointer.
 */
void* func_00395920(void* value)
{
    return value;
}

struct Battle39C0E0Object3
{
    s32 unk00;
    Battle39C0E0Object2* unk04;
    u8 unk08;
    u8 unk09[0x3];
    s32 unk0c;
};

struct Battle39C0E0ObjectBase
{
    u8 unk00[0x18];
};

class Battle39C0E0Object : public Battle39C0E0ObjectBase
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();
};

class Battle39C0E0Object2
{
public:
    virtual void func_slot08(s32 value0);
};

/**
 * @brief Delete the sparks and their model.
 * @param self Spark effect to work on.
 * @param flags Above zero to free the memory too.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00395930(Battle39C0E0Object3* self, s16 flags)
{
    if (self != 0)
    {
        self->unk0c = (s32)D_16E590;
        void* state = (void*)self->unk00;

        if (state != 0)
        {
            lib_image_model_release((LibImageModel*)state);
            ((Battle39C0E0Object*)(self->unk00 + 0xAF0))->func_slot0C();
        }

        if (self->unk08 != 0)
        {
            Battle39C0E0Object2* target = self->unk04;

            if (target != 0)
            {
                target->func_slot08(1);
            }

            self->unk04 = 0;
        }
        else
        {
            Battle39C0E0Object2* target2 = self->unk04;

            if (target2 != 0)
            {
                target2->func_slot08(1);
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

struct Battle39C1D0Object
{
    s32 unk00;
    u8 unk04[0x3C];
    s32 unk40;
};

/**
 * @brief Destroy a tiled spark grid.
 * @param self Grid to destroy.
 * @param flags Positive to also free the memory.
 * @return The grid.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00395A20(Battle39C1D0Object* self, s16 flags)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_167720;
        self->unk40 = (s32)D_1677E4;

        if (self != 0)
        {
            self->unk00 = (s32)D_167800;
            self->unk40 = (s32)D_1678C4;

            if (self != 0)
            {
                self->unk00 = (s32)D_1678E0;
                self->unk40 = (s32)D_1679A4;

                if (self != 0)
                {
                    self->unk00 = (s32)D_1679C0;
                    self->unk40 = (s32)D_167A84;
                    func_003D0D80((Battle3D5280Object2*)self, 0);
                }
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
 * @brief Create the spark part of an effect without a model.
 * @param self Spark effect to work on.
 */
void* func_00395AE0(FieldArgumentStore12* self)
{
    self->unk0c = D_15EDA0;
    self->unk00 = 0;
    self->unk04 = 0;
    self->unk08 = 0;
    self->unk0c = D_16E590;
    return self;
}

/** @brief End the tail line of the spark, if it has one. */
inline BattlePoolCell3D64E0::~BattlePoolCell3D64E0()
{
    if (unkc8 >= 0)
    {
        BattleData_18_c0* tail_lines = g_battle->app->tail_lines;
        BattlePoolRecord39C2C0* line = (BattlePoolRecord39C2C0*)(((BattleData_18_c0_4*)*(s32*)&tail_lines->unk04)->unk14 + (unkc8 << 7));
        line->unk7c = 1;
        line->unk78 = 0;
        unkc8 = -1;
    }
}

struct Battle39C3A0Object
{
    u8 unk00[0xA80];
    Battle3CD610Object2* unka80;
    u8 unka84[0x88];
    s32 unkb0c;
    u8 unkb10[0x40];
    FieldVec4A unkb50;
    u8 unkb60[56];
    float unkb98;
};

/**
 * @brief Set the motion of new sparks.
 * @param self Spark effect to work on.
 * @param velocity Starting speed.
 * @param acceleration Change of the speed.
 * @param applies_to_all Nonzero to change the sparks that are alive too.
 * TODO: My guess is that the vectors are speed and acceleration, because the second one is halved.
 */
void set_spark_velocity(Battle39C3A0Object* self, FieldVec4A* velocity, void* acceleration, s32 applies_to_all)
{
    self->unkb50 = *velocity;
    vu0_scale_xyz(self->unkb60, acceleration, 0.5f);

    if (applies_to_all != 0)
    {
        if (self->unkb0c != 0)
        {
            set_tiled_spark_motion(self->unka80, (s32)velocity, (Battle3CD610Object3*)acceleration, self->unkb98);
        }
        else
        {
            set_spark_motion(self->unka80, (s32)velocity, (Battle3CF430Object3*)acceleration, self->unkb98);
        }
    }
}

struct Battle39C420Object5
{
    u8 unk00[0x20];
    u8 unk20[2656];
    Battle39C420Object7* unka80;
    u8 unka84[0x88];
    s32 unkb0c;
    u8 unkb10[0x4];
    s32 unkb14;
    float unkb18;
    float unkb1c;
    float unkb20;
    u8 unkb24[0x8];
    float unkb2c;
    FieldVec4A unkb30;
    FieldVec4A unkb40;
    FieldVec4A unkb50;
    FieldVec4A unkb60;
    FieldVec4A unkb70;
    FieldVec4A unkb80;
    s32 unkb90;
    s32 unkb94;
    float unkb98;
    float unkb9c;
    float unkba0;
    float unkba4;
    float unkba8;
    float unkbac;
    s32 unkbb0;
    s32 unkbb4;
    s32 unkbb8;
    u8 unkbbc[0x4];
    FieldVec4A unkbc0;
    u8 unkbd0[0x20];
    u8 unkbf0;
    u8 unkbf1;
};

struct Battle39C420Object7
{
    u8 unk00[0xA3];
    u8 unka3;
};

struct Battle39C420Object
{
    FieldVec4A unk00;
    FieldVec4A unk10;
    float unk20;
    float unk24;
    s32 unk28;
    u8 unk2c;
    u8 unk2d;
    u8 unk2e;
};

struct Battle39C420Object6
{
    u8 unk00[0x20];
    FieldVec4A unk20;
    float unk30;
    s32 unk34;
    u8 unk38[0x8];
    s32 unk40;
    u8 unk44[0xC];
    FieldVec4A unk50;
    u8 unk60[16];
    u8 unk70[16];
    FieldVec4A unk80;
    FieldVec4A unk90;
    FieldVec4A unka0;
    s32 unkb0;
    s32 unkb4;
    float unkb8;
    float unkbc;
    float unkc0;
    float unkc4;
    s32 unkc8;
    s32 unkcc;
    s32 unkd0;
    s32 unkd4;
    s8 unkd8;
    u8 unkd9[0x27];
    FieldVec4A unk100;
};

struct Battle39C420Object4
{
    FieldVec4A unk00;
    FieldVec4A unk10;
    float unk20;
    float unk24;
    s32 unk28;
    s8 unk2c;
    s8 unk2d;
    u8 unk2e;
    u8 unk2f[0x1];
    s32 unk30;
    s32 unk34;
    u8 unk38[0x4];
    float unk3c;
    float unk40;
    s32 unk44;
    u8 unk48[0x8];
    Battle39C420Object7* unk50;
    Battle39C420Object5* unk54;
    s32 unk58;
    u8 unk5c[0x14];
};

/**
 * @brief Set the kind.
 * @param target The target.
 * @param kind The kind.
 */
static inline void set_kind(Battle39C420Object6* target, s32 kind)
{
    target->unk40 = kind;
}

/**
 * @brief Set the rotation and clear the vector after it.
 * @param target The target.
 * @param rotation New rotation.
 */
static inline void set_rotation(Battle39C420Object6* target, const FieldVec4A& rotation)
{
    target->unk90 = rotation;
    clear_vector((LibVector4*)&target->unka0);
}

/**
 * @brief Store the vector unit result as the first color and set the second one.
 * @param target The target.
 * @param color Second color.
 */
static inline void set_colors(Battle39C420Object6* target, const FieldVec4A& color)
{
    vu0_store_grid_frame_vector(target->unk70);
    target->unk80 = color;
}

/**
 * @brief Set the size.
 * @param target The target.
 * @param width Width.
 * @param height Height.
 */
static inline void set_size(Battle39C420Object6* target, float width, float height)
{
    target->unkb8 = width;
    target->unkbc = height;
}

/**
 * @brief Set the angle and its speed.
 * @param target The target.
 * @param angle Angle.
 * @param speed Speed.
 */
static inline void set_spin(Battle39C420Object6* target, float angle, float speed)
{
    target->unkc0 = angle;
    target->unkc4 = speed;
}

/**
 * @brief Set the three texture values.
 * @param target The target.
 * @param value First value.
 * @param value2 Second value.
 * @param value3 Third value.
 */
static inline void set_texture(Battle39C420Object6* target, s32 value, s32 value2, s32 value3)
{
    target->unkcc = value;
    target->unkd0 = value2;
    target->unkd4 = value3;
}

struct Battle39C420Object4Init : Battle39C420Object4
{
    Battle39C420Object4Init()
    {
    }

    ~Battle39C420Object4Init();
};

struct Battle39C420Object4Made : Battle39C420Object4Init
{
    Battle39C420Object4Made()
    {
        unk44 = (s32)D_16BB00;
        unk2c = 0;
        unk2d = 0;
        unk2e = 0;
        unk34 = 0;
        unk3c = 1.0f;
        unk40 = 1.0f;
        unk30 = 0;
        unk44 = (s32)D_16D690;
    }
};

/**
 * @brief Emit the sparks that are due in this frame, each with its own start, velocity, size and spin. They start in a random direction or evenly on a circle,
 * and a tail line can follow each of them.
 * @param self Spark model that emits.
 */
void emit_sparks(Battle39C420Object5* self)
{
    float emission_rate;
    float start_radius;
    float gravity;
    float velocity_spread;
    float spark_width;
    float spark_height;
    float size_spread;
    float spin_speed;
    float angle;
    Battle39C420Object6* spark;
    s32 cell_value;
    FieldVec4A color;
    FieldVec4A position_range;
    FieldVec4A velocity;
    FieldVec4A acceleration;
    FieldVec4A offset;
    FieldVec4A sine_and_cosine;
    FieldVec4A ring_direction;
    FieldVec4A squares;
    FieldVec4A start;
    FieldVec4A angles;
    FieldVec4A direction;
    bool has_velocity_spread;
    bool has_size_spread;
    bool spreads_x;
    bool spreads_y;
    bool spreads_z;
    bool flies_inward;
    bool spins;
    bool has_texture_animation;
    bool has_tail_line;
    s32 cell_index;
    s32 turns_to_direction;
    float angle_step;
    float offset_x;
    float offset_y;
    float offset_z;
    start_radius = self->unkb2c;
    s32 axis_flags = self->unkb94;

    if (self->unkb0c != 0)
    {
        turns_to_direction = self->unka80->unka3;
    }
    else
    {
        turns_to_direction = self->unka80->unka3;
    }

    color = self->unkb70;
    gravity = self->unkb9c;
    position_range = self->unkb40;
    velocity = self->unkb50;
    acceleration = self->unkb60;
    velocity_spread = self->unkb98;
    spark_width = self->unkba0;
    spark_height = self->unkba4;
    size_spread = self->unkba8;
    spin_speed = self->unkbac;
    has_velocity_spread = velocity_spread != 0.0f;
    has_size_spread = size_spread != 0.0f;
    spreads_x = (axis_flags & 1) != 0;
    spreads_y = (axis_flags & 2) != 0;
    spreads_z = (axis_flags & 4) != 0;
    flies_inward = (axis_flags & 8) != 0;
    spins = spin_speed != 0.0f;
    angle = 0.0f;
    Battle39C420Object* tail_line_settings = (Battle39C420Object*)&self->unkbc0;
    bool emits_ring = 0;
    has_texture_animation = self->unkbf1 != 0;
    has_tail_line = self->unkbf0 != 0;
    spark = 0;
    cell_value = 0;
    s32 emission_flags = self->unkb14;
    emission_rate = self->unkb1c;
    bool uses_exact_position = 0;

    if (emission_flags != 0x80)
    {
        if (emission_flags & 2 && is_off_screen((g_battle), (const FieldVec4A*)self->unk20) == 1)
        {
            emission_rate = self->unkb18;
        }

        if (!(emission_flags & 1))
        {
            emission_rate *= D_1B66B4;
        }

        if (emission_flags & 0x40)
        {
            uses_exact_position = 1;
        }
    }
    else
    {
        emits_ring = 1;
    }

    float emission_count = self->unkb20;
    float next_emission_count = emission_count + emission_rate;
    self->unkb20 = next_emission_count;
    s32 spark_count = (s32)next_emission_count - (s32)emission_count;

    if (emits_ring)
    {
        angle_step = 6.2831855f / spark_count;
    }

    s32 spark_index = 0;

    while (spark_index < spark_count)
    {
        if (!emits_ring)
        {
            if (spreads_x)
            {
                offset_x = 0.5f - battle_random_fraction();
            }
            else
            {
                offset_x = 0.0f;
            }

            offset.x = offset_x;

            if (spreads_y)
            {
                offset_y = 0.5f - battle_random_fraction();
            }
            else
            {
                offset_y = 0.0f;
            }

            offset.y = offset_y;

            if (spreads_z)
            {
                offset_z = 0.5f - battle_random_fraction();
            }
            else
            {
                offset_z = 0.0f;
            }

            offset.z = offset_z;
            vu0_load_bounds_vf1_vf2(&offset, &position_range);
            vu0_move_cell();
        }
        else
        {
            func_004E6CF0(angle, &sine_and_cosine);
            angle += angle_step;
            ring_direction.x = sine_and_cosine.z;
            ring_direction.y = 0.0f;
            ring_direction.z = sine_and_cosine.w;
            vu0_load_vf1(&ring_direction);
        }

        vu0_store_squares_vf1(&squares);
        vu0_set_vf2(ee_rsqrt(1.0f, squares.z + (squares.x + squares.y)));
        vu0_mulx_xyz_vf1_vf1_vf2x();

        if (!uses_exact_position)
        {
            vu0_set_vf2(start_radius);
            spark = 0;
            vu0_mulx_xyz_vf3_vf1_vf2x();
            vu0_particle_store_spin_offset(&start);
        }
        else
        {
            start = self->unkb30;
        }

        cell_index = func_00463EB0(self, &start, &spark, &cell_value);

        if (spark != 0)
        {
            if (turns_to_direction != 0)
            {
                vu0_store_grid_frame_vector(&direction);
                angles.x = func_00133158(direction.y, direction.z);
                angles.y = func_00133158(direction.z, direction.x);
                angles.z = func_00133158(direction.x, direction.y);
            }
            else
            {
                clear_vector((LibVector4*)&angles);
            }

            set_rotation(spark, angles);

            if (flies_inward)
            {
                vu0_subw_xyz_vf2_vf0_one_mul_xyz_vf1_vf1_vf2();
            }

            vu0_store_grid_frame_vector(spark->unk60);

            if (self->unkb0c != 0)
            {
                clear_vector((LibVector4*)&spark->unk100);
            }

            vu0_load_vf1(&velocity);

            if (has_velocity_spread)
            {
                float x = battle_random_fraction();
                float y = battle_random_fraction();
                float z = battle_random_fraction();
                vu0_set_vf3_vf4_vf5_vf2(x, y, z, velocity_spread);
                vu0_battle_step68();
            }

            set_colors(spark, acceleration);

            if (!has_size_spread)
            {
                set_size(spark, spark_width, spark_height);
            }
            else
            {
                float width = spark_width;
                float height = spark_height;
                float scale = size_spread - 2.0f * size_spread * battle_random_fraction();
                width += scale;
                height += scale;
                set_size(spark, width, height);
            }

            spark->unk20 = color;
            spark->unk30 = gravity;
            spark->unk34 = 0;
            clear_vector((LibVector4*)&spark->unka0);
            spark->unkd8 = 0;
            spark->unkb4 = 0;
            spark->unkb0 = 0;

            if (has_texture_animation)
            {
                spark->unk50 = self->unkb80;
                set_kind(spark, self->unkb90);
                set_texture(spark, self->unkbb0, self->unkbb4, self->unkbb8);
            }

            if (spins)
            {
                set_spin(spark, 6.2831855f * battle_random_fraction(), spin_speed);
            }
            else
            {
                set_spin(spark, 0.0f, 0.0f);
            }

            s32 tail_line_index = -1;

            if (has_tail_line)
            {
                Battle39C420Object4* tail_line = new (363, D_3E9DB0) Battle39C420Object4Made;

                if (tail_line != 0)
                {
                    tail_line->unk50 = self->unka80;
                    tail_line->unk54 = self;
                    tail_line->unk58 = cell_index;
                    tail_line->unk00 = tail_line_settings->unk00;
                    tail_line->unk10 = tail_line_settings->unk10;
                    tail_line->unk20 = tail_line_settings->unk20;
                    tail_line->unk24 = tail_line_settings->unk24;
                    tail_line->unk28 = tail_line_settings->unk28;
                    tail_line->unk2c = tail_line_settings->unk2c != 0;
                    tail_line->unk2d = tail_line_settings->unk2d != 0;
                    tail_line->unk2e = tail_line_settings->unk2e;
                    tail_line_index = add_tail_line(g_battle->app->tail_lines->unk00, (Battle3BE670Object2*)((s32)tail_line));
                }
            }

            spark->unkc8 = tail_line_index;
        }

        spark_index++;
    }
}

/**
 * @brief Emit sparks with the stack on the scratchpad.
 * @param self Spark model that emits.
 */
void emit_sparks_on_scratchpad(void* self)
{
    u32 stack;
    u64* guard = (u64*)SCRATCHPAD_STACK_GUARD_ADDRESS;
    u64 mark = SCRATCHPAD_STACK_GUARD;
    set_scratchpad_guard(guard, mark);
    stack = ee_use_scratchpad_stack();
    emit_sparks((Battle39C420Object5*)self);
    ee_restore_stack(stack);
    check_scratchpad_guard(guard, mark, 87, D_3E9DB0, 1102);
}

/**
 * @brief Emit the sparks of a model if its grid is ready. The scratchpad holds the stack when it is free.
 * @param self Spark model to update.
 */
void update_spark_emission(LibImageModel* self)
{
    LibGridBase* grid = self->reference;

    if (grid != 0 && grid->func_slotc0() != 0)
    {
        if (g_battle->unk2c_bits.bit3 == 0)
        {
            g_battle->unk2c_bits.bit3 = 1;
            emit_sparks_on_scratchpad(self);
            g_battle->unk2c_bits.bit3 = 0;
            return;
        }

        emit_sparks((Battle39C420Object5*)self);
    }
}

struct Battle39CF90Object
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
    s32 unkb0c;
    u32 unkb10;
    u8 unkb14[0x10];
    s32 unkb24;
    s32 unkb28;
};

/**
 * @brief Set the primitive, blend mode and image of a spark model.
 * @param self Spark model to set up.
 */
void set_up_spark_model(Battle39CF90Object* self)
{
    self->unk6c = 0x5102;
    ((LibImageModel*)self)->set_primitive(self->unkb24, 0, self->unkb28, 0.5f);
    self->unkadf = 0;
    self->unkabc = 0;
    self->unkae0 = 1;
    self->unkaa4 = 50.0f;
    void* image_file = (void*)self->unkb0c;

    if (image_file != 0)
    {
        ((LibImageModel*)self)->set_image((LibResourceChunkHeader*)image_file, (s32)self->unkb10);
    }
}
