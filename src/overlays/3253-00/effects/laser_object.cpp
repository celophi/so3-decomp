#include "overlays/3253-00/effects/laser_object.h"
#include "overlays/3253-00/effects/pool_resize.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_stage.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3253-00/interface/effect_manager.h"

class Battle3A4B50Object2;
class Battle3A5C30Object;
class LibImageModel;
struct Battle3A4D40Object3;
struct Battle3A4D40Object4;
struct Battle3A4D40Object9;
struct Battle3A5550Object3;
struct Battle3A5550Object;
struct Battle3ADD30Object;
struct FieldArgumentStore12;

struct Battle3A4420Object
{
    FieldVec4A unk00;
    FieldVec4A unk10;
    float unk20;
    float unk24;
    float unk28;
    float unk2c;
    s32 unk30;
    s32 unk34;
    s32 unk38;
    float unk3c;
    s32 unk40;
    s32 unk44;
    s32 unk48;
    s32 unk4c;
    s32 unk50;
    s32 unk54;
    s32 unk58;
    s32 unk5c;
    s32 unk60;
    s32 unk64;
    float unk68;
    s32 unk6c;
    s32 unk70;
    float unk74;
    s32 unk78;
    s32 unk7c;
    s32 unk80;
    s32 unk84;
};

/**
 * @brief Fill in the default settings of a laser emitter.
 * @param self Emitter, not used.
 * @param settings Settings to fill.
 */
void set_default_laser_settings(s32 self, Battle3A4420Object* settings)
{
    clear_vector((LibVector4*)&settings->unk00);
    settings->unk38 = 0;
    settings->unk3c = 1.0f;
    settings->unk40 = 0;
    settings->unk44 = 2;
    settings->unk48 = 0;
    settings->unk30 = 0;
    settings->unk34 = 0;
    settings->unk4c = 0;
    settings->unk50 = 0;
    clear_vector((LibVector4*)&settings->unk10);
    settings->unk54 = 0;
    settings->unk58 = 0;
    settings->unk5c = 0;
    settings->unk60 = 0;
    settings->unk64 = 0;
    settings->unk20 = 128.0f;
    settings->unk24 = 128.0f;
    settings->unk28 = 128.0f;
    settings->unk2c = 128.0f;
    settings->unk74 = -1.0f;
    settings->unk6c = 0;
    settings->unk70 = 0;
    settings->unk68 = 1.0f;
    settings->unk78 = 0;
    settings->unk7c = 0x3DB2B8C2;
    settings->unk80 = 100;
    settings->unk84 = 1;
}

extern u8 D_1688D0[];

class Battle3A44C0ModelBase : public LibImageModel, public BattleModelSettings
{
public:
    Battle3A44C0ModelBase();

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

    virtual ~Battle3A44C0ModelBase();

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
class BattleLaserGridRoot : public LibClass173A28
{
public:
    BattleLaserGridRoot();

    virtual ~BattleLaserGridRoot();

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

class BattleLaserGridTask : public BattleLaserGridRoot, public BattleModelSettings
{
public:
    BattleLaserGridTask()
    {
        unk44 = 0;
    }

    virtual ~BattleLaserGridTask()
    {
    }

    s32 unk44;
};

class BattleLaserGridBase : public BattleLaserGridTask
{
public:
    BattleLaserGridBase()
    {
        unk48 = 0;
        unk4c = 0;
        unk50 = 0;
    }

    virtual ~BattleLaserGridBase()
    {
    }

    s32 unk48;
    s32 unk4c;
    s8 unk50;
    u8 unk51[0x3];
};

// TODO: The constructor and clear only match when the compiler knows they don't throw; the original probably saw their
// bodies.
struct Battle3A44C0Vector : LibVector4
{
    Battle3A44C0Vector() throw();

    Battle3A44C0Vector& operator=(const Battle3A44C0Vector& other)
    {
        *(unsigned __int128*)this = *(const unsigned __int128*)&other;
        return *this;
    }

