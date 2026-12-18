#include "include_asm.h"
#include "overlays/1070-00/text_00254730.h"
#include "overlays/1067-00/corner_boxes.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/1067-00/height_map_object.h"
#include "overlays/1067-00/field_map.h"

void func_43ACC0(void* object);

void func_4DB530(void* context, u32 first, u32 second);

void func_4EABF0(void* object);

extern void* g_vector_track_pool;

void func_121E80(void* owner, void* object);

extern void* D_001B6620;

/** Partial callback interface with a method at vtable offset 0x10. */
class FieldCallbackDispatch10
{
public:
    virtual void slot00();

    virtual void slot04();

    virtual void callback();
};

/** Minimal observed prefix containing the predicate word at offset 0x0C. */
struct FieldWordPredicate0C
{
    u8 unk00[0xC];
    u32 unk0c;
};

/** Minimal observed input prefix containing a float at offset 0x04. */
struct FieldScalar04
{
    u8 unk00[4];
    float unk04;
};

/** Observed 28-byte record containing the advancement flag. */
struct FieldAdvanceRecord1C
{
    u8 unk00[0x16];
    u8 unk16_0 : 1;
    u8 unk16_1_7 : 7;
    u8 unk17[5];
};

/** Observed queue prefix containing the update flag, state, limit and index. */
struct FieldAdvanceQueue34
{
    u8 unk00[0x15];
    u8 unk15;
    u8 unk16[6];
    FieldAdvanceRecord1C* unk1c;
    u8 unk20[0x11];
    u8 unk31;
    u8 unk32;
    u8 unk33;
    union
    {
        u8 raw;
        struct
        {
            u8 bit0 : 1;
            u8 bits1_7 : 7;
        } bits;
    } unk34;
};

/** Minimal observed prefix containing a word at offset 0x18. */
struct FieldWord18
{
    u8 unk00[0x18];
    u32 unk18;
};

/** Minimal observed prefix containing a word at offset 0x3B4. */
struct FieldWord3B4
{
    u8 unk00[0x3B4];
    u32 unk3b4;
};

/** Minimal observed prefix containing the byte at offset 0x60. */
struct FieldByte60
{
    u8 unk00[0x60];
    u8 unk60;
};

/** Minimal observed prefix whose flag byte is at offset 0x20. */
typedef struct FieldClearFlag20
{
    u8 unk00[0x20];
    u8 unk20_0 : 1;
    u8 unk20_1_7 : 7;
} FieldClearFlag20;

/** Minimal observed prefix whose flag byte is at offset 0x39. */
typedef struct FieldSetFlag39
{
    u8 unk00[0x39];
    u8 unk39_0 : 1;
    u8 unk39_1 : 1;
    u8 unk39_2_7 : 6;
} FieldSetFlag39;

/** Minimal observed prefix whose flag byte is at offset 0x04. */
typedef struct FieldSetFlag04
{
    u8 unk00[4];
    u8 unk04_0 : 1;
    u8 unk04_1_7 : 7;
} FieldSetFlag04;

/** Minimal observed prefix whose flag byte is at offset 0x20. */
typedef struct FieldSetFlag20
{
    u8 unk00[0x20];
    u8 unk20_0 : 1;
    u8 unk20_1_7 : 7;
} FieldSetFlag20;

/** Partial receiver with a flag byte and six separately observed word slots. */
typedef struct FieldWordReset20
{
    u8 unk00[0x20];
    u8 unk20_0 : 1;
    u8 unk20_1_7 : 7;
    u8 unk21[0x11B];
    u32 unk13c;
    u8 unk140[0xC];
    u32 unk14c;
    u8 unk150[0xC];
    u32 unk15c;
    u8 unk160[0xC];
    u32 unk16c;
    u8 unk170[0xC];
    u32 unk17c;
    u8 unk180[0xC];
    u32 unk18c;
} FieldWordReset20;

/** Partial list element with a signed key and signed state byte. */
typedef struct FieldKeyedStateElementE4
{
    FieldResourceListNode link;
    u8 unk0c[0xD8];
    s16 unke4;
    u8 unke6[0x17];
    s8 unkfd;
} FieldKeyedStateElementE4;

