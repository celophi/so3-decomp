#include "overlays/3454-00/interface/battle_collection_counter.h"
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_element2.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"

class BattleActor;

struct Battle23C590Object3;
struct Battle23C590Object4;
struct Battle23CE70Object4;
class Battle23CE70Object5;
struct Battle23D9F0Object;
struct Battle23DAE0Object;
struct Battle23DAE0Object2;
struct Battle23DAE0Object3;
struct Battle2ABD90Object2;

extern u8 D_15D788[];
extern u8 D_15E430[];

s32 func_00100B00(u32 value0, s32 value1);

s32 func_0010CF80();

void queue_notice(void* self, s32 value, s32 value2, s32 value3);

/**
 * @brief Award a trophy and take its picture around a position.
 * @param self Trophy conditions.
 * @param trophy Message number of the trophy.
 * @param position Position in the world; the picture is centered a little above it.
 * @param width Width of the picture area.
 * @param height Height of the picture area.
 * @param delay Frames to wait before the picture is taken.
 */
void award_trophy_at(BattleTrophies* self, s32 trophy, FieldVec4A* position, s32 width, s32 height, s32 delay)
{
    s32 state;
    s32 state2;
    LibTrophyFlags* flags;
    s32 scaled_width = width;

    if (self->is_disabled == 0 &&
        (flags = self->trophy_flags, state = flags->checksum_seed, lib_trophy_flags_checksum(flags, (u32*)&state, (u32*)&state2), flags->checksum == state2) &&
        self->awarded_count <= 0x1F)
    {
        if (trophy < 0x3BD9 || trophy > 0x3D04)
        {
            return;
        }

        if (self->settings->widescreen != 0)
        {
            scaled_width = scaled_width * 3 / 4;
        }

        BattleScreenCapture* capture = new (0) BattleScreenCapture((Battle3DB590Display*)g_battle->app->display, delay);

        if (capture != 0)
        {
            capture->follows_position = 1;
            capture->position = *position;
            capture->position.y -= 100.0f;
            capture->width = scaled_width * 0x10;
            capture->height = height * 0x10;
            BattleTrophyRecorder* recorder = new (0) BattleTrophyRecorder(capture, &self->notices[self->awarded_count], trophy - 0x3BD9, delay);

            if (recorder == 0)
            {
                capture->destroy();
                return;
            }

            g_update_list->append_node(recorder, -1);
            u32 state6 = trophy - 0x3BD9;
            self->trophy_flags->flags.bytes[state6 >> 3] |= (u8)(1L << (state6 & 7));
            lib_trophy_flags_update_checksum(self->trophy_flags);
            s32 state3 = trophy - 0x3BD9;
            self->awarded[self->awarded_count] = state3;
            queue_notice(g_battle->app->notices, 0, 2, state3);
            self->awarded_count++;
        }
    }
}

s32 func_00100AC0(u32 value0, s32 value1);

void queue_notice(void* self, s32 value, s32 value2, s32 value3);

struct Battle23C1B0Rect
{
    s32 left;
    s32 top;
    s32 right;
    s32 bottom;

    /** @brief Return the width in subpixels. */
    s32 width() const
    {
    return (right - left) * 16;
    }

    /** @brief Return the height in subpixels. */
    s32 height() const
    {
    return (bottom - top) * 16;
    }
};

/**
 * @brief Check the trophy flags against their checksum.
 * @param flags Trophy flags.
 * @return Whether the seal matches.
 */
static inline bool is_sealed(LibTrophyFlags* flags)
{
    s32 value = flags->checksum_seed;
    s32 seal;

    func_00457670(flags, &value, &seal);
    return flags->checksum == seal ? true : false;
}

/**
 * @brief Mark a trophy as awarded.
 * @param flags Trophy flags.
 * @param message Trophy index.
 */
static inline void mark_message(LibTrophyFlags* flags, u32 message)
{
    u32 index = message >> 3;
    flags->flags.bytes[index] |= (u8)(1L << (message & 7));
}

/**
 * @brief Allocate a message window.
 * @param value6 Layer.
 * @return Window, or null.
 */
