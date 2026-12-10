#include "include_asm.h"
#include "main/resident_data.h"
#include "overlays/1067-00/text_001F9B70.h"
#include "angle.h"
#include "overlays/1067-00/text_0026EE10.h"
#include "overlays/1067-00/text_0027E520.h"
#include "overlays/1067-00/text_0024DE80.h"
#include "overlays/1067-00/text_00257750.h"
#include "overlays/1067-00/text_002CEAF0.h"
#include "overlays/1067-00/text_002D3BD0.h"
#include "overlays/1067-00/text_00207AF0.h"
#include "overlays/1067-00/field_shapes.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/link_system.h"
#include "overlays/lib/ui_object.h"
#include "overlays/lib/image_animation.h"
#include "overlays/lib/renderer.h"
#include "overlays/1067-00/text_00212560.h"
#include "overlays/1067-00/field_class_154C10.h"
#include "overlays/lib/light_list.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/1067-00/text_0021FB80.h"
#include "overlays/lib/scene.h"
#include "main/sound.h"
#include "overlays/1067-00/text_00202240.h"
#include "vu0.h"

extern "C" void func_4D9F40(FieldWordAt210*, const FieldWordAt210*);

extern "C" u8 D_001B6518;


struct FieldScriptCursorF32 { u8 pad[0x548]; float* current; };
struct FieldScriptCursorS8 { u8 pad[0x548]; s8* current; };
struct FieldScriptCursorS32 { u8 pad[0x548]; s32* current; };
struct FieldFlagScriptCursor
{
    u8 pad[0x4C8];
    u8 bit0 : 1;
    u8 rest : 7;
    u8 pad4C9[0x7F];
    u32* current;
};
struct FieldScriptCursorU16 { u8 pad[0x548]; u16* current; };
struct FieldScriptCursorF14 { u8 pad[0x14]; float value; u8 pad18[0x530]; u32* current; };
struct FieldScriptCursorU32 { u8 pad[0x548]; u32* current; };
struct FieldContext68 { u8 pad[0x68]; void* target; };
struct FieldContext08E0 { u8 pad[0xE0]; FieldOwner24E860* target; };
struct FieldContext08Flags { u8 pad[0xF3]; u8 valueF3; u8 valueF4; };

struct FieldFloatA4 { u8 pad[0xA4]; float value; };
struct FieldPair57C { u8 pad[0x57C]; FieldFloatA4* first; FieldFloatA4* second; };
struct FieldFloat1F8 { u8 pad[0x1F8]; float value; };
struct FieldByte5C8 { u8 pad[0x5C8]; u8 value; };
struct FieldFlags208 { u8 pad[0x208]; u32 flags; };
struct FieldScriptVec { u8 pad[0x428]; float x; float y; float z; u32 flags; };
struct FieldSourceVec { u8 pad[0x20]; float x; float y; float z; u8 rest[0x44]; u32 flags; };
struct FieldRecord20 {
    u32 unk0;
    u32 value4;
    u8 flag8 : 1;
    u8 other8 : 7;
    u8 pad9[3];
    s32 indexC;
    u32 value10;
    u8 byte14;
    u8 byte15;
    u8 flag160 : 1;
    u8 flag161 : 1;
    u8 flag162 : 1;
    u8 other16 : 5;
    u8 pad17[9];
};
struct FieldRecords {
    u8 pad0[0x1C];
    FieldRecord20* records;
    u32 value20;
    s32 count;
    u8 pad28[5];
    u8 byte2D;
    u8 byte2E;
    u8 byte2F;
};

extern "C" void* func_0020F520(void*);

extern "C" void func_00232090(FieldObject232090*, s8);

extern "C" void func_00222840(void*, void*);

extern "C" void func_00238530(void*, void*);

struct FieldLatePointer40
{
    char unused00[0x38];
    FieldLatePointer40* unk38;
    void* unk3C;
    void* unk40;
    char unused44[5];
    unsigned char unk49_0 : 1;
};

union FieldLateVec4
{
    u32 words[4];
    unsigned __int128 qword;
};

struct FieldLateLarge
{
    u8 unk00[0x5D8];
    s32 unk5D8;
    u8 unk5DC[4];
    FieldLateVec4 unk5E0;
    FieldLateVec4 unk5F0;
    s32 unk600;
    u8 unk604_0 : 1;
};

extern "C" void func_00217AD0(FieldLateLarge*);

extern "C" void func_001FEDF0(FieldLateLarge*);

struct FieldLateRecord20
{
    u8 unk00[4];
    s32 unk04;
    u8 unk08_0 : 1;
    u8 unk08_rest : 7;
    u8 unk09[3];
    s32 unk0C;
    s32 unk10;
    u8 unk14;
    u8 unk15;
    u8 unk16_0 : 1;
    u8 unk16_1 : 1;
    u8 unk16_2 : 1;
    u8 unk16_rest : 5;
    u8 unk17[9];
};

struct FieldLateRecords
{
    u8 unk00[0x1C];
    FieldLateRecord20* records;
    s32 unk20;
    s32 count;
    u8 unk28[5];
    u8 unk2D;
    u8 unk2E;
    u8 unk2F;
    u8 unk30[8];
    void* unk38;
    s32 unk3C;
    u8 unk40[4];
    u8 unk44;
    u8 unk45_0 : 1;
};


