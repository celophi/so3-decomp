#ifndef SO3_OVERLAYS_1067_00_PAIRED_ACTORS_H
#define SO3_OVERLAYS_1067_00_PAIRED_ACTORS_H

#include "types.h"
#include "overlays/1067-00/field_object.h"
#include "overlays/1067-00/arc_effect.h"

class FieldPieceFragment;
class FieldBoardPiece;
struct FieldFloat48;
struct FieldGrid20;
struct FieldBoardGameView;
struct FieldBoardPieceMoveView;
struct FieldPieceClashView;
struct FieldSelector;
struct FieldState28;
struct FieldTable14;
struct FieldClashPieceView;
struct FieldVec4A;

/** A 16-byte script-resource record with a signed key and opaque payload. */
typedef struct FieldScriptRecord
{
    s32 unk00;
    u32 offset;
    u32 packet;
    u8 unk0c[4];
} FieldScriptRecord;

/**
 * @brief Decrease a positive float by the current field time step.
 * @param object Receiver containing the float at offset 0x48.
 */
void decrease_by_time_step(FieldFloat48* object);

/**
 * @brief Start a piece moving to another square.
 * @param object Board piece.
 * @param square Square to move to.
 * @param heading_offset Heading offset to turn to, or -1 to keep the current one.
 * @param time Timer to start the move with.
 */
void start_piece_move(FieldBoardPieceMoveView* object, u8 square, s16 heading_offset, float time);

/**
 * @brief Start a piece clashing with an opponent, unless it is captured or already clashing.
 * @param object Board piece.
 * @param opponent Opposing piece.
 * @param counter Nonzero when this piece answers the other's clash.
 * @param time Timer to start the clash with.
 */
void start_piece_clash(FieldBoardPieceMoveView* object, s32 opponent, s32 counter, float time);

/**
 * @brief Mark matching linked-list nodes and clear the owner state.
 * @param object List owner to update.
 */
void mark_matching_nodes(FieldBoardGameView* object);

/**
 * @brief Return the fixed value 3.
 * @param object Receiver of the call.
 * @return The fixed value.
 */
int func_002C9660(void* object);

/**
 * @brief Clear the word at offset 0x28.
 * @param object State to update.
 */