static inline BattleScreenCapture* create_window(s32 value6)
{
    return new (0) BattleScreenCapture((Battle3DB590Display*)g_battle->app->display, value6);
}

/**
 * @brief Award a trophy with a picture of a part of the screen. The area is moved or shrunk until it fits.
 * @param self Trophy conditions.
 * @param trophy Trophy number.
 * @param x Left edge in sixteenths of a pixel.
 * @param y Top edge in sixteenths of a pixel.
 * @param width Width in sixteenths of a pixel.
 * @param height Height in sixteenths of a pixel.
 * @param delay Frames to wait before the picture is taken.
 */
void award_trophy_in_area(BattleTrophies* self, s32 trophy, s32 x, s32 y, s32 width, s32 height, s32 delay)
{
    if (self->is_disabled != 0)
    {
        return;
    }

    if (!is_sealed(self->trophy_flags))
    {
        return;
    }

    if (self->awarded_count >= BATTLE_TROPHY_LIMIT)
    {
        return;
    }

    if (trophy < 0x3BD9 || trophy > 0x3D04)
    {
        return;
    }

    trophy -= 0x3BD9;

    if (self->settings->widescreen != 0)
    {
        width = width * 3 / 4;
    }

    const BattleData_18_14* screen = g_battle->app->display;
    Battle23C1B0Rect rect;
    rect.left = 0x800 - screen->unk3c6c / 2;
    rect.top = 0x800 - screen->unk3c6e / 2;
    rect.right = screen->unk3c6c / 2 + 0x800;
    rect.bottom = screen->unk3c6e / 2 + 0x800;
    s32 max_width = rect.width();
    s32 max_height = rect.height();

    x = clamp_low(x, 0);
    y = clamp_low(y, 0);

    if (max_width < x + width)
    {
        x = max_width - width;
    }

    if (x < 0)
    {
        x = 0;
        height = height * max_width / width;
        width = max_width;
    }

    if (max_height < y + height)
    {
        y = max_height - height;
    }

    if (y < 0)
    {
        y = 0;
        width = width * max_height / height;
        height = max_height;
    }

    BattleScreenCapture* window = create_window(delay);

    if (window == 0)
    {
        return;
    }

    window->left = x;
    window->top = y;
    window->right = x + width;
    window->bottom = y + height;

    BattleTrophyRecorder* task = new (0) BattleTrophyRecorder(window, &self->notices[self->awarded_count], trophy, delay);

    if (task == 0)
    {
        window->destroy();
        return;
    }

    g_update_list->append_node(task, -1);
    mark_message(self->trophy_flags, trophy);
    func_00457520(self->trophy_flags);
    self->awarded[self->awarded_count] = trophy;
    queue_notice(g_battle->app->notices, 0, 2, trophy);
    self->awarded_count++;
}

/**
 * @brief Check whether a trophy can't be awarded, because it already was or because the flags are not valid.
 * @param self Trophy conditions.
 * @param trophy Trophy number.
 * @return Nonzero when there is nothing to award.
 */
s32 is_trophy_unavailable(BattleTrophies* self, s32 trophy)
{
    if (self->is_disabled != 0)
    {
        return 1;
    }

    if (self->awarded_count >= BATTLE_TROPHY_LIMIT)
    {
        return 1;
    }

    u32 trophy_index = trophy - 0x3BD9;
    return ((self->trophy_flags->flags.bytes[trophy_index >> 3] >> (trophy_index & 7)) & 1) != 0;
}

struct Battle23C590Object2
{
    u8 unk00[0x14];
    u8 unk14;
    u8 unk15[0x7];
    s32 unk1c;
    Battle23C590Object3* unk20;
    u8 unk24[0x4];
    s32 unk28;
};

struct Battle23C590Object3
{
    u8 unk00[0x8];
    Battle23C590Object4* unk08;
};

struct Battle23C590Object4
{
    u8 unk00[0x21];
    u8 unk21;
};

u16 func_00457470(u16 value0, const void* object1, s32 value2);

