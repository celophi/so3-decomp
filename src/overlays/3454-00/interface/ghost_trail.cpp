#include "overlays/3454-00/interface/ghost_trail.h"
#include "overlays/3454-00/effects/change_clut_object.h"
#include "overlays/3454-00/interface/inline_methods.h"
#include "overlays/3454-00/system/battle_setup.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_body_parts.h"

struct BattleIndexedData;

struct BattleIndexedDataBlock;

class Battle259500Object6;
class Battle259500Object7;
struct Battle259840Object;
class Battle2598D0Object;
class Battle259990Object5;
struct Battle259990Object6;
class Battle259B40Object2;
class Battle259CB0Object;
struct Battle259E20Object16;
class Battle259E20Object2;
struct Battle259E20Object3;
class Battle25A650Object;
class Battle25A650Object2;
struct BattleResetFields69020;

extern u8 D_15EA50[];
extern u8 D_15EA80[];

void func_004550F0(void* object0, s32 value1);

void func_00455150(void* object0, void* object1);

void func_00455BD0(s32 value0, s32 value1, s32 value2, float value3);

void func_00455DF0(void* object0, u8 value1, u8 value2);

s32 func_004560A0(void* object0);

void func_004A22C0(void* object0);

void func_004D6430(void* object0, void* object1);

void func_004DAB50(s32 value0);

struct Battle259500Object5
{
    u8 unk00[0x10];
};

struct Battle259500Object3
{
    Battle259500Object5 unk00[3];
    FieldVec4A unk30[10];
    FieldVec4A unkd0[10];
    FieldVec4A unk170[28];
    FieldVec4A unk330[28];
    u8 unk4f0[0x1C];
    s32 unk50c;
    u8 unk510[0x4];
    Battle259500Object6* unk514;
    Battle259500Object7* unk518;
};

struct Battle259500Object4
{
    FieldVec4A unk00;
    FieldVec4A unk10;
};

class Battle259500Object6
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(void* value0, float value1, s32 value2, s32 value3);
};

class Battle259500Object7
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(void* value0, float value1, s32 value2, s32 value3);
};

/**
 * @brief Add the newest edge to a ghost trail and compute the smooth curve through the last ten.
 * @param self Trail shape.
 * @param edge Two ends of the weapon's edge.
 */
void add_trail_point(Battle259500Object3* self, Battle259500Object4* edge)
{
    self->unk30[self->unk50c] = edge->unk00;
    self->unkd0[self->unk50c] = edge->unk10;
    reset_trail_state((BattleResetFields69020*)self->unk514);
    reset_trail_state((BattleResetFields69020*)self->unk518);
    float weight = 0.0f;

    s32 i = self->unk50c;
    FieldVec4A* first = &self->unk30[i];
    FieldVec4A* second = &self->unkd0[i];

    for (; i >= 0; i--)
    {
        self->unk514->func_slot20(first--, weight, 0, 0);
        self->unk518->func_slot20(second--, weight, 0, 0);
        weight += 1.0f;
    }

    first = &self->unk30[9];
    second = &self->unkd0[9];
    s32 end = self->unk50c + 1;

    for (i = 9; i >= end; i--)
    {
        self->unk514->func_slot20(first--, weight, 0, 0);
        self->unk518->func_slot20(second--, weight, 0, 0);
        weight += 1.0f;
    }

    ((LibVectorCurveTrackBase*)self->unk514)->compute_tangents();
    ((LibVectorCurveTrackBase*)self->unk518)->compute_tangents();
    weight = 0.0f;
    FieldVec4A* first2 = self->unk170;
    FieldVec4A* second2 = self->unk330;

    for (i = 0; i < 0x1C; i++)
    {
        FieldVec4A first_copy;
        FieldVec4A first_sample = ((LibVectorCurveTrack*)self->unk514)->sample_once(weight);
        first_copy = *first2++ = first_sample;
        FieldVec4A second_copy;
        FieldVec4A second_sample = ((LibVectorCurveTrack*)self->unk518)->sample_once(weight);
        second_copy = *second2++ = second_sample;
        weight += 0.33333334f;
    }

    self->unk50c++;

    if (self->unk50c >= 10)
    {
        self->unk50c = 0;
    }
}

