#include "overlays/3253-00/effects/inline_methods.h"
#include "overlays/3253-00/effects/pool_resize.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_tail_line.h"
#include "overlays/3253-00/characters/character_damage.h"
#include "overlays/3253-00/characters/character_element.h"
#include "overlays/3253-00/effects/base_polygon_object.h"
#include "overlays/3253-00/effects/battle_field_modifier.h"
#include "overlays/3253-00/effects/breath_object.h"
#include "overlays/3253-00/effects/change_clut_object.h"
#include "overlays/3253-00/effects/counter_aura_object.h"
#include "overlays/3253-00/effects/dash_effect.h"
#include "overlays/3253-00/effects/effect_owner.h"
#include "overlays/3253-00/effects/general_flight_object.h"
#include "overlays/3253-00/effects/item_effect.h"
#include "overlays/3253-00/effects/status_effect.h"
#include "overlays/3253-00/skills/cannon_shield_object.h"

class Battle3CA1E0Object2;
class Battle3CA1E0Object3;
class Battle3CB1B0Object2;
class Battle3CB530Object2;
class BattleActor;
class LibImageModel;
class LibTransform;
struct Battle3ADD30Object;
struct Battle3CA170Object;
struct Battle3CA360Object3;
struct Battle3CA360Object4;
struct Battle3CA3C0Object2;
struct Battle3CA3C0Object;
struct Battle3CA420Object4;
struct Battle3CAC90Object2;
struct Battle3CB230Object2;
struct Battle3CBA10Object3;
struct Battle3CBEB0Object4;
struct Battle3CBEB0Object5;
struct Battle3CBEB0Object6;
struct Battle3CBEB0Object7;
struct Battle3CBEB0Object8;
struct Battle3CBEB0Object;
struct Battle3CCF20Grid;
struct Battle3CD880Object2;
struct Battle3CD880Object3;
struct Battle3CED40Grid;
struct Battle3CF6A0Object2;
struct Battle3CF6A0Object3;
struct ConstantByteSetterOwnertext_003C1A40;
struct SourceByteStateSetterOwnertext_003C1A40;
struct TwoWordClearArgStateOwnertext_003C1A40;

extern u8 D_167C78[];
extern u8 D_168B40[];
extern u8 D_169640[];
extern u8 D_16A190[];

void func_004D91E0(void* text, u32 color, s32 width, s32 height);

void func_004D9980(void* text, u32 x, u32 y);

void func_004D9590(void* text, const char* value);

extern u8 D_16A260[];
extern u8 D_16A400[];
extern u8 D_16A330[];
extern u8 D_16A4D0[];
extern u8 D_16A670[];
extern u8 D_16A740[];
extern u8 D_16A810[];

struct Battle3CA170Object2
{
    u8 unk00[0x344];
    Battle3CA170Object* unk344;
    s32 unk348;
};

struct Battle3CA170Object
{
    s32 unk00;
};

/**
 * @brief Load the effect and make room for one sound.
 * @param self Effect.
 * @param model_data Model file.
 * @param animation_data Animation file, or zero.
 * @param shape_data Hit shape file, or zero.
 * @param owns_shape_data Nonzero to free the shape file with the effect.
 * @return Whether loading worked.
 */
s32 func_003C57D0(Battle3CA170Object2* self, void* model_data, s32 animation_data, s32 shape_data, s32 owns_shape_data)
{
    if (!(load_effect((Battle3B31B0Object2*)self, model_data, animation_data, shape_data, owns_shape_data) & 0xFF))
    {
        return 0;
    }

    self->unk344 = (Battle3CA170Object*)operator new[](4, 299, D_3EA490);
    Battle3CA170Object* sounds = self->unk344;

    if (sounds != 0)
    {
        sounds->unk00 = -1;
        self->unk348 = 1;
    }

    return 1;
}

struct Battle3CA1E0Object4
{
    u8 unk00[0x10];
    u8 unk10[16];
    float unk20;
    float unk24;
    s32 unk28;
    float unk2c;
    float unk30;
    s32 unk34;
    float unk38;
    float unk3c;
    float unk40;
    Battle3CA1E0Object2* unk44;
    Battle3CA1E0Object3* unk48;
    s8 unk4c;
};

class Battle3CA1E0Object2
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

    virtual void func_added90_0();

    virtual float func_slot90(s32 value0, s32 value1, s32 value2, s32 value3, s32 value4, s32 value5, s32 value6, s32 value7, s32 value8, s32 value9,
                              s32 value10);
};

class Battle3CA1E0Object3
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

    virtual void func_added90_0();

    virtual void func_slot90(s32 value0, s32 value1, s32 value2, s32 value3, s32 value4, s32 value5, s32 value6, s32 value7, s32 value8, s32 value9,
                             s32 value10);
};

/**
 * @brief Emit the particles of a burst from its two emitters at their intervals, and note when both are done.
 * @param self Burst.
 */
void update_particle_burst(Battle3CA1E0Object4* self)
{
    bool is_finished = 1;
    float new_age = self->unk40;
    new_age += D_1B66B4;
    float age = new_age;
    self->unk40 = age;

    if (g_battle->status->phase <= 6 && age < self->unk38)
    {
        float first_time = self->unk24;
        first_time -= D_1B66B4;

        if (first_time <= 0.0f)
        {
            Battle3CA1E0Object2* first_emitter = self->unk44;
            first_time = self->unk20;

            if (first_emitter != 0)
            {
                first_emitter->func_slot90(self->unk28, (s32)self->unk10, 0, 0, 0, 0, 0, 0, 0, 0, 0);
            }
        }

        is_finished = 0;
        self->unk24 = first_time;
    }

    if (g_battle->status->phase <= 4 && age < self->unk3c)
    {
        float second_time = self->unk30;
        second_time -= D_1B66B4;
        float new_second_time = second_time;

        if (new_second_time <= 0.0f)
        {
            Battle3CA1E0Object3* second_emitter = self->unk48;
            new_second_time = self->unk2c;

            if (second_emitter != 0)
            {
                second_emitter->func_slot90(self->unk34, (s32)self->unk10, 0, 0, 0, 0, 0, 0, 0, 0, 0);
            }
        }

        is_finished = 0;
        self->unk30 = new_second_time;
    }

    self->unk4c = is_finished;
}

struct Battle3CA360Object3
{
    u8 unk00[0x380];
    float unk380;
    float unk384;
};

struct Battle3CA360Object4
{
    u8 unk00[0x380];
    float unk380;
    float unk384;
};

/**
 * @brief Set the particle size of the first two emitters.
 * @param self Effect to work on.
 * @param first_size Size for the first emitter.
 * @param second_size Size for the second emitter.
 */
void set_burst_particle_sizes(BattleClass170350* self, float first_size, float second_size)
{
    Battle3CA360Object3* first_emitter;
    Battle3CA360Object4* second_emitter;
    Battle3BFB60Object10* emitters = (Battle3BFB60Object10*)self->emitters;

    if (emitters != 0)
    {
        first_emitter = (Battle3CA360Object3*)emitters->unk00;
    }
    else
    {
        first_emitter = 0;
    }

    if (first_emitter != 0)
    {
        first_emitter->unk380 = first_size;
        first_emitter->unk384 = first_size;
    }

    Battle3BFB60Object10* emitters2 = (Battle3BFB60Object10*)self->emitters;

    if (emitters2 != 0)
    {
        second_emitter = (Battle3CA360Object4*)emitters2->unk04;
    }
    else
    {
        second_emitter = 0;
    }

    if (second_emitter != 0)
    {
        second_emitter->unk380 = second_size;
        second_emitter->unk384 = second_size;
    }
}

struct Battle3CA3C0Object3
{
    u8 unk00[0x124];
    Battle3CA3C0Object2* unk124;
    u8 unk128[0xE8];
    Battle3CA3C0Object* unk220;
};

struct Battle3CA3C0Object
{
    u8 unk00[0x4];
    Battle3CA3C0Object* unk04;
    Battle3CA3C0Object* unk08;
    u8 unk0c[0x38];
    s32 unk44;
    s32 unk48;
};

struct Battle3CA3C0Object2
{
    s32 unk00;
    s32 unk04;
};

/**
 * @brief Add a burst to the list and give it the emitters.
 * @param self Effect to work on.
 * @param burst Burst to add.
 */
void add_burst(Battle3CA3C0Object3* self, Battle3CA3C0Object* burst)
{
    s32 second_emitter;
    s32 first_emitter;
    Battle3CA3C0Object* first = self->unk220;

    if (first != 0)
    {
        first->unk04 = burst;
        burst->unk08 = self->unk220;
    }

    self->unk220 = burst;
    Battle3CA3C0Object2* emitters = self->unk124;

    if (emitters != 0)
    {
        second_emitter = emitters->unk04;
    }
    else
    {
        second_emitter = 0;
    }

    if (emitters != 0)
    {
        first_emitter = emitters->unk00;
    }
    else
    {
        first_emitter = 0;
    }

    burst->unk44 = first_emitter;
    burst->unk48 = second_emitter;
}

class Battle3CA420Object3
{
public:
    virtual void func_slot08(s32 value0);

    Battle3CA420Object4* unk04;
    Battle3CA420Object3* unk08;
    u8 unk0c[0x40];
    u8 unk4c;
};

struct Battle3CA420Object4
{
    u8 unk00[0x8];
    Battle3CA420Object3* unk08;
};

struct Battle3CA420ObjectBase
{
    u8 unk00[0x18];
};

class Battle3CA420Object : public Battle3CA420ObjectBase
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();
};

/** @brief Update all bursts, delete the finished ones and end the effect after the last particle. */
void BattleClass170350::update()
{
    Battle3CA420Object3* burst;
    Battle3CA420Object3* next_burst;
    Battle3CA420Object4* previous_burst;

    if (!has_missing_bits(g_battle->status->pause_flags, unk2a4))
    {
        func_003AE4E0((Battle3B3710Object4*)this);
        burst = (Battle3CA420Object3*)bursts;

        if (burst != 0)
        {
            do
            {
                next_burst = burst->unk08;
                update_particle_burst((Battle3CA1E0Object4*)burst);

                if (burst->unk4c != 0)
                {
                    previous_burst = burst->unk04;

                    if (previous_burst != 0)
                    {
                        previous_burst->unk08 = next_burst;
                    }
                    else
                    {
                        bursts = next_burst;
                    }

                    if (next_burst != 0)
                    {
                        next_burst->unk04 = previous_burst;
                    }

                    if (burst != 0)
                    {
                        burst->func_slot08(1);
                    }

                    FlushCache(0);
                }

                burst = next_burst;
            } while (next_burst != 0);
        }

        if (is_finished != 0 && !has_live_particles((Battle3B5CC0Object7*)&unk290))
        {
            ((Battle3CA420Object*)&unk290)->func_slot0C();
        }
    }
}

class Battle3CA540Object
{
public:
    virtual void func_slot08(s32 value0);

    u8 unk04[0x4];
    Battle3CA540Object* unk08;
};

/** @brief Delete the bursts that are left. */
BattleClass170350::~BattleClass170350()
{
    Battle3CA540Object* next_burst;

    Battle3CA540Object* burst = (Battle3CA540Object*)bursts;

    if (burst != 0)
    {
        do
        {
            next_burst = burst->unk08;

            if (burst != 0)
            {
                burst->func_slot08(1);
            }

            burst = next_burst;
        } while (next_burst != 0);
    }
}

/**
 * @brief Get the horizontal scale of the battle's screen area.
 * @param battle Battle.
 * @return The scale.
 */
static inline float get_area_scale_x(const BattleState* battle)
{
    return battle->area_scale_x;
}

/**
 * @brief Get the vertical scale of the battle's screen area.
 * @param battle Battle.
 * @return The scale.
 */
static inline float get_area_scale_y(const BattleState* battle)
{
    return battle->area_scale_y;
}

/**
 * @brief Draw the text and count its time. It fades out after a while and is then finished.
 * @param line Line above the lower edge of the screen, zero for the lowest one.
 */
void BattleDebugText::draw(s32 line)
{
    if (!(time < 90.0f))
    {
        float alpha = 128.0f * (1.0f - (1.0f / 30.0f) * (time - 90.0f));

        if (alpha <= 0.0f)
        {
            alpha = 0.0f;
            is_finished = 1;
        }

        color = (color & 0xFFFFFF) | (((u32)alpha & 0xFF) << 24);
    }

    s32 y = 420 - line * 18;

    if (g_battle->app->shows_debug_texts != 0)
    {
        func_004D91E0(g_screen_text, color, 18, 18);
        const BattleState* battle = g_battle;
        func_004D9980(g_screen_text, (u32)(300.0f * get_area_scale_x(battle)), (u32)(y * (0.5f * get_area_scale_y(battle))));
        func_004D9590(g_screen_text, text);
    }

    float ticks = g_frame_ticks;

    if (g_battle->status->pause_flags != 0)
    {
        ticks *= 0.5f;
    }

    time += ticks;
}

/** @brief Draw the texts, the newest one lowest, and delete the finished ones. */
void BattleDebugTextLayer::update()
{
    s32 line = 0;

    for (LibListSentinel* node = first; node != 0;)
    {
        BattleDebugText* text = (BattleDebugText*)node;
        LibListSentinel* next = text->next;
        text->draw(line);

        if (text->is_finished != 0)
        {
            LibListSentinel* previous = text->previous;

            if (previous != 0)
            {
                previous->next = next;
            }
            else
            {
                first = next;
            }

            if (next != 0)
            {
                next->previous = previous;
            }

            delete text;
            FlushCache(0);
        }

        node = next;
        line++;
    }
}

/** @brief Delete the texts that are left. */
BattleDebugTextLayer::~BattleDebugTextLayer()
{
    for (LibListSentinel* text = first; text != 0;)
    {
        LibListSentinel* next = text->next;
        delete text;
        text = next;
    }

    FlushCache(0);
}

struct Func003CA620Object
{
    char unk00[0x50];
    void* unk50;
};

/**
 * @brief Return where the flight is, for the front of its tail line.
 * @param source Tail line source.
 * @return Address of the position.
 */
void* get_flight_tail_position(void* source)
{
    return (char*)((Func003CA620Object*)source)->unk50 + 0x60;
}

struct Func003CA630Target
{
    char unk00[0x4C];
    float unk4C;
};

/**
 * @brief Return how opaque the flight is, for its tail line.
 * @param source Tail line source.
 * @return Opacity.
 */
float get_flight_tail_opacity(void* source)
{
    Func003CA630Target* flight = (Func003CA630Target*)((Func003CA620Object*)source)->unk50;
    return flight->unk4C;
}

struct Battle3CA640Object
{
    u8 unk00[0x30];
    s32 unk30;
    u8 unk34[0x10];
    s32 unk44;
};

/**
 * @brief Destroy a tail line source that follows a point of a grid.
 * @param self Source.
 * @param delete_flag Positive to free the memory too.
 * @return The source.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003C6060(Battle3CA640Object* self, s16 delete_flag)
{
    if (self != 0)
    {
        self->unk44 = (s32)D_16CB30;

        if (self != 0)
        {
            self->unk44 = (s32)D_16BB00;
            s32 positions = self->unk30;

            if (positions != 0)
            {
                operator delete[]((void*)(positions - 0x10));
            }

            self->unk30 = 0;
        }

        if (delete_flag > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

/**
 * @brief Work out where the particle is, for the front of its tail line.
 * @param source Tail line source.
 * @return Address of the position.
 */
s32 get_cell_tail_position(BattleCellTailSource* source)
{
    void* model_position = (void*)((s32)source->model + 0x20);
    vu0_add_xyz(source->position, model_position, (void*)((s32)source->cell + 0x10));
    return (s32)source->position;
}

struct Func003CA700Target
{
    char unk00[0x2C];
    float unk2C;
};

/**
 * @brief Return how opaque the particle is, for its tail line.
 * @return Opacity.
 */
float BattleCellTailSource::get_opacity()
{
    Func003CA700Target* cell = (Func003CA700Target*)((Func003CA620Object*)this)->unk50;
    return 0.0078125f * cell->unk2C;
}

/**
 * @brief Do nothing. The grids share it as an empty hook.
 * @param grid Grid.
 */
void func_003C6140(void* grid)
{
}

/**
 * @brief Do nothing. Grids without extra output share it.
 * @param grid Grid.
 */
void func_003C6150(void* grid)
{
}

/** Image model whose update can be suspended, with vtable D_15D4D0 in main data. */
class BattleSuspendableImageModel : public LibImageModel
{
public:
    BattleSuspendableImageModel()
    {
        sets_alpha_bit = 1;
        header_dirty = 1;
    }

    virtual ~BattleSuspendableImageModel();

    virtual void update();
};

/**
 * @brief Create a node of the scene, with the battle's own classes for four of the kinds.
 * @param kind Kind of the node.
 * @return The node.
 */
void* BattleGutsGuardScene::create_object(u8 kind)
{
    switch (kind)
    {
    case 0:
        return new (38, D_3EA900) BattleMatrixTransform;
    case 0x11:
        return new (40, D_3EA8E0) BattlePausableEmitter;
    case 0x12:
        return new (42, D_3EA8C0) BattleSuspendableImageModel;
    case 2:
        return new (44, D_3EA8A0) BattleClass16F350;
    }

    return LibScene::create_object(kind);
}

struct Battle3CA970Object
{
    u8 unk00[0x30];
    s32 unk30;
    u8 unk34[0x10];
    s32 unk44;
};

/**
 * @brief Destroy the tail line source of a magic charge.
 * @param self Source.
 * @param delete_flag Positive to free the memory too.
 * @return The source.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003C6390(Battle3CA970Object* self, s16 delete_flag)
{
    if (self != 0)
    {
        self->unk44 = (s32)D_16D650;

        if (self != 0)
        {
            self->unk44 = (s32)D_16BB00;
            s32 positions = self->unk30;

            if (positions != 0)
            {
                operator delete[]((void*)(positions - 0x10));
            }

            self->unk30 = 0;
        }

        if (delete_flag > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

/**
 * @brief Return where the followed model is, for the front of its tail line.
 * @return Address of the position.
 */
void* BattleChargeTailSource::get_position()
{
    return (char*)((Func003CA620Object*)this)->unk50 + 0x20;
}

struct Func003CAA10Target
{
    char unk00[0x57C];
    float unk57C;
};

/**
 * @brief Return how opaque the followed model is, for its tail line.
 * @return Opacity.
 */
float BattleChargeTailSource::get_opacity()
{
    Func003CAA10Target* model = (Func003CAA10Target*)((Func003CA620Object*)this)->unk50;
    return model->unk57C;
}

struct Battle3CAA20Object
{
    u8 unk00[0x30];
    s32 unk30;
    u8 unk34[0x10];
    s32 unk44;
};

/**
 * @brief Destroy a tail line source that follows a spark.
 * @param self Source.
 * @param delete_flag Positive to free the memory too.
 * @return The source.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003C6440(Battle3CAA20Object* self, s16 delete_flag)
{
    if (self != 0)
    {
        self->unk44 = (s32)D_16D690;

        if (self != 0)
        {
            self->unk44 = (s32)D_16BB00;
            s32 positions = self->unk30;

            if (positions != 0)
            {
                operator delete[]((void*)(positions - 0x10));
            }

            self->unk30 = 0;
        }

        if (delete_flag > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

/**
 * @brief Work out where the spark is, for the front of its tail line.
 * @param source Tail line source.
 * @return Address of the position.
 */
s32 get_spark_tail_position(BattleSparkTailSource* source)
{
    void* model_position = (void*)((s32)source->model + 0x20);
    vu0_add_xyz(source->position, model_position, (void*)get_tiled_spark_position(source->grid, source->cell_index));
    return (s32)source->position;
}

/**
 * @brief Return how opaque the spark is, for its tail line.
 * @param self Tail line source.
 */
void get_spark_tail_opacity(BattleSparkTailSource* self)
{
    get_tiled_spark_opacity(self->grid, self->cell_index);
}

/** @brief Copy the image model's state and the settings of the second base. */
void BattleParticleModel::copy_image_state(LibImageModel* source)
{
    const BattleParticleModel* object = (BattleParticleModel*)source;
    LibImageModel::copy_image_state(source);
    emission_rate = object->emission_rate;
    emission_count = object->emission_count;
    primitive = object->primitive;
    unkb28 = object->unkb28;
    start_radius = object->start_radius;
    image_file = object->image_file;
    image_index = object->image_index;
}

/**
 * @brief Return the bits of the features that the cells of the thunder grid have.
 * @param grid Grid.
 * @return Always three.
 */
s32 func_003C65C0(void* grid)
{
    return 3;
}

/**
 * @brief Tell that the thunder grid is built again every frame.
 * @param grid Grid.
 * @return Always one.
 */
s32 func_003C65D0(void* grid)
{
    return 1;
}

/** @brief Destroy the entry. */
BattleSphereModelEntry::~BattleSphereModelEntry()
{
}

/**
 * @brief Do nothing. The sphere model needs no step here.
 * @param entry Model entry.
 */
void func_003C6660(void* entry)
{
}

/**
 * @brief Return one, as the sphere model always does here.
 * @return Always one.
 */
s32 BattleSphereModelEntry::func_slot1C(LibTransform*)
{
    return 1;
}

/**
 * @brief Return the bits of the features that the cells of the laser grid have.
 * @param grid Grid.
 * @return Always three.
 */
s32 func_003C6680(void* grid)
{
    return 3;
}

/**
 * @brief Tell that the laser grid is built again every frame.
 * @param grid Grid.
 * @return Always one.
 */
s32 func_003C6690(void* grid)
{
    return 1;
}

/**
 * @brief Do nothing. The laser model has nothing to set up here.
 * @param model Laser model.
 */
void func_003C66A0(void* model)
{
}

struct Battle3CAC90Object
{
    s32 unk00;
    u8 unk04[0x18];
    Battle3CAC90Object2* unk1c;
    s32 unk20;
};

struct Battle3CAC90Object2
{
    s32 unk00[1];
};

/**
 * @brief Stop the sounds of the emitter that makes counter auras and destroy it.
 * @param self Counter aura maker.
 * @param delete_flag Positive to free the memory too.
 * @return The emitter.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003C66B0(Battle3CAC90Object* self, s16 delete_flag)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_168B40;

        if (self != 0)
        {
            self->unk00 = (s32)D_15ED70;

            if (self->unk1c != 0)
            {
                for (s32 i = 0; i < self->unk20; i++)
                {
                    s32 sound = self->unk1c->unk00[i];

                    if (sound >= 0 && resident_sound_is_active(g_sound, sound) != 0)
                    {
                        resident_sound_stop(g_sound, sound, 0);
                        self->unk1c->unk00[i] = -1;
                    }
                }

                operator delete[](self->unk1c);
                self->unk1c = 0;
            }

            if (self != 0)
            {
                self->unk00 = (s32)D_157610;
                lib_object_detach_owner(self);

                if (self != 0)
                {
                    self->unk00 = (s32)D_157600;

                    if (self != 0)
                    {
                        self->unk00 = (s32)D_1575F0;
                    }
                }
            }
        }

        if (delete_flag > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

/**
 * @brief Return one, as the emitter that makes counter auras always does here.
 * @param maker Counter aura maker.
 * @return Always one.
 */
s32 func_003C6800(void* maker)
{
    return 1;
}

struct Battle3CADF0Object
{
    s32 unk00;
};

/**
 * @brief Destroy a faint light model entry.
 * @param self Entry.
 * @param delete_flag Positive to free the memory too.
 * @return The entry.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003C6810(Battle3CADF0Object* self, s16 delete_flag)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16EE20;

        if (self != 0)
        {
            self->unk00 = (s32)D_16BC50;

            if (self != 0)
            {
                self->unk00 = (s32)D_1589A0;
                func_00478A00((s32)self, 0);
            }
        }

        if (delete_flag > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

/**
 * @brief Do nothing. The faint light model needs no step here.
 * @param entry Model entry.
 */
void func_003C6890(void* entry)
{
}