/**
 * @brief Test whether a message was already shown or cannot be shown now.
 * @param self Message state.
 * @param bit Bit number of the message.
 * @return True when it must not be shown.
 */
static inline bool is_message_done(Battle23C590Object2* self, s32 bit)
{
    if (self->unk14 != 0)
    {
        return true;
    }

    if (self->unk28 >= 0x20)
    {
        return true;
    }

    return ((self->unk20->unk08->unk21 >> bit) & 1) != 0;
}

/**
 * @brief Count how battles started in the saved record and award the trophies for the same bad start several times in a row.
 * @param self Trophy conditions.
 * @param encounter_kind 1 rear attack, 2 ambush, 3 surrounded.
 * @param height Unused; the banner passes its vertical position.
 */
void count_encounter_kind(Battle23C590Object2* self, s32 encounter_kind, float height)
{
    if (self->unk14 != 0)
    {
        return;
    }

    LibSealedRecord* record = (LibSealedRecord*)(self->unk1c + 0xD4);

    switch (encounter_kind)
    {
    case 1:
    {
        set_checked_count(record, record->unk3C, 0);
        set_checked_count(record, record->unk38, 0);
        s32 count = checked_count(record, record->unk34);
        count++;

        if (count > 100000000)
        {
            count = 100000000;
        }

        set_checked_count(record, record->unk34, count);

        if (!is_message_done(self, 0) && count + 0x16D >= 370)
        {
            award_trophy_in_area((BattleTrophies*)self, 0x3CE1, 0, -0x780, 0x2000, 0x2700, 10);
            return;
        }

        break;
    }

    case 2:
    {
        set_checked_count(record, record->unk34, 0);
        set_checked_count(record, record->unk38, 0);
        s32 count = checked_count(record, record->unk3C);
        count++;

        if (count > 100000000)
        {
            count = 100000000;
        }

        set_checked_count(record, record->unk3C, count);

        if (!is_message_done(self, 2) && count + 0x145 >= 330)
        {
            award_trophy_in_area((BattleTrophies*)self, 0x3CE3, 0, -0x780, 0x2000, 0x2700, 10);
            return;
        }

        break;
    }

    case 3:
    {
        set_checked_count(record, record->unk34, 0);
        set_checked_count(record, record->unk3C, 0);
        s32 count = checked_count(record, record->unk38);
        count++;

        if (count > 100000000)
        {
            count = 100000000;
        }

        set_checked_count(record, record->unk38, count);

        if (!is_message_done(self, 1) && count + 0x2CF >= 0x2D4)
        {
            award_trophy_in_area((BattleTrophies*)self, 0x3CE2, 0, -0x780, 0x2000, 0x2700, 10);
            return;
        }

        break;
    }

    default:
        set_checked_count(record, record->unk34, 0);
        set_checked_count(record, record->unk3C, 0);
        set_checked_count(record, record->unk38, 0);
        break;
    }
}

struct Battle23CE70Object4
{
    u8 unk00[0x78];
    Battle23CE70Object5* unk78[1];
};

class Battle23CE70Object5
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();

    virtual void func_slot24();

    virtual void func_slot28();

    virtual void func_slot2C();

    virtual void func_slot30();

    virtual void func_slot34();

    virtual void func_slot38();

    virtual void func_slot3C();

    virtual void func_slot40();

    virtual void func_slot44();

    virtual void func_slot48();

    virtual void func_slot4C();

    virtual void func_slot50();

    virtual void func_slot54();

    virtual void func_slot58();

    virtual void func_slot5C();

    virtual void func_slot60();

    virtual void func_slot64();

    virtual void func_slot68();

    virtual void func_slot6C();

    virtual void func_slot70();

    virtual void func_slot74();

    virtual void func_slot78();

    virtual void func_slot7C();

    virtual void func_slot80();

    virtual void func_slot84();

    virtual void func_slot88();

    virtual void func_slot8C();

    virtual void func_slot90();

    virtual void func_slot94();

    virtual void func_slot98();

    virtual void func_slot9C();

    virtual void func_slotA0();

    virtual void func_slotA4();

    virtual void func_slotA8();

    virtual s32 func_slotAC();

    u8 unk04[0x5C];
    u8 unk60[2544];
    FieldVec4A unka50;
};

