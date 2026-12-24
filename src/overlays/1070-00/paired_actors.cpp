#include "include_asm.h"
#include "overlays/1070-00/text_002D55D0.h"
#include "overlays/lib/quaternion_track.h"
#include "overlays/lib/vector.h"
#include "overlays/1070-00/text_001E2B40.h"
#include "overlays/1067-00/paired_actors.h"
#include "overlays/1067-00/enemy_actor.h"
#include "overlays/1067-00/named_actor.h"
#include "overlays/1067-00/glow_effects.h"
#include "main/resident_data.h"
#include "vu0.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/heap_probe.h"
#include "main/utility.h"
#include "overlays/1067-00/field_class_154E20_inlines.h"
#include "overlays/1067-00/named_actor_inlines.h"
#include "overlays/lib/grid_frame_vu0.h"
#include "ee.h"
#include "sdk/main/libc_guess_0013C948.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/1067-00/curve_tracks.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/lib/tracks.h"
#include "clamp.h"
#include "overlays/1067-00/fountain_effect.h"
#include "overlays/1067-00/particle_effects.h"
#include "overlays/lib/camera_context.h"
#include "overlays/1067-00/segment_clamp_vu0.h"
#include "overlays/1067-00/field_random.h"
#include "overlays/1067-00/hit_effects.h"
#include "overlays/1067-00/target_shapes.h"
#include "sdk/main/libc_guess_0013CD50.h"
#include "sdk/main/libc_0013C6D0.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/matrix_vu0.h"
#include "overlays/1067-00/field_sounds_inlines.h"
#include "overlays/1067-00/grid_effect.h"
#include "overlays/1067-00/script_message_window.h"
#include "overlays/1067-00/script_party_commands.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/lib/renderer.h"
#include "overlays/1067-00/field_message_windows.h"
#include "overlays/1067-00/list_window.h"
#include "overlays/1067-00/vector_curve.h"
#include "overlays/1070-00/debug_build.h"

/** Board square record: its position and heading in degrees; kind 1 starts a corner/corner/size grid triple. */
struct FieldBoardSquareRecord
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


/** Board game controller: the squares and pieces are its listed nodes; vtable D_15AAF0 in main data. */
class FieldBoardGame : public FieldController, public FieldUpdateList
{
public:
    /** @brief Free the two arrays and the owned container, then release the listed objects. */
    virtual ~FieldBoardGame();

    /**
     * @brief Report this controller's default list kind.
     * @return Always 4.
     */
    virtual s32 get_default_list_kind();

    /** @brief Run the setup steps and the turn states, then update the listed nodes. */
    virtual void update();

    /**
     * @brief Create a copy of an actor, allocated from the field heap when the list asks for it, and add it to the
     *        update list.
     * @param source Actor to copy.
     * @param value Object ID for the copy.
     * @return The copy.
     */
    FieldCharacterActor* copy_actor(FieldAnimatedActor* source, s32 value);

    /**
     * @brief Get the list's sentinel as a board object.
     * @return List head; iteration over the squares and pieces ends when it comes back to it.
     */
    FieldBoardObject* board_head()
    {
        return static_cast<FieldBoardObject*>(list_head());
    }

    /**
     * @brief Find the first square with a key.
     * @param key Square key.
     * @return The square, or null when none matches.
     */
    FieldBoardSquare* find_square(s8 key);

    /**
     * @brief Find the first piece on a square.
     * @param key Square key.
     * @return The piece, or null when none matches.
     */
    FieldBoardPiece* find_piece(s8 key);

    /** @brief Mark every square and clear the piece count. */
    void mark_squares();

    /** @brief Remove every captured piece at once and start the others leaving. */
    void remove_pieces();

    /**
     * @brief Remove the piece on a square at once if it is captured or the removal is forced, otherwise start it
     *        leaving.
     * @param key Square key.
     * @param force Nonzero to remove the piece at once even when it isn't captured.
     * @param duration Delay before a leaving piece starts to fade.
     */
    void remove_piece(s8 key, s32 force, float duration);

    /**
     * @brief Add the pieces of each of the six piece types on their squares.
     * @param type_counts Number of pieces of each type.
     * @param squares Square keys of all the pieces, type by type.
     * @param turned Nonzero to turn the pieces round.
     */
    void add_pieces(const s8* type_counts, const s8* squares, s32 turned);

    /**
     * @brief Add a piece of a type on a square: copy the type's template with the next object ID above every listed
     *        actor's, park it off the board beside the square, and stand a new piece on the square.
     * @param type Piece type, 0-5.
     * @param square Square key.
     * @param turned Nonzero to turn the piece round.
     */
    void add_piece(s8 type, s8 square, s32 turned);

    /**
     * @brief Keep the piece counts and a copy of their squares for the next update to place, and mark them pending.
     * @param type_counts Number of pieces of each of the six types.
     * @param squares Square keys of all the pieces, type by type.
     * @param turned Nonzero to turn the pieces round.
     */
    void queue_pieces(const s8* type_counts, const s8* squares, s32 turned);

