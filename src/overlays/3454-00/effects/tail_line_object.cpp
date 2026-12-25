#include "overlays/3454-00/effects/tail_line_object.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/effects/inline_methods.h"
#include "overlays/3454-00/interface/effect_manager.h"

class BattleActor;
class LibImageModel;

class Battle3BD880Object2;
struct Battle3BDC80Object2;
class Battle3BDC80Object3;
struct Battle3BDC80Object5;
struct Battle3BDC80Object8;
struct Battle3BDC80Object9;
struct Battle3BDF80Object;
class Battle3BE7E0Object2;
struct Battle3BE7E0Object4;
struct Battle3BE7E0Object5;
struct Battle3D3C60Object2;

extern u8 D_16CB60[];
extern u8 D_16CC24[];
extern u8 D_16CC40[];
extern u8 D_16CD04[];
extern u8 D_16FB60[];
extern u8 D_16FB80[];
extern u8 D_16FC44[];

/** Registration state an object keeps after its other data. */
class Battle3BD240Task
{
public:
    Battle3BD240Task()
    {
    unk00 = -1;
    unk04 = -1;
    unk08 = 0;
    unk0c = 0;
    unk10 = -1.0f;
    unk14 = 0;
    unk15 = 0;
    }

    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    float unk10;
    s8 unk14;
    s8 unk15;

    virtual ~Battle3BD240Task();

    virtual void func_slot0C();
};

class Battle3BD240ModelBase : public LibImageModel, public Battle3BD240Task
{
public:
    Battle3BD240ModelBase()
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

    virtual ~Battle3BD240ModelBase();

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

class Battle3BD240Model : public Battle3BD240ModelBase
{
public:
    Battle3BD240Model()
    {
    }

    virtual ~Battle3BD240Model();

    virtual void func_slot0C();
};

/** Particle grid with its cells and trail elements. */
class BattleTailLineGridRoot : public LibClass173A28
{
public:
    BattleTailLineGridRoot();

    virtual ~BattleTailLineGridRoot();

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

class BattleTailLineGridTask : public BattleTailLineGridRoot, public Battle3BD240Task
{
public:
    BattleTailLineGridTask()
    {
    unk44 = 0;
    }

    virtual ~BattleTailLineGridTask();

    s32 unk44;
};

class BattleTailLineGridBase : public BattleTailLineGridTask
{
public:
    BattleTailLineGridBase()
    {
    unk48 = 0;
    unk4c = 0;
    unk50 = 0;
    }

    virtual ~BattleTailLineGridBase();

    s32 unk48;
    s32 unk4c;
    s8 unk50;
    u8 unk51[0x3];
};

class BattleTailLineGrid : public BattleTailLineGridBase
{
public:
    BattleTailLineGrid()
    {
    BattleTailLineGridRoot::unk04 = 1;
    }

    virtual ~BattleTailLineGrid();

    bool is_empty() const
    {
    return !(unk54 != 0);
    }