/**
 * @brief Return one, as the faint light model always does here.
 * @return Always one.
 */
s32 BattleFaintLightModelEntry::func_slot1C(LibTransform*)
{
    return 1;
}

/** @brief Destroy the object. */
BattlePolygonObject::~BattlePolygonObject()
{
}

#pragma push
#pragma optimization_level 4
/** @brief Destroy the model. */
BattleClass16F350::~BattleClass16F350()
{
}
#pragma pop

#pragma push
#pragma inline_depth(6)
/** @brief Destroy the object. */
FieldPlayerTrailEffect::~FieldPlayerTrailEffect()
{
}
#pragma pop

/**
 * @brief Weigh the points of a mesh for a disc and work out how much it changes per step.
 * @param disc Disc that bends the mesh.
 * @param mesh Mesh to weigh.
 */
void func_003C6A20(void* disc, void* mesh)
{
    FloatScaleStateView* settings = (FloatScaleStateView*)disc;
    ((BattleFieldModifier*)((Battle3B06B0Disc*)disc))->BattleFieldModifier::func_slot0C((Battle3B06B0Mesh*)mesh);
    settings->unk70 = 1.0f / settings->unk60 * settings->unk28;
}

/** @brief Destroy a disc that bends a mesh. */
BattleClass16F470::~BattleClass16F470()
{
}

/**
 * @brief Weigh the points of a mesh for a disc and work out how much it changes per step.
 * @param mesh Mesh to weigh.
 */
void BattleClass16F470::func_slot0C(void* mesh)
{
    FloatScaleStateView* settings = (FloatScaleStateView*)this;
    ((BattleFieldModifier*)((Battle3B06B0Disc*)this))->BattleFieldModifier::func_slot0C((Battle3B06B0Mesh*)mesh);
    settings->unk60 = 1.0f / settings->unk2C * settings->unk28;
}

/** @brief Destroy a disc that bends a mesh. */
BattleClass16F490::~BattleClass16F490()
{
}

/**
 * @brief Weigh the points of a mesh for a disc and work out how much it changes per step.
 * @param mesh Mesh to weigh.
 */
void BattleClass16F490::func_slot0C(void* mesh)
{
    FloatScaleStateView* settings = (FloatScaleStateView*)this;
    ((BattleFieldModifier*)((Battle3B06B0Disc*)this))->BattleFieldModifier::func_slot0C((Battle3B06B0Mesh*)mesh);
    settings->unk60 = 1.0f / settings->unk2C * settings->unk28;
}

/**
 * @brief Do nothing.
 * @param effect Unused.
 */
void func_003C6BA0(void* effect)
{
}

/**
 * @brief Return one.
 * @param effect Unused.
 * @return Always one.
 */
s32 func_003C6BB0(void* effect)
{
    return 1;
}

/**
 * @brief Return one.
 * @param effect Unused.
 * @return Always one.
 */
s32 func_003C6BC0(void* effect)
{
    return 1;
}

class Battle3CB1B0Object2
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

    virtual void func_slotC0();

    virtual void func_slotC4();

    virtual void func_slotC8();

    virtual void func_slotCC();

    virtual void func_slotD0();

    virtual void func_slotD4();

    virtual void func_slotD8();

    virtual void func_slotDC();

    virtual void func_slotE0();

    virtual void func_slotE4();

    virtual void func_slotE8();

    virtual void func_slotEC();

    virtual void func_slotF0();

    virtual void func_slotFC();
};

/** @brief Make the model emit its next particles. */
void BattleBreathObject::emit()
{
    ((Battle3CB1B0Object2*)model)->func_slotFC();
}

struct Battle3CB1E0ObjectBase
{
    u8 unk00[0xC];
};

class Battle3CB1E0Object : public Battle3CB1E0ObjectBase
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual s32 func_slot18();
};

/**
 * @brief Return whether the last particle of the model is gone.
 * @param emitter Emitter.
 * @return Whether it is.
 */
bool has_breath_finished(s32 emitter)
{
    return !((Battle3CB1E0Object*)(emitter + 0x30))->func_slot18();
}

/**
 * @brief Return the bits of the features that the cells of the breath grid have.
 * @param grid Grid.
 * @return Always three.
 */
s32 func_003C6C30(void* grid)
{
    return 3;
}

/**
 * @brief Tell that the breath grid is built again every frame.
 * @param grid Grid.
 * @return Always one.
 */
s32 func_003C6C40(void* grid)
{
    return 1;
}

struct Battle3CB230Object
{
    s32 unk00;
    u8 unk04[0x18];
    Battle3CB230Object2* unk1c;
    s32 unk20;
};

struct Battle3CB230Object2
{
    s32 unk00[1];
};

/**
 * @brief Stop the sounds of the emitter that puts waves around an actor and destroy it.
 * @param self Wave emitter.
 * @param delete_flag Positive to free the memory too.
 * @return The emitter.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003C6C50(Battle3CB230Object* self, s16 delete_flag)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_169640;

        if (self != 0)
        {
            self->unk00 = (s32)D_15ED70;

            if (self->unk1c != 0)
            {
                for (s32 i = 0; i < self->unk20; i++)
                {
                    s32 sound = self->unk1c->unk00[i];

                    if (sound >= 0 && resident_sound_is_active(g_sound, sound) != 0)
                    {
                        resident_sound_stop(g_sound, sound, 0);
                        self->unk1c->unk00[i] = -1;
                    }
                }

                operator delete[](self->unk1c);
                self->unk1c = 0;
            }

            if (self != 0)
            {
                self->unk00 = (s32)D_157610;
                lib_object_detach_owner(self);

                if (self != 0)
                {
                    self->unk00 = (s32)D_157600;

                    if (self != 0)
                    {
                        self->unk00 = (s32)D_1575F0;
                    }
                }
            }
        }

        if (delete_flag > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

/**
 * @brief Return one, as the emitter that puts waves around an actor always does here.
 * @param emitter Wave emitter.
 * @return Always one.
 */
s32 func_003C6DA0(void* emitter)
{
    return 1;
}

/**
 * @brief Remember that the aura has met nothing once, so that it may hit its own actor from then on.
 * @param self Aura.
 */
void func_003C6DB0(ConstantByteSetterOwnertext_003C1A40* self)
{
    self->unk528 = 0x1;
}

/** @brief Destroy the aura. */
BattleCounterAura::~BattleCounterAura()
{
}

class Battle3CB530Object2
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

    virtual void func_slotC0();

    virtual void func_slotC4();

    virtual void func_slotC8();

    virtual void func_slotCC();

    virtual void func_slotD0();

    virtual void func_slotD4();

    virtual void func_slotD8();

    virtual void func_slotDC();

    virtual void func_slotE0();

    virtual void func_slotE4();

    virtual void func_slotE8();

    virtual void func_slotEC();

    virtual void func_slotF0();

    virtual void func_slotFC();
};

/** @brief Make the model emit its next stars. */
void BattleConfusionEffect::emit()
{
    ((Battle3CB530Object2*)model)->func_slotFC();
}

struct Battle3CB560ObjectBase
{
    u8 unk00[0xC];
};

class Battle3CB560Object : public Battle3CB560ObjectBase
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual s32 func_slot18();
};

/**
 * @brief Return whether the last star of the model is gone.
 * @param effect Confusion effect.
 * @return Whether it is.
 */
bool has_confusion_finished(s32 effect)
{
    return !((Battle3CB560Object*)(effect + 0x30))->func_slot18();
}

/** @brief Destroy the object. */
BattlePoisonEffect::~BattlePoisonEffect()
{
}

/** @brief Destroy the object. */
BattleParalysisEffect::~BattleParalysisEffect()
{
}

/**
 * @brief Do nothing. The tail line object has no settings to reset.
 * @param owner Tail line object.
 */
void func_003C7140(void* owner)
{
}

/**
 * @brief Return the bits of the features that the cells of the tail line grid have.
 * @param grid Grid.
 * @return Always three.
 */
s32 func_003C7150(void* grid)
{
    return 3;
}

/** @brief Do nothing. The tail line grid does not have this setting. */
void BattleTailLineGridRoot::func_slot10()
{
}

/**
 * @brief Tell that the tail line grid is built again every frame.
 * @param grid Grid.
 * @return Always one.
 */
s32 func_003C7170(void* grid)
{
    return 1;
}

/**
 * @brief Do nothing. The tail line model has nothing to set up here.
 * @param model Tail line model.
 */
void func_003C7180(void* model)
{
}

/** @brief Destroy the object. */
BattleDashEffect::~BattleDashEffect()
{
}

/** @brief Destroy the effect. */
BattleClass170000::~BattleClass170000()
{
}

/** @brief Destroy the effect. */
BattleClass170060::~BattleClass170060()
{
}

/** @brief Destroy the object. */
BattleClass1702F0::~BattleClass1702F0()
{
}

/**
 * @brief Return the bits of the features that the cells of the alternate elastic line grid have.
 * @param grid Grid.
 * @return Always three.
 */
s32 func_003C7450(void* grid)
{
    return 3;
}

/** @brief Start the next pass over the alternate elastic line grid at its first cell. */
void BattleElasticLineAlternateGridRoot::func_slot0C()
{
    u8* grid = (u8*)this;
    *(u32*)(grid + 0x44) = 0;
}

/**
 * @brief Return the particle size of the alternate elastic line grid, which cannot be changed.
 * @param grid Grid.
 * @return Always one.
 */
float func_003C7470(void* grid)
{
    return 1.0f;
}

/**
 * @brief Tell that the alternate elastic line grid is built again every frame.
 * @param grid Grid.
 * @return Always one.
 */
s32 func_003C7480(void* grid)
{
    return 1;
}

/**
 * @brief Return the bits of the features that the cells of the elastic line grid have.
 * @param grid Grid.
 * @return Always three.
 */
s32 func_003C7490(void* grid)
{
    return 3;
}

/** @brief Start the next pass over the elastic line grid at its first cell. */
void BattleElasticLineGridRoot::func_slot0C()
{
    u8* grid = (u8*)this;
    *(u32*)(grid + 0x44) = 0;
}

/**
 * @brief Return the particle size of the elastic line grid, which cannot be changed.
 * @param grid Grid.
 * @return Always one.
 */
float func_003C74B0(void* grid)
{
    return 1.0f;
}

/**
 * @brief Tell that the elastic line grid is built again every frame.
 * @param grid Grid.
 * @return Always one.
 */
s32 func_003C74C0(void* grid)
{
    return 1;
}

struct Battle3CBA10Object4
{
    u8 unk00[0xC];
    s32 unk0c;
    s32 unk10;
    Battle3CBA10Object3* unk14;
    u8 unk18[0x24];
    u8 unk3c;
    u8 unk3d[0x7];
    s32 unk44;
    u8 unk48[0x50];
    float unk98;
    float unk9c;
    u8 unka0;
    u8 unka1[0x7];
    u8 unka8;
};
struct Battle3CBA10Frame
{
    float x;
    float y;
    float z;
    s32 color;
};
struct Battle3CBA10Object5
{
    u8 unk00[0x20];
    union
    {
        FieldVec4A vector;
        Battle3CBA10Frame frame;
    };
};
struct Battle3CBA10Object3
{
    u8 unk00[0x38];
    u8 unk38;
    u8 unk39[0x7F];
    float unkb8;
    float unkbc;
    float unkc0;
    u8 unkc4[0x4C];
};

/**
 * @brief Write the size and the image tile of the next live sparks, and advance their tile animation.
 *
 * The points of a trail can get smaller toward its end.
 *
 * @param self Tiled spark grid.
 * @param capacity Number of records that fit.
 * @param output Records to fill.
 * @param shrinks Nonzero to write one size for all sparks instead of each spark's own width and height.
 */
void advance_tiled_spark_output(Battle3CBA10Object4* self, s32 capacity, Battle3CBA10Object5* output, s32 shrinks)
{
    s32 columns;
    s32 tile = 0;
    float saved_seconds = D_1B66BC;
    bool is_animated = self->unka8 != 0;

    if (is_animated && has_missing_bits(g_battle->status->pause_flags, self->unk3c))
    {
        D_1B66BC = 0.0f;
    }

    columns = self->unk10;
    s32 index = self->unk44;
    s32 cell_count = self->unk0c;
    float size_step;

    if (self->unka0 != 0)
    {
        size_step = 1.0f / columns;
    }
    else
    {
        size_step = 0.0f;
    }

    float size = self->unk9c;

    if (shrinks != 0)
    {
        size = self->unk98;
        s32 used_count = 0;
        Battle3CBA10Object3* cell = &self->unk14[index];

        for (; used_count < capacity && index < cell_count; index++, cell++)
        {
            if (cell->unk38 != 0)
            {
                if (is_animated)
                {
                    tile = advance_tiled_spark_frame((Battle3CBEB0Object4*)self, index);
                }

                float scale = 1.0f;

                for (s32 i = 0; i < columns; i++)
                {
                    clear_vector((LibVector4*)&output->vector);
                    output->vector.x = size * scale;
                    output->frame.color = tile;
                    scale -= size_step;
                    output++;
                }

                used_count += columns;
            }
        }
    }
    else
    {
        s32 used_count = 0;
        Battle3CBA10Object3* cell = &self->unk14[index];

        for (; used_count < capacity && index < cell_count; index++, cell++)
        {
            if (cell->unk38 != 0)
            {
                if (is_animated)
                {
                    tile = advance_tiled_spark_frame((Battle3CBEB0Object4*)self, index);
                }

                float width = size * cell->unkb8;
                float height = size * cell->unkbc;
                float scale = 1.0f;

                for (s32 i = 0; i < columns; i++)
                {
                    output->vector.x = cell->unkc0;
                    output->vector.y = width * scale;
                    output->vector.z = height * scale;
                    output->frame.color = tile;
                    scale -= size_step;
                    output++;
                }

                used_count += columns;
            }
        }
    }

    D_1B66BC = saved_seconds;
}

/**
 * @brief Give the grid the frames of its tile animation.
 * @param grid Tiled spark grid.
 * @param header Header of the animation.
 * @param records Frames of the animation.
 */
void bind_tiled_spark_frames(u8* grid, u32 header, u32 records)
{
    *(u32*)(grid + 0xB0) = header;
    *(u32*)(grid + 0xB4) = records;
}

/** @brief Take the tile animation away from the grid. */
void BattleSparkTiledGridRoot::func_slot54()
{
    u8* grid = (u8*)this;
    *(u32*)(grid + 0xB0) = 0;
    *(u32*)(grid + 0xB4) = 0;
}

struct Battle3CBEB0Object4
{
    u8 unk00[0x14];
    Battle3CBEB0Object5* unk14;
    u8 unk18[0x4];
    Battle3CBEB0Object6* unk1c;
    u8 unk20[0x24];
    s32 unk44;
    u8 unk48[0x68];
    Battle3CBEB0Object* unkb0;
    Battle3CBEB0Object7* unkb4;
};

struct Battle3CBEB0Object
{
    u8 unk00;
    u8 unk01[0x2];
    u8 unk03;
};

struct Battle3CBEB0Object6
{
    u8 unk00[0x8];
    Battle3CBEB0Object8* unk08;
};

struct Battle3CBEB0Object8
{
    s64 unk00[1];
};

struct Battle3CBEB0Object9
{
    u8 unk00[0x110];
};

struct Battle3CBEB0Object5
{
    Battle3CBEB0Object9 unk00[1];
};

struct Battle3CBEB0Object2Base
{
    u8 unk00[0xE0];
};

struct Battle3CBEB0Object2Basee0
{
    u8 unk00;
};

struct Battle3CBEB0Object2 : public Battle3CBEB0Object2Base, public Battle3CBEB0Object2Basee0
{
};

struct Battle3CBEB0Object10
{
    float unk00;
    u8 unk04[0x4C];
};

struct Battle3CBEB0Object7
{
    u8 unk00[0xC];
    Battle3CBEB0Object10 unk0c[1];
};

struct Battle3CBEB0Frame
{
    s32 unk00;
    s32 unk04;
    float unk08;
    s32 unk0c;
};
struct Battle3CBEB0Motion
{
    FieldVec4A unk00;
    FieldVec4A unk10;
    Battle3CBEB0Frame unk20;
};

/**
 * @brief Advance the tile animation of one spark.
 *
 * The animation starts over, runs back and forth, or stops at its last frame.
 *
 * @param self Tiled spark grid.
 * @param index Index of the spark.
 * @return Number of the current frame, or zero without an animation.
 */
s32 advance_tiled_spark_frame(Battle3CBEB0Object4* self, s32 index)
{
    if (self->unkb0 == 0)
    {
        return 0;
    }

    s32 cursor = self->unk44;
    s64* words = self->unk1c->unk08->unk00;
    u64 mask = 1UL << (cursor & 63);
    s32 word_index = cursor >> 6;
    u64 active_word = words[word_index];
    s32 frame_count = self->unkb0->unk00;
    s32 loop_mode = self->unkb0->unk03;
    float frame_seconds = 1.0f / 60.0f;
    vu0_set_grid_frame_delta(g_frame_seconds);

    u64 is_active = active_word & mask;

    mask <<= 1;

    if (mask == 0)
    {
        mask = 1;
        active_word = words[word_index++];
    }

    if (is_active == 0)
    {
        return 0;
    }

    Battle3CBEB0Motion* motion = (Battle3CBEB0Motion*)(Battle3CBEB0Object2Basee0*)(Battle3CBEB0Object2*)&self->unk14->unk00[index];
    Battle3CBEB0Frame* frame = &motion->unk20;

    frame->unk08 -= g_frame_seconds;
    s32 frame_index = frame->unk04;
    vu0_load_bounds_vf1_vf2(&motion->unk00, &motion->unk10);

    while (frame->unk08 <= 0.0f)
    {
        frame_index += frame->unk00 != 0 ? -1 : 1;

        if (frame_index >= frame_count)
        {
            switch (loop_mode)
            {
            case 0:
                frame_index = 0;
                break;
            case 1:
                frame->unk00 = 1;
                frame_index--;
                break;
            case 2:
                frame_index--;
                break;
            }

            frame->unk0c++;
        }
        else if (frame_index < 0)
        {
            frame->unk00 = 0;
            frame_index = 0;
            frame->unk0c++;
        }

        frame->unk04 = frame_index;
        frame->unk08 += frame_seconds * self->unkb4->unk0c[frame_index].unk00;
    }

    ee_prefetch(&self->unk14->unk00[cursor]);
    vu0_advance_grid_frame_vector();
    vu0_store_grid_frame_vector(&motion->unk00);

    return frame_index;
}

/**
 * @brief Tell that the tiled spark grid is built again every frame.
 * @param grid Grid.
 * @return Always one.
 */
s32 func_003C7B50(void* grid)
{
    return 1;
}

/**
 * @brief Return the bits of the features that the cells of the tiled spark grid have.
 * @param grid Grid.
 * @return Always three.
 */
s32 func_003C7B60(void* grid)
{
    return 3;
}

struct Battle3CC0B0Actor
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x630];
    float unk698;
};

struct Battle3CC0B0Part
{
    u8 unk00[0x10];
    FieldVec4A position;
    FieldVec4A color;
    u8 unk30[0x10];

    /**
     * @brief Return the position.
     * @return The vector itself.
     */
    FieldVec4A& get_position()
    {
        return position;
    }

    /**
     * @brief Return the colour.
     * @return The vector itself.
     */
    FieldVec4A& get_color()
    {
        return color;
    }
};

struct Battle3CC0B0Cell
{
    u8 unk00[0x10];
    FieldVec4A position;
    FieldVec4A color;
    float unk30;
    float unk34;
    s8 unk38;
    u8 unk39[0x7];
    Battle3CC0B0Actor* unk40;
    u8 unk44[0xC];
    FieldVec4A unk50;
    FieldVec4A unk60;
    FieldVec4A unk70;
    FieldVec4A unk80;
    FieldVec4A unk90;
    FieldVec4A unka0;
    float unkb0;
    float unkb4;
    u8 unkb8[0x8];
    float unkc0;
    float unkc4;
    u8 unkc8[0x4];
    void* unkcc;
    s32 unkd0;
    s32 unkd4;
    u8 unkd8;
    bool unkd9;
    bool unkda;
    bool unkdb;
    u8 unkdc[0x34];

    /**
     * @brief Return the position.
     * @return The vector itself.
     */
    FieldVec4A& get_position()
    {
        return position;
    }

    /**
     * @brief Return the colour.
     * @return The vector itself.
     */
    FieldVec4A& get_color()
    {
        return color;
    }

    /**
     * @brief Return the point the cell moves around.
     * @return The vector itself.
     */
    FieldVec4A& get_center()
    {
        return unk50;
    }

    /**
     * @brief Return the speed, its change and its limit.
     * @return The vector itself.
     */
    FieldVec4A& get_speed()
    {
        return unk70;
    }

    /**
     * @brief Return the angle, its change and its limit.
     * @return The vector itself.
     */
    FieldVec4A& get_turn()
    {
        return unka0;
    }
};

struct Battle3CC0B0Grid
{
    u8 unk00[0xC];
    s32 count;
    s32 columns;
    Battle3CC0B0Cell* cells;
    u8 unk18[0x4];
    BattleSlotMask* slots;
    Battle3CC0B0Part* parts;
    u8 unk24[0xC];
    s32 unk30;
    u8 unk34[0x10];
    s32 unk44;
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
    u8 unk98[0x4];
    float unk9c;
    u8 unka0;
    u8 unka1;
    u8 unka2;
    u8 unka3;
    u8 unka4[0x5];
    u8 unka9;
    u8 unkaa;
};

struct Battle3CC0B0Object
{
    u8 unk00[0x20];
    FieldVec4A unk20;
};

/**
 * @brief Return the steps per second for a step length.
 * @param step Length of a step, or zero.
 * @return One divided by the length, or zero.
 */
static inline float get_rate(float step)
{
    if (step != 0.0f)
    {
        return 1.0f / step;
    }

    return 0.0f;
}

/**
 * @brief Return the height of an actor.
 * @param actor The actor.
 * @return Its height.
 */
static inline float get_height(const Battle3CC0B0Actor* actor)
{
    return actor->unk698;
}

/**
 * @brief Return a flag as a byte.
 * @param value The flag.
 * @return Its value.
 */
static inline u8 get_flag(const bool& value)
{
    return value;
}

/**
 * @brief Move all tiled sparks on: along a path with a speed limit, gravity and spin, or toward a point.
 *
 * Sparks that fly to an actor give it HP and MP when they arrive. The older points of a trail follow the newest
 * one.
 *
 * @param self Tiled spark grid.
 * @param model Model that draws the sparks.
 */