u16 func_00457470(u16 value0, const void* object1, s32 value2);

/**
 * @brief Read a play statistic stored as a plain float.
 * @param record Encoded record.
 * @param stored Value of the record.
 * @return Its value, or 0 when the checksum is wrong.
 */
static inline float checked_float(LibSealedRecord* record, const float& stored)
{
    s32 checksum = record->checksum;
    float value;

    if (checksum != func_00457470(record->key * LIB_RECORD_CHECKSUM_KEY_FACTOR, record, (u32)&record->checksum - (u32)record))
    {
        value = 0.0f;
    }
    else
    {
        value = stored;
    }

    return value;
}

/**
 * @brief Store a float statistic and refresh the checksum when the record is valid.
 * @param record Encoded record.
 * @param stored Value of the record.
 * @param value New value.
 */
static inline void set_checked_float(LibSealedRecord* record, float& stored, float value)
{
    if (record->checksum == func_00457470(record->key * LIB_RECORD_CHECKSUM_KEY_FACTOR, record, (u8*)&record->checksum - (u8*)record))
    {
        stored = value;
        record->key = func_0010CF80();
        record->checksum = record_checksum(record);
    }
}

/**
 * @brief Show a message in the upper window.
 * @param self Message state.
 * @param message Message number.
 */
static inline void show_play_message(BattleTrophies* self, s32 message)
{
    award_trophy_in_area(self, message, 0, -0x780, 0x2000, 0x2700, 1);
}

/**
 * @brief Keep the battle, play and walking times and distances, and award the trophies that depend on them.
 * @param self Trophy conditions.
 */
