#include "overlays/3253-00/effects/battle_field_modifier.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3253-00/effects/effect_global.h"

class Battle3B1590Object;
class Battle3B15E0Object18;
class Battle3B15E0Object3;
class Battle3B1AA0Object;
class Battle3B1FF0Object3;
struct Battle3B0060Object;
struct Battle3B02D0Object;
struct Battle3B15E0Object13;
struct Battle3B15E0Object19;
struct Battle3B15E0Object2;
struct Battle3B15E0Object4;
struct Battle3B15E0Object5;
struct Battle3B15E0Object6;
struct Battle3B15E0Object8;
struct Battle3B15E0Object;
struct Battle3B19C0Object2;
struct Battle3B19C0Object;
struct Battle3B1BB0Object13;
struct Battle3B1BB0Object2;
struct Battle3B1BB0Object4;
struct Battle3B1BB0Object8;
struct Battle3B1FF0Object8;
struct Battle3B1FF0Object;
struct Battle3B2210Object;
struct Battle3B22B0Object;

extern u8 D_169270[];
extern u8 D_169290[];
extern s32 D_1B6000;

s32 func_00100E10(u32 size, s32 value);

void func_00115D70();

struct Battle3AFBD0Object
{
    u8 unk00[0x28];
    float unk28;
    float unk2c;
    u8 unk30[0x18];
    s32 unk48;
    float unk4c;
    float unk50;
    u8 unk54[0x1];
    u8 unk55;
    s8 unk56;
    u8 unk57[0x9];
    float unk60;
    u8 unk64[0x4];
    float unk68;
    float unk6c;
    float unk70;
    u8 unk74;
};

/** @brief Press a disc of the ground down, hold it, and then let it swing until it comes to rest. */
void FieldEffect::release()
{
    Battle3AFBD0Object* self = (Battle3AFBD0Object*)this;

    if (!has_missing_bits(g_battle->status->pause_flags, self->unk55))
    {
        switch (self->unk74)
        {
        case 0:
            add_to_field_heights((Battle3B0060Object*)self, self->unk70);
            float time = self->unk50 + g_frame_ticks;
            self->unk50 = time;

            if (!(time < self->unk60))
            {
                self->unk74++;
                return;
            }

            break;
        case 1:
            float time2 = self->unk50 + g_frame_ticks;
            self->unk50 = time2;

            if (!(time2 < self->unk6c))
            {
                self->unk48 = 0x3FC90FDB;
                self->unk4c = self->unk28;
                self->unk74++;
                return;
            }

            break;
        case 2:
            swing_field_heights((Battle3B02D0Object*)self, self->unk68, 0.0f, self->unk6c);
            float time3 = self->unk50 + g_frame_ticks;
            self->unk50 = time3;

            if (!(time3 < self->unk2c))
            {
                self->unk56 = 1;
            }

            break;
        }
    }
}

/** @brief Raise a disc of the ground at a steady rate until its time is over. */
void BattleClass16F470::func_slot10()
{
    BattleClass16F470* self = this;

    if (!has_missing_bits(g_battle->status->pause_flags, self->unk55))
    {
        subtract_from_field_heights(self, self->unk60.x);
        float time = self->unk50 + g_frame_ticks;
        self->unk50 = time;

        if (!(time < self->unk2c))
        {
            self->unk56 = 1;
        }
    }
}

/** @brief Lower a disc of the ground at a steady rate until its time is over. */
void BattleClass16F490::func_slot10()
{
    BattleClass16F490* self = this;

    if (!has_missing_bits(g_battle->status->pause_flags, self->unk55))
    {
        add_to_field_heights((Battle3B0060Object*)self, self->unk60.x);
        float time = self->unk50 + g_frame_ticks;
        self->unk50 = time;

        if (!(time < self->unk2c))
        {
            self->unk56 = 1;
        }
    }
}

struct Battle3AFDF0Element
{
    u8 unk00[0x38];
    float* unk38;
    s32 unk3c;
    u8 unk40[0x8];
};

struct Battle3AFDF0Model
{
    u8 unk00[0x18];
    Battle3AFDF0Element* unk18;
    s32 unk1c;
    u8 unk20[0x8];
    float* unk28;
    u8 unk2c[0x4];
    s32 unk30;
    u8* unk34;
    u8* unk38;
};

/**
 * @brief Subtract from the heights of the ground model and of the ground grid. Each vertex moves by its own weight.
 * @param self Modifier with the weights.
 * @param rate Change per tick at full weight.
 */
void subtract_from_field_heights(BattleClass16F470* self, float rate)
{
    float change = rate * g_frame_ticks;
    Battle3AFDF0Model* model = (Battle3AFDF0Model*)self->unk0c;
    vu0_set_vf1(change);
    s32 element_count = model->unk1c;

    for (s32 i = 0; i < element_count; i++)
    {
        float* weight = ((float**)self->unk44)[i];

        if (weight != 0)
        {
            Battle3AFDF0Element* part = &model->unk18[i];
            float* vertex_height = part->unk38;
            s32 count = part->unk3c;
            s32 blocks = count >> 2;
            s32 remaining_count = count & 3;

            for (s32 j = 0; j < blocks; j++)
            {
                float* first = vertex_height;
                FieldVec4A offset;
                FieldVec4A value;
                FieldVec4A* from = &offset;
                float zero = 0.0f;
                offset.x = *weight++;
                offset.y = *weight++;
                offset.z = *weight++;
                offset.w = *weight++;
                value.x = *vertex_height++;
                value.y = *vertex_height++;
                value.z = *vertex_height++;
                value.w = *vertex_height++;
                vu0_load_vf3(&value);
                vu0_load_vf2(from);
                vu0_mulaw_xyzw_acc_vf3_one_msubx_xyzw_vf3_vf2_vf1x();
                vu0_particle_store_spin_offset(first);
            }

            for (s32 j = 0; j < remaining_count; j++)
            {
                *vertex_height++ += change * *weight++;
            }
        }
    }

    s32 row = self->unk34;
    s32 stride = model->unk30;
    s32 column = self->unk30;
    s32 width = self->unk38;
    s32 height = self->unk3c;
    u8* row_changed = model->unk34;
    row_changed += row;
    float* values = model->unk28;
    float* weights = (float*)self->unk40;

    if (weights != 0)
    {
        u8* column_changed = model->unk38;
        s32 index = column + row * stride;

        for (s32 i = 0; i < height; i++)
        {
            float* vertex_height = &values[index];
            index += stride;

            if (0 < i)
            {
                for (s32 j = 0; j < width; j++)
                {
                    *vertex_height++ -= change * *weights++;
                }
            }
            else
            {
                u8* changed = column_changed + column;

                for (s32 j = 0; j < width; j++)
                {
                    *vertex_height++ -= change * *weights++;
                    *changed++ = 1;
                }
            }

            *row_changed++ = 1;
        }
    }
}

