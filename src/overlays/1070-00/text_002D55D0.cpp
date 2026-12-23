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

/**
 * @brief Return a vector, or a zeroed fallback when it is missing.
 * @param vector Optional vector.
 * @param zero Storage for the zero vector.
 * @return The vector, or zero after clearing it.
 */
static inline const FieldVec4A* track_vector(const FieldVec4A* vector, FieldVec4A* zero)
{
    if (!vector)
    {
        zero->x = 0.0f;
        zero->y = 0.0f;
        zero->z = 0.0f;
        zero->w = 0.0f;
        return zero;
    }

    return vector;
}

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


extern void* __vt__7LibLink;
extern u8 D_16CF78[];
extern u8 D_16D0B0[];
extern u8 D_1755D0[];
extern u8 D_1752C0[];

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

/** Partial callback interface with methods at offsets 0x64 through 0x70. */
class FieldCallbackDispatch70
{
public:
    virtual void slot8();

    virtual void slotc();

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

    virtual void slot58();

    virtual void slot5c();

    virtual void slot60();

    virtual void slot64();

    virtual void slot68();

    virtual void slot6c();

    virtual void slot70();

    virtual void slot74();

    virtual void slot78();

    virtual float slot7c();
};

extern u8 D_1752A0[];
extern u8 D_1752B0[];
extern u8 D_175290[];
extern u8 D_175280[];
extern u8 D_175270[];
extern float D_001B66B4;
extern void* D_001B6620;

void func_121E80(void* owner, void* object);

typedef struct PackedModePair
{
    u8 lowMode : 4;
    u8 highMode : 4;
    u8 hasModeFour : 1;
    u8 unk01_1_7 : 7;
} PackedModePair;

typedef struct PackedModesOwner
{
    u8 unk00[0x22];
    PackedModePair at22;
    u8 unk24[0x1E];
    PackedModePair at42;
    u8 unk44[0xE];
    PackedModePair at52;
} PackedModesOwner;

typedef struct FloatKeyScanEntry_text_002D55D0_08
{
    float key00;
    u8 unk04[0x4];
} FloatKeyScanEntry_text_002D55D0_08;

typedef struct FloatKeyScanOwner_text_002D55D0_08
{
    u8 unk00[0x4];
    FloatKeyScanEntry_text_002D55D0_08* entries;
    u8 unk08[0x10];
    s16 count18;
    u8 unk1a[0xE];
    s16 count28;
    u8 unk2a[0xE];
    s16 count38;
    u8 unk3a[0xE];
    s16 count48;
} FloatKeyScanOwner_text_002D55D0_08;

typedef struct FloatKeyScanEntry_text_002D55D0_10
{
    float key00;
    u8 unk04[0x8];
    float key0c;
} FloatKeyScanEntry_text_002D55D0_10;

typedef struct FloatKeyScanOwner_text_002D55D0_10
{
    u8 unk00[0x4];
    FloatKeyScanEntry_text_002D55D0_10* entries;
    u8 unk08[0x10];
    s16 count18;
    u8 unk1a[0xE];
    s16 count28;
    u8 unk2a[0xE];
    s16 count38;
    u8 unk3a[0xE];
    s16 count48;
} FloatKeyScanOwner_text_002D55D0_10;

typedef struct FloatKeyScanEntry_text_002D55D0_20
{
    float key00;
    u8 unk04[0x8];
    float key0c;
    u8 unk10[0x10];
} FloatKeyScanEntry_text_002D55D0_20;

typedef struct FloatKeyScanOwner_text_002D55D0_20
{
    u8 unk00[0x4];
    FloatKeyScanEntry_text_002D55D0_20* entries;
    u8 unk08[0x10];
    s16 count18;
    u8 unk1a[0xE];
    s16 count28;
    u8 unk2a[0xE];
    s16 count38;
    u8 unk3a[0xE];
    s16 count48;
} FloatKeyScanOwner_text_002D55D0_20;

typedef struct FloatKeyScanEntry_text_002D55D0_30
{
    float key00;
    u8 unk04[0x8];
    float key0c;
    u8 unk10[0x20];
} FloatKeyScanEntry_text_002D55D0_30;

typedef struct FloatKeyScanOwner_text_002D55D0_30
{
    u8 unk00[0x4];
    FloatKeyScanEntry_text_002D55D0_30* entries;
    u8 unk08[0x10];
    s16 count18;
    u8 unk1a[0xE];
    s16 count28;
    u8 unk2a[0xE];
    s16 count38;
    u8 unk3a[0xE];
    s16 count48;
} FloatKeyScanOwner_text_002D55D0_30;

FieldVectorHistory::FieldVectorHistory()
{
    unk00 = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
}

/**
 * @brief Store a value and key in the two-entry history and count it, up to two.
 * @param key Key to store.
 * @param value Value to store.
 */
void FieldVectorHistory::push_sample(float key, const FieldVec4A* value)
{
    values[next_index] = *value;
    keys[next_index] = key;

    if (++next_index >= 2)
    {
        next_index = 0;
    }

    if (++sample_count > 2)
    {
        sample_count = 2;
    }
}

/**
 * @brief Initialize the secondary receiver pointer and return the object.
 * @param object Receiver to initialize.
 * @return The initialized receiver.
 */
FieldPointerAt10* func_002D56A0(FieldPointerAt10* object)
{
    func_002D66B0(object);
    object->unk10 = D_1752C0;
    *(void**)object = 0;
    return object;
}

s32 FieldVectorKeyTrack::append_key_impl(const FieldVec4A* value, float key)
{
    if (keys == 0)
    {
        return 0;
    }

    if (state.key_count >= state.key_capacity)
    {
        return 0;
    }

    static_cast<FieldVectorKey*>(keys)[state.key_count].value = *value;
    static_cast<FieldVectorKey*>(keys)[state.key_count].value.w = key;
    state.span = key - static_cast<FieldVectorKey*>(keys)[0].value.w;
    state.segment_lower = -1;
    state.segment_upper = -1;
    state.key_count++;
    return 1;
}

s32 FieldVectorKeyTrack::set_key_impl(s32 index, float key, const FieldVec4A* value)
{
    if (keys == 0)
    {
        return 0;
    }

    if (index >= state.key_capacity)
    {
        return 0;
    }

    static_cast<FieldVectorKey*>(keys)[index].value = *value;
    static_cast<FieldVectorKey*>(keys)[index].value.w = key;

    if (index == state.key_count - 1)
    {
        state.span = key - static_cast<FieldVectorKey*>(keys)[0].value.w;
    }

    state.segment_lower = -1;
    state.segment_upper = -1;
    return 1;
}

s32 FieldVectorKeyTrack::read_key(s32 index, float* key, FieldVec4B* value, FieldVec4B* first, FieldVec4B* second) const
{
    if (keys == 0)
    {
        return 0;
    }

    if (index >= state.key_capacity)
    {
        return 0;
    }

    if (key)
    {
        *key = static_cast<FieldVectorKey*>(keys)[index].value.w;
    }

    if (value)
    {
        *value = static_cast<const FieldVectorKey*>(keys)[index].value;
    }

    return 1;
}

/** Receiver field initialized by func_002D5890 before resetting its sequence. */
struct FieldSequenceResetReceiver
{
    u8 unk00[0xB0];
    FieldVec4B value;
};

/**
 * @brief Clear the receiver's vector and reset its sequence state.
 * @param object Receiver whose vector and sequence state are reset.
 */
void func_002D5890(FieldSequenceResetReceiver* object)
{
    object->value = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    func_002D78D0((FieldSequenceState40*)object);
}

/**
 * @brief Add the first three components of two vectors.
 * @param left First vector.
 * @param right Vector to add.
 * @return left plus right, keeping left's fourth component.
 */
static inline FieldVec4B sum(const FieldVec4B& left, const FieldVec4B& right)
{
    FieldVec4B value(left);
    value.x += right.x;
    value.y += right.y;
    value.z += right.z;
    return value;
}

/**
 * @brief Return a keyframe's key.
 * @param entry Keyframe.
 * @return The key, stored in the value's fourth component.
 */
static inline float key_of(const FieldHermiteVectorKey* entry)
{
    return entry->value.w;
}

/**
 * @brief Return a track's last keyframe.
 * @param track Track with at least one keyframe.
 * @return The last keyframe.
 */
static inline FieldHermiteVectorKey& last_entry(FieldHermiteVectorTrackBase* track)
{
    return static_cast<FieldHermiteVectorKey*>(track->keys)[track->state.key_count - 1];
}

/**
 * @brief Scale all four components of a vector.
 * @param scale Factor to multiply by.
 * @param vector Vector to scale.
 * @return The scaled vector.
 */
static inline FieldVec4B scaled(float scale, const FieldVec4B& vector)
{
    FieldVec4B value(vector);
    return value *= scale;
}

/**
 * @brief Subtract the first three components of one vector from another.
 * @param left Vector to subtract from.
 * @param right Vector to subtract.
 * @return left minus right, keeping left's fourth component.
 */
static inline FieldVec4B difference(const FieldVec4B& left, const FieldVec4B& right)
{
    FieldVec4B value(left);
    value.x -= right.x;
    value.y -= right.y;
    value.z -= right.z;
    return value;
}

#pragma push
#pragma inline_depth(5)
/**
 * @brief Evaluate the track at a key, extrapolating past either end, and cache the value and its change per frame.
 * @param key Evaluation key.
 * @return Evaluated vector.
 */
