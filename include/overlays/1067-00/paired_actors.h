#ifndef SO3_OVERLAYS_1067_00_PAIRED_ACTORS_H
#define SO3_OVERLAYS_1067_00_PAIRED_ACTORS_H

#include "types.h"
#include "overlays/1067-00/field_object.h"
#include "overlays/1067-00/arc_effect.h"
#include "overlays/1067-00/named_actor.h"

class FieldPieceFragment;
class FieldBoardPiece;
class FieldCharacterActor;
class FieldVec4B;

/** A 16-byte script-resource record with a signed key and opaque payload. */
typedef struct FieldScriptRecord
{
    s32 key;
    u32 offset;
    u32 packet;
    u8 unk0c[4];
} FieldScriptRecord;

/** 0x40-byte capture smoke particle, a grid element with vtable D_15AB58 in main data. */
class FieldCaptureSmokeParticle : public FieldGridElement
{
public:
    /** @brief Hold the cell for 60 ticks before it starts to fade. */
    FieldCaptureSmokeParticle();

    virtual ~FieldCaptureSmokeParticle();

    u8 unk04[0xC];
    FieldVec4B position;
    FieldVec4B colour;
    float delay;
    float speed;
    float alpha;
    u8 unk3c[4];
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
     * @brief Address a cell.
     * @param index Cell index.
     * @return The cell.
     */
    void* row_at(u32 index);

    /**
     * @brief Address a cell's secondary element.
     * @param row Cell index.
     * @param column Element index, counted from the cell.
     * @return The element.
     */
    void* cell_at(u32 row, u32 column);

    /**
     * @brief Get the live-cell bit set.
     * @return The bit set.
     */
    FieldGridBitset* get_live_cells();

    /**
     * @brief Get the row count.
     * @return Rows allocated.
     */
    s32 get_cell_count();

    /**
     * @brief Get the column count.
     * @return Secondary elements per cell plus one.
     */
    s32 get_columns();

    /**
     * @brief Report the cell features the emitters may fill in.
     * @return The mask 1.
     */
    u32 feature_mask();

    /**
     * @brief Report whether the cells are allocated.
     * @return Nonzero once the cells exist.
     */
    s32 has_storage();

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

    /**
     * @brief Report how far the cells reach past their positions; image models add it to their bounds.
     * @return Always one.
     */
    float bounds_padding();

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

    /**
     * @brief Report the cell features the emitters may fill in.
     * @return The mask 3.
     */
    u32 feature_mask();

    /** @brief Start the next batch at the first row. */
    void reset_cursor();

    /** @brief Do nothing in place of writing the batch's second stream. */
    void skip_second_stream();

    /**
     * @brief Report how far the cells reach past their positions; image models add it to their bounds.
     * @return The padding.
     */
    float bounds_padding();

    /**
     * @brief Report whether the cells changed since the last pass.
     * @return Always one.
     */
    s32 cells_changed();

    /**
     * @brief Report the value handed back with a claimed cell.
     * @return Always zero.
     */
    s32 cell_value();

    /** @brief Do nothing when an image model finishes a draw pass. */
    void finish_pass();

    /**
     * @brief Report how far the cells reach past their positions; image models add it to their bounds.
     * @return Always 100.
     */
    float batch_bounds_padding();

    /**
     * @brief Take a frame header and records without keeping them.
     * @param header Frame header supplied by the caller.
     * @param records Frame records supplied by the caller.
     */
    void ignore_frames(FieldGridFrameHeader* header, FieldGridFrameRecord* records);

    /** @brief Do nothing when the image model clears its image. */
    void on_image_cleared();

    /**
     * @brief Ignore a request to step a secondary row out from its cell.
     * @param cell Cell; unused.
     * @param row First secondary element; unused.
     * @param index Size flag; unused.
     * @param position_step Position step; unused.
     * @param angle_pair Starting angles; unused.
     * @param axis_radii Axis radii; unused.
     * @param angle_step Angle step; unused.
     * @param radius_step Radius step; unused.
     */
    void position_secondary_row(void* cell, FieldGridSubElement* row, s32 index, const FieldVector4* position_step,
                                const FieldVector4* angle_pair, const FieldVector4* axis_radii,
                                const FieldVector4* angle_step, const FieldVector4* radius_step);

    /**
     * @brief Ignore a request to fill a secondary row from its cell.
     * @param cell Cell; unused.
     * @param row First secondary element; unused.
     * @param index Unused.
     * @param source Vector to copy; unused.
     */
    void fill_secondary_row(void* cell, FieldGridSubElement* row, s32 index, const FieldVector4* source);