void func_002C9670(FieldState28* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002C9680(void* object);

/**
 * @brief Return the fixed float value 2500.0f.
 * @param object Receiver of the call.
 * @return The fixed float value.
 */
float func_002C9690(void* object);

/**
 * @brief Return the fixed value 1.
 * @param object Receiver of the call.
 * @return The fixed value.
 */
int func_002C96B0(void* object);

/**
 * @brief Store selection pointers and update the mode byte.
 * @param object Selector to update.
 * @param value Byte stream to select.
 * @param context Associated context.
 */
void func_002CA150(FieldSelector* object, const u8* value, void* context);

/**
 * @brief Return a null pointer.
 * @param object Receiver of the call.
 * @return Null.
 */
void* func_002CA190(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002CA1A0(void* object);

/**
 * @brief Return the fixed float value 100.0f.
 * @param object Receiver of the call.
 * @return The fixed float value.
 */
float func_002CA1B0(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002CA1C0(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002CA1D0(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002CA1E0(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002CA1F0(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002CA200(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002CA210(void* object);

/**
 * @brief Return the fixed value zero.
 * @param object Receiver of the call.
 * @return Zero.
 */
int func_002CA220(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002CA230(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002CA240(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002CA250(void* object);

/**
 * @brief Return the fixed value zero.
 * @param object Receiver of the call.
 * @return Zero.
 */
int func_002CA260(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002CA270(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002CA280(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002CA290(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002CA2A0(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002CA2B0(void* object);

/**
 * @brief Return the fixed value zero.
 * @param object Receiver of the call.
 * @return Zero.
 */
int func_002CA2C0(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002CA2D0(void* object);

/**
 * @brief Return the fixed value zero.
 * @param object Receiver of the call.
 * @return Zero.
 */
int func_002CA2E0(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002CA2F0(void* object);

/**
 * @brief Return zero as a float.
 * @param object Receiver of the call.
 * @return Zero.
 */
float func_002CA300(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002CA310(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002CA320(void* object);

/**
 * @brief Return the fixed value zero.
 * @param object Receiver of the call.
 * @return Zero.
 */
int func_002CA330(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002CA340(void* object);

/**
 * @brief Return the fixed value zero.
 * @param object Receiver of the call.
 * @return Zero.
 */
int func_002CA350(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002CA360(void* object);

/**
 * @brief Return zero as a float.
 * @param object Receiver of the call.
 * @return Zero.
 */
float func_002CA370(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002CA380(void* object);

/**
 * @brief Find the indexed 64-byte entry.
 * @param object Table owner.
 * @param index Entry index.
 * @return The entry address.
 */
void* func_002CA3F0(FieldTable14* object, u32 index);

/**
 * @brief Find a 64-byte grid entry.
 * @param object Grid owner.
 * @param column Column index.
 * @param row Row index.
 * @return The entry address.
 */
void* func_002CA400(FieldGrid20* object, u32 column, u32 row);

/**
 * @brief Return the fixed value one.
 * @param object Receiver of the call.
 * @return One.
 */
int func_002CA450(void* object);

/**
 * @brief Return the float value one.
 * @param object Receiver of the call.
 * @return One as a float.
 */
float func_002CABA0(void* object);

/** 0x40-byte capture smoke particle, a grid element with vtable D_15AB58 in main data. */
class FieldCaptureSmokeParticle : public FieldGridElement
{
public:
    /** @brief Start with a 60.0 extent. */
    FieldCaptureSmokeParticle();

    virtual ~FieldCaptureSmokeParticle();

    u8 unk04[0x2C];
    float unk30;
    u8 unk34[0xC];
};

/** Grid of FieldCaptureSmokeParticle capture smoke particles with vtable D_15AB70 in main data. */
class FieldCaptureSmokeParticleArray : public FieldGrid
{
public:
    /** @brief Start with no storage. */
    FieldCaptureSmokeParticleArray();

    /** @brief Release the cells, the bit set and the secondary elements. */
    virtual ~FieldCaptureSmokeParticleArray();

    /**
     * @brief Copy another grid's size and reallocate this grid to match.
     * @param other Grid whose size is copied.
     */
    void copy_settings(const FieldCaptureSmokeParticleArray* other);

    /**
     * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
     * @param rows Cell count.
     * @param columns Secondary elements per cell plus one.
     */
    void resize(s32 rows, s32 columns);

    u8* cells;
    FieldCaptureSmokeParticle* cell_storage;
    FieldGridBitset* live_cells;
    u8* sub_elements;
    FieldGridSubElement* sub_element_storage;
};

/** FieldCaptureSmokeParticleArray that walks its live cells with a cursor, with vtable D_15A8D0 in main data. */
class FieldCaptureSmokeParticleBatch : public FieldCaptureSmokeParticleArray
{
public:
    /** @brief Start the cursor at the first cell. */
    FieldCaptureSmokeParticleBatch()
    {
        cursor = 0;
    }

    virtual ~FieldCaptureSmokeParticleBatch()
    {
    }

    s32 cursor;
};

/** FieldCaptureSmokeParticleBatch that plays frame records into its cells, with vtable D_15A9A0 in main data. */
class FieldAnimatedCaptureSmokeParticleBatch : public FieldCaptureSmokeParticleBatch
{
public:
    /** @brief Start with no frame header or records, and frame playback on. */
    FieldAnimatedCaptureSmokeParticleBatch()
    {
        frame_header = 0;
        frame_records = 0;
        skip_frame_playback = 0;
    }

    virtual ~FieldAnimatedCaptureSmokeParticleBatch();

    /**
     * @brief Advance the active cells' frame vectors and playback state into an output batch.
     * @param capacity Output budget, counted in steps of the column count.
     * @param output FieldGridOutputRecord records, each cell written at the start of its row.
     * @param preserve_row_vector Nonzero to keep the first secondary element's vector.
     */
    virtual void advance_into_batch(s32 capacity, void* output, s32 preserve_row_vector);

    FieldGridFrameHeader* frame_header;
    FieldGridFrameRecord* frame_records;
    u8 skip_frame_playback;
};

inline FieldAnimatedCaptureSmokeParticleBatch::~FieldAnimatedCaptureSmokeParticleBatch()
{
}

/** Partial FieldAnimatedCaptureSmokeParticleBatch with vtable D_15A800 in main data. */
class FieldCaptureSmokeGrid : public FieldAnimatedCaptureSmokeParticleBatch
{
public:
    virtual ~FieldCaptureSmokeGrid();

    // FieldGrid slot overrides; their bodies are still free functions at the slot addresses.
    virtual void func_slot0c();

    virtual s32 func_slot18(s32 capacity, void* output);

    virtual void* row_at(s32 index);

    virtual void func_slot20();

    virtual void* cell_at(s32 row, s32 column);

    virtual void func_slot28();

    virtual void func_slot2c();

    virtual FieldGridBitset* func_slot30();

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

/** Base of the board game's listed objects: an actor, a kind and a square; vtable D_15A760 in main data. */
class FieldBoardObject : public FieldListObject
{
public:
    /**
     * @brief Allocate through the Lib heap.
     * @param size Allocation size.
     * @return Storage or null.
     */
    static void* operator new(u32 size);

    /** @brief Start with no actor, kind or square. */
    FieldBoardObject()
    {
        actor = 0;
        kind = 0;
        key = 0;
        unk21 = 0;
    }

    virtual ~FieldBoardObject()
    {
    }

    /**
     * @brief Release the object's storage through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);

    u8 unk14[4];
    void* actor;
    u32 kind;
    s8 key;
    u8 unk21;
    u8 unk22[2];
};

/** Shatters a captured piece into its model parts and removes it; vtable D_15A690 in main data. */
class FieldPieceShatter : public FieldBoardObject
{
public:
    /** @brief Start with no anchor, key or timer and the flag clear. */
    FieldPieceShatter()
    {
        parts[0] = 0;
        parts[1] = 0;
        parts[2] = 0;
        parts[3] = 0;
        parts[4] = 0;
        parts_bound = false;
        timer = 0;
    }

    virtual ~FieldPieceShatter();

    /**
     * @brief Once the timer runs out, bind up to five named parts of the actor's model, then on later timeouts send
     *        them flying, queue the actor's fade and removal commands, and release the effect and its parts.
     */
    virtual void update();

    u8 unk24[0xC];
    FieldVec4A burst_centre;
    FieldPieceFragment* parts[5];
    FieldObject* source;
    float timer;
    s8 piece_type;
    u8 step;
    u8 parts_bound : 1;
    u8 unk5e_1_7 : 7;
    u8 unk5f;
};

/** Clash between an attacking and a defending piece; vtable D_15A7E0 in main data. */
class FieldPieceClash : public FieldBoardObject
{
public:
    /** @brief Start with no state. */
    FieldPieceClash()
    {
        step = 0;
        timer = 0;
    }

    virtual ~FieldPieceClash()
    {
    }

    /**
     * @brief Attach the clash to its pieces and note whether the attacker's type beats the defender's.
     * @param node Attacking piece.
     * @param partner Defending piece.
     */
    virtual void link(FieldBoardPiece* node, FieldBoardPiece* partner);

    u8 unk24[0x1C];
    FieldBoardPiece* attacker;
    FieldBoardPiece* defender;
    u32 timer;
    u8 step;
    u8 captures : 1;
    u8 unk4d_1_7 : 7;
    u8 unk4e[2];
};

/** Clash of piece types 2 and 5; vtable D_15A780 in main data. */
class FieldPieceClash2 : public FieldPieceClash
{
public:
    /** @brief Set the effect kind. */
    FieldPieceClash2()
    {
        kind = 0x40014;
    }

    virtual ~FieldPieceClash2();
};

/** Clash of piece types 1 and 4; vtable D_15A7A0 in main data. */
class FieldPieceClash1 : public FieldPieceClash
{
public:
    /** @brief Set the effect kind. */
    FieldPieceClash1()
    {
        kind = 0x40012;
    }

    virtual ~FieldPieceClash1();
};

/** Clash of piece types 0 and 3; vtable D_15A7C0 in main data. */
class FieldPieceClash0 : public FieldPieceClash
{
public:
    /** @brief Set the effect kind. */
    FieldPieceClash0()
    {
        kind = 0x40011;
    }

    virtual ~FieldPieceClash0();
};

/** A square of the game board; vtable D_15AAD0 in main data. */
class FieldBoardSquare : public FieldBoardObject
{
public:
    /** @brief Start with the flags clear, no values and a negative timer. */
    FieldBoardSquare()
    {
        set_flags(0);
        marked = 0;
        unk50 = 0;
        unk54 = 0;
        unk58 = 0;
        unk5c = 0;
        unk60 = -1.0f;
    }

    /**
     * @brief Set the four single-bit flags at offset 0x65 to one value.
     * @param value Value for each flag.
     */
    void set_flags(s32 value)
    {
        unk65_0 = value;
        unk65_3 = value;
        unk65_1 = value;
        unk65_2 = value;
    }

    virtual ~FieldBoardSquare();

    u8 unk24[0xC];
    FieldVec4A position;
    u8 unk40[0x10];
    u32 unk50;
    u32 unk54;
    u32 unk58;
    u32 unk5c;
    float unk60;
    u8 marked;
    u8 unk65_0 : 1;
    u8 unk65_1 : 1;
    u8 unk65_2 : 1;
    u8 unk65_3 : 1;
    u8 unk65_4_7 : 4;
    u8 unk66[0xA];
};

/** A piece on the game board; vtable D_15AAB0 in main data. */
class FieldBoardPiece : public FieldBoardObject
{
public:
    /** @brief Start with no square, opponent or attachment, and every state bit clear. */
    FieldBoardPiece()
    {
        square = 0;
        opponent = 0;
        attachment = 0;
        set_flags(0);
        appear_delay = 0;
    }

    /**
     * @brief Set the piece's six state bits to one value.
     * @param value Value for each flag.
     */
    void set_flags(s32 value)
    {
        clashing = value;
        captured = value;
        moving = value;
        leaving = value;
        appearing = value;
        unk47_7 = value;
    }

    virtual ~FieldBoardPiece();

    /** @brief Release the attachment, then detach the piece and queue it for release. */
    virtual void release();

    /** @brief Run the piece's clash, move, capture, leave and appear steps, then count its timer down. */
    virtual void update();

    FieldBoardSquare* square;
    FieldBoardPiece* opponent;
    FieldListObject* attachment;
    float timer;
    float leave_delay;
    float appear_delay;
    s16 heading_offset;
    s16 next_heading_offset;
    s8 clash_step;
    s8 move_step;
    s8 capture_step;
    s8 leave_step;
    s8 appear_step;
    s8 piece_type;
    s8 next_square;
    u8 clashing : 1;
    u8 counter_clash : 1;
    u8 captured : 1;
    u8 impact_reached : 1;
    u8 moving : 1;
    u8 leaving : 1;
    u8 appearing : 1;
    u8 unk47_7 : 1;
};

#endif