struct Battle3B0060Element
{
    u8 unk00[0x38];
    float* unk38;
    s32 unk3c;
    u8 unk40[0x8];
};

struct Battle3B0060Model
{
    u8 unk00[0x18];
    Battle3B0060Element* unk18;
    s32 unk1c;
    u8 unk20[0x8];
    float* unk28;
    u8 unk2c[0x4];
    s32 unk30;
    u8* unk34;
    u8* unk38;
};

struct Battle3B0060Object
{
    u8 unk00[0xC];
    Battle3B0060Model* unk0c;
    u8 unk10[0x18];
    float unk28;
    float unk2c;
    s32 unk30;
    s32 unk34;
    s32 unk38;
    s32 unk3c;
    float* unk40;
    float** unk44;
    float unk48;
    float unk4c;
    float unk50;
};

/**
 * @brief Add to the heights of the ground model and of the ground grid. Each vertex moves by its own weight.
 * @param self Modifier with the weights.
 * @param rate Change per tick at full weight.
 */
void add_to_field_heights(Battle3B0060Object* self, float rate)
{
    float change = rate * g_frame_ticks;
    Battle3B0060Model* model = self->unk0c;
    vu0_set_vf1(change);
    s32 element_count = model->unk1c;

    for (s32 i = 0; i < element_count; i++)
    {
        float* weight = self->unk44[i];

        if (weight != 0)
        {
            Battle3B0060Element* part = &model->unk18[i];
            float* vertex_height = part->unk38;
            s32 count = part->unk3c;
            s32 blocks = count >> 2;
            s32 remaining_count = count & 3;

            for (s32 j = 0; j < blocks; j++)
            {
                float* first = vertex_height;
                FieldVec4A offset;
                FieldVec4A value;
                FieldVec4A* from = &offset;
                float zero = 0.0f;
                offset.x = *weight++;
                offset.y = *weight++;
                offset.z = *weight++;
                offset.w = *weight++;
                value.x = *vertex_height++;
                value.y = *vertex_height++;
                value.z = *vertex_height++;
                value.w = *vertex_height++;
                vu0_load_vf3(&value);
                vu0_load_vf2(from);
                vu0_mulaw_xyzw_acc_vf3_one_maddx_xyzw_vf3_vf2_vf1x();
                vu0_particle_store_spin_offset(first);
            }

            for (s32 j = 0; j < remaining_count; j++)
            {
                *vertex_height++ += change * *weight++;
            }
        }
    }

    s32 row = self->unk34;
    s32 stride = model->unk30;
    s32 column = self->unk30;
    s32 width = self->unk38;
    s32 height = self->unk3c;
    u8* row_changed = model->unk34;
    row_changed += row;
    float* values = model->unk28;
    float* weights = self->unk40;

    if (weights != 0)
    {
        u8* column_changed = model->unk38;
        s32 index = column + row * stride;

        for (s32 i = 0; i < height; i++)
        {
            float* vertex_height = &values[index];
            index += stride;

            if (0 < i)
            {
                for (s32 j = 0; j < width; j++)
                {
                    *vertex_height++ += change * *weights++;
                }
            }
            else
            {
                u8* changed = column_changed + column;

                for (s32 j = 0; j < width; j++)
                {
                    *vertex_height++ += change * *weights++;
                    *changed++ = 1;
                }
            }

            *row_changed++ = 1;
        }
    }
}

struct Battle3B02D0Element
{
    u8 unk00[0x38];
    float* unk38;
    s32 unk3c;
    u8 unk40[0x8];
};

struct Battle3B02D0Model
{
    u8 unk00[0x18];
    Battle3B02D0Element* unk18;
    s32 unk1c;
    u8 unk20[0x8];
    float* unk28;
    u8 unk2c[0x4];
    s32 unk30;
    u8* unk34;
    u8* unk38;
};

struct Battle3B02D0Object
{
    u8 unk00[0xC];
    Battle3B02D0Model* unk0c;
    u8 unk10[0x18];
    float unk28;
    float unk2c;
    s32 unk30;
    s32 unk34;
    s32 unk38;
    s32 unk3c;
    float* unk40;
    float** unk44;
    float unk48;
    float unk4c;
    float unk50;
};

/**
 * @brief Let the ground swing up and down. The swing grows at the start and dies down at the end.
 * @param self Modifier with the weights.
 * @param angular_speed Speed of the swing in radians per tick.
 * @param fade_in Time at which the swing has its full strength.
 * @param fade_out Time from which the swing gets weaker.
 */