void update_tiled_sparks(Battle3CC0B0Grid* self, Battle3CC0B0Object* model)
{
    s32 index = 0;
    self->unk44 = index;
    s32 columns = self->columns;
    s32 count = self->count;
    float fade_step = 1.0f / columns;

    if (self->unkaa == 0)
    {
        float limit = self->unk88;
        bool limited;

        if (limit > 0.0f && self->unk30 != 2)
        {
            limited = true;
        }
        else
        {
            limited = false;
        }

        if (self->unka9 != 0)
        {
            FieldVec4A eye = ((Battle3CC0B0Object*)g_display_manager->current_display)->unk20;
            FieldVec4A center = model->unk20;
            float distance = vector_distance(&center, &eye);
            float scale = 0.00086956524f * distance;
            scale = ee_max(scale, 0.75f);
            self->unk9c = scale;
            scale = ee_min(scale, 3.0f);
            limit *= scale;
        }

        s32 kind = self->unk94;
        u8 spins = self->unka3;
        float fade = self->unk80;
        float fade_square = self->unk84;
        float gravity = self->unk8c;

        if (kind != 1)
        {
            float step;

            if (kind == 3)
            {
                step = self->unk90;
            }
            else if (kind == 2)
            {
                step = 60.0f * self->unk90;
            }
            else
            {
                step = 0.0f;
            }

            float rate = get_rate(step);

            Battle3CC0B0Cell* cell = &self->cells[index];

            while (index < count)
            {
                if (is_slot_used(self->slots, index))
                {
                    cell->unk38 = 1;
                    Battle3CC0B0Part* part = &self->parts[index * columns];

                    if (cell->unkd8 != 0)
                    {
                        float time = cell->unk30;

                        if (time < 0.0f)
                        {
                            index++;
                            cell++;
                            continue;
                        }

                        vu0_load_path_vf1_vf3_vf4_vf5(&cell->position, &cell->unk60, &cell->unk70, &cell->unk80);
                        float last = cell->unkb4;
                        s32 steps = rate * (time - last);
                        time = last;
                        cell->unkb4 = last + step * steps;
                        float phase = to_seconds(cell->unk34);
                        u8 turn_x;
                        u8 turn_y;
                        u8 turn_z;

                        if (spins)
                        {
                            turn_x = get_flag(cell->unkd9);
                            turn_y = get_flag(cell->unkda);
                            turn_z = get_flag(cell->unkdb);
                            vu0_load_spin_vf8_vf9_vf11(&cell->unka0, &self->unk60, &cell->unk90);
                        }

                        for (s32 i = 0; i < steps; i++)
                        {
                            time += step;
                            cell->unkc0 += cell->unkc4;
                            float seconds = to_seconds(time);
                            float square = seconds * seconds;
                            vu0_set_vf21_vf22(seconds, square);
                            vu0_battle_step119();
                            float length = ee_sqrt(vu0_get_vf2());

                            if (limited && length > limit)
                            {
                                vu0_set_vf22_b(limit);
                                length = limit;
                                vu0_mulx_xyz_vf6_vf3_vf22x();
                            }

                            vu0_add_xyz_vf2_vf1_vf6();
                            cell->unkb0 = length;
                            FieldVec4A position;
                            vu0_store_decoded_quaternion_second(&position);

                            if (spins)
                            {
                                vu0_set_vf22_b(seconds + phase);
                                vu0_mulx_x_vf20_vf22_vf22x();
                                vu0_link_accumulate_vf11();
                                vu0_maddax_xyz_acc_vf8_vf22x_maddx_xyz_vf10_vf9_vf20x();
                                FieldVec4A angle;
                                vu0_particle_store_angle(&angle);

                                if (turn_x)
                                {
                                    FieldVec4A direction;
                                    func_004E6CF0(angle.x, &direction);
                                    float length = ee_sqrt(position.y * position.y + position.z * position.z);
                                    position.z = direction.z * length;
                                    position.y = direction.w * length;
                                }

                                if (turn_y)
                                {
                                    FieldVec4A direction;
                                    func_004E6CF0(angle.y, &direction);
                                    float length = ee_sqrt(position.x * position.x + position.z * position.z);
                                    position.x = direction.z * length;
                                    position.z = direction.w * length;
                                }

                                if (turn_z)
                                {
                                    FieldVec4A direction;
                                    func_004E6CF0(angle.z, &direction);
                                    float length = ee_sqrt(position.x * position.x + position.y * position.y);
                                    position.y = direction.z * length;
                                    position.x = direction.w * length;
                                }
                            }

                            position.y += square * gravity;
                            FieldVec4A color;

                            if (time >= 0.0f)
                            {
                                color = cell->color;
                            }
                            else
                            {
                                color.x = 255.0f;
                                color.y = 255.0f;
                                color.z = 255.0f;
                                color.w = 255.0f;
                            }

                            float alpha = color.w + (fade * seconds + fade_square * square);
                            alpha = ee_max(alpha, 0.0f);
                            alpha = ee_min(alpha, 255.0f);
                            color.w = alpha;
                            part->get_color() = color;

                            if (self->unka1)
                            {
                                float weight = columns - 1;

                                for (s32 j = columns - 1; j > 0; j--)
                                {
                                    part[j].get_position() = part[j - 1].get_position();
                                    FieldVec4A color = part->color;
                                    color.w *= fade_step * weight;
                                    FieldVec4A* target = &part[columns - j].color;
                                    *target = color;
                                    weight -= 1.0f;
                                }
                            }
                            else
                            {
                                for (s32 j = columns - 1; j > 0; j--)
                                {
                                    part[j].position = part[j - 1].position;
                                    part[j].color = part->color;
                                }
                            }

                            part->position = position;
                        }
                    }
                    else
                    {
                        start_tiled_spark_trail((Battle3CCF20Grid*)self, index);
                    }
                }
                else
                {
                    cell->unk38 = 0;
                }

                index++;
                cell++;
            }
        }
        else
        {
            Battle3CC0B0Cell* cell = &self->cells[index];

            while (index < count)
            {
                if (is_slot_used(self->slots, index))
                {
                    cell->unk38 = 1;
                    Battle3CC0B0Part* part = &self->parts[index * columns];

                    if (cell->unkd8 != 0)
                    {
                        float time = cell->unk30;

                        if (time < 0.0f)
                        {
                            index++;
                            cell++;
                            continue;
                        }

                        vu0_load_path_vf1_vf3_vf4_vf5(&cell->position, &cell->unk60, &cell->unk70, &cell->unk80);
                        float seconds = to_seconds(time);
                        float square = seconds * seconds;
                        vu0_set_vf21_vf22(seconds, square);
                        vu0_battle_step119();
                        float length = ee_sqrt(vu0_get_vf2());

                        if (limited && length > limit)
                        {
                            vu0_set_vf22_b(limit);
                            vu0_mulx_xyz_vf6_vf3_vf22x();
                            length = limit;
                        }

                        vu0_add_xyz_vf2_vf1_vf6();
                        cell->unkb0 = length;
                        FieldVec4A position;
                        vu0_store_decoded_quaternion_second(&position);
                        position.y += square * gravity;
                        FieldVec4A color;

                        if (time >= 0.0f)
                        {
                            color = cell->color;
                        }
                        else
                        {
                            color.x = 255.0f;
                            color.y = 255.0f;
                            color.z = 255.0f;
                            color.w = 255.0f;
                        }

                        float alpha = color.w + (fade * seconds + fade_square * square);
                        alpha = ee_max(alpha, 0.0f);
                        alpha = ee_min(alpha, 255.0f);
                        color.w = alpha;
                        part->get_color() = color;
                        part->get_position() = position;
                        FieldVec4A direction;
                        FieldVec4A* out = &direction;
                        const FieldVec4A* from = &position;
                        const FieldVec4A* to = &cell->position;
                        vu0_store_difference_vf2(from, to, out);
                        func_004EA000(&direction);
                        vu0_load_scaled_vf2(self->unk90, &direction);
                        s32 i = 1;
                        const FieldVec4A* source = &part->color;

                        for (; i < columns; i++)
                        {
                            vu0_store_advanced_vf1(&part[i].position);
                            FieldVec4A color = *source;

                            if (self->unka1)
                            {
                                color.w *= fade_step * (columns - i);
                            }

                            Battle3CC0B0Part* target = &part[i];
                            target->color = color;
                        }
                    }
                    else
                    {
                        start_tiled_spark_trail((Battle3CCF20Grid*)self, index);
                    }
                }
                else
                {
                    cell->unk38 = 0;
                }

                index++;
                cell++;
            }
        }
    }
    else
    {
        s32 kind = self->unk94;
        float step;

        if (kind == 3)
        {
            step = self->unk90;
        }
        else if (kind == 2)
        {
            step = 60.0f * self->unk90;
        }
        else
        {
            step = 0.0f;
        }

        float rate = get_rate(step);

        float near_distance = self->unk80;
        float far_distance = self->unk84;
        float distance_scale = 1.0f / (far_distance - near_distance);
        Battle3CC0B0Cell* cell = &self->cells[index];

        while (index < count)
        {
            if (is_slot_used(self->slots, index))
            {
                cell->unk38 = 1;
                Battle3CC0B0Part* part = &self->parts[index * columns];

                if (cell->unkd8 == 0)
                {
                    start_tiled_spark_trail((Battle3CCF20Grid*)self, index);
                }

                float time = cell->unk30;

                if (time < 0.0f)
                {
                    index++;
                    cell++;
                    continue;
                }

                float last = cell->unkb4;
                s32 steps = rate * (time - last);
                cell->unkb4 = last + step * steps;
                vu0_load_vf1(&cell->unk60);
                vu0_particle_load_force(&cell->position);

                if (cell->unk40 != 0)
                {
                    cell->unk50 = cell->unk40->unk60;
                    cell->unk50.y -= 0.5f * get_height(cell->unk40);
                }

                FieldVec4A center = cell->get_center();
                FieldVec4A speed = cell->get_speed();
                FieldVec4A turn = cell->get_turn();
                float inverse = 1.0f / steps;
                float speed_now = speed.x;
                float speed_step = speed.y * inverse;
                float speed_limit = speed.z;
                vu0_set_vf2(speed_now);
                float turn_now = turn.x;
                float turn_step = turn.y * inverse;
                float turn_limit = turn.z;

                for (s32 i = 0; i < steps; i++)
                {
                    FieldVec4A position;
                    FieldVec4A direction;
                    vu0_store_advanced_vf10(&position);
                    vu0_store_grid_frame_vector(&direction);
                    turn_direction_toward(&position, &center, (Battle3ADD30Object*)&direction, turn_now, 0);
                    vu0_load_vf1(&direction);
                    FieldVec4A color = cell->get_color();
                    float distance = vector_distance(&position, &center);

                    if (distance <= near_distance)
                    {
                        color.w = 0.0f;
                        void* actor = cell->unkcc;

                        if (actor != 0 && !battle_actor_is_down((BattleActor*)actor) && !is_out_of_battle((const BattleObjectB84*)actor))
                        {
                            if (cell->unkd0 < 0x989680)
                            {
                                lose_hp((BattleActor*)actor, cell->unkd0, 1);
                            }

                            if (cell->unkd4 < 0x989680)
                            {
                                lose_mp((BattleActor*)actor, cell->unkd4, 1);
                            }
                        }
                    }
                    else if (distance < far_distance)
                    {
                        color.w *= distance_scale * (distance - near_distance);
                    }

                    part->color = color;

                    if (self->unka1)
                    {
                        float weight = columns - 1;

                        for (s32 j = columns - 1; j > 0; j--)
                        {
                            part[j].get_position() = part[j - 1].get_position();
                            FieldVec4A color = part->color;
                            color.w *= fade_step * weight;
                            FieldVec4A* target = &part[columns - j].color;
                            *target = color;
                            weight -= 1.0f;
                        }
                    }
                    else
                    {
                        for (s32 j = columns - 1; j > 0; j--)
                        {
                            part[j].position = part[j - 1].position;
                            part[j].color = part->color;
                        }
                    }

                    cell->get_position() = position;
                    part->get_position() = position;
                    turn_now += turn_step;
                    turn_now = ee_min(turn_now, turn_limit);
                    speed_now += speed_step;
                    speed_now = ee_min(speed_now, speed_limit);
                    vu0_set_vf2(speed_now);
                }

                speed.x = speed_now;
                cell->unk70 = speed;
                turn.x = turn_now;
                cell->unka0 = turn;
                vu0_store_grid_frame_vector(&cell->unk60);
            }
            else
            {
                cell->unk38 = 0;
            }

            index++;
            cell++;
        }
    }
}

struct Battle3CCF20Part
{
    u8 unk00[0x10];
    FieldVec4A position;
    FieldVec4A color;
    u8 unk30[0x10];
};
struct Battle3CCF20Cell
{
    u8 unk00[0x10];
    FieldVec4A position;
    FieldVec4A color;
    float unk30;
    float unk34;
    u8 unk38[0x28];
    FieldVec4A unk60;
    FieldVec4A unk70;
    FieldVec4A unk80;
    FieldVec4A unk90;
    FieldVec4A unka0;
    u8 unkb0[0x28];
    u8 unkd8;
    bool unkd9;
    bool unkda;
    bool unkdb;
    u8 unkdc[0x34];
};
struct Battle3CCF20Grid
{
    u8 unk00[0x10];
    s32 columns;
    Battle3CCF20Cell* cells;
    u8 unk18[8];
    Battle3CCF20Part* parts;
    u8 unk24[0xC];
    s32 unk30;
    u8 unk34[0x1C];
    FieldVec4A unk50;
    FieldVec4A unk60;
    FieldVec4A unk70;
    float unk80;
    float unk84;
    float unk88;
    float unk8c;
    float unk90;
    s32 unk94;
    u8 unk98[9];
    u8 unka1;
    u8 unka2;
    u8 unka3;
    bool unka4;
    bool unka5;
    bool unka6;
    u8 unka7;
};

/**
 * @brief Pick the spin of a new tiled spark and place all points of its trail.
 * @param self Tiled spark grid.
 * @param index Index of the spark.
 */
void start_tiled_spark_trail(Battle3CCF20Grid* self, s32 index)
{
    s32 columns = self->columns;
    Battle3CCF20Cell* cell = &self->cells[index];
    Battle3CCF20Part* part = &self->parts[index * columns];
    Battle3CCF20Part* first = part;
    cell->unkd8 = 1;
    u8 spins = self->unka3;
    bool turn_x;
    bool turn_y;
    bool turn_z;

    if (spins)
    {
        turn_x = self->unka4;
        turn_y = self->unka5;
        turn_z = self->unka6;
        vu0_load_spin_vf7_vf8_vf9(&self->unk70, &self->unk50, &self->unk60);

        if (self->unka7)
        {
            vu0_set_vf22_b(battle_random_fraction());
            vu0_mulaw_xyz_acc_vf8_one_maddx_xyz_vf8_vf7_vf22x();
            FieldVec4A spin;
            vu0_store_vf8(&spin);

            if (spin.x != 0.0f)
            {
                turn_x = true;
            }
            else
            {
                turn_x = false;
            }

            if (spin.y != 0.0f)
            {
                turn_y = true;
            }
            else
            {
                turn_y = false;
            }

            if (spin.z != 0.0f)
            {
                turn_z = true;
            }
            else
            {
                turn_z = false;
            }
        }

        vu0_store_vf8(&cell->unka0);
        cell->unkd9 = turn_x;
        cell->unkda = turn_y;
        cell->unkdb = turn_z;
    }

    float step;

    if (self->unk94 == 3)
    {
        step = -self->unk90;
    }
    else if (self->unk94 == 2)
    {
        step = -(60.0f * self->unk90);
    }
    else
    {
        step = 0.0f;
    }

    float time = 0.0f;
    vu0_load_path_vf3_vf4_vf5(&cell->unk60, &cell->unk70, &cell->unk80);
    float fade_step = 1.0f / columns;
    float phase;
    float gravity;
    float limit;
    float width = self->unk80;
    float height = self->unk84;
    limit = self->unk88;
    gravity = self->unk8c;
    phase = to_seconds(cell->unk34);
    u8 fades = self->unka1;
    bool limited;

    if (limit > 0.0f && self->unk30 != 2)
    {
        limited = true;
    }
    else
    {
        limited = false;
    }

    s32 count;

    if (self->unka2 != 0 && self->unk94 != 1)
    {
        count = columns;
    }
    else
    {
        count = 1;
    }

    for (s32 i = 0; i < count; i++)
    {
        float seconds = 0.016666668f * time;
        float square = seconds * seconds;
        vu0_set_vf21_vf22(seconds, square);
        vu0_path_offset_vf6(&cell->position);

        if (limited)
        {
            vu0_mul_xyz_vf4_vf6_vf6_addz_y_vf4_vf4_vf4z_addy_x_vf4_vf4_vf4y();

            if (ee_sqrt(vu0_get_vf4()) > limit)
            {
                vu0_set_vf22_b(limit);
                vu0_mulx_xyz_vf6_vf3_vf22x();
            }
        }

        vu0_add_xyz_vf1_vf1_vf6();
        FieldVec4A position;
        vu0_store_grid_frame_vector(&position);

        if (spins)
        {
            vu0_set_vf22_b(seconds + phase);
            vu0_spin_angle_vf10(&cell->unk90);
            FieldVec4A angle;
            vu0_particle_store_angle(&angle);

            if (turn_x)
            {
                FieldVec4A direction;
                func_004E6CF0(angle.x, &direction);
                float length = ee_sqrt(position.y * position.y + position.z * position.z);
                position.z = direction.z * length;
                position.y = direction.w * length;
            }

            if (turn_y)
            {
                FieldVec4A direction;
                func_004E6CF0(angle.y, &direction);
                float length = ee_sqrt(position.x * position.x + position.z * position.z);
                position.x = direction.z * length;
                position.z = direction.w * length;
            }

            if (turn_z)
            {
                FieldVec4A direction;
                func_004E6CF0(angle.z, &direction);
                float length = ee_sqrt(position.x * position.x + position.y * position.y);
                position.y = direction.z * length;
                position.x = direction.w * length;
            }
        }

        position.y += square * gravity;

        if (i == 0)
        {
            FieldVec4A color;

            if (cell->unk30 >= 0.0f)
            {
                color = cell->color;
            }
            else
            {
                color.x = 255.0f;
                color.y = 255.0f;
                color.z = 255.0f;
                color.w = 255.0f;
            }

            part->color = color;
        }
        else
        {
            part++;
            FieldVec4A color = first->color;

            if (fades)
            {
                color.w *= fade_step * (columns - i);
            }

            part->color = color;
        }

        part->position = position;
        time += step;
    }

    if (self->unka2 == 0)
    {
        FieldVec4A position = part->position;

        if (fades)
        {
            for (s32 i = columns - 1; i > 0; i--)
            {
                part++;
                part->position = position;
                FieldVec4A color = first->color;
                color.w *= fade_step * i;
                part->color = color;
            }
        }
        else
        {
            for (s32 i = columns - 1; i > 0; i--)
            {
                part++;
                part->position = position;
                part->color = first->color;
            }
        }
    }
    else if (self->unk94 == 1)
    {
        FieldVec4A* start = &part->position;
        const FieldVec4A* direction = &cell->unk60;
        vu0_begin_walk_vf1_vf2(self->unk90, direction, start);
        s32 i = 1;
        const FieldVec4A* source = &first->color;

        for (; i < columns; i++)
        {
            part++;
            vu0_walk_back_vf1_vf2(&part->position);
            FieldVec4A color = *source;

            if (fades)
            {
                color.w *= fade_step * (columns - i);
            }

            part->color = color;
        }
    }
}

struct Battle3CD610Object2
{
    u8 unk00[0xC];
    s32 unk0c;
    u8 unk10[0x4];
    s32 unk14;
    u8 unk18[0x4];
    BattleSlotMask* unk1c;
};

struct Battle3CD610Object
{
    u8 unk00[0x10];
    u8 unk10[32];
    float unk30;
    float unk34;
    u8 unk38[0x28];
    u8 unk60[16];
    u8 unk70[16];
    FieldVec4A unk80;
    u8 unk90[0x20];
    float unkb0;
    float unkb4;
};

struct Battle3CD610Object3
{
    FieldVec4A unk00;
};

/**
 * @brief Let all tiled sparks go on from where they are with a new motion.
 * @param self Tiled spark grid.
 * @param speed Speed on the three axes.
 * @param acceleration Acceleration on the three axes.
 * @param spread Part of the speed that is random, or zero.
 */
void set_tiled_spark_motion(Battle3CD610Object2* self, s32 speed, Battle3CD610Object3* acceleration, float spread)
{
    s32 is_random = spread != 0.0f;
    s32 index = 0;

    while (index < self->unk0c)
    {
        if (is_slot_used(self->unk1c, index))
        {
            Battle3CD610Object* cell = (Battle3CD610Object*)(self->unk14 + index * 0x110);
            vu0_load_point_scale_direction(cell->unk10, cell->unk60, cell->unkb0);
            vu0_mulaw_xyz_acc_vf1_one_maddx_xyz_vf1_vf2_vf3x();
            vu0_store_grid_frame_vector(cell->unk10);
            vu0_load_vf1((void*)speed);

            if (is_random != 0)
            {
                float x = battle_random_fraction();
                float y = battle_random_fraction();
                float z = battle_random_fraction();
                vu0_set_vf3_vf4_vf5_vf2(x, y, z, spread);
                vu0_battle_step68();
            }

            vu0_store_grid_frame_vector(cell->unk70);
            cell->unk80 = acceleration->unk00;
            cell->unkb0 = 0.0f;
            cell->unkb4 = 0.0f;
            cell->unk34 = cell->unk30;
            cell->unk30 = 0.0f;
        }

        index++;
    }
}

struct Battle3CD880Object
{
    u8 unk00[0xC];
    s32 unk0c;
    u8 unk10[0x4];
    s32 unk14;
    u8 unk18[0x4];
    Battle3CD880Object2* unk1c;
};

struct Battle3CD880Object2
{
    u8 unk00[0x8];
    Battle3CD880Object3* unk08;
};

struct Battle3CD880Object3
{
    u64 unk00[1];
};

/**
 * @brief Bend the direction of all tiled sparks by a vector.
 * @param self Tiled spark grid.
 * @param bend Vector to add to each direction.
 */
void bend_tiled_sparks(Battle3CD880Object* self, void* bend)
{
    FieldVec4A squares;
    vu0_load_vf2(bend);
    s32 index = 0;

    while (index < self->unk0c)
    {
        if (is_slot_used((BattleSlotMask*)self->unk1c, index))
        {
            s32 cell_address = self->unk14 + index * 0x110;
            FieldVec4A* square_output = &squares;
            vu0_load_vf1((void*)(cell_address + 0x60));
            vu0_move_cell();
            vu0_mul_xyz_vf3_vf1_vf1();
            vu0_particle_store_spin_offset(square_output);
            vu0_set_vf3(ee_rsqrt(1.0f, squares.z + (squares.x + squares.y)));
            vu0_mulx_xyz_vf1_vf1_vf3x();
            vu0_store_grid_frame_vector((void*)(cell_address + 0x60));
        }

        index++;
    }
}

struct Battle3CD950Object2
{
    u8 unk00[0x10];
    s32 unk10;
    s32 unk14;
    u8 unk18[0x8];
    s32 unk20;
    u8 unk24[0x86];
    u8 unkaa;
};

struct Battle3CD950Object
{
    u8 unk00[0x10];
    u8 unk10[200];
    u8 unkd8;
};

/**
 * @brief Get the position of a tiled spark.
 * @param self Tiled spark grid.
 * @param index Index of the spark.
 * @return Address of the position.
 */
s32 get_tiled_spark_position(Battle3CD950Object2* self, s32 index)
{
    Battle3CD950Object* cell = (Battle3CD950Object*)(self->unk14 + index * 0x110);

    if (self->unkaa == 0 && cell->unkd8 != 0)
    {
        return self->unk20 + ((index * self->unk10) << 6) + 0x10;
    }

    return (s32)cell->unk10;
}

struct Battle3CD9B0Object
{
    u8 unk00[0x2C];
    float unk2c;
    u8 unk30[0xA8];
    u8 unkd8;
};

struct Battle3CD9B0Object2
{
    u8 unk00[0x2C];
    float unk2c;
};

/**
 * @brief Get the opacity of a tiled spark.
 * @param self Tiled spark grid.
 * @param index Index of the spark.
 * @return Opacity, 1 for full.
 */
float get_tiled_spark_opacity(Battle3CD950Object2* self, s32 index)
{
    Battle3CD9B0Object* cell = (Battle3CD9B0Object*)(self->unk14 + index * 0x110);

    if (cell->unkd8 != 0)
    {
        Battle3CD9B0Object2* trail_point = (Battle3CD9B0Object2*)(self->unk20 + ((index * self->unk10) << 6));
        return 0.0078125f * trail_point->unk2c;
    }

    return 0.0078125f * cell->unk2c;
}

/**
 * @brief Set the size of the spark grid and allocate its cells and rows.
 * @param self Grid to resize.
 * @param cell_count Number of cells.
 * @param columns Number of columns.
 */
void resize_spark_grid(BattlePool<BattlePoolCell3D64E0>* self, s32 cell_count, s32 columns)
{
    resize_pool_full_rows(self, cell_count, columns, D_3EA848, 809, 817, 820, 836);
}