    u8 unk54;
};

struct Battle3BD240Object4
{
    Battle3BD240Model* unk00;
    BattleTailLineGrid* unk04;
    s8 unk08;
};

/**
 * @brief Create the model that draws the tail lines and the grid that holds them.
 *
 * It starts with 80 lines and tries fewer when there is not enough memory.
 *
 * @param self Tail line object.
 * @return One if both were created.
 */
s32 create_tail_line_model(Battle3BD240Object4* self)
{
    Battle3BD240Model* model = new (0) Battle3BD240Model;

    if (model != 0)
    {
        self->unk08 = 1;
        BattleTailLineGrid* new_grid = new (0) BattleTailLineGrid;

        if (new_grid != 0)
        {
            self->unk04 = new_grid;
        }
        else
        {
            delete model;
            func_00121FE0(0);
            return 0;
        }
    }
    else
    {
        return 0;
    }

    BattleTailLineGrid* grid = self->unk04;
    s32 line_count = 0x50;

    do
    {
        grid->resize(line_count, 0x16);
        line_count -= 0xA;
    } while (line_count > 0 && grid->is_empty());

    bool has_failed = true;

    if (grid->func_slotC0())
    {
        s32 slot = battle_add_effect_entry(g_battle->app->effects, model, 0, 3);

        if (slot >= 0)
        {
            func_0046B480(model, grid);
            model->Battle3BD240Task::unk00 = 3;
            model->Battle3BD240Task::unk04 = slot;
            model->func_slot0C();
            self->unk00 = model;
            has_failed = false;
        }
    }

    if (has_failed)
    {
        delete model;
        delete grid;
        self->unk04 = 0;
        func_00121FE0(0);
        return 0;
    }

    return 1;
}

struct Battle3BD5F0Object
{
    s32 unk00;
    u8 unk04[0x3C];
    s32 unk40;
};

/**
 * @brief Destroy the base of a tail line grid.
 * @param self Grid.
 * @param delete_flag Positive to free the memory too.
 * @return The grid.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003BD5F0(Battle3BD5F0Object* self, s16 delete_flag)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16CB60;
        self->unk40 = (s32)D_16CC24;

        if (self != 0)
        {
            self->unk00 = (s32)D_16CC40;
            self->unk40 = (s32)D_16CD04;
            func_003D3C60((Battle3D3C60Object2*)self, 0);
        }

        if (delete_flag > 0)
        {
            func_004350C0(self);
        }
    }

    return self;
}

struct Battle3BD680Object
{
    s32 unk00;
    u8 unk04[0x3C];
    s32 unk40;
};

/**
 * @brief Destroy the cell storage of a tail line grid.
 * @param self Grid.
 * @param delete_flag Positive to free the memory too.
 * @return The grid.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003BD680(Battle3BD680Object* self, s16 delete_flag)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16CC40;
        self->unk40 = (s32)D_16CD04;
        func_003D3C60((Battle3D3C60Object2*)self, 0);

        if (delete_flag > 0)
        {
            func_004350C0(self);
        }
    }

    return self;
}

struct Battle3BD6F0Object
{
    s32 unk00;
    u8 unk04[0x3C];
    s32 unk40;
};

/**
 * @brief Destroy a tail line grid.
 * @param self Grid.
 * @param delete_flag Positive to free the memory too.
 * @return The grid.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003BD6F0(Battle3BD6F0Object* self, s16 delete_flag)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16FB80;
        self->unk40 = (s32)D_16FC44;

        if (self != 0)
        {
            self->unk00 = (s32)D_16CB60;
            self->unk40 = (s32)D_16CC24;

            if (self != 0)
            {
                self->unk00 = (s32)D_16CC40;
                self->unk40 = (s32)D_16CD04;
                func_003D3C60((Battle3D3C60Object2*)self, 0);
            }
        }

        if (delete_flag > 0)
        {
            func_004350C0(self);
        }
    }

    return self;
}

/**
 * @brief Return whether the grid has memory for its lines.
 * @return One if it has.
 */
s32 BattleTailLineGridRoot::func_slotC0()
{
    u8* grid = (u8*)this;
    return *(u32*)(grid + 0x14) != 0;
}

/** @brief Destroy the tail line model. */
BattleTailLineModel::~BattleTailLineModel()
{
}

struct Battle3BD880Object3
{
    s32 unk00;
    Battle3BD880Object2* unk04;
    u8 unk08[0x4];
    s32 unk0c;
};

struct Battle3BD880ObjectBase
{
    u8 unk00[0x18];
};

class Battle3BD880Object : public Battle3BD880ObjectBase
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();
};

class Battle3BD880Object2
{
public:
    virtual void func_slot08(s32 value0);
};

/**
 * @brief Release the model and the grid of a tail line object.
 * @param self Tail line object.
 * @param delete_flag Positive to free the memory too.
 * @return The object.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003BD880(Battle3BD880Object3* self, s16 delete_flag)
{
    if (self != 0)
    {
        self->unk0c = (s32)D_16FB60;
        void* model = (void*)self->unk00;

        if (model != 0)
        {
            lib_image_model_release((LibImageModel*)model);
            ((Battle3BD880Object*)(self->unk00 + 0xAF0))->func_slot0C();
        }

        Battle3BD880Object2* grid = self->unk04;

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

        if (delete_flag > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle3BD940ObjectBase
{
    s32 unk00;
    s32 unk04;
    s8 unk08;
    u8 unk09[0x3];
};

class Battle3BD940Object : public Battle3BD940ObjectBase
{
public:
    virtual void func_slot08();

    virtual void func_slot0C(s32 value0);
};

/**
 * @brief Start a tail line object without a model and create its model.
 * @param self Tail line object.
 * @return The object.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003BD940(Battle3BD940Object* self)
{
    *(s32*)((u8*)self + 0xC) = (s32)D_15EDA0;
    self->unk00 = 0;
    self->unk04 = 0;
    self->unk08 = 0;
    *(s32*)((u8*)self + 0xC) = (s32)D_16FB60;
    self->func_slot0C(0);
    return self;
}

/**
 * @brief Start to fade a tail line out. The grid deletes it at the end.
 * @param grid Tail line grid.
 * @param index Index of the line.
 */
void fade_tail_line(u8* grid, u32 index)
{
    u8* line = *(u8**)(grid + 0x14) + (index << 7);
    line[0x7C] = 1;
    *(u32*)(line + 0x78) = 0;
}

struct Battle3BD9C0EmitterData
{
    u8 unk00[0x2C];
    u8 unk2c;
    u8 unk2d;
    u8 unk2e;
    u8 unk2f[0xD];
    float unk3c;
    float unk40;
};

class Battle3BD9C0Emitter : public Battle3BD9C0EmitterData
{
public:
    virtual ~Battle3BD9C0Emitter();