void swing_field_heights(Battle3B02D0Object* self, float angular_speed, float fade_in, float fade_out)
{
    Battle3B02D0Model* model = self->unk0c;
    float strength = self->unk28;
    float time = self->unk50;
    time += g_frame_ticks;

    if (fade_in <= time && time <= fade_out)
    {
        strength = self->unk28;
    }
    else if (time < fade_in)
    {
        float rate = 1.0f / fade_in;
        strength *= rate * time;
    }
    else
    {
        float range = self->unk2c - fade_out;
        strength *= 1.0f - (1.0f / range) * (time - fade_out);
        strength = ee_max(strength, 0.0f);
    }

    float level = func_004E70B0(self->unk48);
    level += 1.0f;
    level *= 0.5f;
    float wave = level * strength;
    wave = ee_max(wave, 0.0f);
    self->unk48 += angular_speed * g_frame_ticks;
    float previous = self->unk4c;
    self->unk4c = wave;
    float change = wave;
    change -= previous;
    vu0_set_vf1(change);
    s32 element_count = model->unk1c;

    for (s32 i = 0; i < element_count; i++)
    {
        float* weight_value = self->unk44[i];

        if (weight_value != 0)
        {
            Battle3B02D0Element* part = &model->unk18[i];
            float* vertex_height = part->unk38;
            s32 count = part->unk3c;
            s32 blocks = count >> 2;
            s32 remaining_count = count & 3;

            for (s32 j = 0; j < blocks; j++)
            {
                float* first = vertex_height;
                FieldVec4A offset;
                FieldVec4A value;
                FieldVec4A* from = &offset;
                float zero = 0.0f;
                offset.x = *weight_value++;
                offset.y = *weight_value++;
                offset.z = *weight_value++;
                offset.w = *weight_value++;
                value.x = *vertex_height++;
                value.y = *vertex_height++;
                value.z = *vertex_height++;
                value.w = *vertex_height++;
                vu0_load_vf3(&value);
                vu0_load_vf2(from);
                vu0_mulaw_xyzw_acc_vf3_one_maddx_xyzw_vf3_vf2_vf1x();
                vu0_particle_store_spin_offset(first);
            }

            for (s32 j = 0; j < remaining_count; j++)
            {
                *vertex_height++ += change * *weight_value++;
            }
        }
    }

    s32 row = self->unk34;
    s32 stride = model->unk30;
    s32 column = self->unk30;
    s32 width = self->unk38;
    s32 height = self->unk3c;
    u8* row_changed = model->unk34;
    row_changed += row;
    float* values = model->unk28;
    float* weights = self->unk40;

    if (weights != 0)
    {
        u8* column_changed = model->unk38;
        s32 index = column + row * stride;

        for (s32 i = 0; i < height; i++)
        {
            float* vertex_height = &values[index];
            index += stride;

            if (0 < i)
            {
                for (s32 j = 0; j < width; j++)
                {
                    *vertex_height++ += change * *weights++;
                }
            }
            else
            {
                u8* changed = column_changed + column;

                for (s32 j = 0; j < width; j++)
                {
                    *vertex_height++ += change * *weights++;
                    *changed++ = 1;
                }
            }

            *row_changed++ = 1;
        }
    }
}

struct Battle3B06B0Point
{
    float x;
    float z;
};

struct Battle3B06B0Piece
{
    u8 unk00[0x34];
    Battle3B06B0Point* unk34;
    u8 unk38[0x4];
    s32 unk3c;
    u8 unk40[0x8];
};

struct Battle3B06B0Mesh
{
    u8 unk00[0x18];
    Battle3B06B0Piece* unk18;
    s32 unk1c;
};

struct Battle3B06B0Disc
{
    u8 unk00[0xC];
    Battle3B06B0Mesh* unk0c;
    FieldVec4A unk10;
    float unk20;
    float unk24;
    u8 unk28[0x8];
    s32 unk30;
    s32 unk34;
    s32 unk38;
    s32 unk3c;
    float* unk40;
    float** unk44;
    u8 unk48[0xC];
    u8 unk54;
};

class Battle3B06B0Ground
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

    virtual void* func_slot64();

    u8 unk04[0x5D];
    u8 unk61;
    u8 unk62[0x1EE];
    LibHeightGrid* unk250;
};

/**
 * @brief Read a rectangle of four whole numbers as floats.
 * @param rect Position, then size.
 * @param x Receives the position along x.
 * @param z Receives the position along z.
 * @param width Receives the size along x.
 * @param depth Receives the size along z.
 */
static inline void read_rect(const s32* rect, float& x, float& z, float& width, float& depth)
{
    x = rect[0];
    z = rect[1];
    width = rect[2];
    depth = rect[3];
}

/**
 * @brief Calculate how strongly a disc changes each point of the ground.
 * @param object Ground pieces to go through.
 */
