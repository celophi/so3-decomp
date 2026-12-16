#include "include_asm.h"
#include "overlays/1067-00/field_class_154D40.h"
#include "overlays/1067-00/field_class_154EF0.h"
#include "overlays/1067-00/text_002C04E0.h"
#include "main/resident_data.h"
#include "overlays/1067-00/text_0027E520.h"
#include "vu0.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/1067-00/field_class_153400.h"
#include "overlays/1067-00/text_001DED80_callbacks.h"
#include "overlays/lib/camera_context.h"
#include "overlays/lib/heap_probe.h"
#include "main/utility.h"
#include "overlays/1067-00/field_class_154E20_inlines.h"
#include "overlays/1067-00/text_00212560.h"
#include "overlays/lib/grid_frame_vu0.h"
#include "overlays/1067-00/segment_clamp_vu0.h"
#include "ee.h"
#include "sdk/main/libc_guess_0013C948.h"
#include "overlays/1067-00/text_0022DC70.h"
#include "overlays/1067-00/text_0023DC90.h"
#include "overlays/1067-00/field_random.h"
#include "overlays/1067-00/text_00272360.h"

/** Partial receiver with a float at offset 0x48. */
struct FieldFloat48
{
    u8 pad[0x48];
    float value;
};

extern "C" float g_frame_ticks;

struct FieldTable14
{
    u8 pad[0x14];
    u8* entries;
};

struct FieldGrid20
{
    u8 pad[0x10];
    u32 rows;
    u8 pad14[0xC];
    u8* entries;
};

struct FieldWord1C
{
    u8 pad[0x1C];
    u32 value;
};

struct FieldWord0C
{
    u8 pad[0xC];
    u32 value;
};

struct FieldWord10
{
    u8 pad[0x10];
    u32 value;
};

struct FieldWord14
{
    u8 pad[0x14];
    u32 value;
};

struct FieldFlags1C
{
    u8 pad[0x1C];
    u32 flags;
};

struct FieldByteCB
{
    u8 pad[0xCB];
    u8 value;
};

struct FieldBytePtr10
{
    u8 pad[0x10];
    FieldByteCB* target;
};

struct FieldBitFlags1C
{
    u8 pad[0x1C];
    u8 active : 1;
    u8 reserved : 7;
};

struct FieldInputBlock
{
    u8 pad[0x2C];
    const u8* data;
    s32 count;
    u8 unk34;
};

struct FieldEntry90
{
    u8 data[0x90];
};

struct FieldCollection90
{
    u8 pad[0x14];
    FieldEntry90* entries;
};

struct FieldCell40
{
    u8 data[0x40];
};

struct FieldGrid40
{
    u8 pad[0x10];
    s32 width;
    u8 pad14[0xC];
    FieldCell40* cells;
};

struct FieldSignedWord1C
{
    u8 pad[0x1C];
    s32 value;
};

struct FieldSignedWord0C
{
    u8 pad[0xC];
    s32 value;
};

struct FieldSignedWord10
{
    u8 pad[0x10];
    s32 value;
};

struct FieldPointer14
{
    u8 pad[0x14];
    void* value;
};

struct FieldState100
{
    u8 pad[0x3B];
    u8 unk3b;
    u8 pad3c[0x34];
    s32 unk70;
    u8 pad74[0x44];
    s32 unkB8;
    u8 padBC[0x44];
    s32 unk100;
};

struct FieldFloat2C
{
    u8 pad[0x2C];
    float value;
};

struct FieldEntry50
{
    u8 data[0x50];
};

struct FieldCollection50
{
    u8 pad[0x14];
    FieldEntry50* entries;
};


extern "C" void func_4C74E0(FieldState100* state);

extern "C" void func_462320(FieldState100* state, s32, s32);

struct FieldWord28
{
    u8 pad[0x28];
    u32 value;
};

struct FieldInputMode2C29D0
{
    u8 pad[0x2C];
    u8* input;
    u32 unk30;
    u8 mode;
};

struct FieldCollection
{
    u8 pad00[0xC];
    s32 unk0C;
    s32 unk10;
    char* unk14;
    u8 pad18[4];
    s32 unk1C;
    char* unk20;
};

/** Flag byte at offset 0x47 of a FieldNode. */
struct FieldNodeFlags47
{
    u8 unk0 : 1;
    u8 unk1 : 1;
    u8 unk2 : 1;
    u8 unk3 : 1;
    u8 unk4 : 1;
    u8 unk5 : 1;
    u8 unk6 : 1;
    u8 unk7 : 1;
};

/** Partial node a FieldPair links, with the field object it stands for. */
struct FieldThing
{
    u8 pad00[0x10];
    LibUpdateList* owner;
    u8 pad14[4];
    FieldClass150F90* target;
    u32 flags;
    u8 pad20[0x10];
    float unk30;
    u8 pad34[0xE];
    u8 unk42;
    u8 pad43[2];
    s8 unk45;
    u8 pad46;
    FieldNodeFlags47 unk47;
};

/** Partial list node linking two FieldThing nodes and the actor copy made for them. */
class FieldPair : public FieldListObject
{
public:
    u8 pad14[4];
    FieldClass152F00* actor;
    u8 pad1c[0x14];
    FieldVec4A unk30;
    FieldThing* first;
    FieldThing* second;
    float timer;
    s8 state;
    u8 flag0 : 1;
    u8 flag1 : 1;
    u8 flag2 : 1;
    u8 flag3 : 1;
    u8 flag4 : 1;
    u8 flag5 : 1;
    u8 flag6 : 1;
    u8 flag7 : 1;
};

struct FieldMotion
{
    u8 pad00[0x28];
    s32 unk28;
    u8 pad2C[4];
    float unk30;
    u8 pad34[8];
    s16 unk3C;
    s16 unk3E;
    u8 unk40;
    u8 unk41;
    u8 pad42[4];
    u8 unk46;
    u8 flag0 : 1;
    u8 flag1 : 1;
    u8 flag2 : 1;
    u8 flag3 : 1;
    u8 flag4 : 1;
    u8 flag5 : 1;
    u8 flag6 : 1;
    u8 flag7 : 1;
};


/** Partial object a FieldNode attaches to, holding the actor it turns. */
struct FieldNodeTarget
{
    u8 unk00[0x18];
    FieldClass152430* actor;
    u8 unk1c[0x14];
    FieldVec4A unk30;
};

/** Partial per-key record of a FieldList, with a heading offset in degrees. */
struct FieldNodeRecord14
{
    float x;
    float y;
    float z;
    float heading;
    u8 kind;
    u8 flag0 : 1;
    u8 flag1_7 : 7;
    u8 unk12[2];
};

/** Partial list object kept in a FieldList, with flags and a signed key. */
class FieldNode : public FieldListObject
{
public:
    /**
     * @brief Read the next node in the list.
     * @return The next node, or the list's sentinel.
     */
    FieldNode* next()
    {
        return static_cast<FieldNode*>(unk08);
    }

    u8 unk14[4];
    void* unk18;
    u32 flags;
    s8 key;
    u8 unk21[3];
    FieldNodeTarget* unk24;
    u8 unk28[0xC];
    float unk34;
    float unk38;
    s16 unk3c;
    u8 unk3e[5];
    u8 unk43;
    u8 unk44;
    u8 unk45[2];
    FieldNodeFlags47 unk47;
    u8 unk48[0x1C];
    u8 unk64;
};

struct FieldList
{
    u8 pad00[0x20];
    FieldNode sentinel;
    u8 pad88[0x10];
    FieldClass150EB0* unk98[0x1A];
    FieldNodeRecord14* records;
    u8 pad104[8];
    s8* keys;
    float unk110;
    float unk114;
    u8 pad118[8];
    s8 counts[6];
    s8 unk126;
    s8 unk127;
    s8 unk128;
    u8 pad129[3];
    u8 unk12c_0 : 1;
    u8 unk12c_1 : 1;
    u8 unk12c_2 : 1;
    u8 unk12c_3 : 1;
    u8 unk12c_4_7 : 4;
    u8 pad12d[3];
    u32 unk130;
    u8 pad134[5];
    s8 unk139;
};

struct FieldState28
{
    u8 pad00[0x28];
    s32 unk28;
};

struct FieldSelector
{
    u8 pad00[0x2C];
    const u8* unk2C;
    void* unk30;
    u8 unk34;
};
extern "C" s8 D_30EAFC[];

/** Partial FieldClass154E20 object with vtable D_15AA70 in main data. */
class FieldClass15AA70 : public FieldClass154E20
{
public:
    /** @brief Start with a full 60-tick timer, no row and key 0x12. */
    FieldClass15AA70()
    {
        remaining_ticks = 60.0f;
        unk1c = 0;
        key = 0x12;
    }

    /** @brief Destroy the object. */
    virtual ~FieldClass15AA70();

    /**
     * @brief Set the linked model to blended primitive kind 0 with fog off and a bounding sphere of radius 60000.
     * @param target Linked model.
     */
    virtual void func_slot1c(LibObject1751A0* target);

    /** @brief Start the effect once, then count its time down and add grid cells until it runs out. */
    virtual void update();

    /** @brief Place three grey cells at random spots around the anchor's transformed position. */
    virtual void func_slot20();

    /** @brief Create the grid for this object. */
    virtual void func_slot30();

    u8 unk28[8];
    FieldVec4A unk30;
    LibTransformOwner* anchor;
    float remaining_ticks;
    u8 unk48[8];
};

/** @brief Destroy the object. */
FieldClass15A040::~FieldClass15A040()
{
}

extern "C" int func_002C0550(void* object)
{
    return 3;
}

extern "C" void func_002C0560(FieldWord28* self)
{
    self->value = 0;
}

extern "C" float func_002C0570(const FieldFloat2C* self)
{
    return self->value;
}

extern "C" int func_002C0580(void* object)
{
    return 1;
}

extern "C" FieldCell40* func_002C0590(FieldGrid40* self, s32 row, s32 column)
{
    return &self->cells[row * (self->width - 1) + column];
}

extern "C" FieldEntry50* func_002C05B0(FieldCollection50* self, s32 index)
{
    return &self->entries[index];
}

/** Partial grid cell moved by func_002C0AF0: position at 0x10 and velocity at 0x30. */
struct FieldDriftCell
{
    u8 unk00[0x10];
    FieldVec4A position;
    u8 unk20[0x10];
    FieldVec4A velocity;
};

/** Partial FieldClass15A040 row cell: position, colour, brightness, distance travelled, speed, size and a flag. */
struct FieldDriftParticle
{
    u8 unk00[0x10];
    FieldVec4A position;
    FieldVec4A colour;
    float brightness;
    float distance;
    float speed;
    float size;
    u8 unk40_0 : 1;
};

/**
 * @brief Find a particle's colour.
 * @param particle Particle to read.
 * @return Its colour.
 */
static inline FieldVec4A* drift_colour(FieldDriftParticle* particle)
{
    return &particle->colour;
}

// TODO: The no-op float casts and the separate colour pointer per channel are the only shapes I found that give the
// target's load order and registers; I think the original went through small helpers here.
/**
 * @brief Move the live particles along their trails, copy each particle and its trail end into the output, grow the
 *        vf26/vf27 bounds, brighten them up to their limit, and once they have travelled far enough fade them out and
 *        retire the dark ones.
 * @param capacity Output budget, counted in steps of the column count.
 * @param output FieldParticleOutput records.
 * @return Entries used.
 */
s32 FieldClass15A040::func_slot18(s32 capacity, void* output)
{
    FieldParticleOutput* record = static_cast<FieldParticleOutput*>(output);
    s32 processed = 0;
    float step = g_frame_seconds * unk38;

    while (processed < capacity && unk28 < unk0C)
    {
        if (!unk1C->test(unk28))
        {
            unk28++;
            continue;
        }

        FieldDriftParticle* particle = static_cast<FieldDriftParticle*>(row_at(unk28));
        FieldDriftCell* cell = static_cast<FieldDriftCell*>(cell_at(unk28, 0));
        reinterpret_cast<FieldVec4B&>(particle->position) += reinterpret_cast<const FieldVec4B&>(cell->velocity) * step;
        FieldVec4A trail = particle->position;
        trail.x += unk34 * static_cast<float>(particle->size);
        trail.z += unk30 * static_cast<float>(particle->size);
        cell->position = trail;
        record->unk00.set(particle->position);
        vu0_load_vf1(&record->unk00);
        record->unk10.set(*drift_colour(particle));
        field_copy_vector(&record->unk20, FieldVec4B(6.0f, 0.0f, 0.0f, 1.0f));
        vu0_extend_bounds_vf1();
        field_copy_vector(&record[1].unk00, reinterpret_cast<const FieldVec4B&>(cell->position));
        record[1].unk10.set(*drift_colour(particle));
        field_copy_vector(&record[1].unk20, FieldVec4B(6.0f, 0.0f, 0.0f, 1.0f));

        if (!particle->unk40_0)
        {
            bool full = true;
            FieldVec4A* red = &particle->colour;
            float limit = unk40 * static_cast<float>(particle->brightness);
            float rise = 240.0f * g_frame_seconds;
            red->x += rise;

            if (!(red->x < limit))
            {
                red->x = limit;
            }
            else
            {
                full = false;
            }

            particle->colour.y += rise;
            limit = unk44 * static_cast<float>(particle->brightness);

            FieldVec4A* green = &particle->colour;

            if (!(green->y < limit))
            {
                green->y = limit;
            }
            else
            {
                full = false;
            }

            particle->colour.z += rise;
            limit = unk48 * static_cast<float>(particle->brightness);

            FieldVec4A* blue = &particle->colour;

            if (!(blue->z < limit))
            {
                blue->z = limit;
            }
            else
            {
                full = false;
            }

            if (full)
            {
                particle->unk40_0 = 1;
            }
        }

        if (unk50_0)
        {
            float size = 3200.0f * g_frame_seconds + static_cast<float>(particle->size);

            if (size <= 3000.0f)
            {
                particle->size = size;
            }
        }

        if (!(particle->size <= 6.0f) && !unk50_0)
        {
            float size = particle->size - 1600.0f * g_frame_seconds;

            if (size < 6.0f)
            {
                size = 6.0f;
            }

            particle->size = size;
        }

        float travelled = particle->distance + step * particle->speed;
        particle->distance = travelled;

        if (!(travelled < unk2c))
        {
            particle->unk40_0 = 1;
            bool dark = true;
            float fall = 240.0f * g_frame_seconds;
            FieldVec4A* red = &particle->colour;
            particle->colour.x -= fall;

            if (particle->colour.x <= 0.0f)
            {
                red->x = 0.0f;
            }
            else
            {
                dark = false;
            }

            FieldVec4A* green = &particle->colour;
            particle->colour.y -= fall;

            if (particle->colour.y <= 0.0f)
            {
                green->y = 0.0f;
            }
            else
            {
                dark = false;
            }

            FieldVec4A* blue = &particle->colour;
            particle->colour.z -= fall;

            if (particle->colour.z <= 0.0f)
            {
                blue->z = 0.0f;
            }
            else
            {
                dark = false;
            }

            if (dark)
            {
                unk1C->reset(unk28);
            }
        }

        record += unk10;
        unk28++;
        processed += unk10;
    }

    return processed;
}

/**
 * @brief Copy a colour through a pointer to it.
 * @param destination Colour receiving the copy.
 * @param source Colour to copy.
 */
static inline void set_drift_colour(FieldVec4A* destination, const FieldVec4A* source)
{
    *destination = *source;
}

/**
 * @brief Measure the vector's xyz length.
 * @param v Vector to measure.
 * @return Length of the xyz components.
 */
static inline float drift_length(const FieldVec4B& v)
{
    FieldVec4A out;
    vu0_length_xyz(&out, &v);
    return out.x;
}

/**
 * @brief Measure a vector's xyz length.
 * @param v Vector to measure.
 * @return Length of the xyz components.
 */
static inline float drift_distance(const FieldVec4B& v)
{
    return drift_length(v);
}

/**
 * @brief Set a particle's colour to black with the given alpha.
 * @param particle Particle to update.
 * @param alpha Alpha component.
 */
static inline void set_drift_alpha(FieldDriftParticle* particle, float alpha)
{
    set_drift_colour(&particle->colour, &FieldVec4A(0.0f, 0.0f, 0.0f, alpha));
}

/**
 * @brief Set a particle's brightness.
 * @param particle Particle to update.
 * @param brightness New brightness.
 */
static inline void set_drift_brightness(FieldDriftParticle* particle, float brightness)
{
    particle->brightness = brightness;
}

/**
 * @brief Spawn the object's particles on a random arc around its position.
 *
 * Stops early when the grid has no free cell.
 * @param object Emitter.
 */
