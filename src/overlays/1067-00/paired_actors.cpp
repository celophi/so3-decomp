#include "include_asm.h"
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

class FieldVec4A;
class FieldVec4B;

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

extern s8 g_piece_beaten_types[];

/** Partial FieldParticleEffect object with vtable D_15AA70 in main data. */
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

/** @brief Destroy the object. */
FieldPieceShatter::~FieldPieceShatter()
{
}

/** @brief Detach the object and add it to the resident release queue. */
void FieldBoardObject::release()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

class FieldAnimatedActor;
class FieldCharacterActor;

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

/**
 * @brief Run a script record's packet on an actor copy, found by its object ID.
 * @param script Script to run the packet in.
 * @param record Record holding the packet.
 * @param actor Actor the packet is aimed at.
 */
static inline void post_actor_record(FieldScript* script, FieldScriptRecord* record, FieldCharacterActor* actor)
{
    script->select_packet(record->offset, ((record->packet & 0xFF0000FF) << 8 | actor->object_id << 16) | 2);
}

extern const char g_fragment_part_name[];

s32 bind_piece_fragment(FieldPieceFragment* object, FieldActor* current, LibTransform* transform, const char* name,
                             float first, float duration, u32 mask);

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
            LibEntryManager* entries = static_cast<LibEntryManager*>(actor->scene);
            char name[0x11];
            memset_guess(name, 0, sizeof(name));
            strcpy_guess(name, g_fragment_part_name);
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
                    add_scaled_direction(part, &normal, resident_random_range(15000, 20000));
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

/**
 * @brief Count down the timer; after 90 ticks either place the effects or make two actor copies, and release the
 * node unless a script record is missing.
 */
void FieldPieceClash2::update()
{
    if (!(timer <= 0.0f))
    {
        timer -= g_frame_ticks;
    }

    switch (step)
    {
    case 0:
        timer = 90.0f;
        step = 1;
        break;
    case 1:
        if (timer <= 0.0f)
        {
            if (captures)
            {
                direction.w = 1.0f;
                lib_normalize4(&direction.x);
                FieldObject* target = defender->actor;
                FieldVec4B position(FieldVec4A(-50.0f, -190.0f, 0.0f, 1.0f));
                lib_transform_vector(static_cast<LibTransformOwner*>(target->transform)->get_transform_matrix(), &position, &position);
                defender->capture(&direction, &position);
            }
            else
            {
                FieldBoardGame* controller;
                FieldCharacterActor* actor;
                FieldScript* script = g_field_context_ref->context->script;
                controller = static_cast<FieldBoardGame*>(owner);
                s32 value = next_copy_id(controller);

                actor = controller->copy_actor(controller->templates[11], value);
                actor->set_position(&defender->actor->position);
                actor->rotation = defender->actor->rotation;
                FieldScriptRecord* record = script->find_resource_record(0x3F8);

                if (!record)
                {
                    return;
                }

                post_actor_record(script, record, actor);
                value = next_copy_id(controller);

                this->actor = controller->copy_actor(controller->templates[12], value);
                this->actor->set_position(&this->actor->position);
                this->actor->rotation = defender->actor->rotation;
                record = script->find_resource_record(0x3FA);

                if (!record)
                {
                    return;
                }

                post_actor_record(script, record, this->actor);
            }

            step = 2;
            lib_object_detach_owner(this);
            release();
        }

        break;
    }
}

/**
 * @brief Link two nodes, then make the controller's actor copy for them and post its script event.
 * @param first First linked node; its field object places the copy.
 * @param second Second linked node.
 */
void FieldPieceClash2::link(FieldBoardPiece* first, FieldBoardPiece* second)
{
    this->attacker = first;
    this->defender = second;

    if (this->defender->piece_type == g_piece_beaten_types[this->attacker->piece_type * 16])
    {
        captures = 1;
    }
    else
    {
        captures = 0;
    }

    FieldBoardGame* controller = static_cast<FieldBoardGame*>(owner);

    if (controller)
    {
        bool second_side = (first->kind & BOARD_KIND_SECOND) != 0;
        s32 value = next_copy_id(controller);

        actor = controller->copy_actor(controller->templates[second_side ? 25 : 10], value);
        actor->set_position(&first->actor->position);
        actor->rotation = first->actor->rotation;
        FieldScript* script = g_field_context_ref->context->script;
        FieldScriptRecord* record = script->find_resource_record(second_side ? 0x40F : 0x40C);

        if (record)
        {
            post_actor_record(script, record, actor);
        }
    }
}

/**
 * @brief Count down the timer; once the actor copy is ready, wait 80 ticks, then either place the effects or make a
 * second actor copy, and release the node.
 */
void FieldPieceClash1::update()
{
    if (!(timer <= 0.0f))
    {
        timer -= g_frame_ticks;
    }

    switch (step)
    {
    case 0:
        if (this->actor->is_active())
        {
            timer = 80.0f;
            step = 1;
        }

        break;
    case 1:
        if (timer <= 0.0f)
        {
            if (captures)
            {
                direction.w = 1.0f;
                lib_normalize4(&direction.x);
                FieldVec4B position(FieldVec4A(0.0f, -190.0f, 82.0f, 1.0f));
                lib_transform_vector(static_cast<LibTransformOwner*>(defender->actor->transform)->get_transform_matrix(), &position, &position);
                defender->capture(&direction, &position);
            }
            else
            {
                FieldBoardGame* controller = static_cast<FieldBoardGame*>(owner);
                s32 value = next_copy_id(controller);

                FieldCharacterActor* actor = controller->copy_actor(controller->templates[11], value);
                actor->set_position(&defender->actor->position);
                actor->rotation = defender->actor->rotation;
                FieldScript* script = g_field_context_ref->context->script;
                FieldScriptRecord* record = script->find_resource_record(0x3F8);

                if (record)
                {
                    post_actor_record(script, record, actor);
                }
            }

            step = 2;
            lib_object_detach_owner(this);
            release();
        }

        break;
    }
}

/**
 * @brief Link two nodes, then make the controller's actor copy for them and post its script event.
 * @param first First linked node; its field object places the copy.
 * @param second Second linked node.
 */
void FieldPieceClash1::link(FieldBoardPiece* first, FieldBoardPiece* second)
{
    this->attacker = first;
    this->defender = second;

    if (this->defender->piece_type == g_piece_beaten_types[this->attacker->piece_type * 16])
    {
        captures = 1;
    }
    else
    {
        captures = 0;
    }

    FieldBoardGame* controller = static_cast<FieldBoardGame*>(owner);

    if (controller)
    {
        bool second_side = (first->kind & BOARD_KIND_SECOND) != 0;
        s32 value = next_copy_id(controller);

        actor = controller->copy_actor(controller->templates[second_side ? 24 : 9], value);
        actor->set_position(&first->actor->position);
        actor->rotation = first->actor->rotation;
        FieldScript* script = g_field_context_ref->context->script;
        FieldScriptRecord* record = script->find_resource_record(second_side ? 0x40E : 0x40B);

        if (record)
        {
            post_actor_record(script, record, actor);
        }
    }
}