void update_battle_trophies(BattleTrophies* self)
{
    if (g_battle->status->tutorial_id > 0 || g_battle->unk2c_bits.is_versus != 0)
    {
        self->is_disabled = 1;
    }

    LibSealedRecord* record = &self->settings->sealed_record;

    if (self->is_disabled != 0)
    {
        return;
    }

    if (g_battle->status->phase >= 4)
    {
        self->battle_seconds += D_1B6690;

        if (!(g_battle->status->pause_flags & 0x3B))
        {
            self->unpaused_seconds += D_1B6690;
            self->idle_seconds += D_1B6690;
            self->second_fraction += D_1B6690;

            float played = checked_float(record, ((float*)record->unk5C)[0]);

            if (!(self->second_fraction < 1.0f))
            {
                played += 1.0f;
                self->second_fraction -= 1.0f;
            }

            set_checked_float(record, ((float*)record->unk5C)[0], played);

            if (!IS_TROPHY_DONE(self, 0x3C8D) && !(played < 18000.0f))
            {
                show_play_message(self, 0x3C8D);
            }

            if (!IS_TROPHY_DONE(self, 0x3C8E) && !(played < 180000.0f))
            {
                show_play_message(self, 0x3C8E);
            }

            if (!IS_TROPHY_DONE(self, 0x3C8F) && !(played < 360000.0f))
            {
                show_play_message(self, 0x3C8F);
            }

            if (!(self->unpaused_seconds < 600.0f))
            {
                if (!IS_TROPHY_DONE(self, 0x3D00) && !(self->unpaused_seconds < 3600.0f))
                {
                    show_play_message(self, 0x3D00);
                }

                if (!IS_TROPHY_DONE(self, 0x3D01) && !(self->unpaused_seconds < 7200.0f))
                {
                    show_play_message(self, 0x3D01);
                }
            }

            if (!(self->idle_seconds < 60.0f) && !IS_TROPHY_DONE(self, 0x3D02))
            {
                show_play_message(self, 0x3D02);
            }
        }
    }

    if (g_battle->pads->pads[0].pressed & g_battle->pads->pads[0].button_mask)
    {
        s32 count = checked_count(record, record->unk14);
        count++;

        if (count > BATTLE_COUNT_LIMIT)
        {
            count = BATTLE_COUNT_LIMIT;
        }

        set_checked_count(record, record->unk14, count);
        count += 0x319;

        if (!IS_TROPHY_DONE(self, 0x3C0C) && count >= 0x2A29)
        {
            award_trophy_in_area(self, 0x3C0C, 0x400, -0x2A0, 0x1800, 0x1D40, 1);
        }

        if (!IS_TROPHY_DONE(self, 0x3C0D) && count >= 0x189B9)
        {
            award_trophy_in_area(self, 0x3C0D, 0x400, -0x2A0, 0x1800, 0x1D40, 1);
        }

        if (!IS_TROPHY_DONE(self, 0x3C0E) && count >= 0xF4559)
        {
            award_trophy_in_area(self, 0x3C0E, 0x400, -0x2A0, 0x1800, 0x1D40, 1);
        }
    }

    Battle23CE70Object4* actors = (Battle23CE70Object4*)g_battle->app->characters;
    s32 fighting = 0;
    self->frames_since_defeat++;

    if (g_battle->status->phase >= 4)
    {
        for (s32 i = 0; i < 11; i++)
        {
            Battle23CE70Object5* actor = actors->unk78[i];

            if (actor == 0 || battle_get_side((BattleActor*)actor, 0) != 0)
            {
                continue;
            }

            if (!battle_actor_is_down((BattleActor*)actor) && !is_out_of_battle((const BattleObjectB84*)actor))
            {
                fighting++;

                if (g_battle->status->pause_flags == 0)
                {
                    FieldVec4A step = actor->unka50;
                    float length = vector_length(&step);
                    float walked = checked_float(record, ((float*)record->unk5C)[1]);
                    walked += length;
                    set_checked_float(record, ((float*)record->unk5C)[1], walked);

                    if (!IS_TROPHY_DONE(self, 0x3D04) && !(walked < 4219500.0f))
                    {
                        FieldVec4A* position = (FieldVec4A*)actor->unk60;
                        award_trophy_at(self, 0x3D04, position, 0xC0, 0xEA, 2);
                    }
                }

                for (s32 j = 0; j < 11; j++)
                {
                    Battle23CE70Object5* enemy = actors->unk78[j];

                    if (enemy != 0 && battle_get_side((BattleActor*)enemy, 0) == 1 && !battle_actor_is_down((BattleActor*)enemy) &&
                        get_gap_between_actors((BattleActor*)actor, (Battle2ABD90Object2*)enemy) < 500.0f)
                    {
                        self->has_come_close = 1;
                    }
                }
            }
            else if (actor->func_slotAC() != 0)
            {
                self->has_member_fallen = 1;

                if (self->hp_damage_taken == 0)
                {
                    self->hp_damage_taken = 1;
                }
            }
        }
    }

    if (fighting >= self->most_standing_members)
    {
        self->most_standing_members = fighting;
    }
}

struct Battle23D9F0Object2
{
    s32 unk00;
    u8 unk04[0x20];
    s32 unk24;
    u8 unk28[0xA8];
    Battle23D9F0Object* unkd0;
};

struct Battle23D9F0Object
{
    u8 unk00[0x8];
    void* unk08;
    u8 unk0c;
    u8 unk0d[0x3];
    s32 unk10;
};