void BattleFieldModifier::func_slot0C(void* object)
{
    Battle3B06B0Disc* self = (Battle3B06B0Disc*)this;
    Battle3B06B0Mesh* mesh = (Battle3B06B0Mesh*)object;
    self->unk0c = mesh;
    FieldVec4A center = self->unk10;
    center.y = 0.0f;
    float radius = self->unk20;
    float inverse = 1.0f / radius;
    u8 mode = self->unk54;
    s32 pieces = mesh->unk1c;
    self->unk44 = (float**)func_00100E10(pieces * 4, 601, D_3EA320);

    if (self->unk44 == 0)
    {
        battle_show_debug_text(new (602, D_3EA320) BattleDebugText, D_3EA340);
    }

    if (self->unk44 != 0)
    {
        for (s32 i = 0; i < pieces; i++)
        {
            Battle3B06B0Piece* piece = &mesh->unk18[i];
            Battle3B06B0Point* points = piece->unk34;
            s32 count = piece->unk3c;
            float* weights = (float*)func_00100E10(count * 4, 608, D_3EA320);

            if (weights == 0)
            {
                battle_show_debug_text(new (609, D_3EA320) BattleDebugText, D_3EA370);
            }

            self->unk44[i] = weights;

            if (weights != 0)
            {
                FieldVec4A point;
                clear_vector((LibVector4*)&point);
                bool lit = false;

                switch (mode)
                {
                case 3:
                {
                    for (s32 j = 0; j < count; j++)
                    {
                        point.x = points->x;
                        point.z = points->z;
                        float distance = vector_distance(&point, &center);

                        if (!(distance < radius))
                        {
                            *weights = 0.0f;
                        }
                        else
                        {
                            *weights = 1.0f;
                            lit = true;
                        }

                        weights++;
                        points++;
                    }

                    break;
                }
                case 1:
                {
                    float inner = self->unk24;
                    float inner_inverse = 1.0f / inner;
                    float outer_inverse = 1.0f / (radius - inner);

                    for (s32 j = 0; j < count; j++)
                    {
                        point.x = points->x;
                        point.z = points->z;
                        float distance = vector_distance(&point, &center);

                        if (!(distance < radius))
                        {
                            *weights = 0.0f;
                        }
                        else
                        {
                            if (distance <= inner)
                            {
                                *weights = distance * inner_inverse;
                            }
                            else
                            {
                                *weights = 1.0f - outer_inverse * (distance - inner);
                            }

                            lit = true;
                        }

                        weights++;
                        points++;
                    }

                    break;
                }
                case 2:
                {
                    float inner = self->unk24;
                    inverse = 1.0f / (radius - inner);

                    for (s32 j = 0; j < count; j++)
                    {
                        point.x = points->x;
                        point.z = points->z;
                        float distance = vector_distance(&point, &center);

                        if (!(distance < radius))
                        {
                            *weights = 0.0f;
                        }
                        else
                        {
                            if (distance <= inner)
                            {
                                *weights = 1.0f;
                            }
                            else
                            {
                                *weights = 1.0f - inverse * (distance - inner);
                            }

                            lit = true;
                        }

                        weights++;
                        points++;
                    }

                    break;
                }
                case 0:
                {
                    for (s32 j = 0; j < count; j++)
                    {
                        point.x = points->x;
                        point.z = points->z;
                        float distance = vector_distance(&center, &point);

                        if (!(distance < radius))
                        {
                            *weights = 0.0f;
                        }
                        else
                        {
                            *weights = 1.0f - distance * inverse;
                            lit = true;
                        }

                        weights++;
                        points++;
                    }

                    break;
                }
                }

                if (!lit)
                {
                    func_00100CB0(self->unk44[i]);
                    self->unk44[i] = 0;
                    func_0013DAA0(0);
                }
            }
        }
    }

    Battle3B06B0Ground* ground = (Battle3B06B0Ground*)g_battle->app->stage_holder->stage->height_grid;

    if (ground->unk61 == 0)
    {
        ground->func_slot60();
    }

    FieldVec4A matrix[4];
    func_004CEFD0(ground->func_slot64(), matrix);
    LibHeightGrid* grid = ground->unk250;
    float origin_x;
    float origin_z;
    float grid_width;
    float grid_depth;
    read_rect(&grid->min_x, origin_x, origin_z, grid_width, grid_depth);
    s32 size_x = grid->cell_width;
    s32 size_z = grid->cell_depth;
    float cell_width = size_x;
    float cell_depth = size_z;
    s32 columns = grid->stride;
    s32 rows = grid->rows;
    float inverse_width = 1.0f / cell_width;
    float inverse_depth = 1.0f / cell_depth;
    vu0_load_matrix_vf6_vf9(matrix);
    vu0_load_vf1(&center);
    vu0_set_vf31_one();
    vu0_battle_step97();
    FieldVec4A local;
    vu0_store_vf5(&local);
    s32 middle_column = inverse_width * (local.x - origin_x);
    s32 middle_row = inverse_depth * (local.z - origin_z);
    float column_x = origin_x + middle_column * cell_width;
    float row_z = origin_z + middle_row * cell_depth;
    s32 before = inverse_width * (radius - (local.x - column_x));

    if (middle_column < before)
    {
        before = middle_column;
    }

    s32 width = before + radius * inverse_width;

    if (columns < width + (middle_column - before))
    {
        width = columns - (middle_column - before);
    }

    s32 above = inverse_depth * (radius - (local.z - row_z));

    if (middle_row < above)
    {
        above = middle_row;
    }

    s32 depth = above + radius * inverse_depth;

    if (rows < depth + (middle_row - above))
    {
        depth = rows - (middle_row - above);
    }

    s32 column = middle_column - before;
    s32 row = middle_row - above;
    s32 last_column = column + width;
    s32 last_row = row + depth;

    if (column >= columns || row >= rows)
    {
        self->unk40 = 0;
        return;
    }

    self->unk30 = column;
    self->unk34 = row;
    self->unk38 = width;
    self->unk3c = depth;
    const s16* heights = ground->unk250->heights;
    float* cells = (float*)func_00100E10(width * depth * 4, 805, D_3EA320);

    if (cells == 0)
    {
        battle_show_debug_text(new (806, D_3EA320) BattleDebugText, D_3EA3A0);
    }

    self->unk40 = cells;
    FieldVec4A point;
    clear_vector((LibVector4*)&point);
    float offset_x = center.x - local.x;
    float offset_z = center.z - local.z;
    float start_x = offset_x + origin_x + column * cell_width;
    point.z = offset_z + origin_z + row * cell_depth;

    switch (mode)
    {
    case 3:
    {
        for (s32 k = row; k < last_row; k++)
        {
            point.x = start_x;
            s32 index = column + k * columns;

            for (s32 j = column; j < last_column; j++)
            {
                float distance = vector_distance(&center, &point);

                if (!(distance < radius) || heights[index] == 0x7FFF)
                {
                    *cells = 0.0f;
                }
                else
                {
                    *cells = 1.0f;
                }

                cells++;
                index++;
                point.x += cell_width;
            }

            point.z += cell_depth;
        }

        break;
    }
    case 1:
    {
        float inner = self->unk24;
        float inner_inverse = 1.0f / inner;
        float outer_inverse = 1.0f / (radius - inner);

        for (s32 k = row; k < last_row; k++)
        {
            point.x = start_x;
            s32 index = column + k * columns;

            for (s32 j = column; j < last_column; j++)
            {
                float distance = vector_distance(&center, &point);

                if (!(distance < radius) || heights[index] == 0x7FFF)
                {
                    *cells = 0.0f;
                }
                else if (distance <= inner)
                {
                    *cells = distance * inner_inverse;
                }
                else
                {
                    *cells = 1.0f - outer_inverse * (distance - inner);
                }

                cells++;
                index++;
                point.x += cell_width;
            }

            point.z += cell_depth;
        }

        break;
    }
    case 2:
    {
        float inner = self->unk24;
        inverse = 1.0f / (radius - inner);

        for (s32 k = row; k < last_row; k++)
        {
            point.x = start_x;
            s32 index = column + k * columns;

            for (s32 j = column; j < last_column; j++)
            {
                float distance = vector_distance(&center, &point);

                if (!(distance < radius) || heights[index] == 0x7FFF)
                {
                    *cells = 0.0f;
                }
                else if (distance <= inner)
                {
                    *cells = 1.0f;
                }
                else
                {
                    *cells = 1.0f - inverse * (distance - inner);
                }

                cells++;
                index++;
                point.x += cell_width;
            }

            point.z += cell_depth;
        }

        break;
    }
    case 0:
    {
        for (s32 k = row; k < last_row; k++)
        {
            point.x = start_x;
            s32 index = column + k * columns;

            for (s32 j = column; j < last_column; j++)
            {
                float distance = vector_distance(&center, &point);

                if (!(distance < radius) || heights[index] == 0x7FFF)
                {
                    *cells = 0.0f;
                }
                else
                {
                    *cells = 1.0f - distance * inverse;
                }

                cells++;
                index++;
                point.x += cell_width;
            }

            point.z += cell_depth;
        }

        break;
    }
    }
}