/** Partial keyed list element containing the word returned by the lookup. */
struct FieldKeyedWordElement28
{
    FieldResourceListNode link;
    u8 unk0c[8];
    u32 unk14;
    u8 unk18[0x10];
    u32 unk28;
};

/** Partial record with a relative next offset and a trailing word discriminator. */
typedef struct FieldRelativeRecord18
{
    u32 unk00;
    u8 unk04[8];
    u32 unk0c;
    u8 unk10[8];
    u32 unk18;
} FieldRelativeRecord18;

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00254730);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00254FB0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00255060);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00255180);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00255360);

bool func_002553D0(void* object, const void* input, float* zero_output, float* small_output)
{
    const FieldScalar04* state = (const FieldScalar04*)input;

    if (!(state->unk04 <= 0.0f))
    {
        *zero_output = 0.0f;
        *small_output = 0.05f;
        return true;
    }

    return false;
}

s32 func_00255410(void* object)
{
    return 16;
}

s32 func_00255420(void* object)
{
    return 4;
}

/**
 * @brief Initialize the receiver, then pass it to the shared owner.
 * @param object Receiver to initialize and process.
 */
void func_00255430(void* object)
{
    func_4D7EB0(object);
    func_121E80(D_001B6620, object);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00255460);

void func_002556A0(FieldRecordQueue* object)
{
    advance_record_queue(object);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00255770);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00255880);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00255D20);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00255FB0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_002560D0);

void func_00256140(void* object)
{
    FieldByteFlags34* state = (FieldByteFlags34*)object;

    state->unk34_0 = 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00256160);

void func_002563A0(void* object)
{
    FieldAdvanceQueue34* state = (FieldAdvanceQueue34*)object;

    advance_record_queue(state);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00256470);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00256580);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00256A20);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00256CB0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00256DD0);

void func_00256E40(void* object)
{
    FieldByteFlags34* state = (FieldByteFlags34*)object;

    state->unk34_0 = 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00256E60);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00256F20);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00257000);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_002570E0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_002570F0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00257100);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00257110);

s32 func_00257120(void* object)
{
    return 9;
}

/**
 * @brief Initialize the receiver, then pass it to the shared owner.
 * @param object Receiver to initialize and process.
 */
void func_00257130(void* object)
{
    func_4D7EB0(object);
    func_121E80(D_001B6620, object);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00257160);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_002571B0);

void func_00258310(void* object)
{
    FieldSetFlag04* state = (FieldSetFlag04*)object;

    state->unk04_0 = 1;
}

void func_00258330(void* object)
{
    FieldSetFlag39* state = (FieldSetFlag39*)object;

    state->unk39_1 = 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00258350);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_002583F0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00258940);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00258950);

void func_002589F0(void* object, u32 value)
{
    FieldWord18* state = (FieldWord18*)object;

    state->unk18 = value;
}

void func_00258A00(void* object)
{
    FieldClearFlag20* state = (FieldClearFlag20*)object;

    state->unk20_0 = 0;
}

void FieldBoundingSphere::func_001E73D0(const FieldMatrix44* matrix)
{
    if (unk20_0)
    {
        return;
    }

    func_00433730(matrix, &unk1c0, &unk1d0);
    unk20_0 = 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00258A80);

FieldVec4A* FieldBoundingBox::func_001E6FC0(s32 face)
{
    if (unk130[face].w == 0.0f)
    {
        FieldVec4A points[3];

        switch (face)
        {
        case 0:
            points[0] = unkb0[0];
            points[1] = unkb0[4];
            points[2] = unkb0[5];
            break;
        case 1:
            points[0] = unkb0[0];
            points[1] = unkb0[1];
            points[2] = unkb0[3];
            break;
        case 2:
            points[0] = unkb0[5];
            points[1] = unkb0[4];
            points[2] = unkb0[6];
            break;
        case 3:
            points[0] = unkb0[0];
            points[1] = unkb0[2];
            points[2] = unkb0[6];
            break;
        case 4:
            points[0] = unkb0[1];
            points[1] = unkb0[5];
            points[2] = unkb0[7];
            break;
        case 5:
            points[0] = unkb0[2];
            points[1] = unkb0[3];
            points[2] = unkb0[7];
            break;
        }

        triangle_plane(points, &unk130[face]);
    }

    return &unk130[face];
}