    /**
     * @brief Keep the square mask, then rebuild the square records: copy the single records and expand each grid
     *        triple (two corners and a column/row count) into cells with alternating flags.
     * @param records Source records, ended by one whose x is the largest float.
     * @param mask Optional per-square enable bytes for the setup.
     */
    void build_squares(FieldBoardSquareRecord* records, s8** mask);

    FieldAnimatedActor* templates[0x1A];
    FieldBoardSquareRecord* square_records;
    LibContainer* hud;
    u32 next_copy_id;
    s8* pending_keys;
    float square_width;
    float square_depth;
    float turn_delay;
    float setup_delay;
    s8 pending_counts[6];
    s8 piece_count;
    s8 columns;
    s8 rows;
    s8 setup_step;
    s8 turn_step;
    s8 unk12B;
    u8 pieces_pending : 1;
    u8 pending_turned : 1;
    u8 unk12c_2 : 1;
    u8 use_resident_heap : 1;
    u8 unk12c_4_7 : 4;
    u8 unk12d[3];
    s8** square_mask;
    u8 unk134[5];
    s8 square_count;
    s8 unk13A;
    s8 turn_count;
    u8 playing : 1;
    u8 board_ready : 1;
    u8 unk13c_2_7 : 6;
};




extern const char D_3362A0[];

/** Kind bits of the board's squares and pieces; a piece's kind also holds one type bit. */
enum FieldBoardKind
{
    BOARD_KIND_TYPE0 = 0x1,
    BOARD_KIND_TYPE1 = 0x2,
    BOARD_KIND_TYPE2 = 0x4,
    BOARD_KIND_SECOND = 0x100,
    BOARD_KIND_SQUARE = 0x10000,
    BOARD_KIND_PIECE = 0x20000
};

/** Partial callback interface with a method at offset 0x58. */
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

extern float D_001B66B4;

extern void* D_001B6620;

void func_121E80(void* owner, void* object);

/** @brief Destroy the object. */
FieldPieceShatter::~FieldPieceShatter()
{
}

/**
 * @brief Initialize the receiver, then pass it to the shared owner.
 * @param object Receiver to initialize and process.
 */
void func_002DCB80(void* object)
{
    func_4D7EB0(object);
    func_121E80(D_001B6620, object);
}

s32 bind_piece_fragment(FieldPieceFragment* object, FieldActor* current, LibTransform* transform, const char* name, float first, float duration, u32 mask);

/** Object IDs of the board's actor copies (from 1000) and of its effect copies (2000-3000, wrapping). */
enum
{
    BOARD_ID_FIRST = 1000,
    COPY_ID_FIRST = 2000,
    COPY_ID_LAST = 3000
};

/**
 * @brief Take the controller's next object ID for an actor copy.
 * @param controller Controller handing out the IDs.
 * @return The ID.
 */
static inline s32 next_copy_id(FieldBoardGame* controller)
{
    s32 id = controller->next_copy_id++;

    if (controller->next_copy_id > COPY_ID_LAST)
    {
        controller->next_copy_id = COPY_ID_FIRST;
    }

    return id;
}

extern const char g_fragment_part_name[];

/**
 * @brief Once the timer runs out, bind up to five named parts of the actor's model, then on later timeouts send them
 *        flying, queue the actor's fade and removal commands, and release the effect and its parts.
 */