// TODO: the listed objects made in this file only match with an inline depth of 6; I haven't worked out what the original did.
#pragma inline_depth(6)

/** @brief Destroy a modifier of the battle field and free its weights. */
BattleFieldModifier::~BattleFieldModifier()
{
    if (unk44 != 0)
    {
        s32 count = unk0c[7];

        for (s32 i = 0; i < count; i++)
        {
            operator delete[](unk44[i]);
            unk44[i] = 0;
        }

        operator delete[](unk44);
        unk44 = 0;
    }

    operator delete[](unk40);
    unk40 = 0;
    FlushCache(0);
}

/** @brief Set up a modifier of the battle field. */
BattleFieldModifier::BattleFieldModifier()
{
    clear_vector((LibVector4*)&unk10);
    unk10.w = 1.0f;
    unk20 = 0.0f;
    unk28 = 0;
    unk2c = 0;
    unk54 = 0;
    unk55 = 0;
    unk44 = 0;
    unk50 = 0;
    unk56 = 0;
}

struct Battle3B1590Object2
{
    u8 unk00[0x14];
    Battle3B1590Object* unk14;
};

class Battle3B1590Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C(s32 value0);

    Battle3B1590Object* unk04;
    Battle3B1590Object* unk08;
};

/**
 * @brief Add a modifier to the battle field and start it.
 * @param self Object that keeps the list.
 * @param modifier Modifier to add.
 */
void add_field_modifier(Battle3B1590Object2* self, Battle3B1590Object* modifier)
{
    Battle3B1590Object* first = self->unk14;

    if (first != 0)
    {
        first->unk04 = modifier;
        modifier->unk08 = self->unk14;
    }

    self->unk14 = modifier;
    modifier->func_slot0C((s32)self);
}

struct Battle3B15E0Object14
{
    u8 unk00[0x14];
    Battle3B15E0Object3* unk14;
    u8 unk18[0x4];
    s32 unk1c;
    Battle3B15E0Object13* unk20;
    Battle3B15E0Object6* unk24;
    Battle3B15E0Object5* unk28;
    s32 unk2c;
    s32 unk30;
    Battle3B15E0Object* unk34;
    Battle3B15E0Object2* unk38;
    u8 unk3c;
};

struct Battle3B15E0Object
{
    u8 unk00;
};

struct Battle3B15E0Object2
{
    u8 unk00;
};

class Battle3B15E0Object3
{
public:
    virtual void func_slot08(s32 value0);

    virtual void func_slot0C();

    virtual void func_slot10();

    Battle3B15E0Object4* unk04;
    Battle3B15E0Object3* unk08;
    u8 unk0c[0x4A];
    u8 unk56;
};

struct Battle3B15E0Object4
{
    u8 unk00[0x8];
    Battle3B15E0Object3* unk08;
};

struct Battle3B15E0Object5
{
    float unk00;
};

struct Battle3B15E0Object6
{
    s16 unk00;
};

struct Battle3B15E0Object8
{
    u8 unk00[0x118];
    u8 unk118[124];
    LibHeightGridTransform* unk194;
    u8 unk198[0x10];
    s32 unk1a8;
};

struct Battle3B15E0Object9
{
    s16 unk00;
};

struct Battle3B15E0Object10
{
    Battle3B15E0Object18* unk00[1];
};

struct Battle3B15E0Object11
{
    FieldVec4A unk00;
};

struct Battle3B15E0Object12
{
    Battle3B15E0Object19* unk00;
};

struct Battle3B15E0Object19
{
    u8 unk00[0x20];
    FieldVec4A unk20;
};

struct Battle3B15E0Object13
{
    float unk00;
};

class Battle3B15E0Object18
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(s32 value0);
};

/**
 * @brief Check whether the scratchpad is in use.
 * @return Whether it is.
 */
static inline bool is_scratchpad_taken()
{
    if (D_1B6000 == 0)
    {
        return true;
    }

    return false;
}

/**
 * @brief Run all modifiers of the battle field. The ground grid gets the new heights, the objects on the ground move with it, and finished modifiers are
 * removed.
 * @param self List of modifiers.
 */