/**
 * @brief Count down the timer; once the actor copy is ready, wait 37 ticks, then either place the effects or make
 * two more actor copies, and release the node unless a script record is missing.
 */
void FieldPieceClash0::update()
{
    if (!(timer <= 0.0f))
    {
        timer -= g_frame_ticks;
    }

    switch (step)
    {
    case 0:
        if (this->actor->is_active())
        {
            timer = 37.0f;
            step = 1;
        }

        break;
    case 1:
        if (timer <= 0.0f)
        {
            if (captures)
            {
                direction.w = 1.0f;
                lib_normalize4(&direction.x);
                FieldObject* target = defender->actor;
                FieldVec4B position(FieldVec4A(0.0f, -190.0f, 82.0f, 1.0f));
                lib_transform_vector(static_cast<LibTransformOwner*>(target->transform)->get_transform_matrix(), &position, &position);
                defender->capture(&direction, &position);
            }
            else
            {
                FieldBoardGame* controller;
                FieldCharacterActor* actor;
                FieldScript* script = g_field_context_ref->context->script;
                controller = static_cast<FieldBoardGame*>(owner);
                s32 value = next_copy_id(controller);

                actor = controller->copy_actor(controller->templates[11], value);
                actor->set_position(&defender->actor->position);
                actor->rotation = defender->actor->rotation;
                FieldScriptRecord* record = script->find_resource_record(0x3F8);

                if (!record)
                {
                    return;
                }

                post_actor_record(script, record, actor);
                value = next_copy_id(controller);

                actor = controller->copy_actor(controller->templates[12], value);
                actor->set_position(&this->actor->position);
                actor->rotation = defender->actor->rotation;
                record = script->find_resource_record(0x3FA);

                if (!record)
                {
                    return;
                }

                post_actor_record(script, record, actor);
            }

            step = 1;
            lib_object_detach_owner(this);
            release();
        }

        break;
    }
}

/**
 * @brief Link two nodes, then make the controller's actor copy for them and post its script event.
 * @param first First linked node; its field object places the copy.
 * @param second Second linked node.
 */
void FieldPieceClash0::link(FieldBoardPiece* first, FieldBoardPiece* second)
{
    this->attacker = first;
    this->defender = second;

    if (this->defender->piece_type == g_piece_beaten_types[this->attacker->piece_type * 16])
    {
        captures = 1;
    }
    else
    {
        captures = 0;
    }

    FieldBoardGame* controller = static_cast<FieldBoardGame*>(owner);

    if (controller)
    {
        bool second_side = (first->kind & BOARD_KIND_SECOND) != 0;
        s32 value = next_copy_id(controller);

        actor = controller->copy_actor(controller->templates[second_side ? 23 : 8], value);
        actor->set_position(&first->actor->position);
        actor->rotation = first->actor->rotation;
        FieldScript* script = g_field_context_ref->context->script;
        FieldScriptRecord* record = script->find_resource_record(second_side ? 0x40D : 0x3F9);

        if (record)
        {
            post_actor_record(script, record, actor);
        }
    }
}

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

// TODO: Every caller leaves out the last argument, so the position output is my guess from the stack slot it leaves.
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
        leave_delay = duration;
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

/**
 * @brief Capture the piece unless it already is: place the capture effect, post its script records and shatter it.
 * @param orientation Orientation for the effects.
 * @param position Position for the effects.
 */
void FieldBoardPiece::capture(const FieldVec4A* orientation, const FieldVec4B* position)
{
    if (state.captured)
    {
        return;
    }

    FieldGlowBurst* effect = new (0) FieldGlowBurst;

    if (effect == 0)
    {
        return;
    }

    effect->angles = *orientation;
    FieldVec4A point(0.0f, -190.0f, 20.0f, 1.0f);
    lib_transform_vector(static_cast<LibTransformOwner*>(this->actor->transform)->get_transform_matrix(), &point, &point);
    effect->position = point;
    g_update_list->append_node(effect, -1);
    bool first_side = !(kind & BOARD_KIND_SECOND);
    FieldBoardGame* controller = static_cast<FieldBoardGame*>(owner);
    s32 value = next_copy_id(controller);

    FieldCharacterActor* actor = controller->copy_actor(controller->templates[first_side ? 15 : 16], value);
    actor->set_position(&this->actor->position);
    FieldScript* script = g_field_context_ref->context->script;
    FieldScriptRecord* record = script->find_resource_record(first_side ? 0x3F6 : 0x3F7);

    if (record == 0)
    {
        return;
    }

    post_actor_record(script, record, actor);
    FieldPieceShatter* spark = new FieldPieceShatter;

    if (spark == 0)
    {
        return;
    }

    owner->append_node(spark, -1);
    FieldObject* target;
    s8 key;
    key = piece_type;
    target = this->actor;
    controller = static_cast<FieldBoardGame*>(spark->owner);
    value = next_copy_id(controller);

    actor = controller->copy_actor(controller->templates[key + 17], value);
    actor->set_position(&target->position);
    actor->rotation = target->rotation;
    spark->actor = actor;
    spark->source = target;
    spark->piece_type = key;
    spark->burst_centre = *reinterpret_cast<const FieldVec4A*>(position);
    spark->burst_centre.y += 50.0f;
    spark->timer = 8.0f;
    spark->kind = (kind & ~BOARD_KIND_PIECE) | 0x80000;
    state.captured = 1;
    timer = 12.0f;
    capture_step = 0;
}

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
 * @brief Turn a node's actor, and its target's actor, to face another node's actor.
 * @param node Node to turn.
 * @param other Node to face.
 */
static inline void face_node(FieldBoardPiece* node, FieldBoardPiece* other)
{
    FieldVec4B direction;
    direction = reinterpret_cast<const FieldVec4B&>(other->actor->position) -
                reinterpret_cast<const FieldVec4B&>(node->actor->position);
    direction.w = 1.0f;
    lib_normalize4(&direction.x);
    direction.w = 0.0f;
    node->actor->face_direction(&direction, 0.5f);

    if (node->square)
    {
        node->square->actor->face_direction(&direction, 0.5f);
    }
}

/**
 * @brief Make a marker copy for a node above its target and post the marker's script record.
 * @param node Node the marker is made for.
 */
static inline void spawn_marker(FieldBoardPiece* node)
{
    bool first_side = !(node->kind & BOARD_KIND_SECOND);
    FieldBoardGame* controller = static_cast<FieldBoardGame*>(node->owner);
    s32 value = next_copy_id(controller);

    FieldCharacterActor* actor = controller->copy_actor(controller->templates[first_side ? 13 : 14], value);
    FieldVec4A position = node->square->position;
    position.y += 25.0f;
    actor->set_position(&position);
    FieldScript* script = g_field_context_ref->context->script;
    FieldScriptRecord* record = script->find_resource_record(first_side ? 0x3FB : 0x3FC);

    if (record)
    {
        post_actor_record(script, record, actor);
    }
}