    virtual void func_slot0C();

    virtual float func_slot10();
};

struct Battle3BD9C0Cell
{
    u8 unk00[0x10];
    FieldVec4A unk10;
    FieldVec4A unk20;
    FieldVec4A unk30;
};

struct Battle3BD9C0Row
{
    u8 unk00[0x38];
    u8 unk38;
    u8 unk39[0x37];
    Battle3BD9C0Emitter* unk70;
    float unk74;
    float unk78;
    u8 unk7c;
    u8 unk7d[0x3];
};

struct Battle3BD9C0Bitset
{
    /**
     * Battle3BD9C0brief Clear one bit.
     * Battle3BD9C0param index Bit to clear.
     */
    void clear(u32 index)
    {
    unk08[index >> 6] &= ~(1UL << (index & 0x3F));
    }

    u8 unk00[0x8];
    u64* unk08;
};

struct Battle3BD9C0Vertex
{
    FieldVec4A unk00;
    FieldVec4A unk10;
    FieldVec4A unk20;
};

class Battle3BD9C0Grid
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

    virtual Battle3BD9C0Bitset* func_slot30();

    u8 unk04[0x8];
    s32 unk0c;
    s32 unk10;
    Battle3BD9C0Row* unk14;
    u8 unk18[0x8];
    Battle3BD9C0Cell* unk20;
    u8 unk24[0x20];
    s32 unk44;
};

/**
 * @brief Write the vertices of the next lines and advance their fade.
 *
 * A line that has faded out is freed here.
 *
 * @param self Tail line grid.
 * @param limit Number of vertices that fit.
 * @param vertices Output.
 * @return Number of vertices written.
 */