void update_field_modifiers(Battle3B15E0Object14* self)
{
    bool uses_scratchpad;

    if (self->unk3c != 0)
    {
        allocate_height_offsets((Battle3B19C0Object*)self);
    }

    if (self->unk1c > 0)
    {
        s32 row_count = self->unk2c;
        s32 column_count = self->unk30;

        if (!is_scratchpad_taken())
        {
            func_00115D70();
            self->unk34 = (Battle3B15E0Object*)0x70000000;
            self->unk38 = (Battle3B15E0Object2*)((u8*)0x70000000 + row_count);
            uses_scratchpad = 1;
            goto block_12;
        }

        self->unk34 = (Battle3B15E0Object*)func_00100E10(row_count + column_count, 367, D_3EA320);
        Battle3B15E0Object* new_flags = self->unk34;

        if (new_flags == 0)
        {
            battle_show_debug_text(new (369, D_3EA320) BattleDebugText, D_3EA3D0);
        }
        else
        {
            uses_scratchpad = 0;
            self->unk38 = (Battle3B15E0Object2*)((s32)new_flags + row_count);
        block_12:
            Battle3B15E0Object* changed_row = self->unk34;
            Battle3B15E0Object2* changed_columns = self->unk38;
            memset(changed_row, 0, row_count + column_count);
            Battle3B15E0Object3* modifier = self->unk14;
            s32 modifier_count = 0;

            while (modifier != 0)
            {
                Battle3B15E0Object3* next = modifier->unk08;
                modifier->func_slot10();

                if (modifier->unk56 != 0)
                {
                    Battle3B15E0Object4* previous = modifier->unk04;

                    if (previous != 0)
                    {
                        previous->unk08 = next;
                    }
                    else
                    {
                        self->unk14 = next;
                    }

                    if (next != 0)
                    {
                        next->unk04 = previous;
                    }

                    if (modifier != 0)
                    {
                        modifier->func_slot08(1);
                    }

                    func_0013DAA0(0);
                }

                modifier = next;
                modifier_count++;
            }

            if (modifier_count != 0)
            {
                BattleState* root = g_battle;
                Battle3B15E0Object8* field = (Battle3B15E0Object8*)root->app->stage_holder->stage;
                float min_height = root->ground_y;
                float max_height = root->ground_max_y;
                Battle3B15E0Object5* height_change = self->unk28;
                Battle3B15E0Object6* base_height = self->unk24;
                Battle3B15E0Object9* ground_height = (Battle3B15E0Object9*)((s32)field->unk194->grid + 0x20);

                s32 skipped = 0;
                s32 row = 0;

                while (row < row_count)
                {
                    if (changed_row->unk00 != 0)
                    {
                        Battle3B15E0Object2* changed_column = changed_columns;
                        s32 column = 0;

                        while (column < column_count)
                        {
                            if (changed_column->unk00 != 0)
                            {
                                base_height += skipped;
                                height_change += skipped;
                                ground_height += skipped;
                                float height = base_height->unk00 + height_change->unk00;
                                min_height = ee_min(min_height, height);
                                max_height = ee_max(max_height, height);
                                skipped = 1;
                                ground_height->unk00 = height;
                            }
                            else
                            {
                                skipped++;
                            }

                            changed_column++;
                            column++;
                        }
                    }
                    else
                    {
                        skipped += column_count;
                    }

                    changed_row++;
                    row++;
                }

                BattleState* root2 = g_battle;
                root2->ground_y = min_height;
                root2->ground_max_y = max_height;
                s32 object_count = field->unk1a8;
                Battle3B15E0Object10* objects = (Battle3B15E0Object10*)field->unk118;
                Battle3B15E0Object11* position;

                if (uses_scratchpad)
                {
                    position = (Battle3B15E0Object11*)0x70000000;
                }
                else
                {
                    position = (Battle3B15E0Object11*)func_00147180(func_00100E10(object_count * 0x10 + 0x10, 459, D_3EA320), D_1FCD80, 0, 0x10, object_count);
                }

                Battle3B15E0Object11* positions = position;

                for (s32 k = 0; k < object_count; k++)
                {
                    Battle3B15E0Object12* object_slot = (Battle3B15E0Object12*)&objects->unk00[k];
                    position->unk00 = object_slot->unk00->unk20;
                    position++;
                }

                position = positions;
                FieldVec4A origin;
                clear_vector((LibVector4*)&origin);
                set_points_on_ground(&origin, (LibVector4*)position, object_count, 0);
                Battle3B15E0Object13* height_above_ground = self->unk20;
                s32 object_index = 0;

                while (object_index < object_count)
                {
                    Battle3B15E0Object18* actor = objects->unk00[object_index];
                    position->unk00.y += height_above_ground->unk00;
                    actor->func_slot20((s32)position);
                    height_above_ground++;
                    position++;
                    object_index++;
                }

                if (!uses_scratchpad)
                {
                    if (position != 0)
                    {
                        func_00100CB0((void*)((s32)position - 0x10));
                    }

                    func_0013DAA0(0);
                }
            }

            if (!uses_scratchpad)
            {
                func_00100CB0(self->unk34);
                self->unk34 = 0;
                func_0013DAA0(0);
            }
        }
    }
}

struct Battle3B19C0Object
{
    u8 unk00[0x18];
    Battle3B19C0Object2* unk18;
    s32 unk1c;
    u8 unk20[0x1C];
    s8 unk3c;
};

struct Battle3B19C0Object3
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    u8 unk0c[0x3C];
};

struct Battle3B19C0Object2
{
    u8 unk00[0x34];
    Battle3B19C0Object3 unk34[1];
};

/**
 * @brief Read the number of elements of an entry.
 * @param entry The entry.
 * @return The number.
 */
static inline s32 count_of(const Battle3B19C0Object3* entry)
{
    return entry->unk08;
}

/**
 * @brief Allocate the two arrays of an entry.
 * @param entry The entry.
 */
static inline void allocate(Battle3B19C0Object3* entry)
{
    s32 size = count_of(entry);
    entry->unk00 = func_00100E10(size * 8, 86, D_3EA320);

    if (entry->unk00 == 0)
    {
        func_115C20(87, D_3EA320, 0x18A93, 0, 0, 0, 0);
    }

    entry->unk04 = func_00100E10(size * 4, 89, D_3EA320);

    if (entry->unk04 == 0)
    {
        func_115C20(90, D_3EA320, 0x18A93, 0, 0, 0, 0);
    }

    memset((void*)entry->unk04, 0, size * 4);
}

/**
 * @brief Allocate the vertex tables of every ground part that has counted its vertices.
 * @param self List of modifiers that owns the parts.
 */
void allocate_height_offsets(Battle3B19C0Object* self)
{
    s32 part_count;
    Battle3B19C0Object2* parts;
    s32 ready_count = 0;
    part_count = self->unk1c;
    parts = self->unk18;

    for (s32 i = 0; i < part_count; i++)
    {
        s32 count = parts->unk34[i].unk08;

        if (count > 0)
        {
            ready_count++;

            if (parts->unk34[i].unk00 == 0)
            {
                allocate(&parts->unk34[i]);
                printf(D_3EA3F0, i, count);
            }
        }
    }

    if (ready_count >= part_count)
    {
        self->unk3c = 0;
    }
}