void FieldPieceShatter::update()
{
    if (!actor)
    {
        return;
    }

    if (!(timer <= 0.0f))
    {
        timer -= g_frame_ticks;
    }

    if (!parts_bound)
    {
        if (timer <= 0.0f && static_cast<FieldShapedObject*>(source)->shape_channel)
        {
            FieldBoardGame* controller = static_cast<FieldBoardGame*>(owner);
            LibEntryManager* entries = actor->scene;
            char name[0x11];
            memset(name, 0, sizeof(name));
            strcpy(name, g_fragment_part_name);
            s32 count = 0;

            for (s8 digit = '1'; digit < '6' && count < 5; digit++)
            {
                name[7] = digit;
                LibTransform* transform = static_cast<LibTransform*>(lib_find_named_entry(entries, name));

                if (!transform)
                {
                    continue;
                }

                FieldPieceFragment* part = new FieldPieceFragment;

                if (!part)
                {
                    continue;
                }

                u32 value = next_copy_id(controller);

                part->object_id = value;

                if (bind_piece_fragment(part, actor, transform, name, 0.9f, 180.0f, 0))
                {
                    parts[count++] = part;
                    create_singleton_effects();
                    g_field_context_ref->context->object_manager->append_node(part, LibUpdateList::DEFAULT_NODE_KIND);

                    if (digit == '1')
                    {
                        part->held = 1;
                    }
                    else
                    {
                        part->set_asleep(0);
                        part->held = 0;
                    }
                }
                else
                {
                    delete part;
                }
            }

            parts_bound = 1;
            step = 0;
            timer = 6.0f;
        }

        return;
    }

    switch ((s8)step)
    {
    case 0:
        if (timer <= 0.0f)
        {
            for (s32 i = 0; i < 5; i++)
            {
                FieldPieceFragment* part = parts[i];

                if (part && part->name[7] != '1')
                {
                    FieldVec4A normal;
                    FieldVec4A direction = part->position;
                    direction.x -= burst_centre.x;
                    direction.y -= burst_centre.y;
                    direction.z -= burst_centre.z;
                    normal = direction;
                    normal.w = 1.0f;
                    lib_normalize4(&normal.x);
                    add_scaled_direction(part, &normal, resident_random_range(20000, 30000));
                }
            }

            step = 1;
            timer = 90.0f;
        }

        break;
    case 1:
        if (timer <= 0.0f)
        {
            actor->commands.append_node(new FieldAlphaFadeCommand(0.0f, 2, 60.0f), -1);
            actor->commands.append_node(new FieldWaitAlphaFadeCommand, -1);
            step = 2;
            timer = 60.0f;
        }

        break;
    case 2:
        if (timer <= 0.0f)
        {
            lib_object_detach_owner(this);
            release();
            actor->commands.append_node(new FieldRemoveActorCommand, -1);
            FieldObjectManager* list = g_field_context_ref->context->object_manager;

            for (s32 i = 0; i < 5; i++)
            {
                if (parts[i])
                {
                    field_detach_and_release(list, parts[i]);
                    parts[i] = 0;
                }
            }
        }

        break;
    }
}

/** @brief Destroy the actor. */
FieldPieceFragment::~FieldPieceFragment()
{
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/paired_actors", func_002DD220);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/paired_actors", func_002DD3F0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/paired_actors", func_002DD8D0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/paired_actors", func_002DDB60);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/paired_actors", func_002DDC00);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/paired_actors", func_002DDC90);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/paired_actors", func_002DDF90);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/paired_actors", func_002DE220);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/paired_actors", func_002DE6B0);

extern s8 g_piece_beaten_types[];

/**
 * @brief Attach the effect to a node and its partner.
 * @param node Node the effect starts from.
 * @param partner The node's partner.
 */
void FieldPieceClash::link(FieldBoardPiece* node, FieldBoardPiece* partner)
{
    attacker = node;
    defender = partner;

    if (defender->piece_type == g_piece_beaten_types[attacker->piece_type * 16])
    {
        captures = 1;
    }
    else
    {
        captures = 0;
    }
}

/**
 * @brief Raise a cell and count down its delay; once the delay runs out, fade it.
 * @param cell Cell to step.
 * @return False once the cell has faded out.
 */
static inline bool capture_smoke_cell_rise(FieldCaptureSmokeParticle* cell)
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
s32 FieldCaptureSmokeGrid::fill_batch(s32 capacity, void* output)
{
    FieldParticleOutput* record = static_cast<FieldParticleOutput*>(output);
    s32 processed = 0;

    while (processed < capacity && cursor < cell_count)
    {
        if (!live_cells->test(cursor))
        {
            cursor++;
            continue;
        }

        FieldCaptureSmokeParticle* cell = reinterpret_cast<FieldCaptureSmokeParticle*>(cells + cursor * 64);
        bool alive = capture_smoke_cell_rise(cell);
        record->position.set(cell->position);
        record->colour.set(cell->colour);
        vu0_load_vf1(&record->position);
        vu0_extend_bounds_vf1();

        if (!alive)
        {
            live_cells->reset(cursor);
        }

        processed += columns;
        record += columns;
        cursor++;
    }

    return processed;
}

/** Grey smoke puffed around a captured board piece for 60 ticks; vtable D_15AA70 in main data. */
class FieldCaptureSmokeEffect : public FieldParticleEffect
{
public:
    /** @brief Start with a full 60-tick timer, no row and key 0x12. */
    FieldCaptureSmokeEffect()
    {
        remaining_ticks = 60.0f;
        particle_grid = 0;
        key = 0x12;
    }

    /** @brief Destroy the object. */
    virtual ~FieldCaptureSmokeEffect();

    /**
     * @brief Set the linked model to blended primitive kind 0 with fog off and a bounding sphere of radius 60000.
     * @param target Linked model.
     */
    virtual void setup_model(LibImageModel* target);

    /** @brief Start the effect once, then count its time down and add grid cells until it runs out. */
    virtual void update();

    /** @brief Place three grey cells at random spots around the anchor's transformed position. */
    virtual void emit_step();

    /** @brief Create the grid for this object. */
    virtual void create_grid();

    u8 unk28[8];
    FieldVec4A offset;
    LibTransformOwner* anchor;
    float remaining_ticks;
    u8 unk48[8];
};