    void clear() throw();
};

/** Settings of the particle effect to create. */
struct Battle3A44C0Settings
{
    LibVector4 unk00;
    Battle3A44C0Vector unk10;
    Battle3A44C0Vector unk20;
    s32 unk30;
    s32 unk34;
    s32 unk38;
    float unk3c;
    float unk40;
    s32 unk44;
    float unk48;
    s32 unk4c;
    float unk50;
    float unk54;
    float unk58;
    float unk5c;
    float unk60;
    float unk64;
    float unk68;
    s32 unk6c;
    float unk70;
    float unk74;
    float unk78;
    float unk7c;
    s32 unk80;
    s32 unk84;
};

class Battle3A44C0Model : public Battle3A44C0ModelBase
{
public:
    Battle3A44C0Model()
    {
        unkb40.clear();
        unkb50 = 0.0f;
        unkb5c = 0;
    }

    void set_direction(const Battle3A44C0Vector* direction, float value)
    {
        unkb40 = *direction;
        unkb50 = value;

        if (value != 0.0f)
        {
            unkb5c = 1;
        }
    }

    void set_speeds(float value, float value2)
    {
        unkb54 = value;
        unkb58 = value2;
    }

    virtual ~Battle3A44C0Model();

    virtual void func_slot0C();

    Battle3A44C0Vector unkb30;
    Battle3A44C0Vector unkb40;
    float unkb50;
    float unkb54;
    float unkb58;
    u8 unkb5c;
};

class BattleLaserGrid : public BattleLaserGridBase
{
public:
    BattleLaserGrid()
    {
        BattleLaserGridRoot::unk04 = 1;
    }

    virtual ~BattleLaserGrid()
    {
    }

    void set_unk54(float value, float value2)
    {
        unk54 = value;
        unk58 = 0.5f * value2;
    }

    void set_unk60(s32 value, float value2)
    {
        unk64 = value;
        unk60 = value2;
    }