s32 fill_tail_line_vertices(Battle3BD9C0Grid* self, s32 limit, Battle3BD9C0Vertex* vertices)
{
    Battle3BD9C0Vertex* vertex;
    s32 index;
    s32 line_count;
    s32 vertex_count;
    Battle3BD9C0Row* line;
    Battle3BD9C0Cell* point;
    Battle3BD9C0Bitset* live_cells;
    s32 point_count;
    u8 pause_flags;
    Battle3BD9C0Emitter* source;
    index = self->unk44;
    point_count = self->unk10;
    line_count = self->unk0c;
    live_cells = self->func_slot30();
    pause_flags = g_battle->status->pause_flags;
    vertex_count = 0;
    line = &self->unk14[index];
    vertex = vertices;

    while (vertex_count < limit && index < line_count)
    {
        if (line->unk38 != 0)
        {
            s32 first;
            Battle3BD9C0Cell* points;
            points = self->unk20;
            source = line->unk70;
            first = index * point_count;
            point = points + first;
            s32 is_fading = line->unk7c;
            float opacity = 1.0f;
            bool is_finished = false;
            float fade;

            if (is_fading != 0)
            {
                float fade_time = line->unk78;
                fade = 1.0f - fade_time * line->unk74;

                if (!(fade <= 0.0f))
                {
                    u8 active_pauses = pause_flags;

                    if (active_pauses == 0)
                    {
                        line->unk78 = 1.0f + fade_time;
                    }
                    else
                    {
                        u8 ignored_pauses = source->unk2e;
                        active_pauses |= ignored_pauses;
                        active_pauses ^= ignored_pauses;

                        if (active_pauses == 0)
                        {
                            line->unk78 = 1.0f + fade_time;
                        }
                    }
                }
                else
                {
                    fade = 0.0f;
                    u32 word = (u32)index >> 6;
                    s32 shift = index & 0x3F;
                    live_cells->unk08[word] &= ~(1UL << shift);
                    is_finished = true;
                }

                opacity = source->unk40;
            }
            else if (source->unk2c != 0)
            {
                opacity = source->func_slot10();
                source->unk40 = opacity;
            }

            float width_scale = source->unk3c;

            for (s32 i = 0; i < point_count; i++)
            {
                FieldVec4A* position = &point->unk10;
                vu0_load_vf1(position);
                FieldVec4A* color = &point->unk20;
                vertex->unk00 = *position;
                vertex->unk10 = *color;

                if (is_fading != 0)
                {
                    vertex->unk10.w *= fade;
                }

                vertex->unk10.w *= opacity;
                FieldVec4A* width = &point->unk30;
                vertex->unk20 = *width;
                vertex->unk20.x *= width_scale;
                point++;
                vertex++;
                vu0_extend_bounds_vf1();
            }

            if (is_finished)
            {
                delete line->unk70;
                line->unk70 = 0;
                func_00121FE0(0);
            }

            vertex_count += point_count;
        }

        index++;
        line++;
    }

    self->unk44 = index;
    return vertex_count;
}

/**
 * @brief Return the bits that tell which lines are in use.
 * @param grid Tail line grid.
 * @return Address of the bit set.
 */
u32 get_live_tail_lines(u8* grid)
{
    return *(u32*)(grid + 0x1C);
}

struct Battle3BDC80Object6
{
    u8 unk00[0xC];
    s32 unk0c;
    s32 unk10;
    Battle3BDC80Object2* unk14;
    u8 unk18[0x4];
    BattleSlotMask* unk1c;
    Battle3BDC80Object5* unk20;
    u8 unk24[0x20];
    s32 unk44;
};

struct Battle3BDC80Object
{
    u8 unk00[0x68];
    Battle3BDC80Object8* unk68;
};

struct Battle3BDC80Object8
{
    u8 unk00[0x2];
    u8 unk02;
};

struct Battle3BDC80Object2
{
    u8 unk00[0x38];
    s8 unk38;
    u8 unk39[0x37];
    Battle3BDC80Object3* unk70;
    u8 unk74[0x8];
    u8 unk7c;
    u8 unk7d[0x3];
};