/** @brief Place three grey cells at random spots around the anchor's transformed position. */
void FieldCaptureSmokeEffect::emit_step()
{
    if (anchor != 0)
    {
        LibCommonGridCell* cell = 0;
        FieldVec4A origin = offset;
        lib_transform_vector(anchor->get_transform_matrix(), &origin, &origin);

        for (s32 i = 0; i < 3; i++)
        {
            FieldVec4A position = origin;
            position.x += resident_random_range(-20, 20);
            position.z += resident_random_range(-20, 20);
            cell = 0;
            s32 value = 0;

            if (image_model->claim_cell(reinterpret_cast<LibVector4*>(&position), &cell, &value) != -1)
            {
                float shade = resident_random_range(64, 255);
                reinterpret_cast<FieldCaptureSmokeParticle*>(cell)->colour = FieldVec4A(shade, shade, shade, 128.0f);
                float speed = 0.01f * resident_random_range(100, 200);
                FieldCaptureSmokeParticle* smoke = reinterpret_cast<FieldCaptureSmokeParticle*>(cell);
                smoke->speed = speed;
                smoke->alpha = 128.0f;
            }
        }
    }
}

/** @brief Start the effect once, then count its time down and add grid cells until it runs out. */
void FieldCaptureSmokeEffect::update()
{
    if (!model_created)
    {
        create_model();
        model_created = 1;
    }
    else
    {
        remaining_ticks -= g_frame_ticks;

        if (remaining_ticks < 0.0f)
        {
            if (!has_set_bits())
            {
                release();
            }
        }
        else
        {
            emit_step();
        }
    }
}

/**
 * @brief Set the linked model to blended primitive kind 0 with fog off and a bounding sphere of radius 60000.
 * @param target Linked model.
 */
void FieldCaptureSmokeEffect::setup_model(LibImageModel* target)
{
    target->set_primitive(0, 0, 1, 0.5f);
    target->set_fog_enabled(0);
    target->pauses_when_culled = 0;
    target->culled_grace_time = 0.0f;
    target->blend_bucket = 1;
    target->bounds_padding = 1.0f;
    FieldVec4B sphere(0.0f, 0.0f, 0.0f, 60000.0f);
    reinterpret_cast<FieldVec4B&>(target->bounding_sphere) = sphere;
}

/**
 * @brief Read a record's heading plus an offset, in radians from -pi.
 * @param controller Controller holding the records.
 * @param key Record index.
 * @param offset Offset in degrees.
 * @param position Optional output for the record's position.
 * @return The heading.
 */