/**
 * @brief Destroy the trophy conditions with their notices and their copy of the trophy flags.
 * @param self Trophy conditions, may be null.
 * @param delete_flag Above zero to free the memory as well.
 * @return The trophy conditions.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* destroy_battle_trophies(Battle23D9F0Object2* self, s16 delete_flag)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15E430;
        s32 notice_storage = self->unk24;

        if (notice_storage != 0)
        {
            operator delete[]((void*)(notice_storage - 0x10));
        }

        Battle23D9F0Object* own_flags = self->unkd0;

        if (own_flags != 0)
        {
            if (own_flags != 0)
            {
                own_flags->unk10 = (s32)D_15D788;

                if (own_flags->unk0c == 0)
                {
                    operator delete[](own_flags->unk08);
                }
            }

            operator delete(own_flags);
        }

        if (self != 0)
        {
            self->unk00 = (s32)D_15BE60;
            lib_object_detach_owner(self);

            if (self != 0)
            {
                self->unk00 = (s32)D_15BE50;

                if (self != 0)
                {
                    self->unk00 = (s32)D_15BE40;
                }
            }
        }

        if (delete_flag > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle23DAE0Object6
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    u8 unk0c[0x2];
    s8 unk0e;
    s8 unk0f;
    s32 unk10;
    s8 unk14;
    s8 unk15;
    s8 unk16;
    s8 unk17;
    s8 unk18;
    u8 unk19[0x3];
    Battle23DAE0Object2* unk1c;
    Battle23DAE0Object3* unk20;
    s32 unk24;
    s32 unk28;
    u8 unk2c[0x80];
    s32 unkac;
    s32 unkb0;
    s32 unkb4;
    s32 unkb8;
    s32 unkbc;
    s32 unkc0;
    s32 unkc4;
    s32 unkc8;
    s32 unkcc;
    Battle23DAE0Object* unkd0;
    s32 unkd4;
    s32 unkd8;
    u8 unkdc[0x8];
    s32 unke4;
    s32 unke8;
    s32 unkec;
    s32 unkf0;
    s32 unkf4;
    s32 unkf8;
    s32 unkfc;
    s32 unk100;
    s32 unk104;
    s32 unk108;
    s32 unk10c;
    s32 unk110;
};

struct Battle23DAE0Object
{
    s32 unk00;
    u32 unk04;
    u8* unk08;
    u8 unk0c;
    u8 unk0d[0x3];
    s32 unk10;
    u8 unk14[0xC];
};

struct Battle23DAE0Object2Bits25
{
    u8 bit0 : 6;
    u8 bit6 : 1;
    u8 bit7 : 1;
};

struct Battle23DAE0Object2
{
    u8 unk00[0x25];
    union
    {
    u8 unk25;
    Battle23DAE0Object2Bits25 unk25_bits;
    };
    u8 unk26[2];
    u8 unk28;
    u8 unk29[0x7B];
    u16 unka4;
    u16 unka6;
    u8 unka8[0xE5];
    u8 unk18d;
    u8 unk18e[0x1A];
    u8 unk1a8[1];
};

struct Battle23DAE0Object3
{
    u8 unk00[0x8];
    u8* unk08;
    u8 unk0c[0xC];
    s32 unk18;
    s32 unk1c;
};

s32 func_00100AC0(u32 value0, s32 value1);

u16 func_00457470(u16 value0, const void* object1, s32 value2);

struct Battle23DAE0ObjectInit : Battle23DAE0Object
{
    Battle23DAE0ObjectInit()
    {
    }

    ~Battle23DAE0ObjectInit();
};

struct Battle23DAE0ObjectMade : Battle23DAE0ObjectInit
{
    Battle23DAE0ObjectMade()
    {
    unk10 = (s32)D_15D788;
    unk08 = 0;
    unk0c = 0;
    }
};

/**
 * @brief Read the saved setting after validating its checksum.
 * @param settings Saved settings.
 * @return The setting, or zero for an invalid checksum.
 */
static inline u8 setting_value(Battle23DAE0Object2* settings)
{
    if (settings->unka4 != func_00457470(settings->unka6, settings->unk26, (u8*)&settings->unka4 - settings->unk26))
    {
        return 0;
    }

    return settings->unk28;
}

/**
 * @brief Allocate the trophy notices and copy the saved trophy flags. Trophies are disabled when the saved flags are damaged or turned off in the settings.
 * @param trophies Trophy conditions.
 * @return Nonzero on success.
 */