struct FieldLateFloatArgs
{
    u8 unk00[0x548];
    u32* args;
};

extern "C" void func_0020F050(FieldLateFloatArgs*, u32, float, float, float, float);

class FieldLateDeleting
{
public:
    virtual void unk00(s32);
};



class FieldLateIndexedObject
{
public:
    virtual void unk00();

    virtual void unk04();

    virtual void unk08();

    u8 pad04[0x68];
    u16 kind;
    u8 unk6E[0x1D6];
    u32 key244;
    u8 unk248[0xC];
    u32 key254;
    u8 unk258[0x1C];
    u32 key274;
};

struct FieldLateCommandStream
{
    u8 unk00[0x548];
    u32* args;
};

extern "C" void func_4289B0(FieldLateIndexedObject*);

extern "C" void func_428C80(FieldLateIndexedObject*);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_001F9B70", func_001F9B70);

/** Partial FieldListObject subclass with vtable D_1507C0 in main data. */
class FieldClass1507C0 : public FieldListObject
{
public:
    /** @brief Destroy the object. */
    virtual ~FieldClass1507C0();

    /**
     * @brief Report the list kind used when registration requests the default.
     * @return Nine.
     */
    virtual s32 get_default_list_kind();

    /** @brief Detach the object and queue it for release. */
    virtual void func_001DD7B0();

    /** @brief Remove the object, then show or hide the current field's items by mode. */
    virtual void update();

    s32 unk14;
    float unk18;
};

/** @brief Destroy the object. */
FieldClass1507C0::~FieldClass1507C0()
{
}

/** @brief Detach the object and queue it for release. */
void FieldClass1507C0::func_001DD7B0()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

/**
 * @brief Report the list kind used when registration requests the default.
 * @return Nine.
 */
s32 FieldClass1507C0::get_default_list_kind()
{
    return 9;
}

extern "C" s32 func_001FA2B0(FieldScriptCursorU32* cursor)
{
    D_001B6518 = (*cursor->current & 1) != 0;
    return 1;
}

extern "C" s32 func_001FA2D0(FieldLateCommandStream* stream)
{
    u32* arg = stream->args;
    stream->args = arg + 1;
    u32 key = *arg;

    if (key & 0x80000000)
    {
        key &= 0x7FFFFFFF;

        for (s32 i = 0; i < 64; i++)
        {
            FieldLateIndexedObject* entry = reinterpret_cast<FieldLateIndexedObject*>(D_00507E50[i]);

            if (entry)
            {
                switch (entry->kind)
                {
                case 0x4041:
                    if (key == entry->key244)
                    {
                        func_4289B0(entry);
                        lib_object_detach_owner(entry);
                        entry->unk08();
                    }

                    break;
                case 0x4042:
                    if (key == entry->key254)
                    {
                        func_4289B0(entry);
                        lib_object_detach_owner(entry);
                        entry->unk08();
                    }

                    break;
                }
            }
        }
    }
    else
    {
        for (s32 i = 0; i < 64; i++)
        {
            FieldLateIndexedObject* entry = reinterpret_cast<FieldLateIndexedObject*>(D_00507CD0[i]);

            if (entry && entry->kind == 0x4040 && key == entry->key274)
            {
                func_428C80(entry);
                lib_object_detach_owner(entry);
                entry->unk08();
            }
        }
    }

    return 1;
}

/**
 * @brief Move every delayed field shape with the given owner id to the next three script floats.
 * @param cursor Script cursor: owner id (bit 31 selects the box shapes), then the position.
 * @return Always 1.
 */
extern "C" s32 func_001FA460(FieldScriptCursorU32* cursor)
{
    u32 owner = *cursor->current++;
    s32 count;
    LibClass173490Entry position(0.0f, 0.0f, 0.0f, 1.0f);

    position.x = *reinterpret_cast<float*>(cursor->current++);
    position.y = *reinterpret_cast<float*>(cursor->current++);
    position.z = *reinterpret_cast<float*>(cursor->current++);

    if (owner & 0x80000000)
    {
        count = func_00428AF0();

        for (s32 i = 0; i < count; i++)
        {
            LibListObject* object = D_00507E50[i];

            switch (static_cast<LibTransformOwner*>(object)->type_id)
            {
            case 0x4041:
                if ((owner & 0x7FFFFFFF) == static_cast<FieldClass150B60*>(object)->owner_id)
                {
                    static_cast<FieldClass150B60*>(object)->set_translation_vector(reinterpret_cast<LibVector4*>(&position));
                }

                break;
            case 0x4042:
                if ((owner & 0x7FFFFFFF) == static_cast<FieldClass150AD0*>(object)->owner_id)
                {
                    static_cast<FieldClass150AD0*>(object)->set_translation_vector(reinterpret_cast<LibVector4*>(&position));
                }

                break;
            }
        }
    }
    else
    {
        count = func_00428B40();

        for (s32 i = 0; i < count; i++)
        {
            LibListObject* object = D_00507CD0[i];

            if (static_cast<LibTransformOwner*>(object)->type_id == 0x4040 &&
                owner == static_cast<FieldClass150A40*>(object)->owner_id)
            {
                static_cast<FieldClass150A40*>(object)->set_translation_vector(reinterpret_cast<LibVector4*>(&position));
            }
        }
    }

    return 1;
}