/**
 * @brief Tell that the spark grid is built again every frame.
 * @param grid Grid.
 * @return Always one.
 */
s32 func_003C9970(void* grid)
{
    return 1;
}

/**
 * @brief Return the bits of the features that the cells of the spark grid have.
 * @param grid Grid.
 * @return Always three.
 */
s32 func_003C9980(void* grid)
{
    return 3;
}

struct Battle3CDED0Actor
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x630];
    float unk698;
};

struct Battle3CDED0Part
{
    u8 unk00[0x10];
    FieldVec4A position;
    FieldVec4A color;
    u8 unk30[0x10];

    /**
     * @brief Return the position.
     * @return The vector itself.
     */
    FieldVec4A& get_position()
    {
        return position;
    }

    /**
     * @brief Return the colour.
     * @return The vector itself.
     */
    FieldVec4A& get_color()
    {
        return color;
    }
};

struct Battle3CDED0Cell
{
    u8 unk00[0x10];
    FieldVec4A position;
    FieldVec4A color;
    float unk30;
    float unk34;
    s8 unk38;
    u8 unk39[0x7];
    Battle3CDED0Actor* unk40;
    u8 unk44[0xC];
    FieldVec4A unk50;
    FieldVec4A unk60;
    FieldVec4A unk70;
    FieldVec4A unk80;
    FieldVec4A unk90;
    FieldVec4A unka0;
    float unkb0;
    float unkb4;
    u8 unkb8[0x8];
    float unkc0;
    float unkc4;
    u8 unkc8[0x4];
    void* unkcc;
    s32 unkd0;
    s32 unkd4;
    u8 unkd8;
    bool unkd9;
    bool unkda;
    bool unkdb;
    u8 unkdc[0x4];

    /**
     * @brief Return the position.
     * @return The vector itself.
     */
    FieldVec4A& get_position()
    {
        return position;
    }

    /**
     * @brief Return the colour.
     * @return The vector itself.
     */
    FieldVec4A& get_color()
    {
        return color;
    }

    /**
     * @brief Return the point the cell moves around.
     * @return The vector itself.
     */
    FieldVec4A& get_center()
    {
        return unk50;
    }

    /**
     * @brief Return the speed, its change and its limit.
     * @return The vector itself.
     */
    FieldVec4A& get_speed()
    {
        return unk70;
    }

    /**
     * @brief Return the angle, its change and its limit.
     * @return The vector itself.
     */
    FieldVec4A& get_turn()
    {
        return unka0;
    }
};

struct Battle3CDED0Grid
{
    u8 unk00[0xC];
    s32 count;
    s32 columns;
    Battle3CDED0Cell* cells;
    u8 unk18[0x4];
    BattleSlotMask* slots;
    Battle3CDED0Part* parts;
    u8 unk24[0xC];
    s32 unk30;
    u8 unk34[0x10];
    s32 unk44;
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
    u8 unk98[0x4];
    float unk9c;
    u8 unka0;
    u8 unka1;
    u8 unka2;
    u8 unka3;
    u8 unka4[0x5];
    u8 unka9;
    u8 unkaa;
};

struct Battle3CDED0Object
{
    u8 unk00[0x20];
    FieldVec4A unk20;
};

/**
 * @brief Return the height of an actor.
 * @param actor The actor.
 * @return Its height.
 */
static inline float get_height(const Battle3CDED0Actor* actor)
{
    return actor->unk698;
}

/**
 * @brief Move all sparks on: along a path with a speed limit, gravity and spin, or toward a point.
 *
 * Sparks that fly to an actor give it HP and MP when they arrive. The older points of a trail follow the newest
 * one.
 *
 * @param self Spark grid.
 * @param model Model that draws the sparks.
 */
void update_sparks(Battle3CDED0Grid* self, Battle3CDED0Object* model)
{
    s32 index = 0;
    self->unk44 = index;
    s32 columns = self->columns;
    s32 count = self->count;
    float fade_step = 1.0f / columns;

    if (self->unkaa == 0)
    {
        float limit = self->unk88;
        bool limited;

        if (limit > 0.0f && self->unk30 != 2)
        {
            limited = true;
        }
        else
        {
            limited = false;
        }

        if (self->unka9 != 0)
        {
            FieldVec4A eye = ((Battle3CDED0Object*)g_display_manager->current_display)->unk20;
            FieldVec4A center = model->unk20;
            float distance = vector_distance(&center, &eye);
            float scale = 0.00086956524f * distance;
            scale = ee_max(scale, 0.75f);
            self->unk9c = scale;
            scale = ee_min(scale, 3.0f);
            limit *= scale;
        }

        s32 kind = self->unk94;
        u8 spins = self->unka3;
        float fade = self->unk80;
        float fade_square = self->unk84;
        float gravity = self->unk8c;

        if (kind != 1)
        {
            float step;

            if (kind == 3)
            {
                step = self->unk90;
            }
            else if (kind == 2)
            {
                step = 60.0f * self->unk90;
            }
            else
            {
                step = 0.0f;
            }

            float rate = get_rate(step);

            Battle3CDED0Cell* cell = &self->cells[index];

            while (index < count)
            {
                if (is_slot_used(self->slots, index))
                {
                    cell->unk38 = 1;
                    Battle3CDED0Part* part = &self->parts[index * columns];

                    if (cell->unkd8 != 0)
                    {
                        float time = cell->unk30;

                        if (time < 0.0f)
                        {
                            index++;
                            cell++;
                            continue;
                        }

                        vu0_load_path_vf1_vf3_vf4_vf5(&cell->position, &cell->unk60, &cell->unk70, &cell->unk80);
                        float last = cell->unkb4;
                        s32 steps = rate * (time - last);
                        time = last;
                        cell->unkb4 = last + step * steps;
                        float phase = to_seconds(cell->unk34);
                        u8 turn_x;
                        u8 turn_y;
                        u8 turn_z;

                        if (spins)
                        {
                            turn_x = get_flag(cell->unkd9);
                            turn_y = get_flag(cell->unkda);
                            turn_z = get_flag(cell->unkdb);
                            vu0_load_spin_vf8_vf9_vf11(&cell->unka0, &self->unk60, &cell->unk90);
                        }

                        for (s32 i = 0; i < steps; i++)
                        {
                            time += step;
                            cell->unkc0 += cell->unkc4;
                            float seconds = to_seconds(time);
                            float square = seconds * seconds;
                            vu0_set_vf21_vf22(seconds, square);
                            vu0_battle_step119();
                            float length = ee_sqrt(vu0_get_vf2());

                            if (limited && length > limit)
                            {
                                vu0_set_vf22_b(limit);
                                length = limit;
                                vu0_mulx_xyz_vf6_vf3_vf22x();
                            }

                            vu0_add_xyz_vf2_vf1_vf6();
                            cell->unkb0 = length;
                            FieldVec4A position;
                            vu0_store_decoded_quaternion_second(&position);

                            if (spins)
                            {
                                vu0_set_vf22_b(seconds + phase);
                                vu0_mulx_x_vf20_vf22_vf22x();
                                vu0_link_accumulate_vf11();
                                vu0_maddax_xyz_acc_vf8_vf22x_maddx_xyz_vf10_vf9_vf20x();
                                FieldVec4A angle;
                                vu0_particle_store_angle(&angle);

                                if (turn_x)
                                {
                                    FieldVec4A direction;
                                    func_004E6CF0(angle.x, &direction);
                                    float length = ee_sqrt(position.y * position.y + position.z * position.z);
                                    position.z = direction.z * length;
                                    position.y = direction.w * length;
                                }

                                if (turn_y)
                                {
                                    FieldVec4A direction;
                                    func_004E6CF0(angle.y, &direction);
                                    float length = ee_sqrt(position.x * position.x + position.z * position.z);
                                    position.x = direction.z * length;
                                    position.z = direction.w * length;
                                }

                                if (turn_z)
                                {
                                    FieldVec4A direction;
                                    func_004E6CF0(angle.z, &direction);
                                    float length = ee_sqrt(position.x * position.x + position.y * position.y);
                                    position.y = direction.z * length;
                                    position.x = direction.w * length;
                                }
                            }

                            position.y += square * gravity;
                            FieldVec4A color;

                            if (time >= 0.0f)
                            {
                                color = cell->color;
                            }
                            else
                            {
                                color.x = 255.0f;
                                color.y = 255.0f;
                                color.z = 255.0f;
                                color.w = 255.0f;
                            }

                            float alpha = color.w + (fade * seconds + fade_square * square);
                            alpha = ee_max(alpha, 0.0f);
                            alpha = ee_min(alpha, 255.0f);
                            color.w = alpha;
                            part->get_color() = color;

                            if (self->unka1)
                            {
                                float weight = columns - 1;

                                for (s32 j = columns - 1; j > 0; j--)
                                {
                                    part[j].get_position() = part[j - 1].get_position();
                                    FieldVec4A color = part->color;
                                    color.w *= fade_step * weight;
                                    FieldVec4A* target = &part[columns - j].color;
                                    *target = color;
                                    weight -= 1.0f;
                                }
                            }
                            else
                            {
                                for (s32 j = columns - 1; j > 0; j--)
                                {
                                    part[j].position = part[j - 1].position;
                                    part[j].color = part->color;
                                }
                            }

                            part->position = position;
                        }
                    }
                    else
                    {
                        start_spark_trail((Battle3CED40Grid*)self, index);
                    }
                }
                else
                {
                    cell->unk38 = 0;
                }

                index++;
                cell++;
            }
        }
        else
        {
            Battle3CDED0Cell* cell = &self->cells[index];

            while (index < count)
            {
                if (is_slot_used(self->slots, index))
                {
                    cell->unk38 = 1;
                    Battle3CDED0Part* part = &self->parts[index * columns];

                    if (cell->unkd8 != 0)
                    {
                        float time = cell->unk30;

                        if (time < 0.0f)
                        {
                            index++;
                            cell++;
                            continue;
                        }

                        vu0_load_path_vf1_vf3_vf4_vf5(&cell->position, &cell->unk60, &cell->unk70, &cell->unk80);
                        float seconds = to_seconds(time);
                        float square = seconds * seconds;
                        vu0_set_vf21_vf22(seconds, square);
                        vu0_battle_step119();
                        float length = ee_sqrt(vu0_get_vf2());

                        if (limited && length > limit)
                        {
                            vu0_set_vf22_b(limit);
                            vu0_mulx_xyz_vf6_vf3_vf22x();
                            length = limit;
                        }

                        vu0_add_xyz_vf2_vf1_vf6();
                        cell->unkb0 = length;
                        FieldVec4A position;
                        vu0_store_decoded_quaternion_second(&position);
                        position.y += square * gravity;
                        FieldVec4A color;

                        if (time >= 0.0f)
                        {
                            color = cell->color;
                        }
                        else
                        {
                            color.x = 255.0f;
                            color.y = 255.0f;
                            color.z = 255.0f;
                            color.w = 255.0f;
                        }

                        float alpha = color.w + (fade * seconds + fade_square * square);
                        alpha = ee_max(alpha, 0.0f);
                        alpha = ee_min(alpha, 255.0f);
                        color.w = alpha;
                        part->get_color() = color;
                        part->get_position() = position;
                        FieldVec4A direction;
                        FieldVec4A* out = &direction;
                        const FieldVec4A* from = &position;
                        const FieldVec4A* to = &cell->position;
                        vu0_store_difference_vf2(from, to, out);
                        func_004EA000(&direction);
                        vu0_load_scaled_vf2(self->unk90, &direction);
                        s32 i = 1;
                        const FieldVec4A* source = &part->color;

                        for (; i < columns; i++)
                        {
                            vu0_store_advanced_vf1(&part[i].position);
                            FieldVec4A color = *source;

                            if (self->unka1)
                            {
                                color.w *= fade_step * (columns - i);
                            }

                            Battle3CDED0Part* target = &part[i];
                            target->color = color;
                        }
                    }
                    else
                    {
                        start_spark_trail((Battle3CED40Grid*)self, index);
                    }
                }
                else
                {
                    cell->unk38 = 0;
                }

                index++;
                cell++;
            }
        }
    }
    else
    {
        s32 kind = self->unk94;
        float step;

        if (kind == 3)
        {
            step = self->unk90;
        }
        else if (kind == 2)
        {
            step = 60.0f * self->unk90;
        }
        else
        {
            step = 0.0f;
        }

        float rate = get_rate(step);

        float near_distance = self->unk80;
        float far_distance = self->unk84;
        float distance_scale = 1.0f / (far_distance - near_distance);
        Battle3CDED0Cell* cell = &self->cells[index];

        while (index < count)
        {
            if (is_slot_used(self->slots, index))
            {
                cell->unk38 = 1;
                Battle3CDED0Part* part = &self->parts[index * columns];

                if (cell->unkd8 == 0)
                {
                    start_spark_trail((Battle3CED40Grid*)self, index);
                }

                float time = cell->unk30;

                if (time < 0.0f)
                {
                    index++;
                    cell++;
                    continue;
                }

                float last = cell->unkb4;
                s32 steps = rate * (time - last);
                cell->unkb4 = last + step * steps;
                vu0_load_vf1(&cell->unk60);
                vu0_particle_load_force(&cell->position);

                if (cell->unk40 != 0)
                {
                    cell->unk50 = cell->unk40->unk60;
                    cell->unk50.y -= 0.5f * get_height(cell->unk40);
                }

                FieldVec4A center = cell->get_center();
                FieldVec4A speed = cell->get_speed();
                FieldVec4A turn = cell->get_turn();
                float inverse = 1.0f / steps;
                float speed_now = speed.x;
                float speed_step = speed.y * inverse;
                float speed_limit = speed.z;
                vu0_set_vf2(speed_now);
                float turn_now = turn.x;
                float turn_step = turn.y * inverse;
                float turn_limit = turn.z;

                for (s32 i = 0; i < steps; i++)
                {
                    FieldVec4A position;
                    FieldVec4A direction;
                    vu0_store_advanced_vf10(&position);
                    vu0_store_grid_frame_vector(&direction);
                    turn_direction_toward(&position, &center, (Battle3ADD30Object*)&direction, turn_now, 0);
                    vu0_load_vf1(&direction);
                    FieldVec4A color = cell->get_color();
                    float distance = vector_distance(&position, &center);

                    if (distance <= near_distance)
                    {
                        color.w = 0.0f;
                        void* actor = cell->unkcc;

                        if (actor != 0 && !battle_actor_is_down((BattleActor*)actor) && !is_out_of_battle((const BattleObjectB84*)actor))
                        {
                            if (cell->unkd0 < 0x989680)
                            {
                                lose_hp((BattleActor*)actor, cell->unkd0, 1);
                            }

                            if (cell->unkd4 < 0x989680)
                            {
                                lose_mp((BattleActor*)actor, cell->unkd4, 1);
                            }
                        }
                    }
                    else if (distance < far_distance)
                    {
                        color.w *= distance_scale * (distance - near_distance);
                    }

                    part->color = color;

                    if (self->unka1)
                    {
                        float weight = columns - 1;

                        for (s32 j = columns - 1; j > 0; j--)
                        {
                            part[j].get_position() = part[j - 1].get_position();
                            FieldVec4A color = part->color;
                            color.w *= fade_step * weight;
                            FieldVec4A* target = &part[columns - j].color;
                            *target = color;
                            weight -= 1.0f;
                        }
                    }
                    else
                    {
                        for (s32 j = columns - 1; j > 0; j--)
                        {
                            part[j].position = part[j - 1].position;
                            part[j].color = part->color;
                        }
                    }

                    cell->get_position() = position;
                    part->get_position() = position;
                    turn_now += turn_step;
                    turn_now = ee_min(turn_now, turn_limit);
                    speed_now += speed_step;
                    speed_now = ee_min(speed_now, speed_limit);
                    vu0_set_vf2(speed_now);
                }

                speed.x = speed_now;
                cell->unk70 = speed;
                turn.x = turn_now;
                cell->unka0 = turn;
                vu0_store_grid_frame_vector(&cell->unk60);
            }
            else
            {
                cell->unk38 = 0;
            }

            index++;
            cell++;
        }
    }
}

struct Battle3CED40Part
{
    u8 unk00[0x10];
    FieldVec4A position;
    FieldVec4A color;
    u8 unk30[0x10];
};
struct Battle3CED40Cell
{
    u8 unk00[0x10];
    FieldVec4A position;
    FieldVec4A color;
    float unk30;
    float unk34;
    u8 unk38[0x28];
    FieldVec4A unk60;
    FieldVec4A unk70;
    FieldVec4A unk80;
    FieldVec4A unk90;
    FieldVec4A unka0;
    u8 unkb0[0x28];
    u8 unkd8;
    bool unkd9;
    bool unkda;
    bool unkdb;
    u8 unkdc[0x4];
};
struct Battle3CED40Grid
{
    u8 unk00[0x10];
    s32 columns;
    Battle3CED40Cell* cells;
    u8 unk18[8];
    Battle3CED40Part* parts;
    u8 unk24[0xC];
    s32 unk30;
    u8 unk34[0x1C];
    FieldVec4A unk50;
    FieldVec4A unk60;
    FieldVec4A unk70;
    float unk80;
    float unk84;
    float unk88;
    float unk8c;
    float unk90;
    s32 unk94;
    u8 unk98[9];
    u8 unka1;
    u8 unka2;
    u8 unka3;
    bool unka4;
    bool unka5;
    bool unka6;
    u8 unka7;
};

/**
 * @brief Pick the spin of a new spark and place all points of its trail.
 * @param self Spark grid.
 * @param index Index of the spark.
 */
void start_spark_trail(Battle3CED40Grid* self, s32 index)
{
    s32 columns = self->columns;
    Battle3CED40Cell* cell = &self->cells[index];
    Battle3CED40Part* part = &self->parts[index * columns];
    Battle3CED40Part* first = part;
    cell->unkd8 = 1;
    u8 spins = self->unka3;
    bool turn_x;
    bool turn_y;
    bool turn_z;

    if (spins)
    {
        turn_x = self->unka4;
        turn_y = self->unka5;
        turn_z = self->unka6;
        vu0_load_spin_vf7_vf8_vf9(&self->unk70, &self->unk50, &self->unk60);

        if (self->unka7)
        {
            vu0_set_vf22_b(battle_random_fraction());
            vu0_mulaw_xyz_acc_vf8_one_maddx_xyz_vf8_vf7_vf22x();
            FieldVec4A spin;
            vu0_store_vf8(&spin);

            if (spin.x != 0.0f)
            {
                turn_x = true;
            }
            else
            {
                turn_x = false;
            }

            if (spin.y != 0.0f)
            {
                turn_y = true;
            }
            else
            {
                turn_y = false;
            }

            if (spin.z != 0.0f)
            {
                turn_z = true;
            }
            else
            {
                turn_z = false;
            }
        }

        vu0_store_vf8(&cell->unka0);
        cell->unkd9 = turn_x;
        cell->unkda = turn_y;
        cell->unkdb = turn_z;
    }

    float step;

    if (self->unk94 == 3)
    {
        step = -self->unk90;
    }
    else if (self->unk94 == 2)
    {
        step = -(60.0f * self->unk90);
    }
    else
    {
        step = 0.0f;
    }

    float time = 0.0f;
    vu0_load_path_vf3_vf4_vf5(&cell->unk60, &cell->unk70, &cell->unk80);
    float fade_step = 1.0f / columns;
    float phase;
    float gravity;
    float limit;
    float width = self->unk80;
    float height = self->unk84;
    limit = self->unk88;
    gravity = self->unk8c;
    phase = to_seconds(cell->unk34);
    u8 fades = self->unka1;
    bool limited;

    if (limit > 0.0f && self->unk30 != 2)
    {
        limited = true;
    }
    else
    {
        limited = false;
    }

    s32 count;

    if (self->unka2 != 0 && self->unk94 != 1)
    {
        count = columns;
    }
    else
    {
        count = 1;
    }

    for (s32 i = 0; i < count; i++)
    {
        float seconds = 0.016666668f * time;
        float square = seconds * seconds;
        vu0_set_vf21_vf22(seconds, square);
        vu0_path_offset_vf6(&cell->position);

        if (limited)
        {
            vu0_mul_xyz_vf4_vf6_vf6_addz_y_vf4_vf4_vf4z_addy_x_vf4_vf4_vf4y();

            if (ee_sqrt(vu0_get_vf4()) > limit)
            {
                vu0_set_vf22_b(limit);
                vu0_mulx_xyz_vf6_vf3_vf22x();
            }
        }

        vu0_add_xyz_vf1_vf1_vf6();
        FieldVec4A position;
        vu0_store_grid_frame_vector(&position);

        if (spins)
        {
            vu0_set_vf22_b(seconds + phase);
            vu0_spin_angle_vf10(&cell->unk90);
            FieldVec4A angle;
            vu0_particle_store_angle(&angle);

            if (turn_x)
            {
                FieldVec4A direction;
                func_004E6CF0(angle.x, &direction);
                float length = ee_sqrt(position.y * position.y + position.z * position.z);
                position.z = direction.z * length;
                position.y = direction.w * length;
            }

            if (turn_y)
            {
                FieldVec4A direction;
                func_004E6CF0(angle.y, &direction);
                float length = ee_sqrt(position.x * position.x + position.z * position.z);
                position.x = direction.z * length;
                position.z = direction.w * length;
            }

            if (turn_z)
            {
                FieldVec4A direction;
                func_004E6CF0(angle.z, &direction);
                float length = ee_sqrt(position.x * position.x + position.y * position.y);
                position.y = direction.z * length;
                position.x = direction.w * length;
            }
        }

        position.y += square * gravity;

        if (i == 0)
        {
            FieldVec4A color;

            if (cell->unk30 >= 0.0f)
            {
                color = cell->color;
            }
            else
            {
                color.x = 255.0f;
                color.y = 255.0f;
                color.z = 255.0f;
                color.w = 255.0f;
            }

            part->color = color;
        }
        else
        {
            part++;
            FieldVec4A color = first->color;

            if (fades)
            {
                color.w *= fade_step * (columns - i);
            }

            part->color = color;
        }

        part->position = position;
        time += step;
    }

    if (self->unka2 == 0)
    {
        FieldVec4A position = part->position;

        if (fades)
        {
            for (s32 i = columns - 1; i > 0; i--)
            {
                part++;
                part->position = position;
                FieldVec4A color = first->color;
                color.w *= fade_step * i;
                part->color = color;
            }
        }
        else
        {
            for (s32 i = columns - 1; i > 0; i--)
            {
                part++;
                part->position = position;
                part->color = first->color;
            }
        }
    }
    else if (self->unk94 == 1)
    {
        FieldVec4A* start = &part->position;
        const FieldVec4A* direction = &cell->unk60;
        vu0_begin_walk_vf1_vf2(self->unk90, direction, start);
        s32 i = 1;
        const FieldVec4A* source = &first->color;

        for (; i < columns; i++)
        {
            part++;
            vu0_walk_back_vf1_vf2(&part->position);
            FieldVec4A color = *source;

            if (fades)
            {
                color.w *= fade_step * (columns - i);
            }

            part->color = color;
        }
    }
}

struct Battle3CF430Object
{
    u8 unk00[0x10];
    u8 unk10[32];
    float unk30;
    float unk34;
    u8 unk38[0x28];
    u8 unk60[16];
    u8 unk70[16];
    FieldVec4A unk80;
    u8 unk90[0x20];
    float unkb0;
    float unkb4;
};

struct Battle3CF430Object3
{
    FieldVec4A unk00;
};

/**
 * @brief Let all sparks go on from where they are with a new motion.
 * @param self Spark grid.
 * @param speed Speed on the three axes.
 * @param acceleration Acceleration on the three axes.
 * @param spread Part of the speed that is random, or zero.
 */