    /**
     * @brief Ignore a particle size; the bounds padding is fixed.
     * @param value Particle size; unused.
     */
    void set_particle_size(float value);

    /**
     * @brief Ignore a trail colour mode; these cells draw no trails.
     * @param value Trail colour mode; unused.
     */
    void set_trail_color_mode(u8 value);

    /**
     * @brief Report the trail colour mode of a grid without trails.
     * @return Always zero.
     */
    u8 get_trail_color_mode();

    /**
     * @brief Ignore a trail alpha step; these cells draw no trails.
     * @param value Alpha step; unused.
     */
    void set_trail_alpha_step(float value);

    /**
     * @brief Ignore a trail mode; these cells draw no trails.
     * @param value Trail mode; unused.
     */
    void set_trail_mode(u8 value);

    /**
     * @brief Report the trail mode of a grid without trails.
     * @return Always zero.
     */
    u8 get_trail_mode();

    /**
     * @brief Ignore a trail scale; these cells draw no trails.
     * @param value Trail scale; unused.
     */
    void set_trail_scale(float value);

    /**
     * @brief Report the trail scale of a grid without trails.
     * @return Always zero.
     */
    float get_trail_scale();

    /**
     * @brief Ignore a trail spacing; these cells draw no trails.
     * @param value Trail spacing; unused.
     */
    void set_trail_spacing(float value);

    /**
     * @brief Ignore a primary emitter; this grid emits nothing.
     * @param value Emitter; unused.
     */
    void set_primary_emitter(LibParticleEmitter* value);

    /**
     * @brief Report that the grid keeps no primary emitter.
     * @return Always null.
     */
    LibParticleEmitter* get_primary_emitter() const;

    /**
     * @brief Ignore a primary emission count; this grid emits nothing.
     * @param value Entry count; unused.
     */
    void set_primary_emission_count(u8 value);

    /**
     * @brief Ignore primary emission flags; this grid emits nothing.
     * @param value FieldEmissionInputFlags bits; unused.
     */
    void set_primary_emission_flags(u8 value);

    /**
     * @brief Ignore a secondary emitter; this grid emits nothing.
     * @param value Emitter; unused.
     */
    void set_secondary_emitter(LibParticleEmitter* value);

    /**
     * @brief Report that the grid keeps no secondary emitter.
     * @return Always null.
     */
    LibParticleEmitter* get_secondary_emitter() const;

    /**
     * @brief Ignore a secondary emission count; this grid emits nothing.
     * @param value Entry count; unused.
     */
    void set_secondary_emission_count(u8 value);

    /**
     * @brief Ignore a secondary emission interval; this grid emits nothing.
     * @param value Interval in seconds; unused.
     */
    void set_secondary_emission_interval(float value);

    /**
     * @brief Ignore a secondary emission offset scale; this grid emits nothing.
     * @param value Offset scale; unused.
     */
    void set_secondary_emission_scale(float value);

    /**
     * @brief Ignore secondary emission flags; this grid emits nothing.
     * @param value FieldEmissionInputFlags bits; unused.
     */
    void set_secondary_emission_flags(u8 value);

    /**
     * @brief Ignore a light list; this grid keeps none.
     * @param value Light list; unused.
     */
    void set_lights(FieldGridLightList* value);

    /**
     * @brief Report that the grid keeps no light list.
     * @return Always null.
     */
    FieldGridLightList* get_lights();

    /**
     * @brief Ignore a collider list; this grid keeps none.
     * @param value Collider list; unused.
     */
    void set_colliders(FieldGridColliderList* value);

    /**
     * @brief Report that the grid keeps no collider list.
     * @return Always null.
     */
    FieldGridColliderList* get_colliders();

    /**
     * @brief Ignore an emission value; this grid emits nothing.
     * @param value Emission value; unused.
     */
    void set_emission_value(float value);

    /**
     * @brief Report the emission value of a grid that emits nothing.
     * @return Always zero.
     */
    float get_emission_value();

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

    /**
     * @brief Bind the frame header and records, playing the frames unless the header holds a single frame.
     * @param header Frame header to bind.
     * @param records Frame records to bind.
     */
    void bind_frames(FieldGridFrameHeader* header, FieldGridFrameRecord* records);

    FieldGridFrameHeader* frame_header;
    FieldGridFrameRecord* frame_records;
    u8 skip_frame_playback;
};

inline FieldAnimatedCaptureSmokeParticleBatch::~FieldAnimatedCaptureSmokeParticleBatch()
{
}

/** Particle grid of the capture smoke, whose cells rise and fade; vtable D_15A800 in main data. */
class FieldCaptureSmokeGrid : public FieldAnimatedCaptureSmokeParticleBatch
{
public:
    virtual ~FieldCaptureSmokeGrid();