void FieldBoundingBox::func_001E73D0(const FieldMatrix44* matrix)
{
    s32 i;

    if (unk20_0)
    {
        return;
    }

    vu0_load_matrix(matrix);

    for (i = 0; i < 8; i++)
    {
        func_004336E0(&unk30[i], &unkb0[i]);
    }

    func_004336E0(&unk190, &unk1a0);
    unk20_0 = 1;
}

void FieldBoundingBox::build_from_record(FieldRecord150220* source, const FieldMatrix44* matrix, float scale)
{
    const FieldVec4A* center = &source->unk10;
    unk18 = source;

    for (s32 i = 0; i < 8; i++)
    {
        unk30[i] = *center;
        unk30[i].w = 1.0f;
    }

    unk30[0].x += source->unk00;
    unk30[0].y -= source->unk04;
    unk30[0].z += source->unk08;
    unk30[1].x += source->unk00;
    unk30[1].y -= source->unk04;
    unk30[1].z -= source->unk08;
    unk30[2].x += source->unk00;
    unk30[2].y += source->unk04;
    unk30[2].z += source->unk08;
    unk30[3].x += source->unk00;
    unk30[3].y += source->unk04;
    unk30[3].z -= source->unk08;
    unk30[4].x -= source->unk00;
    unk30[4].y -= source->unk04;
    unk30[4].z += source->unk08;
    unk30[5].x -= source->unk00;
    unk30[5].y -= source->unk04;
    unk30[5].z -= source->unk08;
    unk30[6].x -= source->unk00;
    unk30[6].y += source->unk04;
    unk30[6].z += source->unk08;
    unk30[7].x -= source->unk00;
    unk30[7].y += source->unk04;
    unk30[7].z -= source->unk08;
    unk190 = *center;

    if (matrix)
    {
        vu0_load_matrix(matrix);

        for (s32 i = 0; i < 8; i++)
        {
            func_004336E0(&unk30[i], &unk30[i]);
        }
    }
}

void func_002590D0(void* object)
{
    FieldSetFlag20* state = (FieldSetFlag20*)object;

    state->unk20_0 = 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_002590F0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00259180);

void func_00259220(void* object)
{
    FieldWordReset20* state = (FieldWordReset20*)object;

    state->unk20_0 = 0;
    state->unk13c = 0;
    state->unk14c = 0;
    state->unk15c = 0;
    state->unk16c = 0;
    state->unk17c = 0;
    state->unk18c = 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00259260);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_002592B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00259450);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00259600);

/**
 * @brief Query a height entry's grid at a point inside its band.
 * @param point Point to query.
 * @param height Receives the grid height.
 * @param range Margin added to the band; zero skips the band test.
 * @return True with the height written, false outside the band or the grid.
 */
bool FieldHeightEntry::query_height(const FieldVec4A* point, float* height, s16 range)
{
    if (range)
    {
        if (top + range < point->y)
        {
            return false;
        }

        if (bottom - range > point->y)
        {
            return false;
        }
    }

    float ground = func_004E7250(grid, reinterpret_cast<const LibVector4*>(point));

    if (grid->out_of_range)
    {
        return false;
    }

    *height = ground;
    return true;
}

/**
 * @brief Point a height entry at a grid and work out its band: the heights of the grid's highest and lowest cells,
 *        holes skipped, in world space.
 * @param grid Grid transform.
 */
void FieldHeightEntry::bind_grid(LibClass175530* grid)
{
    this->grid = grid;
    s16 highest = -0x7FFE;
    s16 lowest = 0x7FFE;
    LibHeightGrid* cells = grid->grid;
    s32 count = cells->stride * cells->rows;
    s16* heights = cells->heights;

    for (s32 i = 0; i < count; i++, heights++)
    {
        s16 height = *heights;

        if (height != LIB_HEIGHT_GRID_HOLE)
        {
            if (highest < height)
            {
                highest = height;
            }

            if (height < lowest)
            {
                lowest = height;
            }
        }
    }

    if (!grid->matrix_ready)
    {
        grid->update_transform_matrix();
    }

    LibVector4 translation;
    LibVector4 scales;
    translation.x = grid->base_transform.m[0][3];
    translation.y = grid->base_transform.m[1][3];
    translation.z = grid->base_transform.m[2][3];
    translation.w = 1.0f;
    vu0_start_microprogram_7f0_rows(&grid->transform);
    vu0_wait_microprogram();
    vu0_read_vf6(&scales);
    top = translation.y + highest * scales.y;
    bottom = translation.y + lowest * scales.y;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00259920);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_002599F0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00259AC0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00259BA0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00259DC0);