s32 construct_battle_trophies(Battle23DAE0Object6* trophies)
{
    s32 seed;
    s32 seal;
    s32 second_seed;
    s32 second_seal;
    trophies->unk00 = (s32)D_15BE40;
    trophies->unk00 = (s32)D_15BE50;
    trophies->unk04 = 0;
    trophies->unk08 = 0;
    trophies->unk00 = (s32)D_15BE60;
    trophies->unk0e = 0;
    trophies->unk0f = 0;
    trophies->unk10 = 0;
    trophies->unk00 = (s32)D_15E430;
    trophies->unk24 = func_00142F10(func_00100B00(0x1E210, 0), 0, 0, 0xF10, 0x20);
    Battle23DAE0Object* new_flags = new (0) Battle23DAE0ObjectMade;

    trophies->unkd0 = new_flags;
    trophies->unkc0 = 0;
    trophies->unkb8 = 0;
    trophies->unk28 = 0;
    trophies->unk15 = 0;
    trophies->unk1c = (Battle23DAE0Object2*)func_00101440(func_00101290(func_0010D8E0()), 1);
    trophies->unk20 = (Battle23DAE0Object3*)trophies->unk1c->unk1a8;
    Battle23DAE0Object3* saved_flags = trophies->unk20;
    seed = saved_flags->unk18;
    func_00457670(saved_flags, &seed, &seal);

    if (saved_flags->unk1c == seal)
    {
        Battle23DAE0Object* own_flags = trophies->unkd0;

        if (own_flags->unk0c == 0)
        {
            func_00100BE0(own_flags->unk08);
        }

        own_flags->unk00 = 300;
        own_flags->unk04 = 0x26;
        own_flags->unk08 = (u8*)func_00100B00((s32)own_flags->unk04, 0);
        own_flags->unk0c = 0;
        Battle23DAE0Object* cleared_flags = trophies->unkd0;
        s32 byte_count = cleared_flags->unk04;

        for (s32 i = 0; i < byte_count; i++)
        {
            cleared_flags->unk08[i] = 0;
        }

        Battle23DAE0Object* copied_flags = trophies->unkd0;
        Battle23DAE0Object3* source_flags = trophies->unk20;
        s32 copy_count = copied_flags->unk04;

        for (s32 i = 0; i < copy_count; i++)
        {
            copied_flags->unk08[i] = source_flags->unk08[i];
        }

        func_00457520(trophies->unkd0);
    }

    Battle23DAE0Object3* checked_flags = trophies->unk20;
    second_seed = checked_flags->unk18;
    func_00457670(checked_flags, &second_seed, &second_seal);

    if (checked_flags->unk1c != second_seal || setting_value(trophies->unk1c) == 0 || trophies->unk1c->unk18d == 0 || trophies->unk1c->unk25_bits.bit6 == 0)
    {
        trophies->unk14 = 1;
    }
    else
    {
        trophies->unk14 = 0;
    }

    trophies->unkc4 = 0;
    trophies->unkc8 = 0;
    trophies->unkbc = 0;
    trophies->unkd4 = 0;
    trophies->unkd8 = 0;
    trophies->unke4 = 0;
    trophies->unk10c = 0;
    trophies->unkcc = 0;
    trophies->unke8 = 0;
    trophies->unkec = 0;
    trophies->unkf0 = 0;
    trophies->unkf4 = 0;
    trophies->unkf8 = 0;
    trophies->unkfc = 0;
    trophies->unk100 = 0;
    trophies->unk104 = 0;
    trophies->unk108 = 0;
    trophies->unk110 = 0;
    trophies->unkac = 0;
    trophies->unkb0 = 0;
    trophies->unkb4 = 0;
    trophies->unk17 = 0;
    trophies->unk18 = 0;
    trophies->unk16 = 0;
    return (s32)trophies;
}

struct Battle23DF60Object
{
    u8 unk00[0x8];
    void* unk08;
    u8 unk0c;
    u8 unk0d[0x3];
    s32 unk10;
};

/**
 * @brief Destroy a set of trophy flags.
 * @param self Trophy flags, may be null.
 * @param delete_flag Above zero to free the memory as well.
 * @return The trophy flags.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* destroy_trophy_flag_set(Battle23DF60Object* self, s16 delete_flag)
{
    if (self != 0)
    {
        self->unk10 = (s32)D_15D788;

        if (self->unk0c == 0)
        {
            operator delete[](self->unk08);
        }

        if (delete_flag > 0)
        {
            operator delete(self);
        }
    }

    return self;
}