void set_spark_motion(Battle3CD610Object2* self, s32 speed, Battle3CF430Object3* acceleration, float spread)
{
    s32 is_random = spread != 0.0f;
    s32 index = 0;

    while (index < self->unk0c)
    {
        if (is_slot_used(self->unk1c, index))
        {
            Battle3CF430Object* cell = (Battle3CF430Object*)(self->unk14 + index * 0xE0);
            vu0_load_point_scale_direction(cell->unk10, cell->unk60, cell->unkb0);
            vu0_mulaw_xyz_acc_vf1_one_maddx_xyz_vf1_vf2_vf3x();
            vu0_store_grid_frame_vector(cell->unk10);
            vu0_load_vf1((void*)speed);

            if (is_random != 0)
            {
                float x = battle_random_fraction();
                float y = battle_random_fraction();
                float z = battle_random_fraction();
                vu0_set_vf3_vf4_vf5_vf2(x, y, z, spread);
                vu0_battle_step68();
            }

            vu0_store_grid_frame_vector(cell->unk70);
            cell->unk80 = acceleration->unk00;
            cell->unkb0 = 0.0f;
            cell->unkb4 = 0.0f;
            cell->unk34 = cell->unk30;
            cell->unk30 = 0.0f;
        }

        index++;
    }
}

struct Battle3CF6A0Object
{
    u8 unk00[0xC];
    s32 unk0c;
    u8 unk10[0x4];
    s32 unk14;
    u8 unk18[0x4];
    Battle3CF6A0Object2* unk1c;
};

struct Battle3CF6A0Object2
{
    u8 unk00[0x8];
    Battle3CF6A0Object3* unk08;
};

struct Battle3CF6A0Object3
{
    u64 unk00[1];
};

/**
 * @brief Bend the direction of all sparks by a vector.
 * @param self Spark grid.
 * @param bend Vector to add to each direction.
 */
void bend_sparks(Battle3CF6A0Object* self, void* bend)
{
    FieldVec4A squares;
    vu0_load_vf2(bend);
    s32 index = 0;

    while (index < self->unk0c)
    {
        if (is_slot_used((BattleSlotMask*)self->unk1c, index))
        {
            s32 cell_address = self->unk14 + index * 0xE0;
            FieldVec4A* square_output = &squares;
            vu0_load_vf1((void*)(cell_address + 0x60));
            vu0_move_cell();
            vu0_mul_xyz_vf3_vf1_vf1();
            vu0_particle_store_spin_offset(square_output);
            vu0_set_vf3(ee_rsqrt(1.0f, squares.z + (squares.x + squares.y)));
            vu0_mulx_xyz_vf1_vf1_vf3x();
            vu0_store_grid_frame_vector((void*)(cell_address + 0x60));
        }

        index++;
    }
}

/**
 * @brief Advance the pool's live cells into an output batch.
 * @param self Pool.
 * @param capacity Output budget, counted in steps of the column count.
 * @param output FieldGridOutputRecord records.
 * @param preserve_row_vector Nonzero to keep the first row element's vector.
 */
void advance_breath_grid_output(BattleAnimatedPool<BattlePoolCell3B8FD0>* self, s32 capacity, void* output, s32 preserve_row_vector)
{
    advance_battle_pool(self, capacity, output, preserve_row_vector);
}

/**
 * @brief Give the breath grid a frame animation.
 * @param self Grid.
 * @param header Header of the animation.
 * @param records Frames of the animation.
 */
void bind_breath_grid_frames(SourceByteStateSetterOwnertext_003C1A40* self, u8* header, void* records)
{
    self->unk48 = header;
    self->unk4C = records;
    self->unk50 = self->unk48[0] == 1;
}

/**
 * @brief Take the frame animation away from the breath grid.
 * @param self Grid.
 * @param skips_playback Nonzero to keep the grid ready without an animation.
 */
void clear_breath_grid_frames(TwoWordClearArgStateOwnertext_003C1A40* self, s32 skips_playback)
{
    self->unk48 = 0;
    self->unk4C = 0;

    if (skips_playback)
    {
        self->unk50 = 1;
    }
    else
    {
        self->unk50 = 0;
    }
}

/**
 * @brief Advance the pool's live cells into an output batch.
 * @param self Pool.
 * @param capacity Output budget, counted in steps of the column count.
 * @param output FieldGridOutputRecord records.
 * @param preserve_row_vector Nonzero to keep the first row element's vector.
 */
void advance_laser_grid_output(BattleAnimatedPool<BattlePoolCell3A5B50>* self, s32 capacity, void* output, s32 preserve_row_vector)
{
    advance_battle_pool(self, capacity, output, preserve_row_vector);
}

/**
 * @brief Give the laser grid a frame animation.
 * @param self Grid.
 * @param header Header of the animation.
 * @param records Frames of the animation.
 */
void bind_laser_grid_frames(SourceByteStateSetterOwnertext_003C1A40* self, u8* header, void* records)
{
    self->unk48 = header;
    self->unk4C = records;
    self->unk50 = self->unk48[0] == 1;
}

/**
 * @brief Take the frame animation away from the laser grid.
 * @param self Grid.
 * @param skips_playback Nonzero to keep the grid ready without an animation.
 */
void clear_laser_grid_frames(TwoWordClearArgStateOwnertext_003C1A40* self, s32 skips_playback)
{
    self->unk48 = 0;
    self->unk4C = 0;

    if (skips_playback)
    {
        self->unk50 = 1;
    }
    else
    {
        self->unk50 = 0;
    }
}

/**
 * @brief Advance the pool's live cells into an output batch.
 * @param self Pool.
 * @param capacity Output budget, counted in steps of the column count.
 * @param output FieldGridOutputRecord records.
 * @param preserve_row_vector Nonzero to keep the first row element's vector.
 */
void advance_thunder_grid_output(BattleAnimatedPool<BattlePoolCell16DCC8>* self, s32 capacity, void* output, s32 preserve_row_vector)
{
    advance_battle_pool(self, capacity, output, preserve_row_vector);
}

/**
 * @brief Give the thunder grid a frame animation.
 * @param self Grid.
 * @param header Header of the animation.
 * @param records Frames of the animation.
 */
void bind_thunder_grid_frames(SourceByteStateSetterOwnertext_003C1A40* self, u8* header, void* records)
{
    self->unk48 = header;
    self->unk4C = records;
    self->unk50 = self->unk48[0] == 1;
}

/**
 * @brief Take the frame animation away from the thunder grid.
 * @param self Grid.
 * @param skips_playback Nonzero to keep the grid ready without an animation.
 */
void clear_thunder_grid_frames(TwoWordClearArgStateOwnertext_003C1A40* self, s32 skips_playback)
{
    self->unk48 = 0;
    self->unk4C = 0;

    if (skips_playback)
    {
        self->unk50 = 1;
    }
    else
    {
        self->unk50 = 0;
    }
}

/**
 * @brief Advance the pool's live cells into an output batch.
 * @param self Pool.
 * @param capacity Output budget, counted in steps of the column count.
 * @param output FieldGridOutputRecord records.
 * @param preserve_row_vector Nonzero to keep the first row element's vector.
 */
void advance_tail_line_grid_output(BattleAnimatedPool<BattlePoolCell3BE550>* self, s32 capacity, void* output, s32 preserve_row_vector)
{
    advance_battle_pool(self, capacity, output, preserve_row_vector);
}

/**
 * @brief Give the tail line grid a frame animation.
 * @param self Grid.
 * @param header Header of the animation.
 * @param records Frames of the animation.
 */
void bind_tail_line_grid_frames(SourceByteStateSetterOwnertext_003C1A40* self, u8* header, void* records)
{
    self->unk48 = header;
    self->unk4C = records;
    self->unk50 = self->unk48[0] == 1;
}

/**
 * @brief Take the frame animation away from the tail line grid.
 * @param self Grid.
 * @param skips_playback Nonzero to keep the grid ready without an animation.
 */
void clear_tail_line_grid_frames(TwoWordClearArgStateOwnertext_003C1A40* self, s32 skips_playback)
{
    self->unk48 = 0;
    self->unk4C = 0;

    if (skips_playback)
    {
        self->unk50 = 1;
    }
    else
    {
        self->unk50 = 0;
    }
}

/**
 * @brief Return zero. The thunder grid does not have this value.
 * @param grid Grid.
 * @return Always zero.
 */
s32 func_003CCE60(void* grid)
{
    return 0;
}

/**
 * @brief Do nothing. The thunder grid needs no step after it was built again.
 * @param grid Grid.
 */
void func_003CCE70(void* grid)
{
}

/**
 * @brief Return the particle size of the thunder grid, which cannot be changed.
 * @param grid Grid.
 * @return Always 100.
 */
float func_003CCE80(void* grid)
{
    return 100.0f;
}

/** @brief Do nothing. The particle size of the thunder grid cannot be changed. */
void BattleThunderGridRoot::func_slot4C()
{
}

/** @brief Do nothing. The storage of the thunder grid has no frame animation. */
void BattleThunderGridRoot::func_slot50()
{
}

/** @brief Do nothing. The storage of the thunder grid has no frame animation. */
void BattleThunderGridRoot::func_slot54()
{
}

/** @brief Do nothing. The thunder grid does not have this setting. */
void BattleThunderGridRoot::func_slot5C()
{
}

/** @brief Do nothing. The thunder grid does not have this setting. */
void BattleThunderGridRoot::func_slot64()
{
}

/** @brief Do nothing. The thunder grid does not have this setting. */
void BattleThunderGridRoot::func_slot78()
{
}

/** @brief Do nothing. The thunder grid does not have this setting. */
void BattleThunderGridRoot::func_slot7C()
{
}

/**
 * @brief Return zero. The thunder grid does not have this value.
 * @param grid Grid.
 * @return Always zero.
 */
s32 func_003CCF00(void* grid)
{
    return 0;
}

/** @brief Do nothing. The thunder grid does not have this setting. */
void BattleThunderGridRoot::func_slot84()
{
}

/** @brief Do nothing. The thunder grid does not have this setting. */
void BattleThunderGridRoot::func_slot88()
{
}

/** @brief Do nothing. The thunder grid does not have this setting. */
void BattleThunderGridRoot::func_slot8C()
{
}

/**
 * @brief Return zero. The thunder grid does not have this value.
 * @param grid Grid.
 * @return Always zero.
 */
s32 func_003CCF40(void* grid)
{
    return 0;
}

/** @brief Do nothing. The thunder grid does not have this setting. */
void BattleThunderGridRoot::func_slot94()
{
}

/** @brief Do nothing. The thunder grid does not have this setting. */
void BattleThunderGridRoot::func_slot98()
{
}

/** @brief Do nothing. The thunder grid does not have this setting. */
void BattleThunderGridRoot::func_slot9C()
{
}

/** @brief Do nothing. The thunder grid does not have this setting. */
void BattleThunderGridRoot::func_slotA0()
{
}

/** @brief Do nothing. The thunder grid does not have this setting. */
void BattleThunderGridRoot::func_slotA4()
{
}

/**
 * @brief Return zero. The thunder grid does not have this value.
 * @param grid Grid.
 * @return Always zero.
 */
s32 func_003CCFA0(void* grid)
{
    return 0;
}

/** @brief Do nothing. The thunder grid does not have this setting. */
void BattleThunderGridRoot::func_slotAC()
{
}

/**
 * @brief Return zero. The thunder grid does not have this value.
 * @param grid Grid.
 * @return Always zero.
 */
s32 func_003CCFC0(void* grid)
{
    return 0;
}

/** @brief Do nothing. The thunder grid does not have this setting. */
void BattleThunderGridRoot::func_slotB8()
{
}

/**
 * @brief Return zero. The thunder grid does not have this value.
 * @param grid Grid.
 * @return Always zero.
 */
float func_003CCFE0(void* grid)
{
    return 0.0f;
}

/** @brief Do nothing. The thunder grid does not have this setting. */
void BattleThunderGridRoot::func_slot40()
{
}

/** @brief Do nothing. The thunder grid does not have this setting. */
void BattleThunderGridRoot::func_slot44()
{
}

/**
 * @brief Return zero. The thunder grid does not have this value.
 * @param grid Grid.
 * @return Always zero.
 */
s32 func_003CD010(void* grid)
{
    return 0;
}

/** @brief Do nothing. The thunder grid does not have this setting. */
void BattleThunderGridRoot::func_slot68()
{
}

/**
 * @brief Return zero. The thunder grid does not have this value.
 * @param grid Grid.
 * @return Always zero.
 */
s32 func_003CD030(void* grid)
{
    return 0;
}

/** @brief Do nothing. The thunder grid does not have this setting. */
void BattleThunderGridRoot::func_slot70()
{
}

/**
 * @brief Return zero. The thunder grid does not have this value.
 * @param grid Grid.
 * @return Always zero.
 */
float func_003CD050(void* grid)
{
    return 0.0f;
}

/**
 * @brief Return zero. The laser grid does not have this value.
 * @param grid Grid.
 * @return Always zero.
 */
s32 func_003CD060(void* grid)
{
    return 0;
}

/** @brief Do nothing. The laser grid needs no step after it was built again. */
void BattleLaserGridRoot::func_slot28()
{
}

/**
 * @brief Return the particle size of the laser grid, which cannot be changed.
 * @param grid Grid.
 * @return Always 100.
 */
float func_003CD080(void* grid)
{
    return 100.0f;
}

/** @brief Do nothing. The particle size of the laser grid cannot be changed. */
void BattleLaserGridRoot::func_slot4C()
{
}

/** @brief Do nothing. The storage of the laser grid has no frame animation. */
void BattleLaserGridRoot::func_slot50()
{
}

/** @brief Do nothing. The storage of the laser grid has no frame animation. */
void BattleLaserGridRoot::func_slot54()
{
}

/** @brief Do nothing. The laser grid does not have this setting. */
void BattleLaserGridRoot::func_slot5C()
{
}

/** @brief Do nothing. The laser grid does not have this setting. */
void BattleLaserGridRoot::func_slot64()
{
}

/** @brief Do nothing. The laser grid does not have this setting. */
void BattleLaserGridRoot::func_slot78()
{
}

/** @brief Do nothing. The laser grid does not have this setting. */
void BattleLaserGridRoot::func_slot7C()
{
}

/**
 * @brief Return zero. The laser grid does not have this value.
 * @param grid Grid.
 * @return Always zero.
 */
s32 func_003CD100(void* grid)
{
    return 0;
}

/** @brief Do nothing. The laser grid does not have this setting. */
void BattleLaserGridRoot::func_slot84()
{
}

/** @brief Do nothing. The laser grid does not have this setting. */
void BattleLaserGridRoot::func_slot88()
{
}

/** @brief Do nothing. The laser grid does not have this setting. */
void BattleLaserGridRoot::func_slot8C()
{
}

/**
 * @brief Return zero. The laser grid does not have this value.
 * @param grid Grid.
 * @return Always zero.
 */
s32 func_003CD140(void* grid)
{
    return 0;
}

/** @brief Do nothing. The laser grid does not have this setting. */
void BattleLaserGridRoot::func_slot94()
{
}

/** @brief Do nothing. The laser grid does not have this setting. */
void BattleLaserGridRoot::func_slot98()
{
}

/** @brief Do nothing. The laser grid does not have this setting. */
void BattleLaserGridRoot::func_slot9C()
{
}

/** @brief Do nothing. The laser grid does not have this setting. */
void BattleLaserGridRoot::func_slotA0()
{
}

/** @brief Do nothing. The laser grid does not have this setting. */
void BattleLaserGridRoot::func_slotA4()
{
}

/**
 * @brief Return zero. The laser grid does not have this value.
 * @param grid Grid.
 * @return Always zero.
 */
s32 func_003CD1A0(void* grid)
{
    return 0;
}

/** @brief Do nothing. The laser grid does not have this setting. */
void BattleLaserGridRoot::func_slotAC()
{
}

/**
 * @brief Return zero. The laser grid does not have this value.
 * @param grid Grid.
 * @return Always zero.
 */
s32 func_003CD1C0(void* grid)
{
    return 0;
}

/** @brief Do nothing. The laser grid does not have this setting. */
void BattleLaserGridRoot::func_slotB8()
{
}

/**
 * @brief Return zero. The laser grid does not have this value.
 * @param grid Grid.
 * @return Always zero.
 */
float func_003CD1E0(void* grid)
{
    return 0.0f;
}

/** @brief Do nothing. The laser grid does not have this setting. */
void BattleLaserGridRoot::func_slot40()
{
}

/** @brief Do nothing. The laser grid does not have this setting. */
void BattleLaserGridRoot::func_slot44()
{
}

/**
 * @brief Return zero. The laser grid does not have this value.
 * @param grid Grid.
 * @return Always zero.
 */
s32 func_003CD210(void* grid)
{
    return 0;
}

/** @brief Do nothing. The laser grid does not have this setting. */
void BattleLaserGridRoot::func_slot68()
{
}

/**
 * @brief Return zero. The laser grid does not have this value.
 * @param grid Grid.
 * @return Always zero.
 */
s32 func_003CD230(void* grid)
{
    return 0;
}

/** @brief Do nothing. The laser grid does not have this setting. */
void BattleLaserGridRoot::func_slot70()
{
}

/**
 * @brief Return zero. The laser grid does not have this value.
 * @param grid Grid.
 * @return Always zero.
 */
float func_003CD250(void* grid)
{
    return 0.0f;
}

/**
 * @brief Return zero. The alternate elastic line grid does not have this value.
 * @param grid Grid.
 * @return Always zero.
 */
s32 func_003CD260(void* grid)
{
    return 0;
}

/** @brief Do nothing. The alternate elastic line grid needs no step after it was built again. */
void BattleElasticLineAlternateGridRoot::func_slot28()
{
}

/**
 * @brief Return the particle size of the alternate elastic line grid, which cannot be changed.
 * @param grid Grid.
 * @return Always 100.
 */
float func_003CD280(void* grid)
{
    return 100.0f;
}

/** @brief Do nothing. The particle size of the alternate elastic line grid cannot be changed. */
void BattleElasticLineAlternateGridRoot::func_slot4C()
{
}

/** @brief Do nothing. The storage of the alternate elastic line grid has no frame animation. */
void BattleElasticLineAlternateGridRoot::func_slot50()
{
}

/** @brief Do nothing. The storage of the alternate elastic line grid has no frame animation. */
void BattleElasticLineAlternateGridRoot::func_slot54()
{
}

/** @brief Do nothing. The alternate elastic line grid does not have this setting. */
void BattleElasticLineAlternateGridRoot::func_slot5C()
{
}

/** @brief Do nothing. The alternate elastic line grid does not have this setting. */
void BattleElasticLineAlternateGridRoot::func_slot64()
{
}

/** @brief Do nothing. The alternate elastic line grid does not have this setting. */
void BattleElasticLineAlternateGridRoot::func_slot78()
{
}

/** @brief Do nothing. The alternate elastic line grid does not have this setting. */
void BattleElasticLineAlternateGridRoot::func_slot7C()
{
}

/**
 * @brief Return zero. The alternate elastic line grid does not have this value.
 * @param grid Grid.
 * @return Always zero.
 */
s32 func_003CD300(void* grid)
{
    return 0;
}

/** @brief Do nothing. The alternate elastic line grid does not have this setting. */
void BattleElasticLineAlternateGridRoot::func_slot84()
{
}

/** @brief Do nothing. The alternate elastic line grid does not have this setting. */
void BattleElasticLineAlternateGridRoot::func_slot88()
{
}

/** @brief Do nothing. The alternate elastic line grid does not have this setting. */
void BattleElasticLineAlternateGridRoot::func_slot8C()
{
}

/**
 * @brief Return zero. The alternate elastic line grid does not have this value.
 * @param grid Grid.
 * @return Always zero.
 */
s32 func_003CD340(void* grid)
{
    return 0;
}

/** @brief Do nothing. The alternate elastic line grid does not have this setting. */
void BattleElasticLineAlternateGridRoot::func_slot94()
{
}

/** @brief Do nothing. The alternate elastic line grid does not have this setting. */
void BattleElasticLineAlternateGridRoot::func_slot98()
{
}

/** @brief Do nothing. The alternate elastic line grid does not have this setting. */
void BattleElasticLineAlternateGridRoot::func_slot9C()
{
}

/** @brief Do nothing. The alternate elastic line grid does not have this setting. */
void BattleElasticLineAlternateGridRoot::func_slotA0()
{
}

/** @brief Do nothing. The alternate elastic line grid does not have this setting. */
void BattleElasticLineAlternateGridRoot::func_slotA4()
{
}

/**
 * @brief Return zero. The alternate elastic line grid does not have this value.
 * @param grid Grid.
 * @return Always zero.
 */
s32 func_003CD3A0(void* grid)
{
    return 0;
}

/** @brief Do nothing. The alternate elastic line grid does not have this setting. */
void BattleElasticLineAlternateGridRoot::func_slotAC()
{
}

/**
 * @brief Return zero. The alternate elastic line grid does not have this value.
 * @param grid Grid.
 * @return Always zero.
 */
s32 func_003CD3C0(void* grid)
{
    return 0;
}

/** @brief Do nothing. The alternate elastic line grid does not have this setting. */
void BattleElasticLineAlternateGridRoot::func_slotB8()
{
}

/**
 * @brief Return zero. The alternate elastic line grid does not have this value.
 * @param grid Grid.
 * @return Always zero.
 */
float func_003CD3E0(void* grid)
{
    return 0.0f;
}

/** @brief Do nothing. The alternate elastic line grid does not have this setting. */
void BattleElasticLineAlternateGridRoot::func_slot40()
{
}

/** @brief Do nothing. The alternate elastic line grid does not have this setting. */
void BattleElasticLineAlternateGridRoot::func_slot44()
{
}

/**
 * @brief Return zero. The alternate elastic line grid does not have this value.
 * @param grid Grid.
 * @return Always zero.
 */
s32 func_003CD410(void* grid)
{
    return 0;
}

/** @brief Do nothing. The alternate elastic line grid does not have this setting. */
void BattleElasticLineAlternateGridRoot::func_slot68()
{
}

/**
 * @brief Return zero. The alternate elastic line grid does not have this value.
 * @param grid Grid.
 * @return Always zero.
 */
s32 func_003CD430(void* grid)
{
    return 0;
}

/** @brief Do nothing. The alternate elastic line grid does not have this setting. */
void BattleElasticLineAlternateGridRoot::func_slot70()
{
}

/**
 * @brief Return zero. The alternate elastic line grid does not have this value.
 * @param grid Grid.
 * @return Always zero.
 */
float func_003CD450(void* grid)
{
    return 0.0f;
}

/**
 * @brief Return zero. The elastic line grid does not have this value.
 * @param grid Grid.
 * @return Always zero.
 */
s32 func_003CD460(void* grid)
{
    return 0;
}

/** @brief Do nothing. The elastic line grid needs no step after it was built again. */
void BattleElasticLineGridRoot::func_slot28()
{
}

/**
 * @brief Return the particle size of the elastic line grid, which cannot be changed.
 * @param grid Grid.
 * @return Always 100.
 */
float func_003CD480(void* grid)
{
    return 100.0f;
}

/** @brief Do nothing. The particle size of the elastic line grid cannot be changed. */
void BattleElasticLineGridRoot::func_slot4C()
{
}

/** @brief Do nothing. The storage of the elastic line grid has no frame animation. */
void BattleElasticLineGridRoot::func_slot50()
{
}

/** @brief Do nothing. The storage of the elastic line grid has no frame animation. */
void BattleElasticLineGridRoot::func_slot54()
{
}

/** @brief Do nothing. The elastic line grid does not have this setting. */
void BattleElasticLineGridRoot::func_slot5C()
{
}

/** @brief Do nothing. The elastic line grid does not have this setting. */
void BattleElasticLineGridRoot::func_slot64()
{
}

/** @brief Do nothing. The elastic line grid does not have this setting. */
void BattleElasticLineGridRoot::func_slot78()
{
}

/** @brief Do nothing. The elastic line grid does not have this setting. */
void BattleElasticLineGridRoot::func_slot7C()
{
}

/**
 * @brief Return zero. The elastic line grid does not have this value.
 * @param grid Grid.
 * @return Always zero.
 */
s32 func_003CD500(void* grid)
{
    return 0;
}