/**
 * @brief Create a delayed box shape from the script floats and add it to the update list.
 * @param cursor Script cursor: position, orientation, the two extents, unk214 and an optional owner id.
 * @param count Argument count; an eleventh argument is the owner id.
 * @return Always 1.
 */
extern "C" s32 func_001FA630(FieldScriptCursorF32* cursor, u32 count)
{
    LibVector4 position;
    LibVector4 orientation;

    position.x = *cursor->current++;
    position.y = *cursor->current++;
    position.z = *cursor->current++;
    position.w = 1.0f;
    orientation.x = *cursor->current++;
    orientation.y = *cursor->current++;
    orientation.z = *cursor->current++;
    orientation.w = *cursor->current++;
    float extent_x = *cursor->current++;
    float extent_z = *cursor->current++;
    float unk214 = *cursor->current++;
    s32 owner = -1;

    if (count > 10)
    {
        owner = *reinterpret_cast<s32*>(cursor->current);
    }

    if (extent_x < 0.0f)
    {
        FieldClass150B60* shape = new (0) FieldClass150B60;
        shape->set_translation_vector(&position);
        shape->set_orientation(&orientation);
        shape->unk214 = unk214;
        shape->owner_id = owner;
        func_00428A50(shape, 1);
        g_update_list->append_node(shape, -1);
    }
    else
    {
        FieldClass150AD0* shape = new (0) FieldClass150AD0;
        shape->set_translation_vector(&position);
        shape->set_orientation(&orientation);
        shape->unk214 = unk214;
        shape->extent_x = extent_x;
        shape->extent_z = extent_z;
        shape->owner_id = owner;
        func_00428A50(shape, 1);
        g_update_list->append_node(shape, -1);
    }

    return 1;
}

static inline void copy_vector_with_y(LibVector4* destination, const LibVector4* source, float y)
{
    LibVector4 copy;
    copy_vector(&copy, source);
    copy.y = y;
    copy_vector(destination, &copy);
}

/**
 * @brief Create a delayed capsule shape from the script floats and add it to the update list.
 * @param cursor Script cursor: position, orientation, radius, length, unk214 and an optional owner id.
 * @param count Argument count; an eleventh argument is the owner id.
 * @return Always 1.
 */
extern "C" s32 func_001FA8E0(FieldScriptCursorF32* cursor, u32 count)
{
    LibVector4 position;
    LibVector4 orientation;

    position.x = *cursor->current++;
    position.y = *cursor->current++;
    position.z = *cursor->current++;
    position.w = 1.0f;
    orientation.x = *cursor->current++;
    orientation.y = *cursor->current++;
    orientation.z = *cursor->current++;
    orientation.w = *cursor->current++;
    float radius = *cursor->current++;
    float length = *cursor->current++;
    float unk214 = *cursor->current++;
    s32 owner = -1;

    if (count > 10)
    {
        owner = *reinterpret_cast<s32*>(cursor->current);
    }

    FieldClass150A40* const shape = new (0) FieldClass150A40;
    LibVector4* axis = &shape->local_axis;
    copy_vector(&shape->local_point, &LibClass173490Entry(0.0f, 0.0f, 0.0f, 1.0f));
    copy_vector(axis, &LibClass173490Entry(0.0f, 1.0f, 0.0f, 1.0f));
    shape->unk210 = 1;
    shape->owner_id = owner;
    shape->set_translation_vector(&position);
    shape->set_orientation(&orientation);
    shape->unk214 = unk214;
    shape->unk220 = radius;
    copy_vector_with_y(axis, &shape->local_axis, length);
    shape->transform_dirty = 1;
    func_00428D20(shape, 1);
    g_update_list->append_node(shape, -1);
    return 1;
}

extern "C" s32 func_001FAB10(FieldScriptCursorU32* cursor)
{
    func_002D4AA0(static_cast<FieldClass150A20*>(((FieldContext68*)g_field_context_ref->context)->target),
                  *cursor->current);
    return 1;
}

/**
 * @brief Script command: create an occluder node from the script's id, placement and size, and add it to the
 * context's occluder list.
 * @param cursor Script cursor: id, position, orientation, half width, half depth and a flag word.
 * @return Always 1.
 */
