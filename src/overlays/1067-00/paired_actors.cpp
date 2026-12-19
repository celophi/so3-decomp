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

/** Partial receiver with a float at offset 0x48. */
struct FieldFloat48
{
    u8 pad[0x48];
    float value;
};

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

/** State bits of a board piece. */
struct FieldBoardPieceBits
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

class FieldVec4A;
class FieldVec4B;

/** View of a board piece as a clash's attacker or defender. */
struct FieldClashPieceView
{
    /**
     * @brief Capture the piece unless it already is: place the capture effect, post its script records and shatter it.
     * @param orientation Orientation for the effects.
     * @param position Position for the effects.
     */
    void capture(const FieldVec4A* orientation, const FieldVec4B* position);

    u8 pad00[0x10];
    LibUpdateList* owner;
    u8 pad14[4];
    FieldObject* actor;
    u32 kind;
    u8 pad20[0x10];
    float timer;
    u8 pad34[0xE];
    u8 capture_step;
    u8 pad43[2];
    s8 piece_type;
    u8 pad46;
    FieldBoardPieceBits state_bits;
};

/** View of a FieldPieceClash clash subclass: its pieces, its animation actor and its steps. */
class FieldPieceClashView : public FieldListObject
{
public:
    /**
     * @brief Count down the timer; after 90 ticks either place the effects or make two actor copies, and release the
     * node unless a script record is missing.
     */
    void update_clash2();

    /**
     * @brief Link two nodes, then make the controller's actor copy for them and post its script event.
     * @param first First linked node; its field object places the copy.
     * @param second Second linked node.
     */
    void link_clash2(FieldClashPieceView* first, FieldClashPieceView* second);

    /**
     * @brief Count down the timer; once the actor copy is ready, wait 80 ticks, then either place the effects or make a
     * second actor copy, and release the node.
     */
    void update_clash1();

    /**
     * @brief Link two nodes, then make the controller's actor copy for them and post its script event.
     * @param first First linked node; its field object places the copy.
     * @param second Second linked node.
     */
    void link_clash1(FieldClashPieceView* first, FieldClashPieceView* second);

    /**
     * @brief Count down the timer; once the actor copy is ready, wait 37 ticks, then either place the effects or make
     * two more actor copies, and release the node unless a script record is missing.
     */
    void update_clash0();

    /**
     * @brief Link two nodes, then make the controller's actor copy for them and post its script event.
     * @param first First linked node; its field object places the copy.
     * @param second Second linked node.
     */
    void link_clash0(FieldClashPieceView* first, FieldClashPieceView* second);

    u8 pad14[4];
    FieldCharacterActor* actor;
    u8 pad1c[0x14];
    FieldVec4A direction;
    FieldClashPieceView* attacker;
    FieldClashPieceView* defender;
    float timer;
    s8 step;
    u8 captures : 1;
    u8 flag1 : 1;
    u8 flag2 : 1;
    u8 flag3 : 1;
    u8 flag4 : 1;
    u8 flag5 : 1;
    u8 flag6 : 1;
    u8 flag7 : 1;
};

struct FieldBoardPieceMoveView
{
    u8 pad00[0x28];
    s32 opponent;
    u8 pad2C[4];
    float timer;
    u8 pad34[8];
    s16 heading_offset;
    s16 next_heading_offset;
    u8 clash_step;
    u8 move_step;
    u8 pad42[4];
    u8 next_square;
    u8 clashing : 1;
    u8 counter_clash : 1;
    u8 captured : 1;
    u8 impact_reached : 1;
    u8 moving : 1;
    u8 leaving : 1;
    u8 appearing : 1;
    u8 flag7 : 1;
};

/** View of a board square, with the actor standing on it. */
struct FieldBoardSquareView
{
    /**
     * @brief Place the target's actor at the target's position, either at once or by easing its list there.
     * @param keep_height Nonzero to keep the position's height; zero raises it by 25.
     * @param snap Nonzero to move the actor at once.
     */
    void return_actor(s32 keep_height, s32 snap);

    u8 unk00[0x18];
    FieldActor* actor;
    u8 unk1c[0x14];
    FieldVec4A position;
};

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

/** View of a board square or piece. */
class FieldBoardNodeView : public FieldListObject
{
public:
    /**
     * @brief Start a piece appearing: hide its actor, wait 10 ticks, and turn its square's actor to the square's
     *        heading.
     */
    void start_appearing();

    /**
     * @brief Remove a piece at once if it is captured or the removal is forced, otherwise start it leaving.
     * @param force Nonzero to remove the piece at once even when it isn't captured.
     * @param duration Delay before a leaving piece starts to fade.
     */
    void remove(s32 force, float duration);

    /**
     * @brief Read the next node in the list.
     * @return The next node, or the list's sentinel.
     */
    FieldBoardNodeView* get_next()
    {
        return static_cast<FieldBoardNodeView*>(next);
    }

    u8 unk14[4];
    void* actor;
    u32 kind;
    s8 key;
    u8 unk21[3];
    FieldBoardSquareView* square;
    u8 unk28[0xC];
    float leave_delay;
    float appear_delay;
    s16 heading_offset;
    u8 unk3e[5];
    u8 leave_step;
    u8 appear_step;
    u8 unk45[2];
    FieldBoardPieceBits state_bits;
    u8 unk48[0x1C];
    u8 marked;
};

/** View of the board game controller FieldBoardGame. */
struct FieldBoardGameView
{
    /**
     * @brief Find the first node with kind BOARD_KIND_SQUARE on the given square.
     * @param key Square key.
     * @return The node, or null when none matches.
     */
    FieldBoardNodeView* find_square(s8 key);