struct Battle259730Object4
{
    u8 unk00[0x30];
    u8 unk30[160];
    u8 unkd0[160];
    u8 unk170[448];
    u8 unk330[476];
    s32 unk50c;
};

struct Battle259730Object5
{
    FieldVec4A unk00;
    FieldVec4A unk10;
};

/**
 * @brief Put all points of a ghost trail at one edge, so that a new trail starts without length.
 * @param self Trail shape.
 * @param edge Two ends of the weapon's edge.
 */
void reset_trail_points(Battle259730Object4* self, Battle259730Object5* edge)
{
    FieldVec4A* second = &edge->unk10;
    FieldVec4A* first_point = (FieldVec4A*)self->unk170;
    FieldVec4A* second_point = (FieldVec4A*)self->unk330;

    s32 i;

    for (i = 0; i < 0x1C; i++)
    {
        *first_point = edge->unk00;
        *second_point = *second;
        first_point++;
        second_point++;
    }

    first_point = (FieldVec4A*)self->unk30;
    second_point = (FieldVec4A*)self->unkd0;

    for (i = 0; i < 10; i++)
    {
        *first_point = edge->unk00;
        *second_point = *second;
        first_point++;
        second_point++;
    }

    self->unk50c = 0;
}

struct Battle259840Object5
{
    s32 unk00;
    Battle259840Object* unk04;
};

struct Battle259840Object
{
    FieldVec4A unk00;
    FieldVec4A unk10;
    FieldVec4A unk20;
    FieldVec4A unk30;
};

struct Battle259840Object6
{
    u8 unk00[0x10];
};

struct Battle259840Object4
{
    Battle259840Object6 unk00[79];
    u8 unk4f0[32];
    s32 unk510;
};

struct Battle259840Object2
{
    u8 unk00[0x170];
    FieldVec4A unk170;
    u8 unk180[0x1B0];
    FieldVec4A unk330;
};

struct Battle259840Object3
{
    u8 unk00[0x170];
    FieldVec4A unk170;
    u8 unk180[0x1B0];
    FieldVec4A unk330;
};

/**
 * @brief Write the curve points of a ghost trail into the vertices that are about to be drawn.
 * @param self Trail shape.
 * @param request Vertex buffer and vertex count.
 */
void write_trail_vertices(Battle259840Object4* self, Battle259840Object5* request)
{
    Battle259840Object* vertex = request->unk04;
    s32 vertex_count = request->unk00;
    s32 written_count = 0;
    s32 segment = self->unk510;

    while (written_count < vertex_count)
    {
        s32 mark = self->unk4f0[segment];

        if (mark == 0)
        {
            vertex++;
        }
        else
        {
            Battle259840Object2* previous = (Battle259840Object2*)&self->unk00[mark - 1];
            Battle259840Object3* current = (Battle259840Object3*)&self->unk00[mark];
            vertex->unk00 = previous->unk170;
            vertex->unk10 = previous->unk330;
            vertex->unk20 = current->unk170;
            vertex->unk30 = current->unk330;
            vertex++;
        }

        written_count += 4;
        segment++;
    }

    if (segment >= 0x1C)
    {
        segment = 0;
    }

    self->unk510 = segment;
}

struct Battle2598D0Object2
{
    s32 unk00;
    u8 unk04[0x510];
    Battle2598D0Object* unk514[1];
};

class Battle2598D0Object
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
};

/**
 * @brief Give the two curves back and destroy the model entry.
 * @param self Trail shape.
 * @param delete_flag Above zero to free the memory too.
 * @return The object.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* destroy_trail_shape(Battle2598D0Object2* self, s16 delete_flag)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15EA50;

        for (s32 i = 0; i < 2; i++)
        {
            Battle2598D0Object* curve = self->unk514[i];

            if (curve != 0)
            {
                curve->func_slot94();
            }
        }

        if (self != 0)
        {
            self->unk00 = (s32)D_15D380;
            func_004A8E30((s32)self, 0);
        }

        if (delete_flag > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle259990Object6
{
    s32 unk00;
    u8 unk04[0xB];
    u8 unk0f;
    u8 unk10[0x9];
    s8 unk19;
    u8 unk1a[0x156];
    FieldVec4A unk170[28];
    FieldVec4A unk330[28];
    s8 unk4f0[32];
    s32 unk510;
    Battle259990Object5* unk514[2];
};

class Battle259990Object5
{
public:
    virtual void func_slot08();

    virtual void func_slot0C(s32 value0);
};

/**
 * @brief Clear all marks.
 * @param self Owner of the marks.
 */