s32 field_context_test_entry_flag(const FieldKeyedFlagOwnerD8* object, u32 key)
{
    FieldResourceListNode* node;
    FieldKeyedFlagList14* list = object->unkd8;
    FieldResourceListNode* sentinel = &list->unk14;
    node = sentinel;

    for (;;)
    {
        node = node->next;

        if (node == 0 || sentinel == node)
        {
            break;
        }

        FieldKeyedFlagElement28* element = (FieldKeyedFlagElement28*)node;

        if (key == element->unk28)
        {
            return element->unk2c_0;
        }
    }

    return 0;
}

u32 field_context_get_entry_value(const FieldKeyedFlagOwnerD8* object, u32 key)
{
    FieldResourceListNode* node;
    FieldKeyedFlagList14* list = object->unkd8;
    FieldResourceListNode* sentinel = &list->unk14;
    node = sentinel;

    for (;;)
    {
        node = node->next;

        if (node == 0 || sentinel == node)
        {
            break;
        }

        const FieldKeyedWordElement28* element = (const FieldKeyedWordElement28*)node;

        if (key == element->unk28)
        {
            return element->unk14;
        }
    }

    return 0;
}

void field_context_apply_entry_value(FieldKeyedFlagOwnerD8* object, u32 key, s32 value)
{
    FieldResourceListNode* sentinel = &object->unkd8->unk14;
    FieldResourceListNode* node = sentinel;

    for (;;)
    {
        node = node->next;

        if (node == 0 || sentinel == node)
        {
            break;
        }

        FieldKeyedFlagElement28* element = (FieldKeyedFlagElement28*)node;

        if (key == element->unk28)
        {
            func_001E7020(element, value);
            break;
        }
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00259F10);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00259FD0);

s32 func_0025A040(const FieldKeyedFlagOwnerD8* object, s32 key)
{
    const FieldResourceListNode* node = &object->unkdc;
    const FieldResourceListNode* sentinel = node;

    for (;;)
    {
        node = node->next;
        bool absent = !node;

        if (absent || sentinel == node)
        {
            break;
        }

        const FieldKeyedStateElementE4* element = (const FieldKeyedStateElementE4*)node;

        if (key == element->unke4)
        {
            bool active;

            if (element->unkfd <= 0 || element->unkfd >= 6)
            {
                active = false;
            }
            else
            {
                active = true;
            }

            if (active)
            {
                return 1;
            }
        }
    }

    return 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_0025A0C0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_0025A230);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_0025A410);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_0025A6E0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_0025A770);

void FieldRoot26FF70::func_0026FF70()
{
    struct FieldMapShapeChannel* object = unkA8;
    FieldContext26FF70* context;
    func_0045B210(object, unkB0);
    func_0045B110(object, static_cast<LibScene*>(unk7C));
    context = unkD8;

    if (context->unk8c != 0)
    {
        object->create_shape_nodes_with_animation(context);
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_0025A830);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_0025A9A0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_0025AA30);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_0025AC80);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_0025B0F0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_0025B2D0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_0025B370);

FieldFloatRecord16* func_0025BB50(FieldFloatRecord16* object)
{
    object->unk00 = object->unk04 = object->unk08 = object->unk0c = 0.0f;
    return object;
}

void func_0025BB70(FieldMirroredFlags* object, u32 value)
{
    object->unk1dc = value;
    object->unk1f6_1 = (value & 0x2) != 0;
}

void func_0025BBA0(FieldMirroredFlags* object, void* data, u32 flags)
{
    object->unk1f6_0 = 0;
    object->unk1d0 = data;
    object->unk1dc = flags;
    object->unk1f6_1 = (flags & 0x2) != 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_0025BBF0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_0025BDD0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_0025BE50);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_0025C0A0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_0025C1E0);

/**
 * @brief Initialize the object, then invoke its callback at vtable offset 0x10.
 * @param object Receiver to initialize and dispatch.
 */
void func_0025C290(FieldCallbackDispatch10* object)
{
    func_4D7EB0(object);
    object->callback();
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_0025C2D0);