/**
 * @brief Attach smoke to an anchor for a limited time.
 * @param smoke Smoke to place.
 * @param offset Offset from the anchor.
 * @param ticks Time the smoke keeps rising, in ticks.
 * @param anchor Transform the smoke follows.
 */
static inline void place_smoke(FieldCaptureSmokeEffect* smoke, const FieldVec4A& offset, float ticks, LibTransformOwner* anchor)
{
    smoke->remaining_ticks = ticks;
    smoke->anchor = anchor;
    smoke->offset = offset;
}

/**
 * @brief Set an actor's velocity.
 * @param actor Actor to change.
 * @param velocity New velocity.
 */
static inline void set_velocity(FieldCharacterActor* actor, const FieldVec4B& velocity)
{
    reinterpret_cast<FieldVec4B&>(actor->color) = velocity;
}

extern s32 g_piece_clash_records[];

extern float g_piece_clash_durations[];

extern const char g_smoke_anchor_name[];

// TODO: The game inlines the six-level effect constructor chains here, one more than the unit allows.
#pragma push
#pragma inline_depth(6)
/** @brief Run the piece's clash, move, capture, leave and appear steps, then count its timer down. */
void FieldBoardPiece::update()
{
    if (!actor)
    {
        return;
    }

    if (appear_delay <= 0.0f)
    {
        FieldVec4A position = square->actor->position;
        position.y -= 52.0f;
        actor->set_position(&position);
    }

    if (state.clashing)
    {
        FieldBoardPiece* partner;
        FieldScript* script = g_field_context_ref->context->script;

        switch (clash_step)
        {
        case 0:
            if (timer <= 0.0f)
            {
                if (!state.counter_clash)
                {
                    face_node(this, opponent);
                    partner = opponent;
                    face_node(partner, this);
                }

                FieldScriptRecord* record = script->find_resource_record(10000);

                if (!record)
                {
                    break;
                }

                script->select_packet(record->offset,
                                      (((s32)record->packet & 0xFF0000FF) << 8 | actor->object_id << 16) | 2);
                timer = 30.0f;
                clash_step = 1;
            }

            break;
        case 1:
            if (timer <= 0.0f)
            {
                square->return_actor(1, 0);
                clash_step = 2;
            }

            break;
        case 2:
            if (!actor->is_moving())
            {
                clash_step = 3;
            }

            break;
        case 3:
        {
            FieldScriptRecord* record = script->find_resource_record(g_piece_clash_records[piece_type * 4]);

            if (record)
            {
                script->select_packet(record->offset,
                                      (((s32)record->packet & 0xFF0000FF) << 8 | actor->object_id << 16) | 2);
            }

            timer = g_piece_clash_durations[piece_type * 4];
            clash_step = 4;
            state.impact_reached = false;

            switch (piece_type)
            {
            case 0:
            case 3:
            {
                FieldPieceClash0* effect = new FieldPieceClash0;

                if (!effect)
                {
                    break;
                }

                owner->append_node(effect, -1);
                effect->link(this, opponent);
                break;
            }
            case 1:
            case 4:
            {
                FieldCaptureSmokeEffect* smoke = new FieldCaptureSmokeEffect;

                if (smoke)
                {
                    LibTransformOwner* anchor = static_cast<LibTransformOwner*>(
                        lib_find_named_entry(static_cast<LibEntryManager*>(actor->scene), g_smoke_anchor_name));

                    if (piece_type == 1)
                    {
                        place_smoke(smoke, FieldVec4A(0.0f, 0.0f, 60.0f, 1.0f), 60.0f, anchor);
                    }
                    else
                    {
                        place_smoke(smoke, FieldVec4A(-6.0f, 0.0f, 34.0f, 1.0f), 59.0f, anchor);
                    }

                    g_field_context_ref->context->effects->append_node(smoke, -1);
                    FieldPieceClash1* effect = new FieldPieceClash1;

                    if (!effect)
                    {
                        break;
                    }

                    owner->append_node(effect, -1);
                    effect->link(this, opponent);
                }

                state.impact_reached = false;
                break;
            }
            case 2:
            case 5:
            {
                FieldPieceClash2* effect = new FieldPieceClash2;

                if (!effect)
                {
                    break;
                }

                owner->append_node(effect, -1);
                effect->link(this, opponent);
                break;
            }
            }

            break;
        }
        case 4:
        {
            float duration = g_piece_clash_durations[piece_type * 4];

            switch (piece_type)
            {
            case 0:
            case 3:
                if (!state.impact_reached && timer <= duration - 21.0f)
                {
                    state.impact_reached = 1;
                }

                break;
            case 1:
            case 4:
                if (!state.impact_reached && timer <= duration - 66.0f)
                {
                    state.impact_reached = 1;
                }

                break;
            }

            if (timer <= 0.0f)
            {
                square->return_actor(0, 0);
                timer = 90.0f;

                const s8* kind = &g_piece_beaten_types[piece_type * 16];

                if (*kind == opponent->piece_type)
                {
                    clash_step = 6;
                }
                else
                {
                    clash_step = 5;
                }
            }

            break;
        }
        case 5:
            if (timer <= 0.0f)
            {
                if (!state.counter_clash)
                {
                    partner = opponent;

                    if (!partner->state.captured && !partner->state.clashing)
                    {
                        partner->state.clashing = 1;
                        partner->state.counter_clash = 1;
                        partner->clash_step = 0;
                        partner->opponent = this;
                        partner->timer = 0.0f;
                    }
                }

                state.clashing = false;
            }

            break;
        case 6:
            if (timer <= 0.0f)
            {
                state.clashing = false;
            }

            break;
        }
    }

    if (state.moving)
    {
        switch (move_step)
        {
        case 0:
            if (timer <= 0.0f)
            {
                timer = 15.0f;

                if (!state.captured)
                {
                    spawn_marker(this);
                }

                move_step = 1;
                actor->commands.append_node(new FieldAlphaFadeCommand(0.0f, 2, 30.0f), -1);
                actor->commands.append_node(new FieldWaitAlphaFadeCommand, -1);
            }

            break;
        case 1:
            if (timer <= 0.0f)
            {
                square->return_actor(1, 0);
                float angle = record_heading(static_cast<FieldBoardGame*>(owner), square->key, 0);
                update_heading(square->actor, angle, 0.0f);
                timer = 15.0f;
                move_step = 2;
            }

            break;
        case 2:
            if (timer <= 0.0f)
            {
                FieldBoardGame* controller = static_cast<FieldBoardGame*>(owner);
                float angle = record_heading(controller, next_square, next_heading_offset);
                square = find_board_square(controller, next_square);
                square->return_actor(0, 0);
                update_heading(square->actor, angle, 0.0f);
                update_heading(actor, angle, 0.0f);
                key = next_square;
                actor->commands.append_node(new FieldAlphaFadeCommand(1.0f, 2, 30.0f), -1);
                actor->commands.append_node(new FieldWaitAlphaFadeCommand, -1);
                actor->commands.append_node(new FieldAlphaFadeCommand(1.0f, 0, 0.0f), -1);
                spawn_marker(this);
                timer = 30.0f;
                move_step = 3;
            }

            break;
        case 3:
            if (timer <= 0.0f)
            {
                state.captured = false;
                state.moving = false;
                heading_offset = next_heading_offset;
            }

            break;
        }
    }

    if (state.captured)
    {
        switch (capture_step)
        {
        case 0:
            if (timer <= 0.0f)
            {
                FieldVec4B velocity = actor->color;
                velocity.w = 0.0f;
                set_velocity(actor, velocity);
                actor->apply_blend_mode((void*)2);
                timer = 110.0f;

                if (attachment)
                {
                    attachment->release();
                    attachment = 0;
                }

                capture_step = 1;
            }

            break;
        case 1:
            if (timer <= 0.0f)
            {
                update_heading(square->actor, record_heading(static_cast<FieldBoardGame*>(owner), key, 0), 0.0f);
                square->return_actor(1, 0);
                capture_step = 2;
            }

            break;
        case 2:
            break;
        }
    }

    if (state.leaving)
    {
        switch (leave_step)
        {
        case 0:
            if (!(leave_delay <= 0.0f))
            {
                leave_delay -= g_frame_ticks;
                break;
            }

            leave_step = 1;
        case 1:
            timer = 60.0f;

            if (!state.captured)
            {
                spawn_marker(this);
            }

            leave_step = 2;
            actor->commands.append_node(new FieldAlphaFadeCommand(0.0f, 2, 60.0f), -1);
            actor->commands.append_node(new FieldWaitAlphaFadeCommand, -1);
            break;
        case 2:
            if (timer <= 0.0f)
            {
                update_heading(square->actor, record_heading(static_cast<FieldBoardGame*>(owner), key, 0), 0.5f);
                square->return_actor(1, 0);

                if (actor)
                {
                    field_detach_and_release(g_field_context_ref->context->object_manager, actor);
                    actor = 0;
                }

                release();
                return;
            }

            break;
        }
    }

    if (state.appearing)
    {
        switch (appear_step)
        {
        case 0:
        {
            if (!(appear_delay <= 0.0f))
            {
                appear_delay -= g_frame_ticks;
                break;
            }

            FieldScript* script = g_field_context_ref->context->script;
            FieldScriptRecord* record = script->find_resource_record(piece_type + 0x3FD);

            if (!record)
            {
                break;
            }

            script->select_packet(record->offset, (((s32)record->packet & 0xFF0000FF) << 8 | actor->object_id << 16) | 2);
            appear_step = 1;
            timer = 2.0f;
            break;
        }
        case 1:
            if (timer <= 0.0f)
            {
                spawn_marker(this);
                square->return_actor(0, 0);
                actor->commands.append_node(new FieldAlphaFadeCommand(1.0f, 2, 60.0f), -1);
                actor->commands.append_node(new FieldWaitAlphaFadeCommand, -1);
                actor->commands.append_node(new FieldAlphaFadeCommand(1.0f, 0, 0.0f), -1);
                state.appearing = false;
                appear_step = 1;
            }

            break;
        }
    }

    if (!(timer <= 0.0f))
    {
        timer -= g_frame_ticks;
    }
}
#pragma pop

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