static inline void clear_marks(Battle259990Object6* self)
{
    s8* mark = self->unk4f0;

    for (s32 i = 0; i < 0x1C; i++)
    {
        *mark = 0;
        mark++;
    }
}

/**
 * @brief Create the shape of a ghost trail with one curve for each end of the edge.
 * @param self Trail shape.
 * @return The object.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
s32 construct_trail_shape(Battle259990Object6* self)
{
    func_004ABA60(self);
    self->unk00 = (s32)D_15EA50;
    self->unk19 = 1;
    self->unk510 = 0;
    clear_marks(self);
    FieldVec4A* first = self->unk170;
    FieldVec4A* second = self->unk330;

    for (s32 j = 0; j < 0x1C; j++)
    {
        clear_vector((LibVector4*)first);
        clear_vector((LibVector4*)second);
        first++;
        second++;
    }

    for (s32 k = 0; k < 2; k++)
    {
        Battle259990Object5* curve = (Battle259990Object5*)func_00262480(D_1B6674);

        if (curve != 0)
        {
            curve->func_slot0C(10);
            reset_trail_state((BattleResetFields69020*)curve);
            // TODO: the unsigned address stops the loop from stepping a pointer; plain indexing does not match.
            ((Battle259990Object6*)((u32)self + k * 4))->unk514[0] = curve;
        }
        else
        {
            ((Battle259990Object6*)((u32)self + k * 4))->unk514[0] = 0;
        }
    }

    self->unk0f = 0x80;
    return (s32)self;
}

struct Battle259AE0Object
{
    s32 unk00;
};

/**
 * @brief Destroy a model entry of the trail shape's base class.
 * @param self Model entry.
 * @param delete_flag Above zero to free the memory too.
 * @return The object.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00259AE0(Battle259AE0Object* self, s16 delete_flag)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15D380;
        func_004A8E30((s32)self, 0);

        if (delete_flag > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle259B40Object3
{
    u8 unk00[0x19];
    u8 unk19;
    u8 unk1a[0x2];
    float unk1c;
    float unk20;
    u8 unk24[0x4];
    Battle259B40Object2* unk28;
    Battle259500Object3* unk2c;
    u8 unk30[0x10];
    u8 unk40[1];
};

struct Battle259B40Object
{
    u8 unk00[0x54];
    float unk54;

    float get_unk54() const
    {
    return unk54;
    }

    u8 unk58[0x10];
    BattleStatus* unk68;
};

class Battle259B40Object2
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

    u8 unk04[0x66];
    u16 unk6a;
    u8 unk6c[0x504];
    FieldVec4A unk570;
};

/**
 * @brief Add the current edge to the trail, let it fade and hide it when nothing is left. It fades for good once the battle is over.
 * @param self Ghost trail.
 */
void update_ghost_trail(Battle259B40Object3* self)
{
    FieldVec4A color;

    float frame_step = ((Battle259B40Object*)g_battle)->get_unk54();

    if (self->unk19 == 0)
    {
        float opacity = self->unk20;
        float strength = self->unk1c;

        if (((Battle259B40Object*)g_battle)->unk68->phase >= 6)
        {
            opacity -= 0.07f * frame_step;

            if (opacity < 0.0f)
            {
                opacity = 0.0f;
            }
        }

        if (strength * opacity <= 0.0f)
        {
            Battle259B40Object2* model = self->unk28;
            model->unk6a |= 1;
        }
        else
        {
            strength -= 0.1f;

            if (strength < 0.0f)
            {
                strength = 0.0f;
            }

            add_trail_point(self->unk2c, (Battle259500Object4*)self->unk40);
            color.x = 1.0f;
            color.y = 1.0f;
            color.z = 1.0f;
            color.w = strength * opacity;
            Battle259B40Object2* shown_model = self->unk28;
            shown_model->unk570 = color;
            shown_model->func_slot8C();
        }

        self->unk20 = opacity;
        self->unk1c = strength;
    }

    if (((Battle259B40Object*)g_battle)->unk68->pause_flags != 0)
    {
        self->unk19 = 1;
        return;
    }

    self->unk19 = 0;
}