extern "C" void func_002C0AF0(FieldClass15A1E0* object)
{
    FieldDriftParticle* particle = 0;
    s32 index = 0;
    s32 count = static_cast<FieldClass15A040*>(object->unk1c)->unk38;

    for (s32 i = 0; i < count;)
    {
        FieldVec4B position;
        copy_vector(reinterpret_cast<LibVector4*>(&position), reinterpret_cast<const LibVector4*>(&FieldVec4A(0.0f, 0.0f, 0.0f, 1.0f)));
        float half_width;
        float angle = 0.01f * resident_random_range(-314, 314);
        half_width = 0.5f * -object->unk80;
        float radius = object->unk84 * lib_cosine_degree9(angle);
        position.x = object->unk9c * half_width + object->unk98 * radius;
        position.y = object->unk84 * lib_sine_degree9(angle);
        position.z = object->unk98 * half_width - object->unk9c * radius;
        position += object->unk30;
        s32 slot = object->unk18->claim_cell(reinterpret_cast<const LibVector4*>(&position),
                                                reinterpret_cast<LibClass174228**>(&particle), &index);

        if (slot == -1)
        {
            return;
        }

        FieldDriftCell* cell = static_cast<FieldDriftCell*>(object->unk1c->cell_at(slot, 0));
        cell->position = reinterpret_cast<const FieldVec4A&>(position);
        float scale = 0.01f * resident_random_range(80, 120);
        half_width = scale * object->unk88;
        position.x = object->unk9c * half_width;
        position.y = 0.0f;
        position.z = object->unk98 * half_width;
        cell->velocity = reinterpret_cast<const FieldVec4A&>(position);
        particle->speed = drift_distance(position);
        set_drift_brightness(particle, resident_random_range(196, 255));
        FieldDriftParticle* claimed = particle;
        claimed->distance = 0.0f;
        claimed->size = 6.0f;
        claimed->unk40_0 = 0;
        set_drift_alpha(claimed, 128.0f);
        i++;
    }
}

/** @brief Update the base; spawn the first particles once, then on a timer, and fade the grid in or out. */
void FieldClass15A1E0::update()
{
    FieldClass154EF0::update();

    if (unk20_2)
    {
        if (!(unka4 & 2))
        {
            unka4 |= 2;
            FieldVec4B position;
            position.w = 1.0f;
            FieldDriftParticle* particle = 0;
            s32 index = 0;
            float step = unk90 * (unk88 * g_frame_seconds);

            for (float offset = 0.0f; offset < unk80; offset += step)
            {
                copy_vector(reinterpret_cast<LibVector4*>(&position), reinterpret_cast<const LibVector4*>(&FieldVec4A(0.0f, 0.0f, 0.0f, 1.0f)));
                float angle = 0.01f * resident_random_range(-314, 314);
                float along = 0.5f * -unk80 + offset;
                float radius = unk84 * lib_cosine_degree9(angle);
                position.x = unk9c * along + unk98 * radius;
                position.y = unk84 * lib_sine_degree9(angle);
                position.z = unk98 * along - unk9c * radius;
                position += unk30;
                s32 slot = unk18->claim_cell(reinterpret_cast<const LibVector4*>(&position),
                                             reinterpret_cast<LibClass174228**>(&particle), &index);

                if (slot == -1)
                {
                    break;
                }

                FieldDriftCell* cell = static_cast<FieldDriftCell*>(unk1c->cell_at(slot, 0));
                cell->position = reinterpret_cast<const FieldVec4A&>(position);
                float scale = 0.01f * resident_random_range(80, 120);
                along = scale * unk88;
                position.x = unk9c * along;
                position.y = 0.0f;
                position.z = unk98 * along;
                cell->velocity = reinterpret_cast<const FieldVec4A&>(position);
                particle->speed = drift_distance(position);
                set_drift_brightness(particle, resident_random_range(196, 255));
                FieldDriftParticle* claimed = particle;
                claimed->distance = 0.0f;
                claimed->size = 6.0f;
                claimed->unk40_0 = 0;
                set_drift_alpha(claimed, 128.0f);
            }
        }

        float ticks = g_frame_ticks;
        unk94 -= ticks;

        if (unk94 <= 0.0f)
        {
            unk94 = unk90;
            func_002C0AF0(this);
        }

        ResidentContextObject38* context = g_field_context_ref->context->unk38;
        FieldClass15A040* grid = static_cast<FieldClass15A040*>(unk1c);

        if (!(unka4 & 1) && context->unk44c)
        {
            unka4 |= 1;
            grid->unk50_0 = 1;
        }

        if ((unka4 & 1) && !context->unk44c)
        {
            unka4 &= ~1;
            grid->unk50_0 = 0;
        }

        float scale = grid->unk38;

        if (unka4 & 1)
        {
            if (scale < 12.0f)
            {
                scale += 0.25f;
            }
        }
        else if (!(scale <= 1.0f))
        {
            scale -= 0.1f;

            if (scale < 1.0f)
            {
                scale = 1.0f;
            }
        }

        grid->unk38 = scale;
    }
}

/**
 * @brief Set up the object's placement, count, angle and colour.
 * @param object Object to set up.
 * @param x Value stored at 0x80.
 * @param y Value stored at 0x84.
 * @param count Count stored as a float at 0x90.
 * @param z Value stored at 0x88.
 * @param position Position copied to 0x30.
 * @param angle Angle in radians; its negated cosine and sine are stored too.
 * @param color Packed colour, one byte per channel.
 */
extern "C" void func_002C1190(FieldClass15A1E0* object, float x, float y, u32 count, float z, const FieldVec4A* position, float angle, u32 color)
{
    object->unk80 = x;
    object->unk84 = y;
    object->unk90 = count;
    object->unk88 = z;
    object->unk30 = *position;
    object->unk8c = angle;
    object->unka0 = color;
    object->unk98 = -lib_cosine_degree9(angle);
    object->unk9c = lib_sine_degree9(angle);
}

/**
 * @brief Set the linked model to primitive kind 2 without blending, and turn its fog off.
 * @param target Linked model.
 */
void FieldClass15A1E0::func_slot1c(LibObject1751A0* target)
{
    target->set_primitive(2, 0, 0, 0.5f);
    target->set_fog_enabled(0);
    target->unkadf = 0;
    target->unkabc = 0.0f;
    target->unkae0 = 1;
    target->unkaa4 = 1.0f;
}

/** @brief Destroy the object. */
FieldClass15A1E0::~FieldClass15A1E0()
{
}

extern "C" void func_002C1370(void* object)
{
}

/**
 * @brief Store a grid's scale and placement.
 * @param grid Grid to set up.
 * @param scale Value stored at 0x2C.
 * @param x Value stored at 0x30.
 * @param y Value stored at 0x34.
 */
static inline void set_grid_placement(FieldClass15A040* grid, float scale, float x, float y)
{
    grid->unk2c = scale;
    grid->unk30 = x;
    grid->unk34 = y;
}

/** @brief Create a 3000-cell grid in the resident heap, with the placement and colour from this object. */
void FieldClass15A1E0::func_slot30()
{
    FieldClass15A040* grid = new (0) FieldClass15A040;

    if (grid)
    {
        void* heap = resident_exchange_allocation_heap(0);
        grid->resize(3000, 2);
        resident_exchange_allocation_heap(heap);

        u32 color = unka0;

        set_grid_placement(grid, unk80, unk98, unk9c);
        grid->unk40 = (float)(color & 0xFF) / 256.0f;
        grid->unk44 = (float)((color >> 8) & 0xFF) / 256.0f;
        grid->unk48 = (float)((color >> 16) & 0xFF) / 256.0f;
        unk1c = grid;
    }
}

extern "C" int func_002C1580(void* object)
{
    return 0;
}

extern "C" void func_002C1590(void* object)
{
}

extern "C" float func_002C15A0(void* object)
{
    return 100.0f;
}

extern "C" void func_002C15B0(void* object)
{
}

extern "C" void func_002C15C0(void* object)
{
}

extern "C" void func_002C15D0(void* object)
{
}

extern "C" void func_002C15E0(void* object)
{
}

extern "C" void func_002C15F0(void* object)
{
}

extern "C" void func_002C1600(void* object)
{
}

extern "C" int func_002C1610(void* object)
{
    return 0;
}

extern "C" void func_002C1620(void* object)
{
}

extern "C" void func_002C1630(void* object)
{
}

extern "C" void func_002C1640(void* object)
{
}

extern "C" int func_002C1650(void* object)
{
    return 0;
}

extern "C" void func_002C1660(void* object)
{
}

extern "C" void func_002C1670(void* object)
{
}

extern "C" void func_002C1680(void* object)
{
}

extern "C" void func_002C1690(void* object)
{
}

extern "C" void func_002C16A0(void* object)
{
}

extern "C" int func_002C16B0(void* object)
{
    return 0;
}

extern "C" void func_002C16C0(void* object)
{
}

extern "C" int func_002C16D0(void* object)
{
    return 0;
}

extern "C" void func_002C16E0(void* object)
{
}

extern "C" float func_002C16F0(void* object)
{
    return 0.0f;
}

extern "C" void func_002C1700(void* object)
{
}

extern "C" void func_002C1710(void* object)
{
}

extern "C" int func_002C1720(void* object)
{
    return 0;
}

extern "C" void func_002C1730(void* object)
{
}

extern "C" int func_002C1740(void* object)
{
    return 0;
}

extern "C" void func_002C1750(void* object)
{
}

extern "C" float func_002C1760(void* object)
{
    return 0.0f;
}

extern "C" void func_002C1770(void* object)
{
}

/** @brief Clear the links, owner and buffers. */
FieldClass15A230::FieldClass15A230()
{
    unk04 = 0;
    unk14 = 0;
    unk18 = 0;
    unk1C = 0;
    unk20 = 0;
    unk24 = 0;
}

extern "C" u32 func_002C17E0(const FieldWord1C* object)
{
    return object->value;
}

extern "C" u32 func_002C17F0(const FieldWord0C* object)
{
    return object->value;
}

extern "C" u32 func_002C1800(const FieldWord10* object)
{
    return object->value;
}

extern "C" int func_002C1810(void* object)
{
    return 1;
}

extern "C" bool func_002C1820(const FieldWord14* object)
{
    return object->value != 0;
}

/**
 * @brief Copy another grid's size and reallocate this grid to match.
 * @param object Grid to resize.
 * @param other Grid whose size is copied.
 */
extern "C" void func_002C1830(FieldClass15A230* object, const FieldClass15A230* other)
{
    object->unk0C = other->unk0C;
    object->unk10 = other->unk10;
    object->resize(object->unk0C, object->unk10);
}

/**
 * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
 * @param object Grid to resize.
 * @param rows Cell count.
 * @param columns Secondary elements per cell plus one.
 */