/**
 * @brief Initialize the receiver, then pass it to the shared owner.
 * @param object Receiver to initialize and process.
 */
void func_0025C360(void* object)
{
    func_4D7EB0(object);
    func_121E80(D_001B6620, object);
}

s32 func_0025C390(void* object)
{
    return 4;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_0025C3A0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_0025C3B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_0025C3C0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_0025C3D0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_0025C3E0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_0025C4C0);

void func_0025C580(void* object)
{
    func_43ACC0((u8*)object + 0x20);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_0025C5A0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_0025C620);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_0025C650);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_0025C700);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_0025CE20);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_0025DDD0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_0025E7F0);

/** Lookup values read from the receiver's referenced state. */
struct FieldLookupState11C
{
    u8 unk00[0x11C];
    struct
    {
        u8 unk00[0x24];
        u32 first;
        u32 second;
    }* values;
};

/**
 * @brief Register the receiver's lookup state and refresh the receiver.
 * @param object Receiver containing the lookup state at offset 0x11C.
 */
void func_0025E9A0(FieldLookupState11C* object)
{
    func_4DB530(g_vector_track_pool, object->values->first, object->values->second);
    func_4EABF0(object);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_0025E9E0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_0025EB20);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_0025FC90);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_0025FDC0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00260140);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", __ct__16FieldClass153720Fv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00260CA0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00260D40);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_002610C0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_002611C0);

void func_00261470(void* object)
{
    FieldSetFlag04* state = (FieldSetFlag04*)object;

    state->unk04_0 = 1;
}

s32 func_00261490(void* object)
{
    return 3;
}

void func_002614A0(void* object)
{
    FieldByte60* state = (FieldByte60*)object;

    state->unk60 = 9;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_002614B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_002614C0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_002614D0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_002614E0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00261590);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", update_nodes__16FieldClass150D50Fv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00261940);

void func_00261A00(void* object, u32 value)
{
    FieldWord3B4* state = (FieldWord3B4*)object;

    state->unk3b4 = value;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00261A10);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00261BF0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00261D90);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00261DD0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", __dt__20FieldIdleCommandListFv);

bool func_00261FC0(const void* object)
{
    const FieldWordPredicate0C* state = (const FieldWordPredicate0C*)object;

    return state->unk0c != 0;
}

void* func_00261FD0(const FieldKeyedFloatState98* object)
{
    return object->unk88;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00261FE0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00261FF0);

s32 func_00262000(const void* source)
{
    const FieldRelativeRecord18* record = (const FieldRelativeRecord18*)source;

    for (;;)
    {
        if (record->unk00 == 0x53414648)
        {
            break;
        }

        record = record->unk0c == 0 ? 0 : (const FieldRelativeRecord18*)((const u8*)record + record->unk0c);

        if (record == 0)
        {
            return 0;
        }
    }

    return record->unk18 == 8;
}

void func_00262060(FieldPointerReset66* object)
{
    object->unk14 = 0;
    object->unk18 = 0;
    object->unk66_1 = 0;
    object->unk10 = 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00262090);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00262160);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_002621B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_002623D0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00262AA0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00262CF0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", __ct__15FieldMotionNodeFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00262FC0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_002630E0);

FieldKeyedListElement54* func_00263230(FieldKeyedFloatState98* object, u32 key)
{
    FieldResourceListNode* node = &object->link;

    for (;;)
    {
        node = node->next;

        if (&object->link == node)
        {
            break;
        }

        if (key == ((FieldKeyedListElement54*)node)->unk54)
        {
            return (FieldKeyedListElement54*)node;
        }
    }

    return 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00263280);

void func_00263B20(FieldKeyedFloatState98* object, u32 key, u16 flags, float first, float second, float third, float fourth, float fifth)
{
    object->unkac = 300.0f;
    object->unk98 = key;
    object->unk9c = first;
    object->unka0 = second;
    object->unka8 = third;
    object->unkb0 = fourth;
    object->unkb8 = 2;
    object->unkb4 = (object->unkb4 & ~0xFF) | flags;
    object->unka4 = fifth;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00263B70);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00263CA0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00263D30);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00263E50);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00263EA0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00264090);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_002640E0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00264210);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_002642A0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_002643C0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00264410);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00264490);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00254730", func_00264680);