/** @brief Recompute the RGBA factor from the stored base and modulation factors. */
void LibTextBufferState::lib_update_color_factor()
{
    vu0_multiply_xyzw(&combined_color_factor, &base_color_factor, &color_modulation);
}

struct Battle259CB0Object2
{
    u8 unk00[0x1C];
    float unk1c;
    float unk20;
    u8 unk24[0x4];
    Battle259CB0Object* unk28;
    Battle259730Object4* unk2c;
    u8 unk30[0x10];
    FieldVec4A unk40;
    FieldVec4A unk50;
    FieldVec4A unk60;
};

struct Battle259CB0Object3
{
    FieldVec4A unk00;
    FieldVec4A unk10;
};

class Battle259CB0Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual float func_slot20(s32 value0);

    u8 unk04[0x66];
};

/**
 * @brief Move a ghost trail to the weapon's current edge. A hidden trail starts again there.
 * @param address Ghost trail.
 * @param points Two ends of the weapon's edge.
 * @param strength Strength of the trail, 0 to let it go.
 */
void set_ghost_trail_edge(s32 address, void* points, float strength)
{
    FieldVec4A second_start;
    FieldVec4A start;
    FieldVec4A relative;
    Battle259CB0Object2* trail = (Battle259CB0Object2*)address;
    Battle259CB0Object3* edge = (Battle259CB0Object3*)points;

    if (trail->unk1c <= 0.0f && !(strength <= 0.0f) && !(trail->unk20 <= 0.0f))
    {
        clear_vector((LibVector4*)&start);
        clear_vector((LibVector4*)&second_start);
        start.w = 1.0f;
        second_start.w = 1.0f;
        trail->unk60 = edge->unk00;
        reset_trail_points(trail->unk2c, (Battle259730Object5*)&start);
        Battle259CB0Object* model_flags = trail->unk28;
        model_flags = (Battle259CB0Object*)((u8*)model_flags + 0x6A);
        *(u16*)((u8*)model_flags) &= ~1;
        trail->unk28->func_slot20((s32)edge);
    }

    if (!(strength <= 0.0f))
    {
        clear_vector((LibVector4*)&relative);
        relative.w = 1.0f;
        relative = edge->unk00;
        relative.x -= trail->unk60.x;
        relative.y -= trail->unk60.y;
        relative.z -= trail->unk60.z;
        relative.w = 1.0f;
        trail->unk40 = relative;
        relative = edge->unk10;
        relative.x -= trail->unk60.x;
        relative.y -= trail->unk60.y;
        relative.z -= trail->unk60.z;
        relative.w = 1.0f;
        trail->unk50 = relative;
    }

    trail->unk1c = strength;
}

struct Battle259E20Object
{
    u8 unk00[0x44];
    FieldVec4A* unk44;
    u8 unk48[0x4];
    FieldVec4A* unk4c;
    u8 unk50[0x4];
    s32* unk54;
    u8 unk58[0x4];
    s32* unk5c;
    u8 unk60[0x20];
    s16 unk80;
};

struct Battle259E20Object10
{
    u8 unk00[0x24];
    Battle259E20Object* unk24;
    Battle259E20Object2* unk28;
    Battle259E20Object3* unk2c;
    u8 unk30[0x40];
    s32 unk70;
};

struct Battle259E20Object2Bits59d
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 6;
};

class Battle259E20Object2
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(s32 value0);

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

    u8 unk04[0x4C];
    s8 unk50;
    u8 unk51[0x19];
    u16 unk6a;
    u8 unk6c[0x164];
    s32 unk1d0;
    s32 unk1d4;
    s32 unk1d8;
    float unk1dc;
    u8 unk1e0[0x390];
    FieldVec4A unk570;
    u8 unk580[0x10];
    s32 unk590;
    u8 unk594[0x9];
    union
    {
    u8 unk59d;
    Battle259E20Object2Bits59d unk59d_bits;
    };
};