extern "C" void func_002C1870(FieldClass15A230* object, s32 rows, s32 columns)
{
    object->unk14 = 0;
    object->unk20 = 0;
    delete[] object->unk18;
    object->unk18 = new (0) FieldClass15A220[rows + 2];

    if (object->unk18 == 0)
    {
        return;
    }

    delete object->unk1C;

    if (g_field_allocation_heap != 0)
    {
        void* heap = resident_exchange_allocation_heap(g_field_allocation_heap);
        object->unk1C = new (0) FieldBitset154E80(rows);

        if (object->unk1C == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        if (object->unk1C->unk08 == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            delete object->unk1C;
            object->unk1C = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        resident_exchange_allocation_heap(heap);
    }
    else
    {
        object->unk1C = new (0) FieldBitset154E80(rows);

        if (object->unk1C == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            return;
        }

        if (object->unk1C->unk08 == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            delete object->unk1C;
            object->unk1C = 0;
            return;
        }
    }

    if (columns > 1)
    {
        delete[] object->unk24;
        object->unk24 = new (0) FieldClass154E60[rows * (columns - 1) + 2];

        if (object->unk24 == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            delete object->unk1C;
            object->unk1C = 0;
            return;
        }
    }
    else
    {
        delete[] object->unk24;
        object->unk24 = 0;
    }

    if (object->unk18 != 0)
    {
        object->unk14 = (u8*)(object->unk18 + 1);
    }

    if (object->unk24 != 0)
    {
        object->unk20 = (u8*)(object->unk24 + 1);
    }

    object->unk0C = rows;
    object->unk10 = columns;
    object->unk1C->clear();
}

/** @brief Construct the empty base. */
FieldClass15A220::FieldClass15A220()
{
}

/** @brief Destroy the object. */
FieldClass15A220::~FieldClass15A220()
{
}

/** @brief Free the buffers, then destroy the object. */
FieldClass15A230::~FieldClass15A230()
{
    delete[] unk18;
    delete unk1C;
    delete[] unk24;
}

extern "C" float func_002C1F70(void* object)
{
    return 1.0f;
}

/** @brief Destroy the object. */
FieldClass15A300::~FieldClass15A300()
{
}

extern "C" int func_002C2000(void* object)
{
    return 3;
}

extern "C" void func_002C2010(FieldWord28* object)
{
    object->value = 0;
}

extern "C" float func_002C2020(void* object)
{
    return 2500.0f;
}

extern "C" int func_002C2040(void* object)
{
    return 1;
}

/** The fields FieldClass15A300's pass reads from each 0xA0-byte FieldClass15A5B0 cell. */
struct FieldFadingCell15A300
{
    u8 unk00[0x10];
    FieldVec4B position;
    FieldVec4A colour;
    u8 unk30[0x30];
    float size;
    float growth;
    float delay;
    float alpha;
    float fade;
    u8 unk74[0xC];
    FieldVec4B velocity;
    FieldVec4B acceleration;
};

/**
 * @brief Count a cell's delay down, then fade it out.
 * @param cell Cell to advance.
 * @return True once the cell is fully transparent.
 */
static inline bool fade_cell(FieldFadingCell15A300* cell)
{
    bool retire = false;

    if (cell->delay > 0.0f)
    {
        float ticks = g_frame_ticks;
        cell->delay -= ticks;
    }
    else
    {
        float ticks = g_frame_ticks;
        cell->alpha -= cell->fade * ticks;

        if (cell->alpha <= 0.0f)
        {
            cell->alpha = 0.0f;
            retire = true;
        }

        cell->colour.w = cell->alpha;
    }

    return retire;
}

/**
 * @brief Move and grow the live cells, copy them into the output, grow the vf26/vf27 bounds, and once their delay runs
 *        out fade them and retire the transparent ones.
 * @param capacity Output budget, counted in steps of the column count.
 * @param output FieldParticleOutput records.
 * @return Entries used.
 */
s32 FieldClass15A300::func_slot18(s32 capacity, void* output)
{
    FieldParticleOutput* record = static_cast<FieldParticleOutput*>(output);
    s32 processed = 0;

    while (processed < capacity && unk28 < unk0C)
    {
        if (!unk1C->test(unk28))
        {
            unk28++;
            continue;
        }

        FieldFadingCell15A300* cell = reinterpret_cast<FieldFadingCell15A300*>(unk14 + unk28 * 160);
        vu0_add_scaled_xyz(&cell->velocity, &cell->acceleration, &cell->velocity, g_frame_seconds);
        FieldVec4B* origin = &cell->position;
        vu0_add_scaled_xyz(&cell->position, &cell->velocity, origin, g_frame_seconds);
        float ticks = g_frame_ticks;
        cell->size += cell->growth * ticks;
        bool retire = fade_cell(cell);
        FieldVec4B* position = &cell->position;
        record->unk00.set(*position);
        vu0_load_vf1(&record->unk00);
        FieldVec4A* colour = &cell->colour;
        record->unk10.set(*colour);
        record->unk20.x = 0.0f;
        record->unk20.y = record->unk20.z = cell->size;
        record->unk20.w = 0.0f;
        vu0_extend_bounds_vf1();

        if (retire)
        {
            unk1C->reset(unk28);
        }

        processed += unk10;
        record += unk10;
        unk28++;
    }

    return processed;
}

extern "C" void func_002C2240(void* object)
{
}

/**
 * @brief Start a claimed cell moving and fading.
 * @param cell Claimed cell.
 * @param velocity Starting velocity.
 * @param acceleration Acceleration.
 * @param size Starting size.
 * @param growth Size added per tick.
 * @param delay Ticks before the fade starts.
 * @param alpha Starting alpha.
 * @param fade Alpha removed per tick.
 */
static inline void start_fading_cell(FieldFadingCell15A300* cell, const FieldVec4A& velocity, const FieldVec4A& acceleration,
                                     float size, float growth, float delay, float alpha, float fade)
{
    reinterpret_cast<FieldVec4A&>(cell->velocity) = velocity;
    reinterpret_cast<FieldVec4A&>(cell->acceleration) = acceleration;
    cell->size = size;
    cell->growth = growth;
    cell->delay = delay;
    cell->alpha = alpha;
    cell->fade = fade;
    cell->colour.w = cell->alpha;
}

/** @brief Update the base; until the lifetime runs out, claim a cell per interval and send it off in a random direction. */
void FieldClass15A570::update()
{
    FieldClass154EF0::update();

    if (unk20_2)
    {
        if (settings.unk04 <= 0.0f)
        {
            if (!has_set_bits())
            {
                func_001DD7B0();
            }

            return;
        }

        settings.unk04 -= g_frame_ticks;
        unkc0 += g_frame_ticks;

        if (unkc0 < settings.unk00)
        {
            return;
        }

        u32 color = settings.unk28;
        FieldVec4A colour(color & 0xFF, (color >> 8) & 0xFF, (color >> 16) & 0xFF, 128.0f);

        while (unkc0 > 0.0f)
        {
            LibClass174228* claimed;
            s32 index = 0;

            if (unk18->claim_cell(reinterpret_cast<const LibVector4*>(&position), &claimed, &index) != -1)
            {
                reinterpret_cast<FieldFadingCell15A300*>(claimed)->colour = colour;
                float alpha = ((u32)settings.unk28 >> 24) * (0.01f * resident_random_range(90, 110));
                float fade = alpha / settings.unk0c;
                FieldVec4A direction(0.0f, 0.0f, 0.0f, 1.0f);
                float angle = 0.01f * resident_random_range(-314, 314);
                direction.x = lib_cosine_degree9(angle);
                direction.y = 0.01f * (field_random_spread(20) + 90);
                direction.z = lib_sine_degree9(angle);
                func_00433730(&unk30, &direction, &direction);
                func_004CF640(&direction.x);
                FieldVec4A velocity;
                velocity.x = direction.x * settings.unk10;
                velocity.y = direction.y * settings.unk20;
                velocity.z = direction.z * settings.unk10;
                FieldVec4A acceleration;
                acceleration.x = direction.x * settings.unk14;
                acceleration.y = direction.y * settings.unk24;
                acceleration.z = direction.z * settings.unk14;
                start_fading_cell(reinterpret_cast<FieldFadingCell15A300*>(claimed), velocity, acceleration, settings.unk18,
                                  settings.unk1c, settings.unk08, alpha, fade);
            }

            unkc0 -= settings.unk00;
        }
    }
}

/**
 * @brief Set up the linked image model: primitive, fog off, flags, and the FISP image the settings select.
 * @param target Linked image model.
 */
void FieldClass15A570::func_slot1c(LibObject1751A0* target)
{
    target->set_primitive(3, 1, 1, 0.5f);
    target->set_fog_enabled(0);
    target->unkadf = 0;
    target->unkabc = 0.0f;
    target->unkae0 = 1;
    target->unkaa4 = 1.0f;

    void* data = func_00201EA0(g_field_context_ref->context->unk2c, LIB_IMAGE_SET_CHUNK_MAGIC, 0, 0);

    if (data)
    {
        u32 image;

        switch ((u8)settings.unk2c)
        {
        case 0:
            image = 1;
            break;
        case 1:
            image = 5;
            break;
        default:
            image = 4;
            break;
        }

        target->set_image(reinterpret_cast<LibResourceChunkHeader*>((reinterpret_cast<u32>(data) + 0x7F) & ~0x7F), image);
    }
}

/** @brief Destroy the object. */
FieldClass15A570::~FieldClass15A570()
{
}

/** @brief Create the grid, sized from the settings and capped at 500 cells. */
void FieldClass15A570::func_slot30()
{
    FieldClass15A300* grid = new (0) FieldClass15A300;

    if (grid)
    {
        s32 count = (settings.unk08 + settings.unk0c) / settings.unk00;

        if (count > 500)
        {
            count = 500;
        }

        grid->resize(count, 1);
        unk1c = grid;
    }
}

extern "C" void func_002C29D0(FieldInputMode2C29D0* state, u8* input, u32 unk30)
{
    state->input = input;
    state->unk30 = unk30;

    if (state->input[0] == 1)
    {
        state->mode = 1;
    }
    else
    {
        state->mode = 0;
    }
}

extern "C" int func_002C2A10(void* object)
{
    return 0;
}

extern "C" void func_002C2A20(void* object)
{
}

extern "C" float func_002C2A30(void* object)
{
    return 100.0f;
}

extern "C" void func_002C2A40(void* object)
{
}

extern "C" void func_002C2A50(void* object)
{
}

extern "C" void func_002C2A60(void* object)
{
}

extern "C" void func_002C2A70(void* object)
{
}

extern "C" void func_002C2A80(void* object)
{
}

extern "C" void func_002C2A90(void* object)
{
}

extern "C" int func_002C2AA0(void* object)
{
    return 0;
}

extern "C" void func_002C2AB0(void* object)
{
}

extern "C" void func_002C2AC0(void* object)
{
}

extern "C" void func_002C2AD0(void* object)
{
}

extern "C" int func_002C2AE0(void* object)
{
    return 0;
}

extern "C" void func_002C2AF0(void* object)
{
}

extern "C" void func_002C2B00(void* object)
{
}

extern "C" void func_002C2B10(void* object)
{
}

extern "C" void func_002C2B20(void* object)
{
}

extern "C" void func_002C2B30(void* object)
{
}

extern "C" int func_002C2B40(void* object)
{
    return 0;
}

extern "C" void func_002C2B50(void* object)
{
}

extern "C" int func_002C2B60(void* object)
{
    return 0;
}

extern "C" void func_002C2B70(void* object)
{
}

extern "C" float func_002C2B80(void* object)
{
    return 0.0f;
}

extern "C" void func_002C2B90(void* object)
{
}

extern "C" void func_002C2BA0(void* object)
{
}

extern "C" int func_002C2BB0(void* object)
{
    return 0;
}

extern "C" void func_002C2BC0(void* object)
{
}

extern "C" int func_002C2BD0(void* object)
{
    return 0;
}

extern "C" void func_002C2BE0(void* object)
{
}

extern "C" float func_002C2BF0(void* object)
{
    return 0.0f;
}

extern "C" void func_002C2C00(void* object)
{
}

/** @brief Clear the links, owner and buffers. */
FieldClass15A5C0::FieldClass15A5C0()
{
    unk04 = 0;
    unk14 = 0;
    unk18 = 0;
    unk1C = 0;
    unk20 = 0;
    unk24 = 0;
}

extern "C" char* func_002C2C70(FieldCollection* object, s32 index)
{
    return object->unk14 + index * 160;
}

extern "C" char* func_002C2C90(FieldCollection* object, s32 row, s32 column)
{
    return object->unk20 + (column + row * (object->unk10 - 1)) * 64;
}

extern "C" s32 func_002C2CB0(FieldCollection* object)
{
    return object->unk1C;
}

extern "C" s32 func_002C2CC0(FieldCollection* object)
{
    return object->unk0C;
}

extern "C" s32 func_002C2CD0(FieldCollection* object)
{
    return object->unk10;
}

extern "C" int func_002C2CE0(void* object)
{
    return 32;
}

extern "C" bool func_002C2CF0(FieldCollection* object)
{
    return object->unk14 != 0;
}

/**
 * @brief Copy another grid's size and reallocate this grid to match.
 * @param object Grid to resize.
 * @param other Grid whose size is copied.
 */
extern "C" void func_002C2D00(FieldClass15A5C0* object, const FieldClass15A5C0* other)
{
    object->unk0C = other->unk0C;
    object->unk10 = other->unk10;
    object->resize(object->unk0C, object->unk10);
}

/**
 * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
 * @param object Grid to resize.
 * @param rows Cell count.
 * @param columns Secondary elements per cell plus one.
 */
extern "C" void func_002C2D40(FieldClass15A5C0* object, s32 rows, s32 columns)
{
    object->unk14 = 0;
    object->unk20 = 0;
    delete[] object->unk18;
    object->unk18 = new (0) FieldClass15A5B0[rows + 2];

    if (object->unk18 == 0)
    {
        return;
    }

    delete object->unk1C;

    if (g_field_allocation_heap != 0)
    {
        void* heap = resident_exchange_allocation_heap(g_field_allocation_heap);
        object->unk1C = new (0) FieldBitset154E80(rows);

        if (object->unk1C == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        if (object->unk1C->unk08 == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            delete object->unk1C;
            object->unk1C = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        resident_exchange_allocation_heap(heap);
    }
    else
    {
        object->unk1C = new (0) FieldBitset154E80(rows);

        if (object->unk1C == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            return;
        }

        if (object->unk1C->unk08 == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            delete object->unk1C;
            object->unk1C = 0;
            return;
        }
    }

    if (columns > 1)
    {
        delete[] object->unk24;
        object->unk24 = new (0) FieldClass154E60[rows * (columns - 1) + 2];

        if (object->unk24 == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            delete object->unk1C;
            object->unk1C = 0;
            return;
        }
    }
    else
    {
        delete[] object->unk24;
        object->unk24 = 0;
    }

    if (object->unk18 != 0)
    {
        object->unk14 = (u8*)(object->unk18 + 1);
    }

    if (object->unk24 != 0)
    {
        object->unk20 = (u8*)(object->unk24 + 1);
    }

    object->unk0C = rows;
    object->unk10 = columns;
    object->unk1C->clear();
}

/** @brief Construct the empty base. */
FieldClass15A5B0::FieldClass15A5B0()
{
}

/** @brief Destroy the object. */
FieldClass15A5B0::~FieldClass15A5B0()
{
}

/** @brief Free the buffers, then destroy the object. */
FieldClass15A5C0::~FieldClass15A5C0()
{
    delete[] unk18;
    delete unk1C;
    delete[] unk24;
}

/**
 * @brief Advance the active cells' frame vectors and playback state into an output batch.
 * @param capacity Output budget, counted in steps of the column count.
 * @param output FieldGridOutputRecord records, each cell written at the start of its row.
 * @param preserve_row_vector Nonzero to keep the first secondary element's vector.
 */
void FieldClass15A4A0::func_002729A0(s32 capacity, void* output, s32 preserve_row_vector)
{
    if (frame_header == 0)
    {
        return;
    }

    FieldGridOutputRecord* record = static_cast<FieldGridOutputRecord*>(output);
    s32 columns = unk10;
    s32 index = unk28;
    s32 cells = unk0C;
    u64* words = unk1C->unk08;
    u64 mask = (u64)1 << (index & 63);
    s32 word_index = index / 64;
    u64 active_word = words[word_index++];

    if (skip_frame_playback != 0)
    {
        s32 consumed = 0;
        vu0_set_grid_frame_delta(g_frame_seconds);

        if (columns == 1)
        {
            while (consumed < capacity && index < cells)
            {
                u64 active = active_word & mask;
                mask <<= 1;

                if (mask == 0)
                {
                    mask = 1;
                    active_word = words[word_index++];
                }

                if (active == 0)
                {
                    index++;
                    continue;
                }

                FieldGridFrameMotion* state = &reinterpret_cast<FieldClass15A5B0*>(unk14)[index];
                vu0_load_grid_frame_vectors(&state->value, &state->rate);
                index++;
                ee_prefetch(&reinterpret_cast<FieldClass15A5B0*>(unk14)[index]);
                vu0_advance_grid_frame_vector();
                consumed += columns;
                vu0_store_grid_frame_vector(&record->frame_vector);
                vu0_store_grid_frame_vector(&state->value);
                record += columns;
            }
        }
        else
        {
            while (consumed < capacity && index < cells)
            {
                u64 active = active_word & mask;
                mask <<= 1;

                if (mask == 0)
                {
                    mask = 1;
                    active_word = words[word_index++];
                }

                if (active == 0)
                {
                    index++;
                    continue;
                }

                FieldGridFrameMotion* state = &reinterpret_cast<FieldClass15A5B0*>(unk14)[index];

                if (unk20 != 0)
                {
                    FieldGridFrameVector* previous = &reinterpret_cast<FieldObject154E60*>(unk20)[index * (columns - 1)].unk30;

                    if (preserve_row_vector == 0)
                    {
                        previous->packed = state->value.packed;
                    }

                    previous->components.frame_index = 0;
                }

                vu0_load_grid_frame_vectors(&state->value, &state->rate);
                index++;
                ee_prefetch(&reinterpret_cast<FieldClass15A5B0*>(unk14)[index]);
                vu0_advance_grid_frame_vector();
                consumed += columns;
                vu0_store_grid_frame_vector(&record->frame_vector);
                vu0_store_grid_frame_vector(&state->value);
                record += columns;
            }
        }
    }
    else
    {
        s32 consumed = 0;
        s32 frame_count = frame_header->frame_count;
        s32 loop_mode = frame_header->loop_mode;
        float frame_seconds = 1.0f / 60.0f;
        vu0_set_grid_frame_delta(g_frame_seconds);

        if (columns == 1)
        {
            while (consumed < capacity && index < cells)
            {
                u64 active = active_word & mask;
                mask <<= 1;

                if (mask == 0)
                {
                    mask = 1;
                    active_word = words[word_index++];
                }

                if (active == 0)
                {
                    index++;
                    continue;
                }

                FieldGridFrameMotion* state = &reinterpret_cast<FieldClass15A5B0*>(unk14)[index];
                FieldGridFrameState* frame = &state->frame;
                frame->remaining_time -= g_frame_seconds;
                s32 frame_index = frame->frame_index;
                vu0_load_grid_frame_vectors(&state->value, &state->rate);

                while (frame->remaining_time <= 0.0f)
                {
                    frame_index += frame->reverse != 0 ? -1 : 1;

                    if (frame_index >= frame_count)
                    {
                        switch (loop_mode)
                        {
                        case FIELD_GRID_FRAME_WRAP:
                            frame_index = 0;
                            break;

                        case FIELD_GRID_FRAME_PING_PONG:
                            frame->reverse = 1;
                            frame_index--;
                            break;

                        case FIELD_GRID_FRAME_HOLD_LAST:
                            frame_index--;
                            break;
                        }

                        frame->boundary_count++;
                    }
                    else if (frame_index < 0)
                    {
                        frame->reverse = 0;
                        frame_index = 0;
                        frame->boundary_count++;
                    }

                    frame->frame_index = frame_index;
                    frame->remaining_time += frame_seconds * frame_records[frame_index].duration_frames;
                }

                index++;
                ee_prefetch(&reinterpret_cast<FieldClass15A5B0*>(unk14)[index]);
                vu0_advance_grid_frame_vector();
                consumed += columns;
                vu0_store_grid_frame_vector(&record->frame_vector);
                record->frame_vector.components.frame_index = frame_index;
                vu0_store_grid_frame_vector(&state->value);
                record += columns;
            }
        }
        else
        {
            while (consumed < capacity && index < cells)
            {
                u64 active = active_word & mask;
                mask <<= 1;

                if (mask == 0)
                {
                    mask = 1;
                    active_word = words[word_index++];
                }

                if (active == 0)
                {
                    index++;
                    continue;
                }

                FieldGridFrameMotion* state = &reinterpret_cast<FieldClass15A5B0*>(unk14)[index];
                FieldGridFrameState* frame = &state->frame;
                frame->remaining_time -= g_frame_seconds;
                s32 frame_index = frame->frame_index;

                if (unk20 != 0)
                {
                    FieldGridFrameVector* previous = &reinterpret_cast<FieldObject154E60*>(unk20)[index * (columns - 1)].unk30;

                    if (preserve_row_vector == 0)
                    {
                        previous->packed = state->value.packed;
                    }

                    previous->components.frame_index = frame_index;
                }

                vu0_load_grid_frame_vectors(&state->value, &state->rate);

                while (frame->remaining_time <= 0.0f)
                {
                    frame_index += frame->reverse != 0 ? -1 : 1;

                    if (frame_index >= frame_count)
                    {
                        switch (loop_mode)
                        {
                        case FIELD_GRID_FRAME_WRAP:
                            frame_index = 0;
                            break;

                        case FIELD_GRID_FRAME_PING_PONG:
                            frame->reverse = 1;
                            frame_index--;
                            break;

                        case FIELD_GRID_FRAME_HOLD_LAST:
                            frame_index--;
                            break;
                        }

                        frame->boundary_count++;
                    }
                    else if (frame_index < 0)
                    {
                        frame->reverse = 0;
                        frame_index = 0;
                        frame->boundary_count++;
                    }

                    frame->frame_index = frame_index;
                    frame->remaining_time += frame_seconds * frame_records[frame_index].duration_frames;
                }

                index++;
                ee_prefetch(&reinterpret_cast<FieldClass15A5B0*>(unk14)[index]);
                vu0_advance_grid_frame_vector();
                consumed += columns;
                vu0_store_grid_frame_vector(&record->frame_vector);
                record->frame_vector.components.frame_index = frame_index;
                vu0_store_grid_frame_vector(&state->value);
                record += columns;
            }
        }
    }
}

extern "C" float func_002C3AC0(void* object)
{
    return 1.0f;
}

/** @brief Destroy the object. */
FieldClass15A690::~FieldClass15A690()
{
}

/**
 * @brief Detach the object and add it to the resident release queue.
 * @param object Object to release.
 */
extern "C" void func_002C3B70(void* object)
{
    lib_object_detach_owner(object);
    resident_enqueue_object(g_resident_release_queues, object);
}

/** Partial controller with a FieldClass1502A0 list at offset 0x20, with vtable D_15AAF0 in main data. */
class FieldClass15AAF0 : public FieldClass1553B0, public FieldClass1502A0
{
public:
    /** @brief Free the two arrays and the owned container, then release the listed objects. */
    virtual ~FieldClass15AAF0();

    /**
     * @brief Report this controller's default list kind.
     * @return Always 4.
     */
    virtual s32 get_default_list_kind();

    /** @brief Run the setup steps and the turn states, then update the listed nodes. */
    virtual void update();

    FieldClass150EB0* unk98[0x1A];
    FieldNodeRecord14* unk100;
    LibContainer* unk104;
    u32 unk108;
    s8* unk10C;
    float unk110;
    float unk114;
    float unk118;
    float unk11C;
    s8 counts[6];
    s8 unk126;
    s8 unk127;
    s8 unk128;
    s8 unk129;
    s8 unk12A;
    s8 unk12B;
    u8 unk12c_0 : 1;
    u8 unk12c_1 : 1;
    u8 unk12c_2 : 1;
    u8 unk12c_3 : 1;
    u8 unk12c_4_7 : 4;
    u8 unk12d[3];
    s8** unk130;
    u8 unk134[5];
    s8 unk139;
    s8 unk13A;
    s8 unk13B;
    u8 unk13c_0 : 1;
    u8 unk13c_1 : 1;
    u8 unk13c_2_7 : 6;
};

/** Named actor with vtable D_15A6B0 in main data. Partial. */
class FieldClass15A6B0 : public FieldClass15AC40
{
public:
    /** @brief Set type bit 0x8000. */
    FieldClass15A6B0()
    {
        unk78 |= 0x8000;
    }

    /** @brief Destroy the actor. */
    virtual ~FieldClass15A6B0();

    /**
     * @brief Allocate through the Lib heap.
     * @param size Allocation size.
     * @return Storage or null.
     */
    static void* operator new(u32 size);

    u8 unk4e0[0x40];
    FieldClass152430* unk520;
    LibTransform* unk524;
};

extern "C" const char D_31AFD8[];

extern "C" s32 func_002CABC0(FieldClass15A6B0* object, FieldClass152430* current, LibTransform* transform, const char* name,
                             float first, float duration, u32 mask);

/**
 * @brief Once the timer runs out, bind up to five named parts of the actor's model, then on later timeouts send them
 *        flying, queue the actor's fade and removal commands, and release the effect and its parts.
 */
void FieldClass15A690::update()
{
    if (!unk18)
    {
        return;
    }

    if (!(unk58 <= 0.0f))
    {
        unk58 -= g_frame_ticks;
    }

    if (!unk5e_0)
    {
        if (unk58 <= 0.0f && static_cast<FieldClass151510*>(unk54)->unkA8)
        {
            FieldClass15AAF0* controller = static_cast<FieldClass15AAF0*>(owner);
            LibEntryManager* entries = static_cast<LibEntryManager*>(static_cast<FieldClass152430*>(unk18)->unk7c);
            char name[0x11];
            memset_guess(name, 0, sizeof(name));
            strcpy_guess(name, D_31AFD8);
            s32 count = 0;

            for (s8 digit = '1'; digit < '6' && count < 5; digit++)
            {
                name[7] = digit;
                LibTransform* transform = static_cast<LibTransform*>(lib_find_named_entry(entries, name));

                if (!transform)
                {
                    continue;
                }

                FieldClass15A6B0* part = new FieldClass15A6B0;

                if (!part)
                {
                    continue;
                }

                u32 value = controller->unk108++;

                if (controller->unk108 > 3000)
                {
                    controller->unk108 = 2000;
                }

                part->unk70 = value;

                if (func_002CABC0(part, static_cast<FieldClass152430*>(unk18), transform, name, 0.9f, 180.0f, 0))
                {
                    parts[count++] = part;
                    func_002CAE30();
                    ((LibUpdateList*)g_field_context_ref->context->unk04)->append_node(part, -1);

                    if (digit == '1')
                    {
                        part->unk4b5_6 = 1;
                    }
                    else
                    {
                        part->func_0023D3C0(0);
                        part->unk4b5_6 = 0;
                    }
                }
                else
                {
                    delete part;
                }
            }

            unk5e_0 = 1;
            unk5d = 0;
            unk58 = 6.0f;
        }

        return;
    }

    switch ((s8)unk5d)
    {
    case 0:
        if (unk58 <= 0.0f)
        {
            for (s32 i = 0; i < 5; i++)
            {
                FieldClass15A6B0* part = parts[i];

                if (part && part->unk4c4[7] != '1')
                {
                    FieldVec4A normal;
                    FieldVec4A direction = part->unk20;
                    direction.x -= unk30.x;
                    direction.y -= unk30.y;
                    direction.z -= unk30.z;
                    normal = direction;
                    normal.w = 1.0f;
                    func_004CF640(&normal.x);
                    func_0023DE30(part, &normal, resident_random_range(15000, 20000));
                }
            }

            unk5d = 1;
            unk58 = 90.0f;
        }

        break;
    case 1:
        if (unk58 <= 0.0f)
        {
            static_cast<FieldClass152430*>(unk18)->unkc4.append_node(new FieldClass152DF0(0.0f, 2, 60.0f), -1);
            static_cast<FieldClass152430*>(unk18)->unkc4.append_node(new FieldClass152DD0, -1);
            unk5d = 2;
            unk58 = 60.0f;
        }

        break;
    case 2:
        if (unk58 <= 0.0f)
        {
            lib_object_detach_owner(this);
            func_001DD7B0();
            static_cast<FieldClass152430*>(unk18)->unkc4.append_node(new FieldClass152E10, -1);
            void* list = g_field_context_ref->context->unk04;

            for (s32 i = 0; i < 5; i++)
            {
                if (parts[i])
                {
                    func_001DEDF0(list, parts[i]);
                    parts[i] = 0;
                }
            }
        }

        break;
    }
}

// TODO: The named actor's destructor is out of line in other units but inlined here, so it is only inline in this unit.
/** @brief Destroy the object. */
inline FieldClass15AC40::~FieldClass15AC40()
{
}

/** @brief Destroy the actor. */
FieldClass15A6B0::~FieldClass15A6B0()
{
}


/**
 * @brief Create a copy of an actor, allocated from the field heap when the list asks for it, and add it to the
 *        update list.
 * @param list List the copy is made for.
 * @param source Actor to copy.
 * @param value Value stored in the copy's unk70.
 * @return The copy.
 */
extern "C" FieldClass152F00* func_002C83A0(FieldClass15AAF0* list, FieldClass150EB0* source, s32 value);

/**
 * @brief Create a node's effect objects at a placement unless the node's flag is set.
 * @param node Node the effects belong to.
 * @param orientation Orientation for the effects.
 * @param position Position for the effects.
 */
extern "C" void func_002C5690(FieldThing* node, const FieldVec4A* orientation, const FieldVec4B* position);

/**
 * @brief Count down the timer; after 90 ticks either place the effects or make two actor copies, and release the
 * node unless a script record is missing.
 * @param object Node to update.
 */
extern "C" void func_002C4210(FieldPair* object)
{
    if (!(object->timer <= 0.0f))
    {
        object->timer -= g_frame_ticks;
    }

    switch (object->state)
    {
    case 0:
        object->timer = 90.0f;
        object->state = 1;
        break;
    case 1:
        if (object->timer <= 0.0f)
        {
            if (object->flag0)
            {
                object->unk30.w = 1.0f;
                func_004CF640(&object->unk30.x);
                FieldClass150F90* target = object->second->target;
                FieldVec4B position(FieldVec4A(-50.0f, -190.0f, 0.0f, 1.0f));
                func_00433730(static_cast<LibTransformOwner*>(target->unk80)->get_transform_matrix(), &position, &position);
                func_002C5690(object->second, &object->unk30, &position);
            }
            else
            {
                FieldClass15AAF0* controller;
                FieldClass152F00* actor;
                FieldClass151D40* script = reinterpret_cast<FieldClass151D40*>(g_field_context_ref->context->unk38);
                controller = static_cast<FieldClass15AAF0*>(object->owner);
                s32 value = controller->unk108++;

                if (controller->unk108 > 3000)
                {
                    controller->unk108 = 2000;
                }

                actor = func_002C83A0(controller, controller->unk98[11], value);
                actor->func_00205710(&object->second->target->unk20);
                actor->unk30 = object->second->target->unk30;
                FieldScriptRecord217590* record = func_00217590(reinterpret_cast<FieldScriptObject151D40*>(script), 0x3F8);

                if (!record)
                {
                    return;
                }

                script->func_0021DC60(record->offset, ((record->packet & 0xFF0000FF) << 8 | actor->unk70 << 16) | 2);
                value = controller->unk108++;

                if (controller->unk108 > 3000)
                {
                    controller->unk108 = 2000;
                }

                object->actor = func_002C83A0(controller, controller->unk98[12], value);
                object->actor->func_00205710(&object->actor->unk20);
                object->actor->unk30 = object->second->target->unk30;
                record = func_00217590(reinterpret_cast<FieldScriptObject151D40*>(script), 0x3FA);

                if (!record)
                {
                    return;
                }

                script->func_0021DC60(record->offset, ((record->packet & 0xFF0000FF) << 8 | object->actor->unk70 << 16) | 2);
            }

            object->state = 2;
            lib_object_detach_owner(object);
            object->func_001DD7B0();
        }

        break;
    }
}

/**
 * @brief Link two nodes, then make the controller's actor copy for them and post its script event.
 * @param object Node to set up.
 * @param first First linked node; its field object places the copy.
 * @param second Second linked node.
 */
extern "C" void func_002C44C0(FieldPair* object, FieldThing* first, FieldThing* second)
{
    object->first = first;
    object->second = second;

    if (object->second->unk45 == D_30EAFC[object->first->unk45 * 16])
    {
        object->flag0 = 1;
    }
    else
    {
        object->flag0 = 0;
    }

    FieldClass15AAF0* controller = static_cast<FieldClass15AAF0*>(object->owner);

    if (controller)
    {
        bool flagged = (first->flags & 0x100) != 0;
        s32 value = controller->unk108++;

        if (controller->unk108 > 3000)
        {
            controller->unk108 = 2000;
        }

        object->actor = func_002C83A0(controller, controller->unk98[flagged ? 25 : 10], value);
        object->actor->func_00205710(&first->target->unk20);
        object->actor->unk30 = first->target->unk30;
        FieldClass151D40* script = reinterpret_cast<FieldClass151D40*>(g_field_context_ref->context->unk38);
        FieldScriptRecord217590* record = func_00217590(reinterpret_cast<FieldScriptObject151D40*>(script), flagged ? 0x40F : 0x40C);

        if (record)
        {
            script->func_0021DC60(record->offset, ((record->packet & 0xFF0000FF) << 8 | object->actor->unk70 << 16) | 2);
        }
    }
}


/**
 * @brief Count down the timer; once the actor copy is ready, wait 80 ticks, then either place the effects or make a
 * second actor copy, and release the node.
 * @param object Node to update.
 */
extern "C" void func_002C4790(FieldPair* object)
{
    if (!(object->timer <= 0.0f))
    {
        object->timer -= g_frame_ticks;
    }

    switch (object->state)
    {
    case 0:
        if (object->actor->func_00204420())
        {
            object->timer = 80.0f;
            object->state = 1;
        }

        break;
    case 1:
        if (object->timer <= 0.0f)
        {
            if (object->flag0)
            {
                object->unk30.w = 1.0f;
                func_004CF640(&object->unk30.x);
                FieldVec4B position(FieldVec4A(0.0f, -190.0f, 82.0f, 1.0f));
                func_00433730(static_cast<LibTransformOwner*>(object->second->target->unk80)->get_transform_matrix(), &position, &position);
                func_002C5690(object->second, &object->unk30, &position);
            }
            else
            {
                FieldClass15AAF0* controller = static_cast<FieldClass15AAF0*>(object->owner);
                s32 value = controller->unk108++;

                if (controller->unk108 > 3000)
                {
                    controller->unk108 = 2000;
                }

                FieldClass152F00* actor = func_002C83A0(controller, controller->unk98[11], value);
                actor->func_00205710(&object->second->target->unk20);
                actor->unk30 = object->second->target->unk30;
                FieldClass151D40* script = reinterpret_cast<FieldClass151D40*>(g_field_context_ref->context->unk38);
                FieldScriptRecord217590* record = func_00217590(reinterpret_cast<FieldScriptObject151D40*>(script), 0x3F8);

                if (record)
                {
                    script->func_0021DC60(record->offset, ((record->packet & 0xFF0000FF) << 8 | actor->unk70 << 16) | 2);
                }
            }

            object->state = 2;
            lib_object_detach_owner(object);
            object->func_001DD7B0();
        }

        break;
    }
}

/**
 * @brief Link two nodes, then make the controller's actor copy for them and post its script event.
 * @param object Node to set up.
 * @param first First linked node; its field object places the copy.
 * @param second Second linked node.
 */
extern "C" void func_002C49B0(FieldPair* object, FieldThing* first, FieldThing* second)
{
    object->first = first;
    object->second = second;

    if (object->second->unk45 == D_30EAFC[object->first->unk45 * 16])
    {
        object->flag0 = 1;
    }
    else
    {
        object->flag0 = 0;
    }

    FieldClass15AAF0* controller = static_cast<FieldClass15AAF0*>(object->owner);

    if (controller)
    {
        bool flagged = (first->flags & 0x100) != 0;
        s32 value = controller->unk108++;

        if (controller->unk108 > 3000)
        {
            controller->unk108 = 2000;
        }

        object->actor = func_002C83A0(controller, controller->unk98[flagged ? 24 : 9], value);
        object->actor->func_00205710(&first->target->unk20);
        object->actor->unk30 = first->target->unk30;
        FieldClass151D40* script = reinterpret_cast<FieldClass151D40*>(g_field_context_ref->context->unk38);
        FieldScriptRecord217590* record = func_00217590(reinterpret_cast<FieldScriptObject151D40*>(script), flagged ? 0x40E : 0x40B);

        if (record)
        {
            script->func_0021DC60(record->offset, ((record->packet & 0xFF0000FF) << 8 | object->actor->unk70 << 16) | 2);
        }
    }
}

/**
 * @brief Count down the timer; once the actor copy is ready, wait 37 ticks, then either place the effects or make
 * two more actor copies, and release the node unless a script record is missing.
 * @param object Node to update.
 */
extern "C" void func_002C4B50(FieldPair* object)
{
    if (!(object->timer <= 0.0f))
    {
        object->timer -= g_frame_ticks;
    }

    switch (object->state)
    {
    case 0:
        if (object->actor->func_00204420())
        {
            object->timer = 37.0f;
            object->state = 1;
        }

        break;
    case 1:
        if (object->timer <= 0.0f)
        {
            if (object->flag0)
            {
                object->unk30.w = 1.0f;
                func_004CF640(&object->unk30.x);
                FieldClass150F90* target = object->second->target;
                FieldVec4B position(FieldVec4A(0.0f, -190.0f, 82.0f, 1.0f));
                func_00433730(static_cast<LibTransformOwner*>(target->unk80)->get_transform_matrix(), &position, &position);
                func_002C5690(object->second, &object->unk30, &position);
            }
            else
            {
                FieldClass15AAF0* controller;
                FieldClass152F00* actor;
                FieldClass151D40* script = reinterpret_cast<FieldClass151D40*>(g_field_context_ref->context->unk38);
                controller = static_cast<FieldClass15AAF0*>(object->owner);
                s32 value = controller->unk108++;

                if (controller->unk108 > 3000)
                {
                    controller->unk108 = 2000;
                }

                actor = func_002C83A0(controller, controller->unk98[11], value);
                actor->func_00205710(&object->second->target->unk20);
                actor->unk30 = object->second->target->unk30;
                FieldScriptRecord217590* record = func_00217590(reinterpret_cast<FieldScriptObject151D40*>(script), 0x3F8);

                if (!record)
                {
                    return;
                }

                script->func_0021DC60(record->offset, ((record->packet & 0xFF0000FF) << 8 | actor->unk70 << 16) | 2);
                value = controller->unk108++;

                if (controller->unk108 > 3000)
                {
                    controller->unk108 = 2000;
                }

                actor = func_002C83A0(controller, controller->unk98[12], value);
                actor->func_00205710(&object->actor->unk20);
                actor->unk30 = object->second->target->unk30;
                record = func_00217590(reinterpret_cast<FieldScriptObject151D40*>(script), 0x3FA);

                if (!record)
                {
                    return;
                }

                script->func_0021DC60(record->offset, ((record->packet & 0xFF0000FF) << 8 | actor->unk70 << 16) | 2);
            }

            object->state = 1;
            lib_object_detach_owner(object);
            object->func_001DD7B0();
        }

        break;
    }
}

/**
 * @brief Link two nodes, then make the controller's actor copy for them and post its script event.
 * @param object Node to set up.
 * @param first First linked node; its field object places the copy.
 * @param second Second linked node.
 */
extern "C" void func_002C4E20(FieldPair* object, FieldThing* first, FieldThing* second)
{
    object->first = first;
    object->second = second;

    if (object->second->unk45 == D_30EAFC[object->first->unk45 * 16])
    {
        object->flag0 = 1;
    }
    else
    {
        object->flag0 = 0;
    }

    FieldClass15AAF0* controller = static_cast<FieldClass15AAF0*>(object->owner);

    if (controller)
    {
        bool flagged = (first->flags & 0x100) != 0;
        s32 value = controller->unk108++;

        if (controller->unk108 > 3000)
        {
            controller->unk108 = 2000;
        }

        object->actor = func_002C83A0(controller, controller->unk98[flagged ? 23 : 8], value);
        object->actor->func_00205710(&first->target->unk20);
        object->actor->unk30 = first->target->unk30;
        FieldClass151D40* script = reinterpret_cast<FieldClass151D40*>(g_field_context_ref->context->unk38);
        FieldScriptRecord217590* record = func_00217590(reinterpret_cast<FieldScriptObject151D40*>(script), flagged ? 0x40D : 0x3F9);

        if (record)
        {
            script->func_0021DC60(record->offset, ((record->packet & 0xFF0000FF) << 8 | object->actor->unk70 << 16) | 2);
        }
    }
}

/**
 * @brief Attach the effect to a node and its partner.
 * @param node Node the effect starts from.
 * @param partner The node's partner.
 */
void FieldClass15A7E0::link(FieldClass15AAB0* node, FieldClass15AAB0* partner)
{
    unk40 = node;
    unk44 = partner;

    if (unk44->unk45 == D_30EAFC[unk40->unk45 * 16])
    {
        unk4d_0 = 1;
    }
    else
    {
        unk4d_0 = 0;
    }
}

/** 64-byte rising cell of FieldClass15A800's grid. */
struct FieldRisingCell15A800
{
    u8 unk00[0x10];
    FieldVec4B position;
    FieldVec4B colour;
    float delay;
    float speed;
    float alpha;
    u8 unk3c[4];
};

/**
 * @brief Raise a cell and count down its delay; once the delay runs out, fade it.
 * @param cell Cell to step.
 * @return False once the cell has faded out.
 */
static inline bool field_rising_cell_step(FieldRisingCell15A800* cell)
{
    cell->position.y += cell->speed;
    float ticks = g_frame_ticks;
    cell->delay -= ticks;

    if (cell->delay < 0.0f)
    {
        cell->alpha -= 2.0f * g_frame_ticks;
        cell->colour.w = cell->alpha;

        if (cell->alpha <= 0.0f)
        {
            return false;
        }
    }

    return true;
}

/**
 * @brief Move the live cells up, copy them into an output batch and grow the vf26/vf27 bounds; once their delay runs
 *        out fade them and retire the transparent ones.
 * @param capacity Output budget, counted in steps of the column count.
 * @param output FieldParticleOutput records.
 * @return Entries used.
 */
s32 FieldClass15A800::func_slot18(s32 capacity, void* output)
{
    FieldParticleOutput* record = static_cast<FieldParticleOutput*>(output);
    s32 processed = 0;

    while (processed < capacity && unk28 < unk0C)
    {
        if (!unk1C->test(unk28))
        {
            unk28++;
            continue;
        }

        FieldRisingCell15A800* cell = reinterpret_cast<FieldRisingCell15A800*>(unk14 + unk28 * 64);
        bool alive = field_rising_cell_step(cell);
        record->unk00.set(cell->position);
        record->unk10.set(cell->colour);
        vu0_load_vf1(&record->unk00);
        vu0_extend_bounds_vf1();

        if (!alive)
        {
            unk1C->reset(unk28);
        }

        processed += unk10;
        record += unk10;
        unk28++;
    }

    return processed;
}

/** @brief Place three grey cells at random spots around the anchor's transformed position. */
void FieldClass15AA70::func_slot20()
{
    if (anchor != 0)
    {
        LibClass174228* cell = 0;
        FieldVec4A origin = unk30;
        func_00433730(anchor->get_transform_matrix(), &origin, &origin);

        for (s32 i = 0; i < 3; i++)
        {
            FieldVec4A position = origin;
            position.x += resident_random_range(-20, 20);
            position.z += resident_random_range(-20, 20);
            cell = 0;
            s32 value = 0;

            if (unk18->claim_cell(reinterpret_cast<LibVector4*>(&position), &cell, &value) != -1)
            {
                float shade = resident_random_range(64, 255);
                reinterpret_cast<FieldVec4B&>(cell->unk20) = FieldVec4A(shade, shade, shade, 128.0f);
                float scale = 0.01f * resident_random_range(100, 200);
                LibClass174228* claimed = cell;
                claimed->unk34 = scale;
                claimed->unk38 = 128.0f;
            }
        }
    }
}

/** @brief Start the effect once, then count its time down and add grid cells until it runs out. */
void FieldClass15AA70::update()
{
    if (!unk20_2)
    {
        func_slot34();
        unk20_2 = 1;
    }
    else
    {
        remaining_ticks -= g_frame_ticks;

        if (remaining_ticks < 0.0f)
        {
            if (!has_set_bits())
            {
                func_001DD7B0();
            }
        }
        else
        {
            func_slot20();
        }
    }
}

/**
 * @brief Set the linked model to blended primitive kind 0 with fog off and a bounding sphere of radius 60000.
 * @param target Linked model.
 */
void FieldClass15AA70::func_slot1c(LibObject1751A0* target)
{
    target->set_primitive(0, 0, 1, 0.5f);
    target->set_fog_enabled(0);
    target->unkadf = 0;
    target->unkabc = 0.0f;
    target->unkae0 = 1;
    target->unkaa4 = 1.0f;
    FieldVec4B sphere(0.0f, 0.0f, 0.0f, 60000.0f);
    reinterpret_cast<FieldVec4B&>(target->bounding_sphere) = sphere;
}

// TODO: Every caller leaves out the last argument, so the position output is my guess from the stack slot it leaves.
/**
 * @brief Read a record's heading plus an offset, in radians from -pi.
 * @param controller Controller holding the records.
 * @param key Record index.
 * @param offset Offset in degrees.
 * @param position Optional output for the record's position.
 * @return The heading.
 */
static inline float record_heading(FieldClass15AAF0* controller, const s8& key, s16 offset, FieldVec4A* position = 0)
{
    float angle = offset;
    FieldNodeRecord14* record = &controller->unk100[key];
    angle = 0.017453292f * (angle + record->heading);

    if (angle < -3.1415927f)
    {
        angle += 6.2831855f;
    }

    if (position)
    {
        FieldVec4A point;
        point.x = record->x;
        point.y = record->y;
        point.z = record->z;
        point.w = 1.0f;
        *position = point;
    }

    return angle;
}

/**
 * @brief Park a node's actor at the end of its move: clear its tint's alpha, reset its state, and turn its target to
 *        the record's heading.
 * @param node Node to finish.
 */
extern "C" void func_002C5480(FieldNode* node)
{
    node->unk38 = 10.0f;
    FieldVec4B color = reinterpret_cast<FieldVec4B&>(static_cast<FieldClass150F90*>(node->unk18)->unk50);
    color.w = 0.0f;
    reinterpret_cast<FieldVec4B&>(static_cast<FieldClass150F90*>(node->unk18)->unk50) = color;
    static_cast<FieldClass150F90*>(node->unk18)->func_00204EC0(reinterpret_cast<void*>(2));
    node->unk47.unk6 = 1;
    node->unk44 = 0;

    if (node->unk24 != 0)
    {
        float heading = record_heading(static_cast<FieldClass15AAF0*>(node->owner), node->key, node->unk3c);
        func_00227610(node->unk24->actor, heading, 0.0f);
    }
}

/**
 * @brief Place the target's actor at the target's position, either at once or by easing its list there.
 * @param target Target holding the actor.
 * @param keep_height Nonzero to keep the position's height; zero raises it by 25.
 * @param snap Nonzero to move the actor at once.
 */
extern "C" void func_002C7460(FieldNodeTarget* target, s32 keep_height, s32 snap);

/**
 * @brief Release a node, or start it fading out unless its bit 2 is set or the release is forced.
 * @param node Node to release.
 * @param force Nonzero to release the node even when its bit 2 is clear.
 * @param duration Fade value stored at offset 0x34 when the node is kept.
 */
extern "C" void func_002C5590(FieldNode* node, s32 force, float duration)
{
    if (node->unk47.unk2 || force)
    {
        if (node->unk24 != 0)
        {
            func_002C7460(node->unk24, 1, 1);
        }

        if (node->unk18 != 0)
        {
            func_001DEDF0(g_field_context_ref->context->unk04, node->unk18);
            node->unk18 = 0;
        }

        node->func_001DD7B0();
    }
    else
    {
        node->unk47.unk5 = 1;
        node->unk43 = 0;
        node->unk34 = duration;
    }
}

extern "C" void func_002C5640(FieldMotion* object, u8 value, s16 index, float rate)
{
    object->flag4 = 1;

    if (index != -1)
    {
        object->unk3E = index;
    }
    else
    {
        object->unk3E = object->unk3C;
    }

    object->unk46 = value;
    object->unk41 = 0;
    object->unk30 = rate;
}

/**
 * @brief Create a node's effect objects at a placement unless the node's flag is set.
 * @param node Node the effects belong to.
 * @param orientation Orientation for the effects.
 * @param position Position for the effects.
 */
extern "C" void func_002C5690(FieldThing* node, const FieldVec4A* orientation, const FieldVec4B* position)
{
    if (node->unk47.unk2)
    {
        return;
    }

    FieldClass156E60* effect = new (0) FieldClass156E60;

    if (effect == 0)
    {
        return;
    }

    effect->unk30 = *orientation;
    FieldVec4A point(0.0f, -190.0f, 20.0f, 1.0f);
    func_00433730(static_cast<LibTransformOwner*>(node->target->unk80)->get_transform_matrix(), &point, &point);
    effect->unk20 = point;
    g_update_list->append_node(effect, -1);
    bool clear = !(node->flags & 0x100);
    FieldClass15AAF0* controller = static_cast<FieldClass15AAF0*>(node->owner);
    s32 value = controller->unk108++;

    if (controller->unk108 > 3000)
    {
        controller->unk108 = 2000;
    }

    FieldClass152F00* actor = func_002C83A0(controller, controller->unk98[clear ? 15 : 16], value);
    actor->func_00205710(&node->target->unk20);
    FieldClass151D40* script = reinterpret_cast<FieldClass151D40*>(g_field_context_ref->context->unk38);
    FieldScriptRecord217590* record = func_00217590(reinterpret_cast<FieldScriptObject151D40*>(script), clear ? 0x3F6 : 0x3F7);

    if (record == 0)
    {
        return;
    }

    script->func_0021DC60(record->offset, ((record->packet & 0xFF0000FF) << 8 | actor->unk70 << 16) | 2);
    FieldClass15A690* spark = new FieldClass15A690;

    if (spark == 0)
    {
        return;
    }

    node->owner->append_node(spark, -1);
    FieldClass150F90* target;
    s8 key;
    key = node->unk45;
    target = node->target;
    controller = static_cast<FieldClass15AAF0*>(spark->owner);
    value = controller->unk108++;

    if (controller->unk108 > 3000)
    {
        controller->unk108 = 2000;
    }

    actor = func_002C83A0(controller, controller->unk98[key + 17], value);
    actor->func_00205710(&target->unk20);
    actor->unk30 = target->unk30;
    spark->unk18 = actor;
    spark->unk54 = target;
    spark->unk5c = key;
    spark->unk30 = *reinterpret_cast<const FieldVec4A*>(position);
    spark->unk30.y += 50.0f;
    spark->unk58 = 8.0f;
    spark->unk1c = (node->flags & ~0x20000) | 0x80000;
    node->unk47.unk2 = 1;
    node->unk30 = 12.0f;
    node->unk42 = 0;
}

extern "C" void func_002C5A10(FieldMotion* object, s32 value, s32 mode, float rate)
{
    if (object->flag2 || object->flag0)
    {
        return;
    }

    object->flag0 = 1;
    object->flag1 = mode;
    object->unk40 = 0;
    object->unk28 = value;
    object->unk30 = rate;
}

/** @brief Release the attached object, then queue this object for release. */
void FieldClass15AAB0::func_001DD7B0()
{
    if (unk2C != 0)
    {
        unk2C->func_001DD7B0();
        unk2C = 0;
    }

    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

/**
 * @brief Find the first node holding a key with bit 16 of its kind set.
 * @param list Controller whose list is searched.
 * @param key Key to find.
 * @return The node, or null.
 */
static inline FieldNode* find_node_key(FieldClass15AAF0* list, s8 key)
{
    FieldNode* node = reinterpret_cast<FieldNode*>(&list->sentinel);

    for (;;)
    {
        node = node->next();

        if (reinterpret_cast<FieldNode*>(&list->sentinel) == node)
        {
            break;
        }

        if ((node->flags & 0x10000) && key == node->key)
        {
            return node;
        }
    }

    return 0;
}

/**
 * @brief Read an object's actor.
 * @param node Object holding the actor.
 * @return The actor.
 */
static inline FieldClass152F00* node_actor(FieldClass15A760* node)
{
    return static_cast<FieldClass152F00*>(node->unk18);
}

/**
 * @brief Turn a node's actor, and its target's actor, to face another node's actor.
 * @param node Node to turn.
 * @param other Node to face.
 */
static inline void face_node(FieldClass15AAB0* node, FieldClass15AAB0* other)
{
    FieldVec4B direction;
    direction = reinterpret_cast<const FieldVec4B&>(static_cast<FieldClass152F00*>(other->unk18)->unk20) -
                reinterpret_cast<const FieldVec4B&>(static_cast<FieldClass152F00*>(node->unk18)->unk20);
    direction.w = 1.0f;
    func_004CF640(&direction.x);
    direction.w = 0.0f;
    func_00227740(static_cast<FieldClass152F00*>(node->unk18), &direction, 0.5f);

    if (node->unk24)
    {
        func_00227740(static_cast<FieldClass152F00*>(node->unk24->unk18), &direction, 0.5f);
    }
}

/**
 * @brief Make a marker copy for a node above its target and post the marker's script record.
 * @param node Node the marker is made for.
 */
static inline void spawn_marker(FieldClass15AAB0* node)
{
    bool clear = !(node->unk1c & 0x100);
    FieldClass15AAF0* controller = static_cast<FieldClass15AAF0*>(node->owner);
    s32 value = controller->unk108++;

    if (controller->unk108 > 3000)
    {
        controller->unk108 = 2000;
    }

    FieldClass152F00* actor = func_002C83A0(controller, controller->unk98[clear ? 13 : 14], value);
    FieldVec4A position = node->unk24->unk30;
    position.y += 25.0f;
    actor->func_00205710(&position);
    FieldClass151D40* script = reinterpret_cast<FieldClass151D40*>(g_field_context_ref->context->unk38);
    FieldScriptRecord217590* record = func_00217590(reinterpret_cast<FieldScriptObject151D40*>(script), clear ? 0x3FB : 0x3FC);

    if (record)
    {
        script->func_0021DC60(record->offset, ((record->packet & 0xFF0000FF) << 8 | actor->unk70 << 16) | 2);
    }
}

/**
 * @brief Attach a glow to an anchor for a limited time.
 * @param glow Glow to place.
 * @param offset Offset from the anchor.
 * @param ticks Time the glow stays, in ticks.
 * @param anchor Transform the glow follows.
 */
static inline void place_glow(FieldClass15AA70* glow, const FieldVec4A& offset, float ticks, LibTransformOwner* anchor)
{
    glow->remaining_ticks = ticks;
    glow->anchor = anchor;
    glow->unk30 = offset;
}

/**
 * @brief Set an actor's velocity.
 * @param actor Actor to change.
 * @param velocity New velocity.
 */
static inline void set_velocity(FieldClass152F00* actor, const FieldVec4B& velocity)
{
    reinterpret_cast<FieldVec4B&>(actor->unk50) = velocity;
}

extern "C" s32 D_30EAF0[];

extern "C" float D_30EAF4[];

extern "C" const char D_31AFE0[];

// TODO: The game inlines the six-level effect constructor chains here, one more than the unit allows.
#pragma push
#pragma inline_depth(6)
/** @brief Run the node's turn, swap, lift, drop and return steps, then count its timer down. */
void FieldClass15AAB0::update()
{
    if (!unk18)
    {
        return;
    }

    if (unk38 <= 0.0f)
    {
        FieldVec4A position = static_cast<FieldClass152F00*>(unk24->unk18)->unk20;
        position.y -= 52.0f;
        static_cast<FieldClass152F00*>(unk18)->func_00205710(&position);
    }

    if (unk47_0)
    {
        FieldClass15AAB0* partner;
        FieldClass151D40* script = reinterpret_cast<FieldClass151D40*>(g_field_context_ref->context->unk38);

        switch (unk40)
        {
        case 0:
            if (unk30 <= 0.0f)
            {
                if (!unk47_1)
                {
                    face_node(this, unk28);
                    partner = unk28;
                    face_node(partner, this);
                }

                FieldScriptRecord217590* record = func_00217590(reinterpret_cast<FieldScriptObject151D40*>(script), 10000);

                if (!record)
                {
                    break;
                }

                script->func_0021DC60(record->offset, (((s32)record->packet & 0xFF0000FF) << 8 | static_cast<FieldClass152F00*>(unk18)->unk70 << 16) | 2);
                unk30 = 30.0f;
                unk40 = 1;
            }

            break;
        case 1:
            if (unk30 <= 0.0f)
            {
                func_002C7460(reinterpret_cast<FieldNodeTarget*>(unk24), 1, 0);
                unk40 = 2;
            }

            break;
        case 2:
            if (!static_cast<FieldClass152F00*>(unk18)->func_002039C0())
            {
                unk40 = 3;
            }

            break;
        case 3:
        {
            FieldScriptRecord217590* record = func_00217590(reinterpret_cast<FieldScriptObject151D40*>(script), D_30EAF0[unk45 * 4]);

            if (record)
            {
                script->func_0021DC60(record->offset, (((s32)record->packet & 0xFF0000FF) << 8 | static_cast<FieldClass152F00*>(unk18)->unk70 << 16) | 2);
            }

            unk30 = D_30EAF4[unk45 * 4];
            unk40 = 4;
            unk47_3 = false;

            switch (unk45)
            {
            case 0:
            case 3:
            {
                FieldClass15A7C0* effect = new FieldClass15A7C0;

                if (!effect)
                {
                    break;
                }

                owner->append_node(effect, -1);
                effect->link(this, unk28);
                break;
            }
            case 1:
            case 4:
            {
                FieldClass15AA70* glow = new FieldClass15AA70;

                if (glow)
                {
                    LibTransformOwner* anchor = static_cast<LibTransformOwner*>(
                        lib_find_named_entry(static_cast<LibEntryManager*>(static_cast<FieldClass152F00*>(unk18)->unk7c), D_31AFE0));

                    if (unk45 == 1)
                    {
                        place_glow(glow, FieldVec4A(0.0f, 0.0f, 60.0f, 1.0f), 60.0f, anchor);
                    }
                    else
                    {
                        place_glow(glow, FieldVec4A(-6.0f, 0.0f, 34.0f, 1.0f), 59.0f, anchor);
                    }

                    static_cast<FieldClass154E90*>(g_field_context_ref->context->unk54)->append_node(glow, -1);
                    FieldClass15A7A0* effect = new FieldClass15A7A0;

                    if (!effect)
                    {
                        break;
                    }

                    owner->append_node(effect, -1);
                    effect->link(this, unk28);
                }

                unk47_3 = false;
                break;
            }
            case 2:
            case 5:
            {
                FieldClass15A780* effect = new FieldClass15A780;

                if (!effect)
                {
                    break;
                }

                owner->append_node(effect, -1);
                effect->link(this, unk28);
                break;
            }
            }

            break;
        }
        case 4:
        {
            float duration = D_30EAF4[unk45 * 4];

            switch (unk45)
            {
            case 0:
            case 3:
                if (!unk47_3 && unk30 <= duration - 21.0f)
                {
                    unk47_3 = 1;
                }

                break;
            case 1:
            case 4:
                if (!unk47_3 && unk30 <= duration - 66.0f)
                {
                    unk47_3 = 1;
                }

                break;
            }

            if (unk30 <= 0.0f)
            {
                func_002C7460(reinterpret_cast<FieldNodeTarget*>(unk24), 0, 0);
                unk30 = 90.0f;

                const s8* kind = &D_30EAFC[unk45 * 16];

                if (*kind == unk28->unk45)
                {
                    unk40 = 6;
                }
                else
                {
                    unk40 = 5;
                }
            }

            break;
        }
        case 5:
            if (unk30 <= 0.0f)
            {
                if (!unk47_1)
                {
                    partner = unk28;

                    if (!partner->unk47_2 && !partner->unk47_0)
                    {
                        partner->unk47_0 = 1;
                        partner->unk47_1 = 1;
                        partner->unk40 = 0;
                        partner->unk28 = this;
                        partner->unk30 = 0.0f;
                    }
                }

                unk47_0 = false;
            }

            break;
        case 6:
            if (unk30 <= 0.0f)
            {
                unk47_0 = false;
            }

            break;
        }
    }

    if (unk47_4)
    {
        switch (unk41)
        {
        case 0:
            if (unk30 <= 0.0f)
            {
                unk30 = 15.0f;

                if (!unk47_2)
                {
                    spawn_marker(this);
                }

                unk41 = 1;
                static_cast<FieldClass152F00*>(unk18)->unkc4.append_node(new FieldClass152DF0(0.0f, 2, 30.0f), -1);
                static_cast<FieldClass152F00*>(unk18)->unkc4.append_node(new FieldClass152DD0, -1);
            }

            break;
        case 1:
            if (unk30 <= 0.0f)
            {
                func_002C7460(reinterpret_cast<FieldNodeTarget*>(unk24), 1, 0);
                float angle = record_heading(static_cast<FieldClass15AAF0*>(owner), unk24->unk20, 0);
                func_00227610((*reinterpret_cast<FieldNodeTarget**>(&unk24))->actor, angle, 0.0f);
                unk30 = 15.0f;
                unk41 = 2;
            }

            break;
        case 2:
            if (unk30 <= 0.0f)
            {
                FieldClass15AAF0* controller = static_cast<FieldClass15AAF0*>(owner);
                float angle = record_heading(controller, unk46, unk3e);
                unk24 = reinterpret_cast<FieldClass15AAD0*>(find_node_key(controller, unk46));
                func_002C7460(reinterpret_cast<FieldNodeTarget*>(unk24), 0, 0);
                func_00227610(static_cast<FieldClass152F00*>(unk24->unk18), angle, 0.0f);
                func_00227610(static_cast<FieldClass152F00*>(unk18), angle, 0.0f);
                unk20 = unk46;
                static_cast<FieldClass152F00*>(unk18)->unkc4.append_node(new FieldClass152DF0(1.0f, 2, 30.0f), -1);
                static_cast<FieldClass152F00*>(unk18)->unkc4.append_node(new FieldClass152DD0, -1);
                static_cast<FieldClass152F00*>(unk18)->unkc4.append_node(new FieldClass152DF0(1.0f, 0, 0.0f), -1);
                spawn_marker(this);
                unk30 = 30.0f;
                unk41 = 3;
            }

            break;
        case 3:
            if (unk30 <= 0.0f)
            {
                unk47_2 = false;
                unk47_4 = false;
                unk3c = unk3e;
            }

            break;
        }
    }

    if (unk47_2)
    {
        switch (unk42)
        {
        case 0:
            if (unk30 <= 0.0f)
            {
                FieldVec4B velocity = static_cast<FieldClass152F00*>(unk18)->unk50;
                velocity.w = 0.0f;
                set_velocity(static_cast<FieldClass152F00*>(unk18), velocity);
                static_cast<FieldClass152F00*>(unk18)->func_00204EC0((void*)2);
                unk30 = 110.0f;

                if (unk2C)
                {
                    unk2C->func_001DD7B0();
                    unk2C = 0;
                }

                unk42 = 1;
            }

            break;
        case 1:
            if (unk30 <= 0.0f)
            {
                func_00227610(static_cast<FieldClass152F00*>(unk24->unk18), record_heading(static_cast<FieldClass15AAF0*>(owner), unk20, 0), 0.0f);
                func_002C7460(reinterpret_cast<FieldNodeTarget*>(unk24), 1, 0);
                unk42 = 2;
            }

            break;
        case 2:
            break;
        }
    }

    if (unk47_5)
    {
        switch (unk43)
        {
        case 0:
            if (!(unk34 <= 0.0f))
            {
                unk34 -= g_frame_ticks;
                break;
            }

            unk43 = 1;
        case 1:
            unk30 = 60.0f;

            if (!unk47_2)
            {
                spawn_marker(this);
            }

            unk43 = 2;
            static_cast<FieldClass152F00*>(unk18)->unkc4.append_node(new FieldClass152DF0(0.0f, 2, 60.0f), -1);
            static_cast<FieldClass152F00*>(unk18)->unkc4.append_node(new FieldClass152DD0, -1);
            break;
        case 2:
            if (unk30 <= 0.0f)
            {
                func_00227610(static_cast<FieldClass152F00*>(unk24->unk18), record_heading(static_cast<FieldClass15AAF0*>(owner), unk20, 0), 0.5f);
                func_002C7460(reinterpret_cast<FieldNodeTarget*>(unk24), 1, 0);

                if (unk18)
                {
                    func_001DEDF0(g_field_context_ref->context->unk04, unk18);
                    unk18 = 0;
                }

                func_001DD7B0();
                return;
            }

            break;
        }
    }

    if (unk47_6)
    {
        switch (unk44)
        {
        case 0:
        {
            if (!(unk38 <= 0.0f))
            {
                unk38 -= g_frame_ticks;
                break;
            }

            FieldClass151D40* script = reinterpret_cast<FieldClass151D40*>(g_field_context_ref->context->unk38);
            FieldScriptRecord217590* record = func_00217590(reinterpret_cast<FieldScriptObject151D40*>(script), unk45 + 0x3FD);

            if (!record)
            {
                break;
            }

            script->func_0021DC60(record->offset, (((s32)record->packet & 0xFF0000FF) << 8 | static_cast<FieldClass152F00*>(unk18)->unk70 << 16) | 2);
            unk44 = 1;
            unk30 = 2.0f;
            break;
        }
        case 1:
            if (unk30 <= 0.0f)
            {
                spawn_marker(this);
                func_002C7460(reinterpret_cast<FieldNodeTarget*>(unk24), 0, 0);
                static_cast<FieldClass152F00*>(unk18)->unkc4.append_node(new FieldClass152DF0(1.0f, 2, 60.0f), -1);
                static_cast<FieldClass152F00*>(unk18)->unkc4.append_node(new FieldClass152DD0, -1);
                static_cast<FieldClass152F00*>(unk18)->unkc4.append_node(new FieldClass152DF0(1.0f, 0, 0.0f), -1);
                unk47_6 = false;
                unk44 = 1;
            }

            break;
        }
    }

    if (!(unk30 <= 0.0f))
    {
        unk30 -= g_frame_ticks;
    }
}
#pragma pop

/** Object owned at offset 0x50 of FieldCountdown5C, with its vtable pointer after one word. */
class FieldOwned5C50
{
public:
    u32 unk00;

    virtual ~FieldOwned5C50();
};

/** Partial receiver with a countdown at offset 0x5C and state flags after it. */
struct FieldCountdown5C
{
    u8 pad00[0x50];
    FieldOwned5C50* owned;
    LibListObject* display;
    u8 pad58[4];
    float countdown;
    u8 pad60[4];
    s8 unk64;
    u8 unk65_0 : 1;
    u8 unk65_1 : 1;
    u8 unk65_2 : 1;
    u8 shared : 1;
    u8 unk65_4_7 : 4;
};

/**
 * @brief Destroy the display object, then delete the owned object unless it is shared.
 * @param object Receiver to clear.
 */
static inline void release_countdown_objects(FieldCountdown5C* object)
{
    if (object->display)
    {
        object->display->destroy();
        object->display = 0;
    }

    if (!object->shared && object->owned)
    {
        delete object->owned;
        object->owned = 0;
    }

    object->owned = 0;
}

/**
 * @brief Destroy the display object, then delete the owned object unless it is shared.
 * @param object Receiver to clear.
 */
extern "C" void func_002C7330(FieldCountdown5C* object)
{
    release_countdown_objects(object);
}

/**
 * @brief Release the receiver's objects, then queue the receiver for release.
 * @param object Receiver to release.
 */
extern "C" void func_002C73C0(FieldCountdown5C* object)
{
    release_countdown_objects(object);
    lib_object_detach_owner(object);
    resident_enqueue_object(g_resident_release_queues, object);
}

/**
 * @brief Append a keyed node holding three vectors to the list, taking the vectors by reference.
 * @param list List to append to.
 * @param position First vector.
 * @param second Second vector.
 * @param third Third vector.
 * @param key Node key.
 */
static inline void append_key(FieldClass15B950* list, const FieldVec4A& position, const FieldVec4A& second,
                              const FieldVec4A& third, float key)
{
    func_002DD990(list, &position, &second, &third, key);
}

/**
 * @brief Place the target's actor at the target's position, either at once or by easing its list there.
 * @param target Target holding the actor.
 * @param keep_height Nonzero to keep the position's height; zero raises it by 25.
 * @param snap Nonzero to move the actor at once.
 */
extern "C" void func_002C7460(FieldNodeTarget* target, s32 keep_height, s32 snap)
{
    FieldClass15B890* list = static_cast<FieldClass15B890*>(target->actor->unk144);

    if (list)
    {
        list->func_002DDA70();
    }

    if (snap)
    {
        FieldVec4A position = target->unk30;

        if (!keep_height)
        {
            position.y += 25.0f;
        }

        target->actor->func_00205710(&position);
        return;
    }

    FieldVec4A position = target->actor->unk20;
    append_key(list, position, FieldVec4A(1.0f), FieldVec4A(1.0f), 0.25f);
    position = target->unk30;

    if (!keep_height)
    {
        position.y += 25.0f;
    }

    append_key(list, position, FieldVec4A(1.0f), FieldVec4A(1.0f), 0.25f);
    list->func_002DD870(&target->actor->unk20.x, 0);
    list->unk94 = 0.5f;
    target->actor->func_002039B0(1, 0.0f);
}


extern "C" void func_3303A0(FieldCountdown5C* object);

extern "C" void func_330580(FieldCountdown5C* object);

/**
 * @brief Count the delay down; once it has run out, run the handler its state flags pick.
 * @param object Receiver to update.
 */
extern "C" void func_002C7600(FieldCountdown5C* object)
{
    if (object->countdown > 0.0f)
    {
        object->countdown -= g_frame_ticks;
    }
    else if (object->unk64 != 0)
    {
        func_3303A0(object);
    }
    else if (object->unk65_1)
    {
        func_330580(object);
    }
}

/** Partial receiver holding a registered object at offset 0x18. */
struct FieldRegistered18
{
    u8 pad00[0x18];
    void* object;
};

/**
 * @brief Remove the held object from the field context's list and forget it.
 * @param object Receiver to update.
 */
extern "C" void func_002C7680(FieldRegistered18* object)
{
    if (object->object != 0)
    {
        func_001DEDF0(g_field_context_ref->context->unk04, object->object);
        object->object = 0;
    }
}

/**
 * @brief Find the first node with flag 0x10000 and the given key.
 * @param object List to search.
 * @param key Signed key at offset 0x20 of the node.
 * @return The node, or null when none matches.
 */
extern "C" FieldNode* func_002C76C0(FieldList* object, s8 key)
{
    FieldNode* node = &object->sentinel;

    for (;;)
    {
        node = node->next();

        if (&object->sentinel == node)
        {
            break;
        }

        if ((node->flags & 0x10000) && key == node->key)
        {
            return node;
        }
    }

    return 0;
}

/**
 * @brief Find the first node with flag 0x20000 and the given key.
 * @param object List to search.
 * @param key Signed key at offset 0x20 of the node.
 * @return The node, or null when none matches.
 */
static inline FieldNode* find_fading_node(FieldList* object, s8 key)
{
    FieldNode* node = &object->sentinel;

    for (;;)
    {
        node = node->next();

        if (&object->sentinel == node)
        {
            break;
        }

        if ((node->flags & 0x20000) && key == node->key)
        {
            return node;
        }
    }

    return 0;
}

/**
 * @brief Find the first node with flag 0x20000 and the given key.
 * @param object List to search.
 * @param key Signed key at offset 0x20 of the node.
 * @return The node, or null when none matches.
 */
extern "C" FieldNode* func_002C7720(FieldList* object, s8 key)
{
    return find_fading_node(object, key);
}

extern "C" void func_002C7780(FieldList* object)
{
    FieldNode* node = &object->sentinel;

    for (;;)
    {
        node = node->next();

        if (&object->sentinel == node)
        {
            break;
        }

        if (node->flags & 0x10000)
        {
            node->unk64 = 1;
        }
    }

    object->unk126 = 0;
}

/**
 * @brief Release every node with flag 0x20000 whose bit 2 allows it, and start the others fading out.
 * @param object List to update.
 */
extern "C" void func_002C77C0(FieldList* object)
{
    FieldNode* node = &object->sentinel;

    for (;;)
    {
        node = node->next();

        if (&object->sentinel == node)
        {
            break;
        }

        if (!(node->flags & 0x20000))
        {
            continue;
        }

        FieldNodeFlags47* bits = &node->unk47;

        if (bits->unk2)
        {
            if (node->unk24 != 0)
            {
                func_002C7460(node->unk24, 1, 1);
            }

            void** held = &node->unk18;

            if (*held != 0)
            {
                func_001DEDF0(g_field_context_ref->context->unk04, *held);
                *held = 0;
            }

            node->func_001DD7B0();
        }
        else
        {
            bits->unk5 = 1;
            node->unk43 = 0;
            node->unk34 = 0.0f;
        }
    }

    object->unk126 = 0;
}

/**
 * @brief Release the node with flag 0x20000 and the given key, or start it fading out.
 * @param object List to search.
 * @param key Signed key at offset 0x20 of the node.
 * @param force Nonzero to release the node even when its bit 2 is clear.
 * @param duration Fade value stored at offset 0x34 when the node is kept.
 */
extern "C" void func_002C78B0(FieldList* object, s8 key, s32 force, float duration)
{
    FieldNode* node = find_fading_node(object, key);

    if (node == 0)
    {
        return;
    }

    object->unk126--;

    if (node->unk47.unk2 || force)
    {
        if (node->unk24 != 0)
        {
            func_002C7460(node->unk24, 1, 1);
        }

        if (node->unk18 != 0)
        {
            func_001DEDF0(g_field_context_ref->context->unk04, node->unk18);
            node->unk18 = 0;
        }

        node->func_001DD7B0();
    }
    else
    {
        node->unk47.unk5 = 1;
        node->unk43 = 0;
        node->unk34 = duration;
    }
}

/**
 * @brief Place an actor at a point.
 * @param actor Actor to place.
 * @param position Point; its w is set to one.
 */
static inline void place_actor(FieldClass152F00* actor, FieldVec4B position)
{
    position.w = 1.0f;
    actor->func_00205710(reinterpret_cast<FieldVec4A*>(&position));
}

/**
 * @brief Find the first node holding a key with bit 16 of its kind set.
 * @param list List to search.
 * @param key Key to find.
 * @return The node, or null.
 */
static inline FieldNode* find_key(FieldList* list, s8 key)
{
    FieldNode* node = &list->sentinel;

    for (;;)
    {
        node = node->next();

        if (&list->sentinel == node)
        {
            break;
        }

        if ((node->flags & 0x10000) && key == node->key)
        {
            return node;
        }
    }

    return 0;
}

/**
 * @brief Copy a slot's actor for a list.
 * @param list List the copy is made for.
 * @param slot Slot whose actor is copied.
 * @param value Value stored in the copy.
 * @return The copy.
 */
static inline FieldClass152F00* copy_slot_actor(FieldList* list, s8 slot, u32 value)
{
    return func_002C83A0(reinterpret_cast<FieldClass15AAF0*>(list), list->unk98[slot], value);
}

/**
 * @brief Add a node with a slot and key to the list.
 * @param object List to add to.
 * @param slot Slot index.
 * @param key Signed key.
 * @param flag Mode flag.
 */
extern "C" void func_002C7A90(FieldList* object, s8 slot, s8 key, s32 flag);

/**
 * @brief Add one node for each key, taking the keys in order and filling the six slots by their counts.
 * @param object List to add to.
 * @param counts Key count for each of the six slots.
 * @param keys Keys, all slots back to back.
 * @param flag Mode flag passed to each add.
 */
extern "C" void func_002C79C0(FieldList* object, const s8* counts, const s8* keys, s32 flag)
{
    s32 k = 0;

    for (s32 i = 0; i < 6; i++)
    {
        for (s32 j = 0; j < counts[i]; j++)
        {
            func_002C7A90(object, i, keys[k], flag);
            k++;
        }
    }
}

extern "C" ResidentHeap* D_001B6698;

/** Node kind table entry, one per slot. */
struct FieldSlotKind
{
    u32 flags;
    u32 unk04;
};

extern "C" FieldSlotKind D_30EA14[];

extern "C" void func_32FDF0(FieldNode* node, u8 flag);

/**
 * @brief Reset a new node: fade its actor out, clear its flags and face the actor along the key's record.
 * @param node Node to reset.
 */
extern "C" void func_002C5480(FieldNode* node);

/**
 * @brief Add a node with a slot and key to the list: copy the slot's actor with the next free value, place and turn
 *        it at the key's record, then link a new node to it and to the first node already holding the key.
 * @param object List to add to.
 * @param slot Slot index.
 * @param key Signed key.
 * @param flag Nonzero to turn the actor round.
 */
extern "C" void func_002C7A90(FieldList* object, s8 slot, s8 key, s32 flag)
{
    object->unk126++;
    FieldNode* node = &object->sentinel;
    u32 value = 1000;

    for (;;)
    {
        node = node->next();

        if (&object->sentinel == node)
        {
            break;
        }

        u32 next = static_cast<FieldClass152F00*>(node->unk18)->unk70;

        if (value < next)
        {
            value = next;
        }
    }

    u32 kind = D_30EA14[slot].flags;
    FieldClass152F00* actor = copy_slot_actor(object, slot, value + 1);
    actor->unk204 = 0x880000E;
    FieldNodeRecord14* record = &object->records[key];
    place_actor(actor, FieldVec4A(100000.0f, record->y - 52.0f, record->z, 1.0f));
    s16 angle = flag ? 180 : 0;
    func_00227610(actor, 3.1415927f * (2.0f * (record->heading + angle)) / 360.0f, 0.0f);

    if (object->unk12c_3)
    {
        D_001B6698 = static_cast<ResidentHeap*>(g_field_context_ref->context->unk70);
    }

    FieldClass15AAB0* added = new FieldClass15AAB0;

    if (object->unk12c_3)
    {
        D_001B6698 = static_cast<ResidentHeap*>(g_field_context_ref->context->unk6c);
    }

    if (added)
    {
        reinterpret_cast<FieldClass1502A0*>(&object->sentinel)->append_node(added, -1);
        FieldNode* found = find_key(object, key);
        FieldNode* fresh = reinterpret_cast<FieldNode*>(added);
        fresh->unk18 = actor;
        fresh->flags = kind;
        fresh->key = key;
        fresh->unk3c = angle;

        switch (fresh->flags)
        {
        case 0x20001:
            fresh->unk45[0] = 0;
            break;
        case 0x20002:
            fresh->unk45[0] = 1;
            break;
        case 0x20004:
            fresh->unk45[0] = 2;
            break;
        case 0x20101:
            fresh->unk45[0] = 3;
            break;
        case 0x20102:
            fresh->unk45[0] = 4;
            break;
        case 0x20104:
            fresh->unk45[0] = 5;
            break;
        }

        fresh->unk24 = reinterpret_cast<FieldNodeTarget*>(found);
        func_002C5480(fresh);
        u8 linked = object->unk12c_2;

        if (linked)
        {
            func_32FDF0(fresh, linked);
        }
    }
}

/**
 * @brief Keep the six slot counts and a copy of the keys for adding later, and mark them pending.
 * @param object List to update.
 * @param counts Key count for each of the six slots.
 * @param keys Keys, all slots back to back.
 * @param flag Mode flag for the adds.
 */
extern "C" void func_002C7EE0(FieldList* object, const s8* counts, const s8* keys, s32 flag)
{
    object->unk12c_1 = flag;
    memcpy_guess(object->counts, counts, 6);
    object->unk126 = 0;

    for (s32 i = 0; i < 6; i++)
    {
        object->unk126 += object->counts[i];
    }

    object->keys = new (0) s8[object->unk126];
    memcpy_guess(object->keys, keys, object->unk126);
    object->unk12c_0 = 1;
}

/**
 * @brief Keep the value, then rebuild the record table: copy the single records and expand each grid triple (two
 *        corners and a column/row count) into cells with alternating flags.
 * @param object List to fill.
 * @param records Source records, ended by one whose x is the largest float.
 * @param value Value stored at offset 0x130.
 */
extern "C" void func_002C7FD0(FieldList* object, FieldNodeRecord14* records, u32 value)
{
    object->unk130 = value;
    s8 clear = 0;
    s8 set = 0;
    FieldNodeRecord14* first = records;

    while (records->x != 3.4028235e38f)
    {
        switch (records->kind)
        {
        case 0:
            if (records->flag0)
            {
                set++;
            }
            else
            {
                clear++;
            }

            records++;
            break;
        case 1:
        {
            records += 2;
            s8 count = (u32)(records->x * records->z);
            clear += count / 2;
            set += count / 2;

            if (count & 1)
            {
                if (records->flag0)
                {
                    set++;
                }
                else
                {
                    clear++;
                }
            }

            records++;
            break;
        }
        }
    }

    object->unk139 = clear + set;
    s32 total = object->unk139;
    void* heap = resident_exchange_allocation_heap(g_field_context_ref->context->unk6c);
    object->records = new (0) FieldNodeRecord14[total];
    resident_exchange_allocation_heap(heap);
    FieldNodeRecord14* cell = object->records;

    if (cell)
    {
        records = first;

        while (records->x != 3.4028235e38f)
        {
            switch (records->kind)
            {
            case 0:
                memcpy_guess(cell, records, sizeof(FieldNodeRecord14));
                cell++;
                records++;
                break;
            case 1:
            {
                float step_x = (records[1].x - records[0].x) / records[2].x;
                object->unk110 = step_x;
                object->unk110 = ee_abs(step_x);
                float step_z = (records[1].z - records[0].z) / records[2].z;
                object->unk114 = step_z;
                object->unk114 = ee_abs(object->unk114);
                float base_z = records->z;
                float half_z = 0.5f * step_z;
                s32 columns = records[2].x;
                s32 rows = records[2].z;
                u8 start = records->flag0;
                float z = base_z + half_z;

                for (s32 row = 0; row < rows; row++)
                {
                    u8 flag = start;
                    float x = records->x + 0.5f * step_x;

                    for (s32 column = 0; column < columns; column++)
                    {
                        cell->x = x;
                        cell->y = records->y;
                        cell->z = z;
                        cell->heading = records->heading;
                        cell->kind = 0;
                        cell->flag0 = flag;
                        flag = !flag;
                        x += step_x;
                        cell++;
                    }

                    z += step_z;

                    if (!((s32)records[2].x & 1))
                    {
                        start = !start;
                    }
                }

                object->unk127 = columns;
                object->unk128 = rows;
                records += 3;
                break;
            }
            }
        }
    }
}

/**
 * @brief Create a copy of an actor, allocated from the field heap when the list asks for it, and add it to the
 *        update list.
 * @param list List the copy is made for.
 * @param source Actor to copy.
 * @param value Value stored in the copy's unk70.
 * @return The copy.
 */
extern "C" FieldClass152F00* func_002C83A0(FieldClass15AAF0* list, FieldClass150EB0* source, s32 value)
{
    if (list->unk12c_3)
    {
        D_001B6698 = static_cast<ResidentHeap*>(g_field_context_ref->context->unk70);
    }

    FieldClass152F00* actor = new FieldClass152F00;

    if (list->unk12c_3)
    {
        D_001B6698 = static_cast<ResidentHeap*>(g_field_context_ref->context->unk6c);
    }

    actor->unk70 = value;
    actor->unk3ac = source->unk3ac;
    actor->unk3b0 = source->unk3ac;
    actor->func_00204A10(source->unk74);
    actor->unk204 = source->unk204;
    actor->func_00202580();
    const FieldVec4A& position = source->unk40;
    actor->set_position(position);
    actor->func_002042A0(!source->unk8c_6);
    ((LibUpdateList*)g_field_context_ref->context->unk04)->append_node(actor, -1);
    return actor;
}

/** Node kinds the turn looks for. */
enum FieldNodeKind
{
    FIELD_NODE_RAISED = 0x10100
};

/**
 * @brief Test whether a node is a raised piece.
 * @param node Node to test.
 * @return True for kind FIELD_NODE_RAISED.
 */
static inline bool node_raised(FieldNode* node)
{
    // TODO: I keep the kind in an enum local; compared as a literal it takes the register the load needs.
    FieldNodeKind kind = FIELD_NODE_RAISED;
    return node->flags == kind;
}

/**
 * @brief Read the end of a controller's node list.
 * @param list Controller.
 * @return The list's sentinel.
 */
static inline FieldNode* list_end(FieldClass15AAF0* list)
{
    // TODO: The local is needed; returned directly, the end copy is coloured after the kind.
    FieldNode* end = reinterpret_cast<FieldNode*>(&list->sentinel);
    return end;
}

/** Partial resident entry 4 with the flag the field turn sets once its pieces are placed. */
struct FieldTurnEntry4
{
    u8 unk00[0xAC];
    u8 unkac;
};

/** Slot table entry: the actor kind for the slot and the node flags. */
struct FieldSlotActorKind
{
    s32 kind;
    u32 flags;
};

extern "C" FieldSlotActorKind D_30EA10[];

extern "C" s32 func_32FAF0(FieldClass15AAF0* object);

extern "C" s32 func_32FA90(FieldClass15AAF0* object);

extern "C" s32 func_32FA00(FieldClass15AAF0* object);

extern "C" s32 func_32DCA0(LibContainer* container, s32 side, s32 flag);

extern "C" void func_32F700(LibContainer* container, s32 flag);

extern "C" void func_32F8A0(LibContainer* container);

extern "C" s32 func_32EC20(LibContainer* container, s32 side);

extern "C" void func_32F550(LibContainer* container);

/** @brief Run the setup steps and the turn states, then update the listed nodes. */
void FieldClass15AAF0::update()
{
    float ticks = g_frame_ticks;

    if (0.0f == ticks)
    {
        return;
    }

    ResidentContext* context = g_field_context_ref->context;

    if (!context->unk08 || !context->unk08->unkf5_5)
    {
        return;
    }

    ResidentContextObject38* script = context->unk38;

    if (!(unk118 <= 0.0f))
    {
        unk118 -= ticks;

        if (unk13c_1 && !unk12c_0)
        {
            update_nodes();
        }

        return;
    }

    FieldTurnEntry4* entry =
        reinterpret_cast<FieldTurnEntry4*>(resident_find_entry(resident_get_entry_table(resident_get_system()), 4));

    if (!unk13c_1)
    {
        switch (unk129)
        {
        case 0:
        {
            if (!func_00217600(script, 0x546))
            {
                return;
            }

            for (s32 i = 0; i < 8; i++)
            {
                unk98[i] = 0;
            }

            FieldClass150EB0* head = static_cast<FieldClass150EB0*>(g_field_context_ref->context->unk04);
            FieldClass150EB0* node = head;

            for (;;)
            {
                node = static_cast<FieldClass150EB0*>(node->unk08);

                if (head == node)
                {
                    break;
                }

                if (!(node->unk78 & 8))
                {
                    continue;
                }

                for (s32 k = 0; D_30EA10[k].kind != -1; k++)
                {
                    FieldSlotActorKind* kind = &D_30EA10[k];

                    if (kind->kind == node->unk74)
                    {
                        unk98[k] = node;
                        break;
                    }
                }
            }

            for (s32 i = 0; i < 8; i++)
            {
                if (!unk98[i])
                {
                    return;
                }
            }

            unk129 = 1;
            unk11C = 5.0f;
            break;
        }
        case 1:
        {
            if (!(unk11C <= 0.0f))
            {
                unk11C -= g_frame_ticks;
                return;
            }

            FieldNodeRecord14* record = unk100;

            if (!record)
            {
                return;
            }

            s32 value = 1000;
            s8* enabled = 0;

            if (unk130)
            {
                enabled = *unk130;
            }

            for (s32 i = 0; i < unk139; i++, record++)
            {
                if (enabled && !enabled[i])
                {
                    continue;
                }

                FieldClass150EB0* source = record->flag0 ? unk98[7] : unk98[6];
                FieldClass152F00* actor;

                if (!i)
                {
                    actor = reinterpret_cast<FieldClass152F00*>(source);
                }
                else
                {
                    actor = func_002C83A0(this, source, value);
                    value++;
                }

                actor->unk204 = 0x880000E;
                FieldVec4B position(FieldVec4A(record->x, record->y - 30.0f, record->z, 1.0f));
                position.w = 1.0f;
                actor->func_00205710(reinterpret_cast<FieldVec4A*>(&position));
                func_00227610(actor, 3.1415927f * (2.0f * record->heading) / 360.0f, 0.0f);

                if (unk12c_3)
                {
                    D_001B6698 = static_cast<ResidentHeap*>(g_field_context_ref->context->unk70);
                }

                FieldClass15AAD0* added = new FieldClass15AAD0;

                if (unk12c_3)
                {
                    D_001B6698 = static_cast<ResidentHeap*>(g_field_context_ref->context->unk6c);
                }

                if (!added)
                {
                    return;
                }

                added->unk30 = reinterpret_cast<FieldVec4A&>(position);
                u32 kind = (record->flag0 ? 0x100 : 0) | 0x10000;
                added->unk18 = actor;
                added->unk1c = kind;
                added->unk20 = i;
                FieldScriptRecord217590* posted = func_00217590(reinterpret_cast<FieldScriptObject151D40*>(script),
                                                                0x403 + (record->flag0 != 0));

                if (posted)
                {
                    reinterpret_cast<FieldClass151D40*>(script)->func_0021DC60(
                        posted->offset, ((posted->packet & 0xFF0000FF) << 8 | actor->unk70 << 16) | 2);
                }

                append_node(added, -1);
            }

            unk129 = 2;
            unk11C = 5.0f;
            break;
        }
        case 2:
        {
            if (!(unk11C <= 0.0f))
            {
                unk11C -= g_frame_ticks;
                return;
            }

            FieldNode* node = reinterpret_cast<FieldNode*>(&sentinel);

            for (;;)
            {
                node = node->next();

                if (list_end(this) == node)
                {
                    break;
                }

                if (!node_raised(node))
                {
                    continue;
                }

                FieldClass152F00* actor = static_cast<FieldClass152F00*>(node->unk18);

                if (!actor->unk3a0)
                {
                    return;
                }

                if (!actor->unk3a0->unk7c)
                {
                    return;
                }

                actor->unk3a0->unk7c->unk2c = 30.0f;
            }

            unk129 = 3;
            // TODO: Written as a bitfield store this builds 0x80 with daddiu instead of ori.
            entry->unkac = (entry->unkac & ~0x80) | 0x80;
            unk13c_1 = 1;
            break;
        }
        }

        return;
    }

    if (unk12c_0)
    {
        ResidentContextObject38* poster = g_field_context_ref->context->unk38;
        s32 key_index = 0;
        s32 value = 1000;

        for (s32 g = 0; g < 6; g++)
        {
            FieldClass150EB0* base = unk98[g];
            u32 flags = D_30EA10[g].flags;

            for (s32 j = 0; j < counts[g]; j++, key_index++)
            {
                FieldClass152F00* actor;

                if (!j)
                {
                    actor = reinterpret_cast<FieldClass152F00*>(base);
                }
                else
                {
                    actor = func_002C83A0(this, base, value);
                    value++;
                    actor->unk204 = 0x880000E;
                }

                FieldNodeRecord14* record = &unk100[unk10C[key_index]];
                FieldVec4B position(FieldVec4A(record->x, record->y - 52.0f, record->z, 1.0f));
                position.w = 1.0f;
                actor->func_00205710(reinterpret_cast<FieldVec4A*>(&position));
                s16 tilt = unk12c_1 ? 180 : 0;
                func_00227610(actor, 3.1415927f * (2.0f * (record->heading + tilt)) / 360.0f, 0.0f);

                if (unk12c_3)
                {
                    D_001B6698 = static_cast<ResidentHeap*>(g_field_context_ref->context->unk70);
                }

                FieldClass15AAB0* added = new FieldClass15AAB0;

                if (unk12c_3)
                {
                    D_001B6698 = static_cast<ResidentHeap*>(g_field_context_ref->context->unk6c);
                }

                if (!added)
                {
                    return;
                }

                s8 key = unk10C[key_index];
                FieldNode* found = find_node_key(this, key);

                added->unk18 = actor;
                added->unk1c = flags;
                added->unk20 = key;
                added->unk3c = tilt;

                switch (added->unk1c)
                {
                case 0x20001:
                    added->unk45 = 0;
                    break;
                case 0x20002:
                    added->unk45 = 1;
                    break;
                case 0x20004:
                    added->unk45 = 2;
                    break;
                case 0x20101:
                    added->unk45 = 3;
                    break;
                case 0x20102:
                    added->unk45 = 4;
                    break;
                case 0x20104:
                    added->unk45 = 5;
                    break;
                }

                added->unk24 = reinterpret_cast<FieldClass15AAD0*>(found);
                func_002C7460(reinterpret_cast<FieldNodeTarget*>(found), 0, 1);
                append_node(added, -1);

                if (j)
                {
                    FieldScriptRecord217590* posted =
                        func_00217590(reinterpret_cast<FieldScriptObject151D40*>(poster), g + 0x3FD);

                    if (!posted)
                    {
                        break;
                    }

                    reinterpret_cast<FieldClass151D40*>(poster)->func_0021DC60(
                        posted->offset, ((posted->packet & 0xFF0000FF) << 8 | actor->unk70 << 16) | 2);
                }
            }
        }

        delete[] unk10C;
        unk10C = 0;
        unk12c_0 = 0;
    }

    if (unk13c_0)
    {
        switch (unk12A)
        {
        case 0:
            unk13B++;

            if (func_32FAF0(this))
            {
                break;
            }

            unk12A = 2;

            switch (func_32DCA0(unk104, 0, 0))
            {
            case 0:
                unk118 = 180.0f;
                break;
            case 1:
                unk118 = 90.0f;
                break;
            case 2:
                unk12A = 1;
                unk13B--;
                break;
            }

            func_32F700(unk104, 0);
            break;
        case 1:
            unk13B++;

            if (func_32FAF0(this))
            {
                break;
            }

            unk12A = 3;

            switch (func_32DCA0(unk104, 1, 0))
            {
            case 0:
                unk118 = 180.0f;
                break;
            case 1:
                unk118 = 90.0f;
                break;
            case 2:
                unk12A = 0;
                func_32F8A0(unk104);
                unk13B--;
                break;
            }

            func_32F700(unk104, 0);
            break;
        case 2:
            if (func_32FA90(this))
            {
                break;
            }

            if (func_32EC20(unk104, 0))
            {
                func_32F700(unk104, 1);
                unk12A = 4;
            }
            else
            {
                unk12A = 0;
            }

            break;
        case 3:
            if (func_32FA90(this))
            {
                break;
            }

            if (func_32EC20(unk104, 1))
            {
                func_32F700(unk104, 1);
                unk12A = 5;
            }
            else
            {
                unk12A = 1;
            }

            break;
        case 4:
        {
            if (func_32FA00(this))
            {
                break;
            }

            func_32F550(unk104);
            FieldScriptRecord217590* posted =
                func_00217590(reinterpret_cast<FieldScriptObject151D40*>(script), unk12B + (unk13A * 5 + 0x42E));

            if (posted)
            {
                reinterpret_cast<FieldClass151D40*>(script)->func_0021DC60(posted->offset, posted->packet);
            }

            if (!func_32FAF0(this))
            {
                unk12A = 0;
                unk118 = 30.0f;
            }

            break;
        }
        case 5:
        {
            if (func_32FA00(this))
            {
                break;
            }

            func_32F550(unk104);
            FieldScriptRecord217590* posted =
                func_00217590(reinterpret_cast<FieldScriptObject151D40*>(script), unk12B + (unk13A * 5 + 0x42E));

            if (posted)
            {
                reinterpret_cast<FieldClass151D40*>(script)->func_0021DC60(posted->offset, posted->packet);
            }

            if (!func_32FAF0(this))
            {
                unk12A = 1;
                unk118 = 30.0f;
            }

            break;
        }
        }
    }

    update_nodes();
}

/** @brief Destroy the object. */
FieldClass15A780::~FieldClass15A780()
{
}

/** @brief Destroy the object. */
FieldClass15A7A0::~FieldClass15A7A0()
{
}

/** @brief Destroy the object. */
FieldClass15A7C0::~FieldClass15A7C0()
{
}

extern "C" void func_002C95B0(FieldFloat48* object)
{
    if (object->value > 0.0f)
    {
        object->value -= g_frame_ticks;
    }
}

/** @brief Destroy the object. */
FieldClass15A800::~FieldClass15A800()
{
}

extern "C" int func_002C9660(void* object)
{
    return 3;
}

extern "C" void func_002C9670(FieldState28* object)
{
    object->unk28 = 0;
}

extern "C" void func_002C9680(void* object)
{
}

extern "C" float func_002C9690(void* object)
{
    return 2500.0f;
}

extern "C" int func_002C96B0(void* object)
{
    return 1;
}

/** @brief Destroy the object. */
FieldClass15AA70::~FieldClass15AA70()
{
}

/** @brief Create the grid for this object. */
void FieldClass15AA70::func_slot30()
{
    FieldClass15A800* grid = new (0) FieldClass15A800;

    if (grid)
    {
        grid->resize(100, 1);
        unk1c = grid;
    }
}

/** @brief Destroy the object. */
FieldClass15AAB0::~FieldClass15AAB0()
{
}

/** @brief Destroy the object. */
FieldClass15AAD0::~FieldClass15AAD0()
{
}

/**
 * @brief Report this controller's default list kind.
 * @return Always 4.
 */
s32 FieldClass15AAF0::get_default_list_kind()
{
    return 4;
}

/** @brief Free the two arrays and the owned container, then release the listed objects. */
FieldClass15AAF0::~FieldClass15AAF0()
{
    delete[] unk100;
    unk100 = 0;
    delete[] unk10C;
    unk10C = 0;
    delete unk104;
    unk104 = 0;
    func_001DD730();
}

/**
 * The motion state FieldClass15A9A0's frame pass reads from each 0x40-byte cell.
 *
 * TODO: The game reads the motion state at the start of each FieldClass15AB58 cell, over its vtable pointer; I don't
 * know what the cells really hold here.
 */
struct FieldGridCell15AB58
{
    FieldGridFrameMotion motion;
    u8 unk30[0x10];
};

/**
 * @brief Advance the active cells' frame vectors and playback state into an output batch.
 * @param capacity Output budget, counted in steps of the column count.
 * @param output FieldGridOutputRecord records, each cell written at the start of its row.
 * @param preserve_row_vector Nonzero to keep the first secondary element's vector.
 */
void FieldClass15A9A0::func_002729A0(s32 capacity, void* output, s32 preserve_row_vector)
{
    if (frame_header == 0)
    {
        return;
    }

    FieldGridOutputRecord* record = static_cast<FieldGridOutputRecord*>(output);
    s32 columns = unk10;
    s32 index = unk28;
    s32 cells = unk0C;
    u64* words = unk1C->unk08;
    u64 mask = (u64)1 << (index & 63);
    s32 word_index = index / 64;
    u64 active_word = words[word_index++];

    if (skip_frame_playback != 0)
    {
        s32 consumed = 0;
        vu0_set_grid_frame_delta(g_frame_seconds);

        if (columns == 1)
        {
            while (consumed < capacity && index < cells)
            {
                u64 active = active_word & mask;
                mask <<= 1;

                if (mask == 0)
                {
                    mask = 1;
                    active_word = words[word_index++];
                }

                if (active == 0)
                {
                    index++;
                    continue;
                }

                FieldGridFrameMotion* state = &reinterpret_cast<FieldGridCell15AB58*>(unk14)[index].motion;
                vu0_load_grid_frame_vectors(&state->value, &state->rate);
                index++;
                ee_prefetch(&reinterpret_cast<FieldGridCell15AB58*>(unk14)[index]);
                vu0_advance_grid_frame_vector();
                consumed += columns;
                vu0_store_grid_frame_vector(&record->frame_vector);
                vu0_store_grid_frame_vector(&state->value);
                record += columns;
            }
        }
        else
        {
            while (consumed < capacity && index < cells)
            {
                u64 active = active_word & mask;
                mask <<= 1;

                if (mask == 0)
                {
                    mask = 1;
                    active_word = words[word_index++];
                }

                if (active == 0)
                {
                    index++;
                    continue;
                }

                FieldGridFrameMotion* state = &reinterpret_cast<FieldGridCell15AB58*>(unk14)[index].motion;

                if (unk20 != 0)
                {
                    FieldGridFrameVector* previous = &reinterpret_cast<FieldObject154E60*>(unk20)[index * (columns - 1)].unk30;

                    if (preserve_row_vector == 0)
                    {
                        previous->packed = state->value.packed;
                    }

                    previous->components.frame_index = 0;
                }

                vu0_load_grid_frame_vectors(&state->value, &state->rate);
                index++;
                ee_prefetch(&reinterpret_cast<FieldGridCell15AB58*>(unk14)[index]);
                vu0_advance_grid_frame_vector();
                consumed += columns;
                vu0_store_grid_frame_vector(&record->frame_vector);
                vu0_store_grid_frame_vector(&state->value);
                record += columns;
            }
        }
    }
    else
    {
        s32 consumed = 0;
        s32 frame_count = frame_header->frame_count;
        s32 loop_mode = frame_header->loop_mode;
        float frame_seconds = 1.0f / 60.0f;
        vu0_set_grid_frame_delta(g_frame_seconds);

        if (columns == 1)
        {
            while (consumed < capacity && index < cells)
            {
                u64 active = active_word & mask;
                mask <<= 1;

                if (mask == 0)
                {
                    mask = 1;
                    active_word = words[word_index++];
                }

                if (active == 0)
                {
                    index++;
                    continue;
                }

                FieldGridFrameMotion* state = &reinterpret_cast<FieldGridCell15AB58*>(unk14)[index].motion;
                FieldGridFrameState* frame = &state->frame;
                frame->remaining_time -= g_frame_seconds;
                s32 frame_index = frame->frame_index;
                vu0_load_grid_frame_vectors(&state->value, &state->rate);

                while (frame->remaining_time <= 0.0f)
                {
                    frame_index += frame->reverse != 0 ? -1 : 1;

                    if (frame_index >= frame_count)
                    {
                        switch (loop_mode)
                        {
                        case FIELD_GRID_FRAME_WRAP:
                            frame_index = 0;
                            break;

                        case FIELD_GRID_FRAME_PING_PONG:
                            frame->reverse = 1;
                            frame_index--;
                            break;

                        case FIELD_GRID_FRAME_HOLD_LAST:
                            frame_index--;
                            break;
                        }

                        frame->boundary_count++;
                    }
                    else if (frame_index < 0)
                    {
                        frame->reverse = 0;
                        frame_index = 0;
                        frame->boundary_count++;
                    }

                    frame->frame_index = frame_index;
                    frame->remaining_time += frame_seconds * frame_records[frame_index].duration_frames;
                }

                index++;
                ee_prefetch(&reinterpret_cast<FieldGridCell15AB58*>(unk14)[index]);
                vu0_advance_grid_frame_vector();
                consumed += columns;
                vu0_store_grid_frame_vector(&record->frame_vector);
                record->frame_vector.components.frame_index = frame_index;
                vu0_store_grid_frame_vector(&state->value);
                record += columns;
            }
        }
        else
        {
            while (consumed < capacity && index < cells)
            {
                u64 active = active_word & mask;
                mask <<= 1;

                if (mask == 0)
                {
                    mask = 1;
                    active_word = words[word_index++];
                }

                if (active == 0)
                {
                    index++;
                    continue;
                }

                FieldGridFrameMotion* state = &reinterpret_cast<FieldGridCell15AB58*>(unk14)[index].motion;
                FieldGridFrameState* frame = &state->frame;
                frame->remaining_time -= g_frame_seconds;
                s32 frame_index = frame->frame_index;

                if (unk20 != 0)
                {
                    FieldGridFrameVector* previous = &reinterpret_cast<FieldObject154E60*>(unk20)[index * (columns - 1)].unk30;

                    if (preserve_row_vector == 0)
                    {
                        previous->packed = state->value.packed;
                    }

                    previous->components.frame_index = frame_index;
                }

                vu0_load_grid_frame_vectors(&state->value, &state->rate);

                while (frame->remaining_time <= 0.0f)
                {
                    frame_index += frame->reverse != 0 ? -1 : 1;

                    if (frame_index >= frame_count)
                    {
                        switch (loop_mode)
                        {
                        case FIELD_GRID_FRAME_WRAP:
                            frame_index = 0;
                            break;

                        case FIELD_GRID_FRAME_PING_PONG:
                            frame->reverse = 1;
                            frame_index--;
                            break;

                        case FIELD_GRID_FRAME_HOLD_LAST:
                            frame_index--;
                            break;
                        }

                        frame->boundary_count++;
                    }
                    else if (frame_index < 0)
                    {
                        frame->reverse = 0;
                        frame_index = 0;
                        frame->boundary_count++;
                    }

                    frame->frame_index = frame_index;
                    frame->remaining_time += frame_seconds * frame_records[frame_index].duration_frames;
                }

                index++;
                ee_prefetch(&reinterpret_cast<FieldGridCell15AB58*>(unk14)[index]);
                vu0_advance_grid_frame_vector();
                consumed += columns;
                vu0_store_grid_frame_vector(&record->frame_vector);
                record->frame_vector.components.frame_index = frame_index;
                vu0_store_grid_frame_vector(&state->value);
                record += columns;
            }
        }
    }
}

extern "C" void func_002CA150(FieldSelector* object, const u8* value, void* context)
{
    object->unk2C = value;
    object->unk30 = context;

    if (*object->unk2C == 1)
    {
        object->unk34 = 1;
    }
    else
    {
        object->unk34 = 0;
    }
}

extern "C" void* func_002CA190(void* object)
{
    return 0;
}

extern "C" void func_002CA1A0(void* object)
{
}

extern "C" float func_002CA1B0(void* object)
{
    return 100.0f;
}

extern "C" void func_002CA1C0(void* object)
{
}

extern "C" void func_002CA1D0(void* object)
{
}

extern "C" void func_002CA1E0(void* object)
{
}

extern "C" void func_002CA1F0(void* object)
{
}

extern "C" void func_002CA200(void* object)
{
}

extern "C" void func_002CA210(void* object)
{
}

extern "C" int func_002CA220(void* object)
{
    return 0;
}

extern "C" void func_002CA230(void* object)
{
}

extern "C" void func_002CA240(void* object)
{
}

extern "C" void func_002CA250(void* object)
{
}

extern "C" int func_002CA260(void* object)
{
    return 0;
}

extern "C" void func_002CA270(void* object)
{
}

extern "C" void func_002CA280(void* object)
{
}

extern "C" void func_002CA290(void* object)
{
}

extern "C" void func_002CA2A0(void* object)
{
}

extern "C" void func_002CA2B0(void* object)
{
}

extern "C" int func_002CA2C0(void* object)
{
    return 0;
}

extern "C" void func_002CA2D0(void* object)
{
}

extern "C" int func_002CA2E0(void* object)
{
    return 0;
}

extern "C" void func_002CA2F0(void* object)
{
}

extern "C" float func_002CA300(void* object)
{
    return 0.0f;
}

extern "C" void func_002CA310(void* object)
{
}

extern "C" void func_002CA320(void* object)
{
}

extern "C" int func_002CA330(void* object)
{
    return 0;
}

extern "C" void func_002CA340(void* object)
{
}

extern "C" int func_002CA350(void* object)
{
    return 0;
}

extern "C" void func_002CA360(void* object)
{
}

extern "C" float func_002CA370(void* object)
{
    return 0.0f;
}

extern "C" void func_002CA380(void* object)
{
}

/** @brief Clear the links, owner and buffers. */
FieldClass15AB70::FieldClass15AB70()
{
    unk04 = 0;
    unk14 = 0;
    unk18 = 0;
    unk1C = 0;
    unk20 = 0;
    unk24 = 0;
}

extern "C" void* func_002CA3F0(FieldTable14* object, u32 index) { return object->entries + index * 0x40; }

extern "C" void* func_002CA400(FieldGrid20* object, u32 column, u32 row) { return object->entries + (column * (object->rows - 1) + row) * 0x40; }

extern "C" u32 func_002CA420(const FieldWord1C* object) { return object->value; }

extern "C" u32 func_002CA430(const FieldWord0C* object) { return object->value; }

extern "C" u32 func_002CA440(const FieldWord10* object) { return object->value; }

extern "C" int func_002CA450(void* object) { return 1; }

extern "C" bool func_002CA460(const FieldWord14* object) { return object->value != 0; }

/**
 * @brief Copy another grid's size and reallocate this grid to match.
 * @param object Grid to resize.
 * @param other Grid whose size is copied.
 */
extern "C" void func_002CA470(FieldClass15AB70* object, const FieldClass15AB70* other)
{
    object->unk0C = other->unk0C;
    object->unk10 = other->unk10;
    object->resize(object->unk0C, object->unk10);
}

/**
 * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
 * @param object Grid to resize.
 * @param rows Cell count.
 * @param columns Secondary elements per cell plus one.
 */
extern "C" void func_002CA4B0(FieldClass15AB70* object, s32 rows, s32 columns)
{
    object->unk14 = 0;
    object->unk20 = 0;
    delete[] object->unk18;
    object->unk18 = new (0) FieldClass15AB58[rows + 2];

    if (object->unk18 == 0)
    {
        return;
    }

    delete object->unk1C;

    if (g_field_allocation_heap != 0)
    {
        void* heap = resident_exchange_allocation_heap(g_field_allocation_heap);
        object->unk1C = new (0) FieldBitset154E80(rows);

        if (object->unk1C == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        if (object->unk1C->unk08 == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            delete object->unk1C;
            object->unk1C = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        resident_exchange_allocation_heap(heap);
    }
    else
    {
        object->unk1C = new (0) FieldBitset154E80(rows);

        if (object->unk1C == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            return;
        }

        if (object->unk1C->unk08 == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            delete object->unk1C;
            object->unk1C = 0;
            return;
        }
    }

    if (columns > 1)
    {
        delete[] object->unk24;
        object->unk24 = new (0) FieldClass154E60[rows * (columns - 1) + 2];

        if (object->unk24 == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            delete object->unk1C;
            object->unk1C = 0;
            return;
        }
    }
    else
    {
        delete[] object->unk24;
        object->unk24 = 0;
    }

    if (object->unk18 != 0)
    {
        object->unk14 = (u8*)(object->unk18 + 1);
    }

    if (object->unk24 != 0)
    {
        object->unk20 = (u8*)(object->unk24 + 1);
    }

    object->unk0C = rows;
    object->unk10 = columns;
    object->unk1C->clear();
}

/** @brief Start with a 60-frame delay. */
FieldClass15AB58::FieldClass15AB58()
{
    unk30 = 60.0f;
}

/** @brief Destroy the object. */
FieldClass15AB58::~FieldClass15AB58()
{
}

/** @brief Free the buffers, then destroy the object. */
FieldClass15AB70::~FieldClass15AB70()
{
    delete[] unk18;
    delete unk1C;
    delete[] unk24;
}

extern "C" float func_002CABA0(void* object) { return 1.0f; }