/** @brief Do nothing. The elastic line grid does not have this setting. */
void BattleElasticLineGridRoot::func_slot84()
{
}

/** @brief Do nothing. The elastic line grid does not have this setting. */
void BattleElasticLineGridRoot::func_slot88()
{
}

/** @brief Do nothing. The elastic line grid does not have this setting. */
void BattleElasticLineGridRoot::func_slot8C()
{
}

/**
 * @brief Return zero. The elastic line grid does not have this value.
 * @param grid Grid.
 * @return Always zero.
 */
s32 func_003CD540(void* grid)
{
    return 0;
}

/** @brief Do nothing. The elastic line grid does not have this setting. */
void BattleElasticLineGridRoot::func_slot94()
{
}

/** @brief Do nothing. The elastic line grid does not have this setting. */
void BattleElasticLineGridRoot::func_slot98()
{
}

/** @brief Do nothing. The elastic line grid does not have this setting. */
void BattleElasticLineGridRoot::func_slot9C()
{
}

/** @brief Do nothing. The elastic line grid does not have this setting. */
void BattleElasticLineGridRoot::func_slotA0()
{
}

/** @brief Do nothing. The elastic line grid does not have this setting. */
void BattleElasticLineGridRoot::func_slotA4()
{
}

/**
 * @brief Return zero. The elastic line grid does not have this value.
 * @param grid Grid.
 * @return Always zero.
 */
s32 func_003CD5A0(void* grid)
{
    return 0;
}

/** @brief Do nothing. The elastic line grid does not have this setting. */
void BattleElasticLineGridRoot::func_slotAC()
{
}

/**
 * @brief Return zero. The elastic line grid does not have this value.
 * @param grid Grid.
 * @return Always zero.
 */
s32 func_003CD5C0(void* grid)
{
    return 0;
}

/** @brief Do nothing. The elastic line grid does not have this setting. */
void BattleElasticLineGridRoot::func_slotB8()
{
}

/**
 * @brief Return zero. The elastic line grid does not have this value.
 * @param grid Grid.
 * @return Always zero.
 */
float func_003CD5E0(void* grid)
{
    return 0.0f;
}

/** @brief Do nothing. The elastic line grid does not have this setting. */
void BattleElasticLineGridRoot::func_slot40()
{
}

/** @brief Do nothing. The elastic line grid does not have this setting. */
void BattleElasticLineGridRoot::func_slot44()
{
}

/**
 * @brief Return zero. The elastic line grid does not have this value.
 * @param grid Grid.
 * @return Always zero.
 */
s32 func_003CD610(void* grid)
{
    return 0;
}

/** @brief Do nothing. The elastic line grid does not have this setting. */
void BattleElasticLineGridRoot::func_slot68()
{
}

/**
 * @brief Return zero. The elastic line grid does not have this value.
 * @param grid Grid.
 * @return Always zero.
 */
s32 func_003CD630(void* grid)
{
    return 0;
}

/** @brief Do nothing. The elastic line grid does not have this setting. */
void BattleElasticLineGridRoot::func_slot70()
{
}

/**
 * @brief Return zero. The elastic line grid does not have this value.
 * @param grid Grid.
 * @return Always zero.
 */
float func_003CD650(void* grid)
{
    return 0.0f;
}

/**
 * @brief Return zero. The breath grid does not have this value.
 * @param grid Grid.
 * @return Always zero.
 */
s32 func_003CD660(void* grid)
{
    return 0;
}

/** @brief Do nothing. The breath grid needs no step after it was built again. */
void BattleBreathGridRoot::func_slot28()
{
}

/**
 * @brief Return the particle size of the breath grid, which cannot be changed.
 * @param grid Grid.
 * @return Always 100.
 */
float func_003CD680(void* grid)
{
    return 100.0f;
}

/** @brief Do nothing. The particle size of the breath grid cannot be changed. */
void BattleBreathGridRoot::func_slot4C()
{
}

/** @brief Do nothing. The storage of the breath grid has no frame animation. */
void BattleBreathGridRoot::func_slot50()
{
}

/** @brief Do nothing. The storage of the breath grid has no frame animation. */
void BattleBreathGridRoot::func_slot54()
{
}

/** @brief Do nothing. The breath grid does not have this setting. */
void BattleBreathGridRoot::func_slot5C()
{
}

/** @brief Do nothing. The breath grid does not have this setting. */
void BattleBreathGridRoot::func_slot64()
{
}

/** @brief Do nothing. The breath grid does not have this setting. */
void BattleBreathGridRoot::func_slot78()
{
}

/** @brief Do nothing. The breath grid does not have this setting. */
void BattleBreathGridRoot::func_slot7C()
{
}

/**
 * @brief Return zero. The breath grid does not have this value.
 * @param grid Grid.
 * @return Always zero.
 */
s32 func_003CD700(void* grid)
{
    return 0;
}

/** @brief Do nothing. The breath grid does not have this setting. */
void BattleBreathGridRoot::func_slot84()
{
}

/** @brief Do nothing. The breath grid does not have this setting. */
void BattleBreathGridRoot::func_slot88()
{
}

/** @brief Do nothing. The breath grid does not have this setting. */
void BattleBreathGridRoot::func_slot8C()
{
}

/**
 * @brief Return zero. The breath grid does not have this value.
 * @param grid Grid.
 * @return Always zero.
 */
s32 func_003CD740(void* grid)
{
    return 0;
}

/** @brief Do nothing. The breath grid does not have this setting. */
void BattleBreathGridRoot::func_slot94()
{
}

/** @brief Do nothing. The breath grid does not have this setting. */
void BattleBreathGridRoot::func_slot98()
{
}

/** @brief Do nothing. The breath grid does not have this setting. */
void BattleBreathGridRoot::func_slot9C()
{
}

/** @brief Do nothing. The breath grid does not have this setting. */
void BattleBreathGridRoot::func_slotA0()
{
}

/** @brief Do nothing. The breath grid does not have this setting. */
void BattleBreathGridRoot::func_slotA4()
{
}

/**
 * @brief Return zero. The breath grid does not have this value.
 * @param grid Grid.
 * @return Always zero.
 */
s32 func_003CD7A0(void* grid)
{
    return 0;
}

/** @brief Do nothing. The breath grid does not have this setting. */
void BattleBreathGridRoot::func_slotAC()
{
}

/**
 * @brief Return zero. The breath grid does not have this value.
 * @param grid Grid.
 * @return Always zero.
 */
s32 func_003CD7C0(void* grid)
{
    return 0;
}

/** @brief Do nothing. The breath grid does not have this setting. */
void BattleBreathGridRoot::func_slotB8()
{
}

/**
 * @brief Return zero. The breath grid does not have this value.
 * @param grid Grid.
 * @return Always zero.
 */
float func_003CD7E0(void* grid)
{
    return 0.0f;
}

/** @brief Do nothing. The breath grid does not have this setting. */
void BattleBreathGridRoot::func_slot40()
{
}

/** @brief Do nothing. The breath grid does not have this setting. */
void BattleBreathGridRoot::func_slot44()
{
}

/**
 * @brief Return zero. The breath grid does not have this value.
 * @param grid Grid.
 * @return Always zero.
 */
s32 func_003CD810(void* grid)
{
    return 0;
}

/** @brief Do nothing. The breath grid does not have this setting. */
void BattleBreathGridRoot::func_slot68()
{
}

/**
 * @brief Return zero. The breath grid does not have this value.
 * @param grid Grid.
 * @return Always zero.
 */
s32 func_003CD830(void* grid)
{
    return 0;
}

/** @brief Do nothing. The breath grid does not have this setting. */
void BattleBreathGridRoot::func_slot70()
{
}

/**
 * @brief Return zero. The breath grid does not have this value.
 * @param grid Grid.
 * @return Always zero.
 */
float func_003CD850(void* grid)
{
    return 0.0f;
}

/**
 * @brief Return zero. The tail line grid does not have this value.
 * @param grid Grid.
 * @return Always zero.
 */
s32 func_003CD860(void* grid)
{
    return 0;
}

/** @brief Do nothing. The tail line grid needs no step after it was built again. */
void BattleTailLineGridRoot::func_slot28()
{
}

/**
 * @brief Return the particle size of the tail line grid, which cannot be changed.
 * @param grid Grid.
 * @return Always 100.
 */
float func_003CD880(void* grid)
{
    return 100.0f;
}

/** @brief Do nothing. The particle size of the tail line grid cannot be changed. */
void BattleTailLineGridRoot::func_slot4C()
{
}

/** @brief Do nothing. The storage of the tail line grid has no frame animation. */
void BattleTailLineGridRoot::func_slot50()
{
}

/** @brief Do nothing. The storage of the tail line grid has no frame animation. */
void BattleTailLineGridRoot::func_slot54()
{
}

/** @brief Do nothing. The tail line grid does not have this setting. */
void BattleTailLineGridRoot::func_slot5C()
{
}

/** @brief Do nothing. The tail line grid does not have this setting. */
void BattleTailLineGridRoot::func_slot64()
{
}

/** @brief Do nothing. The tail line grid does not have this setting. */
void BattleTailLineGridRoot::func_slot78()
{
}

/** @brief Do nothing. The tail line grid does not have this setting. */
void BattleTailLineGridRoot::func_slot7C()
{
}

/**
 * @brief Return zero. The tail line grid does not have this value.
 * @param grid Grid.
 * @return Always zero.
 */
s32 func_003CD900(void* grid)
{
    return 0;
}

/** @brief Do nothing. The tail line grid does not have this setting. */
void BattleTailLineGridRoot::func_slot84()
{
}

/** @brief Do nothing. The tail line grid does not have this setting. */
void BattleTailLineGridRoot::func_slot88()
{
}

/** @brief Do nothing. The tail line grid does not have this setting. */
void BattleTailLineGridRoot::func_slot8C()
{
}

/**
 * @brief Return zero. The tail line grid does not have this value.
 * @param grid Grid.
 * @return Always zero.
 */
s32 func_003CD940(void* grid)
{
    return 0;
}

/** @brief Do nothing. The tail line grid does not have this setting. */
void BattleTailLineGridRoot::func_slot94()
{
}

/** @brief Do nothing. The tail line grid does not have this setting. */
void BattleTailLineGridRoot::func_slot98()
{
}

/** @brief Do nothing. The tail line grid does not have this setting. */
void BattleTailLineGridRoot::func_slot9C()
{
}

/** @brief Do nothing. The tail line grid does not have this setting. */
void BattleTailLineGridRoot::func_slotA0()
{
}

/** @brief Do nothing. The tail line grid does not have this setting. */
void BattleTailLineGridRoot::func_slotA4()
{
}

/**
 * @brief Return zero. The tail line grid does not have this value.
 * @param grid Grid.
 * @return Always zero.
 */
s32 func_003CD9A0(void* grid)
{
    return 0;
}

/** @brief Do nothing. The tail line grid does not have this setting. */
void BattleTailLineGridRoot::func_slotAC()
{
}

/**
 * @brief Return zero. The tail line grid does not have this value.
 * @param grid Grid.
 * @return Always zero.
 */
s32 func_003CD9C0(void* grid)
{
    return 0;
}

/** @brief Do nothing. The tail line grid does not have this setting. */
void BattleTailLineGridRoot::func_slotB8()
{
}

/**
 * @brief Return zero. The tail line grid does not have this value.
 * @param grid Grid.
 * @return Always zero.
 */
float func_003CD9E0(void* grid)
{
    return 0.0f;
}

/** @brief Do nothing. The tail line grid does not have this setting. */
void BattleTailLineGridRoot::func_slot40()
{
}

/** @brief Do nothing. The tail line grid does not have this setting. */
void BattleTailLineGridRoot::func_slot44()
{
}

/**
 * @brief Return zero. The tail line grid does not have this value.
 * @param grid Grid.
 * @return Always zero.
 */
s32 func_003CDA10(void* grid)
{
    return 0;
}

/** @brief Do nothing. The tail line grid does not have this setting. */
void BattleTailLineGridRoot::func_slot68()
{
}

/**
 * @brief Return zero. The tail line grid does not have this value.
 * @param grid Grid.
 * @return Always zero.
 */
s32 func_003CDA30(void* grid)
{
    return 0;
}

/** @brief Do nothing. The tail line grid does not have this setting. */
void BattleTailLineGridRoot::func_slot70()
{
}

/**
 * @brief Return zero. The tail line grid does not have this value.
 * @param grid Grid.
 * @return Always zero.
 */
float func_003CDA50(void* grid)
{
    return 0.0f;
}

/**
 * @brief Return zero. The tiled spark grid does not have this value.
 * @param grid Grid.
 * @return Always zero.
 */
s32 func_003CDA60(void* grid)
{
    return 0;
}

/** @brief Do nothing. The tiled spark grid needs no step after it was built again. */
void BattleSparkTiledGridRoot::func_slot28()
{
}

/**
 * @brief Return the particle size of the tiled spark grid, which cannot be changed.
 * @param grid Grid.
 * @return Always 100.
 */
float func_003CDA80(void* grid)
{
    return 100.0f;
}

/** @brief Do nothing. The particle size of the tiled spark grid cannot be changed. */
void BattleSparkTiledGridRoot::func_slot4C()
{
}

/** @brief Do nothing. The storage of the tiled spark grid has no frame animation. */
void BattleSparkTiledGridRoot::func_slot50()
{
}

/**
 * @brief Do nothing. The storage of the tiled spark grid has no frame animation.
 * @param grid Grid.
 */
void func_003CDAB0(void* grid)
{
}

/** @brief Do nothing. The tiled spark grid does not have this setting. */
void BattleSparkTiledGridRoot::func_slot5C()
{
}

/** @brief Do nothing. The tiled spark grid does not have this setting. */
void BattleSparkTiledGridRoot::func_slot64()
{
}

/** @brief Do nothing. The tiled spark grid does not have this setting. */
void BattleSparkTiledGridRoot::func_slot78()
{
}

/** @brief Do nothing. The tiled spark grid does not have this setting. */
void BattleSparkTiledGridRoot::func_slot7C()
{
}

/**
 * @brief Return zero. The tiled spark grid does not have this value.
 * @param grid Grid.
 * @return Always zero.
 */
s32 func_003CDB00(void* grid)
{
    return 0;
}

/** @brief Do nothing. The tiled spark grid does not have this setting. */
void BattleSparkTiledGridRoot::func_slot84()
{
}

/** @brief Do nothing. The tiled spark grid does not have this setting. */
void BattleSparkTiledGridRoot::func_slot88()
{
}

/** @brief Do nothing. The tiled spark grid does not have this setting. */
void BattleSparkTiledGridRoot::func_slot8C()
{
}

/**
 * @brief Return zero. The tiled spark grid does not have this value.
 * @param grid Grid.
 * @return Always zero.
 */
s32 func_003CDB40(void* grid)
{
    return 0;
}

/** @brief Do nothing. The tiled spark grid does not have this setting. */
void BattleSparkTiledGridRoot::func_slot94()
{
}

/** @brief Do nothing. The tiled spark grid does not have this setting. */
void BattleSparkTiledGridRoot::func_slot98()
{
}

/** @brief Do nothing. The tiled spark grid does not have this setting. */
void BattleSparkTiledGridRoot::func_slot9C()
{
}

/** @brief Do nothing. The tiled spark grid does not have this setting. */
void BattleSparkTiledGridRoot::func_slotA0()
{
}

/** @brief Do nothing. The tiled spark grid does not have this setting. */
void BattleSparkTiledGridRoot::func_slotA4()
{
}

/**
 * @brief Return zero. The tiled spark grid does not have this value.
 * @param grid Grid.
 * @return Always zero.
 */
s32 func_003CDBA0(void* grid)
{
    return 0;
}

/** @brief Do nothing. The tiled spark grid does not have this setting. */
void BattleSparkTiledGridRoot::func_slotAC()
{
}

/**
 * @brief Return zero. The tiled spark grid does not have this value.
 * @param grid Grid.
 * @return Always zero.
 */
s32 func_003CDBC0(void* grid)
{
    return 0;
}

/** @brief Do nothing. The tiled spark grid does not have this setting. */
void BattleSparkTiledGridRoot::func_slotB8()
{
}

/**
 * @brief Return zero. The tiled spark grid does not have this value.
 * @param grid Grid.
 * @return Always zero.
 */
float func_003CDBE0(void* grid)
{
    return 0.0f;
}

/** @brief Do nothing. The tiled spark grid does not have this setting. */
void BattleSparkTiledGridRoot::func_slot40()
{
}

/** @brief Do nothing. The tiled spark grid does not have this setting. */
void BattleSparkTiledGridRoot::func_slot44()
{
}

/**
 * @brief Return zero. The tiled spark grid does not have this value.
 * @param grid Grid.
 * @return Always zero.
 */
s32 func_003CDC10(void* grid)
{
    return 0;
}

/** @brief Do nothing. The tiled spark grid does not have this setting. */
void BattleSparkTiledGridRoot::func_slot68()
{
}

/**
 * @brief Return zero. The tiled spark grid does not have this value.
 * @param grid Grid.
 * @return Always zero.
 */
s32 func_003CDC30(void* grid)
{
    return 0;
}

/** @brief Do nothing. The tiled spark grid does not have this setting. */
void BattleSparkTiledGridRoot::func_slot70()
{
}

/**
 * @brief Return zero. The tiled spark grid does not have this value.
 * @param grid Grid.
 * @return Always zero.
 */
float func_003CDC50(void* grid)
{
    return 0.0f;
}

/**
 * @brief Return zero. The spark grid does not have this value.
 * @param grid Grid.
 * @return Always zero.
 */
s32 func_003CDC60(void* grid)
{
    return 0;
}

/** @brief Do nothing. The spark grid needs no step after it was built again. */
void BattleSparkGridRoot::func_slot28()
{
}

/**
 * @brief Return the particle size of the spark grid, which cannot be changed.
 * @param grid Grid.
 * @return Always 100.
 */
float func_003CDC80(void* grid)
{
    return 100.0f;
}

/** @brief Do nothing. The particle size of the spark grid cannot be changed. */
void BattleSparkGridRoot::func_slot4C()
{
}

/** @brief Do nothing. The storage of the spark grid has no frame animation. */
void BattleSparkGridRoot::func_slot50()
{
}

/** @brief Do nothing. The storage of the spark grid has no frame animation. */
void BattleSparkGridRoot::func_slot54()
{
}

/** @brief Do nothing. The spark grid does not have this setting. */
void BattleSparkGridRoot::func_slot5C()
{
}

/** @brief Do nothing. The spark grid does not have this setting. */
void BattleSparkGridRoot::func_slot64()
{
}

/** @brief Do nothing. The spark grid does not have this setting. */
void BattleSparkGridRoot::func_slot78()
{
}

/** @brief Do nothing. The spark grid does not have this setting. */
void BattleSparkGridRoot::func_slot7C()
{
}

/**
 * @brief Return zero. The spark grid does not have this value.
 * @param grid Grid.
 * @return Always zero.
 */
s32 func_003CDD00(void* grid)
{
    return 0;
}

/** @brief Do nothing. The spark grid does not have this setting. */
void BattleSparkGridRoot::func_slot84()
{
}

/** @brief Do nothing. The spark grid does not have this setting. */
void BattleSparkGridRoot::func_slot88()
{
}

/** @brief Do nothing. The spark grid does not have this setting. */
void BattleSparkGridRoot::func_slot8C()
{
}

/**
 * @brief Return zero. The spark grid does not have this value.
 * @param grid Grid.
 * @return Always zero.
 */
s32 func_003CDD40(void* grid)
{
    return 0;
}

/** @brief Do nothing. The spark grid does not have this setting. */
void BattleSparkGridRoot::func_slot94()
{
}

/** @brief Do nothing. The spark grid does not have this setting. */
void BattleSparkGridRoot::func_slot98()
{
}

/** @brief Do nothing. The spark grid does not have this setting. */
void BattleSparkGridRoot::func_slot9C()
{
}

/** @brief Do nothing. The spark grid does not have this setting. */
void BattleSparkGridRoot::func_slotA0()
{
}

/** @brief Do nothing. The spark grid does not have this setting. */
void BattleSparkGridRoot::func_slotA4()
{
}

/**
 * @brief Return zero. The spark grid does not have this value.
 * @param grid Grid.
 * @return Always zero.
 */
s32 func_003CDDA0(void* grid)
{
    return 0;
}

/** @brief Do nothing. The spark grid does not have this setting. */
void BattleSparkGridRoot::func_slotAC()
{
}

/**
 * @brief Return zero. The spark grid does not have this value.
 * @param grid Grid.
 * @return Always zero.
 */
s32 func_003CDDC0(void* grid)
{
    return 0;
}

/** @brief Do nothing. The spark grid does not have this setting. */
void BattleSparkGridRoot::func_slotB8()
{
}

/**
 * @brief Return zero. The spark grid does not have this value.
 * @param grid Grid.
 * @return Always zero.
 */
float func_003CDDE0(void* grid)
{
    return 0.0f;
}

/** @brief Do nothing. The spark grid does not have this setting. */
void BattleSparkGridRoot::func_slot40()
{
}

/** @brief Do nothing. The spark grid does not have this setting. */
void BattleSparkGridRoot::func_slot44()
{
}

/**
 * @brief Return zero. The spark grid does not have this value.
 * @param grid Grid.
 * @return Always zero.
 */
s32 func_003CDE10(void* grid)
{
    return 0;
}

/** @brief Do nothing. The spark grid does not have this setting. */
void BattleSparkGridRoot::func_slot68()
{
}

/**
 * @brief Return zero. The spark grid does not have this value.
 * @param grid Grid.
 * @return Always zero.
 */
s32 func_003CDE30(void* grid)
{
    return 0;
}

/** @brief Do nothing. The spark grid does not have this setting. */
void BattleSparkGridRoot::func_slot70()
{
}

/**
 * @brief Return zero. The spark grid does not have this value.
 * @param grid Grid.
 * @return Always zero.
 */
float func_003CDE50(void* grid)
{
    return 0.0f;
}

struct Battle3D2B10Object
{
    s32 unk00;
    s8 unk04;
    u8 unk05[0x3];
    s32 unk08;
    u8 unk0c[0x8];
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    s32 unk20;
    s32 unk24;
};

/**
 * @brief Start a laser grid without memory for cells.
 * @param self Grid.
 * @return The grid.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003CDE60(Battle3D2B10Object* self)
{
    self->unk00 = (s32)D_1575F0;
    self->unk00 = (s32)D_167C78;
    self->unk00 = (s32)D_16A810;
    self->unk08 = 0;
    self->unk00 = (s32)D_16A740;
    self->unk04 = 0;
    self->unk14 = 0;
    self->unk18 = 0;
    self->unk1c = 0;
    self->unk20 = 0;
    self->unk24 = 0;
    return self;
}

struct Battle3D2B70Object2
{
    s32 unk00;
    u8 unk04[0x14];
    BattlePoolCell3A5B50* unk18;
    BattleGridBitset* unk1c;
    u8 unk20[0x4];
    BattlePoolRowElement* unk24;
};

/**
 * @brief Free the cells of a laser grid, their bit set and their points, and destroy it.
 * @param self Grid.
 * @param delete_flag Positive to free the memory too.
 * @return The grid.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003CDEC0(Battle3D2B70Object2* self, s16 delete_flag)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16A740;
        delete[] self->unk18;
        delete self->unk1c;
        delete[] self->unk24;

        if (self != 0)
        {
            self->unk00 = (s32)D_16A810;

            if (self != 0)
            {
                self->unk00 = (s32)D_167C78;

                if (self != 0)
                {
                    self->unk00 = (s32)D_1575F0;
                }
            }
        }

        if (delete_flag > 0)
        {
            func_00446630(self);
        }
    }

    return self;
}

/**
 * @brief Reallocate the pool's cells, bit set and rows for a new size.
 * @param self Pool.
 * @param cell_count Cell count.
 * @param columns Row elements per cell plus one.
 */
