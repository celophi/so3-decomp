#ifndef SO3_OVERLAYS_1067_00_TEXT_0027E520_H
#define SO3_OVERLAYS_1067_00_TEXT_0027E520_H

#include "types.h"
#ifdef __cplusplus
#include "overlays/1067-00/field_class_154D40.h"
#include "overlays/lib/vector.h"
#include "overlays/lib/quaternion.h"
#include "main/object_list.h"
#include "main/heap.h"
#endif

/** Partial holder of a shared image object and the hit box it lends it, reached through D_001B645C. */
typedef struct FieldHeldObject20
{
    u8 unk00[0x20];
    ResidentImageObject* unk20;
    u8 unk24[0xC];
    ResidentHitBox unk30;
    s32 unk250;
} FieldHeldObject20;

/** Partial receiver containing its signed iteration count. */
typedef struct FieldObject1559A0
{
    u8 unk00[0x28];
    s32 unk28;
} FieldObject1559A0;

/** Partial receiver containing its signed iteration count. */
typedef struct FieldObject155B80
{
    u8 unk00[0x28];
    s32 unk28;
} FieldObject155B80;

/** Partial receiver containing its signed iteration count. */
typedef struct FieldObject155D90
{
    u8 unk00[0x28];
    s32 unk28;
} FieldObject155D90;

/** Partial receiver containing its signed iteration count. */
typedef struct FieldObject156150
{
    u8 unk00[0x28];
    s32 unk28;
} FieldObject156150;

/** Partial receiver containing its signed iteration count. */
typedef struct FieldObject156400
{
    u8 unk00[0x28];
    s32 unk28;
} FieldObject156400;

/** Base callback receivers identified by their installed tables. */
typedef struct FieldObject1564D0 FieldObject1564D0;
typedef struct FieldObject156080 FieldObject156080;

/** Base callback receiver identified by table D_156220. */
typedef struct FieldObject156220 FieldObject156220;

/** Base callback receivers identified by their installed tables. */
typedef struct FieldObject155C50 FieldObject155C50;
typedef struct FieldObject155E60 FieldObject155E60;

typedef struct FieldFloatSourceAF0 FieldFloatSourceAF0;
typedef struct FieldResourceHeader273720 FieldResourceHeader273720;
typedef struct FieldResourceRecord273720 FieldResourceRecord273720;

typedef struct FieldBitset154E80 FieldBitset154E80;






#ifdef __cplusplus
/** 0x30-byte output record of a particle cell pass. */
struct FieldParticleOutput
{
    FieldVec4B unk00;
    FieldVec4B unk10;
    FieldVec4B unk20;
};

/**
 * @brief Copy a vector into place through a pointer to it.
 * @param destination Vector receiving the copy.
 * @param value Vector to copy.
 */
static inline void field_copy_vector(FieldVec4B* destination, const FieldVec4B& value)
{
    const FieldVec4B* source = &value;
    destination->set(*source);
}

/** Partial FieldClass154E70 with vtable D_1565E0 in main data; its only virtual is the destructor. */
class FieldClass1565E0 : public FieldClass154E70
{
public:
    FieldClass1565E0();

    virtual ~FieldClass1565E0();

    u8 unk04[0x7C];
};

/** Partial 96-byte grid element with vtable D_156620 in main data. */
class FieldClass156620 : public FieldClass154E70
{
public:
    /** @brief Start with a random delay from 60 to 120 and cleared state. */
    FieldClass156620();

    virtual ~FieldClass156620();

    u8 unk04[0x2C];
    float unk30;
    u8 unk34[4];
    s32 unk38;
    u8 unk3C[0x14];
    u8 unk50;
    u8 unk51[0xF];
};

/** Partial 128-byte grid element with vtable D_156610 in main data. */
class FieldClass156610 : public FieldClass154E70
{
public:
    /** @brief Start with a unit scale. */
    FieldClass156610();

    virtual ~FieldClass156610();

    u8 unk04[0x5C];
    float unk60;
    u8 unk64[0x1C];
};

/** Partial 112-byte grid element with vtable D_156600 in main data. */
class FieldClass156600 : public FieldClass154E70
{
public:
    /** @brief Start with a cleared word and a unit scale. */
    FieldClass156600();

    virtual ~FieldClass156600();

    u8 unk04[0x5C];
    s32 unk60;
    float unk64;
    u8 unk68[8];
};

/** Partial 80-byte grid element with vtable D_1565F0 in main data. */
class FieldClass1565F0 : public FieldClass154E70
{
public:
    /** @brief Start with a 64.0 extent and the first flag set. */
    FieldClass1565F0();

    virtual ~FieldClass1565F0();

    u8 unk04[0x3C];
    float unk40;
    u8 unk44_0 : 1;
    u8 unk44_1_7 : 7;
    u8 unk45[0xB];
};

/** Partial 112-byte grid element with vtable D_156E80 in main data. */
class FieldClass156E80 : public FieldClass154E70
{
public:
    /** @brief Start with 15.0 extents and both flags clear. */
    FieldClass156E80();

    virtual ~FieldClass156E80();

    u8 unk04[0x5C];
    float unk60;
    float unk64;
    u8 unk68[4];
    u8 unk6C_0 : 1;
    u8 unk6C_1 : 1;
    u8 unk6C_2_7 : 6;
    u8 unk6D[3];
};

/** Partial grid of FieldClass156620 cells with vtable D_156710 in main data. */
class FieldClass156710 : public FieldClass154D50
{
public:
    /** @brief Start with no storage. */
    FieldClass156710();

    /** @brief Release the cells, the bit set and the secondary elements. */
    virtual ~FieldClass156710();

    u8* base14;
    FieldClass156620* unk18;
    FieldBitset154E80* unk1C;
    u8* base20;
    FieldClass154E60* unk24;
};

/** Partial grid of FieldClass156610 cells with vtable D_1567E0 in main data. */
class FieldClass1567E0 : public FieldClass154D50
{
public:
    /** @brief Start with no storage. */
    FieldClass1567E0();

    /** @brief Release the cells, the bit set and the secondary elements. */
    virtual ~FieldClass1567E0();

    u8* base14;
    FieldClass156610* unk18;
    FieldBitset154E80* unk1C;
    u8* base20;
    FieldClass154E60* unk24;
};

/** Partial grid of FieldClass156600 cells with vtable D_1568B0 in main data. */
class FieldClass1568B0 : public FieldClass154D50
{
public:
    /** @brief Start with no storage. */
    FieldClass1568B0();

    /** @brief Release the cells, the bit set and the secondary elements. */
    virtual ~FieldClass1568B0();

    u8* base14;
    FieldClass156600* unk18;
    FieldBitset154E80* unk1C;
    u8* base20;
    FieldClass154E60* unk24;
};

/** Partial grid of FieldClass1565F0 cells with vtable D_156980 in main data. */
class FieldClass156980 : public FieldClass154D50
{
public:
    /** @brief Start with no storage. */
    FieldClass156980();

    /** @brief Release the cells, the bit set and the secondary elements. */
    virtual ~FieldClass156980();

    u8* base14;
    FieldClass1565F0* unk18;
    FieldBitset154E80* unk1C;
    u8* base20;
    FieldClass154E60* unk24;
};

/** Partial grid of FieldClass1565E0 cells with vtable D_156A50 in main data. */
class FieldClass156A50 : public FieldClass154D50
{
public:
    /** @brief Start with no storage. */
    FieldClass156A50();

    /** @brief Release the cells, the bit set and the secondary elements. */
    virtual ~FieldClass156A50();

    u8* base14;
    FieldClass1565E0* unk18;
    FieldBitset154E80* unk1C;
    u8* base20;
    FieldClass154E60* unk24;
};

/** Partial grid of FieldClass156E80 cells with vtable D_156E90 in main data. */
class FieldClass156E90 : public FieldClass154D50
{
public:
    /** @brief Start with no storage. */
    FieldClass156E90();

    /** @brief Release the cells, the bit set and the secondary elements. */
    virtual ~FieldClass156E90();

    u8* base14;
    FieldClass156E80* unk18;
    FieldBitset154E80* unk1C;
    u8* base20;
    FieldClass154E60* unk24;
};

/** Partial 128-byte grid element with vtable D_156630 in main data. */
class FieldClass156630 : public FieldClass154E70
{
public:
    /** @brief Start with a unit scale and no flags. */
    FieldClass156630();

    virtual ~FieldClass156630();

    u8 unk04[0x5C];
    float unk60;
    s32 unk64;
    u8 unk68[0x18];
};

/** Partial grid of FieldClass156630 cells with vtable D_156640 in main data. */
class FieldClass156640 : public FieldClass154D50
{
public:
    /** @brief Start with no storage. */
    FieldClass156640();

    /** @brief Release the cells, the bit set and the secondary elements. */
    virtual ~FieldClass156640();

    u8* base14;
    FieldClass156630* unk18;
    FieldBitset154E80* unk1C;
    u8* base20;
    FieldClass154E60* unk24;
};