static inline float record_heading(FieldBoardGame* controller, const s8& key, s16 offset, FieldVec4A* position = 0)
{
    float angle = offset;
    FieldBoardSquareRecord* record = &controller->square_records[key];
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
 * @brief Start a piece appearing: hide its actor, wait 10 ticks, and turn its square's actor to the square's
 *        heading.
 */
void FieldBoardPiece::start_appearing()
{
    appear_delay = 10.0f;
    FieldVec4B color = reinterpret_cast<FieldVec4B&>(actor->color);
    color.w = 0.0f;
    reinterpret_cast<FieldVec4B&>(actor->color) = color;
    actor->apply_blend_mode(reinterpret_cast<void*>(2));
    state.appearing = 1;
    appear_step = 0;

    if (square != 0)
    {
        float heading = record_heading(static_cast<FieldBoardGame*>(owner), key, heading_offset);
        update_heading(square->actor, heading, 0.0f);
    }
}

/**
 * @brief Remove a piece at once if it is captured or the removal is forced, otherwise start it leaving.
 * @param force Nonzero to remove the piece at once even when it isn't captured.
 * @param duration Delay before a leaving piece starts to fade.
 */
void FieldBoardPiece::remove(s32 force, float duration)
{
    if (state.captured || force)
    {
        if (square != 0)
        {
            square->return_actor(1, 1);
        }

        if (actor != 0)
        {
            field_detach_and_release(g_field_context_ref->context->object_manager, actor);
            actor = 0;
        }

        release();
    }
    else
    {
        state.leaving = 1;
        leave_step = 0;
    }
}

/**
 * @brief Start the piece moving to another square.
 * @param to_square Square to move to.
 * @param to_heading Heading offset to turn to, or -1 to keep the current one.
 * @param time Timer to start the move with.
 */
void FieldBoardPiece::start_move(u8 to_square, s16 to_heading, float time)
{
    state.moving = 1;

    if (to_heading != -1)
    {
        next_heading_offset = to_heading;
    }
    else
    {
        next_heading_offset = heading_offset;
    }

    next_square = to_square;
    move_step = 0;
    timer = time;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/paired_actors", func_002DF000);

/**
 * @brief Start the piece clashing with an opponent, unless it is captured or already clashing.
 * @param other Opposing piece.
 * @param counter Nonzero when this piece answers the other's clash.
 * @param time Timer to start the clash with.
 */
void FieldBoardPiece::start_clash(FieldBoardPiece* other, s32 counter, float time)
{
    if (state.captured || state.clashing)
    {
        return;
    }

    state.clashing = 1;
    state.counter_clash = counter;
    clash_step = 0;
    opponent = other;
    timer = time;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/paired_actors", func_002DF440);

/** @brief Release the attachment, then detach the piece and queue it for release. */
void FieldBoardPiece::release()
{
    if (attachment != 0)
    {
        attachment->release();
        attachment = 0;
    }

    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/paired_actors", func_002DF6B0);

/**
 * @brief Destroy the square's display object, then delete its attachment unless it is shared.
 * @param square Square to clear.
 */
static inline void release_square_attachments(FieldBoardSquare* square)
{
    if (square->display)
    {
        square->display->destroy();
        square->display = 0;
    }

    if (!square->shared && square->attachment)
    {
        delete square->attachment;
        square->attachment = 0;
    }

    square->attachment = 0;
}

/** @brief Destroy the display object, then delete the attachment unless it is shared. */
void FieldBoardSquare::release_attachments()
{
    release_square_attachments(this);
}

/** @brief Release the display object and the attachment, then detach the square and queue it for release. */
void FieldBoardSquare::release()
{
    release_square_attachments(this);
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

/**
 * @brief Append a keyed node holding three vectors to the list, taking the vectors by reference.
 * @param list List to append to.
 * @param position First vector.
 * @param second Second vector.
 * @param third Third vector.
 * @param key Node key.
 */
static inline void append_key(FieldMotionTrack* list, const FieldVec4A& position, const FieldVec4A& second,
                              const FieldVec4A& third, float key)
{
    list->append(&position, &second, &third, key);
}

/**
 * @brief Place the square's actor at the square's position, either at once or by easing its list there.
 * @param keep_height Nonzero to keep the position's height; zero raises it by 25.
 * @param snap Nonzero to move the actor at once.
 */
void FieldBoardSquare::return_actor(s32 keep_height, s32 snap)
{
    FieldActorMotionTrack* list = static_cast<FieldActorMotionTrack*>(actor->motion_track);

    if (list)
    {
        list->clear();
    }

    if (snap)
    {
        FieldVec4A position = this->position;

        if (!keep_height)
        {
            position.y += 25.0f;
        }

        actor->set_position(&position);
        return;
    }

    FieldVec4A position = actor->position;
    append_key(list, position, FieldVec4A(1.0f), FieldVec4A(1.0f), 0.25f);
    position = this->position;

    if (!keep_height)
    {
        position.y += 25.0f;
    }

    append_key(list, position, FieldVec4A(1.0f), FieldVec4A(1.0f), 0.25f);
    list->rebuild(&actor->position.x, 0);
    list->move_speed = 0.5f;
    actor->set_motion_state(1, 0.0f);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/paired_actors", update__16FieldBoardSquareFv);

/** @brief Remove the actor from the field's object manager and forget it. */
void FieldBoardObject::release_actor()
{
    if (actor != 0)
    {
        field_detach_and_release(g_field_context_ref->context->object_manager, actor);
        actor = 0;
    }
}

/**
 * @brief Find the first square with a key.
 * @param list Board game whose list is searched.
 * @param key Square key.
 * @return The square, or null.
 */
static inline FieldBoardSquare* find_board_square(FieldBoardGame* list, s8 key)
{
    FieldBoardObject* node = list->board_head();

    for (;;)
    {
        node = node->get_next();

        if (list->board_head() == node)
        {
            break;
        }

        if ((node->kind & BOARD_KIND_SQUARE) && key == node->key)
        {
            return static_cast<FieldBoardSquare*>(node);
        }
    }

    return 0;
}

/**
 * @brief Find the first square with a key.
 * @param key Square key.
 * @return The square, or null when none matches.
 */
FieldBoardSquare* FieldBoardGame::find_square(s8 key)
{
    return find_board_square(this, key);
}

/**
 * @brief Find the first piece on a square.
 * @param object Board game whose list is searched.
 * @param key Square key.
 * @return The piece, or null.
 */
static inline FieldBoardPiece* find_board_piece(FieldBoardGame* object, s8 key)
{
    FieldBoardObject* node = object->board_head();

    for (;;)
    {
        node = node->get_next();

        if (object->board_head() == node)
        {
            break;
        }

        if ((node->kind & BOARD_KIND_PIECE) && key == node->key)
        {
            return static_cast<FieldBoardPiece*>(node);
        }
    }

    return 0;
}

/**
 * @brief Find the first piece on a square.
 * @param key Square key.
 * @return The piece, or null when none matches.
 */
FieldBoardPiece* FieldBoardGame::find_piece(s8 key)
{
    return find_board_piece(this, key);
}

/** @brief Mark every square and clear the piece count. */
void FieldBoardGame::mark_squares()
{
    FieldBoardObject* node = board_head();

    for (;;)
    {
        node = node->get_next();

        if (board_head() == node)
        {
            break;
        }

        if (node->kind & BOARD_KIND_SQUARE)
        {
            static_cast<FieldBoardSquare*>(node)->marked = 1;
        }
    }

    piece_count = 0;
}

/**
 * @brief Remove every captured piece at once and start the others leaving.
 */
void FieldBoardGame::remove_pieces()
{
    FieldBoardObject* node = board_head();

    for (;;)
    {
        node = node->get_next();

        if (board_head() == node)
        {
            break;
        }

        if (!(node->kind & BOARD_KIND_PIECE))
        {
            continue;
        }

        FieldBoardPiece* piece = static_cast<FieldBoardPiece*>(node);
        FieldBoardPieceState* state = &piece->state;

        if (state->captured)
        {
            if (piece->square != 0)
            {
                piece->square->return_actor(1, 1);
            }

            // TODO: Both pointers are held across the calls here; written as plain member accesses (or through a
            // reference helper) the loop keeps one register fewer.
            FieldCharacterActor** held = &piece->actor;

            if (*held != 0)
            {
                field_detach_and_release(g_field_context_ref->context->object_manager, *held);
                *held = 0;
            }

            piece->release();
        }
        else
        {
            state->leaving = 1;
            piece->leave_step = 0;
        }
    }

    piece_count = 0;
}

/**
 * @brief Remove the piece on a square at once if it is captured or the removal is forced, otherwise start it leaving.
 * @param key Square key.
 * @param force Nonzero to remove the piece at once even when it isn't captured.
 * @param duration Delay before a leaving piece starts to fade.
 */
void FieldBoardGame::remove_piece(s8 key, s32 force, float duration)
{
    FieldBoardPiece* node = find_board_piece(this, key);

    if (node == 0)
    {
        return;
    }

    piece_count--;

    if (node->state.captured || force)
    {
        if (node->square != 0)
        {
            node->square->return_actor(1, 1);
        }

        if (node->actor != 0)
        {
            field_detach_and_release(g_field_context_ref->context->object_manager, node->actor);
            node->actor = 0;
        }

        node->release();
    }
    else
    {
        node->state.leaving = 1;
        node->leave_step = 0;
    }
}

/**
 * @brief Add the pieces of each of the six piece types on their squares.
 * @param type_counts Number of pieces of each type.
 * @param squares Square keys of all the pieces, type by type.
 * @param turned Nonzero to turn the pieces round.
 */
void FieldBoardGame::add_pieces(const s8* type_counts, const s8* squares, s32 turned)
{
    s32 k = 0;

    for (s32 type = 0; type < 6; type++)
    {
        for (s32 j = 0; j < type_counts[type]; j++)
        {
            add_piece(type, squares[k], turned);
            k++;
        }
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/paired_actors", func_002E1250);

/**
 * @brief Keep the piece counts and a copy of their squares for the next update to place, and mark them pending.
 * @param type_counts Number of pieces of each of the six types.
 * @param squares Square keys of all the pieces, type by type.
 * @param turned Nonzero to turn the pieces round.
 */
void FieldBoardGame::queue_pieces(const s8* type_counts, const s8* squares, s32 turned)
{
    pending_turned = turned;
    memcpy(pending_counts, type_counts, 6);
    piece_count = 0;

    for (s32 i = 0; i < 6; i++)
    {
        piece_count += pending_counts[i];
    }

    pending_keys = new (465, D_3362A0) s8[piece_count];
    memcpy(pending_keys, squares, piece_count);
    pieces_pending = 1;
}

/**
 * @brief Keep the square mask, then rebuild the square records: copy the single records and expand each grid triple (two
 *        corners and a column/row count) into cells with alternating flags.
 * @param records Source records, ended by one whose x is the largest float.
 * @param mask Optional per-square enable bytes for the setup.
 */
void FieldBoardGame::build_squares(FieldBoardSquareRecord* records, s8** mask)
{
    square_mask = mask;
    s8 light = 0;
    s8 dark = 0;
    FieldBoardSquareRecord* first = records;

    while (records->x != 3.4028235e38f)
    {
        switch (records->kind)
        {
        case 0:
            if (records->flag0)
            {
                dark++;
            }
            else
            {
                light++;
            }

            records++;
            break;
        case 1:
        {
            records += 2;
            s8 count = (u32)(records->x * records->z);
            light += count / 2;
            dark += count / 2;

            if (count & 1)
            {
                if (records->flag0)
                {
                    dark++;
                }
                else
                {
                    light++;
                }
            }

            records++;
            break;
        }
        }
    }

    square_count = light + dark;
    s32 total = square_count;
    void* heap = resident_exchange_allocation_heap(g_field_context_ref->context->field_heap);
    this->square_records = new (395, D_3362A0) FieldBoardSquareRecord[total];
    resident_exchange_allocation_heap(heap);
    FieldBoardSquareRecord* cell = this->square_records;

    if (cell)
    {
        records = first;

        while (records->x != 3.4028235e38f)
        {
            switch (records->kind)
            {
            case 0:
                memcpy(cell, records, sizeof(FieldBoardSquareRecord));
                cell++;
                records++;
                break;
            case 1:
            {
                float step_x = (records[1].x - records[0].x) / records[2].x;
                square_width = step_x;
                square_width = ee_abs(step_x);
                float step_z = (records[1].z - records[0].z) / records[2].z;
                square_depth = step_z;
                square_depth = ee_abs(square_depth);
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

                this->columns = columns;
                this->rows = rows;
                records += 3;
                break;
            }
            }
        }
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/paired_actors", func_002E1C10);

/** @brief Destroy the object. */
FieldPieceClash2::~FieldPieceClash2()
{
}

/** @brief Destroy the object. */
FieldPieceClash1::~FieldPieceClash1()
{
}

/** @brief Destroy the object. */
FieldPieceClash0::~FieldPieceClash0()
{
}

void func_002E2DB0(FieldFloatState4C* object)
{
    if (object->unk48 <= 0.0f)
    {
        return;
    }

    object->unk48 -= D_001B66B4;
}

/** @brief Destroy the object. */
FieldCaptureSmokeGrid::~FieldCaptureSmokeGrid()
{
}

/**
 * @brief Report the cell features the emitters may fill in.
 * @return The mask 3.
 */
u32 FieldCaptureSmokeParticleBatch::feature_mask()
{
    return 3;
}

/** @brief Start the next batch at the first row. */
void FieldCaptureSmokeParticleBatch::reset_cursor()
{
    cursor = 0;
}

/** @brief Do nothing in place of writing the batch's second stream. */
void FieldCaptureSmokeParticleBatch::skip_second_stream()
{
}

/**
 * @brief Report how far the cells reach past their positions; image models add it to their bounds.
 * @return The padding.
 */
float FieldCaptureSmokeParticleBatch::bounds_padding()
{
    return FIELD_PARTICLE_BOUNDS_PADDING;
}

/**
 * @brief Report whether the cells changed since the last pass.
 * @return Always one.
 */
s32 FieldCaptureSmokeParticleBatch::cells_changed()
{
    return 1;
}

/** @brief Destroy the object. */
FieldCaptureSmokeEffect::~FieldCaptureSmokeEffect()
{
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/paired_actors", func_002E3000);

/** @brief Destroy the object. */
FieldBoardPiece::~FieldBoardPiece()
{
}

/** @brief Destroy the object. */
FieldBoardSquare::~FieldBoardSquare()
{
}

s32 func_002E3220(void* object)
{
    return 4;
}

/** @brief Free the two arrays and the owned container, then release the listed objects. */
FieldBoardGame::~FieldBoardGame()
{
    delete[] square_records;
    square_records = 0;
    delete[] pending_keys;
    pending_keys = 0;
    delete hud;
    hud = 0;
    release_nodes();
}

/**
 * The motion state FieldAnimatedCaptureSmokeParticleBatch's frame pass reads from each 0x40-byte cell.
 *
 * TODO: The game reads the motion state at the start of each FieldCaptureSmokeParticle cell, over its vtable pointer; I don't
 * know what the cells really hold here.
 */
struct FieldFrameMotionCell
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
void FieldAnimatedCaptureSmokeParticleBatch::advance_into_batch(s32 capacity, void* output, s32 preserve_row_vector)
{
    if (frame_header == 0)
    {
        return;
    }

    FieldGridOutputRecord* record = static_cast<FieldGridOutputRecord*>(output);
    s32 columns = this->columns;
    s32 index = cursor;
    s32 cells = cell_count;
    u64* words = live_cells->bits;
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

                FieldGridFrameMotion* state = &reinterpret_cast<FieldFrameMotionCell*>(this->cells)[index].motion;
                vu0_load_grid_frame_vectors(&state->value, &state->rate);
                index++;
                ee_prefetch(&reinterpret_cast<FieldFrameMotionCell*>(this->cells)[index]);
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

                FieldGridFrameMotion* state = &reinterpret_cast<FieldFrameMotionCell*>(this->cells)[index].motion;

                if (sub_elements != 0)
                {
                    FieldGridFrameVector* previous = &reinterpret_cast<FieldGridSubElementData*>(sub_elements)[index * (columns - 1)].frame_vector;

                    if (preserve_row_vector == 0)
                    {
                        previous->packed = state->value.packed;
                    }

                    previous->components.frame_index = 0;
                }

                vu0_load_grid_frame_vectors(&state->value, &state->rate);
                index++;
                ee_prefetch(&reinterpret_cast<FieldFrameMotionCell*>(this->cells)[index]);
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

                FieldGridFrameMotion* state = &reinterpret_cast<FieldFrameMotionCell*>(this->cells)[index].motion;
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
                ee_prefetch(&reinterpret_cast<FieldFrameMotionCell*>(this->cells)[index]);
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

                FieldGridFrameMotion* state = &reinterpret_cast<FieldFrameMotionCell*>(this->cells)[index].motion;
                FieldGridFrameState* frame = &state->frame;
                frame->remaining_time -= g_frame_seconds;
                s32 frame_index = frame->frame_index;

                if (sub_elements != 0)
                {
                    FieldGridFrameVector* previous = &reinterpret_cast<FieldGridSubElementData*>(sub_elements)[index * (columns - 1)].frame_vector;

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
                ee_prefetch(&reinterpret_cast<FieldFrameMotionCell*>(this->cells)[index]);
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

void func_002E3950(FieldPointerValueState2C* object, const u8* source, u32 value)
{
    object->unk2c = source;
    object->unk30 = value;

    if (*object->unk2c == 1)
    {
        object->unk34 = 1;
    }
    else
    {
        object->unk34 = 0;
    }
}

s32 func_002E3990(void* object)
{
    return 0;
}

void func_002E39A0(void* object)
{
}

float func_002E39B0(void* object)
{
    return 100.0f;
}

void func_002E39C0(void* object)
{
}

void func_002E39D0(void* object)
{
}

void func_002E39E0(void* object)
{
}

void func_002E39F0(void* object)
{
}

void func_002E3A00(void* object)
{
}

void func_002E3A10(void* object)
{
}

s32 func_002E3A20(void* object)
{
    return 0;
}

void func_002E3A30(void* object)
{
}

void func_002E3A40(void* object)
{
}

void func_002E3A50(void* object)
{
}

s32 func_002E3A60(void* object)
{
    return 0;
}

void func_002E3A70(void* object)
{
}

void func_002E3A80(void* object)
{
}

void func_002E3A90(void* object)
{
}

void func_002E3AA0(void* object)
{
}

void func_002E3AB0(void* object)
{
}

s32 func_002E3AC0(void* object)
{
    return 0;
}

void func_002E3AD0(void* object)
{
}

s32 func_002E3AE0(void* object)
{
    return 0;
}

void func_002E3AF0(void* object)
{
}

float func_002E3B00(void* object)
{
    return 0.0f;
}

void func_002E3B10(void* object)
{
}

void func_002E3B20(void* object)
{
}

s32 func_002E3B30(void* object)
{
    return 0;
}

void func_002E3B40(void* object)
{
}

s32 func_002E3B50(void* object)
{
    return 0;
}

void func_002E3B60(void* object)
{
}

float func_002E3B70(void* object)
{
    return 0.0f;
}

void func_002E3B80(void* object)
{
}

/** @brief Clear the links, owner and buffers. */
FieldCaptureSmokeParticleArray::FieldCaptureSmokeParticleArray()
{
    track_bounds = 0;
    cells = 0;
    cell_storage = 0;
    live_cells = 0;
    sub_elements = 0;
    sub_element_storage = 0;
}

FieldEntry40* func_002E3BF0(const FieldEntryArray40At14* object, s32 index)
{
    return &object->entries[index];
}

u8* func_002E3C00(const FieldIndexedStorageAt20* object, s32 row, s32 column)
{
    s32 index = row * (object->count - 1) + column;
    return object->data + (index << 6);
}

u32 func_002E3C20(const FieldWordsAt0C10and1C* object)
{
    return object->unk1c;
}

u32 func_002E3C30(const FieldWordsAt0C10and1C* object)
{
    return object->unk0c;
}

u32 func_002E3C40(const FieldWordsAt0C10and1C* object)
{
    return object->unk10;
}

s32 func_002E3C50(void* object)
{
    return 1;
}

s32 func_002E3C60(const FieldWordAt14* object)
{
    return object->unk14 != 0;
}

void func_002E3C70(void* object, const void* source)
{
    u32* destinationWords = (u32*)object;
    const u32* sourceWords = (const u32*)source;
    destinationWords[3] = sourceWords[3];
    destinationWords[4] = sourceWords[4];
    ((FieldCallbackDispatch58*)object)->callback(destinationWords[3], destinationWords[4]);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/paired_actors", func_002E3CB0);

/** @brief Start with a 60-frame delay. */
FieldCaptureSmokeParticle::FieldCaptureSmokeParticle()
{
    delay = 60.0f;
}

/** @brief Destroy the object. */
FieldCaptureSmokeParticle::~FieldCaptureSmokeParticle()
{
}

/** @brief Free the buffers, then destroy the object. */
FieldCaptureSmokeParticleArray::~FieldCaptureSmokeParticleArray()
{
    delete[] cell_storage;
    delete live_cells;
    delete[] sub_element_storage;
}

float func_002E43B0(void* object)
{
    return 1.0f;
}