void func_3303A0(FieldBoardSquare* square);

void func_330580(FieldBoardSquare* square);

/** @brief Count the delay down; once it has run out, run the handler the square's state picks. */
void FieldBoardSquare::update()
{
    if (countdown > 0.0f)
    {
        countdown -= g_frame_ticks;
    }
    else if (marked != 0)
    {
        func_3303A0(this);
    }
    else if (unk65_1)
    {
        func_330580(this);
    }
}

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
            piece->leave_delay = 0.0f;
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
        node->leave_delay = duration;
    }
}

/**
 * @brief Place an actor at a point.
 * @param actor Actor to place.
 * @param position Point; its w is set to one.
 */
static inline void place_actor(FieldCharacterActor* actor, FieldVec4B position)
{
    position.w = 1.0f;
    actor->set_position(reinterpret_cast<FieldVec4A*>(&position));
}

/**
 * @brief Copy a slot's actor for a list.
 * @param list List the copy is made for.
 * @param slot Slot whose actor is copied.
 * @param value Value stored in the copy.
 * @return The copy.
 */
static inline FieldCharacterActor* copy_slot_actor(FieldBoardGame* list, s8 slot, u32 value)
{
    return list->copy_actor(list->templates[slot], value);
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

extern ResidentHeap* g_lib_heap;

/** Node kind table entry, one per slot. */
struct FieldSlotKind
{
    u32 flags;
    u32 unk04;
};

extern FieldSlotKind g_board_template_kinds[];

void func_32FDF0(FieldBoardPiece* node, u8 flag);

/**
 * @brief Add a piece of a type on a square: copy the type's template with the next object ID above every listed
 *        actor's, park it off the board beside the square, and stand a new piece on the square.
 * @param type Piece type, 0-5.
 * @param square Square key.
 * @param turned Nonzero to turn the piece round.
 */
void FieldBoardGame::add_piece(s8 type, s8 square, s32 turned)
{
    piece_count++;
    FieldBoardObject* node = board_head();
    u32 value = BOARD_ID_FIRST;

    for (;;)
    {
        node = node->get_next();

        if (board_head() == node)
        {
            break;
        }

        u32 next = node->actor->object_id;

        if (value < next)
        {
            value = next;
        }
    }

    u32 kind = g_board_template_kinds[type].flags;
    FieldCharacterActor* actor = copy_slot_actor(this, type, value + 1);
    actor->actor_flags = ACTOR_FLAG_FLYING | ACTOR_FLAG_NO_DUST | ACTOR_FLAG_NO_COLLISION | ACTOR_FLAG_LEVEL_FACING | ACTOR_FLAG_IGNORE_GROUND;
    FieldBoardSquareRecord* record = &square_records[square];
    place_actor(actor, FieldVec4A(100000.0f, record->y - 52.0f, record->z, 1.0f));
    s16 angle = turned ? 180 : 0;
    update_heading(actor, 3.1415927f * (2.0f * (record->heading + angle)) / 360.0f, 0.0f);

    if (use_resident_heap)
    {
        g_lib_heap = g_field_context_ref->context->resident_heap;
    }

    FieldBoardPiece* added = new FieldBoardPiece;

    if (use_resident_heap)
    {
        g_lib_heap = g_field_context_ref->context->field_heap;
    }

    if (added)
    {
        append_node(added, -1);
        FieldBoardSquare* found = find_board_square(this, square);
        FieldBoardPiece* fresh = added;
        fresh->actor = actor;
        fresh->kind = kind;
        fresh->key = square;
        fresh->heading_offset = angle;

        switch (fresh->kind)
        {
        case BOARD_KIND_PIECE | BOARD_KIND_TYPE0:
            fresh->piece_type = 0;
            break;
        case BOARD_KIND_PIECE | BOARD_KIND_TYPE1:
            fresh->piece_type = 1;
            break;
        case BOARD_KIND_PIECE | BOARD_KIND_TYPE2:
            fresh->piece_type = 2;
            break;
        case BOARD_KIND_PIECE | BOARD_KIND_SECOND | BOARD_KIND_TYPE0:
            fresh->piece_type = 3;
            break;
        case BOARD_KIND_PIECE | BOARD_KIND_SECOND | BOARD_KIND_TYPE1:
            fresh->piece_type = 4;
            break;
        case BOARD_KIND_PIECE | BOARD_KIND_SECOND | BOARD_KIND_TYPE2:
            fresh->piece_type = 5;
            break;
        }

        fresh->square = found;
        fresh->start_appearing();
        u8 linked = unk12c_2;

        if (linked)
        {
            func_32FDF0(fresh, linked);
        }
    }
}

/**
 * @brief Keep the piece counts and a copy of their squares for the next update to place, and mark them pending.
 * @param type_counts Number of pieces of each of the six types.
 * @param squares Square keys of all the pieces, type by type.
 * @param turned Nonzero to turn the pieces round.
 */
void FieldBoardGame::queue_pieces(const s8* type_counts, const s8* squares, s32 turned)
{
    pending_turned = turned;
    memcpy_guess(pending_counts, type_counts, 6);
    piece_count = 0;

    for (s32 i = 0; i < 6; i++)
    {
        piece_count += pending_counts[i];
    }

    pending_keys = new (0) s8[piece_count];
    memcpy_guess(pending_keys, squares, piece_count);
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
    this->square_records = new (0) FieldBoardSquareRecord[total];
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
                memcpy_guess(cell, records, sizeof(FieldBoardSquareRecord));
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

/**
 * @brief Create a copy of an actor, allocated from the field heap when the list asks for it, and add it to the
 *        update list.
 * @param source Actor to copy.
 * @param value Object ID for the copy.
 * @return The copy.
 */
FieldCharacterActor* FieldBoardGame::copy_actor(FieldAnimatedActor* source, s32 value)
{
    if (use_resident_heap)
    {
        g_lib_heap = g_field_context_ref->context->resident_heap;
    }

    FieldCharacterActor* actor = new FieldCharacterActor;

    if (use_resident_heap)
    {
        g_lib_heap = g_field_context_ref->context->field_heap;
    }

    actor->object_id = value;
    actor->motion_set = source->motion_set;
    actor->shared_motion_set = source->motion_set;
    actor->load_resource(source->resource_key);
    actor->actor_flags = source->actor_flags;
    actor->play_idle_motion();
    const FieldVec4A& position = source->scale;
    actor->set_scale(position);
    actor->set_models_visible(!source->models_hidden);
    g_field_context_ref->context->object_manager->append_node(actor, LibUpdateList::DEFAULT_NODE_KIND);
    return actor;
}

/** Node kinds the turn looks for. */
enum FieldNodeKind
{
    FIELD_NODE_DARK_SQUARE = BOARD_KIND_SQUARE | BOARD_KIND_SECOND
};

/**
 * @brief Test whether a node is a dark square.
 * @param node Node to test.
 * @return True for kind FIELD_NODE_DARK_SQUARE.
 */
static inline bool is_dark_square(FieldBoardObject* node)
{
    // TODO: I keep the kind in an enum local; compared as a literal it takes the register the load needs.
    FieldNodeKind kind = FIELD_NODE_DARK_SQUARE;
    return node->kind == kind;
}

/**
 * @brief Read the end of a controller's node list.
 * @param list Controller.
 * @return The list's sentinel.
 */
static inline FieldBoardObject* list_end(FieldBoardGame* list)
{
    // TODO: The local is needed, read through list_head(); returned directly or read through board_head(), the end
    // copy is coloured after the kind.
    FieldBoardObject* end = static_cast<FieldBoardObject*>(list->list_head());
    return end;
}

/** Slot table entry: the actor kind for the slot and the node flags. */
struct FieldSlotActorKind
{
    s32 kind;
    u32 flags;
};

extern FieldSlotActorKind g_board_templates[];

s32 func_32FAF0(FieldBoardGame* object);

s32 func_32FA90(FieldBoardGame* object);

s32 func_32FA00(FieldBoardGame* object);

s32 func_32DCA0(LibContainer* container, s32 side, s32 flag);

void func_32F700(LibContainer* container, s32 flag);

void func_32F8A0(LibContainer* container);

s32 func_32EC20(LibContainer* container, s32 side);

void func_32F550(LibContainer* container);

/** @brief Run the setup steps and the turn states, then update the listed nodes. */
void FieldBoardGame::update()
{
    float ticks = g_frame_ticks;

    if (0.0f == ticks)
    {
        return;
    }

    ResidentContext* context = g_field_context_ref->context;

    if (!context->loader || !context->loader->map_ready)
    {
        return;
    }

    FieldDisplayScript* script = context->script;

    if (!(turn_delay <= 0.0f))
    {
        turn_delay -= ticks;

        if (board_ready && !pieces_pending)
        {
            update_nodes();
        }

        return;
    }

    FieldRuntimeValues* entry =
        reinterpret_cast<FieldRuntimeValues*>(resident_find_entry(resident_get_entry_table(resident_get_system()), 4));

    if (!board_ready)
    {
        switch (setup_step)
        {
        case 0:
        {
            if (!test_script_flag(script, 0x546))
            {
                return;
            }

            for (s32 i = 0; i < 8; i++)
            {
                templates[i] = 0;
            }

            FieldListLinks* head = g_field_context_ref->context->object_manager->list_head();
            FieldListLinks* link = head;

            for (;;)
            {
                link = link->next;

                if (head == link)
                {
                    break;
                }

                FieldAnimatedActor* node = static_cast<FieldAnimatedActor*>(link);

                if (!(node->type_flags & FIELD_TYPE_CHARACTER))
                {
                    continue;
                }

                for (s32 k = 0; g_board_templates[k].kind != -1; k++)
                {
                    FieldSlotActorKind* kind = &g_board_templates[k];

                    if (kind->kind == node->resource_key)
                    {
                        templates[k] = node;
                        break;
                    }
                }
            }

            for (s32 i = 0; i < 8; i++)
            {
                if (!templates[i])
                {
                    return;
                }
            }

            setup_step = 1;
            setup_delay = 5.0f;
            break;
        }
        case 1:
        {
            if (!(setup_delay <= 0.0f))
            {
                setup_delay -= g_frame_ticks;
                return;
            }

            FieldBoardSquareRecord* record = square_records;

            if (!record)
            {
                return;
            }

            s32 value = BOARD_ID_FIRST;
            s8* enabled = 0;

            if (square_mask)
            {
                enabled = *square_mask;
            }

            for (s32 i = 0; i < square_count; i++, record++)
            {
                if (enabled && !enabled[i])
                {
                    continue;
                }

                FieldAnimatedActor* source = record->flag0 ? templates[7] : templates[6];
                FieldCharacterActor* actor;

                if (!i)
                {
                    actor = reinterpret_cast<FieldCharacterActor*>(source);
                }
                else
                {
                    actor = copy_actor(source, value);
                    value++;
                }

                actor->actor_flags = ACTOR_FLAG_FLYING | ACTOR_FLAG_NO_DUST | ACTOR_FLAG_NO_COLLISION | ACTOR_FLAG_LEVEL_FACING | ACTOR_FLAG_IGNORE_GROUND;
                FieldVec4B position(FieldVec4A(record->x, record->y - 30.0f, record->z, 1.0f));
                position.w = 1.0f;
                actor->set_position(reinterpret_cast<FieldVec4A*>(&position));
                update_heading(actor, 3.1415927f * (2.0f * record->heading) / 360.0f, 0.0f);

                if (use_resident_heap)
                {
                    g_lib_heap = g_field_context_ref->context->resident_heap;
                }

                FieldBoardSquare* added = new FieldBoardSquare;

                if (use_resident_heap)
                {
                    g_lib_heap = g_field_context_ref->context->field_heap;
                }

                if (!added)
                {
                    return;
                }

                added->position = reinterpret_cast<FieldVec4A&>(position);
                u32 kind = (record->flag0 ? BOARD_KIND_SECOND : 0) | BOARD_KIND_SQUARE;
                added->actor = actor;
                added->kind = kind;
                added->key = i;
                FieldScriptRecord* posted = script->find_resource_record(0x403 + (record->flag0 != 0));

                if (posted)
                {
                    post_actor_record(script, posted, actor);
                }

                append_node(added, -1);
            }

            setup_step = 2;
            setup_delay = 5.0f;
            break;
        }
        case 2:
        {
            if (!(setup_delay <= 0.0f))
            {
                setup_delay -= g_frame_ticks;
                return;
            }

            FieldBoardObject* node = board_head();

            for (;;)
            {
                node = node->get_next();

                if (list_end(this) == node)
                {
                    break;
                }

                if (!is_dark_square(node))
                {
                    continue;
                }

                FieldCharacterActor* actor = node->actor;

                if (!actor->motion_list)
                {
                    return;
                }

                if (!actor->motion_list->current)
                {
                    return;
                }

                actor->motion_list->current->frame = 30.0f;
            }

            setup_step = 3;
            // TODO: Written as a bitfield store this builds 0x80 with daddiu instead of ori.
            entry->flags[0xA8] = (entry->flags[0xA8] & ~0x80) | 0x80;
            board_ready = 1;
            break;
        }
        }

        return;
    }

    if (pieces_pending)
    {
        FieldDisplayScript* poster = g_field_context_ref->context->script;
        s32 key_index = 0;
        s32 value = BOARD_ID_FIRST;

        for (s32 g = 0; g < 6; g++)
        {
            FieldAnimatedActor* base = templates[g];
            u32 flags = g_board_templates[g].flags;

            for (s32 j = 0; j < pending_counts[g]; j++, key_index++)
            {
                FieldCharacterActor* actor;

                if (!j)
                {
                    actor = reinterpret_cast<FieldCharacterActor*>(base);
                }
                else
                {
                    actor = copy_actor(base, value);
                    value++;
                    actor->actor_flags = ACTOR_FLAG_FLYING | ACTOR_FLAG_NO_DUST | ACTOR_FLAG_NO_COLLISION | ACTOR_FLAG_LEVEL_FACING | ACTOR_FLAG_IGNORE_GROUND;
                }

                FieldBoardSquareRecord* record = &square_records[pending_keys[key_index]];
                FieldVec4B position(FieldVec4A(record->x, record->y - 52.0f, record->z, 1.0f));
                position.w = 1.0f;
                actor->set_position(reinterpret_cast<FieldVec4A*>(&position));
                s16 tilt = pending_turned ? 180 : 0;
                update_heading(actor, 3.1415927f * (2.0f * (record->heading + tilt)) / 360.0f, 0.0f);

                if (use_resident_heap)
                {
                    g_lib_heap = g_field_context_ref->context->resident_heap;
                }

                FieldBoardPiece* added = new FieldBoardPiece;

                if (use_resident_heap)
                {
                    g_lib_heap = g_field_context_ref->context->field_heap;
                }

                if (!added)
                {
                    return;
                }

                s8 key = pending_keys[key_index];
                FieldBoardSquare* found = find_board_square(this, key);

                added->actor = actor;
                added->kind = flags;
                added->key = key;
                added->heading_offset = tilt;

                switch (added->kind)
                {
                case BOARD_KIND_PIECE | BOARD_KIND_TYPE0:
                    added->piece_type = 0;
                    break;
                case BOARD_KIND_PIECE | BOARD_KIND_TYPE1:
                    added->piece_type = 1;
                    break;
                case BOARD_KIND_PIECE | BOARD_KIND_TYPE2:
                    added->piece_type = 2;
                    break;
                case BOARD_KIND_PIECE | BOARD_KIND_SECOND | BOARD_KIND_TYPE0:
                    added->piece_type = 3;
                    break;
                case BOARD_KIND_PIECE | BOARD_KIND_SECOND | BOARD_KIND_TYPE1:
                    added->piece_type = 4;
                    break;
                case BOARD_KIND_PIECE | BOARD_KIND_SECOND | BOARD_KIND_TYPE2:
                    added->piece_type = 5;
                    break;
                }

                added->square = found;
                found->return_actor(0, 1);
                append_node(added, -1);

                if (j)
                {
                    FieldScriptRecord* posted =
                        poster->find_resource_record(g + 0x3FD);

                    if (!posted)
                    {
                        break;
                    }

                    post_actor_record(poster, posted, actor);
                }
            }
        }

        delete[] pending_keys;
        pending_keys = 0;
        pieces_pending = 0;
    }

    if (playing)
    {
        switch (turn_step)
        {
        case 0:
            turn_count++;

            if (func_32FAF0(this))
            {
                break;
            }

            turn_step = 2;

            switch (func_32DCA0(hud, 0, 0))
            {
            case 0:
                turn_delay = 180.0f;
                break;
            case 1:
                turn_delay = 90.0f;
                break;
            case 2:
                turn_step = 1;
                turn_count--;
                break;
            }

            func_32F700(hud, 0);
            break;
        case 1:
            turn_count++;

            if (func_32FAF0(this))
            {
                break;
            }

            turn_step = 3;

            switch (func_32DCA0(hud, 1, 0))
            {
            case 0:
                turn_delay = 180.0f;
                break;
            case 1:
                turn_delay = 90.0f;
                break;
            case 2:
                turn_step = 0;
                func_32F8A0(hud);
                turn_count--;
                break;
            }

            func_32F700(hud, 0);
            break;
        case 2:
            if (func_32FA90(this))
            {
                break;
            }

            if (func_32EC20(hud, 0))
            {
                func_32F700(hud, 1);
                turn_step = 4;
            }
            else
            {
                turn_step = 0;
            }

            break;
        case 3:
            if (func_32FA90(this))
            {
                break;
            }

            if (func_32EC20(hud, 1))
            {
                func_32F700(hud, 1);
                turn_step = 5;
            }
            else
            {
                turn_step = 1;
            }

            break;
        case 4:
        {
            if (func_32FA00(this))
            {
                break;
            }

            func_32F550(hud);
            FieldScriptRecord* posted =
                script->find_resource_record(unk12B + (unk13A * 5 + 0x42E));

            if (posted)
            {
                script->select_packet(posted->offset, posted->packet);
            }

            if (!func_32FAF0(this))
            {
                turn_step = 0;
                turn_delay = 30.0f;
            }

            break;
        }
        case 5:
        {
            if (func_32FA00(this))
            {
                break;
            }

            func_32F550(hud);
            FieldScriptRecord* posted =
                script->find_resource_record(unk12B + (unk13A * 5 + 0x42E));

            if (posted)
            {
                script->select_packet(posted->offset, posted->packet);
            }

            if (!func_32FAF0(this))
            {
                turn_step = 1;
                turn_delay = 30.0f;
            }

            break;
        }
        }
    }

    update_nodes();
}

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

/** @brief Count the timer down. */
void FieldPieceClash::update()
{
    if (timer > 0.0f)
    {
        timer -= g_frame_ticks;
    }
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

/** @brief Create the grid for this object. */
void FieldCaptureSmokeEffect::create_grid()
{
    FieldCaptureSmokeGrid* grid = new (0) FieldCaptureSmokeGrid;

    if (grid)
    {
        grid->resize(100, 1);
        particle_grid = grid;
    }
}

/** @brief Destroy the object. */
FieldBoardPiece::~FieldBoardPiece()
{
}

/** @brief Destroy the object. */
FieldBoardSquare::~FieldBoardSquare()
{
}

/**
 * @brief Report this controller's default list kind.
 * @return Always 4.
 */
s32 FieldBoardGame::get_default_list_kind()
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

/**
 * @brief Bind the frame header and records, playing the frames unless the header holds a single frame.
 * @param header Frame header to bind.
 * @param records Frame records to bind.
 */
void FieldAnimatedCaptureSmokeParticleBatch::bind_frames(FieldGridFrameHeader* header, FieldGridFrameRecord* records)
{
    frame_header = header;
    frame_records = records;

    if (frame_header->frame_count == 1)
    {
        skip_frame_playback = 1;
    }
    else
    {
        skip_frame_playback = 0;
    }
}

/**
 * @brief Report the value handed back with a claimed cell.
 * @return Always zero.
 */
s32 FieldCaptureSmokeParticleBatch::cell_value()
{
    return 0;
}

/** @brief Do nothing when an image model finishes a draw pass. */
void FieldCaptureSmokeParticleBatch::finish_pass()
{
}

/**
 * @brief Report how far the cells reach past their positions; image models add it to their bounds.
 * @return Always 100.
 */
float FieldCaptureSmokeParticleBatch::batch_bounds_padding()
{
    return FIELD_PARTICLE_BATCH_BOUNDS_PADDING;
}

/**
 * @brief Ignore a particle size; the bounds padding is fixed.
 * @param value Particle size; unused.
 */
void FieldCaptureSmokeParticleBatch::set_particle_size(float value)
{
}

/**
 * @brief Take a frame header and records without keeping them.
 * @param header Frame header supplied by the caller.
 * @param records Frame records supplied by the caller.
 */
void FieldCaptureSmokeParticleBatch::ignore_frames(FieldGridFrameHeader* header, FieldGridFrameRecord* records)
{
}

/**
 * @brief Ignore a trail colour mode; these cells draw no trails.
 * @param value Trail colour mode; unused.
 */
void FieldCaptureSmokeParticleBatch::set_trail_color_mode(u8 value)
{
}

/**
 * @brief Ignore a trail alpha step; these cells draw no trails.
 * @param value Alpha step; unused.
 */
void FieldCaptureSmokeParticleBatch::set_trail_alpha_step(float value)
{
}

/**
 * @brief Ignore a trail spacing; these cells draw no trails.
 * @param value Trail spacing; unused.
 */
void FieldCaptureSmokeParticleBatch::set_trail_spacing(float value)
{
}

/**
 * @brief Ignore a primary emitter; this grid emits nothing.
 * @param value Emitter; unused.
 */
void FieldCaptureSmokeParticleBatch::set_primary_emitter(LibParticleEmitter* value)
{
}

/**
 * @brief Report that the grid keeps no primary emitter.
 * @return Always null.
 */
LibParticleEmitter* FieldCaptureSmokeParticleBatch::get_primary_emitter() const
{
    return 0;
}

/**
 * @brief Ignore a primary emission count; this grid emits nothing.
 * @param value Entry count; unused.
 */
void FieldCaptureSmokeParticleBatch::set_primary_emission_count(u8 value)
{
}

/**
 * @brief Ignore primary emission flags; this grid emits nothing.
 * @param value FieldEmissionInputFlags bits; unused.
 */
void FieldCaptureSmokeParticleBatch::set_primary_emission_flags(u8 value)
{
}

/**
 * @brief Ignore a secondary emitter; this grid emits nothing.
 * @param value Emitter; unused.
 */
void FieldCaptureSmokeParticleBatch::set_secondary_emitter(LibParticleEmitter* value)
{
}

/**
 * @brief Report that the grid keeps no secondary emitter.
 * @return Always null.
 */
LibParticleEmitter* FieldCaptureSmokeParticleBatch::get_secondary_emitter() const
{
    return 0;
}

/**
 * @brief Ignore a secondary emission count; this grid emits nothing.
 * @param value Entry count; unused.
 */
void FieldCaptureSmokeParticleBatch::set_secondary_emission_count(u8 value)
{
}

/**
 * @brief Ignore a secondary emission interval; this grid emits nothing.
 * @param value Interval in seconds; unused.
 */
void FieldCaptureSmokeParticleBatch::set_secondary_emission_interval(float value)
{
}

/**
 * @brief Ignore a secondary emission offset scale; this grid emits nothing.
 * @param value Offset scale; unused.
 */
void FieldCaptureSmokeParticleBatch::set_secondary_emission_scale(float value)
{
}

/**
 * @brief Ignore secondary emission flags; this grid emits nothing.
 * @param value FieldEmissionInputFlags bits; unused.
 */
void FieldCaptureSmokeParticleBatch::set_secondary_emission_flags(u8 value)
{
}

/**
 * @brief Ignore a light list; this grid keeps none.
 * @param value Light list; unused.
 */
void FieldCaptureSmokeParticleBatch::set_lights(FieldGridLightList* value)
{
}

/**
 * @brief Report that the grid keeps no light list.
 * @return Always null.
 */
FieldGridLightList* FieldCaptureSmokeParticleBatch::get_lights()
{
    return 0;
}

/**
 * @brief Ignore a collider list; this grid keeps none.
 * @param value Collider list; unused.
 */
void FieldCaptureSmokeParticleBatch::set_colliders(FieldGridColliderList* value)
{
}

/**
 * @brief Report that the grid keeps no collider list.
 * @return Always null.
 */
FieldGridColliderList* FieldCaptureSmokeParticleBatch::get_colliders()
{
    return 0;
}

/**
 * @brief Ignore an emission value; this grid emits nothing.
 * @param value Emission value; unused.
 */
void FieldCaptureSmokeParticleBatch::set_emission_value(float value)
{
}

/**
 * @brief Report the emission value of a grid that emits nothing.
 * @return Always zero.
 */
float FieldCaptureSmokeParticleBatch::get_emission_value()
{
    return 0.0f;
}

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
void FieldCaptureSmokeParticleBatch::position_secondary_row(void* cell, FieldGridSubElement* row, s32 index,
                                                            const FieldVector4* position_step,
                                                            const FieldVector4* angle_pair,
                                                            const FieldVector4* axis_radii,
                                                            const FieldVector4* angle_step,
                                                            const FieldVector4* radius_step)
{
}

/**
 * @brief Ignore a request to fill a secondary row from its cell.
 * @param cell Cell; unused.
 * @param row First secondary element; unused.
 * @param index Unused.
 * @param source Vector to copy; unused.
 */
void FieldCaptureSmokeParticleBatch::fill_secondary_row(void* cell, FieldGridSubElement* row, s32 index, const FieldVector4* source)
{
}

/**
 * @brief Report the trail colour mode of a grid without trails.
 * @return Always zero.
 */
u8 FieldCaptureSmokeParticleBatch::get_trail_color_mode()
{
    return 0;
}

/**
 * @brief Ignore a trail mode; these cells draw no trails.
 * @param value Trail mode; unused.
 */
void FieldCaptureSmokeParticleBatch::set_trail_mode(u8 value)
{
}

/**
 * @brief Report the trail mode of a grid without trails.
 * @return Always zero.
 */
u8 FieldCaptureSmokeParticleBatch::get_trail_mode()
{
    return 0;
}

/**
 * @brief Ignore a trail scale; these cells draw no trails.
 * @param value Trail scale; unused.
 */
void FieldCaptureSmokeParticleBatch::set_trail_scale(float value)
{
}

/**
 * @brief Report the trail scale of a grid without trails.
 * @return Always zero.
 */
float FieldCaptureSmokeParticleBatch::get_trail_scale()
{
    return 0.0f;
}

/** @brief Do nothing when the image model clears its image. */
void FieldCaptureSmokeParticleBatch::on_image_cleared()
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

/**
 * @brief Address a cell.
 * @param index Cell index.
 * @return The cell.
 */
void* FieldCaptureSmokeParticleArray::row_at(u32 index)
{
    return cells + index * sizeof(FieldCaptureSmokeParticle);
}

/**
 * @brief Address a cell's secondary element.
 * @param row Cell index.
 * @param column Element index, counted from the cell.
 * @return The element.
 */
void* FieldCaptureSmokeParticleArray::cell_at(u32 row, u32 column)
{
    return sub_elements + (row * (columns - 1) + column) * sizeof(FieldGridSubElement);
}

/**
 * @brief Get the live-cell bit set.
 * @return The bit set.
 */
FieldGridBitset* FieldCaptureSmokeParticleArray::get_live_cells()
{
    return live_cells;
}

/**
 * @brief Get the row count.
 * @return Rows allocated.
 */
s32 FieldCaptureSmokeParticleArray::get_cell_count()
{
    return cell_count;
}

/**
 * @brief Get the column count.
 * @return Secondary elements per cell plus one.
 */
s32 FieldCaptureSmokeParticleArray::get_columns()
{
    return columns;
}

/**
 * @brief Report the cell features the emitters may fill in.
 * @return The mask 1.
 */
u32 FieldCaptureSmokeParticleArray::feature_mask()
{
    return 1;
}

/**
 * @brief Report whether the cells are allocated.
 * @return Nonzero once the cells exist.
 */
s32 FieldCaptureSmokeParticleArray::has_storage()
{
    return cells != 0;
}

/**
 * @brief Copy another grid's size and reallocate this grid to match.
 * @param other Grid whose size is copied.
 */
void FieldCaptureSmokeParticleArray::copy_settings(const FieldCaptureSmokeParticleArray* other)
{
    cell_count = other->cell_count;
    columns = other->columns;
    resize(cell_count, columns);
}

/**
 * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
 * @param rows Cell count.
 * @param columns Secondary elements per cell plus one.
 */
void FieldCaptureSmokeParticleArray::resize(s32 rows, s32 columns)
{
    cells = 0;
    sub_elements = 0;
    delete[] cell_storage;
    cell_storage = new (0) FieldCaptureSmokeParticle[rows + 2];

    if (cell_storage == 0)
    {
        return;
    }

    delete live_cells;

    if (g_field_allocation_heap != 0)
    {
        void* heap = resident_exchange_allocation_heap(g_field_allocation_heap);
        live_cells = new (0) FieldGridBitset(rows);

        if (live_cells == 0)
        {
            delete[] cell_storage;
            cell_storage = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        if (live_cells->bits == 0)
        {
            delete[] cell_storage;
            cell_storage = 0;
            delete live_cells;
            live_cells = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        resident_exchange_allocation_heap(heap);
    }
    else
    {
        live_cells = new (0) FieldGridBitset(rows);

        if (live_cells == 0)
        {
            delete[] cell_storage;
            cell_storage = 0;
            return;
        }

        if (live_cells->bits == 0)
        {
            delete[] cell_storage;
            cell_storage = 0;
            delete live_cells;
            live_cells = 0;
            return;
        }
    }

    if (columns > 1)
    {
        delete[] sub_element_storage;
        sub_element_storage = new (0) FieldGridSubElement[rows * (columns - 1) + 2];

        if (sub_element_storage == 0)
        {
            delete[] cell_storage;
            cell_storage = 0;
            delete live_cells;
            live_cells = 0;
            return;
        }
    }
    else
    {
        delete[] sub_element_storage;
        sub_element_storage = 0;
    }

    if (cell_storage != 0)
    {
        cells = (u8*)(cell_storage + 1);
    }

    if (sub_element_storage != 0)
    {
        sub_elements = (u8*)(sub_element_storage + 1);
    }

    cell_count = rows;
    this->columns = columns;
    live_cells->clear();
}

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

/**
 * @brief Report how far the cells reach past their positions; image models add it to their bounds.
 * @return Always one.
 */
float FieldCaptureSmokeParticleArray::bounds_padding()
{
    return 1.0f;
}