/** Partial FieldClass156A50 with vtable D_1559A0 in main data. */
class FieldClass1559A0 : public FieldClass156A50
{
public:
    /** @brief Clear the iteration count. */
    FieldClass1559A0()
    {
        unk28 = 0;
    }

    virtual ~FieldClass1559A0()
    {
    }

    s32 unk28;
};

/** Partial FieldClass156980 with vtable D_155C50 in main data. */
class FieldClass155C50 : public FieldClass156980
{
public:
    /** @brief Clear the iteration count. */
    FieldClass155C50()
    {
        unk28 = 0;
    }

    virtual ~FieldClass155C50()
    {
    }

    s32 unk28;
};

/** Partial FieldClass1568B0 with vtable D_155E60 in main data. */
class FieldClass155E60 : public FieldClass1568B0
{
public:
    /** @brief Clear the iteration count. */
    FieldClass155E60()
    {
        unk28 = 0;
    }

    virtual ~FieldClass155E60()
    {
    }

    s32 unk28;
};

/** Partial FieldClass156640 with vtable D_156080 in main data. */
class FieldClass156080 : public FieldClass156640
{
public:
    /** @brief Clear the iteration count. */
    FieldClass156080()
    {
        unk28 = 0;
    }

    virtual ~FieldClass156080()
    {
    }

    s32 unk28;
};

/** Partial FieldClass1567E0 with vtable D_156220 in main data. */
class FieldClass156220 : public FieldClass1567E0
{
public:
    /** @brief Clear the iteration count. */
    FieldClass156220()
    {
        unk28 = 0;
    }

    virtual ~FieldClass156220()
    {
    }

    s32 unk28;
};

/** Partial FieldClass156710 with vtable D_1564D0 in main data. */
class FieldClass1564D0 : public FieldClass156710
{
public:
    /** @brief Clear the iteration count. */
    FieldClass1564D0()
    {
        unk28 = 0;
    }

    virtual ~FieldClass1564D0()
    {
    }

    s32 unk28;
};

/** Partial FieldClass156E90 with vtable D_156D50 in main data. */
class FieldClass156D50 : public FieldClass156E90
{
public:
    /** @brief Clear the iteration count. */
    FieldClass156D50()
    {
        unk28 = 0;
    }

    virtual ~FieldClass156D50()
    {
    }

    s32 unk28;
};

/** Partial FieldClass1559A0 with vtable D_155A70 in main data. */
class FieldClass155A70 : public FieldClass1559A0
{
public:
    /** @brief Clear the two words and the flag. */
    FieldClass155A70()
    {
        frame_header = 0;
        frame_records = 0;
        skip_frame_playback = 0;
    }

    virtual ~FieldClass155A70()
    {
    }

    /**
     * @brief Advance the active cells' frame vectors and playback state into an output batch.
     * @param capacity Output budget, counted in steps of the column count.
     * @param output FieldGridOutputRecord records, each cell written at the start of its row.
     * @param preserve_row_vector Nonzero to keep the first secondary element's vector.
     */
    virtual void func_002729A0(s32 capacity, void* output, s32 preserve_row_vector);

    FieldResourceHeader273720* frame_header;
    FieldResourceRecord273720* frame_records;
    u8 skip_frame_playback;
};

/** Partial FieldClass155C50 with vtable D_155B80 in main data. */
class FieldClass155B80 : public FieldClass155C50
{
public:
    /** @brief Clear state bit 0. */
    FieldClass155B80()
    {
        unk2c_0 = 0;
    }

    virtual ~FieldClass155B80();

    // FieldClass154D50 slot overrides; their bodies are still free functions at the slot addresses.
    virtual void func_slot0c();

    virtual s32 func_slot18(s32 capacity, void* output);

    virtual void* row_at(s32 index);

    virtual void func_slot20();

    virtual void* cell_at(s32 row, s32 column);

    virtual void func_slot28();

    virtual void func_slot2c();

    virtual FieldBitset154E80* func_slot30();

    virtual void func_slot34();

    virtual void func_slot38();

    virtual void func_slot40();

    virtual void func_slot44();

    virtual void func_slot48();

    virtual void func_slot4c();

    virtual void func_slot50();

    virtual void func_slot54();

    virtual void resize(s32 rows, s32 columns);

    u8 unk2c_0 : 1;
    u8 unk2c_1_7 : 7;
    u8 unk2d[3];
};

/** Partial FieldClass155E60 with vtable D_155D90 in main data. */
class FieldClass155D90 : public FieldClass155E60
{
public:
    virtual ~FieldClass155D90();

    // FieldClass154D50 slot overrides; their bodies are still free functions at the slot addresses.
    virtual void func_slot0c();

    virtual s32 func_slot18(s32 capacity, void* output);

    virtual void* row_at(s32 index);

    virtual void func_slot20();

    virtual void* cell_at(s32 row, s32 column);

    virtual void func_slot28();

    virtual void func_slot2c();

    virtual FieldBitset154E80* func_slot30();

    virtual void func_slot34();

    virtual void func_slot38();

    virtual void func_slot40();

    virtual void func_slot44();

    virtual void func_slot48();

    virtual void func_slot4c();

    virtual void func_slot50();

    virtual void func_slot54();

    virtual void resize(s32 rows, s32 columns);
};

/** Partial FieldClass156080 with vtable D_155FB0 in main data. */
class FieldClass155FB0 : public FieldClass156080
{
public:
    /** @brief Clear the two words and the flag. */
    FieldClass155FB0()
    {
        frame_header = 0;
        frame_records = 0;
        skip_frame_playback = 0;
    }

    virtual ~FieldClass155FB0()
    {
    }

    /**
     * @brief Advance the active cells' frame vectors and playback state into an output batch.
     * @param capacity Output budget, counted in steps of the column count.
     * @param output FieldGridOutputRecord records, each cell written at the start of its row.
     * @param preserve_row_vector Nonzero to keep the first secondary element's vector.
     */
    virtual void func_002729A0(s32 capacity, void* output, s32 preserve_row_vector);

    FieldResourceHeader273720* frame_header;
    FieldResourceRecord273720* frame_records;
    u8 skip_frame_playback;
};

/** Partial FieldClass156220 with vtable D_1562F0 in main data. */
class FieldClass1562F0 : public FieldClass156220
{
public:
    /** @brief Clear the two words and the flag. */
    FieldClass1562F0()
    {
        frame_header = 0;
        frame_records = 0;
        skip_frame_playback = 0;
    }

    virtual ~FieldClass1562F0()
    {
    }

    /**
     * @brief Advance the active cells' frame vectors and playback state into an output batch.
     * @param capacity Output budget, counted in steps of the column count.
     * @param output FieldGridOutputRecord records, each cell written at the start of its row.
     * @param preserve_row_vector Nonzero to keep the first secondary element's vector.
     */
    virtual void func_002729A0(s32 capacity, void* output, s32 preserve_row_vector);

    FieldResourceHeader273720* frame_header;
    FieldResourceRecord273720* frame_records;
    u8 skip_frame_playback;
};

/** Partial FieldClass1564D0 with vtable D_156400 in main data. */
class FieldClass156400 : public FieldClass1564D0
{
public:
    virtual ~FieldClass156400();

    // FieldClass154D50 slot overrides; their bodies are still free functions at the slot addresses.
    virtual void func_slot0c();

    virtual s32 func_slot18(s32 capacity, void* output);

    virtual void* row_at(s32 index);

    virtual void func_slot20();

    virtual void* cell_at(s32 row, s32 column);

    virtual void func_slot28();

    virtual void func_slot2c();

    virtual FieldBitset154E80* func_slot30();

    virtual void func_slot34();

    virtual void func_slot38();

    virtual void func_slot40();

    virtual void func_slot44();

    virtual void func_slot48();

    virtual void func_slot4c();

    virtual void func_slot50();

    virtual void func_slot54();

    virtual void resize(s32 rows, s32 columns);
};

/** Partial FieldClass156D50 with vtable D_156C80 in main data. */
class FieldClass156C80 : public FieldClass156D50
{
public:
    virtual ~FieldClass156C80();

    // FieldClass154D50 slot overrides; their bodies are still free functions at the slot addresses.
    virtual void func_slot0c();

    virtual s32 func_slot18(s32 capacity, void* output);

    virtual void* row_at(s32 index);

    virtual void func_slot20();

    virtual void* cell_at(s32 row, s32 column);

    virtual void func_slot28();

    virtual void func_slot2c();

    virtual FieldBitset154E80* func_slot30();

    virtual void func_slot34();

    virtual void func_slot38();

    virtual void func_slot40();

    virtual void func_slot44();

    virtual void func_slot48();

    virtual void func_slot4c();

    virtual void func_slot50();

    virtual void func_slot54();

    virtual void resize(s32 rows, s32 columns);
};

/** Partial FieldClass155A70 with vtable D_1558D0 in main data. */
class FieldClass1558D0 : public FieldClass155A70
{
public:
    virtual ~FieldClass1558D0();

    // FieldClass154D50 slot overrides; their bodies are still free functions at the slot addresses.
    virtual void func_slot0c();

    virtual s32 func_slot18(s32 capacity, void* output);