extern "C" s32 func_001FAB40(FieldScriptCursorF32* cursor)
{
    LibVector4 translation;
    LibVector4 orientation;
    FieldClass150A20* object = new FieldClass150A20;

    if (object)
    {
        s32 id = *reinterpret_cast<s32*>(cursor->current++);
        translation.x = *cursor->current++;
        translation.y = *cursor->current++;
        translation.z = *cursor->current++;
        orientation.x = *cursor->current++;
        orientation.y = *cursor->current++;
        orientation.z = *cursor->current++;
        orientation.w = *cursor->current++;
        float half_width = *cursor->current++;
        float half_depth = *cursor->current++;
        func_002D47F0(object, id, &translation, &orientation, half_width, half_depth, (*reinterpret_cast<u32*>(cursor->current) & 1) != 0);
        g_field_context_ref->context->unk68->append_node(object, -1);
    }

    return 1;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_001F9B70", func_001FACE0);

/**
 * @brief Set a renderer pass's fog from script flags; only flag 2 updates the settings, and it also sets the
 * enable flag.
 * @param pass Pass to update.
 * @param flags Script flags: 2 enables fog, 4 and 8 set the two mode flags.
 * @param color Fog colour.
 * @param level Fog level.
 * @param near_distance Near fog distance.
 * @param far_distance Far fog distance.
 */
static inline void field_set_pass_fog(LibRendererPass* pass, u32 flags, u32 color, s8 level, float near_distance,
                                      float far_distance)
{
    if (flags & 2)
    {
        pass->unkae = (flags & 4) != 0;
        pass->unkad = (flags & 8) != 0;
        pass->unkac = level;
        pass->unka8 = color;
        pass->unka0 = near_distance;
        pass->unka4 = far_distance;
    }

    pass->unkaf = (flags & 2) != 0;
}

/**
 * @brief Script command: set the fog of the first or second renderer pass.
 * @param cursor Script cursor; reads the flags, the colour word and the near and far distances.
 * @return 1.
 */
extern "C" s32 func_001FB090(FieldScriptCursorU32* cursor)
{
    u32 flags = *cursor->current++;
    u32 color = *cursor->current & 0xFFFFFF;
    s8 level = *cursor->current++ >> 24;
    float near_distance = *reinterpret_cast<float*>(cursor->current++);
    float far_distance = *reinterpret_cast<float*>(cursor->current);

    if (flags & 1)
    {
        field_set_pass_fog(static_cast<LibRenderer*>(g_renderer)->unk4468, flags, color, level, near_distance, far_distance);
    }
    else
    {
        field_set_pass_fog(static_cast<LibRenderer*>(g_renderer)->unk4464, flags, color, level, near_distance, far_distance);
    }

    return 1;
}

/**
 * @brief Script command: start the named fade state's first transition on the current object, waiting until the
 * object is ready.
 * @param cursor Script cursor; reads a 16-byte name, the time, then the value when given.
 * @param count Number of argument words.
 * @return 1 once started, or 0 to retry next frame.
 */
extern "C" s32 func_001FB180(FieldScriptCursorF14* cursor, u32 count)
{
    FieldClass150F90* object = g_field_context_ref->context->unk08->current_object;

    if (!object || !object->func_00204420())
    {
        cursor->value = 1.0f;
        return 0;
    }

    const char* name = reinterpret_cast<const char*>(cursor->current);
    cursor->current += 4;
    float time = *reinterpret_cast<float*>(cursor->current++);
    s32 value = 0;

    if (count > 5)
    {
        value = *cursor->current;
    }

    FieldFadeState289EF0* state = static_cast<FieldFadeState289EF0*>(func_0026F800(
        reinterpret_cast<FieldKeyedStateOwner26F870*>(g_field_context_ref->context->unk08->current_object), name));

    if (state)
    {
        func_00289EF0(state, value, time);
    }

    return 1;
}

/**
 * @brief Script command: start the named fade state's second transition on the current object, waiting until the
 * object is ready.
 * @param cursor Script cursor; reads a 16-byte name, the time, then the value when given.
 * @param count Number of argument words.
 * @return 1 once started, or 0 to retry next frame.
 */
extern "C" s32 func_001FB260(FieldScriptCursorF14* cursor, u32 count)
{
    s32 value;
    float time;
    FieldClass150F90* object = g_field_context_ref->context->unk08->current_object;

    if (!object || !object->func_00204420())
    {
        cursor->value = 1.0f;
        return 0;
    }

    const char* name = reinterpret_cast<const char*>(cursor->current);
    cursor->current += 4;
    time = *reinterpret_cast<float*>(cursor->current++);
    value = 0;

    if (count > 5)
    {
        value = *cursor->current;
    }

    FieldFadeState289EF0* state =
        static_cast<FieldFadeState289EF0*>(func_0026F800(reinterpret_cast<FieldKeyedStateOwner26F870*>(object), name));

    if (state)
    {
        func_00289FB0(state, value, time);
    }

    return 1;
}

/** Partial field item: hidden flag in bit 0 of unk6a, world matrix at 0xD0 and bounding sphere at 0x7B0. */
struct FieldSceneItem
{
    /**
     * @brief Read the flag word.
     * @return The flags at offset 0x6A.
     */
    u16 flags() const
    {
        return unk6a;
    }

    u8 unk00[0x6A];
    u16 unk6a;
    u8 unk6c[0x64];
    float matrix[4][4];
    u8 unk110[0x6A0];
    FieldVec4A bounds;
};

/** Partial item kind with its mode byte at offset 0xF. */
struct FieldSceneItemKind
{
    u8 unk00[0xF];
    u8 unk0f;
};

/** Sixteen-byte item record. */
struct FieldSceneItemRecord
{
    u8 unk00;
    u8 unk01[7];
    FieldSceneItem* item;
    FieldSceneItemKind* kind;
};

/** Partial item count holder. */
struct FieldSceneItemCount
{
    u32 unk00;
    s32 unk04;
};

/** Partial item table: records at offset 0x18 and their count holder at offset 0x20. */
struct FieldSceneItemTable
{
    u8 unk00[0x18];
    FieldSceneItemRecord* records;
    u32 unk1c;
    FieldSceneItemCount* count;
};

/**
 * @brief Measure the vector's xyz length.
 * @param v Vector to measure.
 * @return Length of the xyz components.
 */
static inline float field_length(const FieldVec4B& v)
{
    FieldVec4A out;
    vu0_length_xyz(&out, &v);
    return out.x;
}

/**
 * @brief Remove the object, then show or hide the current field's mode-one items.
 *
 * Mode 0 shows them all, mode 1 hides the ones marked with bit 4, and mode 2 hides the ones whose bounding sphere
 * is at least unk18 away from the camera.
 */
void FieldClass1507C0::update()
{
    FieldClass150F90* field = g_field_context_ref->context->unk08->current_object;

    if (!field)
    {
        return;
    }

    FieldSceneItemTable* table = static_cast<FieldSceneItemTable*>(field->unk7c);

    if (!table)
    {
        return;
    }

    lib_object_detach_owner(this);
    func_001DD7B0();
    s32 count = table->count->unk04;

    switch (unk14)
    {
    case 0:
        for (s32 i = 0; i < count; i++)
        {
            FieldSceneItemRecord* records = table->records;
            FieldSceneItem* item = records[i].item;

            if (records[i].unk00 == 0 && records[i].kind->unk0f == 1)
            {
                item->unk6a &= ~1;
            }
        }

        break;
    case 1:
        for (s32 i = 0; i < count; i++)
        {
            FieldSceneItemRecord* records = table->records;
            FieldSceneItem* item = records[i].item;

            if (records[i].unk00 == 0 && records[i].kind->unk0f == 1)
            {
                if (item->flags() & 0x10)
                {
                    item->unk6a |= 1;
                }
            }
        }

        break;
    case 2:
    {
        FieldClass1514D0* motion = &static_cast<FieldClass152410*>(g_field_context_ref->context->unk14)->unk30;
        const FieldVec4B& camera = reinterpret_cast<const FieldVec4B&>(motion->unk10);

        for (s32 i = 0; i < count; i++)
        {
            FieldSceneItemRecord* records = table->records;
            FieldSceneItem* item = records[i].item;

            if (records[i].unk00 == 0 && records[i].kind->unk0f == 1)
            {
                FieldVec4A* bounds = &item->bounds;
                FieldVec4B offset;
                offset.x = item->matrix[0][3];
                offset.y = item->matrix[1][3];
                offset.z = item->matrix[2][3];
                offset.w = 1.0f;
                offset = camera - offset;

                if (field_length(offset) - bounds->w >= unk18)
                {
                    item->unk6a |= 1;
                }
            }
        }

        break;
    }
    }
}

/**
 * @brief Script command: add a FieldClass1507C0 to the update list with a value and a duration.
 * @param cursor Script cursor; reads the value, then the duration when given.
 * @param count Number of arguments; the duration defaults to 1000.
 * @return 1.
 */
extern "C" s32 func_001FB5D0(FieldScriptCursorS32* cursor, u32 count)
{
    float duration = 1000.0f;
    s32 value = *cursor->current++;

    if (count > 1)
    {
        duration = *reinterpret_cast<float*>(cursor->current);
    }

    FieldClass1507C0* object = new (0) FieldClass1507C0;
    object->unk14 = value;
    object->unk18 = duration;
    g_update_list->append_node(object, -1);
    return 1;
}

extern "C" void func_0026F1F0(FieldClass150F90* object);

/**
 * @brief Script command: add state flags to the current field and apply the newly set ones.
 *
 * Bit 3 rebuilds the field's model entries, bit 4 those of every listed actor that wants it, bit 6 goes to the
 * context's FieldClass15B0E0, bit 8 turns on the model lights, bit 11 sets the clear colour from the model, and
 * bits 24 and 25 move the sound listener.
 * @param cursor Script cursor; reads the flags.
 * @return 1, or 0 with the wait cleared when there is no current field.
 */
extern "C" s32 func_001FB6A0(FieldScriptCursorF14* cursor)
{
    u32 old_flags;
    u32 flags;
    FieldClass150060* head;
    FieldClass150060* current;
    FieldClass154C10* field;

    field = static_cast<FieldClass154C10*>(g_field_context_ref->context->unk08->current_object);

    if (!field)
    {
        cursor->value = 1.0f;
        return 0;
    }

    old_flags = field->unk1e0;
    flags = *cursor->current;
    func_00270EB0(reinterpret_cast<FieldState270EE0*>(field), flags | old_flags);

    if (!(old_flags & 0x8) && (flags & 0x8))
    {
        func_004724A0(static_cast<LibEntryManager*>(field->unk7c));
    }

    if (!(old_flags & 0x10) && (flags & 0x10))
    {
        head = static_cast<FieldClass150060*>(g_field_context_ref->context->unk04);
        current = head;

        while (true)
        {
            current = current->unk08;

            if (head == current)
            {
                break;
            }

            FieldClass150F90* actor = static_cast<FieldClass150F90*>(current);

            if ((actor->unk78 & 0x8) && !(actor->unk78 & 0x10) && actor->func_00204420() && actor->unk7c)
            {
                func_004724A0(static_cast<LibEntryManager*>(actor->unk7c));
            }
        }
    }

    if (g_field_context_ref->context->unk64)
    {
        reinterpret_cast<FieldClass15B0E0*>(g_field_context_ref->context->unk64)->func_002D2210((flags & 0x40) != 0);
    }

    if (flags & 0x100)
    {
        func_0026F1F0(field);
    }

    if (flags & 0x800)
    {
        u32 color = static_cast<LibScene*>(field->unk7c)->unk98;
        g_display->set_clear_color(color & 0xFF, (color >> 8) & 0xFF, (color >> 16) & 0xFF, 0x7F);
        g_field_context_ref->context->unk08->unkf5_4 = 1;
    }

    if (flags & 0x1000000)
    {
        resident_sound_set_listener(g_sound, static_cast<FieldClass152410*>(g_field_context_ref->context->unk14)->unk308, 0.0f, 0.0f);
    }

    if (flags & 0x2000000)
    {
        resident_sound_set_listener(g_sound, static_cast<FieldClass152410*>(g_field_context_ref->context->unk14)->unk30.unk00, 300.0f, 1000.0f);
    }

    return 1;
}

extern "C" s32 func_001FB8C0(FieldScriptCursorS32* cursor)
{
    s32* arg = cursor->current;
    cursor->current = arg + 1;
    s32 first = *arg;
    s32 second = *cursor->current;

    if (first >= 0)
    {
        ((FieldContext08Flags*)g_field_context_ref->context->unk08)->valueF3 = first;
    }

    if (second >= 0)
    {
        ((FieldContext08Flags*)g_field_context_ref->context->unk08)->valueF4 = second;
    }

    return 1;
}

/**
 * @brief Script command: move the camera towards a target over a duration.
 * @param cursor Script cursor; reads the duration, then the target unless only one argument was given.
 * @param count Number of arguments.
 * @return 1.
 */
extern "C" s32 func_001FB910(FieldScriptCursorF32* cursor, u32 count)
{
    FieldClass153CD0* camera = reinterpret_cast<FieldClass153CD0*>(g_field_context_ref->context->unk08);
    float duration = *reinterpret_cast<u32*>(cursor->current++);
    FieldVec4A target;

    if (count > 1) {
        target.x = *cursor->current++;
        target.y = *cursor->current++;
        target.z = *cursor->current;
    } else {
        target = *reinterpret_cast<FieldVec4A*>(&camera->unk80);
    }

    func_00258680(camera, duration, reinterpret_cast<FieldVec4B*>(&target));
    return 1;
}

extern "C" s32 func_001FB9D0(FieldFlagScriptCursor* cursor)
{
    if (!cursor->bit0)
    {
        return 1;
    }

    func_00258C90(g_field_context_ref->context->unk08, *cursor->current, 0, 0);
    return 1;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_001F9B70", update__16FieldClass150BF0Fv);

/** @brief Detach the object and queue it for release. */
void FieldClass150BF0::func_001DD7B0()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

/**
 * @brief Multiply the first three components of two vectors, keeping the left vector's fourth.
 * @param left Vector to scale.
 * @param right Per-component factors.
 * @return The product.
 */
static inline FieldVec4B multiply_xyz(const FieldVec4B& left, const FieldVec4B& right)
{
    FieldVec4B result(left);
    result.x *= right.x;
    result.y *= right.y;
    result.z *= right.z;
    return result;
}

/**
 * @brief Start a key-0x39 object.
 * @param object Object to start.
 * @param word Script word.
 * @param count Second script word as a float.
 */
extern "C" void func_001FBD40(FieldClass150BF0* object, u32 word, float count)
{
    if (word & 0x1000000)
    {
        object->unk40.set(reinterpret_cast<FieldClass153CD0*>(g_field_context_ref->context->unk08)->unk80);
        object->unk50.set(FieldVec4B(1.0f, 1.0f, 1.0f, 1.0f));
    }
    else
    {
        object->unk50.x = (word & 0xFF) / 128.0f;
        object->unk50.y = ((word >> 8) & 0xFF) / 128.0f;
        object->unk50.z = ((word >> 16) & 0xFF) / 128.0f;
        object->unk50.w = 1.0f;
        object->unk40 = multiply_xyz(object->unk50, reinterpret_cast<FieldClass153CD0*>(g_field_context_ref->context->unk08)->unk80);
    }

    object->unk40.w = 1.0f;
    object->unk60 = count;
}

/** @brief Use key 0x39 and copy the ambient colour and the field object's colour. */
inline FieldClass150BF0::FieldClass150BF0()
{
    unk18 = 0x39;
    FieldClass154C10* field = static_cast<FieldClass154C10*>(reinterpret_cast<FieldClass153CD0*>(g_field_context_ref->context->unk08)->current_object);

    if (field)
    {
        unk20 = reinterpret_cast<const FieldVec4A&>(g_light_list->unk310);
        unk30 = field->unkc0;
    }

    unk64 = 0;
}

/**
 * @brief Script command: find or create the script's key-0x39 object, then start it with the next word and the
 * argument count.
 * @param script Script context.
 * @return 1.
 */
extern "C" s32 func_001FBEE0(FieldClass151D40* script)
{
    FieldClass150BF0* object = static_cast<FieldClass150BF0*>(func_00217A90(script, 0x39));

    if (!object)
    {
        object = new FieldClass150BF0;
        static_cast<FieldClass1502A0&>(*script).append_node(object, -1);
    }

    func_001FBD40(object, script->current[0], script->current[1]);
    return 1;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_001F9B70", func_001FC020);

extern "C" void func_001FC370(void* object)
{
    func_004DB570(object);
}

extern "C" void func_001FC390(void* object, void* other)
{
    func_00222840(object, other);
    func_00238530(object, other);
}

extern "C" void func_001FC3D0(FieldLatePointer40* object, FieldLatePointer40* target)
{
    object->unk49_0 = 1;
    object->unk38 = target;
    object->unk38->unk40 = object->unk3C;
    object->unk40 = 0;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_001F9B70", func_001FC400);

extern "C" void func_001FC900(FieldLateLarge* object)
{
    func_00217AD0(object);
    FieldLateVec4 first;
    first.words[0] = 0;
    first.words[1] = 0;
    first.words[2] = 0;
    first.words[3] = 0;
    object->unk5E0.qword = first.qword;
    FieldLateVec4 second;
    second.words[0] = 0;
    second.words[1] = 0;
    second.words[2] = 0;
    second.words[3] = 0;
    object->unk5F0.qword = second.qword;
    object->unk600 = 0;
    object->unk5D8 = 0;
    object->unk604_0 = 0;
    func_001FEDF0(object);
}

extern "C" void func_001FC980(FieldHeldObject20* object)
{
    func_0027E7D0(object);
    object->unk250 = 0;
    lib_object_detach_owner(object);
    resident_enqueue_object(g_resident_release_queues, object);
}

/**
 * @brief Reset request slots, counts, and auxiliary-file settings.
 * Existing buffer addresses are cleared without freeing their storage.
 * @param object Context loader view containing the allocated request slots.
 */
extern "C" void field_reset_context_resource_requests(FieldLateRecords* object)
{
    if (object->records != 0)
    {
        for (int i = 0; i < object->count; i++)
        {
            FieldLateRecord20* record = &object->records[i];
            record->unk0C = -1;
            record->unk04 = 0;
            record->unk10 = 0;
            record->unk16_0 = 0;
            record->unk16_1 = 1;
            record->unk08_0 = 0;
            record->unk16_2 = 0;
            record->unk14 = 0;
            record->unk15 = 0;
        }
    }

    object->unk20 = 0;
    object->unk2F = 0;
    object->unk2D = 0;
    object->unk2E = 0;
    object->unk38 = 0;
    object->unk2F = 1;
    object->unk45_0 = 0;
    object->unk3C = 10;
    object->unk44 = 0;
}

/** @brief Initialize the inherited resource loader. */
FieldHeapSceneResourceLoader::FieldHeapSceneResourceLoader()
{
}

extern "C" s32 func_001FCBD0(FieldScriptCursorU32* cursor)
{
    FieldOwner24E860* target = ((FieldContext08E0*)g_field_context_ref->context->unk08)->target;

    if (target == 0)
    {
        return 1;
    }

    func_0024E860(target, *cursor->current);
    return 1;
}

extern "C" s32 func_001FCC20(FieldScriptCursorF14* cursor)
{
    if (field_context_test_entry_flag(g_field_context_ref->context->unk08->current_object, *cursor->current))
    {
        cursor->value = 1.0f;
        return 0;
    }

    return 1;
}

extern "C" s32 func_001FCC80(FieldScriptCursorU32* cursor)
{
    u32* arg = cursor->current;
    cursor->current = arg + 1;
    u32 key = *arg;
    field_context_apply_entry_value(g_field_context_ref->context->unk08->current_object, key, *cursor->current);
    return 1;
}

/**
 * @brief Pass the next script word and the following script byte to the current object's callback.
 * @param cursor Script cursor.
 * @return Always 1.
 */
extern "C" s32 func_001FCCD0(FieldScriptCursorU32* cursor)
{
    FieldCallbackState* object = reinterpret_cast<FieldCallbackState*>(g_field_context_ref->context->unk08->current_object);
    u32 context = *cursor->current++;
    func_0020BDD0(object, reinterpret_cast<void*>(context), *reinterpret_cast<u8*>(cursor->current));
    return 1;
}

extern "C" s32 func_001FCD20(FieldScriptCursorU16* cursor)
{
    func_0026FF10(g_field_context_ref->context->unk08->current_object, *cursor->current);
    return 1;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_001F9B70", func_001FCD60);

/** Argument words of the script command that starts a field update callback. */
struct FieldCallbackArguments
{
    s32 kind;
    u32 mode;
    s32 x;
    s32 y;
    s32 z;
    s32 range;
    s32 angle;
    u8 extra[4];
};

/**
 * @brief Set up a field update callback.
 * @param callback Callback to set up.
 * @param kind Callback kind.
 * @param position Centre position.
 * @param mode Mode bits.
 * @param extra Extra argument words, or null.
 * @param flag Context flag 2 at offset 0xDD.
 * @param range Range.
 * @param angle Angle in radians.
 */
extern "C" void func_001FC400(FieldClass150C10* callback, s32 kind, const FieldVec4B* position, u32 mode,
                              const void* extra, u32 flag, float range, float angle);

/**
 * @brief Script command: start a field update callback at a position, with an optional angle in degrees and extra
 * words, and clear context flag 2 at offset 0xDD.
 * @param object Script object; its argument words are at offset 0x548.
 * @param count Number of argument words.
 * @return Always 1.
 */
extern "C" s32 func_001FD180(FieldScriptObject151D40* object, u32 count)
{
    FieldClass150C10* callback = new FieldClass150C10;
    const FieldCallbackArguments* arguments = reinterpret_cast<const FieldCallbackArguments*>(object->unk548);
    s32 kind = arguments->kind;
    u32 mode = arguments->mode >> 8;
    FieldVec4B position(arguments->x, arguments->y, arguments->z, 1.0f);
    float range = arguments->range;
    float angle = range;
    const void* extra = 0;

    if (count > 6)
    {
        s32 degrees = reinterpret_cast<const FieldCallbackArguments*>(object->unk548)->angle;

        if (degrees < 0)
        {
            angle = range;
        }
        else
        {
            angle = TWO_PI * degrees / 360.0f;
        }

        if (count > 7)
        {
            extra = reinterpret_cast<const FieldCallbackArguments*>(object->unk548)->extra;
        }
    }

    func_001FC400(callback, kind, &position, mode, extra, g_field_context_ref->context->unkdd.unk2, range, angle);
    field_set_update_callback(g_field_context_ref->context, callback);
    g_field_context_ref->context->unkdd.unk2 = 0;
    object->unk14 = 1.0f;
    return 1;
}

extern "C" s32 func_001FD340(void* object)
{
    FieldClass1507A0* target = func_00217A90(static_cast<FieldClass151D40*>(object), 5);

    if (target)
    {
        lib_object_detach_owner(target);
        target->func_001DD7B0();
    }

    return 1;
}

extern "C" s32 func_001FD390(FieldLateFloatArgs* object, u32 count)
{
    float w = 1.0f;
    float z = 0.0f;
    u32* first = object->args;
    object->args = first + 1;
    float x = (float)*first;
    u32* second = object->args;
    object->args = second + 1;
    float y = (float)*second;

    if (count > 2)
    {
        u32* third = object->args;
        object->args = third + 1;
        z = (float)*third;

        if (count > 3)
        {
            w = *(float*)object->args;
        }
    }

    func_0020F050(object, count, x, y, z, w);
    return 1;
}

/** LibClass172C60 field effect that removes itself once its fade runs out. */
class FieldClass1507E0 : public LibClass172C60
{
public:
    /**
     * @brief Release storage through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);

    /** @brief Destroy the effect and its Lib bases. */
    virtual ~FieldClass1507E0();

    /** @brief Update the effect, then advance the fade on unk270 and remove the effect when it ends. */
    virtual void update();

    u8 unk280[4];
    FieldTimedValueState unk284;
};

/** LibClass172B40 field effect that removes itself once its fade runs out. */
class FieldClass150870 : public LibClass172B40
{
public:
    /**
     * @brief Release storage through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);

    /** @brief Destroy the effect and its Lib bases. */
    virtual ~FieldClass150870();

    /** @brief Update the effect, then advance the fade on unk220 and remove the effect when it ends. */
    virtual void update();

    u8 unk240[4];
    FieldTimedValueState unk244;
};

/** LibClass172CF0 field effect that removes itself once its fade runs out. */
class FieldClass150900 : public LibClass172CF0
{
public:
    /**
     * @brief Release storage through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);

    /** @brief Destroy the effect and its Lib bases. */
    virtual ~FieldClass150900();

    /** @brief Update the effect, then advance the fade on unk220 and remove the effect when it ends. */
    virtual void update();

    u8 unk240[4];
    FieldTimedValueState unk244;
};

/** @brief Destroy the effect and its Lib bases. */
FieldClass1507E0::~FieldClass1507E0()
{
}

/** @brief Update the effect, then advance the fade on unk270 and remove the effect when it ends. */
void FieldClass1507E0::update()
{
    LibClass172C60::update();
    float value = unk270;

    if (field_update_timed_value(&unk284, &value))
    {
        field_request_object_slot_removal(g_field_context_ref->context->object_slots, this);
    }
    else
    {
        unk270 = value;
    }
}

/** @brief Destroy the effect and its Lib bases. */
FieldClass150870::~FieldClass150870()
{
}

/** @brief Update the effect, then advance the fade on unk220 and remove the effect when it ends. */
void FieldClass150870::update()
{
    LibClass172B40::update();
    float value = unk220;

    if (field_update_timed_value(&unk244, &value))
    {
        field_request_object_slot_removal(g_field_context_ref->context->object_slots, this);
    }
    else
    {
        unk220 = value;
    }
}

/** @brief Destroy the effect and its Lib bases. */
FieldClass150900::~FieldClass150900()
{
}

/** @brief Update the effect, then advance the fade on unk220 and remove the effect when it ends. */
void FieldClass150900::update()
{
    LibClass172CF0::update();
    float value = unk220;

    if (field_update_timed_value(&unk244, &value))
    {
        field_request_object_slot_removal(g_field_context_ref->context->object_slots, this);
    }
    else
    {
        unk220 = value;
    }
}

extern "C" void func_001FD780(FieldLateDeleting* object)
{
    func_002D47A0(object);
    lib_object_detach_owner(object);

    if (object)
    {
        object->unk00(1);
    }
}

/** @brief Destroy the object. */
FieldClass150A20::~FieldClass150A20()
{
}