    float unk54;
    float unk58;
    float unk5c;
    float unk60;
    s32 unk64;
    float unk68;
    float unk6c;
    float unk70;
};

struct Battle3A44C0Object4
{
    Battle3A44C0Model* unk00;
    BattleLaserGrid* unk04;
    s8 unk08;
};

/**
 * @brief Create the laser model and its particle grid from the settings and add the model to the effect manager.
 * @param self Emitter that keeps the model and the grid.
 * @param settings Settings of the lasers.
 * @return One, or zero when something could not be made.
 */
s32 create_laser_model(Battle3A44C0Object4* self, const Battle3A44C0Settings* settings)
{
    Battle3A44C0Model* model = new (588, D_3EA000) Battle3A44C0Model;

    if (model != 0)
    {
        self->unk08 = 1;
        BattleLaserGrid* made_grid = new (591, D_3EA000) BattleLaserGrid;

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

    BattleLaserGrid* grid = self->unk04;
    grid->set_range(settings->unk4c, settings->unk50);
    grid->set_unk54(settings->unk60, settings->unk64);
    grid->unk5c = settings->unk74;
    grid->set_unk60(settings->unk6c, settings->unk70);
    grid->unk68 = settings->unk68;
    grid->unk6c = settings->unk78;
    grid->unk70 = settings->unk7c;
    grid->resize(settings->unk80, settings->unk84);
    s32 slot = -1;

    if (grid->func_slotC0())
    {
        model->set_translation_vector(&settings->unk00);
        model->unkb14 = settings->unk38;
        model->set_scale(settings->unk3c, settings->unk40);
        model->unkb24 = 4;
        model->unkb28 = settings->unk44;
        model->unkb2c = settings->unk48;
        model->set_blend(settings->unk30, settings->unk34);
        model->set_direction(&settings->unk10, settings->unk54);
        model->set_speeds(settings->unk58, settings->unk5c);
        model->unkb30 = settings->unk20;
        slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, model, 0, 3);
    }

    if (slot >= 0)
    {
        func_00466A40(model, grid);
        model->unk290 = 3;
        model->unk294 = slot;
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

/**
 * @brief Test whether the cells of a laser grid could be allocated.
 * @return One when the grid has cells.
 */
s32 BattleLaserGridRoot::func_slotC0()
{
    u8* self = (u8*)this;
    return *(u32*)(self + 0x14) != 0;
}

/** @brief Destroy the model. */
BattleLaserModel::~BattleLaserModel()
{
}

struct Battle3A4B50Object3
{
    s32 unk00;
    Battle3A4B50Object2* unk04;
    u8 unk08[0x4];
    s32 unk0c;
};

struct Battle3A4B50ObjectBase
{
    u8 unk00[0x18];
};

class Battle3A4B50Object : public Battle3A4B50ObjectBase
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();
};

class Battle3A4B50Object2
{
public:
    virtual void func_slot08(s32 value0);
};

/**
 * @brief Destroy a laser emitter and release its model and its grid.
 * @param self Emitter to destroy.
 * @param flags Positive to also free the memory.
 * @return The emitter.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_0039EBE0(Battle3A4B50Object3* self, s16 flags)
{
    if (self != 0)
    {
        self->unk0c = (s32)D_1688D0;
        void* model = (void*)self->unk00;

        if (model != 0)
        {
            lib_image_model_release((LibImageModel*)model);
            ((Battle3A4B50Object*)(self->unk00 + 0xAF0))->func_slot0C();
        }

        Battle3A4B50Object2* grid = self->unk04;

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
 * @brief Construct a laser emitter without a model.
 * @param self Emitter to construct.
 * @return The emitter.
 */
void* func_0039ECA0(FieldArgumentStore12* self)
{
    self->unk0c = D_15EDA0;
    self->unk00 = 0;
    self->unk04 = 0;
    self->unk08 = 0;
    self->unk0c = D_1688D0;
    return self;
}

struct Battle3A4C40Object
{
    u8 unk00[0x20];
    FieldVec4A unk20;
};

struct Battle3A4C40Object2
{
    u8 unk00[0x38];
    u8 unk38;
    u8 unk39[0x87];
};

struct Battle3A4C40Object3
{
    u8 unk00[0xC];
    s32 unk0c;
    s32 unk10;
    Battle3A4C40Object2* unk14;
    u8 unk18[0x2C];
    s32 unk44;
    u8 unk48[0x20];
    float unk68;
};

/**
 * @brief Fill in the width of every vertex of a batch of laser trails.
 * @param self Grid to read.
 * @param limit Largest number of vertices to fill.
 * @param vertex Vertices to fill.
 */
void fill_laser_widths(Battle3A4C40Object3* self, s32 limit, Battle3A4C40Object* vertex)
{
    s32 vertices_per_cell = self->unk10;
    float width = self->unk68;
    s32 cell_index = self->unk44;
    s32 cell_count = self->unk0c;
    s32 vertex_count = 0;
    Battle3A4C40Object2* cell = &self->unk14[cell_index];

    while (vertex_count < limit && cell_index < cell_count)
    {
        if (cell->unk38 != 0)
        {
            for (s32 i = 0; i < vertices_per_cell; i++)
            {
                clear_vector((LibVector4*)&vertex->unk20);
                vertex->unk20.x = width;
                vertex++;
            }

            vertex_count += vertices_per_cell;
        }

        cell_index++;
        cell++;
    }
}

class Battle3A4D40Object6
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();

    virtual void func_slot24();

    virtual void func_slot28();

    virtual void func_slot2C();

    virtual s32 func_slot30();

    u8 unk04[0x8];
    s32 unk0c;
    s32 unk10;
    Battle3A4D40Object3* unk14;
    u8 unk18[0x8];
    Battle3A4D40Object4* unk20;
    u8 unk24[0xC];
    s32 unk30;
    float unk34;
    u8 unk38[0x4];
    u8 unk3c;
    u8 unk3d[0x7];
    s32 unk44;
};

struct Battle3A4D40Object
{
    u8 unk00[0x8];
    Battle3A4D40Object9* unk08;
};

struct Battle3A4D40Object3
{
    u8 unk00[0x30];
    float unk30;
    u8 unk34[0x4];
    u8 unk38;
    u8 unk39[0x6F];
    float unka8;
    u8 unkac[0x14];
};

struct Battle3A4D40Object4
{
    u8 unk00[0x10];
    FieldVec4A unk10;
    FieldVec4A unk20;
    u8 unk30[0x10];
};

struct Battle3A4D40Object12
{
    FieldVec4A unk00;
    FieldVec4A unk10;
    u8 unk20[0x10];
};

struct Battle3A4D40Object9
{
    u64 unk00[1];
};

/**
 * @brief Clear the bit of a hidden entry.
 * @param list Holder of the bits.
 * @param index Index of the entry.
 */
static inline void clear_visible(Battle3A4D40Object* list, u32 index)
{
    u32 word = index >> 6;
    u32 bit = index & 63;
    list->unk08->unk00[word] &= ~((u64)1 << bit);
}

/**
 * @brief Write the points of every live laser trail with their colors, advance the age of the trails and free those that reached their end.
 * @param self Grid to read.
 * @param limit Largest number of vertices to write.
 * @param vertex Vertices to write.
 * @return Number of vertices written.
 */
s32 fill_laser_vertices(Battle3A4D40Object6* self, s32 limit, Battle3A4D40Object12* vertex)
{
    s32 cell_index = self->unk44;
    s32 points_per_trail = self->unk10;
    s32 cell_count = self->unk0c;
    Battle3A4D40Object* live_cells = (Battle3A4D40Object*)self->func_slot30();
    bool is_running = !has_missing_bits(g_battle->status->pause_flags, self->unk3c);
    float end_limit = self->unk34;
    s32 end_mode = self->unk30;
    s32 vertex_count = 0;
    Battle3A4D40Object3* trail = &(self->unk14)[cell_index];

    while (vertex_count < limit && cell_index < cell_count)
    {
        if (trail->unk38 != 0)
        {
            s32 first_point = cell_index * points_per_trail;
            Battle3A4D40Object4* point = &self->unk20[first_point];

            for (s32 i = 0; i < points_per_trail; i++)
            {
                const FieldVec4A* position = &point->unk10;
                vu0_load_vf1(position);
                const FieldVec4A* color = &point->unk20;
                point++;
                vertex->unk00 = *position;
                vertex->unk10 = *color;
                vertex++;
                vu0_extend_bounds_vf1();
            }

            float age = trail->unk30;

            switch (end_mode)
            {
            case 1:
                if (!(age < 60.0f * end_limit))
                {
                    clear_visible(live_cells, cell_index);
                }

                break;
            case 0:
                point = &self->unk20[first_point];

                if (point->unk20.w <= end_limit)
                {
                    clear_visible(live_cells, cell_index);
                }

                break;
            case 2:
                if (!(trail->unka8 < end_limit))
                {
                    clear_visible(live_cells, cell_index);
                }

                break;
            default:
                clear_visible(live_cells, cell_index);
                break;
            }

            if (is_running)
            {
                trail->unk30 = 1.0f + age;
            }

            vertex_count += points_per_trail;
        }

        cell_index++;
        trail++;
    }

    self->unk44 = cell_index;
    return vertex_count;
}

/**
 * @brief Get the set of cells that are in use.
 * @param self Grid to read.
 * @return The bit set.
 */
u32 get_live_laser_cells(u8* self)
{
    return *(u32*)(self + 0x1C);
}

struct Battle3A4FF0Bits
{
    u8 unk00[0x8];
    u64* unk08;
};

struct Battle3A4FF0Segment
{
    FieldVec4A unk00;
    FieldVec4A unk10;
    FieldVec4A unk20;
    u8 unk30[0x10];
};

struct Battle3A4FF0Trail
{
    u8 unk00[0x10];
    FieldVec4A unk10;
    FieldVec4A unk20;
    float unk30;
    float unk34;
    u8 unk38;
    u8 unk39[0x37];
    FieldVec4A unk70;
    FieldVec4A unk80;
    FieldVec4A unk90;
    float unka0;
    float unka4;
    float unka8;
    float unkac;
    u8 unkb0;
    u8 unkb1;
    u8 unkb2[0xE];
};

struct Battle3A4FF0Object
{
    u8 unk00[0xC];
    s32 unk0c;
    s32 unk10;
    Battle3A4FF0Trail* unk14;
    u8 unk18[0x4];
    Battle3A4FF0Bits* unk1c;
    Battle3A4FF0Segment* unk20;
    u8 unk24[0x20];
    s32 unk44;
    u8 unk48[0xC];
    float unk54;
    float unk58;
    float unk5c;
    float unk60;
    s32 unk64;
    u8 unk68[0x4];
    float unk6c;
    float unk70;
};

/**
 * @brief Check a bit of a set.
 * @param bits The set.
 * @param index Number of the bit.
 * @return Whether it is set.
 */
static inline bool has_bit(const Battle3A4FF0Bits* bits, u32 index)
{
    u32 bit = index & 0x3F;
    return (bits->unk08[index >> 6] >> bit) & 1;
}

/**
 * @brief Get the length of a trail in frames.
 * @param self The trail effect.
 * @return Number of frames, or 0 in the other modes.
 */
static inline float step_of(const Battle3A4FF0Object* self)
{
    if (self->unk64 == 2)
    {
        return self->unk60;
    }

    if (self->unk64 == 1)
    {
        return 60.0f * self->unk60;
    }

    return 0.0f;
}

/**
 * @brief Get the reciprocal of a value.
 * @param value The value.
 * @return 1 divided by it, or 0 for 0.
 */
static inline float inverse(float value)
{
    if (value != 0.0f)
    {
        return 1.0f / value;
    }

    return 0.0f;
}

/**
 * @brief Get the color of a trail.
 * @param trail The trail.
 * @return Its color.
 */
static inline FieldVec4A& trail_color(Battle3A4FF0Trail* trail)
{
    return trail->unk20;
}

/**
 * @brief Get the position of a trail.
 * @param trail The trail.
 * @return Its position.
 */
static inline FieldVec4A& trail_place(Battle3A4FF0Trail* trail)
{
    return trail->unk10;
}

/**
 * @brief Get the color of a trail segment.
 * @param segment The segment.
 * @return Its color.
 */
static inline FieldVec4A& segment_color(Battle3A4FF0Segment* segment)
{
    return segment->unk20;
}

/**
 * @brief Get the position of a trail segment.
 * @param segment The segment.
 * @return Its position.
 */
static inline FieldVec4A& segment_place(Battle3A4FF0Segment* segment)
{
    return segment->unk10;
}

/**
 * @brief Get the vector at 0x90 of a trail.
 * @param trail The trail.
 * @return The vector.
 */
static inline FieldVec4A& trail_axis(Battle3A4FF0Trail* trail)
{
    return trail->unk90;
}

/**
 * @brief Advance all laser trails. The head moves on and turns toward its goal for a while, and the other points follow it. With a largest distance set, a
 * trail stops there and fades out.
 */
void BattleLaserGridRoot::func_slot0C()
{
    Battle3A4FF0Object* self = (Battle3A4FF0Object*)this;
    s32 i = 0;
    self->unk44 = i;
    float max_distance = self->unk5c;
    s32 cell_count = self->unk0c;
    s32 points_per_trail = self->unk10;
    bool has_max_distance;

    if (!(max_distance <= 0.0f))
    {
        has_max_distance = true;
    }
    else
    {
        has_max_distance = false;
    }

    float step_time = step_of(self);
    float inverse_step_time = inverse(step_time);
    float alpha_speed = self->unk54;
    float alpha_acceleration = self->unk58;
    float turn_speed = self->unk70;
    Battle3A4FF0Trail* trail = &self->unk14[i];

    for (; i < cell_count; i++, trail++)
    {
        if (has_bit(self->unk1c, i))
        {
            trail->unk38 = 1;
            Battle3A4FF0Segment* points = &self->unk20[i * points_per_trail];

            if (!trail->unkb1)
            {
                start_laser_trail((Battle3A5550Object3*)self, i);
            }

            vu0_load_vf3(&trail->unk70);
            float time = trail->unk30;
            float last_step_time = trail->unkac;
            s32 steps = inverse_step_time * (time - last_step_time);
            trail->unkac = last_step_time + step_time * steps;
            float speed = trail->unk34;
            float inverse_step_count;
            // TODO: My guess is that this was meant to be used below; the next value replaces it.
            float scale = 0.016666668f * speed;
            float width = trail->unka0;
            inverse_step_count = 1.0f / steps;
            float alpha_speed_step = alpha_speed * inverse_step_count;
            time = last_step_time;
            float alpha_acceleration_step = alpha_acceleration * inverse_step_count;
            float turn_step = turn_speed * inverse_step_count;
            scale = inverse_step_count * width;
            vu0_set_vf4(scale);
            trail->unka0 += trail->unka4;

            for (s32 j = 0; j < steps; j++)
            {
                time += step_time;

                if (has_max_distance)
                {
                    if (trail->unka8 > max_distance)
                    {
                        FieldVec4A color = trail_color(trail);
                        float seconds = 0.016666668f * time;
                        float square = seconds * seconds;
                        float alpha = color.w + (alpha_speed_step * seconds + alpha_acceleration_step * square);
                        alpha = ee_max(alpha, 0.0f);
                        alpha = ee_min(alpha, 255.0f);
                        color.w = alpha;
                        segment_color(points) = color;

                        Battle3A4FF0Segment* point = points;

                        for (s32 k = 0; k < points_per_trail; k++, point++)
                        {
                            point->unk20 = color;
                        }
                    }
                    else
                    {
                        FieldVec4A moved;
                        FieldVec4A distance;
                        vu0_load_vf1(&trail->unk10);
                        vu0_store_moved_vf25_vf3_vf4(&moved);
                        trail_place(trail) = moved;
                        FieldVec4A* end = &trail->unk80;
                        vu0_begin_distance_vf25(end);

                        Battle3A4FF0Segment* point = &points[points_per_trail - 1];
                        Battle3A4FF0Segment* point_before = point - 1;

                        for (s32 k = 1; k < points_per_trail; k++, point_before--, point--)
                        {
                            point->unk10 = point_before->unk10;
                        }

                        segment_place(points) = moved;
                        FieldVec4A* out = &distance;
                        vu0_store_root_vf24(out);
                        trail->unka8 = distance.x;
                    }
                }
                else
                {
                    FieldVec4A color = trail_color(trail);
                    FieldVec4A moved;
                    float seconds = 0.016666668f * time;
                    float square = seconds * seconds;
                    float alpha = color.w + (alpha_speed_step * seconds + alpha_acceleration_step * square);
                    alpha = ee_max(alpha, 0.0f);
                    alpha = ee_min(alpha, 255.0f);
                    color.w = alpha;
                    segment_color(points) = color;
                    FieldVec4A* place = &trail->unk10;
                    vu0_load_vf1(place);
                    vu0_store_moved_vf1_vf3_vf4(&moved);
                    trail_place(trail) = moved;

                    Battle3A4FF0Segment* point = &points[points_per_trail - 1];
                    Battle3A4FF0Segment* point_before = point - 1;

                    for (s32 k = 1; k < points_per_trail; k++, point_before--, point--)
                    {
                        point->unk10 = point_before->unk10;
                        point->unk20 = color;
                    }

                    points->unk10 = moved;
                }

                if (trail->unkb0)
                {
                    if (time < self->unk6c)
                    {
                        FieldVec4A velocity;
                        vu0_particle_store_spin_offset(&velocity);
                        turn_direction_toward(&trail_place(trail), &trail_axis(trail), (Battle3ADD30Object*)&velocity, turn_step, 0);
                        trail->unk70 = velocity;
                        vu0_load_vf3(&velocity);
                    }
                    else
                    {
                        trail->unkb0 = 0;
                    }
                }
            }
        }
        else
        {
            trail->unk38 = 0;
        }
    }
}

struct Battle3A5550Object3
{
    u8 unk00[0x10];
    Battle3A5550Object* unk10;
    s32 unk14;
    u8 unk18[0x8];
    s32 unk20;
};

struct Battle3A5550Object
{
    FieldVec4A unk00;
    FieldVec4A unk10;
    u8 unk20[0x81];
    s8 unka1;
};

struct Battle3A5550Object2
{
    u8 unk00[0x10];
    FieldVec4A unk10;
    FieldVec4A unk20;
    u8 unk30[0x10];
};

/**
 * @brief Put all points of a new laser trail on its start position.
 * @param self Grid that owns the trail.
 * @param index Trail to start.
 */
void start_laser_trail(Battle3A5550Object3* self, s32 index)
{
    FieldVec4A position;
    FieldVec4A color;
    Battle3A5550Object* trail = (Battle3A5550Object*)(self->unk14 + index * 0xC0 + 0x10);
    trail->unka1 = 1;
    position = trail->unk00;
    color = trail->unk10;
    s32 point_count = (s32)self->unk10;
    Battle3A5550Object2* point = (Battle3A5550Object2*)(self->unk20 + ((index * point_count) << 6));

    for (s32 i = 0; i < point_count; i++)
    {
        point->unk10 = position;
        point->unk20 = color;
        point++;
    }
}

/**
 * @brief Reallocate the pool's cells, bit set and rows for a new size.
 * @param self Pool.
 * @param cell_count Cell count.
 * @param columns Row elements per cell.
 */
void resize_laser_grid(BattlePool<BattlePoolCell3A5B50>* self, s32 cell_count, s32 columns)
{
    resize_pool_full_rows(self, cell_count, columns, D_3EA000, 143, 151, 154, 170);
}

/** @brief Create a row of a grid. */
BattlePoolRowElement::BattlePoolRowElement()
{
}

/** @brief Create a cell of the laser grid. */
BattlePoolCell3A5B50::BattlePoolCell3A5B50()
{
}

/** @brief Destroy the cell. */
BattlePoolCell3A5B50::~BattlePoolCell3A5B50()
{
}

struct Battle3A5C30Object2
{
    u8 unk00[0xA80];
    Battle3A5C30Object* unka80;
    u8 unka84[0xAC];
    FieldVec4A unkb30;
    FieldVec4A unkb40;
    float unkb50;
    float unkb54;
    float unkb58;
    u8 unkb5c;
};

class Battle3A5C30Object
{
public:
    virtual void func_slot08();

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