    virtual void* row_at(s32 index);

    virtual void func_slot20();

    virtual void* cell_at(s32 row, s32 column);

    virtual void func_slot28();

    virtual void func_slot2c();

    virtual FieldBitset154E80* func_slot30();

    virtual void func_slot34();

    virtual void func_slot38();

    virtual void func_slot40();

    virtual void func_slot44();

    virtual void func_slot48();

    virtual void func_slot4c();

    virtual void func_slot50();

    virtual void func_slot54();

    virtual void resize(s32 rows, s32 columns);
};

/** Partial FieldClass1562F0 with vtable D_156150 in main data. */
class FieldClass156150 : public FieldClass1562F0
{
public:
    virtual ~FieldClass156150();

    // FieldClass154D50 slot overrides; their bodies are still free functions at the slot addresses.
    virtual void func_slot0c();

    virtual s32 func_slot18(s32 capacity, void* output);

    virtual void* row_at(s32 index);

    virtual void func_slot20();

    virtual void* cell_at(s32 row, s32 column);

    virtual void func_slot28();

    virtual void func_slot2c();

    virtual FieldBitset154E80* func_slot30();

    virtual void func_slot34();

    virtual void func_slot38();

    virtual void func_slot40();

    virtual void func_slot44();

    virtual void func_slot48();

    virtual void func_slot4c();

    virtual void func_slot50();

    virtual void func_slot54();

    virtual void resize(s32 rows, s32 columns);
};

/** Partial FieldClass155FB0 with vtable D_156B70 in main data. */
class FieldClass156B70 : public FieldClass155FB0
{
public:
    virtual ~FieldClass156B70();

    // FieldClass154D50 slot overrides; their bodies are still free functions at the slot addresses.
    virtual void func_slot0c();

    virtual s32 func_slot18(s32 capacity, void* output);

    virtual void* row_at(s32 index);

    virtual void func_slot20();

    virtual void* cell_at(s32 row, s32 column);

    virtual void func_slot28();

    virtual void func_slot2c();

    virtual FieldBitset154E80* func_slot30();

    virtual void func_slot34();

    virtual void func_slot38();

    virtual void func_slot40();

    virtual void func_slot44();

    virtual void func_slot48();

    virtual void func_slot4c();

    virtual void func_slot50();

    virtual void func_slot54();

    virtual void resize(s32 rows, s32 columns);
};
#else
typedef struct FieldClass156710 FieldClass156710;
typedef struct FieldClass1567E0 FieldClass1567E0;
typedef struct FieldClass1568B0 FieldClass1568B0;
typedef struct FieldClass156980 FieldClass156980;
typedef struct FieldClass156A50 FieldClass156A50;
typedef struct FieldClass156E90 FieldClass156E90;
typedef struct FieldClass156640 FieldClass156640;
#endif

/** Partial receiver containing its signed iteration count. */
typedef struct FieldObject156B70
{
    u8 unk00[0x28];
    s32 unk28;
} FieldObject156B70;

/** Partial receiver containing its signed iteration count. */
typedef struct FieldObject156C80
{
    u8 unk00[0x28];
    s32 unk28;
} FieldObject156C80;


/** Base callback receiver identified by table D_156D50. */
typedef struct FieldObject156D50 FieldObject156D50;



/** Callback receiver identified by table D_157020. */
typedef struct FieldObject157020 FieldObject157020;



typedef struct FieldScriptObject151D40 FieldScriptObject151D40;

#ifdef __cplusplus
class FieldClass152430;
class LibClass173180;

/** Partial keyed field animation state driven by fades. */
typedef struct FieldFadeState289EF0
{
    u8 unk00[0x20];
    FieldVec4B unk20;
    FieldVec4B unk30;
    FieldVec4B unk40;
    FieldVec4B unk50;
    FieldVec4B unk60;
    LibMatrix44Value unk70;
    FieldClass152430* actor;
    LibAnimation* animation;
    LibEntryManager* entries;
    u32 unkbc;
    void* unkc0;
    void* unkc4;
    void* unkc8;
    u32 unkcc;
    LibClass173180* channel;
    s32 unkd4;
    s32 unkd8;
    float unkdc;
    float unke0;
    u16 key;
    s8 unke6;
    u8 unke7_0 : 1;
    u8 unke7_1 : 1;
    u8 unke7_2_7 : 6;
    float unke8;
    char name[0x11];
    s8 state;
} FieldFadeState289EF0;
#else
typedef struct FieldFadeState289EF0 FieldFadeState289EF0;
#endif

#ifdef __cplusplus
class FieldClass154E20;