struct Battle259E20Object3
{
    u8 unk00[0x4F0];
    s8 unk4f0[1];
};

struct Battle259E20Object13
{
    u16 unk00;
    s8 unk02;
    s8 unk03;
    s8 unk04;
    s8 unk05;
    s8 unk06;
    s8 unk07;
    float unk08;
    float unk0c;
    float unk10;
    s32 unk14;
    s8 unk18;
    s8 unk19;
    s8 unk1a;
    s8 unk1b;
    s8 unk1c;
    u8 unk1d[0x3];
};

struct Battle259E20Object11
{
    s32 unk00;
    Battle259E20Object16* unk04;
};

struct Battle259E20Object16
{
    u8 unk00[0x5F0];
    s32 unk5f0;
    s32 unk5f4;
};

struct Battle259E20Object12
{
    u8 unk00[0x8];
};

s32 func_00100AC0(u32 value0, s32 value1);

/**
 * @brief Append a vertex to a mesh.
 * @param mesh Mesh to change.
 * @param position Position.
 * @param normal Normal.
 * @param texture Packed texture coordinates.
 * @param color Packed color.
 */
static inline void add_vertex(Battle259E20Object* mesh, const FieldVec4A& position, const FieldVec4A& normal, s32 texture, s32 color)
{
    *mesh->unk44 = position;
    mesh->unk44++;
    *mesh->unk4c = normal;
    mesh->unk4c++;
    *mesh->unk54++ = texture;
    *mesh->unk5c++ = color;
    mesh->unk80++;
}

/**
 * @brief Create the mesh, model and shape of a ghost trail and register the model with the renderer.
 * @param self Ghost trail.
 * @param radius Radius the mesh is culled with.
 * @return 1, or 0 if there was no memory.
 */