    /**
     * @brief Move the live cells up, copy them into an output batch and grow the vf26/vf27 bounds; once their delay runs
     *        out fade them and retire the transparent ones.
     * @param capacity Output budget, counted in steps of the column count.
     * @param output FieldParticleOutput records.
     * @return Entries used.
     */
    virtual s32 fill_batch(s32 capacity, void* output);

    // TODO: Nothing in this class is named for these slots: its vtable points at bodies shared with other classes or
    // under other names, so they are declared without definitions.
    virtual void update(void* model);

    virtual void* row_at(s32 index);

    virtual s32 func_slot20(s32 index);

    virtual void* cell_at(s32 row, s32 column);

    virtual void after_rebuild();

    virtual bool rebuilds_every_frame();

    virtual void func_slot40();

    virtual void func_slot44();

    virtual float get_particle_size();

    virtual void bind_grid_frame_resource(FieldGridFrameHeader* header, FieldGridFrameRecord* records);

    virtual void clear_grid_frame_resource(s32 skip_playback);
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

    /** @brief Detach the object and add it to the resident release queue. */
    virtual void release();

    /**
     * @brief Read the next object in the board's list.
     * @return The next object, or the list's sentinel.
     */
    FieldBoardObject* get_next()
    {
        return static_cast<FieldBoardObject*>(next);
    }

    /**
     * @brief Release the object's storage through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);

    /** @brief Remove the actor from the field's object manager and forget it. */
    void release_actor();

    u8 unk14[4];
    FieldCharacterActor* actor;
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

#ifdef SO3_FIELD_1070
    /**
     * @brief Copy the shattered model of a piece type in place of the captured piece's actor and start the timer.
     * @param target Actor of the captured piece.
     * @param type Piece type, 0-5.
     * @param position Point the parts fly away from, raised by 50.
     */
    void start(FieldObject* target, s8 type, const FieldVec4B* position);
#endif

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

    /** @brief Count the timer down. */
    virtual void update();

    /**
     * @brief Attach the clash to its pieces and note whether the attacker's type beats the defender's.
     * @param node Attacking piece.
     * @param partner Defending piece.
     */
    virtual void link(FieldBoardPiece* node, FieldBoardPiece* partner);

    u8 unk24[0xC];
    FieldVec4A direction;
    FieldBoardPiece* attacker;
    FieldBoardPiece* defender;
    float timer;
    s8 step;
    u8 captures : 1;
    u8 unk4d_1_7 : 7;
    u8 unk4e[2];
#ifdef SO3_FIELD_1070
    FieldVec4A hit_offset;
#endif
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

    /**
     * @brief Count down the timer; after 90 ticks either place the effects or make two actor copies, and release the
     *        clash unless a script record is missing.
     */
    virtual void update();

    /**
     * @brief Link the attacking and defending pieces, then make the controller's actor copy for them and post its
     *        script event.
     * @param first Attacking piece; its actor places the copy.
     * @param second Defending piece.
     */
    virtual void link(FieldBoardPiece* first, FieldBoardPiece* second);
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

    /**
     * @brief Count down the timer; once the actor copy is ready, wait 80 ticks, then either place the effects
     *        or make a second actor copy, and release the clash.
     */
    virtual void update();

    /**
     * @brief Link the attacking and defending pieces, then make the controller's actor copy for them and post its
     *        script event.
     * @param first Attacking piece; its actor places the copy.
     * @param second Defending piece.
     */
    virtual void link(FieldBoardPiece* first, FieldBoardPiece* second);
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

    /**
     * @brief Count down the timer; once the actor copy is ready, wait 37 ticks, then either place the effects
     *        or make two more actor copies, and release the clash unless a script record is missing.
     */
    virtual void update();

    /**
     * @brief Link the attacking and defending pieces, then make the controller's actor copy for them and post its
     *        script event.
     * @param first Attacking piece; its actor places the copy.
     * @param second Defending piece.
     */
    virtual void link(FieldBoardPiece* first, FieldBoardPiece* second);
};

/** Object a board square owns unless it is shared; only its destructor is known. */
class FieldBoardSquareAttachment
{
public:
    u32 unk00;