    virtual void func_slot58();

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
};

struct Battle3A5C30Object5
{
    u8 unk00[0x20];
    FieldVec4A unk20;
    s32 unk30;
    s32 unk34;
    u8 unk38[0x28];
    FieldVec4A unk60;
    FieldVec4A unk70;
    FieldVec4A unk80;
    FieldVec4A unk90;
    float unka0;
    float unka4;
    s32 unka8;
    s32 unkac;
    s8 unkb0;
    s8 unkb1;

    void set_unka0(float first, float second)
    {
        unka0 = first;
        unka4 = second;
    }
};

struct Battle3A5C30Object3
{
    FieldVec4A unk00;
};

struct Battle3A5C30Object4
{
    FieldVec4A unk00;
};

/**
 * @brief Emit one laser trail that starts at a position and turns toward a goal.
 * @param self Laser model that emits.
 * @param position Where the trail starts.
 * @param goal Place the trail turns to.
 */
void emit_laser_trail(Battle3A5C30Object2* self, Battle3A5C30Object3* position, Battle3A5C30Object4* goal)
{
    Battle3A5C30Object5* trail;
    s32 cell_value;
    FieldVec4A direction;
    FieldVec4A origin;
    FieldVec4A random_direction;
    Battle3A5C30Object* grid = self->unka80;

    if (grid != 0 && grid->func_slotC0() != 0)
    {
        trail = 0;
        cell_value = 0;
        ((LibImageModel*)self)->claim_cell((LibVector4*)position, (LibCommonGridCell**)&trail, &cell_value);

        if (trail != 0)
        {
            clear_vector((LibVector4*)&trail->unk60);
            direction = self->unkb40;

            if (self->unkb5c != 0)
            {
                clear_vector((LibVector4*)&origin);
                random_direction.x = 1.0f - 2.0f * battle_random_fraction();
                random_direction.y = 1.0f - 2.0f * battle_random_fraction();
                random_direction.z = 1.0f - 2.0f * battle_random_fraction();
                turn_direction_toward(&origin, &random_direction, (Battle3ADD30Object*)&direction, self->unkb50 * battle_random_fraction(), 0);
            }

            trail->unk70 = direction;
            trail->unk80 = position->unk00;
            trail->unk90 = goal->unk00;
            trail->set_unka0(self->unkb54, self->unkb58);
            trail->unk20 = self->unkb30;
            trail->unkb1 = 0;
            trail->unk30 = 0;
            trail->unk34 = 0;
            trail->unkac = 0;
            trail->unka8 = 0;
            trail->unkb0 = 1;
        }
    }
}

struct Battle3A5F20Object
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
    u32 unkb0c;

    u32 get_unkb0c() const
    {
        return unkb0c;
    }

    u32 unkb10;
    u8 unkb14[0x10];
    s32 unkb24;
    s32 unkb28;
};

/**
 * @brief Set the primitive, blend mode and image of a laser model.
 * @param self Laser model to set up.
 */
void set_up_laser_model(Battle3A5F20Object* self)
{
    self->unk6c = 0x5104;
    ((LibImageModel*)self)->set_primitive(self->unkb24, 0, self->unkb28, 0.5f);
    self->unkadf = 0;
    self->unkabc = 0;
    self->unkae0 = 1;
    self->unkaa4 = 50.0f;
    ((LibImageModel*)self)->set_image((LibResourceChunkHeader*)self->get_unkb0c(), (s32)self->unkb10);
}