extern "C" {
#endif

extern FieldHeldObject20* D_001B645C;

/**
 * @brief Claim up to count grid cells at a position and give each a random grey colour, the strength and a random
 * scale.
 * @param owner Owner of the grid.
 * @param position Position of the cells.
 * @param count Cells to claim.
 * @param strength Value stored on each claimed cell.
 */
void func_0027EB80(FieldClass154E20* owner, const LibVector4* position, s32 count, float strength);

/**
 * @brief Detach and release the object at offset 0x20 through its virtual handler at vtable offset 0x10, then clear the pointer.
 * @param object Holder of the attached object; nothing happens when the pointer is null.
 */
void func_0027E7D0(FieldHeldObject20* object);

/**
 * @brief Drop one reference and release the attached object when none remain.
 * @param object Holder of the attached object and its reference count.
 */
void func_0027E520(FieldHeldObject20* object);

/**
 * @brief Take a reference on the shared image object, creating and registering it on the first one.
 * @param object Holder of the image object and its reference count.
 */
void func_0027E580(FieldHeldObject20* object);

/**
 * @brief Release the attached object and clear the reference count.
 * @param object Holder of the attached object.
 */
void func_00280AF0(FieldHeldObject20* object);

/**
 * @brief Report the supported operation flags.
 * @param object Callback receiver.
 * @return Always 3.
 */
u32 func_00280620(FieldObject1559A0* object);

/**
 * @brief Reset the signed iteration count.
 * @param object Callback receiver.
 * @param actor Actor supplied by the dispatcher.
 */
void func_00280630(FieldObject1559A0* object, FieldFloatSourceAF0* actor);

/**
 * @brief Return the floating-point limit.
 * @param object Callback receiver.
 * @return Always 2500.0f.
 */
float func_00280640(FieldObject1559A0* object);

/**
 * @brief Report the supported operation flags.
 * @param object Callback receiver.
 * @return Always 3.
 */
u32 func_002808F0(FieldObject155B80* object);

/**
 * @brief Reset the signed iteration count.
 * @param object Callback receiver.
 * @param actor Actor supplied by the dispatcher.
 */
void func_00280900(FieldObject155B80* object, FieldFloatSourceAF0* actor);

/**
 * @brief Return the floating-point limit.
 * @param object Callback receiver.
 * @return Always 2500.0f.
 */
float func_00280910(FieldObject155B80* object);

/**
 * @brief Report the supported operation flags.
 * @param object Callback receiver.
 * @return Always 3.
 */
u32 func_00280BC0(FieldObject155D90* object);

/**
 * @brief Reset the signed iteration count.
 * @param object Callback receiver.
 * @param actor Actor supplied by the dispatcher.
 */
void func_00280BD0(FieldObject155D90* object, FieldFloatSourceAF0* actor);

/**
 * @brief Return the floating-point limit.
 * @param object Callback receiver.
 * @return Always 2500.0f.
 */
float func_00280BE0(FieldObject155D90* object);

/**
 * @brief Report the supported operation flags.
 * @param object Callback receiver.
 * @return Always 3.
 */
u32 func_00280F70(FieldObject156150* object);

/**
 * @brief Reset the signed iteration count.
 * @param object Callback receiver.
 * @param actor Actor supplied by the dispatcher.
 */
void func_00280F80(FieldObject156150* object, FieldFloatSourceAF0* actor);

/**
 * @brief Return the floating-point limit.
 * @param object Callback receiver.
 * @return Always 2500.0f.
 */
float func_00280F90(FieldObject156150* object);

/**
 * @brief Report the supported operation flags.
 * @param object Callback receiver.
 * @return Always 3.
 */
u32 func_002811D0(FieldObject156400* object);

/**
 * @brief Reset the signed iteration count.
 * @param object Callback receiver.
 * @param actor Actor supplied by the dispatcher.
 */
void func_002811E0(FieldObject156400* object, FieldFloatSourceAF0* actor);

/**
 * @brief Return the floating-point limit.
 * @param object Callback receiver.
 * @return Always 2500.0f.
 */
float func_002811F0(FieldObject156400* object);

/**
 * @brief Leave the receiver unchanged after processing.
 * @param object Callback receiver.
 */
void func_002826D0(FieldObject1559A0* object);

/**
 * @brief Return the floating-point limit.
 * @param object Callback receiver.
 * @return Always 100.0f.
 */
float func_002826E0(FieldObject1559A0* object);

/**
 * @brief Leave resource binding unchanged.
 * @param object Callback receiver.
 * @param header Resource descriptor supplied by the caller.
 * @param records Resource records supplied by the caller.
 */
void func_00282700(FieldObject1559A0* object, FieldResourceHeader273720* header, FieldResourceRecord273720* records);

/**
 * @brief Report the default count for callback slot 0x80.
 * @param object Callback receiver.
 * @return Zero entries.
 */
s32 func_00282750(FieldObject1559A0* object);

/**
 * @brief Report the default count for callback slot 0x90.
 * @param object Callback receiver.
 * @return Zero entries.
 */
s32 func_00282790(FieldObject1559A0* object);

/**
 * @brief Leave the receiver unchanged for the scalar callback.
 * @param object Callback receiver.
 * @param value Scalar value supplied by the caller.
 */
void func_00282820(FieldObject1559A0* object, float value);

/**
 * @brief Return the default floating-point value.
 * @param object Callback receiver.
 * @return Always 0.0f.
 */
float func_00282830(FieldObject1559A0* object);

/**
 * @brief Return the default floating-point value.
 * @param object Callback receiver.
 * @return Always 0.0f.
 */
float func_002828A0(FieldObject1559A0* object);

/**
 * @brief Report the default mode value.
 * @param object Callback receiver.
 * @return Always zero.
 */
u8 func_00282860(FieldObject1559A0* object);

/**
 * @brief Leave the receiver unchanged after processing.
 * @param object Callback receiver.
 */
void func_002828D0(FieldObject155C50* object);

/**
 * @brief Return the default floating-point limit.
 * @param object Callback receiver.
 * @return Always 100.0f.
 */
float func_002828E0(FieldObject155C50* object);

/**
 * @brief Leave resource binding unchanged.
 * @param object Callback receiver.
 * @param header Resource descriptor supplied by the caller.
 * @param records Resource records supplied by the caller.
 */
void func_00282900(FieldObject155C50* object, FieldResourceHeader273720* header, FieldResourceRecord273720* records);

/**
 * @brief Report the default count for callback slot 0x80.
 * @param object Callback receiver.
 * @return Zero entries.
 */
s32 func_00282950(FieldObject155C50* object);

/**
 * @brief Report the default count for callback slot 0x90.
 * @param object Callback receiver.
 * @return Zero entries.
 */
s32 func_00282990(FieldObject155C50* object);

/**
 * @brief Leave the receiver unchanged for the scalar callback.
 * @param object Callback receiver.
 * @param value Scalar value supplied by the caller.
 */
void func_00282A20(FieldObject155C50* object, float value);

/**
 * @brief Return the default floating-point value.
 * @param object Callback receiver.
 * @return Always 0.0f.
 */
float func_00282A30(FieldObject155C50* object);

/**
 * @brief Return the default floating-point value.
 * @param object Callback receiver.
 * @return Always 0.0f.
 */
float func_00282AA0(FieldObject155C50* object);

/**
 * @brief Report the default mode value.
 * @param object Callback receiver.
 * @return Always zero.
 */
u8 func_00282A60(FieldObject155C50* object);

/**
 * @brief Leave the receiver unchanged after processing.
 * @param object Callback receiver.
 */
void func_00282AD0(FieldObject155E60* object);

/**
 * @brief Return the default floating-point limit.
 * @param object Callback receiver.
 * @return Always 100.0f.
 */
float func_00282AE0(FieldObject155E60* object);

/**
 * @brief Leave resource binding unchanged.
 * @param object Callback receiver.
 * @param header Resource descriptor supplied by the caller.
 * @param records Resource records supplied by the caller.
 */
void func_00282B00(FieldObject155E60* object, FieldResourceHeader273720* header, FieldResourceRecord273720* records);

/**
 * @brief Report the default count for callback slot 0x80.
 * @param object Callback receiver.
 * @return Zero entries.
 */
s32 func_00282B50(FieldObject155E60* object);

/**
 * @brief Report the default count for callback slot 0x90.
 * @param object Callback receiver.
 * @return Zero entries.
 */
s32 func_00282B90(FieldObject155E60* object);

/**
 * @brief Leave the receiver unchanged for the scalar callback.
 * @param object Callback receiver.
 * @param value Scalar value supplied by the caller.
 */
void func_00282C20(FieldObject155E60* object, float value);

/**
 * @brief Return the default floating-point value.
 * @param object Callback receiver.
 * @return Always 0.0f.
 */
float func_00282C30(FieldObject155E60* object);

/**
 * @brief Return the default floating-point value.
 * @param object Callback receiver.
 * @return Always 0.0f.
 */
float func_00282CA0(FieldObject155E60* object);

/**
 * @brief Report the default mode value.
 * @param object Callback receiver.
 * @return Always zero.
 */
u8 func_00282C60(FieldObject155E60* object);

/**
 * @brief Leave the receiver unchanged after processing.
 * @param object Callback receiver.
 */
void func_00282CD0(FieldObject156220* object);

/**
 * @brief Return the default floating-point limit.
 * @param object Callback receiver.
 * @return Always 100.0f.
 */
float func_00282CE0(FieldObject156220* object);

/**
 * @brief Leave resource binding unchanged.
 * @param object Callback receiver.
 * @param header Resource descriptor supplied by the caller.
 * @param records Resource records supplied by the caller.
 */
void func_00282D00(FieldObject156220* object, FieldResourceHeader273720* header, FieldResourceRecord273720* records);

/**
 * @brief Report the default count for callback slot 0x80.
 * @param object Callback receiver.
 * @return Zero entries.
 */
s32 func_00282D50(FieldObject156220* object);

/**
 * @brief Report the default count for callback slot 0x90.
 * @param object Callback receiver.
 * @return Zero entries.
 */
s32 func_00282D90(FieldObject156220* object);

/**
 * @brief Leave the receiver unchanged for the scalar callback.
 * @param object Callback receiver.
 * @param value Scalar value supplied by the caller.
 */
void func_00282E20(FieldObject156220* object, float value);

/**
 * @brief Return the default floating-point value.
 * @param object Callback receiver.
 * @return Always 0.0f.
 */
float func_00282E30(FieldObject156220* object);

/**
 * @brief Return the default floating-point value.
 * @param object Callback receiver.
 * @return Always 0.0f.
 */
float func_00282EA0(FieldObject156220* object);

/**
 * @brief Report the default mode value.
 * @param object Callback receiver.
 * @return Always zero.
 */
u8 func_00282E60(FieldObject156220* object);

/**
 * @brief Leave the receiver unchanged after processing.
 * @param object Callback receiver.
 */
void func_00282ED0(FieldObject1564D0* object);

/**
 * @brief Return the default floating-point limit.
 * @param object Callback receiver.
 * @return Always 100.0f.
 */
float func_00282EE0(FieldObject1564D0* object);

/**
 * @brief Leave resource binding unchanged.
 * @param object Callback receiver.
 * @param header Resource descriptor supplied by the caller.
 * @param records Resource records supplied by the caller.
 */
void func_00282F00(FieldObject1564D0* object, FieldResourceHeader273720* header, FieldResourceRecord273720* records);

/**
 * @brief Report the default count for callback slot 0x80.
 * @param object Callback receiver.
 * @return Zero entries.
 */
s32 func_00282F50(FieldObject1564D0* object);

/**
 * @brief Report the default count for callback slot 0x90.
 * @param object Callback receiver.
 * @return Zero entries.
 */
s32 func_00282F90(FieldObject1564D0* object);

/**
 * @brief Leave the receiver unchanged for the scalar callback.
 * @param object Callback receiver.
 * @param value Scalar value supplied by the caller.
 */
void func_00283020(FieldObject1564D0* object, float value);

/**
 * @brief Return the default floating-point value.
 * @param object Callback receiver.
 * @return Always 0.0f.
 */
float func_00283030(FieldObject1564D0* object);

/**
 * @brief Return the default floating-point value.
 * @param object Callback receiver.
 * @return Always 0.0f.
 */
float func_002830A0(FieldObject1564D0* object);

/**
 * @brief Report the default mode value.
 * @param object Callback receiver.
 * @return Always zero.
 */
u8 func_00283060(FieldObject1564D0* object);

/**
 * @brief Leave the receiver unchanged after processing.
 * @param object Callback receiver.
 */
void func_002830D0(FieldObject156080* object);

/**
 * @brief Return the default floating-point limit.
 * @param object Callback receiver.
 * @return Always 100.0f.
 */
float func_002830E0(FieldObject156080* object);

/**
 * @brief Leave resource binding unchanged.
 * @param object Callback receiver.
 * @param header Resource descriptor supplied by the caller.
 * @param records Resource records supplied by the caller.
 */
void func_00283100(FieldObject156080* object, FieldResourceHeader273720* header, FieldResourceRecord273720* records);

/**
 * @brief Report the default count for callback slot 0x80.
 * @param object Callback receiver.
 * @return Zero entries.
 */
s32 func_00283150(FieldObject156080* object);

/**
 * @brief Report the default count for callback slot 0x90.
 * @param object Callback receiver.
 * @return Zero entries.
 */
s32 func_00283190(FieldObject156080* object);

/**
 * @brief Leave the receiver unchanged for the scalar callback.
 * @param object Callback receiver.
 * @param value Scalar value supplied by the caller.
 */
void func_00283220(FieldObject156080* object, float value);

/**
 * @brief Return the default floating-point value.
 * @param object Callback receiver.
 * @return Always 0.0f.
 */
float func_00283230(FieldObject156080* object);

/**
 * @brief Return the default floating-point value.
 * @param object Callback receiver.
 * @return Always 0.0f.
 */
float func_002832A0(FieldObject156080* object);

/**
 * @brief Report the default mode value.
 * @param object Callback receiver.
 * @return Always zero.
 */
u8 func_00283260(FieldObject156080* object);

/**
 * @brief Get the address of an element in the 128-byte-stride array.
 * @param object Receiver holding the array base.
 * @param index Element index.
 * @return Address of the indexed element.
 */
void* func_00283320(FieldClass156A50* object, s32 index);

/**
 * @brief Get an address in the receiver's 64-byte-stride grid.
 * @param object Receiver holding the grid width and base.
 * @param row Row index.
 * @param column Column index.
 * @return Address selected by the row and column.
 */
void* func_00283330(FieldClass156A50* object, s32 row, s32 column);

/**
 * @brief Get the associated bitset object.
 * @param object Callback receiver.
 * @return Stored bitset object pointer.
 */
FieldBitset154E80* func_00283350(FieldClass156A50* object);

/**
 * @brief Get the first configured dimension.
 * @param object Callback receiver.
 * @return Signed dimension stored at offset 0xC.
 */
s32 func_00283360(FieldClass156A50* object);

/**
 * @brief Get the second configured dimension.
 * @param object Callback receiver.
 * @return Signed dimension stored at offset 0x10.
 */
s32 func_00283370(FieldClass156A50* object);

/**
 * @brief Report the supported operation flags.
 * @param object Callback receiver.
 * @return Always 0x20.
 */
u32 func_00283380(FieldClass156A50* object);

/**
 * @brief Report whether the receiver has an array at offset 0x14.
 * @param object Receiver holding the optional array.
 * @return One when the array exists, otherwise zero.
 */
s32 func_00283390(FieldClass156A50* object);

/**
 * @brief Get the address of an element in the 80-byte-stride array.
 * @param object Receiver holding the array base.
 * @param index Element index.
 * @return Address of the indexed element.
 */
void* func_00283440(FieldClass156980* object, s32 index);

/**
 * @brief Get an address in the receiver's 64-byte-stride grid.
 * @param object Receiver holding the grid width and base.
 * @param row Row index.
 * @param column Column index.
 * @return Address selected by the row and column.
 */
void* func_00283460(FieldClass156980* object, s32 row, s32 column);

/**
 * @brief Get the associated bitset object.
 * @param object Callback receiver.
 * @return Stored bitset object pointer.
 */
FieldBitset154E80* func_00283480(FieldClass156980* object);

/**
 * @brief Get the first configured dimension.
 * @param object Callback receiver.
 * @return Signed dimension stored at offset 0xC.
 */
s32 func_00283490(FieldClass156980* object);

/**
 * @brief Get the second configured dimension.
 * @param object Callback receiver.
 * @return Signed dimension stored at offset 0x10.
 */
s32 func_002834A0(FieldClass156980* object);

/**
 * @brief Report the supported operation flags.
 * @param object Callback receiver.
 * @return Always 1.
 */
u32 func_002834B0(FieldClass156980* object);

/**
 * @brief Report whether the receiver has an array at offset 0x14.
 * @param object Receiver holding the optional array.
 * @return One when the array exists, otherwise zero.
 */
s32 func_002834C0(FieldClass156980* object);

/**
 * @brief Get the address of an element in the 112-byte-stride array.
 * @param object Receiver holding the array base.
 * @param index Element index.
 * @return Address of the indexed element.
 */
void* func_00283570(FieldClass1568B0* object, s32 index);

/**
 * @brief Get an address in the receiver's 64-byte-stride grid.
 * @param object Receiver holding the grid width and base.
 * @param row Row index.
 * @param column Column index.
 * @return Address selected by the row and column.
 */
void* func_00283590(FieldClass1568B0* object, s32 row, s32 column);

/**
 * @brief Get the associated bitset object.
 * @param object Callback receiver.
 * @return Stored bitset object pointer.
 */
FieldBitset154E80* func_002835B0(FieldClass1568B0* object);

/**
 * @brief Get the first configured dimension.
 * @param object Callback receiver.
 * @return Signed dimension stored at offset 0xC.
 */
s32 func_002835C0(FieldClass1568B0* object);

/**
 * @brief Get the second configured dimension.
 * @param object Callback receiver.
 * @return Signed dimension stored at offset 0x10.
 */
s32 func_002835D0(FieldClass1568B0* object);

/**
 * @brief Report the supported operation flags.
 * @param object Callback receiver.
 * @return Always 0x20.
 */
u32 func_002835E0(FieldClass1568B0* object);

/**
 * @brief Report whether the receiver has an array at offset 0x14.
 * @param object Receiver holding the optional array.
 * @return One when the array exists, otherwise zero.
 */
s32 func_002835F0(FieldClass1568B0* object);

/**
 * @brief Get the address of an element in the 128-byte-stride array.
 * @param object Receiver holding the array base.
 * @param index Element index.
 * @return Address of the indexed element.
 */
void* func_002836A0(FieldClass1567E0* object, s32 index);

/**
 * @brief Get an address in the receiver's 64-byte-stride grid.
 * @param object Receiver holding the grid width and base.
 * @param row Row index.
 * @param column Column index.
 * @return Address selected by the row and column.
 */
void* func_002836B0(FieldClass1567E0* object, s32 row, s32 column);

/**
 * @brief Get the associated bitset object.
 * @param object Callback receiver.
 * @return Stored bitset object pointer.
 */
FieldBitset154E80* func_002836D0(FieldClass1567E0* object);

/**
 * @brief Get the first configured dimension.
 * @param object Callback receiver.
 * @return Signed dimension stored at offset 0xC.
 */
s32 func_002836E0(FieldClass1567E0* object);

/**
 * @brief Get the second configured dimension.
 * @param object Callback receiver.
 * @return Signed dimension stored at offset 0x10.
 */
s32 func_002836F0(FieldClass1567E0* object);

/**
 * @brief Report the supported operation flags.
 * @param object Callback receiver.
 * @return Always 0x20.
 */
u32 func_00283700(FieldClass1567E0* object);

/**
 * @brief Report whether the receiver has an array at offset 0x14.
 * @param object Receiver holding the optional array.
 * @return One when the array exists, otherwise zero.
 */
s32 func_00283710(FieldClass1567E0* object);

/**
 * @brief Get the address of an element in the 96-byte-stride array.
 * @param object Receiver holding the array base.
 * @param index Element index.
 * @return Address of the indexed element.
 */
void* func_002837C0(FieldClass156710* object, s32 index);

/**
 * @brief Get an address in the receiver's 64-byte-stride grid.
 * @param object Receiver holding the grid width and base.
 * @param row Row index.
 * @param column Column index.
 * @return Address selected by the row and column.
 */
void* func_002837E0(FieldClass156710* object, s32 row, s32 column);

/**
 * @brief Get the associated bitset object.
 * @param object Callback receiver.
 * @return Stored bitset object pointer.
 */
FieldBitset154E80* func_00283800(FieldClass156710* object);

/**
 * @brief Get the first configured dimension.
 * @param object Callback receiver.
 * @return Signed dimension stored at offset 0xC.
 */
s32 func_00283810(FieldClass156710* object);

/**
 * @brief Get the second configured dimension.
 * @param object Callback receiver.
 * @return Signed dimension stored at offset 0x10.
 */
s32 func_00283820(FieldClass156710* object);

/**
 * @brief Report the supported operation flags.
 * @param object Callback receiver.
 * @return Always 1.
 */
u32 func_00283830(FieldClass156710* object);

/**
 * @brief Report whether the receiver has an array at offset 0x14.
 * @param object Receiver holding the optional array.
 * @return One when the array exists, otherwise zero.
 */
s32 func_00283840(FieldClass156710* object);

/**
 * @brief Get the address of an element in the 128-byte-stride array.
 * @param object Receiver holding the array base.
 * @param index Element index.
 * @return Address of the indexed element.
 */
void* func_002838F0(FieldClass156640* object, s32 index);

/**
 * @brief Get an address in the receiver's 64-byte-stride grid.
 * @param object Receiver holding the grid width and base.
 * @param row Row index.
 * @param column Column index.
 * @return Address selected by the row and column.
 */
void* func_00283900(FieldClass156640* object, s32 row, s32 column);

/**
 * @brief Get the associated bitset object.
 * @param object Callback receiver.
 * @return Stored bitset object pointer.
 */
FieldBitset154E80* func_00283920(FieldClass156640* object);

/**
 * @brief Get the first configured dimension.
 * @param object Callback receiver.
 * @return Signed dimension stored at offset 0xC.
 */
s32 func_00283930(FieldClass156640* object);

/**
 * @brief Get the second configured dimension.
 * @param object Callback receiver.
 * @return Signed dimension stored at offset 0x10.
 */
s32 func_00283940(FieldClass156640* object);

/**
 * @brief Report the supported operation flags.
 * @param object Callback receiver.
 * @return Always 0x20.
 */
u32 func_00283950(FieldClass156640* object);

/**
 * @brief Report whether the receiver has an array at offset 0x14.
 * @param object Receiver holding the optional array.
 * @return One when the array exists, otherwise zero.
 */
s32 func_00283960(FieldClass156640* object);

/**
 * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
 * @param object Grid to resize.
 * @param rows Cell count.
 * @param columns Secondary elements per cell plus one.
 */
void func_002839B0(FieldClass156640* object, s32 rows, s32 columns);

/**
 * @brief Return the default floating-point value.
 * @param object Callback receiver.
 * @return Always 1.0f.
 */
float func_00286400(FieldClass156A50* object);

/**
 * @brief Return the default floating-point value.
 * @param object Callback receiver.
 * @return Always 1.0f.
 */
float func_00286410(FieldClass156980* object);

/**
 * @brief Return the default floating-point value.
 * @param object Callback receiver.
 * @return Always 1.0f.
 */
float func_00286420(FieldClass1568B0* object);

/**
 * @brief Return the default floating-point value.
 * @param object Callback receiver.
 * @return Always 1.0f.
 */
float func_00286430(FieldClass1567E0* object);

/**
 * @brief Return the default floating-point value.
 * @param object Callback receiver.
 * @return Always 1.0f.
 */
float func_00286440(FieldClass156710* object);

/**
 * @brief Return the default floating-point value.
 * @param object Callback receiver.
 * @return Always 1.0f.
 */
float func_00286450(FieldClass156640* object);

/**
 * @brief Store the current script word in the field-context state.
 * @param object Script command receiver.
 * @param count Number of command operand words; unused.
 * @return One to advance to the following command.
 */
s32 func_00286530(FieldScriptObject151D40* object, u32 count);

/**
 * @brief Apply two script words to the field-context state.
 * @param object Script command receiver.
 * @return One to advance to the following command.
 */
s32 func_00286460(FieldScriptObject151D40* object);

/**
 * @brief Compare the resident resource count with the current script word.
 * @param object Script command receiver.
 * @return One when the count is unavailable or insufficient, otherwise zero.
 */
s32 func_002864A0(FieldScriptObject151D40* object);

/**
 * @brief Check the field-context attachment and set the receiver value on failure.
 * @param object Script command receiver.
 * @param count Number of command operand words; unused.
 * @return One when the attachment state matches, otherwise zero.
 */
s32 func_002865A0(FieldScriptObject151D40* object, u32 count);

/**
 * @brief Release the current field-context attachment.
 * @param object Script command receiver.
 * @param count Number of command operand words; unused.
 * @return One to advance to the following command.
 */
s32 func_00286570(FieldScriptObject151D40* object, u32 count);

/**
 * @brief Apply the current script index to the field-context object.
 * @param object Script command receiver.
 * @param count Number of command operand words; unused.
 * @return One to advance to the following command.
 */
s32 func_002865F0(FieldScriptObject151D40* object, u32 count);

/**
 * @brief Complete this script command without changing its receiver.
 * @param object Callback receiver.
 * @param count Number of command operand words.
 * @return One to advance to the following command.
 */
s32 func_00286620(FieldScriptObject151D40* object, u32 count);

/**
 * @brief Consume one script word and invoke the matching node's release handler.
 * @param object Script command receiver.
 * @param count Number of command operand words; unused.
 * @return One to advance to the following command.
 */
s32 func_00286630(FieldScriptObject151D40* object, u32 count);

/**
 * @brief Read a target level and a duration from the script and start moving the music level.
 * @param object Script command receiver.
 * @param count Number of command operand words; unused.
 * @return One to advance to the following command.
 */
s32 func_00286810(FieldScriptObject151D40* object, u32 count);

/**
 * @brief Queue the script's music track after the playing one, or start the default track when none plays.
 * @param object Script command receiver.
 * @param count Number of command operand words; unused.
 * @return One to advance to the following command.
 */
s32 func_00287340(FieldScriptObject151D40* object, u32 count);

/**
 * @brief Flush the sound queue when a track is selected, then remember the selected track.
 * @param object Script command receiver.
 * @param count Number of command operand words; unused.
 * @return One to advance to the following command.
 */
s32 func_002873C0(FieldScriptObject151D40* object, u32 count);

/**
 * @brief Read the script's music fade time and start the default track with it.
 * @param object Script command receiver.
 * @param count Number of command operand words; unused.
 * @return One to advance to the following command.
 */
s32 func_00287410(FieldScriptObject151D40* object, u32 count);

/**
 * @brief Read a music track and a fade time from the script and switch to the track.
 * @param object Script command receiver.
 * @param count Number of command operand words; unused.
 * @return One to advance to the following command.
 */
s32 func_00287490(FieldScriptObject151D40* object, u32 count);

/**
 * @brief Create a scene-resource loader for the script's key and register it with the field's loaders.
 * @param object Script command receiver.
 * @param count Number of command operand words; unused.
 * @return One to advance to the following command.
 */
s32 func_00286770(FieldScriptObject151D40* object, u32 count);

/**
 * @brief Create a sound object from six script words and add it to the field's sound list.
 * @param object Script command receiver.
 * @param count Number of command operand words; unused.
 * @return One to advance to the following command.
 */
s32 func_00286960(FieldScriptObject151D40* object, u32 count);

/**
 * @brief Create a named sound object from five script words and the name that follows them, and add it to the
 * field's sound list.
 * @param object Script command receiver.
 * @param count Number of command operand words; unused.
 * @return One to advance to the following command.
 */
s32 func_00286B70(FieldScriptObject151D40* object, u32 count);

/**
 * @brief Create a sound object with two vectors from eleven script words and add it to the field's sound list.
 * @param object Script command receiver.
 * @param count Number of command operand words; unused.
 * @return One to advance to the following command.
 */
s32 func_00286DB0(FieldScriptObject151D40* object, u32 count);

/**
 * @brief Create a positioned sound object from eight script words and add it to the field's sound list.
 * @param object Script command receiver.
 * @param count Number of command operand words; unused.
 * @return One to advance to the following command.
 */
s32 func_002870C0(FieldScriptObject151D40* object, u32 count);

/**
 * @brief Clear the state's key and start fading it out, or stop it at once when the time is zero.
 * @param object State to update.
 * @param value Word stored at offset 0xD8.
 * @param time Fade time; zero stops the state at once.
 */
void func_00289EF0(FieldFadeState289EF0* object, s32 value, float time);

/**
 * @brief Clear the state's key and stop it, or start fading it in over the given time.
 * @param object State to update.
 * @param value Word stored at offset 0xD4.
 * @param time Fade time; zero stops the state.
 */
void func_00289FB0(FieldFadeState289EF0* object, s32 value, float time);

/**
 * @brief Pose a scene node and all its children at the given animation time.
 * @param object State holding the animation and the scene entries.
 * @param node Node to pose.
 * @param time Animation time.
 * @param flag Mode passed to the animation.
 */
void func_0028A030(FieldFadeState289EF0* object, u32 node, float time, s32 flag);

/**
 * @brief Start the state driving an actor from a position.
 * @param object State to start.
 * @param position Position to test, in the space of the state's matrix.
 * @param actor Actor to drive.
 * @param key Key stored with the state.
 * @param value Word stored at offset 0xD4.
 */
void func_0028A260(FieldFadeState289EF0* object, const FieldVec4A* position, FieldClass152430* actor, s32 key, s32 value);

/**
 * @brief Restart the state's fade.
 * @param object State to update.
 */
void func_0028A410(FieldFadeState289EF0* object);

/**
 * @brief Start the state's fade-in.
 * @param object State to update.
 */
void func_0028A6C0(FieldFadeState289EF0* object);

/**
 * @brief Set up the state's geometry from its linked objects the first time it is called.
 * @param object State to update.
 */
void func_0028B0E0(FieldFadeState289EF0* object);

/**
 * @brief Bind the state to a door node, read the door kind from its name and find its knobs.
 * @param object State to set up.
 * @param node Door node.
 * @param entries Entry manager that owns the node.
 * @param animation Animation driving the node.
 * @return One when the door is automatic or has a knob, otherwise zero.
 */
s32 func_0028BA70(FieldFadeState289EF0* object, void* node, LibEntryManager* entries, LibAnimation* animation);

/**
 * @brief Read two script words and apply them to the field context.
 * @param object Script command receiver.
 * @return One to advance to the following command.
 */
s32 func_00286920(FieldScriptObject151D40* object);

/**
 * @brief Read five script words and update the selected field-context entry.
 * @param object Script command receiver.
 * @return One to advance to the following command.
 */
s32 func_002868B0(FieldScriptObject151D40* object);

/**
 * @brief Complete this script command without changing its receiver.
 * @param object Callback receiver.
 * @param count Number of command operand words.
 * @return One to advance to the following command.
 */
s32 func_00286880(FieldScriptObject151D40* object, u32 count);

/**
 * @brief Complete this script command without changing its receiver.
 * @param object Callback receiver.
 * @param count Number of command operand words.
 * @return One to advance to the following command.
 */
s32 func_00286890(FieldScriptObject151D40* object, u32 count);

/**
 * @brief Complete this script command without changing its receiver.
 * @param object Callback receiver.
 * @param count Number of command operand words.
 * @return One to advance to the following command.
 */
s32 func_002868A0(FieldScriptObject151D40* object, u32 count);

/**
 * @brief Report the supported operation flags.
 * @param object Callback receiver.
 * @return Always 3.
 */
u32 func_00288220(FieldObject156B70* object);

/**
 * @brief Reset the signed iteration count.
 * @param object Callback receiver.
 * @param actor Actor supplied by the dispatcher.
 */
void func_00288230(FieldObject156B70* object, FieldFloatSourceAF0* actor);

/**
 * @brief Return the floating-point limit.
 * @param object Callback receiver.
 * @return Always 2500.0f.
 */
float func_00288240(FieldObject156B70* object);

/**
 * @brief Report the supported operation flags.
 * @param object Callback receiver.
 * @return Always 3.
 */
u32 func_00288640(FieldObject156C80* object);

/**
 * @brief Reset the signed iteration count.
 * @param object Callback receiver.
 * @param actor Actor supplied by the dispatcher.
 */
void func_00288650(FieldObject156C80* object, FieldFloatSourceAF0* actor);

/**
 * @brief Return the floating-point limit.
 * @param object Callback receiver.
 * @return Always 2500.0f.
 */
float func_00288660(FieldObject156C80* object);

/**
 * @brief Report the callback's default state.
 * @param object Callback receiver.
 * @return Always one.
 */
s32 func_00288680(FieldObject156C80* object);

/**
 * @brief Perform the default callback without changing the receiver.
 * @param object Callback receiver.
 */
void func_00289450(FieldObject156D50* object);

/**
 * @brief Return the default floating-point limit.
 * @param object Callback receiver.
 * @return Always 100.0f.
 */
float func_00289460(FieldObject156D50* object);

/**
 * @brief Leave the callback receiver unchanged.
 * @param object Callback receiver.
 */
void func_00289470(FieldObject156D50* object);

/**
 * @brief Handle the resource callback without changing the receiver.
 * @param object Callback receiver.
 * @param resource Resource descriptor supplied by the dispatcher.
 * @param records Resource records supplied by the dispatcher.
 */
void func_00289480(FieldObject156D50* object, FieldResourceHeader273720* resource, FieldResourceRecord273720* records);

/**
 * @brief Get the first default element count.
 * @param object Callback receiver.
 * @return Always zero.
 */
s32 func_002894D0(FieldObject156D50* object);

/**
 * @brief Get the second default element count.
 * @param object Callback receiver.
 * @return Always zero.
 */
s32 func_00289510(FieldObject156D50* object);

/**
 * @brief Handle the floating-point callback without changing the receiver.
 * @param object Callback receiver.
 * @param value Floating-point value supplied by the dispatcher.
 */
void func_002895A0(FieldObject156D50* object, float value);

/**
 * @brief Return the default floating-point value.
 * @param object Callback receiver.
 * @return Always 0.0f.
 */
float func_002895B0(FieldObject156D50* object);

/**
 * @brief Return the default floating-point value.
 * @param object Callback receiver.
 * @return Always 0.0f.
 */
float func_00289620(FieldObject156D50* object);

/**
 * @brief Get the default byte mode.
 * @param object Callback receiver.
 * @return Always zero.
 */
u8 func_002895E0(FieldObject156D50* object);

/**
 * @brief Get the address of an element in the 112-byte-stride array.
 * @param object Receiver holding the array base.
 * @param index Element index.
 * @return Address of the indexed element.
 */
void* func_002896A0(FieldClass156E90* object, s32 index);

/**
 * @brief Get an address in the receiver's 64-byte-stride grid.
 * @param object Receiver holding the grid width and base.
 * @param row Row index.
 * @param column Column index.
 * @return Address selected by the row and column.
 */
void* func_002896C0(FieldClass156E90* object, s32 row, s32 column);

/**
 * @brief Get the associated bitset object.
 * @param object Callback receiver.
 * @return Stored bitset object pointer.
 */
FieldBitset154E80* func_002896E0(FieldClass156E90* object);

/**
 * @brief Get the first configured dimension.
 * @param object Callback receiver.
 * @return Signed dimension stored at offset 0xC.
 */
s32 func_002896F0(FieldClass156E90* object);

/**
 * @brief Get the second configured dimension.
 * @param object Callback receiver.
 * @return Signed dimension stored at offset 0x10.
 */
s32 func_00289700(FieldClass156E90* object);

/**
 * @brief Report the supported operation flags.
 * @param object Callback receiver.
 * @return Always 1.
 */
u32 func_00289710(FieldClass156E90* object);

/**
 * @brief Report whether the receiver has an array at offset 0x14.
 * @param object Receiver holding the optional array.
 * @return One when the array exists, otherwise zero.
 */
s32 func_00289720(FieldClass156E90* object);

/**
 * @brief Return the default floating-point value.
 * @param object Callback receiver.
 * @return Always 1.0f.
 */
float func_00289EB0(FieldClass156E90* object);

/**
 * @brief Report the default signed category.
 * @param object Callback receiver.
 * @return Always 4.
 */
s32 func_0028E130(FieldObject157020* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_0027F3D0(void* object);

/**
 * @brief Return the fixed value 1.
 * @param object Receiver or first argument; unused.
 * @return Always 1.
 */
s32 func_00280660(void* object);

/**
 * @brief Return the fixed value 1.
 * @param object Receiver or first argument; unused.
 * @return Always 1.
 */
s32 func_00280930(void* object);

/**
 * @brief Return the fixed value 4.
 * @param object Receiver or first argument; unused.
 * @return Always 4.
 */
s32 func_00280AE0(void* object);

/**
 * @brief Return the fixed value 1.
 * @param object Receiver or first argument; unused.
 * @return Always 1.
 */
s32 func_00280C00(void* object);

/**
 * @brief Return the fixed value 1.
 * @param object Receiver or first argument; unused.
 * @return Always 1.
 */
s32 func_00280FB0(void* object);

/**
 * @brief Return the fixed value 1.
 * @param object Receiver or first argument; unused.
 * @return Always 1.
 */
s32 func_00281210(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_002826C0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002826F0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282710(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282720(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282730(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282740(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282760(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282770(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282780(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002827A0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002827B0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002827C0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002827D0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002827E0(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_002827F0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282800(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_00282810(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282840(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282850(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282870(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_00282880(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282890(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002828B0(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_002828C0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002828F0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282910(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282920(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282930(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282940(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282960(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282970(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282980(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002829A0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002829B0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002829C0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002829D0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002829E0(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_002829F0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282A00(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_00282A10(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282A40(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282A50(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282A70(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_00282A80(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282A90(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282AB0(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_00282AC0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282AF0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282B10(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282B20(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282B30(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282B40(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282B60(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282B70(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282B80(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282BA0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282BB0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282BC0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282BD0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282BE0(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_00282BF0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282C00(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_00282C10(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282C40(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282C50(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282C70(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_00282C80(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282C90(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282CB0(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_00282CC0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282CF0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282D10(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282D20(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282D30(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282D40(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282D60(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282D70(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282D80(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282DA0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282DB0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282DC0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282DD0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282DE0(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_00282DF0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282E00(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_00282E10(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282E40(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282E50(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282E70(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_00282E80(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282E90(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282EB0(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_00282EC0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282EF0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282F10(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282F20(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282F30(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282F40(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282F60(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282F70(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282F80(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282FA0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282FB0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282FC0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282FD0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282FE0(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_00282FF0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00283000(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_00283010(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00283040(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00283050(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00283070(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_00283080(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00283090(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002830B0(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_002830C0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002830F0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00283110(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00283120(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00283130(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00283140(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00283160(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00283170(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00283180(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002831A0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002831B0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002831C0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002831D0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002831E0(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_002831F0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00283200(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_00283210(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00283240(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00283250(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00283270(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_00283280(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00283290(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002832B0(void* object);

/**
 * @brief Return the fixed value 3.
 * @param object Receiver or first argument; unused.
 * @return Always 3.
 */
s32 func_00287600(void* object);

/**
 * @brief Return the fixed value 1.
 * @param object Receiver or first argument; unused.
 * @return Always 1.
 */
s32 func_00288260(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00288450(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002892C0(void* object);

/**
 * @brief Return the fixed value 4.
 * @param object Receiver or first argument; unused.
 * @return Always 4.
 */
s32 func_00289430(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_00289440(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00289490(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002894A0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002894B0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002894C0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002894E0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002894F0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00289500(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00289520(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00289530(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00289540(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00289550(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00289560(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_00289570(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00289580(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_00289590(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002895C0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002895D0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002895F0(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_00289600(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00289610(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00289630(void* object);

/**
 * @brief Return the fixed value 4.
 * @param object Receiver or first argument; unused.
 * @return Always 4.
 */
s32 func_0028E090(void* object);

/**
 * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
 * @param object Grid to resize.
 * @param rows Cell count.
 * @param columns Secondary elements per cell plus one.
 */
void func_002840B0(FieldClass156710* object, s32 rows, s32 columns);

/**
 * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
 * @param object Grid to resize.
 * @param rows Cell count.
 * @param columns Secondary elements per cell plus one.
 */
void func_002847F0(FieldClass1567E0* object, s32 rows, s32 columns);

/**
 * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
 * @param object Grid to resize.
 * @param rows Cell count.
 * @param columns Secondary elements per cell plus one.
 */
void func_00284EE0(FieldClass1568B0* object, s32 rows, s32 columns);

/**
 * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
 * @param object Grid to resize.
 * @param rows Cell count.
 * @param columns Secondary elements per cell plus one.
 */
void func_002855F0(FieldClass156980* object, s32 rows, s32 columns);

/**
 * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
 * @param object Grid to resize.
 * @param rows Cell count.
 * @param columns Secondary elements per cell plus one.
 */
void func_00285D10(FieldClass156A50* object, s32 rows, s32 columns);

/**
 * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
 * @param object Grid to resize.
 * @param rows Cell count.
 * @param columns Secondary elements per cell plus one.
 */
void func_00289770(FieldClass156E90* object, s32 rows, s32 columns);

/**
 * @brief Copy another grid's size and reallocate this grid to match.
 * @param object Grid to resize.
 * @param other Grid whose size is copied.
 */
void func_00283970(FieldClass156640* object, const FieldClass156640* other);

/**
 * @brief Copy another grid's size and reallocate this grid to match.
 * @param object Grid to resize.
 * @param other Grid whose size is copied.
 */
void func_00283850(FieldClass156710* object, const FieldClass156710* other);

/**
 * @brief Copy another grid's size and reallocate this grid to match.
 * @param object Grid to resize.
 * @param other Grid whose size is copied.
 */
void func_00283720(FieldClass1567E0* object, const FieldClass1567E0* other);

/**
 * @brief Copy another grid's size and reallocate this grid to match.
 * @param object Grid to resize.
 * @param other Grid whose size is copied.
 */
void func_00283600(FieldClass1568B0* object, const FieldClass1568B0* other);

/**
 * @brief Copy another grid's size and reallocate this grid to match.
 * @param object Grid to resize.
 * @param other Grid whose size is copied.
 */
void func_002834D0(FieldClass156980* object, const FieldClass156980* other);

/**
 * @brief Copy another grid's size and reallocate this grid to match.
 * @param object Grid to resize.
 * @param other Grid whose size is copied.
 */
void func_002833A0(FieldClass156A50* object, const FieldClass156A50* other);

/**
 * @brief Copy another grid's size and reallocate this grid to match.
 * @param object Grid to resize.
 * @param other Grid whose size is copied.
 */
void func_00289730(FieldClass156E90* object, const FieldClass156E90* other);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
#include "overlays/1067-00/text_001DD3C0.h"

class FieldClass156F90;
class LibMoviePlayer;

/** Movie slot with vtable D_157020 in main data. */
class FieldClass157020 : public FieldListObject
{
public:
    /** @brief Clear the words and state bits, and set state bit 2. */
    FieldClass157020();

    virtual ~FieldClass157020();

    /** @brief Start the queued movie once the music and resources allow it, and tear everything down after it ends. */
    virtual void update();

    ResidentHeap* heap;
    FieldClass156F90* player;
    s32 delay;
    s32 movie;
    u8 unk24_0 : 1;
    u8 unk24_1 : 1;
    u8 unk24_2 : 1;
    u8 unk24_3 : 1;
    u8 unk24_4 : 1;
    u8 unk24_5_7 : 3;
};

/**
 * @brief Set up a movie: make its heap, player and decoder state, place the player and add it to the renderer.
 * @param object Movie slot.
 * @param key Movie to play; nothing happens if it's already the slot's movie.
 * @param colour Colour the player fades in to.
 * @param fade_duration Fade-in time.
 * @param x Screen x.
 * @param y Screen y.
 * @param width Frame width.
 * @param height Frame height.
 * @param translation Aligned placement translation.
 * @param rotation Aligned placement rotation.
 */
extern "C" void func_0028CD10(FieldClass157020* object, s32 key, s32 colour, float fade_duration, float x, float y,
                              float width, float height, const FieldVec4A* translation, const FieldVec4A* rotation);

/**
 * @brief Field list object with vtable D_157040 in main data.
 *
 * The 0x34-byte object's FieldClass1DD400 base at offset 0x14 receives the stop request.
 */
class FieldClass157040 : public FieldListObject, public FieldClass1DD400
{
public:
    /** @brief Clear the links and flags; only flag bit two starts set. */
    FieldClass157040();

    virtual ~FieldClass157040();

    /**
     * @brief Report this object's default list kind.
     * @return Always 2.
     */
    virtual s32 get_default_list_kind();

    /** @brief Detach the object and add it to the resident release queue. */
    virtual void func_001DD7B0();

    virtual void update();

    /**
     * @brief Request a stop by setting flag bit six.
     * @param arg Unused.
     */
    virtual void func_001DDB30(void* arg);

    ResidentHeap* heap;
    LibMoviePlayer* player;
    s32 unk20;
    u32 unk24;
    s32 heap_count;
    float unk2c;
    u8 unk30_0 : 1;
    u8 unk30_1 : 1;
    u8 unk30_2 : 1;
    u8 unk30_3 : 1;
    u8 unk30_4 : 1;
    u8 unk30_5 : 1;
    u8 stop_requested : 1;
    u8 unk30_7 : 1;
};

/**
 * @brief Set the object's key pair, unless the first key is already set, and mark it changed.
 * @param object Object to update.
 * @param first New first key.
 * @param second New second key.
 */
extern "C" void func_0028DF10(FieldClass157040* object, s32 first, u32 second);

/** Partial Field object with vtable D_156E60 in main data and an owned child at offset 0x40. */
class FieldClass156E60 : public FieldListObject
{
public:
    /** @brief Create the child and add it to the context's object list. */
    FieldClass156E60();

    virtual ~FieldClass156E60();

    /** @brief Detach and delete the child, then detach this object and queue it for release. */
    virtual void func_001DD7B0();

    /** @brief Release the object once the field exits; otherwise start the sound and fade, then follow the grid. */
    virtual void update();

    u8 unk14[0xC];
    FieldVec4A unk20;
    FieldVec4A unk30;
    FieldListObject* unk40;
    u8 unk44;
    u8 unk45_0 : 1;
    u8 unk45_1 : 1;
    u8 unk45_2_7 : 6;
    u8 unk46[2];
};
#endif

#ifdef __cplusplus
#include "overlays/1067-00/text_001DD3C0.h"
#include "overlays/lib/panel.h"
#include "overlays/lib/text_widget.h"

/** Field context attachment that shows two panels with a text line each in a Lib container. */
class FieldClass156B50 : public FieldListObject
{
public:
    FieldClass156B50();

    virtual ~FieldClass156B50();

    /** @brief Release the widgets and resource slot, then detach and queue the object for release. */
    virtual void func_001DD7B0();

    /** @brief Destroy the container and its widgets, release the resource slot and set offset 0x30 to 15. */
    void release_widgets();

    LibContainer* container;
    LibPanel* panels[2];
    LibTextWidget* lines[2];
    s32 resource_slot;
    float saved_time_scale;
    float unk30;
    u8 unk34_0 : 1;
    u8 unk34_1 : 1;
    u8 unk34_2 : 1;
    u8 unk34_3 : 1;
    u8 unk34_4 : 1;
    u8 unk34_5 : 1;
    u8 unk34_6_7 : 2;
    u8 unk35[3];
};
#endif

#ifdef __cplusplus
#include "overlays/lib/movie_player.h"

/** Field movie player with vtable D_156F90. */
class FieldClass156F90 : public LibMoviePlayer
{
public:
    /**
     * @brief Initialize the player for a frame size, drawn as type 0xC00.
     * @param width Frame width.
     * @param height Frame height.
     */
    FieldClass156F90(s32 width, s32 height) : LibMoviePlayer(width, height)
    {
        type_id = 0xC00;
        draw_flags &= ~LIB_DRAW_FLAG_0400;
    }

    virtual ~FieldClass156F90();

    /**
     * @brief Build the next frame's packet at the player's screen position, fading its colour in.
     * @param matrix Matrix passed on to the frame packet builder.
     * @param context Opaque caller context; unused.
     */
    virtual void build_packet(const void* matrix, void* context);

    LibMatrix44Value placement;
    FieldVec4A translation;
    FieldVec4A rotation;
    float position[2];
    u32 colour;
    float fade_duration;
    float fade_time;
};

/** Field movie decoder state with vtable D_156F80, which owns the movie texture. */
struct FieldClass156F80 : public LibMovieState
{
    /** @brief Release the movie texture, then free the frame buffers. */
    virtual ~FieldClass156F80();

    u8 unk8100[0x4040];
};
#endif

#endif