FieldVec4A FieldHermiteVectorTrack::evaluate(float key)
{
    s32 lower;
    s32 upper;
    float wrapped_key;
    u8 extrapolate;
    FieldVec4B result;

    if (!keys || !state.key_count)
    {
        return FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    }

    if (state.search_index >= state.key_capacity)
    {
        state.search_index = 0;
    }

    if (state.key_count == 1 && (!(key < static_cast<FieldHermiteVectorKey*>(keys)[0].value.w) || state.before_mode != LIB_TRACK_END_USE_PRE_START_KEY))
    {
        return *reinterpret_cast<FieldVec4A*>(&static_cast<FieldHermiteVectorKey*>(keys)[0].value);
    }

    extrapolate = 0;

    if (key < static_cast<FieldHermiteVectorKey*>(keys)[0].value.w && state.before_mode == LIB_TRACK_END_USE_PRE_START_KEY)
    {
        upper = 0;
        wrapped_key = key;
        lower = -1;
    }
    else
    {
        wrapped_key = update_cycle_count(key);

        if (state.cycle_count)
        {
            if (state.before_mode == LIB_TRACK_END_HOLD && state.cycle_count < 0)
            {
                return *reinterpret_cast<FieldVec4A*>(&static_cast<FieldHermiteVectorKey*>(keys)[0].value);
            }

            if (state.after_mode == LIB_TRACK_END_HOLD && state.cycle_count > 0)
            {
                return *reinterpret_cast<FieldVec4A*>(&static_cast<FieldHermiteVectorKey*>(keys)[state.key_count - 1].value);
            }
        }

        extrapolate = find_surrounding_keys(wrapped_key, &lower, &upper);

        if (extrapolate)
        {
            wrapped_key = key;
        }
    }

    if (!extrapolate)
    {
        if (state.segment_lower != lower || state.segment_upper != upper)
        {
            state.segment_lower = lower;
            state.segment_upper = upper;
            FieldHermiteVectorKey* first = lower >= 0 ? static_cast<FieldHermiteVectorKey*>(keys) + lower : &single_key;
            s32 last = state.key_count - 1;

            if (upper == last && ((!(key < static_cast<FieldHermiteVectorKey*>(keys)[0].value.w) && state.after_mode == LIB_TRACK_END_CYCLE_TO_FIRST) ||
                                  (key < static_cast<FieldHermiteVectorKey*>(keys)[0].value.w && state.before_mode == LIB_TRACK_END_CYCLE_TO_FIRST)))
            {
                FieldHermiteVectorKey* entries = static_cast<FieldHermiteVectorKey*>(keys);
                FieldHermiteVectorKey* second = entries + upper;
                segment.set_segment(first->value.w, second->value.w, reinterpret_cast<const FieldVec4A*>(&first->value),
                                      reinterpret_cast<const FieldVec4A*>(&first->out_tangent), reinterpret_cast<const FieldVec4A*>(&entries[0].value),
                                      reinterpret_cast<const FieldVec4A*>(&entries[0].in_tangent));
            }
            else if (lower < upper)
            {
                FieldHermiteVectorKey* second = static_cast<FieldHermiteVectorKey*>(keys) + upper;
                segment.set_segment(first->value.w, second->value.w, reinterpret_cast<const FieldVec4A*>(&first->value),
                                      reinterpret_cast<const FieldVec4A*>(&first->out_tangent), reinterpret_cast<const FieldVec4A*>(&second->value),
                                      reinterpret_cast<const FieldVec4A*>(&second->in_tangent));
            }
            else
            {
                FieldHermiteVectorKey* second = static_cast<FieldHermiteVectorKey*>(keys) + last;
                segment.set_segment(first->value.w, second->value.w, reinterpret_cast<const FieldVec4A*>(&first->value),
                                      reinterpret_cast<const FieldVec4A*>(&first->out_tangent), reinterpret_cast<const FieldVec4A*>(&second->value),
                                      reinterpret_cast<const FieldVec4A*>(&second->in_tangent));
            }
        }

        result = lib_vector_segment_interpolate(&segment, wrapped_key);

        if (state.cycle_count && ((state.before_mode == LIB_TRACK_END_OFFSET_CYCLE && state.cycle_count < 0) ||
            (state.after_mode == LIB_TRACK_END_OFFSET_CYCLE && state.cycle_count > 0)))
        {
            FieldVec4B delta =
                difference(static_cast<FieldHermiteVectorKey*>(keys)[state.key_count - 1].value, static_cast<FieldHermiteVectorKey*>(keys)[0].value);
            result += scaled((float)state.cycle_count, delta);
        }
    }
    else
    {
        FieldVec4B slope;

        if (wrapped_key < key)
        {
            slope = scaled(1.0f / (last_entry(this).value.w - key_of(static_cast<FieldHermiteVectorKey*>(keys) + (state.key_count - 2))),
                           static_cast<FieldHermiteVectorKey*>(keys)[state.key_count - 1].in_tangent);
            result = sum(static_cast<FieldHermiteVectorKey*>(keys)[state.key_count - 1].value, scaled(key - last_entry(this).value.w, slope));
        }
        else
        {
            slope = scaled(1.0f / (key_of(static_cast<FieldHermiteVectorKey*>(keys) + 1) - key_of(static_cast<FieldHermiteVectorKey*>(keys))),
                           static_cast<FieldHermiteVectorKey*>(keys)[0].out_tangent);
            result = sum(static_cast<FieldHermiteVectorKey*>(keys)[0].value, scaled(key - static_cast<FieldHermiteVectorKey*>(keys)[0].value.w, slope));
        }
    }

    rate = scaled(g_inverse_frame_ticks, difference(result, last_value));
    last_value = result;
    return *reinterpret_cast<FieldVec4A*>(&result);
}
#pragma pop

/**
 * @brief Append a keyframe.
 * @param value Keyframe value.
 * @param in_tangent Tangent arriving at the key.
 * @param out_tangent Tangent leaving the key.
 * @param key Sort key.
 * @return Nonzero when the keyframe was stored.
 */
bool LibVectorCurveTrack::append_curve_key(const FieldVec4A* value, const FieldVec4A* in_tangent, const FieldVec4A* out_tangent, float key)
{
    if (key_array == 0)
    {
        return 0;
    }

    if (state.key_count >= state.key_capacity)
    {
        return 0;
    }

    static_cast<LibVectorCurveTrackKey*>(key_array)[state.key_count].value = *value;
    static_cast<LibVectorCurveTrackKey*>(key_array)[state.key_count].in_tangent = *in_tangent;
    static_cast<LibVectorCurveTrackKey*>(key_array)[state.key_count].out_tangent = *out_tangent;
    static_cast<LibVectorCurveTrackKey*>(key_array)[state.key_count].value.w = key;
    state.span = key - static_cast<LibVectorCurveTrackKey*>(key_array)[0].value.w;
    state.key_count++;
    return 1;
}

void FieldHermiteVectorTrack::add_key(const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key)
{
    FieldVec4A zero_first;
    FieldVec4A zero_second;
    second = track_vector(second, &zero_second);
    first = track_vector(first, &zero_first);
    add_tangent_key(value, first, second, key);
}

/**
 * @brief Replace an indexed keyframe.
 * @param index Keyframe index.
 * @param key Sort key.
 * @param value Keyframe value.
 * @param in_tangent Tangent arriving at the key.
 * @param out_tangent Tangent leaving the key.
 * @return Nonzero when the keyframe was stored.
 */