    virtual ~FieldBoardSquareAttachment();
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
        attachment = 0;
        display = 0;
        unk58 = 0;
        countdown = 0;
        unk60 = -1.0f;
    }

    /**
     * @brief Set the four single-bit flags at offset 0x65 to one value.
     * @param value Value for each flag.
     */
    void set_flags(s32 value)
    {
        unk65_0 = value;
        shared = value;
        unk65_1 = value;
        unk65_2 = value;
    }

    virtual ~FieldBoardSquare();

    /** @brief Release the display object and the attachment, then detach the square and queue it for release. */
    virtual void release();

    /** @brief Count the delay down; once it has run out, run the handler the square's state picks. */
    virtual void update();

    /** @brief Destroy the display object, then delete the attachment unless it is shared. */
    void release_attachments();

    /**
     * @brief Place the square's actor at the square's position, either at once or by easing its list there.
     * @param keep_height Nonzero to keep the position's height; zero raises it by 25.
     * @param snap Nonzero to move the actor at once.
     */
    void return_actor(s32 keep_height, s32 snap);

    u8 unk24[0xC];
    FieldVec4A position;
    u8 unk40[0x10];
    FieldBoardSquareAttachment* attachment;
    LibListObject* display;
    u32 unk58;
    float countdown;
    float unk60;
    s8 marked;
    u8 unk65_0 : 1;
    u8 unk65_1 : 1;
    u8 unk65_2 : 1;
    u8 shared : 1;
    u8 unk65_4_7 : 4;
    u8 unk66[0xA];
};

/** What a board piece is doing; several steps can run at once. */
struct FieldBoardPieceState
{
    u8 clashing : 1;
    u8 counter_clash : 1;
    u8 captured : 1;
    u8 impact_reached : 1;
    u8 moving : 1;
    u8 leaving : 1;
    u8 appearing : 1;
    u8 unk7 : 1;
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
        state.clashing = value;
        state.captured = value;
        state.moving = value;
        state.leaving = value;
        state.appearing = value;
        state.unk7 = value;
    }

    virtual ~FieldBoardPiece();

    /**
     * @brief Start the piece appearing: hide its actor, wait 10 ticks, and turn its square's actor to the square's
     *        heading.
     */
    void start_appearing();

    /**
     * @brief Remove the piece at once if it is captured or the removal is forced, otherwise start it leaving.
     * @param force Nonzero to remove the piece at once even when it isn't captured.
     * @param duration Delay before a leaving piece starts to fade.
     */
    void remove(s32 force, float duration);

    /**
     * @brief Start the piece moving to another square.
     * @param to_square Square to move to.
     * @param to_heading Heading offset to turn to, or -1 to keep the current one.
     * @param time Timer to start the move with.
     */
    void start_move(u8 to_square, s16 to_heading, float time);

    /**
     * @brief Capture the piece unless it already is: place the capture effect, post its script records and shatter it.
     * @param orientation Orientation for the effects.
     * @param position Position for the effects.
     */
    void capture(const FieldVec4A* orientation, const FieldVec4B* position);

    /**
     * @brief Start the piece clashing with an opponent, unless it is captured or already clashing.
     * @param other Opposing piece.
     * @param counter Nonzero when this piece answers the other's clash.
     * @param time Timer to start the clash with.
     */
    void start_clash(FieldBoardPiece* other, s32 counter, float time);

#ifdef SO3_FIELD_1070
    /** @brief Make a marker copy above the piece's square and post the marker's script record. */
    void spawn_marker();
#endif

    /** @brief Release the attachment, then detach the piece and queue it for release. */
    virtual void release();

    /** @brief Run the piece's clash, move, capture, leave and appear steps, then count its timer down. */
    virtual void update();

    FieldBoardSquare* square;
    FieldBoardPiece* opponent;
    FieldListObject* attachment;
    float timer;
    // The older Field build (1070-00) has no leave delay.
#ifndef SO3_FIELD_1070
    float leave_delay;
#endif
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
    FieldBoardPieceState state;
};

/** Named actor for one model part of a shattered board piece; vtable D_15A6B0 in main data. */
class FieldPieceFragment : public FieldNamedActorBase
{
public:
    /** @brief Set type bit 0x8000. */
    FieldPieceFragment()
    {
        type_flags |= FIELD_TYPE_PIECE_FRAGMENT;
    }

    virtual ~FieldPieceFragment();

    /**
     * @brief Allocate through the Lib heap.
     * @param size Allocation size.
     * @return Storage or null.
     */
    static void* operator new(u32 size);

    /**
     * @brief Find the shape whose name matches the fragment's name; FieldNamedActorBase::find_name_record out of line.
     * @param group_ptr Pointer to the shape tree.
     * @return Matching shape, or null when none matches.
     */
    FieldShapeDescriptor* find_named_record(FieldShapeAttributes** group_ptr);

    LibMatrix44Value relative_matrix;
    FieldActor* owner_object;
    LibTransform* bound_transform;
};

#endif