class Battle3BDC80Object3
{
public:
    u8 unk00[0x28];
    s32 unk28;
    u8 unk2c[0x1];
    u8 unk2d;
    u8 unk2e;
    u8 unk2f[0x1];
    Battle3BDC80Object9* unk30;
    s32 unk34;
    s32 unk38;
    float unk3c;
    u8 unk40[0x4];

    virtual void func_slot08();

    virtual s32 func_slot0C();
};

struct Battle3BDC80Object10
{
    u8 unk00[0x20];
    FieldVec4A unk20;
};

struct Battle3BDC80Object7
{
    u8 unk00[0x20];
    FieldVec4A unk20;
};

struct Battle3BDC80Object5
{
    u8 unk00[0x10];
    FieldVec4A unk10;
    u8 unk20[0x20];
};

struct Battle3BDC80Object9
{
    FieldVec4A unk00[1];
};

/**
 * @brief Move each tail line on by one point and take a new front point from its source.
 *
 * A line can follow its source with a delay, and can get wider with the distance to the camera.
 *
 * @param self Tail line grid.
 * @param model Model that draws the lines.
 */
void update_tail_lines(Battle3BDC80Object6* self, Battle3BDC80Object7* model)
{
    s32 i = 0;
    u8 pause_flags;
    s32 line_count;
    self->unk44 = i;
    line_count = self->unk0c;
    pause_flags = ((Battle3BDC80Object*)g_battle)->unk68->unk02;
    s32 point_stride = self->unk10;
    Battle3BDC80Object2* line = &self->unk14[i];

    while (i < line_count)
    {
        if (is_slot_used(self->unk1c, i))
        {
            Battle3BDC80Object3* source = line->unk70;

            if (pause_flags != 0)
            {
                u8 ignored_pauses = source->unk2e;
                u8 all_pauses = pause_flags | ignored_pauses;

                if ((u8)(all_pauses ^ ignored_pauses) != 0)
                {
                    i++;
                    line++;
                    continue;
                }
            }

            if (source->unk2d != 0)
            {
                FieldVec4A camera_position = ((Battle3BDC80Object10*)g_display_manager->current_display)->unk20;
                FieldVec4A model_position = model->unk20;
                source->unk3c = ee_max(0.00086956524f * vector_distance(&model_position, &camera_position), 0.6f);
            }

            line->unk38 = 1;
            Battle3BDC80Object5* point = &self->unk20[i * point_stride];
            s32 delay = source->unk34;
            FieldVec4A new_position;

            if (delay == 0)
            {
                if (line->unk7c == 0)
                {
                    new_position = *(FieldVec4A*)source->func_slot0C();
                }
                else
                {
                    new_position = point->unk10;
                }
            }
            else if (line->unk7c == 0)
            {
                s32 delay_index = source->unk38;
                source->unk30->unk00[delay_index] = *(FieldVec4A*)source->func_slot0C();
                source->unk38++;

                if (source->unk38 > source->unk34)
                {
                    source->unk38 = 0;
                }

                delay_index -= source->unk34;

                if (delay_index < 0)
                {
                    delay_index += source->unk34 + 1;
                }

                new_position = source->unk30->unk00[delay_index];
            }
            else
            {
                new_position = point->unk10;
            }

            s32 point_count = source->unk28;
            s32 j;

            for (j = 0; j < point_count; j++)
            {
                FieldVec4A old_position = point->unk10;
                point->unk10 = new_position;
                point++;
                new_position = old_position;
            }

            for (; j < point_stride; j++)
            {
                point->unk10 = new_position;
                point++;
            }
        }
        else
        {
            line->unk38 = 0;
        }

        i++;
        line++;
    }
}

struct Battle3BDF80Beam
{
    FieldVec4A unk00;
    FieldVec4A unk10;
    float unk20;
    float unk24;
    s32 unk28;
};
struct Battle3BDF80Cell
{
    u8 unk00[0x10];
    FieldVec4A unk10;
    u8 unk20[0x50];
    Battle3BDF80Beam* unk70;
    float unk74;
    u8 unk78[8];
};
struct Battle3BDF80Row
{
    u8 unk00[0x10];
    FieldVec4A unk10;
    FieldVec4A unk20;
    FieldVec4A unk30;
};
struct Battle3BDF80Object
{
    u8 unk00[0x14];
    Battle3BDF80Cell* unk14;
    u8 unk18[8];
    Battle3BDF80Row* unk20;
};