struct Battle3B1AA0Object2
{
    s32 unk00;
    u8 unk04[0x10];
    Battle3B1AA0Object* unk14;
    s32 unk18;
    u8 unk1c[0x4];
    void* unk20;
    void* unk24;
    void* unk28;
};

class Battle3B1AA0Object
{
public:
    virtual void func_slot08(s32 value0);

    u8 unk04[0x4];
    Battle3B1AA0Object* unk08;
};

/**
 * @brief Destroy the list of field modifiers with everything it holds.
 * @param self List to destroy.
 * @param flags Positive to also free the memory.
 * @return The list.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003AC5E0(Battle3B1AA0Object2* self, s16 flags)
{
    Battle3B1AA0Object* next;

    if (self != 0)
    {
        self->unk00 = (s32)D_169270;
        Battle3B1AA0Object* modifier = self->unk14;

        if (modifier != 0)
        {
            do
            {
                next = modifier->unk08;

                if (modifier != 0)
                {
                    modifier->func_slot08(1);
                }

                modifier = next;
            } while (next != 0);
        }

        func_00146E80(self->unk18, (void*)func_003ACE70);
        self->unk18 = 0;
        operator delete[](self->unk20);
        self->unk20 = 0;
        operator delete[](self->unk28);
        self->unk28 = 0;
        operator delete[](self->unk24);
        self->unk24 = 0;
        FlushCache(0);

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

        if (flags > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle3B1BB0Object7
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    u8 unk0c[0x2];
    s8 unk0e;
    s8 unk0f;
    s32 unk10;
    s32 unk14;
    Battle3B1BB0Object2* unk18;
    s32 unk1c;
    Battle3B1BB0Object4* unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2c;
    s32 unk30;
    u8 unk34[0x8];
    s8 unk3c;
};

struct Battle3B1BB0Object8
{
    u8 unk00[0xD8];
    u8 unkd8[64];
    u8 unk118[124];
    LibHeightGridTransform* unk194;
    u8 unk198[0xC];
    s32 unk1a4;
    s32 unk1a8;
};

struct Battle3B1BB0Object2
{
    u8 unk00[0x30];
    Battle3B1BB0Object7* unk30;
    u8 unk34[0x14];
};

struct Battle3B1BB0Object3
{
    void* unk00[1];
};

struct Battle3B1BB0Object4
{
    float unk00;
};

struct Battle3B1BB0Object5
{
    FieldVec4A unk00;
};

struct Battle3B1BB0Object6
{
    Battle3B1BB0Object13* unk00[1];
};

struct Battle3B1BB0Object13
{
    u8 unk00[0x20];
    FieldVec4A unk20;
};

/**
 * @brief Construct the list of field modifiers. It attaches an entry to every ground part and remembers the original heights of the ground grid and how far
 * each object stands above it.
 * @param self List to construct.
 * @return The list.
 */
s32 func_003AC6F0(Battle3B1BB0Object7* self)
{
    FieldVec4A origin;
    Battle3B1BB0Object8* field;
    s32 part_count;
    Battle3B1BB0Object3* models;
    Battle3B1BB0Object2* part;
    s32 part_index;
    s32 object_count;
    Battle3B1BB0Object4* height_above_ground;
    bool uses_scratchpad;
    Battle3B1BB0Object5* position;
    Battle3B1BB0Object5* first_position;
    Battle3B1BB0Object6* objects;
    s32 object_index;
    s32 object_index2;
    LibHeightGridTransform* ground;
    LibHeightGrid* grid;
    s32 cell_count;
    s32 change_size;
    s32 height_size;
    self->unk00 = (s32)D_1575F0;
    self->unk00 = (s32)D_157600;
    self->unk04 = 0;
    self->unk08 = 0;
    self->unk00 = (s32)D_157610;
    self->unk0e = 0;
    self->unk0f = 0;
    self->unk10 = 0;
    self->unk00 = (s32)D_169270;
    self->unk14 = 0;
    self->unk20 = 0;
    self->unk3c = 1;
    field = (Battle3B1BB0Object8*)g_battle->app->stage_holder->stage;
    part_count = field->unk1a4;
    self->unk1c = part_count;
    self->unk18 = (Battle3B1BB0Object2*)func_00147180(func_00100E10(part_count * 0x48 + 0x10, 183, D_3EA320), (void*)func_003ACF10, (void*)func_003ACE70, 0x48,
                                                      part_count);

    if (self->unk18 == 0)
    {
        func_115C20(184, D_3EA320, 0x18A91, 0, 0, 0, 0);
    }

    models = (Battle3B1BB0Object3*)field->unkd8;

    part = self->unk18;

    for (part_index = 0; part_index < part_count; part_index++, part++)
    {
        func_004789B0(part, models->unk00[part_index], g_update_list);
        part->unk30 = self;
    }

    printf(D_3EA420, part_count);

    object_count = field->unk1a8;
    height_above_ground = (Battle3B1BB0Object4*)func_00100E10(object_count * 4, 203, D_3EA320);
    self->unk20 = height_above_ground;

    if (self->unk20 == 0)
    {
        func_115C20(205, D_3EA320, 0x18A91, 0, 0, 0, 0);
    }

    if (!is_equal(D_1B6000, 0))
    {
        func_00115D70();
        uses_scratchpad = 1;
        position = (Battle3B1BB0Object5*)0x70000000;
    }
    else
    {
        uses_scratchpad = 0;
        position = (Battle3B1BB0Object5*)func_00147180(func_00100E10(object_count * 0x10 + 0x10, 215, D_3EA320), D_1FCD80, 0, 0x10, object_count);
    }

    first_position = position;
    objects = (Battle3B1BB0Object6*)field->unk118;
    object_index = 0;

    while (object_index < object_count)
    {
        position->unk00 = objects->unk00[object_index]->unk20;
        position++;
        object_index++;
    }

    clear_vector((LibVector4*)&origin);
    set_points_on_ground(&origin, (LibVector4*)first_position, object_count, 0);
    object_index2 = 0;

    while (object_index2 < object_count)
    {
        height_above_ground->unk00 = objects->unk00[object_index2]->unk20.y - first_position->unk00.y;
        first_position++;
        height_above_ground++;
        object_index2++;
    }

    if (!uses_scratchpad)
    {
        if (first_position != 0)
        {
            func_00100CB0((void*)((s32)first_position - 0x10));
        }

        func_0013DAA0(0);
    }

    printf(D_3EA440, object_count);
    ground = field->unk194;
    grid = ground->grid;
    self->unk2c = grid->rows;
    self->unk30 = grid->stride;
    cell_count = grid->stride * grid->rows;
    printf(D_3EA460, grid->stride, grid->rows, cell_count);
    change_size = cell_count * 4;
    self->unk28 = func_00100E10(change_size, 260, D_3EA320);

    if (self->unk28 == 0)
    {
        func_115C20(261, D_3EA320, 0x18A92, 0, 0, 0, 0);
    }

    memset((void*)self->unk28, 0, change_size);
    height_size = cell_count * 2;
    self->unk24 = func_00100E10(height_size, 264, D_3EA320);

    if (self->unk24 == 0)
    {
        func_115C20(265, D_3EA320, 0x18A92, 0, 0, 0, 0);
    }

    memcpy((void*)self->unk24, (void*)ground->grid->heights, height_size);
    return (s32)self;
}