u8 set_up_ghost_trail(Battle259E20Object10* self, float radius)
{
    Battle259E20Object11 image_table;
    Battle259E20Object12 common_entries;
    Battle259E20Object13 draw_settings;
    FieldVec4A origin;
    FieldVec4A color;
    Battle259E20Object3* marked_shape;
    void* texture;
    s32 uv_start;
    s32 uv_end;
    s32 uv_top;
    s32 uv_bottom;
    Battle259E20Object3* shape;
    Battle259E20Object* new_mesh = (Battle259E20Object*)func_00100AC0(0xD0, 0);

    if (new_mesh != 0)
    {
        new_mesh = (Battle259E20Object*)func_004560A0(new_mesh);
    }

    self->unk24 = new_mesh;
    Battle259E20Object2* new_model = (Battle259E20Object2*)func_00100AC0(0x820, 0);

    if (new_model != 0)
    {
        new_model = (Battle259E20Object2*)func_004A85B0(new_model);
    }

    self->unk28 = new_model;
    Battle259E20Object3* new_shape = (Battle259E20Object3*)func_00100AC0(0x520, 0);

    if (new_shape != 0)
    {
        new_shape = (Battle259E20Object3*)construct_trail_shape((Battle259990Object6*)new_shape);
    }

    self->unk2c = new_shape;
    Battle259E20Object* mesh = self->unk24;

    if (mesh == 0 || self->unk28 == 0 || (shape = self->unk2c, marked_shape = shape, shape == 0))
    {
        return 0;
    }

    if (func_00455EB0(mesh, 1, 0x1C00, 4, 8) == 0)
    {
        return 0;
    }

    texture = (void*)get_effect_texture(g_battle->app->clut_changer);
    func_00455040(mesh, texture);
    func_00455DF0(mesh, 5, 1);
    draw_settings.unk00 = 0xC;
    draw_settings.unk03 = 0;
    draw_settings.unk02 = 0;
    draw_settings.unk04 = 0;
    draw_settings.unk05 = 0;
    draw_settings.unk06 = 1;
    draw_settings.unk07 = 1;
    draw_settings.unk08 = 1.0f;
    draw_settings.unk0c = 1.0f;
    draw_settings.unk10 = 0.5f;
    draw_settings.unk18 = 0;
    draw_settings.unk19 = 0;
    draw_settings.unk1a = 0;
    draw_settings.unk1b = 0;
    draw_settings.unk1c = 0;
    draw_settings.unk14 = 0;
    draw_settings.unk00 |= 0x40;
    draw_settings.unk02 = 1;
    draw_settings.unk06 = 0;
    draw_settings.unk05 = 1;

    if (texture != 0)
    {
        draw_settings.unk00 |= 0x10;
        draw_settings.unk04 = 7;
    }

    func_00455150(mesh, &draw_settings);
    clear_vector((LibVector4*)&origin);
    origin.w = 1.0f;
    s32 mark_index = 0;
    s32 color_base = 0x808080;
    set_indexed_data((CachedDescriptorF2520*)&common_entries, (BattleIndexedDataBlock*)(g_battle->status->common_file));
    Battle259E20Object16* frame;
    func_00456D60(&image_table, (void*)battle_get_indexed_entry((BattleIndexedData*)&common_entries, 3));
    s32 segment = 0;
    frame = image_table.unk04;
    uv_start = frame->unk5f0;
    uv_end = frame->unk5f4;
    uv_top = (uv_end & 0xFFFF) | (uv_start & 0xFFFF0000);
    uv_bottom = (uv_start & 0xFFFF) | (uv_end & 0xFFFF0000);

    do
    {
        s32 segments_left = 0x1C - segment;
        s32 next_segments_left = 0x1C - (segment + 1);
        color_base -= 3;
        s32 alpha = (s16)(segments_left * 160 / 0x1C);
        s32 color1 = color_base | (alpha << 0x18);
        s32 edge_alpha = (s16)(alpha - 0x10);
        s32 next_alpha = (s16)(next_segments_left * 160 / 0x1C);
        s32 color3 = color_base | (next_alpha << 0x18);

        if (edge_alpha < 0)
        {
            edge_alpha = 0;
        }

        s32 next_edge_alpha = (s16)(next_alpha - 0x10);

        if (next_edge_alpha < 0)
        {
            next_edge_alpha = 0;
        }

        func_004550F0(mesh, 4);

        if (texture != 0)
        {
            s32 color2 = color_base | (s16)edge_alpha << 0x18;
            s32 color4 = color_base | (s16)next_edge_alpha << 0x18;
            add_vertex(mesh, origin, origin, uv_start, color1);
            add_vertex(mesh, origin, origin, uv_top, color2);
            add_vertex(mesh, origin, origin, uv_bottom, color3);
            add_vertex(mesh, origin, origin, uv_end, color4);
        }
        else
        {
            s32 color2 = color_base | (s16)edge_alpha << 0x18;
            s32 color4 = color_base | (s16)next_edge_alpha << 0x18;
            add_vertex(mesh, origin, *(FieldVec4A*)0x50CAD0, 0, color1);
            add_vertex(mesh, origin, *(FieldVec4A*)0x50CAD0, 0, color2);
            add_vertex(mesh, origin, *(FieldVec4A*)0x50CAD0, 0, color3);
            add_vertex(mesh, origin, *(FieldVec4A*)0x50CAD0, 0, color4);
        }

        s8 mark = segment + 1;
        segment++;
        marked_shape->unk4f0[mark_index] = mark;
        mark_index++;
    } while (segment < 0x1C);

    self->unk70 = (s32)texture;
    func_00455BD0((s32)mesh, 1, 0, radius);
    self->unk28->func_slot20((s32)&origin);
    Battle259E20Object2* placed_model = self->unk28;
    placed_model->unk1d0 = 0;
    placed_model->unk1d4 = 0;
    placed_model->unk1d8 = 0;
    placed_model->unk1dc = 1.0f;
    func_004DAB50((s32)placed_model);
    placed_model->unk50 = 1;
    color.x = 1.0f;
    color.y = 1.0f;
    color.z = 1.0f;
    color.w = 1.0f;
    Battle259E20Object2* colored_model = self->unk28;
    colored_model->unk570 = color;
    colored_model->func_slot8C();
    Battle259E20Object2* hidden_model = self->unk28;
    hidden_model->unk6a |= 0x1001;
    ((LibUpdateList*)g_renderer)->append_node(self->unk28, -1);
    self->unk28->unk590 = 0;
    Battle259E20Object2* lit_model = self->unk28;
    lit_model->unk59d_bits.bit1 = 1;
    lit_model->unk59d_bits.bit0 = 1;
    func_004D6430(self->unk28, self->unk24);
    func_004A8DE0(self->unk2c, self->unk28, ((void*)g_update_list));
    func_004A22C0(self->unk28);
    return 1;
}