void resize_laser_grid_base(BattlePool<BattlePoolCell3A5B50>* self, s32 cell_count, s32 columns)
{
    resize_pool(self, cell_count, columns, D_3EA860, 236, 243, 261, 278);
}

/**
 * @brief Get a cell of the laser grid.
 * @param grid Grid.
 * @param index Index of the cell.
 * @return Address of the cell.
 */
u8* get_laser_grid_cell(u8* grid, s32 index)
{
    return *(u8**)(grid + 0x14) + index * 192;
}

/**
 * @brief Get one of the later points of a cell in the laser grid.
 * @param grid Grid.
 * @param row Index of the cell.
 * @param column Index of the point, after the first one.
 * @return Address of the point.
 */
u8* get_laser_grid_point(u8* grid, s32 row, s32 column)
{
    s32 stride = *(s32*)(grid + 0x10) - 1;
    u8* points = *(u8**)(grid + 0x20);
    return points + (row * stride + column) * 64;
}

/**
 * @brief Return how many cells the laser grid has room for.
 * @param grid Grid.
 * @return Number of cells.
 */
u32 get_laser_grid_cell_count(u8* grid)
{
    return *(u32*)(grid + 0xC);
}

/**
 * @brief Return how many points each cell of the laser grid has.
 * @param grid Grid.
 * @return Number of points.
 */
u32 get_laser_grid_columns(u8* grid)
{
    return *(u32*)(grid + 0x10);
}

/**
 * @brief Return the bits of the features that the cells of the laser grid have.
 * @param grid Grid.
 * @return Always three.
 */
s32 func_003CE570(void* grid)
{
    return 35;
}

/** Partial receiver callback interface with a method at offset 0x58. */
class FieldCallbackDispatch58
{
public:
    virtual void slot08();

    virtual void slot0c();

    virtual void slot10();

    virtual void slot14();

    virtual void slot18();

    virtual void slot1c();

    virtual void slot20();

    virtual void slot24();

    virtual void slot28();

    virtual void slot2c();

    virtual void slot30();

    virtual void slot34();

    virtual void slot38();

    virtual void slot3c();

    virtual void slot40();

    virtual void slot44();

    virtual void slot48();

    virtual void slot4c();

    virtual void slot50();

    virtual void slot54();

    virtual void callback(u32 first, u32 second);
};

#pragma push
#pragma inline_depth(6)
/**
 * @brief Take the size of another grid and make room for as many cells in the laser grid.
 * @param grid Grid.
 * @param source Grid to copy the size from.
 */
void copy_laser_grid_settings(void* grid, const void* source)
{
    u32* grid_words = (u32*)grid;
    const u32* source_words = (const u32*)source;
    grid_words[3] = source_words[3];
    grid_words[4] = source_words[4];
    ((FieldCallbackDispatch58*)grid)->callback(grid_words[3], grid_words[4]);
}
#pragma pop

#pragma push
#pragma inline_depth(6)
/** @brief Start without memory for cells. */
FieldDebrisParticleArray::FieldDebrisParticleArray()
{
    track_bounds = 0;
    cells = 0;
    cell_storage = 0;
    live_cells = 0;
    sub_elements = 0;
    sub_element_storage = 0;
}
#pragma pop

/**
 * @brief Get a cell of the alternate elastic line grid.
 * @param grid Grid.
 * @param index Index of the cell.
 * @return Address of the cell.
 */
u8* get_elastic_line_alternate_grid_cell(u8* grid, s32 index)
{
    return *(u8**)(grid + 0x14) + index * 192;
}

/**
 * @brief Get one of the later points of a cell in the alternate elastic line grid.
 * @param grid Grid.
 * @param row Index of the cell.
 * @param column Index of the point, after the first one.
 * @return Address of the point.
 */
u8* get_elastic_line_alternate_grid_point(u8* grid, s32 row, s32 column)
{
    s32 stride = *(s32*)(grid + 0x10) - 1;
    u8* points = *(u8**)(grid + 0x20);
    return points + (row * stride + column) * 64;
}

/**
 * @brief Return the bits that tell which cells of the alternate elastic line grid are in use.
 * @param grid Grid.
 * @return Address of the bit set.
 */
u32 get_elastic_line_alternate_grid_live_cells(u8* grid)
{
    return *(u32*)(grid + 0x1C);
}

/**
 * @brief Return how many cells the alternate elastic line grid has room for.
 * @param grid Grid.
 * @return Number of cells.
 */
u32 get_elastic_line_alternate_grid_cell_count(u8* grid)
{
    return *(u32*)(grid + 0xC);
}

/**
 * @brief Return how many points each cell of the alternate elastic line grid has.
 * @param grid Grid.
 * @return Number of points.
 */
u32 get_elastic_line_alternate_grid_columns(u8* grid)
{
    return *(u32*)(grid + 0x10);
}

/**
 * @brief Return the bits of the features that the cells of the alternate elastic line grid have.
 * @param grid Grid.
 * @return Always three.
 */
s32 func_003CE690(void* grid)
{
    return 35;
}

/**
 * @brief Return whether the alternate elastic line grid has memory for its cells.
 * @return One if it has.
 */
s32 BattleElasticLineAlternateGridRoot::func_slotC0()
{
    u8* grid = (u8*)this;
    return *(u32*)(grid + 0x14) != 0;
}

#pragma push
#pragma inline_depth(6)
/**
 * @brief Take the size of another grid and make room for as many cells in the alternate elastic line grid.
 * @param grid Grid.
 * @param source Grid to copy the size from.
 */
void copy_elastic_line_alternate_grid_settings(void* grid, const void* source)
{
    u32* grid_words = (u32*)grid;
    const u32* source_words = (const u32*)source;
    grid_words[3] = source_words[3];
    grid_words[4] = source_words[4];
    ((FieldCallbackDispatch58*)grid)->callback(grid_words[3], grid_words[4]);
}
#pragma pop

/** @brief Start without memory for cells. */
FieldFootstepDustParticleArray::FieldFootstepDustParticleArray()
{
    track_bounds = 0;
    cells = 0;
    cell_storage = 0;
    live_cells = 0;
    sub_elements = 0;
    sub_element_storage = 0;
}

/** Battle particle pool with 0x90-byte cells, with vtable D_16A5A0 in main data. */
class BattleParticlePool : public FieldGrid
{
public:
    virtual ~BattleParticlePool();

    virtual void* row_at(s32 index);

    virtual void* cell_at(s32 row, s32 column);

    virtual FieldGridBitset* get_live_cells();

    virtual s32 get_cell_count();

    virtual s32 get_columns();

    virtual u32 feature_mask();

    virtual float get_particle_size();

    virtual void resize(s32 cell_count, s32 columns);

    BattlePoolCell3D58C0* cells;
    BattlePoolCell3D58C0* cell_storage;
    FieldGridBitset* live_cells;
    BattlePoolRowElement* rows;
    BattlePoolRowElement* row_storage;
};

/**
 * @brief Get a cell.
 * @param index Cell index.
 * @return The cell.
 */
void* BattleParticlePool::row_at(s32 index)
{
    return &cells[index];
}

/**
 * @brief Get one of a cell's row elements.
 * @param row Cell index.
 * @param column Element index within the cell's row.
 * @return The element.
 */
void* BattleParticlePool::cell_at(s32 row, s32 column)
{
    return &rows[row * (columns - 1) + column];
}

/**
 * @brief Get the bit set of live cells.
 * @return The bit set.
 */
FieldGridBitset* BattleParticlePool::get_live_cells()
{
    return live_cells;
}

/**
 * @brief Get the cell count.
 * @return Cell count.
 */
s32 BattleParticlePool::get_cell_count()
{
    return cell_count;
}

/**
 * @brief Get the column count: the cell plus its row elements.
 * @return Column count.
 */
s32 BattleParticlePool::get_columns()
{
    return columns;
}

/**
 * @brief Report which cell features the cells carry.
 * @return Feature bits.
 */
u32 BattleParticlePool::feature_mask()
{
    return 1;
}

#pragma push
#pragma inline_depth(6)
/**
 * @brief Copy another grid's size and reallocate this grid to match.
 * @param other Grid whose size is copied.
 */
void FieldDebrisParticleArray::copy_settings(const FieldDebrisParticleArray* other)
{
    cell_count = other->cell_count;
    columns = other->columns;
    resize(cell_count, columns);
}
#pragma pop

struct Battle3D34B0Object
{
    s32 unk00;
    s8 unk04;
    u8 unk05[0x3];
    s32 unk08;
    u8 unk0c[0x8];
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    s32 unk20;
    s32 unk24;
};

/**
 * @brief Start a breath grid without memory for cells.
 * @param self Grid.
 * @return The grid.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003CE810(Battle3D34B0Object* self)
{
    self->unk00 = (s32)D_1575F0;
    self->unk00 = (s32)D_167C78;
    self->unk00 = (s32)D_16A810;
    self->unk08 = 0;
    self->unk00 = (s32)D_16A4D0;
    self->unk04 = 0;
    self->unk14 = 0;
    self->unk18 = 0;
    self->unk1c = 0;
    self->unk20 = 0;
    self->unk24 = 0;
    return self;
}

/** @brief Free the cells, their bit set and their points. */
FieldPrecipitationCellArray::~FieldPrecipitationCellArray()
{
    delete[] cell_storage;
    delete live_cells;
    delete[] sub_element_storage;
}

/**
 * @brief Reallocate the pool's cells, bit set and rows for a new size.
 * @param self Pool.
 * @param cell_count Cell count.
 * @param columns Row elements per cell plus one.
 */
void resize_breath_grid_base(BattlePool<BattlePoolCell3B8FD0>* self, s32 cell_count, s32 columns)
{
    resize_pool(self, cell_count, columns, D_3EA860, 236, 243, 261, 278);
}

/**
 * @brief Get a cell of the breath grid.
 * @param grid Grid.
 * @param index Index of the cell.
 * @return Address of the cell.
 */
u8* get_breath_grid_cell(u8* grid, s32 index)
{
    return *(u8**)(grid + 0x14) + index * 192;
}

/**
 * @brief Get one of the later points of a cell in the breath grid.
 * @param grid Grid.
 * @param row Index of the cell.
 * @param column Index of the point, after the first one.
 * @return Address of the point.
 */
u8* get_breath_grid_point(u8* grid, s32 row, s32 column)
{
    s32 stride = *(s32*)(grid + 0x10) - 1;
    u8* points = *(u8**)(grid + 0x20);
    return points + (row * stride + column) * 64;
}

/**
 * @brief Return how many cells the breath grid has room for.
 * @param grid Grid.
 * @return Number of cells.
 */
u32 get_breath_grid_cell_count(u8* grid)
{
    return *(u32*)(grid + 0xC);
}

/**
 * @brief Return how many points each cell of the breath grid has.
 * @param grid Grid.
 * @return Number of points.
 */
u32 get_breath_grid_columns(u8* grid)
{
    return *(u32*)(grid + 0x10);
}

/**
 * @brief Return the bits of the features that the cells of the breath grid have.
 * @param grid Grid.
 * @return Always three.
 */
s32 func_003CEF20(void* grid)
{
    return 35;
}

class Battle3D3BC0Object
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

    virtual void func_slot58(s32 value0, s32 value1);

    u8 unk04[0x8];
    s32 unk0c;
    s32 unk10;
};

struct Battle3D3BC0Object2
{
    u8 unk00[0xC];
    s32 unk0c;
    s32 unk10;
};

/**
 * @brief Take the size of another grid and make room for as many cells in the breath grid.
 * @param self Grid.
 * @param source Grid to copy the size from.
 */
void copy_breath_grid_settings(Battle3D3BC0Object* self, Battle3D3BC0Object2* source)
{
    self->unk0c = source->unk0c;
    self->unk10 = source->unk10;
    self->func_slot58(self->unk0c, self->unk10);
}

struct Battle3D23B0Object
{
    s32 unk00;
    s8 unk04;
    u8 unk05[0x3];
    s32 unk08;
    u8 unk0c[0x8];
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    s32 unk20;
    s32 unk24;
};

/**
 * @brief Start a thunder grid without memory for cells.
 * @param self Grid.
 * @return The grid.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003CEF70(Battle3D23B0Object* self)
{
    self->unk00 = (s32)D_1575F0;
    self->unk00 = (s32)D_167C78;
    self->unk00 = (s32)D_16A810;
    self->unk08 = 0;
    self->unk00 = (s32)D_16A400;
    self->unk04 = 0;
    self->unk14 = 0;
    self->unk18 = 0;
    self->unk1c = 0;
    self->unk20 = 0;
    self->unk24 = 0;
    return self;
}

struct Battle3D2410Object2
{
    s32 unk00;
    u8 unk04[0x14];
    BattlePoolCell16DCC8* unk18;
    BattleGridBitset* unk1c;
    u8 unk20[0x4];
    BattlePoolRowElement* unk24;
};

/**
 * @brief Free the cells of a thunder grid, their bit set and their points, and destroy it.
 * @param self Grid.
 * @param delete_flag Positive to free the memory too.
 * @return The grid.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003CEFD0(Battle3D2410Object2* self, s16 delete_flag)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16A400;
        delete[] self->unk18;
        delete self->unk1c;
        delete[] self->unk24;

        if (self != 0)
        {
            self->unk00 = (s32)D_16A810;

            if (self != 0)
            {
                self->unk00 = (s32)D_167C78;

                if (self != 0)
                {
                    self->unk00 = (s32)D_1575F0;
                }
            }
        }

        if (delete_flag > 0)
        {
            func_00446630(self);
        }
    }

    return self;
}

/**
 * @brief Reallocate the pool's cells, bit set and rows for a new size.
 * @param self Pool.
 * @param cell_count Cell count.
 * @param columns Row elements per cell plus one.
 */
void resize_thunder_grid_base(BattlePool<BattlePoolCell16DCC8>* self, s32 cell_count, s32 columns)
{
    resize_pool(self, cell_count, columns, D_3EA860, 236, 243, 261, 278);
}

/**
 * @brief Get a cell of the thunder grid.
 * @param grid Grid.
 * @param index Index of the cell.
 * @return Address of the cell.
 */
u8* get_thunder_grid_cell(u8* grid, s32 index)
{
    return *(u8**)(grid + 0x14) + index * 240;
}

/**
 * @brief Get one of the later points of a cell in the thunder grid.
 * @param grid Grid.
 * @param row Index of the cell.
 * @param column Index of the point, after the first one.
 * @return Address of the point.
 */
u8* get_thunder_grid_point(u8* grid, s32 row, s32 column)
{
    s32 stride = *(s32*)(grid + 0x10) - 1;
    u8* points = *(u8**)(grid + 0x20);
    return points + (row * stride + column) * 64;
}

/**
 * @brief Return the bits that tell which cells of the thunder grid are in use.
 * @param grid Grid.
 * @return Address of the bit set.
 */
u32 get_thunder_grid_live_cells(u8* grid)
{
    return *(u32*)(grid + 0x1C);
}

/**
 * @brief Return how many cells the thunder grid has room for.
 * @param grid Grid.
 * @return Number of cells.
 */
u32 get_thunder_grid_cell_count(u8* grid)
{
    return *(u32*)(grid + 0xC);
}

/**
 * @brief Return how many points each cell of the thunder grid has.
 * @param grid Grid.
 * @return Number of points.
 */
u32 get_thunder_grid_columns(u8* grid)
{
    return *(u32*)(grid + 0x10);
}

/**
 * @brief Return the bits of the features that the cells of the thunder grid have.
 * @param grid Grid.
 * @return Always three.
 */
s32 func_003CF690(void* grid)
{
    return 35;
}

class Battle3D2AD0Object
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

    virtual void func_slot58(s32 value0, s32 value1);

    u8 unk04[0x8];
    s32 unk0c;
    s32 unk10;
};

struct Battle3D2AD0Object2
{
    u8 unk00[0xC];
    s32 unk0c;
    s32 unk10;
};

/**
 * @brief Take the size of another grid and make room for as many cells in the thunder grid.
 * @param self Grid.
 * @param source Grid to copy the size from.
 */
void copy_thunder_grid_settings(Battle3D2AD0Object* self, Battle3D2AD0Object2* source)
{
    self->unk0c = source->unk0c;
    self->unk10 = source->unk10;
    self->func_slot58(self->unk0c, self->unk10);
}

#pragma push
#pragma inline_depth(7)
/** @brief Start without memory for cells. */
FieldGrid60::FieldGrid60()
{
    track_bounds = 0;
    cells = 0;
    cell_storage = 0;
    active = 0;
    rows = 0;
    row_storage = 0;
}
#pragma pop

struct Battle3D3C60Object2
{
    s32 unk00;
    u8 unk04[0x14];
    BattlePoolCell3BE550* unk18;
    BattleGridBitset* unk1c;
    u8 unk20[0x4];
    BattlePoolRowElement* unk24;
};

/**
 * @brief Free the cells of a tail line grid, their bit set and their points, and destroy it.
 * @param self Grid.
 * @param delete_flag Positive to free the memory too.
 * @return The grid.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003CF740(Battle3D3C60Object2* self, s16 delete_flag)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16A330;
        delete[] self->unk18;
        delete self->unk1c;
        delete[] self->unk24;

        if (self != 0)
        {
            self->unk00 = (s32)D_16A810;

            if (self != 0)
            {
                self->unk00 = (s32)D_167C78;

                if (self != 0)
                {
                    self->unk00 = (s32)D_1575F0;
                }
            }
        }

        if (delete_flag > 0)
        {
            func_00446630(self);
        }
    }

    return self;
}

/**
 * @brief Reallocate the pool's cells, bit set and rows for a new size.
 * @param self Pool.
 * @param cell_count Cell count.
 * @param columns Row elements per cell plus one.
 */
void resize_tail_line_grid_base(BattlePool<BattlePoolCell3BE550>* self, s32 cell_count, s32 columns)
{
    resize_pool(self, cell_count, columns, D_3EA860, 236, 243, 261, 278);
}

/**
 * @brief Get a cell of the tail line grid.
 * @param grid Grid.
 * @param index Index of the cell.
 * @return Address of the cell.
 */
u8* get_tail_line_grid_cell(u8* grid, s32 index)
{
    return *(u8**)(grid + 0x14) + index * 128;
}

/**
 * @brief Get one of the later points of a cell in the tail line grid.
 * @param grid Grid.
 * @param row Index of the cell.
 * @param column Index of the point, after the first one.
 * @return Address of the point.
 */
u8* get_tail_line_grid_point(u8* grid, s32 row, s32 column)
{
    s32 stride = *(s32*)(grid + 0x10) - 1;
    u8* points = *(u8**)(grid + 0x20);
    return points + (row * stride + column) * 64;
}

/**
 * @brief Return how many cells the tail line grid has room for.
 * @param grid Grid.
 * @return Number of cells.
 */
u32 get_tail_line_grid_cell_count(u8* grid)
{
    return *(u32*)(grid + 0xC);
}

/**
 * @brief Return how many points each cell of the tail line grid has.
 * @param grid Grid.
 * @return Number of points.
 */
u32 get_tail_line_grid_columns(u8* grid)
{
    return *(u32*)(grid + 0x10);
}

/**
 * @brief Return the bits of the features that the cells of the tail line grid have.
 * @param grid Grid.
 * @return Always three.
 */
s32 func_003CFDD0(void* grid)
{
    return 35;
}

#pragma push
#pragma inline_depth(6)
/**
 * @brief Take the size of another grid and make room for as many cells in the tail line grid.
 * @param grid Grid.
 * @param source Grid to copy the size from.
 */
void copy_tail_line_grid_settings(void* grid, const void* source)
{
    u32* grid_words = (u32*)grid;
    const u32* source_words = (const u32*)source;
    grid_words[3] = source_words[3];
    grid_words[4] = source_words[4];
    ((FieldCallbackDispatch58*)grid)->callback(grid_words[3], grid_words[4]);
}
#pragma pop

struct Battle3D4330Object
{
    s32 unk00;
    s8 unk04;
    u8 unk05[0x3];
    s32 unk08;
    u8 unk0c[0x8];
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    s32 unk20;
    s32 unk24;
};

/**
 * @brief Start a tiled spark grid without memory for cells.
 * @param self Grid.
 * @return The grid.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003CFE20(Battle3D4330Object* self)
{
    self->unk00 = (s32)D_1575F0;
    self->unk00 = (s32)D_167C78;
    self->unk00 = (s32)D_16A810;
    self->unk08 = 0;
    self->unk00 = (s32)D_16A260;
    self->unk04 = 0;
    self->unk14 = 0;
    self->unk18 = 0;
    self->unk1c = 0;
    self->unk20 = 0;
    self->unk24 = 0;
    return self;
}

/**
 * @brief Get a cell of the tiled spark grid.
 * @param grid Grid.
 * @param index Index of the cell.
 * @return Address of the cell.
 */
u8* get_spark_tiled_grid_cell(u8* grid, s32 index)
{
    return *(u8**)(grid + 0x14) + index * 272;
}

/**
 * @brief Get one of the later points of a cell in the tiled spark grid.
 * @param grid Grid.
 * @param row Index of the cell.
 * @param column Index of the point, after the first one.
 * @return Address of the point.
 */
u8* get_spark_tiled_grid_point(u8* grid, s32 row, s32 column)
{
    s32 stride = *(s32*)(grid + 0x10) - 1;
    u8* points = *(u8**)(grid + 0x20);
    return points + (row * stride + column) * 64;
}

/**
 * @brief Return the bits that tell which cells of the tiled spark grid are in use.
 * @param grid Grid.
 * @return Address of the bit set.
 */
u32 get_spark_tiled_grid_live_cells(u8* grid)
{
    return *(u32*)(grid + 0x1C);
}

/**
 * @brief Return how many cells the tiled spark grid has room for.
 * @param grid Grid.
 * @return Number of cells.
 */
u32 get_spark_tiled_grid_cell_count(u8* grid)
{
    return *(u32*)(grid + 0xC);
}

/**
 * @brief Return how many points each cell of the tiled spark grid has.
 * @param grid Grid.
 * @return Number of points.
 */
u32 get_spark_tiled_grid_columns(u8* grid)
{
    return *(u32*)(grid + 0x10);
}

/**
 * @brief Return the bits of the features that the cells of the tiled spark grid have.
 * @param grid Grid.
 * @return Always three.
 */
s32 func_003CFEF0(void* grid)
{
    return 35;
}

/**
 * @brief Return whether the tiled spark grid has memory for its cells.
 * @return One if it has.
 */
s32 BattleSparkTiledGridRoot::func_slotC0()
{
    u8* grid = (u8*)this;
    return *(u32*)(grid + 0x14) != 0;
}

#pragma push
#pragma inline_depth(6)
/**
 * @brief Take the size of another grid and make room for as many cells in the tiled spark grid.
 * @param grid Grid.
 * @param source Grid to copy the size from.
 */
void copy_spark_tiled_grid_settings(void* grid, const void* source)
{
    u32* grid_words = (u32*)grid;
    const u32* source_words = (const u32*)source;
    grid_words[3] = source_words[3];
    grid_words[4] = source_words[4];
    ((FieldCallbackDispatch58*)grid)->callback(grid_words[3], grid_words[4]);
}
#pragma pop

struct Battle3D4460Object
{
    s32 unk00;
    s8 unk04;
    u8 unk05[0x3];
    s32 unk08;
    u8 unk0c[0x8];
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    s32 unk20;
    s32 unk24;
};