/**
 * @brief Put all points of a line on its start and blend color and width from front to end.
 * @param self Tail line grid.
 * @param index Index of the line.
 */
void reset_tail_line_points(Battle3BDF80Object* self, s32 index)
{
    Battle3BDF80Cell* line = &self->unk14[index];
    Battle3BDF80Beam* source = line->unk70;
    FieldVec4A position = line->unk10;
    vu0_load_bounds_vf1_vf2(&source->unk00, &source->unk10);
    FieldVec4A color;
    s32 point_count;
    s32 i;
    float start_weight;
    float end_weight;
    float step;
    float start_width;
    float end_width;
    start_weight = 1.0f;
    index = index * 0x580;
    i = 0;
    step = line->unk74;
    point_count = source->unk28;
    start_width = source->unk20;
    Battle3BDF80Row* point = (Battle3BDF80Row*)((u8*)self->unk20 + index);
    end_width = source->unk24;
    FieldVec4A* blended_color = &color;
    end_weight = 0.0f;

    for (; i < point_count; i++)
    {
        vu0_set_vf3_vf4(start_weight, end_weight);
        FieldVec4A* point_position = &point->unk10;
        FieldVec4A* point_width = &point->unk30;
        *point_position = position;
        clear_vector((LibVector4*)point_width);
        FieldVec4A* width = &point->unk30;
        width->x = start_width * start_weight + end_width * end_weight;
        start_weight -= step;
        end_weight += step;
        vu0_mulax_xyzw_acc_vf1_vf3x_maddx_xyzw_vf3_vf2_vf4x();
        vu0_particle_store_spin_offset(blended_color);
        (point++)->unk20 = color;
    }

    for (; i < 0x16; i++)
    {
        point->unk10 = position;
        clear_vector((LibVector4*)&point->unk20);
        clear_vector((LibVector4*)&point->unk30);
        point++;
    }
}

struct Battle3BE0A0Pool : BattlePool<BattlePoolCell3BE550>
{
    u8 unk28[0x2C];
    u8 unk54;
};

/**
 * @brief Reallocate the pool's cells, bit set and rows for a new size.
 * @param self Pool.
 * @param cell_count Cell count.
 * @param columns Row elements per cell.
 */
void resize_tail_line_grid(Battle3BE0A0Pool* self, s32 cell_count, s32 columns)
{
    self->cells = 0;
    self->rows = 0;
    delete[] self->cell_storage;
    self->cell_storage = new (0) BattlePoolCell3BE550[cell_count + 2];

    if (self->cell_storage == 0)
    {
        self->unk54 = 0;
        return;
    }

    delete self->live_cells;

    if (g_field_allocation_heap != 0)
    {
        void* heap = resident_exchange_allocation_heap(g_field_allocation_heap);
        self->live_cells = new (0) BattleGridBitset(cell_count);
        resident_exchange_allocation_heap(heap);
    }
    else
    {
        self->live_cells = new (0) BattleGridBitset(cell_count);
    }

    if (self->live_cells == 0)
    {
        delete[] self->cell_storage;
        self->cell_storage = 0;
        self->unk54 = 0;
        return;
    }

    if (self->live_cells->bits == 0)
    {
        delete[] self->cell_storage;
        self->cell_storage = 0;
        delete self->live_cells;
        self->live_cells = 0;
        self->unk54 = 0;
        return;
    }

    delete[] self->row_storage;
    self->row_storage = new (0) BattlePoolRowElement[cell_count * columns + 2];

    if (self->row_storage == 0)
    {
        delete[] self->cell_storage;
        self->cell_storage = 0;
        delete self->live_cells;
        self->live_cells = 0;
        self->unk54 = 0;
        return;
    }

    if (self->cell_storage != 0)
    {
        self->cells = self->cell_storage + 1;
    }

    if (self->row_storage != 0)
    {
        self->rows = self->row_storage + 1;
    }

    self->cell_count = cell_count;
    self->columns = columns;
    self->live_cells->clear();
    self->unk54 = 1;
}