    /**
     * @brief Find the first node with kind BOARD_KIND_PIECE on the given square.
     * @param key Square key.
     * @return The node, or null when none matches.
     */
    FieldBoardNodeView* find_piece(s8 key);

    /**
     * @brief Remove every captured piece at once and start the others leaving.
     */
    void remove_pieces();

    /**
     * @brief Remove the piece on a square at once if it is captured or the removal is forced, otherwise start it leaving.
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
     * @brief Add a piece of a type on a square.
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
     * @brief Keep the square mask, then rebuild the square records: copy the single records and expand each grid triple (two
     *        corners and a column/row count) into cells with alternating flags.
     * @param records Source records, ended by one whose x is the largest float.
     * @param mask Optional per-square enable bytes for the setup.
     */
    void build_squares(FieldBoardSquareRecord* records, u32 mask);

    u8 pad00[0x20];
    FieldBoardNodeView sentinel;
    u8 pad88[0x10];
    FieldAnimatedActor* templates[0x1A];
    FieldBoardSquareRecord* square_records;
    u8 pad104[8];
    s8* pending_keys;
    float square_width;
    float square_depth;
    u8 pad118[8];
    s8 pending_counts[6];
    s8 piece_count;
    s8 columns;
    s8 rows;
    u8 pad129[3];
    u8 pieces_pending : 1;
    u8 pending_turned : 1;
    u8 unk12c_2 : 1;
    u8 use_resident_heap : 1;
    u8 unk12c_4_7 : 4;
    u8 pad12d[3];
    u32 square_mask;
    u8 pad134[5];
    s8 square_count;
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
    virtual void setup_model(LibObject1751A0* target);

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

/**
 * @brief Detach the object and add it to the resident release queue.
 * @param object Object to release.
 */
void detach_and_queue_release(void* object)
{
    lib_object_detach_owner(object);
    resident_enqueue_object(g_resident_release_queues, object);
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

/** Named actor with vtable D_15A6B0 in main data. Partial. */
class FieldPieceFragment : public FieldNamedActorBase
{
public:
    /** @brief Set type bit 0x8000. */
    FieldPieceFragment()
    {
        type_flags |= FIELD_TYPE_PIECE_FRAGMENT;
    }

    /** @brief Destroy the actor. */
    virtual ~FieldPieceFragment();

    /**
     * @brief Allocate through the Lib heap.
     * @param size Allocation size.
     * @return Storage or null.
     */
    static void* operator new(u32 size);

    u8 relative_matrix[0x40];
    FieldActor* owner_object;
    LibTransform* bound_transform;
};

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
            LibEntryManager* entries = static_cast<LibEntryManager*>(static_cast<FieldActor*>(actor)->scene);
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

                if (bind_piece_fragment(part, static_cast<FieldActor*>(actor), transform, name, 0.9f, 180.0f, 0))
                {
                    parts[count++] = part;
                    create_singleton_effects();
                    ((LibUpdateList*)g_field_context_ref->context->object_manager)->append_node(part, -1);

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
                    func_004CF640(&normal.x);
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
            static_cast<FieldActor*>(actor)->commands.append_node(new FieldAlphaFadeCommand(0.0f, 2, 60.0f), -1);
            static_cast<FieldActor*>(actor)->commands.append_node(new FieldWaitAlphaFadeCommand, -1);
            step = 2;
            timer = 60.0f;
        }

        break;
    case 2:
        if (timer <= 0.0f)
        {
            lib_object_detach_owner(this);
            release();
            static_cast<FieldActor*>(actor)->commands.append_node(new FieldRemoveActorCommand, -1);
            void* list = g_field_context_ref->context->object_manager;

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
void FieldPieceClashView::update_clash2()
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
                func_004CF640(&direction.x);
                FieldObject* target = defender->actor;
                FieldVec4B position(FieldVec4A(-50.0f, -190.0f, 0.0f, 1.0f));
                func_00433730(static_cast<LibTransformOwner*>(target->transform)->get_transform_matrix(), &position, &position);
                defender->capture(&direction, &position);
            }
            else
            {
                FieldBoardGame* controller;
                FieldCharacterActor* actor;
                FieldScript* script = reinterpret_cast<FieldScript*>(g_field_context_ref->context->script);
                controller = static_cast<FieldBoardGame*>(owner);
                s32 value = next_copy_id(controller);

                actor = controller->copy_actor(controller->templates[11], value);
                actor->set_position(&defender->actor->position);
                actor->rotation = defender->actor->rotation;
                FieldScriptRecord* record = reinterpret_cast<FieldScriptCommandState*>(script)->find_resource_record(0x3F8);

                if (!record)
                {
                    return;
                }

                post_actor_record(script, record, actor);
                value = next_copy_id(controller);

                this->actor = controller->copy_actor(controller->templates[12], value);
                this->actor->set_position(&this->actor->position);
                this->actor->rotation = defender->actor->rotation;
                record = reinterpret_cast<FieldScriptCommandState*>(script)->find_resource_record(0x3FA);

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
void FieldPieceClashView::link_clash2(FieldClashPieceView* first, FieldClashPieceView* second)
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
        FieldScript* script = reinterpret_cast<FieldScript*>(g_field_context_ref->context->script);
        FieldScriptRecord* record = reinterpret_cast<FieldScriptCommandState*>(script)->find_resource_record(second_side ? 0x40F : 0x40C);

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
void FieldPieceClashView::update_clash1()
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
                func_004CF640(&direction.x);
                FieldVec4B position(FieldVec4A(0.0f, -190.0f, 82.0f, 1.0f));
                func_00433730(static_cast<LibTransformOwner*>(defender->actor->transform)->get_transform_matrix(), &position, &position);
                defender->capture(&direction, &position);
            }
            else
            {
                FieldBoardGame* controller = static_cast<FieldBoardGame*>(owner);
                s32 value = next_copy_id(controller);

                FieldCharacterActor* actor = controller->copy_actor(controller->templates[11], value);
                actor->set_position(&defender->actor->position);
                actor->rotation = defender->actor->rotation;
                FieldScript* script = reinterpret_cast<FieldScript*>(g_field_context_ref->context->script);
                FieldScriptRecord* record = reinterpret_cast<FieldScriptCommandState*>(script)->find_resource_record(0x3F8);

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
void FieldPieceClashView::link_clash1(FieldClashPieceView* first, FieldClashPieceView* second)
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
        FieldScript* script = reinterpret_cast<FieldScript*>(g_field_context_ref->context->script);
        FieldScriptRecord* record = reinterpret_cast<FieldScriptCommandState*>(script)->find_resource_record(second_side ? 0x40E : 0x40B);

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
void FieldPieceClashView::update_clash0()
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
                func_004CF640(&direction.x);
                FieldObject* target = defender->actor;
                FieldVec4B position(FieldVec4A(0.0f, -190.0f, 82.0f, 1.0f));
                func_00433730(static_cast<LibTransformOwner*>(target->transform)->get_transform_matrix(), &position, &position);
                defender->capture(&direction, &position);
            }
            else
            {
                FieldBoardGame* controller;
                FieldCharacterActor* actor;
                FieldScript* script = reinterpret_cast<FieldScript*>(g_field_context_ref->context->script);
                controller = static_cast<FieldBoardGame*>(owner);
                s32 value = next_copy_id(controller);

                actor = controller->copy_actor(controller->templates[11], value);
                actor->set_position(&defender->actor->position);
                actor->rotation = defender->actor->rotation;
                FieldScriptRecord* record = reinterpret_cast<FieldScriptCommandState*>(script)->find_resource_record(0x3F8);

                if (!record)
                {
                    return;
                }

                post_actor_record(script, record, actor);
                value = next_copy_id(controller);

                actor = controller->copy_actor(controller->templates[12], value);
                actor->set_position(&this->actor->position);
                actor->rotation = defender->actor->rotation;
                record = reinterpret_cast<FieldScriptCommandState*>(script)->find_resource_record(0x3FA);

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
void FieldPieceClashView::link_clash0(FieldClashPieceView* first, FieldClashPieceView* second)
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
        FieldScript* script = reinterpret_cast<FieldScript*>(g_field_context_ref->context->script);
        FieldScriptRecord* record = reinterpret_cast<FieldScriptCommandState*>(script)->find_resource_record(second_side ? 0x40D : 0x3F9);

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

/** 64-byte rising cell of FieldCaptureSmokeGrid's grid. */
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
s32 FieldCaptureSmokeGrid::func_slot18(s32 capacity, void* output)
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

        FieldRisingCell15A800* cell = reinterpret_cast<FieldRisingCell15A800*>(cells + cursor * 64);
        bool alive = field_rising_cell_step(cell);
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
        LibClass174228* cell = 0;
        FieldVec4A origin = offset;
        func_00433730(anchor->get_transform_matrix(), &origin, &origin);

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
void FieldCaptureSmokeEffect::setup_model(LibObject1751A0* target)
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
void FieldBoardNodeView::start_appearing()
{
    appear_delay = 10.0f;
    FieldVec4B color = reinterpret_cast<FieldVec4B&>(static_cast<FieldObject*>(actor)->color);
    color.w = 0.0f;
    reinterpret_cast<FieldVec4B&>(static_cast<FieldObject*>(actor)->color) = color;
    static_cast<FieldObject*>(actor)->apply_blend_mode(reinterpret_cast<void*>(2));
    state_bits.appearing = 1;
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
void FieldBoardNodeView::remove(s32 force, float duration)
{
    if (state_bits.captured || force)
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
        state_bits.leaving = 1;
        leave_step = 0;
        leave_delay = duration;
    }
}

/**
 * @brief Start a piece moving to another square.
 * @param object Board piece.
 * @param square Square to move to.
 * @param heading_offset Heading offset to turn to, or -1 to keep the current one.
 * @param time Timer to start the move with.
 */
void start_piece_move(FieldBoardPieceMoveView* object, u8 square, s16 heading_offset, float time)
{
    object->moving = 1;

    if (heading_offset != -1)
    {
        object->next_heading_offset = heading_offset;
    }
    else
    {
        object->next_heading_offset = object->heading_offset;
    }

    object->next_square = square;
    object->move_step = 0;
    object->timer = time;
}

/**
 * @brief Capture the piece unless it already is: place the capture effect, post its script records and shatter it.
 * @param orientation Orientation for the effects.
 * @param position Position for the effects.
 */
void FieldClashPieceView::capture(const FieldVec4A* orientation, const FieldVec4B* position)
{
    if (state_bits.captured)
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
    func_00433730(static_cast<LibTransformOwner*>(this->actor->transform)->get_transform_matrix(), &point, &point);
    effect->position = point;
    g_update_list->append_node(effect, -1);
    bool first_side = !(kind & BOARD_KIND_SECOND);
    FieldBoardGame* controller = static_cast<FieldBoardGame*>(owner);
    s32 value = next_copy_id(controller);

    FieldCharacterActor* actor = controller->copy_actor(controller->templates[first_side ? 15 : 16], value);
    actor->set_position(&this->actor->position);
    FieldScript* script = reinterpret_cast<FieldScript*>(g_field_context_ref->context->script);
    FieldScriptRecord* record = reinterpret_cast<FieldScriptCommandState*>(script)->find_resource_record(first_side ? 0x3F6 : 0x3F7);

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
    state_bits.captured = 1;
    timer = 12.0f;
    capture_step = 0;
}

/**
 * @brief Start a piece clashing with an opponent, unless it is captured or already clashing.
 * @param object Board piece.
 * @param opponent Opposing piece.
 * @param counter Nonzero when this piece answers the other's clash.
 * @param time Timer to start the clash with.
 */
void start_piece_clash(FieldBoardPieceMoveView* object, s32 opponent, s32 counter, float time)
{
    if (object->captured || object->clashing)
    {
        return;
    }

    object->clashing = 1;
    object->counter_clash = counter;
    object->clash_step = 0;
    object->opponent = opponent;
    object->timer = time;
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
 * @brief Find the square with a key.
 * @param list Controller whose list is searched.
 * @param key Key to find.
 * @return The node, or null.
 */
static inline FieldBoardNodeView* find_node_key(FieldBoardGame* list, s8 key)
{
    FieldBoardNodeView* node = reinterpret_cast<FieldBoardNodeView*>(&list->sentinel);

    for (;;)
    {
        node = node->get_next();

        if (reinterpret_cast<FieldBoardNodeView*>(&list->sentinel) == node)
        {
            break;
        }

        if ((node->kind & BOARD_KIND_SQUARE) && key == node->key)
        {
            return node;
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
    direction = reinterpret_cast<const FieldVec4B&>(static_cast<FieldCharacterActor*>(other->actor)->position) -
                reinterpret_cast<const FieldVec4B&>(static_cast<FieldCharacterActor*>(node->actor)->position);
    direction.w = 1.0f;
    func_004CF640(&direction.x);
    direction.w = 0.0f;
    static_cast<FieldCharacterActor*>(node->actor)->face_direction(&direction, 0.5f);

    if (node->square)
    {
        static_cast<FieldCharacterActor*>(node->square->actor)->face_direction(&direction, 0.5f);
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
    FieldScript* script = reinterpret_cast<FieldScript*>(g_field_context_ref->context->script);
    FieldScriptRecord* record = reinterpret_cast<FieldScriptCommandState*>(script)->find_resource_record(first_side ? 0x3FB : 0x3FC);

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
        FieldVec4A position = static_cast<FieldCharacterActor*>(square->actor)->position;
        position.y -= 52.0f;
        static_cast<FieldCharacterActor*>(actor)->set_position(&position);
    }

    if (clashing)
    {
        FieldBoardPiece* partner;
        FieldScript* script = reinterpret_cast<FieldScript*>(g_field_context_ref->context->script);

        switch (clash_step)
        {
        case 0:
            if (timer <= 0.0f)
            {
                if (!counter_clash)
                {
                    face_node(this, opponent);
                    partner = opponent;
                    face_node(partner, this);
                }

                FieldScriptRecord* record = reinterpret_cast<FieldScriptCommandState*>(script)->find_resource_record(10000);

                if (!record)
                {
                    break;
                }

                script->select_packet(record->offset,
                                      (((s32)record->packet & 0xFF0000FF) << 8 | static_cast<FieldCharacterActor*>(actor)->object_id << 16) | 2);
                timer = 30.0f;
                clash_step = 1;
            }

            break;
        case 1:
            if (timer <= 0.0f)
            {
                reinterpret_cast<FieldBoardSquareView*>(square)->return_actor(1, 0);
                clash_step = 2;
            }

            break;
        case 2:
            if (!static_cast<FieldCharacterActor*>(actor)->is_moving())
            {
                clash_step = 3;
            }

            break;
        case 3:
        {
            FieldScriptRecord* record = reinterpret_cast<FieldScriptCommandState*>(script)->find_resource_record(g_piece_clash_records[piece_type * 4]);

            if (record)
            {
                script->select_packet(record->offset,
                                      (((s32)record->packet & 0xFF0000FF) << 8 | static_cast<FieldCharacterActor*>(actor)->object_id << 16) | 2);
            }

            timer = g_piece_clash_durations[piece_type * 4];
            clash_step = 4;
            impact_reached = false;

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
                        lib_find_named_entry(static_cast<LibEntryManager*>(static_cast<FieldCharacterActor*>(actor)->scene), g_smoke_anchor_name));

                    if (piece_type == 1)
                    {
                        place_smoke(smoke, FieldVec4A(0.0f, 0.0f, 60.0f, 1.0f), 60.0f, anchor);
                    }
                    else
                    {
                        place_smoke(smoke, FieldVec4A(-6.0f, 0.0f, 34.0f, 1.0f), 59.0f, anchor);
                    }

                    static_cast<FieldEffectList*>(g_field_context_ref->context->effects)->append_node(smoke, -1);
                    FieldPieceClash1* effect = new FieldPieceClash1;

                    if (!effect)
                    {
                        break;
                    }

                    owner->append_node(effect, -1);
                    effect->link(this, opponent);
                }

                impact_reached = false;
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
                if (!impact_reached && timer <= duration - 21.0f)
                {
                    impact_reached = 1;
                }

                break;
            case 1:
            case 4:
                if (!impact_reached && timer <= duration - 66.0f)
                {
                    impact_reached = 1;
                }

                break;
            }

            if (timer <= 0.0f)
            {
                reinterpret_cast<FieldBoardSquareView*>(square)->return_actor(0, 0);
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
                if (!counter_clash)
                {
                    partner = opponent;

                    if (!partner->captured && !partner->clashing)
                    {
                        partner->clashing = 1;
                        partner->counter_clash = 1;
                        partner->clash_step = 0;
                        partner->opponent = this;
                        partner->timer = 0.0f;
                    }
                }

                clashing = false;
            }

            break;
        case 6:
            if (timer <= 0.0f)
            {
                clashing = false;
            }

            break;
        }
    }

    if (moving)
    {
        switch (move_step)
        {
        case 0:
            if (timer <= 0.0f)
            {
                timer = 15.0f;

                if (!captured)
                {
                    spawn_marker(this);
                }

                move_step = 1;
                static_cast<FieldCharacterActor*>(actor)->commands.append_node(new FieldAlphaFadeCommand(0.0f, 2, 30.0f), -1);
                static_cast<FieldCharacterActor*>(actor)->commands.append_node(new FieldWaitAlphaFadeCommand, -1);
            }

            break;
        case 1:
            if (timer <= 0.0f)
            {
                reinterpret_cast<FieldBoardSquareView*>(square)->return_actor(1, 0);
                float angle = record_heading(static_cast<FieldBoardGame*>(owner), square->key, 0);
                update_heading((*reinterpret_cast<FieldBoardSquareView**>(&square))->actor, angle, 0.0f);
                timer = 15.0f;
                move_step = 2;
            }

            break;
        case 2:
            if (timer <= 0.0f)
            {
                FieldBoardGame* controller = static_cast<FieldBoardGame*>(owner);
                float angle = record_heading(controller, next_square, next_heading_offset);
                square = reinterpret_cast<FieldBoardSquare*>(find_node_key(controller, next_square));
                reinterpret_cast<FieldBoardSquareView*>(square)->return_actor(0, 0);
                update_heading(static_cast<FieldCharacterActor*>(square->actor), angle, 0.0f);
                update_heading(static_cast<FieldCharacterActor*>(actor), angle, 0.0f);
                key = next_square;
                static_cast<FieldCharacterActor*>(actor)->commands.append_node(new FieldAlphaFadeCommand(1.0f, 2, 30.0f), -1);
                static_cast<FieldCharacterActor*>(actor)->commands.append_node(new FieldWaitAlphaFadeCommand, -1);
                static_cast<FieldCharacterActor*>(actor)->commands.append_node(new FieldAlphaFadeCommand(1.0f, 0, 0.0f), -1);
                spawn_marker(this);
                timer = 30.0f;
                move_step = 3;
            }

            break;
        case 3:
            if (timer <= 0.0f)
            {
                captured = false;
                moving = false;
                heading_offset = next_heading_offset;
            }

            break;
        }
    }

    if (captured)
    {
        switch (capture_step)
        {
        case 0:
            if (timer <= 0.0f)
            {
                FieldVec4B velocity = static_cast<FieldCharacterActor*>(actor)->color;
                velocity.w = 0.0f;
                set_velocity(static_cast<FieldCharacterActor*>(actor), velocity);
                static_cast<FieldCharacterActor*>(actor)->apply_blend_mode((void*)2);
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
                update_heading(static_cast<FieldCharacterActor*>(square->actor), record_heading(static_cast<FieldBoardGame*>(owner), key, 0), 0.0f);
                reinterpret_cast<FieldBoardSquareView*>(square)->return_actor(1, 0);
                capture_step = 2;
            }

            break;
        case 2:
            break;
        }
    }

    if (leaving)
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

            if (!captured)
            {
                spawn_marker(this);
            }

            leave_step = 2;
            static_cast<FieldCharacterActor*>(actor)->commands.append_node(new FieldAlphaFadeCommand(0.0f, 2, 60.0f), -1);
            static_cast<FieldCharacterActor*>(actor)->commands.append_node(new FieldWaitAlphaFadeCommand, -1);
            break;
        case 2:
            if (timer <= 0.0f)
            {
                update_heading(static_cast<FieldCharacterActor*>(square->actor), record_heading(static_cast<FieldBoardGame*>(owner), key, 0), 0.5f);
                reinterpret_cast<FieldBoardSquareView*>(square)->return_actor(1, 0);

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

    if (appearing)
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

            FieldScript* script = reinterpret_cast<FieldScript*>(g_field_context_ref->context->script);
            FieldScriptRecord* record = reinterpret_cast<FieldScriptCommandState*>(script)->find_resource_record(piece_type + 0x3FD);

            if (!record)
            {
                break;
            }

            script->select_packet(record->offset, (((s32)record->packet & 0xFF0000FF) << 8 | static_cast<FieldCharacterActor*>(actor)->object_id << 16) | 2);
            appear_step = 1;
            timer = 2.0f;
            break;
        }
        case 1:
            if (timer <= 0.0f)
            {
                spawn_marker(this);
                reinterpret_cast<FieldBoardSquareView*>(square)->return_actor(0, 0);
                static_cast<FieldCharacterActor*>(actor)->commands.append_node(new FieldAlphaFadeCommand(1.0f, 2, 60.0f), -1);
                static_cast<FieldCharacterActor*>(actor)->commands.append_node(new FieldWaitAlphaFadeCommand, -1);
                static_cast<FieldCharacterActor*>(actor)->commands.append_node(new FieldAlphaFadeCommand(1.0f, 0, 0.0f), -1);
                appearing = false;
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
    /**
     * @brief Destroy the display object, then delete the owned object unless it is shared.
     */
    void func_002C7330();

    /**
     * @brief Release the receiver's objects, then queue the receiver for release.
     */
    void func_002C73C0();

    /**
     * @brief Count the delay down; once it has run out, run the handler its state flags pick.
     */
    void update_countdown();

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
 */
void FieldCountdown5C::func_002C7330()
{
    release_countdown_objects(this);
}

/**
 * @brief Release the receiver's objects, then queue the receiver for release.
 */
void FieldCountdown5C::func_002C73C0()
{
    release_countdown_objects(this);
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
    list->field_motion_track_append(&position, &second, &third, key);
}

/**
 * @brief Place the target's actor at the target's position, either at once or by easing its list there.
 * @param keep_height Nonzero to keep the position's height; zero raises it by 25.
 * @param snap Nonzero to move the actor at once.
 */
void FieldBoardSquareView::return_actor(s32 keep_height, s32 snap)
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
    list->reach_scale = 0.5f;
    actor->set_motion_state(1, 0.0f);
}

void func_3303A0(FieldCountdown5C* object);

void func_330580(FieldCountdown5C* object);

/**
 * @brief Count the delay down; once it has run out, run the handler its state flags pick.
 */
void FieldCountdown5C::update_countdown()
{
    if (countdown > 0.0f)
    {
        countdown -= g_frame_ticks;
    }
    else if (unk64 != 0)
    {
        func_3303A0(this);
    }
    else if (unk65_1)
    {
        func_330580(this);
    }
}

/** Partial receiver holding a registered object at offset 0x18. */
struct FieldRegistered18
{
    /**
     * @brief Remove the held object from the field context's list and forget it.
     */
    void release_object();

    u8 pad00[0x18];
    void* object;
};

/**
 * @brief Remove the held object from the field context's list and forget it.
 */
void FieldRegistered18::release_object()
{
    if (this->object != 0)
    {
        field_detach_and_release(g_field_context_ref->context->object_manager, this->object);
        this->object = 0;
    }
}

/**
 * @brief Find the first node with kind BOARD_KIND_SQUARE on the given square.
 * @param key Square key.
 * @return The node, or null when none matches.
 */
FieldBoardNodeView* FieldBoardGameView::find_square(s8 key)
{
    FieldBoardNodeView* node = &sentinel;

    for (;;)
    {
        node = node->get_next();

        if (&sentinel == node)
        {
            break;
        }

        if ((node->kind & BOARD_KIND_SQUARE) && key == node->key)
        {
            return node;
        }
    }

    return 0;
}

/**
 * @brief Find the first node with kind BOARD_KIND_PIECE on the given square.
 * @param object List to search.
 * @param key Square key.
 * @return The node, or null when none matches.
 */
static inline FieldBoardNodeView* find_fading_node(FieldBoardGameView* object, s8 key)
{
    FieldBoardNodeView* node = &object->sentinel;

    for (;;)
    {
        node = node->get_next();

        if (&object->sentinel == node)
        {
            break;
        }

        if ((node->kind & BOARD_KIND_PIECE) && key == node->key)
        {
            return node;
        }
    }

    return 0;
}

/**
 * @brief Find the first node with kind BOARD_KIND_PIECE on the given square.
 * @param key Square key.
 * @return The node, or null when none matches.
 */
FieldBoardNodeView* FieldBoardGameView::find_piece(s8 key)
{
    return find_fading_node(this, key);
}

void mark_matching_nodes(FieldBoardGameView* object)
{
    FieldBoardNodeView* node = &object->sentinel;

    for (;;)
    {
        node = node->get_next();

        if (&object->sentinel == node)
        {
            break;
        }

        if (node->kind & BOARD_KIND_SQUARE)
        {
            node->marked = 1;
        }
    }

    object->piece_count = 0;
}

/**
 * @brief Remove every captured piece at once and start the others leaving.
 */
void FieldBoardGameView::remove_pieces()
{
    FieldBoardNodeView* node = &sentinel;

    for (;;)
    {
        node = node->get_next();

        if (&sentinel == node)
        {
            break;
        }

        if (!(node->kind & BOARD_KIND_PIECE))
        {
            continue;
        }

        FieldBoardPieceBits* bits = &node->state_bits;

        if (bits->captured)
        {
            if (node->square != 0)
            {
                node->square->return_actor(1, 1);
            }

            void** held = &node->actor;

            if (*held != 0)
            {
                field_detach_and_release(g_field_context_ref->context->object_manager, *held);
                *held = 0;
            }

            node->release();
        }
        else
        {
            bits->leaving = 1;
            node->leave_step = 0;
            node->leave_delay = 0.0f;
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
void FieldBoardGameView::remove_piece(s8 key, s32 force, float duration)
{
    FieldBoardNodeView* node = find_fading_node(this, key);

    if (node == 0)
    {
        return;
    }

    piece_count--;

    if (node->state_bits.captured || force)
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
        node->state_bits.leaving = 1;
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
 * @brief Find the square with a key.
 * @param list List to search.
 * @param key Key to find.
 * @return The node, or null.
 */
static inline FieldBoardNodeView* find_key(FieldBoardGameView* list, s8 key)
{
    FieldBoardNodeView* node = &list->sentinel;

    for (;;)
    {
        node = node->get_next();

        if (&list->sentinel == node)
        {
            break;
        }

        if ((node->kind & BOARD_KIND_SQUARE) && key == node->key)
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
static inline FieldCharacterActor* copy_slot_actor(FieldBoardGameView* list, s8 slot, u32 value)
{
    return reinterpret_cast<FieldBoardGame*>(list)->copy_actor(list->templates[slot], value);
}

/**
 * @brief Add the pieces of each of the six piece types on their squares.
 * @param type_counts Number of pieces of each type.
 * @param squares Square keys of all the pieces, type by type.
 * @param turned Nonzero to turn the pieces round.
 */
void FieldBoardGameView::add_pieces(const s8* type_counts, const s8* squares, s32 turned)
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

extern ResidentHeap* D_001B6698;

/** Node kind table entry, one per slot. */
struct FieldSlotKind
{
    u32 flags;
    u32 unk04;
};

extern FieldSlotKind g_board_template_kinds[];

void func_32FDF0(FieldBoardNodeView* node, u8 flag);

/**
 * @brief Add a piece of a type on a square: copy the type's template with the next object ID above every listed
 *        actor's, park it off the board beside the square, and stand a new piece on the square.
 * @param type Piece type, 0-5.
 * @param square Square key.
 * @param turned Nonzero to turn the piece round.
 */
void FieldBoardGameView::add_piece(s8 type, s8 square, s32 turned)
{
    piece_count++;
    FieldBoardNodeView* node = &sentinel;
    u32 value = BOARD_ID_FIRST;

    for (;;)
    {
        node = node->get_next();

        if (&sentinel == node)
        {
            break;
        }

        u32 next = static_cast<FieldCharacterActor*>(node->actor)->object_id;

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
        D_001B6698 = static_cast<ResidentHeap*>(g_field_context_ref->context->resident_heap);
    }

    FieldBoardPiece* added = new FieldBoardPiece;

    if (use_resident_heap)
    {
        D_001B6698 = static_cast<ResidentHeap*>(g_field_context_ref->context->field_heap);
    }

    if (added)
    {
        reinterpret_cast<FieldUpdateList*>(&sentinel)->append_node(added, -1);
        FieldBoardNodeView* found = find_key(this, square);
        FieldBoardNodeView* fresh = reinterpret_cast<FieldBoardNodeView*>(added);
        fresh->actor = actor;
        fresh->kind = kind;
        fresh->key = square;
        fresh->heading_offset = angle;

        switch (fresh->kind)
        {
        case BOARD_KIND_PIECE | BOARD_KIND_TYPE0:
            fresh->unk45[0] = 0;
            break;
        case BOARD_KIND_PIECE | BOARD_KIND_TYPE1:
            fresh->unk45[0] = 1;
            break;
        case BOARD_KIND_PIECE | BOARD_KIND_TYPE2:
            fresh->unk45[0] = 2;
            break;
        case BOARD_KIND_PIECE | BOARD_KIND_SECOND | BOARD_KIND_TYPE0:
            fresh->unk45[0] = 3;
            break;
        case BOARD_KIND_PIECE | BOARD_KIND_SECOND | BOARD_KIND_TYPE1:
            fresh->unk45[0] = 4;
            break;
        case BOARD_KIND_PIECE | BOARD_KIND_SECOND | BOARD_KIND_TYPE2:
            fresh->unk45[0] = 5;
            break;
        }

        fresh->square = reinterpret_cast<FieldBoardSquareView*>(found);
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
void FieldBoardGameView::queue_pieces(const s8* type_counts, const s8* squares, s32 turned)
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
void FieldBoardGameView::build_squares(FieldBoardSquareRecord* records, u32 mask)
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
        D_001B6698 = static_cast<ResidentHeap*>(g_field_context_ref->context->resident_heap);
    }

    FieldCharacterActor* actor = new FieldCharacterActor;

    if (use_resident_heap)
    {
        D_001B6698 = static_cast<ResidentHeap*>(g_field_context_ref->context->field_heap);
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
    ((LibUpdateList*)g_field_context_ref->context->object_manager)->append_node(actor, -1);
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
static inline bool is_dark_square(FieldBoardNodeView* node)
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
static inline FieldBoardNodeView* list_end(FieldBoardGame* list)
{
    // TODO: The local is needed; returned directly, the end copy is coloured after the kind.
    FieldBoardNodeView* end = reinterpret_cast<FieldBoardNodeView*>(&list->sentinel);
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

    ResidentContextScript* script = context->script;

    if (!(turn_delay <= 0.0f))
    {
        turn_delay -= ticks;

        if (board_ready && !pieces_pending)
        {
            update_nodes();
        }

        return;
    }

    FieldTurnEntry4* entry =
        reinterpret_cast<FieldTurnEntry4*>(resident_find_entry(resident_get_entry_table(resident_get_system()), 4));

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

            FieldAnimatedActor* head = static_cast<FieldAnimatedActor*>(g_field_context_ref->context->object_manager);
            FieldAnimatedActor* node = head;

            for (;;)
            {
                node = static_cast<FieldAnimatedActor*>(node->next);

                if (head == node)
                {
                    break;
                }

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
                    D_001B6698 = static_cast<ResidentHeap*>(g_field_context_ref->context->resident_heap);
                }

                FieldBoardSquare* added = new FieldBoardSquare;

                if (use_resident_heap)
                {
                    D_001B6698 = static_cast<ResidentHeap*>(g_field_context_ref->context->field_heap);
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
                FieldScriptRecord* posted = reinterpret_cast<FieldScriptCommandState*>(script)->find_resource_record(0x403 + (record->flag0 != 0));

                if (posted)
                {
                    post_actor_record(reinterpret_cast<FieldScript*>(script), posted, actor);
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

            FieldBoardNodeView* node = reinterpret_cast<FieldBoardNodeView*>(&sentinel);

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

                FieldCharacterActor* actor = static_cast<FieldCharacterActor*>(node->actor);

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
            entry->unkac = (entry->unkac & ~0x80) | 0x80;
            board_ready = 1;
            break;
        }
        }

        return;
    }

    if (pieces_pending)
    {
        ResidentContextScript* poster = g_field_context_ref->context->script;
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
                    D_001B6698 = static_cast<ResidentHeap*>(g_field_context_ref->context->resident_heap);
                }

                FieldBoardPiece* added = new FieldBoardPiece;

                if (use_resident_heap)
                {
                    D_001B6698 = static_cast<ResidentHeap*>(g_field_context_ref->context->field_heap);
                }

                if (!added)
                {
                    return;
                }

                s8 key = pending_keys[key_index];
                FieldBoardNodeView* found = find_node_key(this, key);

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

                added->square = reinterpret_cast<FieldBoardSquare*>(found);
                reinterpret_cast<FieldBoardSquareView*>(found)->return_actor(0, 1);
                append_node(added, -1);

                if (j)
                {
                    FieldScriptRecord* posted =
                        reinterpret_cast<FieldScriptCommandState*>(poster)->find_resource_record(g + 0x3FD);

                    if (!posted)
                    {
                        break;
                    }

                    post_actor_record(reinterpret_cast<FieldScript*>(poster), posted, actor);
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
                reinterpret_cast<FieldScriptCommandState*>(script)->find_resource_record(unk12B + (unk13A * 5 + 0x42E));

            if (posted)
            {
                reinterpret_cast<FieldScript*>(script)->select_packet(posted->offset, posted->packet);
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
                reinterpret_cast<FieldScriptCommandState*>(script)->find_resource_record(unk12B + (unk13A * 5 + 0x42E));

            if (posted)
            {
                reinterpret_cast<FieldScript*>(script)->select_packet(posted->offset, posted->packet);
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

void decrease_by_time_step(FieldFloat48* object)
{
    if (object->value > 0.0f)
    {
        object->value -= g_frame_ticks;
    }
}

/** @brief Destroy the object. */
FieldCaptureSmokeGrid::~FieldCaptureSmokeGrid()
{
}

int func_002C9660(void* object)
{
    return 3;
}

void func_002C9670(FieldState28* object)
{
    object->unk28 = 0;
}

void func_002C9680(void* object)
{
}

float func_002C9690(void* object)
{
    return 2500.0f;
}

int func_002C96B0(void* object)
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

                FieldGridFrameMotion* state = &reinterpret_cast<FieldGridCell15AB58*>(this->cells)[index].motion;
                vu0_load_grid_frame_vectors(&state->value, &state->rate);
                index++;
                ee_prefetch(&reinterpret_cast<FieldGridCell15AB58*>(this->cells)[index]);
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

                FieldGridFrameMotion* state = &reinterpret_cast<FieldGridCell15AB58*>(this->cells)[index].motion;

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
                ee_prefetch(&reinterpret_cast<FieldGridCell15AB58*>(this->cells)[index]);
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

                FieldGridFrameMotion* state = &reinterpret_cast<FieldGridCell15AB58*>(this->cells)[index].motion;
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
                ee_prefetch(&reinterpret_cast<FieldGridCell15AB58*>(this->cells)[index]);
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

                FieldGridFrameMotion* state = &reinterpret_cast<FieldGridCell15AB58*>(this->cells)[index].motion;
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
                ee_prefetch(&reinterpret_cast<FieldGridCell15AB58*>(this->cells)[index]);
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

void func_002CA150(FieldSelector* object, const u8* value, void* context)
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

void* func_002CA190(void* object)
{
    return 0;
}

void func_002CA1A0(void* object)
{
}

float func_002CA1B0(void* object)
{
    return 100.0f;
}

void func_002CA1C0(void* object)
{
}

void func_002CA1D0(void* object)
{
}

void func_002CA1E0(void* object)
{
}

void func_002CA1F0(void* object)
{
}

void func_002CA200(void* object)
{
}

void func_002CA210(void* object)
{
}

int func_002CA220(void* object)
{
    return 0;
}

void func_002CA230(void* object)
{
}

void func_002CA240(void* object)
{
}

void func_002CA250(void* object)
{
}

int func_002CA260(void* object)
{
    return 0;
}

void func_002CA270(void* object)
{
}

void func_002CA280(void* object)
{
}

void func_002CA290(void* object)
{
}

void func_002CA2A0(void* object)
{
}

void func_002CA2B0(void* object)
{
}

int func_002CA2C0(void* object)
{
    return 0;
}

void func_002CA2D0(void* object)
{
}

int func_002CA2E0(void* object)
{
    return 0;
}

void func_002CA2F0(void* object)
{
}

float func_002CA300(void* object)
{
    return 0.0f;
}

void func_002CA310(void* object)
{
}

void func_002CA320(void* object)
{
}

int func_002CA330(void* object)
{
    return 0;
}

void func_002CA340(void* object)
{
}

int func_002CA350(void* object)
{
    return 0;
}

void func_002CA360(void* object)
{
}

float func_002CA370(void* object)
{
    return 0.0f;
}

void func_002CA380(void* object)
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

void* func_002CA3F0(FieldTable14* object, u32 index) { return object->entries + index * 0x40; }

void* func_002CA400(FieldGrid20* object, u32 column, u32 row) { return object->entries + (column * (object->rows - 1) + row) * 0x40; }

u32 FieldWord1C::get_capture_smoke_live_cells() const
{ return value; }

u32 FieldWord0C::get_capture_smoke_row_count() const
{ return value; }

u32 FieldWord10::get_capture_smoke_column_count() const
{ return value; }

int func_002CA450(void* object) { return 1; }

bool FieldWord14::has_capture_smoke_storage() const
{ return value != 0; }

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
    unk30 = 60.0f;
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

float func_002CABA0(void* object) { return 1.0f; }