/**
 * @brief Start a spark grid without memory for cells.
 * @param self Grid.
 * @return The grid.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003CFF50(Battle3D4460Object* self)
{
    self->unk00 = (s32)D_1575F0;
    self->unk00 = (s32)D_167C78;
    self->unk00 = (s32)D_16A810;
    self->unk08 = 0;
    self->unk00 = (s32)D_16A190;
    self->unk04 = 0;
    self->unk14 = 0;
    self->unk18 = 0;
    self->unk1c = 0;
    self->unk20 = 0;
    self->unk24 = 0;
    return self;
}

struct Battle3D44C0Object2
{
    s32 unk00;
    u8 unk04[0x14];
    BattlePoolCell3D64E0* unk18;
    BattleGridBitset* unk1c;
    u8 unk20[0x4];
    BattlePoolRowElement* unk24;
};

/**
 * @brief Free the cells of a spark grid, their bit set and their points, and destroy it.
 * @param self Grid.
 * @param delete_flag Positive to free the memory too.
 * @return The grid.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003CFFB0(Battle3D44C0Object2* self, s16 delete_flag)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16A190;
        delete[] self->unk18;
        delete self->unk1c;
        delete[] self->unk24;

        if (self != 0)
        {
            self->unk00 = (s32)D_16A810;

            if (self != 0)
            {
                self->unk00 = (s32)D_167C78;

                if (self != 0)
                {
                    self->unk00 = (s32)D_1575F0;
                }
            }
        }

        if (delete_flag > 0)
        {
            func_00446630(self);
        }
    }

    return self;
}

/**
 * @brief Reallocate the pool's cells, bit set and rows for a new size.
 * @param self Pool.
 * @param cell_count Cell count.
 * @param columns Row elements per cell plus one.
 */
void resize_spark_grid_base(BattlePool<BattlePoolCell3D64E0>* self, s32 cell_count, s32 columns)
{
    resize_pool(self, cell_count, columns, D_3EA860, 236, 243, 261, 278);
}

/**
 * @brief Get a cell of the spark grid.
 * @param grid Grid.
 * @param index Index of the cell.
 * @return Address of the cell.
 */
u8* get_spark_grid_cell(u8* grid, s32 index)
{
    return *(u8**)(grid + 0x14) + index * 224;
}

/**
 * @brief Get one of the later points of a cell in the spark grid.
 * @param grid Grid.
 * @param row Index of the cell.
 * @param column Index of the point, after the first one.
 * @return Address of the point.
 */
u8* get_spark_grid_point(u8* grid, s32 row, s32 column)
{
    s32 stride = *(s32*)(grid + 0x10) - 1;
    u8* points = *(u8**)(grid + 0x20);
    return points + (row * stride + column) * 64;
}

/**
 * @brief Return the bits that tell which cells of the spark grid are in use.
 * @param grid Grid.
 * @return Address of the bit set.
 */
u32 get_spark_grid_live_cells(u8* grid)
{
    return *(u32*)(grid + 0x1C);
}

/**
 * @brief Return how many cells the spark grid has room for.
 * @param grid Grid.
 * @return Number of cells.
 */
u32 get_spark_grid_cell_count(u8* grid)
{
    return *(u32*)(grid + 0xC);
}

/**
 * @brief Return how many points each cell of the spark grid has.
 * @param grid Grid.
 * @return Number of points.
 */
u32 get_spark_grid_columns(u8* grid)
{
    return *(u32*)(grid + 0x10);
}

/**
 * @brief Return the bits of the features that the cells of the spark grid have.
 * @param grid Grid.
 * @return Always three.
 */
s32 func_003D0670(void* grid)
{
    return 1;
}

#pragma push
#pragma optimization_level 4
/**
 * @brief Copy another grid's size and resize this grid to match.
 * @param source Grid to copy.
 */
void LibGridB0::copy_settings(const LibClass173A40* source)
{
    cell_count = source->cell_count;
    columns = source->columns;
    resize(cell_count, columns);
}
#pragma pop

/**
 * @brief Reallocate the pool's cells, bit set and rows for a new size.
 * @param self Pool.
 * @param cell_count Cell count.
 * @param columns Row elements per cell plus one.
 */
void resize_spark_tiled_grid_base(BattlePool<BattlePoolCell3D5120>* self, s32 cell_count, s32 columns)
{
    resize_pool(self, cell_count, columns, D_3EA860, 236, 243, 261, 278);
}

#pragma push
#pragma inline_depth(7)
/** @brief Leave the cell unset. The grid fills it when it is used. */
BattlePoolCell3D5120::BattlePoolCell3D5120()
{
}
#pragma pop

#pragma push
#pragma inline_depth(7)
/** @brief Destroy the cell. */
BattlePoolCell3D5120::~BattlePoolCell3D5120()
{
}
#pragma pop

struct Battle3D5280Object2
{
    s32 unk00;
    u8 unk04[0x14];
    BattlePoolCell3D5120* unk18;
    BattleGridBitset* unk1c;
    u8 unk20[0x4];
    BattlePoolRowElement* unk24;
};

/**
 * @brief Free the cells of a tiled spark grid, their bit set and their points, and destroy it.
 * @param self Grid.
 * @param delete_flag Positive to free the memory too.
 * @return The grid.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003D0D80(Battle3D5280Object2* self, s16 delete_flag)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16A260;
        delete[] self->unk18;
        delete self->unk1c;
        delete[] self->unk24;

        if (self != 0)
        {
            self->unk00 = (s32)D_16A810;

            if (self != 0)
            {
                self->unk00 = (s32)D_167C78;

                if (self != 0)
                {
                    self->unk00 = (s32)D_1575F0;
                }
            }
        }

        if (delete_flag > 0)
        {
            func_00446630(self);
        }
    }

    return self;
}

/**
 * @brief Reallocate the pool's cells, bit set and rows for a new size.
 * @param self Pool.
 * @param cell_count Cell count.
 * @param columns Row elements per cell plus one.
 */
void resize_elastic_line_grid_base(BattlePool<BattlePoolCell3D58C0>* self, s32 cell_count, s32 columns)
{
    resize_pool(self, cell_count, columns, D_3EA860, 236, 243, 261, 278);
}

#pragma push
#pragma inline_depth(7)
/** @brief Free the cells, their bit set and their points. */
BattleParticlePool::~BattleParticlePool()
{
    delete[] cell_storage;
    delete live_cells;
    delete[] row_storage;
}
#pragma pop

/**
 * @brief Reallocate the pool's cells, bit set and rows for a new size.
 * @param self Pool.
 * @param cell_count Cell count.
 * @param columns Row elements per cell plus one.
 */
void resize_elastic_line_alternate_grid_base(BattlePool<BattlePoolCell3D5FE0>* self, s32 cell_count, s32 columns)
{
    resize_pool(self, cell_count, columns, D_3EA860, 236, 243, 261, 278);
}

#pragma push
#pragma inline_depth(7)
/** @brief Leave the cell unset. The grid fills it when it is used. */
BattlePoolCell3D5FE0::BattlePoolCell3D5FE0()
{
}
#pragma pop

#pragma push
#pragma inline_depth(7)
/** @brief Destroy the cell. */
BattlePoolCell3D5FE0::~BattlePoolCell3D5FE0()
{
}
#pragma pop

struct Battle3D60E0Object2
{
    s32 unk00;
    u8 unk04[0x14];
    BattlePoolCell3D5FE0* unk18;
    BattleGridBitset* unk1c;
    u8 unk20[0x4];
    BattlePoolRowElement* unk24;
};

/**
 * @brief Free the cells of a alternate elastic line grid, their bit set and their points, and destroy it.
 * @param self Grid.
 * @param delete_flag Positive to free the memory too.
 * @return The grid.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003D1C00(Battle3D60E0Object2* self, s16 delete_flag)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16A670;
        delete[] self->unk18;
        delete self->unk1c;
        delete[] self->unk24;

        if (self != 0)
        {
            self->unk00 = (s32)D_16A810;

            if (self != 0)
            {
                self->unk00 = (s32)D_167C78;

                if (self != 0)
                {
                    self->unk00 = (s32)D_1575F0;
                }
            }
        }

        if (delete_flag > 0)
        {
            func_00446630(self);
        }
    }

    return self;
}

/** A corner point a strip pool writes for drawing. */
struct BattleStripPoint
{
    FieldVec4A position;
    FieldVec4A color;
    u8 unk20[0x10];
};

/** One point of a strip pool's cell. */
struct BattleStripRow
{
    u8 unk00[0x10];
    FieldVec4A position;
    FieldVec4A color;
    u8 unk30[0x10];
};

// TODO: The cells are BattlePoolCell3D64E0 and BattlePoolCell3D5120; use those once their fields are known.
/** Cell of a strip pool; size is the whole cell's size. */
template <s32 size> struct BattleStripCell
{
    u8 unk00[0x30];
    float age;
    u8 unk34[0x4];
    u8 unk38;
    u8 unk39[0x77];
    float unkb0;
    u8 unkb4[0x14];
    s32 record;
    u8 unkcc[size - 0xCC];
};

/** Pool whose cells are strips of points. */
template <class Cell> class BattleStripPool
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

    virtual BattleGridBitset* get_live_cells();

    u8 unk04[0x8];
    s32 cell_count;
    s32 columns;
    Cell* cells;
    u8 unk18[0x8];
    BattleStripRow* rows;
    u8 unk24[0xC];
    s32 mode;
    float limit;
    u8 unk38[0x4];
    u8 pause_mask;
    u8 unk3d[0x7];
    s32 cursor;
};

class BattleStripPool3D6230 : public BattleStripPool<BattleStripCell<0xE0> >
{
};

class BattleStripPool3D6540 : public BattleStripPool<BattleStripCell<0x110> >
{
};

/**
 * @brief Write the points of a pool's strips for drawing, and end the strips that reached the pool's limit.
 * @param self Pool.
 * @param capacity Most points to write.
 * @param out Receives the points.
 * @return Number of points written.
 */
template <class Cell> static inline s32 write_strips(BattleStripPool<Cell>* self, s32 capacity, BattleStripPoint* out)
{
    s32 index = self->cursor;
    s32 length = self->columns;
    s32 count = self->cell_count;
    BattleGridBitset* live_cells = self->get_live_cells();
    bool running = !has_missing_bits(g_battle->status->pause_flags, self->pause_mask);
    bool single = length == 1;
    float limit = self->limit;
    s32 mode = self->mode;
    s32 used = 0;
    Cell* cell = &self->cells[index];

    while (used < capacity && index < count)
    {
        if (cell->unk38 != 0)
        {
            s32 first = index * length;
            BattleStripRow* source = self->rows;
            source += first;

            for (s32 i = 0; i < length; i++)
            {
                FieldVec4A* position = &source->position;
                vu0_load_vf1(position);
                FieldVec4A* color = &source->color;
                source++;
                out->position = *position;
                out->color = *color;
                out++;
                vu0_extend_bounds_vf1();
            }

            float age = cell->age;
            bool finished = false;

            switch (mode)
            {
            case 1:
                if (!(age < 60.0f * limit))
                {
                    finished = true;
                }

                break;
            case 0:
                source = &self->rows[first];

                if (source->color.w <= limit)
                {
                    finished = true;
                }

                break;
            case 2:
                if (!(cell->unkb0 < limit))
                {
                    finished = true;
                }

                break;
            default:
                finished = true;
                break;
            }

            if (finished)
            {
                live_cells->clear_bit(index);

                if (cell->record >= 0)
                {
                    BattlePoolRecord39C2C0* record = (BattlePoolRecord39C2C0*)(g_battle->app->tail_lines->unk04->unk14 + (cell->record << 7));
                    record->unk7c = 1;
                    record->unk78 = 0;
                    cell->record = -1;
                }
            }

            if (running)
            {
                if (single)
                {
                    cell->age = age + g_frame_ticks;
                }
                else
                {
                    cell->age = 1.0f + age;
                }
            }

            used += length;
        }

        index++;
        cell++;
    }

    self->cursor = index;
    return used;
}

/**
 * @brief Write the points of the next strips of the spark grid for drawing.
 * @param self Grid.
 * @param capacity Most points to write.
 * @param output Points to fill.
 * @return Number of points written.
 */
s32 write_spark_grid_strips(BattleStripPool3D6230* self, s32 capacity, BattleStripPoint* output)
{
    return write_strips(self, capacity, output);
}

/**
 * @brief Write the points of the next strips of the tiled spark grid for drawing.
 * @param self Grid.
 * @param capacity Most points to write.
 * @param output Points to fill.
 * @return Number of points written.
 */
s32 write_spark_tiled_grid_strips(BattleStripPool3D6540* self, s32 capacity, BattleStripPoint* output)
{
    return write_strips(self, capacity, output);
}

/**
 * @brief Reallocate the pool's cells, bit set and rows for a new size.
 * @param self Pool.
 * @param cell_count Cell count.
 * @param columns Row elements per cell.
 */
void resize_spark_tiled_grid(BattlePool<BattlePoolCell3D5120>* self, s32 cell_count, s32 columns)
{
    resize_pool_full_rows(self, cell_count, columns, D_3EA848, 809, 817, 820, 836);
}

/**
 * @brief Reallocate the pool's cells and bit set for a new size.
 * @param self Pool.
 * @param cell_count Cell count.
 * @param columns Column count to record; the pool has no rows.
 */
void resize_elastic_line_grid(BattlePool<BattlePoolCell3D58C0>* self, s32 cell_count, s32 columns)
{
    resize_pool_cells(self, cell_count, columns, D_3EA880, 328, 336, 339);
}

/** An end point a line pool writes for drawing. */
struct BattleLinePoint
{
    FieldVec4A position;
    FieldVec4A color;
    FieldVec4A size;
};

/** What a cell of a line pool is doing. */
enum BattleLineState
{
    BATTLE_LINE_GROWING,
    BATTLE_LINE_CATCHING_UP,
    BATTLE_LINE_WAITING
};

// TODO: The cells are BattlePoolCell3D58C0 and BattlePoolCell3D5FE0; use those once their fields are known.
/** Cell of a line pool; size is the whole cell's size. */
template <s32 size> struct BattleLineCell
{
    /**
     * @brief Get the line's start.
     * @return Its start.
     */
    const FieldVec4A& get_start() const
    {
        return start;
    }

    /**
     * @brief Get the line's end.
     * @return Its end.
     */
    const FieldVec4A& get_end() const
    {
        return end;
    }

    /**
     * @brief Move the line's start.
     * @param value New start.
     */
    void set_start(const FieldVec4A& value)
    {
        start = value;
    }

    /**
     * @brief Move the line's end.
     * @param value New end.
     */
    void set_end(const FieldVec4A& value)
    {
        end = value;
    }

    u8 unk00[0x30];
    float age;
    u8 unk34[0xC];
    FieldVec4A direction;
    FieldVec4A start;
    FieldVec4A end;
    float start_speed;
    float end_speed;
    float start_width;
    float end_width;
    u8 state;
    u8 unk81[size - 0x81];
};

/** Pool whose cells are lines that grow and shrink again. */
template <class Cell> struct BattleLinePool
{
    /**
     * @brief Get the color at the start of a line.
     * @return The color.
     */
    const FieldVec4A& get_start_color() const
    {
        return start_color;
    }

    /**
     * @brief Get the color at the end of a line.
     * @return The color.
     */
    const FieldVec4A& get_end_color() const
    {
        return end_color;
    }

    /**
     * @brief Copy the color at the start of a line.
     * @return The color.
     */
    FieldVec4A copy_start_color() const
    {
        return get_start_color();
    }

    /**
     * @brief Copy the color at the end of a line.
     * @return The color.
     */
    FieldVec4A copy_end_color() const
    {
        return get_end_color();
    }

    u8 unk00[0xC];
    s32 cell_count;
    s32 columns;
    Cell* cells;
    u8 unk18[0x4];
    BattleGridBitset* live_cells;
    u8 unk20[0x10];
    s32 mode;
    float limit;
    u8 unk38[0x4];
    u8 pause_mask;
    u8 unk3d[0x7];
    s32 cursor;
    u8 unk48[0x8];
    FieldVec4A start_color;
    FieldVec4A end_color;
    float alpha_speed;
    float alpha_acceleration;
    u8 unk78[0x4];
    float end_age;
};

struct BattleLinePool3D7030 : public BattleLinePool<BattleLineCell<0x90> >
{
};

struct BattleLinePool3D7940 : public BattleLinePool<BattleLineCell<0xC0> >
{
};

/**
 * @brief Turn seconds into a number of frames.
 * @param seconds Time in seconds.
 * @return The number of frames.
 */
static inline float to_frames(float seconds)
{
    return 60.0f * seconds;
}

/**
 * @brief Write the end points of a pool's lines for drawing and move the lines on. A line's start moves until the line is
 *        long or old enough, then its end follows, or the line waits; after that its cell is given back.
 * @param self Pool.
 * @param capacity Most points to write.
 * @param output Receives the points.
 * @return Number of points written.
 */
template <class Cell> static inline s32 write_lines(BattleLinePool<Cell>* self, s32 capacity, BattleLinePoint* output)
{
    bool running = !has_missing_bits(g_battle->status->pause_flags, self->pause_mask);
    s32 index = self->cursor;
    s32 columns = self->columns;
    s32 rows = self->cell_count;
    float speed = self->alpha_speed;
    float acceleration = self->alpha_acceleration;
    s32 count = 0;

    while (count < capacity && index < rows)
    {
        if (!is_slot_used((const BattleSlotMask*)self->live_cells, index))
        {
            index++;
            continue;
        }

        Cell* cell = &self->cells[index];
        float age = cell->age;
        u8 state = cell->state;
        float seconds = to_seconds(age);
        float direction_scale = 1.0f;
        float square = seconds * seconds;
        vu0_particle_load_angle(&cell->direction);
        vu0_set_vf2(direction_scale);
        FieldVec4A end = cell->get_end();

        if (state == BATTLE_LINE_CATCHING_UP && running)
        {
            float end_speed = cell->end_speed;
            vu0_load_vf3(&end);
            vu0_set_vf4(end_speed);
            vu0_mulx_x_vf5_vf4_vf2x_mulaw_xyz_acc_vf3_one_maddx_xyz_vf5_vf10_vf5x();
            vu0_store_vf5(&end);
            cell->set_end(end);
        }

        output->position = end;
        vu0_load_vf1(output);
        FieldVec4A end_color = self->copy_end_color();
        end_color.w = ee_max(ee_min(end_color.w + (speed * seconds + acceleration * square), 255.0f), 0.0f);
        output->color = end_color;
        vu0_extend_bounds_vf1();
        FieldVec4A end_size;
        clear_vector((LibVector4*)&end_size);
        end_size.x = cell->end_width;
        output->size = end_size;
        output++;
        FieldVec4A start = cell->get_start();

        if (state == BATTLE_LINE_GROWING && running)
        {
            float start_speed = cell->start_speed;
            vu0_load_vf3(&start);
            vu0_set_vf4(start_speed);
            vu0_mulx_x_vf5_vf4_vf2x_mulaw_xyz_acc_vf3_one_maddx_xyz_vf5_vf10_vf5x();
            vu0_store_vf5(&start);
            cell->set_start(start);
        }

        output->position = start;
        vu0_load_vf1(output);
        FieldVec4A start_color = self->copy_start_color();
        start_color.w = ee_max(ee_min(start_color.w + (speed * seconds + acceleration * square), 255.0f), 0.0f);
        output->color = start_color;
        vu0_extend_bounds_vf1();
        FieldVec4A start_size;
        clear_vector((LibVector4*)&start_size);
        start_size.x = cell->start_width;
        output->size = start_size;
        output++;

        if (state == BATTLE_LINE_GROWING)
        {
            float limit = self->limit;

            switch (self->mode)
            {
            case 2:
                FieldVec4A distance = cell->get_end();
                vu0_load_vf1(&distance);
                vu0_sub_xyz_vf1_vf5_vf1();
                vu0_store_grid_frame_vector(&distance);

                if (ee_sqrt(distance.z * distance.z + (distance.x * distance.x + distance.y * distance.y)) >= limit)
                {
                    float end_speed = cell->end_speed;

                    if (end_speed > 0.0f)
                    {
                        cell->state = BATTLE_LINE_CATCHING_UP;
                    }
                    else
                    {
                        cell->state = BATTLE_LINE_WAITING;
                        self->end_age = age + ee_abs(to_frames(end_speed));
                    }
                }

                break;
            case 1:
                if (age >= to_frames(limit))
                {
                    float end_speed = cell->end_speed;

                    if (end_speed > 0.0f)
                    {
                        cell->state = BATTLE_LINE_CATCHING_UP;
                    }
                    else
                    {
                        cell->state = BATTLE_LINE_WAITING;
                        self->end_age = age + ee_abs(to_frames(end_speed));
                    }
                }

                break;
            default:
                cell->state = BATTLE_LINE_WAITING;
                self->end_age = age + ee_abs(to_frames(cell->end_speed));
                break;
            }
        }
        else if (state == BATTLE_LINE_CATCHING_UP)
        {
            FieldVec4A direction;
            vu0_particle_store_angle(&direction);
            const FieldVec4A* start = &cell->start;
            const FieldVec4A* end = &cell->end;

            if (direction.x == 0.0f || (direction.x > 0.0f && start->x <= end->x) || (direction.x < 0.0f && end->x <= start->x))
            {
                if (direction.y == 0.0f || (direction.y > 0.0f && start->y <= end->y) || (direction.y < 0.0f && end->y <= start->y))
                {
                    if (direction.z == 0.0f || (direction.z > 0.0f && start->z <= end->z) || (direction.z < 0.0f && end->z <= start->z))
                    {
                        self->live_cells->clear_bit(index);
                    }
                }
            }
        }
        else if (age > self->end_age)
        {
            self->live_cells->clear_bit(index);
        }

        if (running)
        {
            cell->age = 1.0f + age;
        }

        index++;
        count += columns;
    }

    self->cursor = index;
    return count;
}

/**
 * @brief Write the points of the next lines of the elastic line grid for drawing.
 * @param self Grid.
 * @param capacity Most points to write.
 * @param output Points to fill.
 * @return Number of points written.
 */
s32 write_elastic_line_grid_lines(BattleLinePool3D7030* self, s32 capacity, BattleLinePoint* output)
{
    return write_lines(self, capacity, output);
}

/**
 * @brief Reallocate the pool's cells and bit set for a new size.
 * @param self Pool.
 * @param cell_count Cell count.
 * @param columns Column count to record; the pool has no rows.
 */
void resize_elastic_line_alternate_grid(BattlePool<BattlePoolCell3D5FE0>* self, s32 cell_count, s32 columns)
{
    resize_pool_cells(self, cell_count, columns, D_3EA880, 328, 336, 339);
}

/**
 * @brief Write the points of the next lines of the alternate elastic line grid for drawing.
 * @param self Grid.
 * @param capacity Most points to write.
 * @param output Points to fill.
 * @return Number of points written.
 */
s32 write_elastic_line_alternate_grid_lines(BattleLinePool3D7940* self, s32 capacity, BattleLinePoint* output)
{
    return write_lines(self, capacity, output);
}

/**
 * @brief Return the particle size of a plain thunder grid.
 * @param grid Grid.
 * @return Always one.
 */
float func_003D39F0(void* grid)
{
    return 1.0f;
}

/**
 * @brief Return the particle size of a plain laser grid.
 * @param grid Grid.
 * @return Always one.
 */
float func_003D3A00(void* grid)
{
    return 1.0f;
}

/**
 * @brief Return the particle size of a plain alternate elastic line grid.
 * @param grid Grid.
 * @return Always one.
 */
float func_003D3A10(void* grid)
{
    return 1.0f;
}

/**
 * @brief Get the particle size of a pool without settings.
 * @return Always 1.0.
 */
float BattleParticlePool::get_particle_size()
{
    return 1.0f;
}

/**
 * @brief Return the particle size of a plain breath grid.
 * @param grid Grid.
 * @return Always one.
 */
float func_003D3A30(void* grid)
{
    return 1.0f;
}

/**
 * @brief Return the particle size of a plain tail line grid.
 * @return Always one.
 */
float FieldGrid60::get_particle_size()
{
    return 1.0f;
}

/**
 * @brief Return the particle size of a plain tiled spark grid.
 * @param grid Grid.
 * @return Always one.
 */
float func_003D3A50(void* grid)
{
    return 1.0f;
}

/**
 * @brief Return the particle size of a plain spark grid.
 * @param grid Grid.
 * @return Always one.
 */
float func_003D3A60(void* grid)
{
    return 1.0f;
}

#pragma push
#pragma exceptions off
#pragma pop