struct Battle25A600Object
{
    u8 unk00[0x28];
    s32 unk28;
};

/**
 * @brief Stop drawing a ghost trail and queue it for release.
 * @param self Ghost trail.
 */
void release_ghost_trail(Battle25A600Object* self)
{
    void* model = (void*)self->unk28;

    if (model != 0)
    {
        lib_object_detach_owner(model);
    }

    resident_enqueue_object(g_resident_release_queues, self);
}

struct Battle25A650Object3
{
    s32 unk00;
    u8 unk04[0x24];
    Battle25A650Object* unk28;
    Battle25A650Object2* unk2c;
};

class Battle25A650Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

class Battle25A650Object2
{
public:
    virtual void func_slot08(s32 value0);
};

/**
 * @brief Release the model and the shape of a ghost trail and take it off its list.
 * @param self Ghost trail.
 * @param delete_flag Above zero to free the memory too.
 * @return The object.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* destroy_ghost_trail(Battle25A650Object3* self, s16 delete_flag)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15EA80;
        Battle25A650Object* model = self->unk28;

        if (model != 0)
        {
            ((LibModelBase*)model)->release_resource();
        }

        Battle25A650Object2* shape = self->unk2c;

        if (shape != 0)
        {
            shape->func_slot08(1);
        }

        self->unk2c = 0;
        Battle25A650Object* released_model = self->unk28;

        if (released_model != 0)
        {
            released_model->func_slot10();
            self->unk28 = 0;
        }

        FlushCache(0);

        if (self != 0)
        {
            self->unk00 = (s32)D_15BE60;
            lib_object_detach_owner(self);

            if (self != 0)
            {
                self->unk00 = (s32)D_15BE50;

                if (self != 0)
                {
                    self->unk00 = (s32)D_15BE40;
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

struct Battle25A7A0Object
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    u8 unk0c[0x2];
    s8 unk0e;
    s8 unk0f;
    s32 unk10;
    s8 unk14;
    s8 unk15;
    s8 unk16;
    s8 unk17;
    u8 unk18[0x1];
    s8 unk19;
    u8 unk1a[0x2];
    s32 unk1c;
    float unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2c;
    s32 unk30;
    u8 unk34[0xC];
    FieldVec4A unk40;
    FieldVec4A unk50;
    FieldVec4A unk60;
    s32 unk70;
};

/**
 * @brief Create an empty ghost trail for an actor.
 * @param self Ghost trail.
 * @param actor Actor the trail belongs to.
 * @return The object.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* construct_ghost_trail(Battle25A7A0Object* self, void* actor)
{
    self->unk00 = (s32)D_15BE40;
    self->unk00 = (s32)D_15BE50;
    self->unk04 = 0;
    self->unk08 = 0;
    self->unk00 = (s32)D_15BE60;
    self->unk0e = 0;
    self->unk0f = 0;
    self->unk10 = 0;
    self->unk00 = (s32)D_15EA80;
    self->unk30 = (s32)actor;
    self->unk24 = 0;
    self->unk28 = 0;
    self->unk2c = 0;
    self->unk14 = 0;
    self->unk15 = 0;
    self->unk16 = 0;
    self->unk17 = 0;
    self->unk19 = 0;
    self->unk1c = 0;
    self->unk20 = 1.0f;
    clear_vector((LibVector4*)&self->unk40);
    clear_vector((LibVector4*)&self->unk50);
    clear_vector((LibVector4*)&self->unk60);
    self->unk70 = 0;
    return self;
}