/** @brief Start a line without a source. */
BattlePoolCell3BE550::BattlePoolCell3BE550()
{
    unk70 = 0;
}

/** @brief Free the source of the line. */
BattlePoolCell3BE550::~BattlePoolCell3BE550()
{
    delete unk70;
    unk70 = 0;
}

class Battle3BE670Object2
{
public:
    u8 unk00[0x28];
    s32 unk28;
    u8 unk2c[0x18];

    virtual void func_slot08(s32 value0);

    virtual s32 func_slot0C();
};

struct Battle3BE670Object
{
    u8 unk00[0xA80];
    Battle3BDF80Object* unka80;
};

struct Battle3BE670Cell
{
    u8 unk00[0x30];
    s32 unk30;
    s32 unk34;
    u8 unk38[0x28];
    LibVector4 unk60;
    Battle3BE670Object2* unk70;
    float unk74;
    u8 unk78[0x4];
    s8 unk7c;
};

/**
 * @brief Set a cell back to its start.
 * @param cell The cell.
 */
static inline void reset_cell(Battle3BE670Cell* cell)
{
    clear_vector(&cell->unk60);
    cell->unk30 = 0;
    cell->unk34 = 0;
    cell->unk7c = 0;
}

/**
 * @brief Tie a cell to its source and take the rate from it.
 * @param cell The cell.
 * @param source The source.
 */
static inline void bind_cell(Battle3BE670Cell* cell, Battle3BE670Object2* source)
{
    cell->unk70 = source;
    cell->unk74 = 1.0f / source->unk28;
}

/**
 * @brief Add a tail line to the pool. The line is deleted if the pool is full.
 * @param pool Model that draws the lines.
 * @param line Line to add.
 * @return Index of the line.
 */
s32 add_tail_line(Battle3BE670Object* pool, Battle3BE670Object2* line)
{
    Battle3BE670Cell* cell;
    s32 cell_flags;
    FieldVec4A position;
    cell = 0;
    cell_flags = 0;
    position = *(FieldVec4A*)((u8*)line->func_slot0C());
    s32 index = ((LibImageModel*)pool)->claim_cell((LibVector4*)&position, (LibCommonGridCell**)&cell, &cell_flags);

    if (cell != 0)
    {
        reset_cell(cell);
        bind_cell(cell, line);
        reset_tail_line_points(pool->unka80, index);
    }
    else
    {
        if (line != 0)
        {
            line->func_slot08(1);
        }

        FlushCache(0);
    }

    return index;
}

struct Battle3BE760Object
{
    u8 unk00[0x6C];
    s16 unk6c;
    u8 unk6e[0xA36];
    float unkaa4;
    u8 unkaa8[0x14];
    s32 unkabc;
    u8 unkac0[0x1F];
    s8 unkadf;
    s8 unkae0;
};

/**
 * @brief Set the blending, the primitive and the image of the tail line model.
 * @param self Tail line model.
 */
void setup_tail_line_model(Battle3BE760Object* self)
{
    self->unk6c = 0x5106;
    ((LibImageModel*)self)->set_primitive(4, 0, 1, 0.5f);
    self->unkadf = 0;
    self->unkabc = 0;
    self->unkae0 = 1;
    self->unkaa4 = 50.0f;
    ((LibImageModel*)self)
        ->set_image((LibResourceChunkHeader*)((void*)*(s32*)&((BattleData_18_e4_0*)*(s32*)&(g_battle->app->clut_changer)->unk00)->unk220), 0x25);
}