bool LibVectorCurveTrack::replace_curve_key(s32 index, float key, const FieldVec4A* value, const FieldVec4A* in_tangent, const FieldVec4A* out_tangent)
{
    if (key_array == 0)
    {
        return 0;
    }

    if (index >= state.key_capacity)
    {
        return 0;
    }

    static_cast<LibVectorCurveTrackKey*>(key_array)[index].value = *value;
    static_cast<LibVectorCurveTrackKey*>(key_array)[index].in_tangent = *in_tangent;
    static_cast<LibVectorCurveTrackKey*>(key_array)[index].out_tangent = *out_tangent;
    static_cast<LibVectorCurveTrackKey*>(key_array)[index].value.w = key;

    if (index == state.key_count - 1)
    {
        state.span = key - static_cast<LibVectorCurveTrackKey*>(key_array)[0].value.w;
    }

    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002D55D0", func_002D6240);


s32 FieldHermiteVectorTrack::set_key(s32 index, float key, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second)
{
    FieldVec4A zero_first;
    FieldVec4A zero_second;
    second = track_vector(second, &zero_second);
    first = track_vector(first, &zero_first);
    return set_tangent_key(index, key, value, first, second);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002D55D0", func_002D6320);

/**
 * @brief Read an indexed keyframe.
 * @param index Keyframe index.
 * @param key Receives the sort key.
 * @param value Receives the value.
 * @param first Receives the first auxiliary vector.
 * @param second Receives the second auxiliary vector.
 * @return One when the index is within the capacity, otherwise zero.
 */
s32 LibVectorCurveTrack::read_key(s32 index, float* key, void* value, void* first, void* second) const
{
    if (key_array == 0)
    {
        return 0;
    }

    if (index >= state.key_capacity)
    {
        return 0;
    }

    if (key)
    {
        *key = static_cast<const LibVectorCurveTrackKey*>(key_array)[index].value.w;
    }

    if (value)
    {
        *static_cast<FieldVec4B*>(value) = static_cast<const LibVectorCurveTrackKey*>(key_array)[index].value;
    }

    if (first)
    {
        *static_cast<FieldVec4B*>(first) = static_cast<const LibVectorCurveTrackKey*>(key_array)[index].in_tangent;
    }

    if (second)
    {
        *static_cast<FieldVec4B*>(second) = static_cast<const LibVectorCurveTrackKey*>(key_array)[index].out_tangent;
    }

    return 1;
}

/** @brief Reset to a single zero keyframe at key zero. */
void LibVectorCurveTrack::reset_keys()
{
    FieldVec4A zero(0.0f, 0.0f, 0.0f, 0.0f);
    set_single_key(&zero, &zero, &zero, 0.0f);
}

void func_002D64B0(const void* object, void* result)
{
    *(FieldVec4B*)result = *(const FieldVec4A*)((const u8*)object + 0xC0);
}

/**
 * @brief Subtract the first three components.
 * @param left Vector to subtract from.
 * @param right Vector to subtract.
 * @return Difference, keeping the left vector's fourth component.
 */
static inline FieldVec4A sequence_difference(const FieldVec4B& left, const FieldVec4B& right)
{
    FieldVec4A value;
    *(unsigned __int128*)&value = *(const unsigned __int128*)&left;
    value.x -= right.x;
    value.y -= right.y;
    value.z -= right.z;
    return value;
}

/**
 * @brief Return a FieldHermiteVectorTrackBase keyframe.
 * @param object Track.
 * @param index Entry index.
 * @return Entry.
 */
static inline const FieldHermiteVectorKey* track_entry(const FieldHermiteVectorTrackBase* object, s32 index)
{
    return &static_cast<const FieldHermiteVectorKey*>(object->keys)[index];
}

/**
 * @brief Return the difference between the endpoint vectors.
 * @param output Receives the difference; unchanged when there are no entries.
 */
void FieldHermiteVectorTrackBase::get_total_change(FieldVec4B* output) const
{
    if (keys != 0)
    {
        *output = sequence_difference(track_entry(this, state.key_count - 1)->value, track_entry(this, 0)->value);
    }
}

FieldPointerAt4C* func_002D6550(FieldPointerAt4C* object)
{
    object->unk4c = D_1752B0;
    return object;
}

/**
 * @brief Set the segment from the keys, values and tangents at its two ends.
 * @param from_key Key the segment starts at.
 * @param to_key Key the segment ends at.
 * @param from_value Value at the start key.
 * @param from_tangent Tangent at the start key.
 * @param to_value Value at the end key.
 * @param to_tangent Tangent at the end key.
 */
void FieldHermiteVectorSegment::set_segment(float from_key, float to_key, const FieldVec4A* from_value, const FieldVec4A* from_tangent,
                                            const FieldVec4A* to_value, const FieldVec4A* to_tangent)
{
    start_value = *from_value;
    start_key = from_key;
    start_tangent = *from_tangent;
    end_value = *to_value;
    end_key = to_key;
    end_tangent = *to_tangent;
    key_span = to_key - from_key;

    if (key_span == 0.0f)
    {
        key_span = 1.0f;
    }
}

FieldPointerAt1C* func_002D65D0(FieldPointerAt1C* object)
{
    object->unk1c = D_1752A0;
    return object;
}

FieldPointerAt1C* func_002D65F0(FieldPointerAt1C* object)
{
    object->unk1c = D_175290;
    func_002D6630((FieldResetState10*)object);
    return object;
}

void func_002D6630(FieldResetState10* object)
{
    object->unk10 = 0;
    object->unk12 = 0;
    object->unk14 = 0;
    object->unk18 = 0;
}

FieldPointerAt1C* func_002D6650(FieldPointerAt1C* object)
{
    object->unk1c = D_175280;
    func_002D6690((FieldResetState10*)object);
    return object;
}

void func_002D6690(FieldResetState10* object)
{
    object->unk10 = 0;
    object->unk12 = 0;
    object->unk14 = 0;
    object->unk18 = 0;
}

FieldPointerAt10* func_002D66B0(FieldPointerAt10* object)
{
    object->unk10 = D_175270;
    func_002D66F0((FieldResetState04*)object);
    return object;
}

void func_002D66F0(FieldResetState04* object)
{
    object->unk04 = 0;
    object->unk06 = 0;
    object->unk08 = 0;
    object->unk0c = 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002D55D0", func_002D6710);

/** 48-byte keyframe of FieldQuaternionCurveTrackBase: a key, a rotation and its control rotation. */
struct FieldQuaternionCurveKey
{
    /** @brief Leave the keyframe uninitialized. */
    FieldQuaternionCurveKey();

    float key;
    FieldVec4B value;
    FieldVec4B control;
};


/**
 * @brief Release owned keyframe storage and clear the keyframe pointer.
 */
void FieldQuaternionCurveTrackBase::free_keys()
{
    if (!state.external_keys)
    {
        delete[] static_cast<FieldQuaternionCurveKey*>(keys);
    }

    keys = 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002D55D0", func_002D6810);

/** Set the low packed mode at 0x42 and record whether either mode equals four. */
void func_002D68C0(void* object, u8 mode)
{
    PackedModesOwner* receiver = static_cast<PackedModesOwner*>(object);
    receiver->at42.lowMode = mode;
    receiver->at42.hasModeFour = receiver->at42.lowMode == 4 || receiver->at42.highMode == 4;
}

/** Set the high packed mode at 0x42 and record whether either mode equals four. */
void func_002D6920(void* object, u8 mode)
{
    PackedModesOwner* receiver = static_cast<PackedModesOwner*>(object);
    receiver->at42.highMode = mode;
    receiver->at42.hasModeFour = receiver->at42.lowMode == 4 || receiver->at42.highMode == 4;
}

u32 func_002D6980(const FieldWordAt30* object)
{
    return object->unk30;
}

s16 func_002D6990(const FieldSignedHalfAt38* object)
{
    return object->unk38;
}

void func_002D69A0(FieldWords002D69A0* object)
{
    object->words[0] = 0;
    object->words[1] = 0;
    object->words[2] = 0;
    object->words[3] = 0;
}

/**
 * @brief Evaluate the track at a key.
 * @param key Evaluation key.
 * @param output Receives the evaluated vector.
 */
void FieldPackedQuaternionTrackBase::evaluate_to(float key, FieldVec4B* output) const
{
    *output = evaluate(key);
}

void* func_002D6A10(const FieldPointerAt04* object)
{
    return object->unk04;
}

/**
 * @brief Wrap a key into the key span and record how many spans it was past the first key.
 * @param key Key to wrap.
 * @return Wrapped key, reflected on odd cycles in ping-pong mode.
 */
float LibVectorTrackBase::update_cycle_count(float key)
{
    float first = key_array[0].value.w;
    float quotient = (key - first) / state.span;

    if (key < first)
    {
        quotient -= 1.0f;
    }

    state.cycle_count = quotient;

    if (state.cycle_count)
    {
        float result = key - (float)state.cycle_count * state.span;

        if ((state.before_mode == LIB_TRACK_END_PING_PONG && state.cycle_count < 0) || (state.after_mode == LIB_TRACK_END_PING_PONG && state.cycle_count > 0))
        {
            s32 last_index = state.key_count - 1;
            LibVectorTrackKey* last_entry = key_array + last_index;
            float last = last_entry->value.w;

            if (state.cycle_count & 1)
            {
                result = first + (last - result);
            }
        }

        return result;
    }

    return key;
}

/**
 * @brief Find the keys around a key, starting from the cached search index.
 * @param key Key to place.
 * @param lower Receives the lower key index.
 * @param upper Receives the upper key index.
 * @return One when an end mode extends the first or last segment, otherwise zero.
 */
u8 LibVectorTrackBase::find_surrounding_keys(float key, s32* lower, s32* upper)
{
    s32 index;
    s32 count;
    s32 next;

    if (state.extends_segment)
    {
        if (state.before_mode == LIB_TRACK_END_EXTEND_SEGMENT && state.cycle_count < 0)
        {
            *lower = 0;
            *upper = 1;
            state.search_index = 0;
            return 1;
        }

        if (state.after_mode == LIB_TRACK_END_EXTEND_SEGMENT && state.cycle_count > 0)
        {
            *lower = state.key_count - 2;
            *upper = state.key_count - 1;
            state.search_index = state.key_count - 2;
            return 1;
        }
    }

    index = state.search_index;
    count = state.key_count;

    while (index > 0 && key < static_cast<LibVectorTrackKey*>(key_array)[index].value.w)
    {
        index--;
    }

    index = clamp_low(index, 0);

    while ((next = index + 1) < count && !(key < static_cast<LibVectorTrackKey*>(key_array)[next].value.w))
    {
        index++;
    }

    if (index >= count - 1)
    {
        *lower = count - 2;
        *upper = count - 1;
    }
    else
    {
        *lower = index;
        *upper = index + 1;
    }

    state.search_index = index;
    return 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002D55D0", func_002D6C60);

void func_002D6D10(FieldSequenceState20* object)
{
    object->keys = 0;
    object->state.before_mode = 1;
    object->state.after_mode = 1;
    object->state.key_capacity = 0;
    object->state.key_count = 0;
    object->state.search_index = -1;
    object->state.cycle_count = 0;
    object->state.segment_lower = -1;
    object->state.segment_upper = -1;
    object->state.extends_segment = 0;
    object->state.external_keys = 0;
}

/**
 * @brief Bind an external keyframe array and cache its first-to-last key span.
 * @param count Keyframe count.
 * @param keys External keyframe storage.
 */
void LibVectorTrackBase::bind_keys(s32 count, void* keys)
{
    s32 last_index = count - 1;
    LibVectorTrackKey* last;
    state.external_keys = 1;
    key_array = static_cast<LibVectorTrackKey*>(keys);
    state.key_capacity = count;
    state.key_count = count;
    last = key_array + last_index;
    state.span = last->value.w - key_array[0].value.w;
}

void func_002D6DF0(FieldSequenceState20* object, u8 mode)
{
    object->state.before_mode = mode;
    object->state.extends_segment = object->state.before_mode == LIB_TRACK_END_EXTEND_SEGMENT || object->state.after_mode == LIB_TRACK_END_EXTEND_SEGMENT;
}

void func_002D6E50(FieldSequenceState20* object, u8 mode)
{
    object->state.after_mode = mode;
    object->state.extends_segment = object->state.before_mode == LIB_TRACK_END_EXTEND_SEGMENT || object->state.after_mode == LIB_TRACK_END_EXTEND_SEGMENT;
}

s32 func_002D6EB0(const FieldSequenceState20* object)
{
    return object->state.cycle_count;
}

s16 func_002D6EC0(const FieldSequenceState20* object)
{
    return object->state.key_count;
}

/** Find a key in the receiver's fixed-size entry array. */
/** Find a key in the receiver's fixed-size entry array. */
s32 func_002D6ED0(void* object, float key)
{
    FloatKeyScanOwner_text_002D55D0_10* receiver = static_cast<FloatKeyScanOwner_text_002D55D0_10*>(object);
    s16 count = receiver->count28;
    s32 index;

    for (index = 0; index < count; index++)
    {
        if (key == receiver->entries[index].key0c)
        {
            return 1;
        }
    }

    return 0;
}

void func_002D6F20(FieldWords002D6F20* object)
{
    object->words[0] = 0;
    object->words[1] = 0;
    object->words[2] = 0;
    object->words[3] = 0;
}

float func_002D6F40(const FieldFloatValueSequence28* object)
{
    if (object->count < 2)
    {
        return 0.0f;
    }

    s32 lastIndex = object->count - 1;
    const FieldFloatValueEntryC16* last = object->entries + lastIndex;
    return last->value - object->entries[0].value;
}

/**
 * @brief Return the value of the first keyframe at exactly a key.
 * @param key Key to find.
 * @return Keyframe value, or a zero vector when no key matches.
 */
FieldVec4A LibVectorTrackBase::find_key_value(float key)
{
    s32 index;

    for (index = 0; index < state.key_count; index++)
    {
        if (key == key_array[index].value.w)
        {
            LibVectorTrackKey* entry = key_array + index;
            return *reinterpret_cast<const FieldVec4A*>(entry);
        }
    }

    return FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002D55D0", func_002D6FF0);

/**
 * @brief Wrap a key by the first-to-last key span.
 * @param key Key to wrap.
 * @return Key with the whole spans it is past the first key removed.
 */
float LibVectorTrackBase::wrap_key(float key) const
{
    LibVectorTrackKey* last = key_array + (state.key_count - 1);
    float first = key_array[0].value.w;
    float span = last->value.w - first;
    float position = (key - first) / span;
    s32 cycles;

    if (position < 0.0f)
    {
        position -= 1.0f;
    }

    cycles = (s32)position;

    if (cycles != 0)
    {
        return key - cycles * span;
    }

    return key;
}

void* func_002D70D0(const FieldSequenceState10* object)
{
    return object->keys;
}

/** @brief Delete the key storage unless it is external, and clear the key pointer. */
void LibVectorTrackBase::free_keys()
{
    if (!state.external_keys)
    {
        delete[] key_array;
    }

    key_array = 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002D55D0", func_002D7130);

void func_002D71E0(FieldSequenceState10* object)
{
    object->keys = 0;
    object->state.before_mode = 1;
    object->state.after_mode = 1;
    object->state.key_capacity = 0;
    object->state.key_count = 0;
    object->state.search_index = -1;
    object->state.cycle_count = 0;
    object->state.segment_lower = -1;
    object->state.segment_upper = -1;
    object->state.extends_segment = 0;
    object->state.external_keys = 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002D55D0", func_002D7270);

void func_002D7340(FieldSequenceState10* object, u8 mode)
{
    object->state.before_mode = mode;
    object->state.extends_segment = object->state.before_mode == LIB_TRACK_END_EXTEND_SEGMENT || object->state.after_mode == LIB_TRACK_END_EXTEND_SEGMENT;
}

void func_002D73A0(FieldSequenceState10* object, u8 mode)
{
    object->state.after_mode = mode;
    object->state.extends_segment = object->state.before_mode == LIB_TRACK_END_EXTEND_SEGMENT || object->state.after_mode == LIB_TRACK_END_EXTEND_SEGMENT;
}

s32 func_002D7400(const FieldSequenceState10* object)
{
    return object->state.cycle_count;
}

s16 func_002D7410(const FieldSequenceState10* object)
{
    return object->state.key_count;
}

float func_002D7420(void* object)
{
    return 0.0f;
}

/**
 * @brief Store the receiver's virtual float result in the supplied output.
 * @param object Receiver with the float callback at vtable offset 0x7C.
 * @param output Destination for the returned float.
 */
void func_002D7430(void* object, float* output)
{
    *output = ((FieldCallbackDispatch70*)object)->slot7c();
}

void* func_002D7460(const FieldPointerAt04* object)
{
    return object->unk04;
}

/**
 * @brief Release owned keyframe storage and clear the keyframe pointer.
 */
void FieldFloatTrackBase::free_keys()
{
    if (!state.external_keys)
    {
        delete[] static_cast<FieldFloatKey*>(keys);
    }

    keys = 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002D55D0", func_002D74C0);

/** 32-byte keyframe of FieldFloatQuaternionTrackBase: a key, two extra values and a rotation quaternion at offset 0x10. */
struct FieldFloatQuaternionKey
{
    /** @brief Leave the keyframe uninitialized. */
    FieldFloatQuaternionKey();

    float key;
    float first;
    float second;
    FieldVec4B value;
};


/**
 * @brief Release owned keyframe storage and clear the keyframe pointer.
 */
void FieldFloatQuaternionTrackBase::free_keys()
{
    if (!state.external_keys)
    {
        delete[] static_cast<FieldFloatQuaternionKey*>(keys);
    }

    keys = 0;
}

/**
 * @brief Normalize a key across the cached span and store its signed period count.
 * @param key Key whose period count is representable as a signed 32-bit integer.
 * @return Normalized key, with odd-period reflection selected by the control fields.
 */
float LibVectorCurveTrackBase::update_cycle_count(float key)
{
    float first = static_cast<LibVectorCurveTrackKey*>(key_array)[0].value.w;
    float quotient = (key - first) / state.span;

    if (key < first)
    {
        quotient -= 1.0f;
    }

    state.cycle_count = quotient;

    if (state.cycle_count)
    {
        float result = key - (float)state.cycle_count * state.span;

        if ((state.before_mode == LIB_TRACK_END_PING_PONG && state.cycle_count < 0) || (state.after_mode == LIB_TRACK_END_PING_PONG && state.cycle_count > 0))
        {
            s32 last_index = state.key_count - 1;
            LibVectorCurveTrackKey* last_entry = static_cast<LibVectorCurveTrackKey*>(key_array) + last_index;
            float last = last_entry->value.w;

            if (state.cycle_count & 1)
            {
                result = first + (last - result);
            }
        }

        return result;
    }

    return key;
}

/**
 * @brief Find the entries around a key, starting from the cached cursor.
 * @param key Key to place.
 * @param lower Receives the lower entry index.
 * @param upper Receives the upper entry index.
 * @return One when the active end mode extends the first or last segment, otherwise zero.
 */
u8 LibVectorCurveTrackBase::find_surrounding_keys(float key, s32* lower, s32* upper)
{
    s32 index;
    s32 count;
    s32 next;

    if (state.extends_segment)
    {
        if (state.before_mode == LIB_TRACK_END_EXTEND_SEGMENT && state.cycle_count < 0)
        {
            *lower = 0;
            *upper = 1;
            state.search_index = 0;
            return 1;
        }

        if (state.after_mode == LIB_TRACK_END_EXTEND_SEGMENT && state.cycle_count > 0)
        {
            *lower = state.key_count - 2;
            *upper = state.key_count - 1;
            state.search_index = state.key_count - 2;
            return 1;
        }
    }

    index = state.search_index;
    count = state.key_count;

    while (index > 0 && key < static_cast<LibVectorCurveTrackKey*>(key_array)[index].value.w)
    {
        index--;
    }

    index = clamp_low(index, 0);

    while ((next = index + 1) < count && !(key < static_cast<LibVectorCurveTrackKey*>(key_array)[next].value.w))
    {
        index++;
    }

    if (index >= count - 1)
    {
        *lower = count - 2;
        *upper = count - 1;
    }
    else
    {
        *lower = index;
        *upper = index + 1;
    }

    state.search_index = index;
    return 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002D55D0", func_002D7820);

void func_002D78D0(FieldSequenceState40* object)
{
    object->keys = 0;
    object->state.before_mode = 1;
    object->state.after_mode = 1;
    object->state.key_capacity = 0;
    object->state.key_count = 0;
    object->state.search_index = -1;
    object->state.cycle_count = 0;
    object->state.segment_lower = -1;
    object->state.segment_upper = -1;
    object->state.extends_segment = 0;
    object->state.external_keys = 0;
}

/**
 * @brief Bind external 48-byte records and cache their first-to-last key span.
 * @param count Positive entry count representable in the receiver count fields.
 * @param keys External storage containing the specified number of entries.
 */
void LibVectorCurveTrackBase::bind_keys(s32 count, void* keys)
{
    s32 last_index = count - 1;
    LibVectorCurveTrackKey* last;
    state.external_keys = 1;
    key_array = static_cast<LibVectorCurveTrackKey*>(keys);
    state.key_capacity = count;
    state.key_count = count;
    last = static_cast<LibVectorCurveTrackKey*>(key_array) + last_index;
    state.span = last->value.w - static_cast<LibVectorCurveTrackKey*>(key_array)[0].value.w;
}

void func_002D79B0(FieldSequenceState40* object, u8 mode)
{
    object->state.before_mode = mode;
    object->state.extends_segment = object->state.before_mode == LIB_TRACK_END_EXTEND_SEGMENT || object->state.after_mode == LIB_TRACK_END_EXTEND_SEGMENT;
}

void func_002D7A10(FieldSequenceState40* object, u8 mode)
{
    object->state.after_mode = mode;
    object->state.extends_segment = object->state.before_mode == LIB_TRACK_END_EXTEND_SEGMENT || object->state.after_mode == LIB_TRACK_END_EXTEND_SEGMENT;
}

s32 func_002D7A70(const FieldSequenceState40* object)
{
    return object->state.cycle_count;
}

s16 func_002D7A80(const FieldSequenceState40* object)
{
    return object->state.key_count;
}

s32 func_002D7A90(void* object)
{
    return 0;
}

s32 func_002D7AA0(void* object)
{
    return 0;
}

s32 func_002D7AB0(void* object)
{
    return 0;
}

void func_002D7AC0(void* object)
{
}

/** Find a key in the receiver's fixed-size entry array. */
/** Find a key in the receiver's fixed-size entry array. */
s32 func_002D7AD0(void* object, float key)
{
    FloatKeyScanOwner_text_002D55D0_30* receiver = static_cast<FloatKeyScanOwner_text_002D55D0_30*>(object);
    s16 count = receiver->count48;
    s32 index;

    for (index = 0; index < count; index++)
    {
        if (key == receiver->entries[index].key0c)
        {
            return 1;
        }
    }

    return 0;
}

void func_002D7B20(FieldWords002D7B20* object)
{
    object->words[0] = 0;
    object->words[1] = 0;
    object->words[2] = 0;
    object->words[3] = 0;
}

float func_002D7B40(const FieldFloatValueSequence48* object)
{
    if (object->count < 2)
    {
        return 0.0f;
    }

    s32 lastIndex = object->count - 1;
    const FieldFloatValueEntry48* last = object->entries + lastIndex;
    return last->value - object->entries[0].value;
}

/**
 * @brief Read the vector value associated with the first exactly equal key.
 * @param key Key to find.
 * @return Associated value, or a zero vector when no key matches.
 */
FieldVec4A LibVectorCurveTrackBase::find_key_value(float key)
{
    s32 index;

    for (index = 0; index < state.key_count; index++)
    {
        if (key == static_cast<LibVectorCurveTrackKey*>(key_array)[index].value.w)
        {
            LibVectorCurveTrackKey* entry = static_cast<LibVectorCurveTrackKey*>(key_array) + index;
            return *reinterpret_cast<const FieldVec4A*>(entry);
        }
    }

    return FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002D55D0", func_002D7C00);

/**
 * @brief Adjust a scalar key by whole spans determined from the endpoint records.
 * @param key Scalar key whose normalized span quotient must fit in a signed word.
 * @return Key minus the computed number of endpoint spans, or the key for zero spans.
 */
float LibVectorCurveTrackBase::wrap_key(float key) const
{
    s32 last_index = state.key_count - 1;
    LibVectorCurveTrackKey* entries = static_cast<LibVectorCurveTrackKey*>(key_array);
    LibVectorCurveTrackKey* last = entries + last_index;
    float first = entries[0].value.w;
    float span = last->value.w - first;
    float quotient = (key - first) / span;
    s32 periods;

    if (quotient < 0.0f)
    {
        quotient -= 1.0f;
    }

    periods = quotient;

    if (periods != 0)
    {
        return key - (float)periods * span;
    }

    return key;
}

void* func_002D7CF0(const FieldPointerAt04* object)
{
    return object->unk04;
}

/**
 * @brief Release owned keyframe storage and clear the keyframe pointer.
 */
void FieldHermiteVectorTrackBase::free_keys()
{
    if (!state.external_keys)
    {
        delete[] static_cast<FieldHermiteVectorKey*>(keys);
    }

    keys = 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002D55D0", func_002D7D50);

/** 8-byte packed keyframe of FieldPackedQuaternionTrackBase: three halfword values and a halfword key. */
struct FieldPackedQuaternionKey
{
    /**
     * @brief Copy the values and key.
     * @param entry Entry to copy.
     * @return This entry.
     */
    FieldPackedQuaternionKey& operator=(const FieldPackedQuaternionKey& entry)
    {
        values[0] = entry.values[0];
        values[1] = entry.values[1];
        values[2] = entry.values[2];
        key = entry.key;
        return *this;
    }

    s16 values[3];
    s16 key;
};


/**
 * @brief Release owned keyframe storage and clear the keyframe pointer.
 */
void FieldPackedQuaternionTrackBase::free_keys()
{
    if (!state.external_keys)
    {
        delete[] static_cast<FieldPackedQuaternionKey*>(keys);
    }

    keys = 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002D55D0", func_002D7E50);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002D55D0", func_002D7EA0);

FieldPackedQuaternionTrackBase::FieldPackedQuaternionTrackBase()
{
    state.pooled = false;
    reset();
}

/** @brief Clear the pooled flag and reset the keyframe state. */
FieldHermiteTrackBase::FieldHermiteTrackBase()
{
    pooled = false;
    reset();
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002D55D0", func_002D7FD0);

void* func_002D80B0(void* object)
{
    return object;
}

FieldHermiteVectorTrackBase::FieldHermiteVectorTrackBase()
{
    state.pooled = false;
    reset();
}

FieldFloatQuaternionTrackBase::FieldFloatQuaternionTrackBase()
{
    state.pooled = false;
    reset();
}

/**
 * @brief Wrap a key by whole spans between the first and last keys.
 * @param key Key position.
 * @return Wrapped key.
 */
float LibWordTrackBase::wrap_key(float key) const
{
    s32 last_index = state.key_count - 1;
    float first = key_array[0].key;
    float span = key_array[last_index].key - first;
    float position = (key - first) / span;
    s32 cycles;

    if (position < 0.0f)
    {
        position -= 1.0f;
    }

    cycles = (s32)position;

    if (cycles != 0)
    {
        return key - cycles * span;
    }

    return key;
}

/**
 * @brief Read the value associated with the first exactly equal key.
 * @param key Key to find.
 * @return Associated value, or zero when no key matches.
 */
float LibFloatTrackBase::find_key_value(float key)
{
    s32 index;

    for (index = 0; index < state.key_count; index++)
    {
        if (key == key_array[index].key)
        {
            LibFloatTrackKey* entry = key_array + index;
            return entry->value;
        }
    }

    return 0.0f;
}

float func_002D8290(const FieldFloatValueSequence18* object)
{
    if (object->count < 2)
    {
        return 0.0f;
    }

    s32 lastIndex = object->count - 1;
    const FieldFloatValueEntry8* last = object->entries + lastIndex;
    return last->value - object->entries[0].value;
}

/** Find a key in the receiver's fixed-size entry array. */
/** Find a key in the receiver's fixed-size entry array. */
s32 func_002D82E0(void* object, float key)
{
    FloatKeyScanOwner_text_002D55D0_08* receiver = static_cast<FloatKeyScanOwner_text_002D55D0_08*>(object);
    s16 count = receiver->count18;
    s32 index;

    for (index = 0; index < count; index++)
    {
        if (key == receiver->entries[index].key00)
        {
            return 1;
        }
    }

    return 0;
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x70.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_002D8330(void* object)
{
    ((FieldCallbackDispatch70*)object)->slot70();
}

void func_002D8360(void* object)
{
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x6C.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_002D8370(void* object)
{
    ((FieldCallbackDispatch70*)object)->slot6c();
}

s32 func_002D83A0(void* object)
{
    return 0;
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x68.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_002D83B0(void* object)
{
    ((FieldCallbackDispatch70*)object)->slot68();
}

s32 func_002D83E0(void* object)
{
    return 0;
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x64.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_002D83F0(void* object)
{
    ((FieldCallbackDispatch70*)object)->slot64();
}

s32 func_002D8420(void* object)
{
    return 0;
}

void func_002D8430(FieldFloatSequenceState24* object, s32 count, FieldFloatValueEntry8* entries)
{
    object->flags23_1 = 1;
    object->entries = entries;
    object->count1a = count;
    object->count18 = count;
    const FieldFloatValueEntry8* last = object->entries + (count - 1);
    object->range14 = last->value - object->entries[0].value;
}

FieldFloatTrackBase::FieldFloatTrackBase()
{
    state.pooled = false;
    reset();
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x70.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_002D84F0(void* object)
{
    ((FieldCallbackDispatch70*)object)->slot70();
}

void func_002D8520(void* object)
{
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x6C.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_002D8530(void* object)
{
    ((FieldCallbackDispatch70*)object)->slot6c();
}

s32 func_002D8560(void* object)
{
    return 0;
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x68.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_002D8570(void* object)
{
    ((FieldCallbackDispatch70*)object)->slot68();
}

s32 func_002D85A0(void* object)
{
    return 0;
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x64.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_002D85B0(void* object)
{
    ((FieldCallbackDispatch70*)object)->slot64();
}

s32 func_002D85E0(void* object)
{
    return 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002D55D0", func_002D85F0);

void* func_002D86C0(void* object)
{
    return object;
}

FieldVectorTrackBase::FieldVectorTrackBase()
{
    state.pooled = false;
    reset();
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002D55D0", wrap_key__29FieldSlerpQuaternionTrackBaseCFf);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002D55D0", find_value__29FieldSlerpQuaternionTrackBaseFf);

float func_002D8830(const FieldFloatValueSequence38* object)
{
    if (object->count < 2)
    {
        return 0.0f;
    }

    s32 lastIndex = object->count - 1;
    const FieldFloatValueEntry32* last = object->entries + lastIndex;
    return last->value - object->entries[0].value;
}

/** Find a key in the receiver's fixed-size entry array. */
/** Find a key in the receiver's fixed-size entry array. */
s32 func_002D8880(void* object, float key)
{
    FloatKeyScanOwner_text_002D55D0_20* receiver = static_cast<FloatKeyScanOwner_text_002D55D0_20*>(object);
    s16 count = receiver->count38;
    s32 index;

    for (index = 0; index < count; index++)
    {
        if (key == receiver->entries[index].key00)
        {
            return 1;
        }
    }

    return 0;
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x70.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_002D88D0(void* object)
{
    ((FieldCallbackDispatch70*)object)->slot70();
}

void func_002D8900(void* object)
{
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x6C.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_002D8910(void* object)
{
    ((FieldCallbackDispatch70*)object)->slot6c();
}

s32 func_002D8940(void* object)
{
    return 0;
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x68.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_002D8950(void* object)
{
    ((FieldCallbackDispatch70*)object)->slot68();
}

s32 func_002D8980(void* object)
{
    return 0;
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x64.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_002D8990(void* object)
{
    ((FieldCallbackDispatch70*)object)->slot64();
}

s32 func_002D89C0(void* object)
{
    return 0;
}

void func_002D89D0(FieldFloatSequenceState44* object, s32 count, FieldFloatValueEntry32* entries)
{
    object->flags43_1 = 1;
    object->entries = entries;
    object->count3a = count;
    object->count38 = count;
    const FieldFloatValueEntry32* last = object->entries + (count - 1);
    object->range34 = last->value - object->entries[0].value;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002D55D0", func_002D8A20);

void* func_002D8AF0(void* object)
{
    return object;
}

FieldSlerpQuaternionTrackBase::FieldSlerpQuaternionTrackBase()
{
    state.pooled = false;
    reset();
}

FieldQuaternionCurveTrackBase::FieldQuaternionCurveTrackBase()
{
    state.pooled = false;
    reset();
}

/**
 * @brief Store a single keyframe in the cached vectors.
 * @param value Keyframe value.
 * @param in_tangent Tangent arriving at the key.
 * @param out_tangent Tangent leaving the key.
 * @param key Key, stored in the value's fourth component.
 */
void LibVectorCurveTrack::set_single_curve_key(const FieldVec4A* value, const FieldVec4A* in_tangent, const FieldVec4A* out_tangent, float key)
{
    set_before_mode(LIB_TRACK_END_USE_PRE_START_KEY);
    single_key.value = *value;
    single_key.in_tangent = *in_tangent;
    single_key.out_tangent = *out_tangent;
    single_key.value.w = key;
}

/**
 * @brief Insert a keyframe at an index.
 * @param index Keyframe index.
 * @param key Sort key.
 * @param value Keyframe value.
 * @param in_tangent Tangent arriving at the key.
 * @param out_tangent Tangent leaving the key.
 * @return Nonzero when the keyframe was stored.
 */
s32 LibVectorCurveTrack::insert_curve_key(s32 index, float key, const FieldVec4A* value, const FieldVec4A* in_tangent, const FieldVec4A* out_tangent)
{
    s32 count;
    s32 i;

    if (key_array == 0)
    {
        return 0;
    }

    count = state.key_count;

    if (index >= count)
    {
        return 0;
    }

    if (count >= state.key_capacity)
    {
        return 0;
    }

    for (i = count; i > index; i--)
    {
        static_cast<LibVectorCurveTrackKey*>(key_array)[i] = static_cast<LibVectorCurveTrackKey*>(key_array)[i - 1];
    }

    static_cast<LibVectorCurveTrackKey*>(key_array)[index].value = *value;
    static_cast<LibVectorCurveTrackKey*>(key_array)[index].in_tangent = *in_tangent;
    static_cast<LibVectorCurveTrackKey*>(key_array)[index].out_tangent = *out_tangent;
    static_cast<LibVectorCurveTrackKey*>(key_array)[index].value.w = key;

    if (index == state.key_count - 1)
    {
        state.span = key - static_cast<LibVectorCurveTrackKey*>(key_array)[0].value.w;
    }

    state.key_count++;
    return 1;
}

void FieldFloatKeyTrack::add_key_impl(const float* value, float key)
{
    set_before_mode(6);
    single_key.value = *value;
    single_key.key = key;
}

s32 FieldFloatKeyTrack::read_key(s32 index, float* key, float* value, float* first, float* second) const
{
    if (keys == 0)
    {
        return 0;
    }

    if (index >= state.key_capacity)
    {
        return 0;
    }

    if (key)
    {
        *key = keys[index].key;
    }

    if (value)
    {
        const FieldFloatKey* entries = keys;
        *value = entries[index].value;
    }

    return 1;
}

s32 FieldFloatKeyTrack::insert_key_impl(s32 index, float key, const float* value)
{
    s32 count;
    s32 i;

    if (keys == 0)
    {
        return 0;
    }

    count = state.key_count;

    if (index >= count)
    {
        return 0;
    }

    if (count >= state.key_capacity)
    {
        return 0;
    }

    for (i = count; i > index; i--)
    {
        keys[i] = keys[i - 1];
    }

    FieldFloatKey* entries = keys;
    entries[index].value = *value;
    keys[index].key = key;

    if (index == state.key_count - 1)
    {
        state.span = key - keys[0].key;
    }

    state.segment_lower = -1;
    state.segment_upper = -1;
    state.key_count++;
    return 1;
}

s32 FieldFloatKeyTrack::set_key_impl(s32 index, float key, const float* value)
{
    if (keys == 0)
    {
        return 0;
    }

    if (index >= state.key_capacity)
    {
        return 0;
    }

    FieldFloatKey* entries = keys;
    entries[index].value = *value;
    keys[index].key = key;

    if (index == state.key_count - 1)
    {
        state.span = key - keys[0].key;
    }

    state.segment_lower = -1;
    state.segment_upper = -1;
    return 1;
}

s32 FieldFloatKeyTrack::append_key_impl(const float* value, float key)
{
    if (keys == 0)
    {
        return 0;
    }

    if (state.key_count >= state.key_capacity)
    {
        return 0;
    }

    FieldFloatKey* entries = keys;
    entries[state.key_count].value = *value;
    keys[state.key_count].key = key;
    state.span = key - keys[0].key;
    state.segment_lower = -1;
    state.segment_upper = -1;
    state.key_count++;
    return 1;
}

void FieldVectorKeyTrack::add_key_impl(const FieldVec4A* value, float key)
{
    set_before_mode(6);
    single_key = *value;
    single_key.w = key;
}

s32 FieldVectorKeyTrack::insert_key_impl(s32 index, float key, const FieldVec4A* value)
{
    s32 count;
    s32 i;

    if (keys == 0)
    {
        return 0;
    }

    count = state.key_count;

    if (index >= count)
    {
        return 0;
    }

    if (count >= state.key_capacity)
    {
        return 0;
    }

    for (i = count; i > index; i--)
    {
        static_cast<FieldVectorKey*>(keys)[i] = static_cast<FieldVectorKey*>(keys)[i - 1];
    }

    static_cast<FieldVectorKey*>(keys)[index].value = *value;
    static_cast<FieldVectorKey*>(keys)[index].value.w = key;

    if (index == state.key_count - 1)
    {
        state.span = key - static_cast<FieldVectorKey*>(keys)[0].value.w;
    }

    state.segment_lower = -1;
    state.segment_upper = -1;
    state.key_count++;
    return 1;
}

void FieldSlerpQuaternionKeyTrack::add_key_impl(const FieldVec4A* value, float key)
{
    set_before_mode(6);
    single_value = *value;
    single_key = key;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002D55D0", read_key__28FieldSlerpQuaternionKeyTrackCFiPfP10FieldVec4BP10FieldVec4BP10FieldVec4B);

/** 32-byte keyframe of FieldSlerpQuaternionTrackBase: a key and a value at offset 0x10. */
struct FieldSlerpQuaternionKey
{
    /** @brief Leave the keyframe uninitialized. */
    FieldSlerpQuaternionKey();

    float key;
    FieldVec4B value;
};


s32 FieldSlerpQuaternionKeyTrack::insert_key_impl(s32 index, float key, const FieldVec4A* value)
{
    s32 count;
    s32 i;

    if (keys == 0)
    {
        return 0;
    }

    count = state.key_count;

    if (index >= count)
    {
        return 0;
    }

    if (count >= state.key_capacity)
    {
        return 0;
    }

    for (i = count; i > index; i--)
    {
        static_cast<FieldSlerpQuaternionKey*>(keys)[i] = static_cast<FieldSlerpQuaternionKey*>(keys)[i - 1];
    }

    static_cast<FieldSlerpQuaternionKey*>(keys)[index].value = *value;
    static_cast<FieldSlerpQuaternionKey*>(keys)[index].key = key;

    if (index == state.key_count - 1)
    {
        state.span = key - static_cast<FieldSlerpQuaternionKey*>(keys)[0].key;
    }

    state.segment_lower = -1;
    state.segment_upper = -1;
    state.key_count++;
    return 1;
}

s32 FieldSlerpQuaternionKeyTrack::set_key_impl(s32 index, float key, const FieldVec4A* value)
{
    if (keys == 0)
    {
        return 0;
    }

    if (index >= state.key_capacity)
    {
        return 0;
    }

    static_cast<FieldSlerpQuaternionKey*>(keys)[index].value = *value;
    static_cast<FieldSlerpQuaternionKey*>(keys)[index].key = key;

    if (index == state.key_count - 1)
    {
        state.span = key - static_cast<FieldSlerpQuaternionKey*>(keys)[0].key;
    }

    state.segment_lower = -1;
    state.segment_upper = -1;
    return 1;
}

s32 FieldSlerpQuaternionKeyTrack::append_key_impl(const FieldVec4A* value, float key)
{
    if (keys == 0)
    {
        return 0;
    }

    if (state.key_count >= state.key_capacity)
    {
        return 0;
    }

    static_cast<FieldSlerpQuaternionKey*>(keys)[state.key_count].value = *value;
    static_cast<FieldSlerpQuaternionKey*>(keys)[state.key_count].key = key;
    state.span = key - static_cast<FieldSlerpQuaternionKey*>(keys)[0].key;
    state.segment_lower = -1;
    state.segment_upper = -1;
    state.key_count++;
    return 1;
}

void FieldFloatTrack::add_zero_key()
{
    float zero = 0.0f;
    add_key_impl(&zero, 0.0f);
    set_before_mode(1);
}

/**
 * @brief Evaluate the track at a key and cache the value and its change per second.
 * @param key Evaluation key.
 * @return Evaluated value.
 */
float FieldFloatTrack::evaluate(float key)
{
    s32 lower;
    s32 upper;
    float wrapped_key;
    float result;
    u8 extrapolate;

    if (!keys || !state.key_count)
    {
        return 0.0f;
    }

    if (state.search_index >= state.key_capacity)
    {
        state.search_index = 0;
    }

    if (state.key_count == 1 && (!(key < keys[0].key) || state.before_mode != LIB_TRACK_END_USE_PRE_START_KEY))
    {
        return keys[0].value;
    }

    if (key < keys[0].key && state.before_mode == LIB_TRACK_END_USE_PRE_START_KEY)
    {
        upper = 0;
        wrapped_key = key;
        lower = -1;
    }
    else
    {
        wrapped_key = fold_key(key);

        if (state.before_mode == LIB_TRACK_END_HOLD && state.cycle_count < 0)
        {
            return keys[0].value;
        }

        if (state.after_mode == LIB_TRACK_END_HOLD && state.cycle_count > 0)
        {
            return keys[state.key_count - 1].value;
        }

        extrapolate = find_segment(wrapped_key, &lower, &upper);

        if (extrapolate)
        {
            wrapped_key = key;
        }
    }

    if (state.segment_lower != lower || state.segment_upper != upper)
    {
        state.segment_lower = lower;
        state.segment_upper = upper;
        FieldFloatKey* first = lower >= 0 ? keys + lower : &single_key;
        history.sample_count = 0;
        history.next_index = 0;
        history.unk08 = 0;
        history.unk0c = 0;
        history.add_sample(first->key, first->value);
        s32 last = state.key_count - 1;
        // Keep a separate index for the upper key to preserve register allocation.
        s32 upper_index = upper;

        if (upper_index == last && ((!(key < keys[0].key) && state.after_mode == LIB_TRACK_END_CYCLE_TO_FIRST) ||
            (key < keys[0].key && state.before_mode == LIB_TRACK_END_CYCLE_TO_FIRST)))
        {
            FieldFloatKey* entries = keys;
            history.add_sample(entries[upper_index].key, entries[0].value);
        }
        else if (lower < upper_index)
        {
            FieldFloatKey* second = keys + upper_index;
            history.add_sample(second->key, second->value);
        }
        else
        {
            history.add_sample(keys[last].key, keys[upper_index].value);
        }
    }

    result = history.sample(wrapped_key);

    if ((state.before_mode == LIB_TRACK_END_OFFSET_CYCLE && state.cycle_count < 0) ||
        (state.after_mode == LIB_TRACK_END_OFFSET_CYCLE && state.cycle_count > 0))
    {
        float delta = keys[state.key_count - 1].value - keys[0].value;
        result += delta * state.cycle_count;
    }

    rate = (result - last_value) / g_frame_ticks;
    last_value = result;
    return result;
}

void FieldVectorTrack::add_zero_key()
{
    FieldVec4A zero(0.0f, 0.0f, 0.0f, 0.0f);
    add_key_impl(&zero, 0.0f);
    set_before_mode(1);
}

/** Set the low packed mode at 0x22 and record whether either mode equals four. */
void func_002D9960(void* object, u8 mode)
{
    PackedModesOwner* receiver = static_cast<PackedModesOwner*>(object);
    receiver->at22.lowMode = mode;
    receiver->at22.hasModeFour = receiver->at22.lowMode == 4 || receiver->at22.highMode == 4;
}

/** Set the low packed mode at 0x42 and record whether either mode equals four. */
void func_002D99C0(void* object, u8 mode)
{
    PackedModesOwner* receiver = static_cast<PackedModesOwner*>(object);
    receiver->at42.lowMode = mode;
    receiver->at42.hasModeFour = receiver->at42.lowMode == 4 || receiver->at42.highMode == 4;
}

/** Set the low packed mode at 0x52 and record whether either mode equals four. */
void func_002D9A20(void* object, u8 mode)
{
    PackedModesOwner* receiver = static_cast<PackedModesOwner*>(object);
    receiver->at52.lowMode = mode;
    receiver->at52.hasModeFour = receiver->at52.lowMode == 4 || receiver->at52.highMode == 4;
}

/**
 * @brief Store a value and key in the two-entry history and count it, up to two.
 * @param key Key to store.
 * @param value Value to store.
 */
void FieldQuaternionHistory::push_sample(float key, const FieldVec4A* value)
{
    values[next_index] = *value;
    keys[next_index] = key;

    if (++next_index >= 2)
    {
        next_index = 0;
    }

    if (++sample_count > 2)
    {
        sample_count = 2;
    }
}

/**
 * @brief Store a value and key in the two-entry history and count it, up to two.
 * @param value Value to store.
 * @param key Key to store.
 */
void LibLinearFloatHistory::push_sample(const float* value, float key)
{
    values[next_index] = *value;
    keys[next_index] = key;

    if (++next_index >= 2)
    {
        next_index = 0;
    }

    if (++sample_count > 2)
    {
        sample_count = 2;
    }
}

void func_002D9B80(void* object)
{
}

void func_002D9B90(void* object)
{
}

void func_002D9BA0(void* object)
{
}

/**
 * @brief Reset 48-byte record storage, counts, packed controls, and cached indices.
 */
void LibVectorCurveTrackBase::reset_state()
{
    static_cast<LibVectorCurveTrackKey*>(key_array) = 0;
    state.before_mode = LIB_TRACK_END_CYCLE;
    state.after_mode = LIB_TRACK_END_CYCLE;
    state.key_capacity = 0;
    state.key_count = 0;
    state.search_index = -1;
    state.cycle_count = 0;
    state.segment_lower = -1;
    state.segment_upper = -1;
    state.extends_segment = 0;
    state.external_keys = 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002D55D0", func_002D9C40);

/**
 * @brief Bind external 48-byte records and cache their first-to-last key span.
 * @param count Positive entry count representable in the receiver count fields.
 * @param keys External storage containing the specified number of entries.
 */
void LibQuaternionCurveTrackBase::bind_keys(s32 count, void* keys)
{
    s32 last_index = count - 1;
    LibQuaternionCurveTrackKey* last;
    state.external_keys = 1;
    key_array = static_cast<LibQuaternionCurveTrackKey*>(keys);
    state.key_capacity = count;
    state.key_count = count;
    last = key_array + last_index;
    state.span = last->key - key_array[0].key;
}

/** Set the high packed mode at 0x52 and record whether either mode equals four. */
void func_002D9D70(void* object, u8 mode)
{
    PackedModesOwner* receiver = static_cast<PackedModesOwner*>(object);
    receiver->at52.highMode = mode;
    receiver->at52.hasModeFour = receiver->at52.lowMode == 4 || receiver->at52.highMode == 4;
}

s32 func_002D9DD0(const FieldSequenceState40* object)
{
    return object->state.cycle_count;
}

s16 func_002D9DE0(const FieldSequenceState40* object)
{
    return object->state.key_count;
}

s32 func_002D9DF0(void* object)
{
    return 0;
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x64.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_002D9E00(void* object)
{
    ((FieldCallbackDispatch70*)object)->slot64();
}

s32 func_002D9E30(void* object)
{
    return 0;
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x68.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_002D9E40(void* object)
{
    ((FieldCallbackDispatch70*)object)->slot68();
}

s32 func_002D9E70(void* object)
{
    return 0;
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x6C.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_002D9E80(void* object)
{
    ((FieldCallbackDispatch70*)object)->slot6c();
}

void func_002D9EB0(void* object)
{
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x70.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_002D9EC0(void* object)
{
    ((FieldCallbackDispatch70*)object)->slot70();
}

/** Find a key in the receiver's fixed-size entry array. */
/** Find a key in the receiver's fixed-size entry array. */
s32 func_002D9EF0(void* object, float key)
{
    FloatKeyScanOwner_text_002D55D0_30* receiver = static_cast<FloatKeyScanOwner_text_002D55D0_30*>(object);
    s16 count = receiver->count48;
    s32 index;

    for (index = 0; index < count; index++)
    {
        if (key == receiver->entries[index].key00)
        {
            return 1;
        }
    }

    return 0;
}

void func_002D9F40(FieldWords002D9F40* object)
{
    object->words[0] = 0;
    object->words[1] = 0;
    object->words[2] = 0;
    object->words[3] = 0;
}

float func_002D9F60(const FieldFloatFirstSequence48* object)
{
    if (object->count < 2)
    {
        return 0.0f;
    }

    s32 lastIndex = object->count - 1;
    const FieldFloatFirstEntry48* last = object->entries + lastIndex;
    return last->value - object->entries[0].value;
}

/**
 * @brief Read the vector value associated with the first exactly equal key.
 * @param key Key to find.
 * @return Associated value, or a zero vector when no key matches.
 */
FieldVec4A LibQuaternionCurveTrackBase::find_key_value(float key)
{
    s32 index;

    for (index = 0; index < state.key_count; index++)
    {
        if (key == key_array[index].key)
        {
            LibQuaternionCurveTrackKey* entry = key_array + index;
            return *reinterpret_cast<const FieldVec4A*>(&entry->value);
        }
    }

    return FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002D55D0", func_002DA020);

/**
 * @brief Adjust a scalar key by whole spans determined from the endpoint records.
 * @param key Scalar key whose normalized span quotient must fit in a signed word.
 * @return Key minus the computed number of endpoint spans, or the key for zero spans.
 */
float LibQuaternionCurveTrackBase::wrap_key(float key) const
{
    s32 last_index = state.key_count - 1;
    LibQuaternionCurveTrackKey* entries = key_array;
    LibQuaternionCurveTrackKey* last = entries + last_index;
    float first = entries[0].key;
    float span = last->key - first;
    float quotient = (key - first) / span;
    s32 periods;

    if (quotient < 0.0f)
    {
        quotient -= 1.0f;
    }

    periods = quotient;

    if (periods != 0)
    {
        return key - (float)periods * span;
    }

    return key;
}

void* func_002DA110(const FieldPointerAt04* object)
{
    return object->unk04;
}

/**
 * @brief Wrap a key across the span and store its signed cycle count.
 * @param key Key position.
 * @return Wrapped key, reflected on odd ping-pong cycles.
 */
float LibWordTrackBase::update_cycle_count(float key)
{
    float first = key_array[0].key;
    float quotient = (key - first) / state.span;

    if (key < first)
    {
        quotient -= 1.0f;
    }

    state.cycle_count = quotient;

    if (state.cycle_count)
    {
        float result = key - (float)state.cycle_count * state.span;

        if ((state.before_mode == LIB_TRACK_END_PING_PONG && state.cycle_count < 0) ||
            (state.after_mode == LIB_TRACK_END_PING_PONG && state.cycle_count > 0))
        {
            s32 last_index = state.key_count - 1;
            LibWordTrackKey* last_entry = key_array + last_index;
            float last = last_entry->key;

            if (state.cycle_count & 1)
            {
                result = first + (last - result);
            }
        }

        return result;
    }

    return key;
}

/**
 * @brief Find the keys around a position, starting from the cached search index.
 * @param key Key position.
 * @param lower Receives the lower key index.
 * @param upper Receives the upper key index.
 * @return One when an end mode extends the first or last segment, otherwise zero.
 */
u8 LibWordTrackBase::find_surrounding_keys(float key, s32* lower, s32* upper)
{
    s32 index;
    s32 count;
    s32 next;

    if (state.extends_segment)
    {
        if (state.before_mode == LIB_TRACK_END_EXTEND_SEGMENT && state.cycle_count < 0)
        {
            *lower = 0;
            *upper = 1;
            state.search_index = 0;
            return 1;
        }

        if (state.after_mode == LIB_TRACK_END_EXTEND_SEGMENT && state.cycle_count > 0)
        {
            *lower = state.key_count - 2;
            *upper = state.key_count - 1;
            state.search_index = state.key_count - 2;
            return 1;
        }
    }

    index = state.search_index;
    count = state.key_count;

    while (index > 0 && key < key_array[index].key)
    {
        index--;
    }

    index = clamp_low(index, 0);

    while ((next = index + 1) < count && !(key < key_array[next].key))
    {
        index++;
    }

    if (index >= count - 1)
    {
        *lower = count - 2;
        *upper = count - 1;
    }
    else
    {
        *lower = index;
        *upper = index + 1;
    }

    state.search_index = index;
    return 0;
}

/** @brief Reset the sequence: no keys, both end modes cycling, the search indices cleared. */
void FieldFloatQuaternionTrackBase::reset()
{
    keys = 0;
    state.before_mode = LIB_TRACK_END_CYCLE;
    state.after_mode = LIB_TRACK_END_CYCLE;
    state.key_capacity = 0;
    state.key_count = 0;
    state.search_index = -1;
    state.cycle_count = 0;
    state.segment_lower = -1;
    state.segment_upper = -1;
    state.extends_segment = 0;
    state.external_keys = 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002D55D0", func_002DA3F0);

/** Set the high packed mode at 0x42 and record whether either mode equals four. */
void func_002DA4C0(void* object, u8 mode)
{
    PackedModesOwner* receiver = static_cast<PackedModesOwner*>(object);
    receiver->at42.highMode = mode;
    receiver->at42.hasModeFour = receiver->at42.lowMode == 4 || receiver->at42.highMode == 4;
}

u32 func_002DA520(const FieldWordAt30* object)
{
    return object->unk30;
}

s16 func_002DA530(const FieldSignedHalfAt38* object)
{
    return object->unk38;
}

s32 func_002DA540(void* object)
{
    return 0;
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x64.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_002DA550(void* object)
{
    ((FieldCallbackDispatch70*)object)->slot64();
}

s32 func_002DA580(void* object)
{
    return 0;
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x68.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_002DA590(void* object)
{
    ((FieldCallbackDispatch70*)object)->slot68();
}

s32 func_002DA5C0(void* object)
{
    return 0;
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x6C.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_002DA5D0(void* object)
{
    ((FieldCallbackDispatch70*)object)->slot6c();
}

void func_002DA600(void* object)
{
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x70.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_002DA610(void* object)
{
    ((FieldCallbackDispatch70*)object)->slot70();
}

void func_002DA640(FieldWords002DA640* object)
{
    object->words[0] = 0;
    object->words[1] = 0;
    object->words[2] = 0;
    object->words[3] = 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002D55D0", func_002DA660);

void* func_002DA6B0(const FieldPointerAt04* object)
{
    return object->unk04;
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x64.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_002DA6C0(void* object)
{
    ((FieldCallbackDispatch70*)object)->slot64();
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x68.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_002DA6F0(void* object)
{
    ((FieldCallbackDispatch70*)object)->slot68();
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x6C.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_002DA720(void* object)
{
    ((FieldCallbackDispatch70*)object)->slot6c();
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x70.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_002DA750(void* object)
{
    ((FieldCallbackDispatch70*)object)->slot70();
}

/** @brief Reset the keys, counts, modes and cached indices. */
void LibWordTrackBase::reset_state()
{
    key_array = 0;
    state.before_mode = LIB_TRACK_END_CYCLE;
    state.after_mode = LIB_TRACK_END_CYCLE;
    state.key_capacity = 0;
    state.key_count = 0;
    state.search_index = -1;
    state.cycle_count = 0;
    state.segment_lower = -1;
    state.segment_upper = -1;
    state.extends_segment = 0;
    state.external_keys = 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002D55D0", func_002DA810);

/**
 * @brief Bind an external keyframe array and cache its first-to-last key span.
 * @param count Keyframe count.
 * @param keys External keyframe storage.
 */
void LibQuaternionTrackBase::bind_keys(s32 count, void* keys)
{
    s32 last_index = count - 1;
    LibQuaternionTrackKey* last;
    state.external_keys = 1;
    key_array = static_cast<LibQuaternionTrackKey*>(keys);
    state.key_capacity = count;
    state.key_count = count;
    last = key_array + last_index;
    state.span = (float)last->key - (float)key_array[0].key;
}

/** Set the high packed mode at 0x22 and record whether either mode equals four. */
void func_002DA940(void* object, u8 mode)
{
    PackedModesOwner* receiver = static_cast<PackedModesOwner*>(object);
    receiver->at22.highMode = mode;
    receiver->at22.hasModeFour = receiver->at22.lowMode == 4 || receiver->at22.highMode == 4;
}

s32 func_002DA9A0(const FieldWordAt10* object)
{
    return object->unk10;
}

s16 func_002DA9B0(const FieldSignedHalfAt18* object)
{
    return object->unk18;
}

s32 func_002DA9C0(void* object)
{
    return 0;
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x64.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_002DA9D0(void* object)
{
    ((FieldCallbackDispatch70*)object)->slot64();
}

s32 func_002DAA00(void* object)
{
    return 0;
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x68.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_002DAA10(void* object)
{
    ((FieldCallbackDispatch70*)object)->slot68();
}

s32 func_002DAA40(void* object)
{
    return 0;
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x6C.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_002DAA50(void* object)
{
    ((FieldCallbackDispatch70*)object)->slot6c();
}

void func_002DAA80(void* object)
{
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x70.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_002DAA90(void* object)
{
    ((FieldCallbackDispatch70*)object)->slot70();
}

/**
 * @brief Test whether the track has a keyframe at a key.
 * @param key Key to find.
 * @return One when a keyframe sits at the key, otherwise zero.
 */
s32 LibQuaternionTrackBase::has_key(float key) const
{
    s16 count = state.key_count;
    s32 index;

    for (index = 0; index < count; index++)
    {
        if (key == key_array[index].key)
        {
            return 1;
        }
    }

    return 0;
}

void func_002DAB20(FieldWords002DAB20* object)
{
    object->words[0] = 0;
    object->words[1] = 0;
    object->words[2] = 0;
    object->words[3] = 0;
}

float func_002DAB40(const FieldSignedValueSequence18* object)
{
    if (object->count < 2)
    {
        return 0.0f;
    }

    s32 lastIndex = object->count - 1;
    const FieldSignedValueEntry8* last = object->entries + lastIndex;
    return (float)last->value - (float)object->entries[0].value;
}

/**
 * @brief Read the result pointer back after the copy, as the game does.
 * @param out Result pointer.
 */
static inline void reread_result(FieldVec4A*& out)
{
    // TODO: The game reads the result pointer back through its address after the copy and never uses it. Every
    // non-volatile form I tried gets optimised away, so I'm not sure yet what the original wrote here.
    FieldVec4A* volatile* slot = &out;
    (void)*slot;
}

/**
 * @brief FieldPackedQuaternionTrackBase's field_packed_track_find_value slot: return the value of the keyframe with the supplied key.
 * @param out Receives the keyframe value, or zero when the key is absent.
 * @param track Track to search.
 * @param key Key to find.
 */
void field_packed_track_find_value(FieldVec4A* out, const FieldPackedQuaternionTrackBase* track, float key)
{
    s32 index;

    for (index = 0; index < track->state.key_count; index++)
    {
        const FieldPackedQuaternionKey* entry = static_cast<const FieldPackedQuaternionKey*>(track->keys) + index;

        if (key == entry->key)
        {
            FieldVec4A value;
            vu0_decode_short_quaternion(entry);
            vu0_store_decoded_quaternion(&value);
            *out = value;
            reread_result(out);
            return;
        }
    }

    FieldVec4A* result = out;
    result->x = 0.0f;
    result->y = 0.0f;
    result->z = 0.0f;
    result->w = 0.0f;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002D55D0", func_002DAC90);

/**
 * @brief Wrap a key by whole spans between the first and last keys.
 * @param key Key position.
 * @return Wrapped key.
 */
float LibQuaternionTrackBase::wrap_key(float key) const
{
    s32 last_index = state.key_count - 1;
    LibQuaternionTrackKey* entries = key_array;
    LibQuaternionTrackKey* last = entries + last_index;
    float first = entries[0].key;
    float span = last->key - first;
    float position = (key - first) / span;
    s32 cycles;

    if (position < 0.0f)
    {
        position -= 1.0f;
    }

    cycles = (s32)position;

    if (cycles != 0)
    {
        return key - cycles * span;
    }

    return key;
}

void* func_002DAD80(const FieldPointerAt04* object)
{
    return object->unk04;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002D55D0", wrap_key__29FieldFloatQuaternionTrackBaseCFf);

/**
 * @brief Return the value of the first keyframe at exactly a key.
 * @param key Key to find.
 * @return Keyframe value, or a zero vector when no key matches.
 */
FieldVec4A FieldFloatQuaternionTrackBase::find_value(float key)
{
    s32 index;

    for (index = 0; index < state.key_count; index++)
    {
        if (key == static_cast<const FieldFloatQuaternionKey*>(keys)[index].key)
        {
            const FieldFloatQuaternionKey* entry = static_cast<const FieldFloatQuaternionKey*>(keys) + index;
            return *reinterpret_cast<const FieldVec4A*>(&entry->value);
        }
    }

    return FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
}

float func_002DAE80(const FieldFloatValueSequence38* object)
{
    if (object->count < 2)
    {
        return 0.0f;
    }

    s32 lastIndex = object->count - 1;
    const FieldFloatValueEntry32* last = object->entries + lastIndex;
    return last->value - object->entries[0].value;
}

/** Find a key in the receiver's fixed-size entry array. */
/** Find a key in the receiver's fixed-size entry array. */
s32 func_002DAED0(void* object, float key)
{
    FloatKeyScanOwner_text_002D55D0_20* receiver = static_cast<FloatKeyScanOwner_text_002D55D0_20*>(object);
    s16 count = receiver->count38;
    s32 index;

    for (index = 0; index < count; index++)
    {
        if (key == receiver->entries[index].key00)
        {
            return 1;
        }
    }

    return 0;
}

void func_002DAF20(FieldFloatSequenceState44* object, s32 count, FieldFloatValueEntry32* entries)
{
    object->flags43_1 = 1;
    object->entries = entries;
    object->count3a = count;
    object->count38 = count;
    const FieldFloatValueEntry32* last = object->entries + (count - 1);
    object->range34 = last->value - object->entries[0].value;
}

void* func_002DAF70(void* object)
{
    return object;
}

void* func_002DAF80(void* object)
{
    return object;
}

/** @brief Destroy the object. */
FieldFountainParticles::~FieldFountainParticles()
{
}

s32 func_002DB010(void* object)
{
    return 3;
}

void func_002DB020(FieldWordAt28* object)
{
    object->unk28 = 0;
}

float func_002DB030(void* object)
{
    return 2500.0f;
}

s32 func_002DB050(void* object)
{
    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002D55D0", fill_batch__22FieldFountainParticlesFiPv);

void func_002DB250(void* object)
{
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002D55D0", update__19FieldFountainEffectFv);

/**
 * @brief Set up the image model: primitive, fog off, flags, and the FISP image the settings select.
 * @param target The image model.
 */
void FieldFountainEffect::setup_model(LibImageModel* target)
{
    target->set_primitive(3, 1, 1, 0.5f);
    target->set_fog_enabled(0);
    target->pauses_when_culled = 0;
    target->culled_grace_time = 0.0f;
    target->blend_bucket = 1;
    target->bounds_padding = 1.0f;

    void* data = g_field_context_ref->context->archives->find_entry_data(LIB_IMAGE_SET_CHUNK_MAGIC, 0, 0);

    if (data)
    {
        u32 image;

        switch ((u8)settings.image_kind)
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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002D55D0", func_002DB790);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002D55D0", func_002DB7F0);

/** @brief Destroy the object. */
FieldFountainEffect::~FieldFountainEffect()
{
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002D55D0", func_002DB8D0);

void func_002DB9D0(FieldPointerValueState2C* object, const u8* source, u32 value)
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

s32 func_002DBA10(void* object)
{
    return 0;
}

void func_002DBA20(void* object)
{
}

float func_002DBA30(void* object)
{
    return 100.0f;
}

void func_002DBA40(void* object)
{
}

void func_002DBA50(void* object)
{
}

void func_002DBA60(void* object)
{
}

void func_002DBA70(void* object)
{
}

void func_002DBA80(void* object)
{
}

void func_002DBA90(void* object)
{
}

s32 func_002DBAA0(void* object)
{
    return 0;
}

void func_002DBAB0(void* object)
{
}

void func_002DBAC0(void* object)
{
}

void func_002DBAD0(void* object)
{
}

s32 func_002DBAE0(void* object)
{
    return 0;
}

void func_002DBAF0(void* object)
{
}

void func_002DBB00(void* object)
{
}

void func_002DBB10(void* object)
{
}

void func_002DBB20(void* object)
{
}

void func_002DBB30(void* object)
{
}

s32 func_002DBB40(void* object)
{
    return 0;
}

void func_002DBB50(void* object)
{
}

s32 func_002DBB60(void* object)
{
    return 0;
}

void func_002DBB70(void* object)
{
}

float func_002DBB80(void* object)
{
    return 0.0f;
}

void func_002DBB90(void* object)
{
}

void func_002DBBA0(void* object)
{
}

s32 func_002DBBB0(void* object)
{
    return 0;
}

void func_002DBBC0(void* object)
{
}

s32 func_002DBBD0(void* object)
{
    return 0;
}

void func_002DBBE0(void* object)
{
}

float func_002DBBF0(void* object)
{
    return 0.0f;
}

void func_002DBC00(void* object)
{
}

/** @brief Clear the links, owner and buffers. */
FieldFountainParticleArray::FieldFountainParticleArray()
{
    track_bounds = 0;
    cells = 0;
    cell_storage = 0;
    live_cells = 0;
    sub_elements = 0;
    sub_element_storage = 0;
}

FieldEntryA0* func_002DBC70(const FieldEntryArray14* object, s32 index)
{
    return &object->entries[index];
}

u8* func_002DBC90(const FieldIndexedStorageAt20* object, s32 row, s32 column)
{
    s32 index = row * (object->count - 1) + column;
    return object->data + (index << 6);
}

u32 func_002DBCB0(const FieldWordsAt0C10and1C* object)
{
    return object->unk1c;
}

u32 func_002DBCC0(const FieldWordsAt0C10and1C* object)
{
    return object->unk0c;
}

u32 func_002DBCD0(const FieldWordsAt0C10and1C* object)
{
    return object->unk10;
}

s32 func_002DBCE0(void* object)
{
    return 32;
}

s32 func_002DBCF0(const FieldWordAt14* object)
{
    return object->unk14 != 0;
}

void func_002DBD00(void* object, const void* source)
{
    u32* destinationWords = (u32*)object;
    const u32* sourceWords = (const u32*)source;
    destinationWords[3] = sourceWords[3];
    destinationWords[4] = sourceWords[4];
    ((FieldCallbackDispatch58*)object)->callback(destinationWords[3], destinationWords[4]);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002D55D0", func_002DBD40);

void* func_002DC2B0(void* receiver)
{
    *(void**)receiver = &__vt__7LibLink;
    *(void**)receiver = D_16CF78;
    *(void**)receiver = D_16D0B0;
    *(void**)receiver = D_1755D0;
    return receiver;
}

/** @brief Destroy the object. */
FieldFountainParticle::~FieldFountainParticle()
{
}

/** @brief Free the buffers, then destroy the object. */
FieldFountainParticleArray::~FieldFountainParticleArray()
{
    delete[] cell_storage;
    delete live_cells;
    delete[] sub_element_storage;
}

/**
 * @brief Advance the active cells' frame vectors and playback state into an output batch.
 * @param capacity Output budget, counted in steps of the column count.
 * @param output FieldGridOutputRecord records, each cell written at the start of its row.
 * @param preserve_row_vector Nonzero to keep the first secondary element's vector.
 */
void FieldAnimatedFountainParticleBatch::advance_into_batch(s32 capacity, void* output, s32 preserve_row_vector)
{
    advance_frame_batch<FieldFountainParticle>(this, capacity, output, preserve_row_vector);
}

float func_002DCAD0(void* object)
{
    return 1.0f;
}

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002D55D0", update__17FieldPieceShatterFv);

/** @brief Destroy the actor. */
FieldPieceFragment::~FieldPieceFragment()
{
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002D55D0", func_002DD220);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002D55D0", func_002DD3F0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002D55D0", func_002DD8D0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002D55D0", func_002DDB60);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002D55D0", func_002DDC00);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002D55D0", func_002DDC90);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002D55D0", func_002DDF90);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002D55D0", func_002DE220);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002D55D0", func_002DE6B0);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002D55D0", func_002DEF10);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002D55D0", func_002DEFB0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002D55D0", func_002DF000);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002D55D0", func_002DF440);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002D55D0", func_002DF6B0);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002D55D0", update__16FieldBoardSquareFv);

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


INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002D55D0", remove_pieces__14FieldBoardGameFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002D55D0", func_002E1080);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002D55D0", func_002E1250);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002D55D0", func_002E1730);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002D55D0", func_002E1830);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002D55D0", func_002E1C10);

#pragma push
#pragma inline_depth(5)
/** @brief Destroy the object. */
FieldPieceClash2::~FieldPieceClash2()
{
}
#pragma pop

#pragma push
#pragma inline_depth(5)
/** @brief Destroy the object. */
FieldPieceClash1::~FieldPieceClash1()
{
}
#pragma pop

#pragma push
#pragma inline_depth(5)
/** @brief Destroy the object. */
FieldPieceClash0::~FieldPieceClash0()
{
}
#pragma pop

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

s32 func_002E2E60(void* object)
{
    return 3;
}

void func_002E2E70(FieldWordAt28* object)
{
    object->unk28 = 0;
}

void func_002E2E80(void* object)
{
}

float func_002E2E90(void* object)
{
    return 2500.0f;
}

s32 func_002E2EB0(void* object)
{
    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002D55D0", func_002E2EC0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002D55D0", func_002E2F20);

/** @brief Destroy the object. */
FieldCaptureSmokeEffect::~FieldCaptureSmokeEffect()
{
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002D55D0", func_002E3000);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002D55D0", func_002E3CB0);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002D55D0", func_002E43D0);

/**
 * @brief Create and register the field's singleton effect objects that don't exist yet.
 * @return Always one.
 */
s32 create_singleton_effects(void)
{
    if (g_debris_effect == 0)
    {
        FieldDebrisEffect* object = new FieldDebrisEffect;

        if (object != 0)
        {
            g_debris_effect = object;
            g_field_context_ref->context->effects->append_node(object, -1);
        }
    }

    if (g_smoke_effect == 0)
    {
        FieldSmokeEffect* object = new FieldSmokeEffect;

        if (object != 0)
        {
            g_smoke_effect = object;
            g_field_context_ref->context->effects->append_node(object, -1);
        }
    }

    if (g_spark_effect == 0)
    {
        FieldSparkEffect* object = new FieldSparkEffect;

        if (object != 0)
        {
            g_spark_effect = object;
            g_field_context_ref->context->effects->append_node(object, -1);
        }
    }

    if (g_falling_dust_effect == 0)
    {
        FieldFallingDustEffect* object = new FieldFallingDustEffect;

        if (object != 0)
        {
            g_falling_dust_effect = object;
            g_field_context_ref->context->effects->append_node(object, -1);
        }
    }

    if (g_shared_camera_image == 0)
    {
        FieldSharedCameraImage* object = new FieldSharedCameraImage;

        if (object != 0)
        {
            g_shared_camera_image = object;
            g_field_context_ref->context->controllers->append_node(object, -1);
        }
    }

    return 1;
}

/**
 * @brief Store the named actor settings and set the body state bits they ask for.
 * @param mask Settings, NAMED_ACTOR_ bits.
 */
void FieldNamedActorBase::apply_settings(u32 mask)
{
    this->settings = mask;

    if (mask & NAMED_ACTOR_NO_NEIGHBOUR_WAKE)
    {
        wakes_neighbours = 0;
    }

    if (mask & NAMED_ACTOR_START_AWAKE)
    {
        asleep = 0;
    }

    if (mask & NAMED_ACTOR_SETTING_4)
    {
        grouped = 1;
    }

    if (mask & NAMED_ACTOR_START_HELD)
    {
        held = 1;
    }

    if (mask & NAMED_ACTOR_IGNORE_MAP_SHAPES)
    {
        ignore_map_shapes = 1;
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002D55D0", func_002E4A00);

/**
 * @brief Read a vector's length through the VU0 helper.
 * @param vector Vector to measure.
 * @return Length of its x, y and z.
 */
static inline float vector_length(const FieldVec4A* vector)
{
    FieldVec4A length;

    vu0_length_xyz(&length, vector);
    return length.x;
}

/**
 * @brief Play the hit sound, then start the spark and dust effects for a strong enough hit.
 * @param position Hit position.
 * @param vector Hit vector.
 */
void FieldNamedActorBase::on_impact(const FieldVec4A* position, const FieldVec4A* vector)
{
    float strength = vector_length(vector);
    play_hit_sound(position, strength);

    if (g_debris_effect)
    {
        s32 count = (s32)(1e-5f * strength);

        if (count > 0)
        {
            if (count > 12)
            {
                count = 12;
            }

            FieldVec4B direction = *reinterpret_cast<const FieldVec4B*>(vector);
            direction.w = 1.0f;
            lib_normalize4(&direction.x);

            const FieldVec4A& centre = reinterpret_cast<const FieldVec4A&>(world_centre);
            FieldVec4B offset;
            offset.x = position->x - centre.x;
            offset.y = position->y - centre.y;
            offset.z = position->z - centre.z;
            offset.w = 1.0f;
            lib_normalize4(&offset.x);

            vu0_add_scaled_xyz_output_last(&direction, &offset, &direction, 0.25f);

            if (count > 8)
            {
                count = 8;
            }

            static_cast<FieldParticleEffect*>(g_debris_effect)
                ->scatter_cells(position, &reinterpret_cast<const FieldVec4A&>(direction), count, (settings & NAMED_ACTOR_TAKES_BOMB) ? true : false);
        }
    }

    if (g_smoke_effect)
    {
        s32 count = (s32)(5e-6f * strength);

        if (count == 0 && !(strength <= 75000.0f))
        {
            count = 1;
        }

        if (count > 0)
        {
            FieldVec4B direction = *reinterpret_cast<const FieldVec4B*>(vector);
            direction.w = 1.0f;
            lib_normalize4(&direction.x);

            const FieldVec4A& centre = reinterpret_cast<const FieldVec4A&>(world_centre);
            FieldVec4B offset;
            offset.x = position->x - centre.x;
            offset.y = position->y - centre.y;
            offset.z = position->z - centre.z;
            offset.w = 1.0f;
            lib_normalize4(&offset.x);

            direction.x += offset.x;
            direction.y = 0.0f;
            direction.z += offset.z;
            // TODO: Writing w back keeps the game's reload and store of it; probably an element-wise copy originally.
            direction.w = direction.w;

            offset.set(*reinterpret_cast<const FieldVec4B*>(position));
            offset.y -= 12.0f;

            if (count > 6)
            {
                count = 6;
            }

            static_cast<FieldParticleEffect*>(g_smoke_effect)->launch_cells(&offset, &direction, count);
        }
    }
}

/**
 * @brief Find the shape whose name matches the fragment's name; FieldNamedActorBase::find_name_record out of line.
 * @param group_ptr Pointer to the shape tree.
 * @return Matching shape, or null when none matches.
 */
FieldShapeDescriptor* FieldPieceFragment::find_named_record(FieldShapeAttributes** group_ptr)
{
    FieldShapeDescriptor* entry;
    FieldShapeAttributes* group = *group_ptr;
    entry = reinterpret_cast<FieldShapeDescriptor*>(group + 1);
    char buffer[17];

    for (s32 index = 0; index < group->prefix.shape_count; index++, entry++)
    {
        const char* source = group->prefix.entries[entry->entry_index].name.text;
        strncpy(buffer, source, 16);
        buffer[16] = 0;

        if (strcmp(buffer, name) == 0)
        {
            return entry;
        }
    }

    return 0;
}

s32 func_002E5260(FieldConditionalFloat14* object)
{
    if ((object->unk5f4 & 1) != 0)
    {
        object->unk14 = 1.0f;
        return 0;
    }

    return 1;
}

/**
 * One-shot callback of a rising message window: holds the script's event mode (when it was off) and marks the rising
 * message open until the window closes, then deletes itself.
 */
class FieldRisingMessageHold : public FieldCallback
{
public:
    /** @brief Mark the rising message open and turn event mode on, remembering whether it was off. */
    FieldRisingMessageHold()
    {
        restore_event_mode = !g_field_context_ref->context->script->event_active;

        if (restore_event_mode)
        {
            g_field_context_ref->context->script->event_active = 1;
        }

        g_field_context_ref->context->script->rising_message_open = 1;
    }

    virtual void on_notify(void* arg);

    u8 restore_event_mode : 1;
};


/**
 * @brief Clear the rising-message mark and the event mode it turned on, then delete this object.
 * @param arg Unused.
 */
void FieldRisingMessageHold::on_notify(void* arg)
{
    if (restore_event_mode)
    {
        g_field_context_ref->context->script->event_active = 0;
    }

    g_field_context_ref->context->script->rising_message_open = 0;
    delete this;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002D55D0", func_002E5310);
