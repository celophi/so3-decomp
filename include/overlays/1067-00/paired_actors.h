#ifndef SO3_OVERLAYS_1067_00_PAIRED_ACTORS_H
#define SO3_OVERLAYS_1067_00_PAIRED_ACTORS_H

#include "types.h"
#include "overlays/1067-00/field_object.h"
#include "overlays/1067-00/warp_effect.h"
#include "overlays/1067-00/named_actor.h"

class FieldPieceFragment;
class FieldBoardPiece;
class FieldCharacterActor;
class FieldVec4B;

/** A 16-byte script-resource record with a signed key and opaque payload. */
struct FieldScriptRecord
{
    s32 key;
    u32 offset;
    u32 packet;
    u8 unk0c[4];
};

/** One puff of FieldCaptureSmokeParticles. */
class FieldCaptureSmokeParticle : public LibParticleCell
{
public:
    /** @brief Hold the cell for 60 ticks before it starts to fade. */
    FieldCaptureSmokeParticle()
    {
        delay = 60.0f;
    }

    virtual ~FieldCaptureSmokeParticle()
    {
    }

    float delay;
    float speed;
    float alpha;
    u8 unk3c[4];
};

/** Smoke of a captured piece, which rises and fades. */
class FieldCaptureSmokeParticles : public FieldSpriteEffectGrid<FieldCaptureSmokeParticle>
{
public:
    virtual ~FieldCaptureSmokeParticles();

    /** @brief Start over at the first cell. */
    virtual void begin_pass(LibTransform* model)
    {
        cursor = 0;
    }

    /** @brief Do nothing: these particles have no trails. */
    virtual void advance_trails(s32 capacity, void* vertices, bool write_size)
    {
    }

    /** @brief Tell that the particles have to be drawn again every frame. */
    virtual bool rebuilds_every_frame()
    {
        return true;
    }

    /** @brief Tell which features the cells have. */
    virtual u32 feature_mask()
    {
        return LIB_CELL_POSITION | LIB_CELL_MOTION;
    }

    /** @brief Get how far the particles reach past their positions. */
    virtual float get_particle_size()
    {
        return FIELD_PARTICLE_BOUNDS_PADDING;
    }

    /** @brief Move the next live particles on and write them. */
    virtual s32 fill_batch(s32 capacity, void* vertices);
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