struct Battle3B1FF0Object7
{
    s32 unk00;
    Battle3B1FF0Object* unk04;
};

struct Battle3B1FF0Object
{
    u8 unk00[0x4];
    float unk04;
    u8 unk08[0x8];
};

struct Battle3B1FF0Object6
{
    u8 unk00[0x10];
    Battle3B1FF0Object8* unk10;
    u8 unk14[0x20];
    s32 unk34;
    float* unk38;
    s32 unk3c;
    s32 unk40;
    u8 unk44;
};

struct Battle3B1FF0Object8
{
    u8 unk00[0x54];
    Battle3B1FF0Object3* unk54;
};

class Battle3B1FF0Object3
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

    virtual void func_slot60(s32 value0, s32 value1);

    virtual s32 func_slot64();

    u8 unk04[0x1C];
    FieldVec4A unk20;
    u8 unk30[0x31];
    u8 unk61;
};

struct Battle3B1FF0Object4
{
    FieldVec4A unk00;
    FieldVec4A unk10;
    FieldVec4A unk20;
    FieldVec4A unk30;
};

struct Battle3B1FF0Object5
{
    float unk00;
    float unk04;
};

/**
 * @brief Apply the height changes to the vertices of a ground part. The first pass only counts the vertices and the second one stores where they are.
 * @param self Entry of the ground part.
 * @param output Vertices to change.
 * @param pass Passed on when the matrix of the model is updated.
 */
void offset_field_vertices(Battle3B1FF0Object6* self, Battle3B1FF0Object7* output, s32 pass)
{
    Battle3B1FF0Object4 matrix;
    FieldVec4A model_position;
    FieldVec4A world_offset;
    Battle3B1FF0Object* vertex = output->unk04;
    s32 vertex_count = output->unk00;

    if (self->unk44 == 0)
    {
        s32 vertex_index = self->unk40;
        float* height_change = &self->unk38[vertex_index];

        for (s32 i = 0; i < vertex_count; i++)
        {
            vertex->unk04 += *height_change++;
            vertex++;
        }

        vertex_index += vertex_count;
        self->unk40 = ee_movn(vertex_index, 0, vertex_index >= self->unk3c);
        return;
    }

    if (self->unk34 == 0)
    {
        self->unk3c += vertex_count;
        return;
    }

    Battle3B1FF0Object3* model = self->unk10->unk54;

    if (model->unk61 == 0)
    {
        model->func_slot60((s32)output, pass);
    }

    Battle3B1FF0Object4* model_matrix = (Battle3B1FF0Object4*)model->func_slot64();
    s32 vertex_number = 0;
    matrix = *model_matrix;
    model_position = model->unk20;
    Battle3B1FF0Object5* place = (Battle3B1FF0Object5*)(self->unk34 + self->unk40 * 8);

    while (vertex_number < vertex_count)
    {
        vu0_dot_matrix_rows(&matrix, vertex, &world_offset);
        vertex++;
        vertex_number++;
        place->unk00 = model_position.x + world_offset.x;
        place->unk04 = model_position.z + world_offset.z;
        place++;
    }

    self->unk40 += vertex_count;

    if (self->unk40 >= self->unk3c)
    {
        self->unk40 = 0;
        self->unk44 = 0;
    }
}

struct Battle3B2210Object
{
    s32 unk00;
    u8 unk04[0x30];
    void* unk34;
    void* unk38;
};

/**
 * @brief Destroy the entry of a ground part and free its vertex tables.
 * @param self Entry to destroy.
 * @param flags Positive to also free the memory.
 * @return The entry.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003ACE70(Battle3B2210Object* self, s16 flags)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_169290;
        operator delete[](self->unk34);
        self->unk34 = 0;
        operator delete[](self->unk38);
        self->unk38 = 0;
        FlushCache(0);

        if (self != 0)
        {
            self->unk00 = (s32)D_1589A0;
            func_00478A00((s32)self, 0);
        }

        if (flags > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle3B22B0Object
{
    s32 unk00;
    u8 unk04[0xB];
    u8 unk0f;
    u8 unk10[0x9];
    s8 unk19;
    u8 unk1a[0x1A];
    s32 unk34;
    s32 unk38;
    s32 unk3c;
    s32 unk40;
    s8 unk44;
};

/**
 * @brief Construct the entry of a ground part with no vertices counted.
 * @param self Entry to construct.
 * @return The entry.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003ACF10(Battle3B22B0Object* self)
{
    func_0047B8A0(self);
    self->unk00 = (s32)D_169290;
    self->unk19 = 1;
    self->unk0f = 0x88;
    self->unk34 = 0;
    self->unk38 = 0;
    self->unk3c = 0;
    self->unk40 = 0;
    self->unk44 = 1;
    return self;
}
