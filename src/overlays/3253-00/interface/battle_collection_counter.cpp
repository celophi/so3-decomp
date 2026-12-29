#include "overlays/3253-00/interface/battle_collection_counter.h"
#include "overlays/3253-00/characters/character_element3.h"
#include "overlays/3253-00/characters/character_element.h"
#include "overlays/3253-00/characters/character_element2.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_packets.h"

class BattleActor;

struct Battle23C590Object4;
struct Battle23D9F0Object;
struct Battle23DAE0Object;

extern u8 D_158D88[];
extern u8 D_159A30[];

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

        BattleScreenCapture* capture = new (297, g_battlecollectioncounter_cpp_name) BattleScreenCapture((LibDisplay*)g_battle->app->display, delay);

        if (capture != 0)
        {
            capture->follows_position = 1;
            capture->position = *position;
            capture->position.y -= 100.0f;
            capture->width = scaled_width * 0x10;
            capture->height = height * 0x10;
            BattleTrophyRecorder* recorder = new (300, g_battlecollectioncounter_cpp_name) BattleTrophyRecorder(capture, &self->notices[self->awarded_count], trophy - 0x3BD9, delay);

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
            g_battle->app->notices->queue_notice(0, 2, state3);
            self->awarded_count++;
        }
    }
}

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

    lib_trophy_flags_checksum(flags, (const u32*)&value, (u32*)&seal);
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
    return new (266, g_battlecollectioncounter_cpp_name) BattleScreenCapture((LibDisplay*)g_battle->app->display, value6);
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

    const LibDisplay* screen = g_battle->app->display;
    Battle23C1B0Rect rect;
    rect.left = 0x800 - screen->display_area.width / 2;
    rect.top = 0x800 - screen->display_area.height / 2;
    rect.right = screen->display_area.width / 2 + 0x800;
    rect.bottom = screen->display_area.height / 2 + 0x800;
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
        height = height * max_width / width;
        width = max_width;
        x = 0;
    }

    if (max_height < y + height)
    {
        y = max_height - height;
    }

    if (y < 0)
    {
        width = width * max_height / height;
        height = max_height;
        y = 0;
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

    BattleTrophyRecorder* task = new (269, g_battlecollectioncounter_cpp_name) BattleTrophyRecorder(window, &self->notices[self->awarded_count], trophy, delay);

    if (task == 0)
    {
        window->destroy();
        return;
    }

    g_update_list->append_node(task, -1);
    mark_message(self->trophy_flags, trophy);
    lib_trophy_flags_update_checksum(self->trophy_flags);
    self->awarded[self->awarded_count] = trophy;
    g_battle->app->notices->queue_notice(0, 2, trophy);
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

struct Battle23C590Object4
{
    u8 unk00[0x20];
    u8 unk21;
};

/**
 * @brief Test whether a message was already shown or cannot be shown now.
 * @param self Message state.
 * @param bit Bit number of the message.
 * @return True when it must not be shown.
 */
static inline bool is_message_done(BattleTrophies* self, s32 bit)
{
    if (self->is_disabled != 0)
    {
        return true;
    }

    if (self->awarded_count >= 0x20)
    {
        return true;
    }

    return ((((Battle23C590Object4*)self->trophy_flags->flags.bytes)->unk21 >> bit) & 1) != 0;
}

/**
 * @brief Count how battles started in the saved record and award the trophies for the same bad start several times in a row.
 * @param self Trophy conditions.
 * @param encounter_kind 1 rear attack, 2 ambush, 3 surrounded.
 * @param height Unused; the banner passes its vertical position.
 */
void count_encounter_kind(BattleTrophies* self, s32 encounter_kind, float height)
{
    if (self->is_disabled != 0)
    {
        return;
    }

    LibSealedRecord* record = (LibSealedRecord*)((s32)self->settings + 0xD0);

    switch (encounter_kind)
    {
    case BATTLE_ENCOUNTER_REAR_ATTACK:
    {
        set_checked_count(record, record->unk3C, 0);
        set_checked_count(record, record->encoded_surrounded_streak, 0);
        s32 count = checked_count(record, record->encoded_rear_attack_streak);
        count++;

        if (count > 100000000)
        {
            count = 100000000;
        }

        set_checked_count(record, record->encoded_rear_attack_streak, count);

        if (!is_message_done(self, 3) && count + 0x16D >= 370)
        {
            award_trophy_in_area((BattleTrophies*)self, 0x3CDC, 0, -0x780, 0x2000, 0x2700, 10);
            return;
        }

        break;
    }

    case BATTLE_ENCOUNTER_AMBUSH:
    {
        set_checked_count(record, record->encoded_rear_attack_streak, 0);
        set_checked_count(record, record->encoded_surrounded_streak, 0);
        s32 count = checked_count(record, record->unk3C);
        count++;

        if (count > 100000000)
        {
            count = 100000000;
        }

        set_checked_count(record, record->unk3C, count);

        if (!is_message_done(self, 5) && count + 0x145 >= 330)
        {
            award_trophy_in_area((BattleTrophies*)self, 0x3CDE, 0, -0x780, 0x2000, 0x2700, 10);
            return;
        }

        break;
    }

    case BATTLE_ENCOUNTER_SURROUNDED:
    {
        set_checked_count(record, record->encoded_rear_attack_streak, 0);
        set_checked_count(record, record->unk3C, 0);
        s32 count = checked_count(record, record->encoded_surrounded_streak);
        count++;

        if (count > 100000000)
        {
            count = 100000000;
        }

        set_checked_count(record, record->encoded_surrounded_streak, count);

        if (!is_message_done(self, 4) && count + 0x2CF >= 0x2D4)
        {
            award_trophy_in_area((BattleTrophies*)self, 0x3CDD, 0, -0x780, 0x2000, 0x2700, 10);
            return;
        }

        break;
    }

    default:
        set_checked_count(record, record->encoded_rear_attack_streak, 0);
        set_checked_count(record, record->unk3C, 0);
        set_checked_count(record, record->encoded_surrounded_streak, 0);
        break;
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
 * @brief Keep the battle times, count button presses and fighting party members, and award the trophies that depend on them.
 * @param self Trophy conditions.
 */
void update_battle_trophies(BattleTrophies* self)
{
    if (g_battle->status->tutorial_id > 0)
    {
        self->is_disabled = 1;
    }

    if (g_battle->status->phase >= 4)
    {
        self->battle_seconds += g_frame_seconds;

        if (!(g_battle->status->pause_flags & 0x3B))
        {
            self->unpaused_seconds += g_frame_seconds;
            self->idle_seconds += g_frame_seconds;

            if (!(self->unpaused_seconds < 600.0f))
            {
                if (!IS_TROPHY_DONE(self, 0x3CFC) && !(self->unpaused_seconds < 600.0f))
                {
                    show_play_message(self, 0x3CFC);
                }

                if (!IS_TROPHY_DONE(self, 0x3CFD) && !(self->unpaused_seconds < 3600.0f))
                {
                    show_play_message(self, 0x3CFD);
                }

                if (!IS_TROPHY_DONE(self, 0x3CFE) && !(self->unpaused_seconds < 7200.0f))
                {
                    show_play_message(self, 0x3CFE);
                }
            }

            if (!(self->idle_seconds < 60.0f) && !IS_TROPHY_DONE(self, 0x3CFF))
            {
                show_play_message(self, 0x3CFF);
            }
        }
    }

    if (self->is_disabled != 0)
    {
        return;
    }

    s32 count;
    LibSealedRecord* record = &self->settings->sealed_record;
    BattlePads* pads = g_battle->pads;

    if (pads->pads[0].pressed & pads->pads[0].button_mask)
    {
        count = checked_count(record, record->encoded_button_presses);
        count++;

        if (count > BATTLE_COUNT_LIMIT)
        {
            count = BATTLE_COUNT_LIMIT;
        }

        set_checked_count(record, record->encoded_button_presses, count);

        if (!IS_TROPHY_DONE(self, 0x3C08) && count + 0x319 >= 0x2A29)
        {
            award_trophy_in_area(self, 0x3C08, 0x400, -0x2A0, 0x1800, 0x1D40, 1);
        }

        if (!IS_TROPHY_DONE(self, 0x3C09) && count + 0x319 >= 0x189B9)
        {
            award_trophy_in_area(self, 0x3C09, 0x400, -0x2A0, 0x1800, 0x1D40, 1);
        }

        // The third trophy is tested, but the second one is awarded again.
        if (!IS_TROPHY_DONE(self, 0x3C0A) && count + 0x319 >= 0xF4559)
        {
            award_trophy_in_area(self, 0x3C09, 0x400, -0x2A0, 0x1800, 0x1D40, 1);
        }
    }

    s32 fighting;
    s32 i;
    BattleActor* actor;
    BattleCharacterManager* party;

    party = g_battle->app->characters;
    fighting = 0;

    for (i = 0; i < 11; i++)
    {
        actor = party->actors[i];

        if (actor == 0 || actor->is_enemy != 0)
        {
            continue;
        }

        if (!actor->is_down() && !is_out_of_battle((const BattleObjectB84*)actor))
        {
            fighting++;
        }
        else if (actor->is_player_controlled() != 0)
        {
            self->has_member_fallen = 1;

            if (self->hp_damage_taken == 0)
            {
                self->hp_damage_taken = 1;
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
    u8 unk04[0x1C];
    s32 unk24;
    u8 unk28[0x98];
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
        self->unk00 = (s32)D_159A30;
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
                own_flags->unk10 = (s32)D_158D88;

                if (own_flags->unk0c == 0)
                {
                    operator delete[](own_flags->unk08);
                }
            }

            operator delete(own_flags);
        }

        if (self != 0)
        {
            self->unk00 = (s32)D_157610;
            lib_object_detach_owner(self);

            if (self != 0)
            {
                self->unk00 = (s32)D_157600;

                if (self != 0)
                {
                    self->unk00 = (s32)D_1575F0;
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
    LibSystemSettings* unk18;
    LibTrophyFlags* unk1c;
    s32 unk20;
    s32 unk24;
    u8 unk28[0x80];
    s32 unka8;
    s32 unkac;
    s32 unkb0;
    s32 unkb4;
    s32 unkb8;
    Battle23DAE0Object* unkbc;
    s32 unkc0;
    s32 unkc4;
    u8 unkc8[0x8];
    s32 unkd0;
    s32 unkd4;
    s32 unkd8;
    s32 unkdc;
    s32 unke0;
    s32 unke4;
    s32 unke8;
    s32 unkec;
    s32 unkf0;
    s32 unkf4;
    s32 unkf8;
    s32 unkfc;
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
        unk10 = (s32)D_158D88;
        unk08 = 0;
        unk0c = 0;
    }
};

/**
 * @brief Allocate the trophy notices and copy the saved trophy flags. Trophies are disabled when the saved flags are damaged or turned off in the settings.
 * @param trophies Trophy conditions.
 * @return The trophy conditions.
 */
s32 construct_battle_trophies(Battle23DAE0Object6* trophies)
{
    s32 seed;
    s32 seal;
    s32 second_seed;
    s32 second_seal;
    trophies->unk00 = (s32)D_1575F0;
    trophies->unk00 = (s32)D_157600;
    trophies->unk04 = 0;
    trophies->unk08 = 0;
    trophies->unk00 = (s32)D_157610;
    trophies->unk0e = 0;
    trophies->unk0f = 0;
    trophies->unk10 = 0;
    trophies->unk00 = (s32)D_159A30;
    trophies->unk20 = func_00147180((s32)operator new[](0x1E210, 42, g_battlecollectioncounter_cpp_name), 0, 0, 0xF10, 0x20);
    Battle23DAE0Object* new_flags = new (43, g_battlecollectioncounter_cpp_name) Battle23DAE0ObjectMade;

    trophies->unkbc = new_flags;
    trophies->unkb8 = 0;
    trophies->unk24 = 0;
    trophies->unk15 = 0;
    trophies->unk18 = (LibSystemSettings*)resident_find_entry((void*)(s32)resident_get_entry_table((ResidentSystem*)(s32)resident_get_system()), RESIDENT_ENTRY_SYSTEM_SETTINGS);
    trophies->unk1c = &trophies->unk18->trophy_flags;
    LibTrophyFlags* saved_flags = trophies->unk1c;
    seed = saved_flags->checksum_seed;
    lib_trophy_flags_checksum(saved_flags, (const u32*)&seed, (u32*)&seal);

    if (saved_flags->checksum == seal)
    {
        Battle23DAE0Object* own_flags = trophies->unkbc;

        if (own_flags->unk0c == 0)
        {
            operator delete[](own_flags->unk08);
        }

        own_flags->unk00 = 300;
        own_flags->unk04 = 0x26;
        own_flags->unk08 = (u8*)operator new[]((s32)own_flags->unk04, 52, g_afx_h_name_2);
        own_flags->unk0c = 0;
        Battle23DAE0Object* cleared_flags = trophies->unkbc;
        s32 byte_count = cleared_flags->unk04;

        for (s32 i = 0; i < byte_count; i++)
        {
            cleared_flags->unk08[i] = 0;
        }

        Battle23DAE0Object* copied_flags = trophies->unkbc;
        LibTrophyFlags* source_flags = trophies->unk1c;
        s32 copy_count = copied_flags->unk04;

        for (s32 i = 0; i < copy_count; i++)
        {
            copied_flags->unk08[i] = source_flags->flags.bytes[i];
        }

        lib_trophy_flags_update_checksum((LibTrophyFlags*)trophies->unkbc);
    }

    Battle23DAE0Object* open_flags = trophies->unkbc;
    LibTrophyFlags* saved_copy = trophies->unk1c;
    s32 flag_bytes = open_flags->unk04;

    for (s32 i = 0; i < flag_bytes; i++)
    {
        open_flags->unk08[i] = saved_copy->flags.bytes[i];
    }

    LibTrophyFlags* checked_flags = trophies->unk1c;
    second_seed = checked_flags->checksum_seed;
    lib_trophy_flags_checksum(checked_flags, (const u32*)&second_seed, (u32*)&second_seal);

    if (checked_flags->checksum != second_seal || checked_difficulty(trophies->unk18) == 0 || trophies->unk18->unk18D == 0 ||
        trophies->unk18->collection_loaded == 0)
    {
        trophies->unk14 = 1;
    }
    else
    {
        trophies->unk14 = 0;
    }

    trophies->unkb4 = 0;
    trophies->unkc0 = 0;
    trophies->unkc4 = 0;
    trophies->unkd0 = 0;
    trophies->unkf8 = 0;
    trophies->unkd4 = 0;
    trophies->unkd8 = 0;
    trophies->unkdc = 0;
    trophies->unke0 = 0;
    trophies->unke4 = 0;
    trophies->unke8 = 0;
    trophies->unkec = 0;
    trophies->unkf0 = 0;
    trophies->unkf4 = 0;
    trophies->unkfc = 0;
    trophies->unka8 = 0;
    trophies->unkac = 0;
    trophies->unkb0 = 0;
    trophies->unk17 = 0;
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
        self->unk10 = (s32)D_158D88;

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
