#include "overlays/3253-00/system/debug_menu.h"
#include "overlays/3253-00/system/battle_app.h"
#include "overlays/3253-00/system/inline_methods.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"

extern FieldShapeRecord* D_1B6444;
extern FieldShapeRecord* D_1B6448;
extern char D_1B6048[4];
extern BattleDebugMenuEntry D_3D7D10[];

/** Names of the effect pools on the information page. */
struct BattleDebugPoolNames
{
    char names[5][16];
};

extern const BattleDebugPoolNames D_3D8270;
extern BattleDebugMenuEntry D_3D7FF0[];
extern const char D_3D80D0[][10];
extern s32 D_3D80E8[3];
extern const char D_3D8100[][10];
extern const char D_3D8120[][16];
extern const char D_3D8170[][32];
extern const char D_3D82C0[][10];
extern const char D_3DF438[];
extern const char D_3E0480[];
extern const char D_3E0490[];
extern const char D_3E04A0[];
extern const char D_3E04A8[];
extern const char D_3E04B0[];
extern const char D_3E0510[];
extern const char D_3E0528[];
extern const char D_3E0538[];
extern const char D_3E0548[];
extern const char D_3E0558[];
extern const char D_3E0568[];
extern const char D_3E0578[];
extern const char D_3E0588[];
extern const char D_3E0590[];
extern const char D_3E0598[];
extern const char D_3E05B0[];
extern const char D_3E05D8[];
extern const char D_3E05E8[];
extern const char D_3E05F0[];
extern const char D_3E0630[];
extern const char D_3E0640[];
extern const char D_3E0648[];
extern const char D_3E0650[];
extern const char D_3E0660[];
extern const char D_3E0680[];
extern const char D_3E06A0[];
extern const char D_3E06C0[];
extern const char D_3E06F0[];
extern const char D_3E0708[];
extern FieldPacketDrawer* g_screen_text;
extern Battle1E5920Object* D_1B6578;

void func_003F9230(LibShapeLines* lines);

void func_004D9590(FieldPacketDrawer* text, const char* string);

void func_004D91E0(FieldPacketDrawer* text, u32 color, s32 width, s32 height);

void func_004D9980(FieldPacketDrawer* text, u32 x, u32 y);

void func_004F6F40(void* display, u8 red, u8 green, u8 blue, u8 alpha);

s32 func_00460E50(FieldRuntime* runtime, s32 value);

s32 func_0024A6D0(void* pools, s32 kind);

s32 func_0042F230(void* object0, u16 value1, s32 value2, s32 value3, s16* value4, s32 value5);

s32 try_instant_defeat(BattleActor* self, s32 force, float rate);

void award_all_trophies(BattleTrophies* trophies);

/** Lines of the main page that do more than hold a value. */
enum BattleDebugMenuLine
{
    DEBUG_LINE_DAMAGE_MODE = 4,
    DEBUG_LINE_FIRST_MEMORY = 12,
    DEBUG_LINE_MEMORY_REPORT = 16,
    DEBUG_LINE_INFORMATION,
    DEBUG_LINE_COLOR_AND_SOUND,
    DEBUG_LINE_PLAYER_MENU,
    DEBUG_LINE_ENEMY_MENU,
    DEBUG_LINE_QUICK_EXIT,
    DEBUG_LINE_COUNT
};

struct BattleShapeLinesNode
{
    u8 unk00[0x8];
    BattleShapeLinesNode* next;
    u8 unk0c[0x8];
    u32 color;
    u8 unk18[0xC];
    FieldShapeRecord* record;
    u8 unk28[0x14];
    s8 unk3c_0 : 1;
    u8 is_active : 1;
    s8 group : 3;
    s8 unk3c_5 : 3;
};

struct BattleDebugActor
{
    u8 unk00[0x562];
    u8 side;
    u8 unk563[0x735];
    s8 is_invincible;
    s8 keeps_mp;
    s8 keeps_hp;
    s8 keeps_guts;
};

struct BattleDebugLight
{
    u8 unk00[0xAF];
    u8 is_enabled;
};

struct BattleDebugRenderer
{
    u8 unk00[0x4464];
    BattleDebugLight* glare;
    BattleDebugLight* flare;
};

struct BattleDebugItem
{
    u16 unk00;
    u16 id;
    u8 unk04[0x8];
};

struct BattleDebugInventory
{
    u8 unk00[0xEA60];
    BattleDebugItem items[750];
};

/**
 * @brief Get the buttons of a pad that were pressed in this frame.
 * @param pads Pads of the battle.
 * @param player Which pad.
 * @return Buttons.
 */
static inline s32 pressed_buttons_of(const BattlePads* pads, s32 player)
{
    return pads->pads[player].pressed & pads->pads[player].button_mask;
}

/**
 * @brief Read the setting that fills the gauges at the start, after checking the settings.
 * @param settings Settings.
 * @return The setting, or zero for a wrong checksum.
 */
static inline u8 is_full_active(const LibSystemSettings* settings)
{
    if (settings->checksum != (lib_compute_checksum(settings->key, &settings->checksum_start, (const u8*)&settings->checksum - &settings->checksum_start) & 0xFFFF))
    {
        return 0;
    }

    return settings->unk27;
}

/**
 * @brief Change the setting that fills the gauges at the start, unless the settings have a wrong checksum.
 * @param settings Settings.
 * @param value New setting.
 */
static inline void set_full_active(LibSystemSettings* settings, u8 value)
{
    if (settings->checksum == (lib_compute_checksum(settings->key, &settings->checksum_start, (const u8*)&settings->checksum - &settings->checksum_start) & 0xFFFF))
    {
        settings->unk27 = value;
        settings->key = resident_next_random_word();
        settings->checksum = lib_compute_checksum(settings->key, &settings->checksum_start, (const u8*)&settings->checksum - &settings->checksum_start);
    }
}

/**
 * @brief Play one of the menu sounds.
 * @param number Sound number.
 */
static inline void play_menu_sound(s32 number)
{
    resident_sound_play(g_sound, number, 0, 0, 0x7F, 0x40, 0);
}

/**
 * @brief Set the current HP to an amount within the limits, unless the HP have a wrong checksum.
 * @param record Character record.
 * @param amount Amount to set.
 * @param hp Receives the limited amount.
 * @return The limited amount, or zero (setting the down flag) for a wrong checksum.
 */
// TODO: My guess is this was the shared setter, the registers need the limited amount in a variable of the caller.
static inline s32 change_hp(LibCharacterRecord* record, s32 amount, s32& hp)
{
    if (record->hp_checksum != (record->checksum_salt ^ (record->encoded_hp ^ (record->encoded_base_hp + record->encoded_max_hp))))
    {
        lib_character_add_flags(record, 1);
        return 0;
    }

    hp = lib_character_limit_hp(record, amount);

    if (hp > decoded_max_hp(record))
    {
        hp = decoded_max_hp(record);
    }

    if (hp == 0)
    {
        lib_character_add_flags(record, 1);
    }

    if (hp != 0 && (record->encoded_mp ^ LIB_CHARACTER_XOR_WORD) != 0)
    {
        lib_character_mask_flags(record, ~1);
    }

    record->encoded_hp = hp ^ LIB_CHARACTER_XOR_WORD;
    record->hp_checksum = record->checksum_salt ^ (record->encoded_hp ^ (record->encoded_base_hp + record->encoded_max_hp));
    return hp;
}

/**
 * @brief Set the current MP to an amount within the limits, unless the MP have a wrong checksum.
 * @param record Character record.
 * @param amount Amount to set.
 * @param mp Receives the limited amount.
 * @return The limited amount, or zero (setting the down flag) for a wrong checksum.
 */
static inline s32 change_mp(LibCharacterRecord* record, s32 amount, s32& mp)
{
    if (record->mp_checksum != (record->checksum_salt ^ (record->encoded_mp ^ (record->encoded_base_mp + record->encoded_max_mp))))
    {
        lib_character_add_flags(record, 1);
        return 0;
    }

    mp = lib_character_limit_mp(record, amount);

    if (mp > decoded_max_mp(record))
    {
        mp = decoded_max_mp(record);
    }

    if (mp == 0)
    {
        lib_character_add_flags(record, 1);
    }

    if (mp != 0 && (record->encoded_hp ^ LIB_CHARACTER_XOR_WORD) != 0)
    {
        lib_character_mask_flags(record, ~1);
    }

    record->encoded_mp = mp ^ LIB_CHARACTER_XOR_WORD;
    record->mp_checksum = record->checksum_salt ^ (record->encoded_mp ^ (record->encoded_base_mp + record->encoded_max_mp));
    return mp;
}

/** @brief Color the lines of the shapes that are shown, then update them. */
void BattleShapeLines::update()
{
    BattleShapeLinesNode* node = (BattleShapeLinesNode*)&shapes;
    FieldShapeRecord* record;


    while (true)
    {
        node = node->next;
        bool is_missing = !node;

        if (is_missing || (BattleShapeLinesNode*)&shapes == node)
        {
            break;
        }

        switch (node->group)
        {
        case 0:
            if (!shows_group_0)
            {
                continue;
            }

            record = node->record;
            break;
        case 1:
            if (!shows_group_1)
            {
                continue;
            }

            record = node->record;
            break;
        case 2:
            if (!shows_group_2)
            {
                continue;
            }

            record = node->record;
            break;
        }

        if (!node->is_active)
        {
            continue;
        }

        if (record == D_1B6448)
        {
            node->color = 0x8000FFFF;
        }
        else if (record == D_1B6444)
        {
            node->color = 0x8000FF00;
        }
        else
        {
            node->color = 0x80808080;
        }
    }

    func_003F9230(this);
}

/**
 * @brief Choose the color of a shape by its kind.
 * @param shape Shape.
 * @return Color.
 */
u32 BattleShapeLines::get_shape_color(const FieldShapeDescriptor* shape)
{
    switch (shape->kind)
    {
    case 0:
        return 0x80C0C0C0;
    case 1:
        return 0x80FF0000;
    case 2:
        return 0x80000080;
    case 3:
        return 0x80C000C0;
    }

    return 0x80808080;
}

/** @brief Forget the two marked shapes. */
void BattleShapeLines::reset_marked_shapes()
{
    D_1B6448 = 0;
    D_1B6444 = 0;
}

/** @brief Show the main page with the options as they are now. */
void BattleDebugMenu::open()
{
    page = DEBUG_PAGE_MAIN;
    unk15 = 0;
    unk16 = 0;
    unk17 = 0;
    line = 0;
    cursor_offset = -8.0f;
    cursor_speed = 0.0f;
    unk4c = 4.5f;
    unk50 = 0;
    unk54 = 0;
    BattleApp*& app = g_battle->app;
    D_3D7D10[0].value = app->stops_enemies;
    D_3D7D10[1].value = app->stops_camera;
    D_3D7D10[2].value = app->has_quick_attacks;
    D_3D7D10[3].value = app->is_invincible;
    D_3D7D10[4].value = app->damage_mode;
    D_3D7D10[5].value = (s64)app->motion_blend_frames;
    D_3D7D10[6].value = (s64)app->attack_space;
    D_3D7D10[7].value = (s64)-app->levitation_height;
    D_3D7D10[8].value = app->shows_movement_shapes;
    D_3D7D10[9].value = app->shows_attack_shapes;
    D_3D7D10[10].value = app->shows_extra_shapes;
    D_3D7D10[11].value = app->motion_slot;
    D_3D7D10[15].value = app->shows_sound_info;
}

#pragma push
// TODO: My guess is this function was optimized more, only this level keeps the offset of the line in a register.
#pragma optimization_level 4
/**
 * @brief Move the cursor and change the value of the line it is on.
 * @param line Line the cursor is on.
 * @param count Number of lines.
 * @param entries Lines of the menu.
 * @return New line.
 */
s32 BattleDebugMenu::move_cursor(s32 line, s32 count, BattleDebugMenuEntry* entries)
{
    bool has_changed = false;

    if (repeated & 0x10)
    {
        line--;
        has_changed = true;
    }
    else if (repeated & 0x40)
    {
        line++;
        has_changed = true;
    }

    if (line < 0)
    {
        line = count - 1;
    }

    if (line > count - 1)
    {
        line = 0;
    }

    if (repeated & 0x20)
    {
        has_changed = true;
        entries[line].value++;
    }
    else if (repeated & 0x800)
    {
        has_changed = true;
        entries[line].value += 10;
    }

    if (repeated & 0x80)
    {
        has_changed = true;
        entries[line].value--;
    }
    else if (repeated & 0x400)
    {
        has_changed = true;
        entries[line].value -= 10;
    }

    if (has_changed)
    {
        play_menu_sound(0);
    }

    if (entries[line].value < entries[line].min)
    {
        entries[line].value = entries[line].max;
    }

    if (entries[line].value > entries[line].max)
    {
        entries[line].value = entries[line].min;
    }

    return line;
}

#pragma pop

/** @brief Draw the menu that changes every party member or every enemy, and change them when it is confirmed. */
void BattleDebugMenu::update_character_page()
{
    character_line = move_cursor(character_line, 6, D_3D7FF0);
    float scale_x = g_battle->area_scale_x;
    float scale_y = g_battle->area_scale_y;
    // TODO: My guess is every text sets the position again, only then the conversions stay at each call.
    float x;
    u32 text_y;
    func_004D91E0(g_screen_text, 0x80408080, 18, 18);
    x = 48.0f * scale_x;
    func_004D9980(g_screen_text, (u32)x, (u32)(88.0f * scale_y / 2.0f));

    if (line == DEBUG_LINE_PLAYER_MENU)
    {
        func_004D9590(g_screen_text, D_3E0480);
    }
    else
    {
        func_004D9590(g_screen_text, D_3E0490);
    }

    func_004D91E0(g_screen_text, 0x80808080, 18, 14);
    x = 48.0f * scale_x;
    func_004D9980(g_screen_text, (u32)x, (u32)(scale_y * (character_line * 14 + 116) / 2.0f));
    func_004D9590(g_screen_text, D_3E04A0);

    for (s32 i = 0; D_3D7FF0[i].name != 0; i++)
    {
        if (character_line == i)
        {
            func_004D91E0(g_screen_text, 0x80808080, -1, -1);
        }
        else
        {
            func_004D91E0(g_screen_text, 0x30505050, -1, -1);
        }

        s32 y = scale_y * (i * 14 + 116) / 2.0f;
        x = 68.0f * scale_x;
        text_y = y;
        func_004D9980(g_screen_text, (u32)x, (u32)(u16)text_y);
        func_004D9590(g_screen_text, D_3D7FF0[i].name);

        if (D_3D7FF0[i].max > 0)
        {
            char value_text[64];
            x = 376.0f * scale_x;
            text_y = y;
            func_004D9980(g_screen_text, (u32)x, (u32)(u16)text_y);
            sprintf(value_text, D_3DF438, D_3D7FF0[i].value);
            func_004D9590(g_screen_text, value_text);

            switch (i)
            {
            case 0:
            case 1:
            case 2:
            case 3:
            {
                char state_text[16];
                x = 420.0f * scale_x;
                text_y = y;
                func_004D9980(g_screen_text, (u32)x, (u32)(u16)text_y);
                sprintf(state_text, D_3E04A8, D_3D82C0[(s32)D_3D7FF0[i].value]);
                func_004D9590(g_screen_text, state_text);
                break;
            }
            }
        }
    }

    func_004D91E0(g_screen_text, 0x80408080, 18, 16);
    x = 48.0f * scale_x;
    func_004D9980(g_screen_text, (u32)x, (u32)(200.0f * scale_y / 2.0f));
    func_004D9590(g_screen_text, D_3E04B0);

    if (pressed & 0x2000)
    {
        play_menu_sound(1);
        s32 side = line != DEBUG_LINE_PLAYER_MENU;

        switch (character_line)
        {
        case 0:
        case 1:
        case 2:
        case 3:
            for (s32 i = 0; i < 11; i++)
            {
                BattleActor* actor = g_battle->app->characters->actors[i];

                if (actor != 0 && side == actor->record->stat_limit_type && !battle_actor_is_down(actor) && !is_out_of_battle((const BattleObjectB84*)actor))
                {
                    BattleDebugActor* changed = (BattleDebugActor*)actor;

                    if (character_line == 0)
                    {
                        changed->is_invincible = D_3D7FF0[character_line].value;
                    }
                    else if (character_line == 1)
                    {
                        changed->keeps_hp = D_3D7FF0[character_line].value;
                    }
                    else if (character_line == 2)
                    {
                        changed->keeps_mp = D_3D7FF0[character_line].value;
                    }
                    else
                    {
                        changed->keeps_guts = D_3D7FF0[character_line].value;
                    }
                }
            }

            break;
        case 4:
            for (s32 i = 0; i < 11; i++)
            {
                BattleActor* actor = g_battle->app->characters->actors[i];

                if (actor != 0 && side == actor->record->stat_limit_type && !battle_actor_is_down(actor) && !is_out_of_battle((const BattleObjectB84*)actor))
                {
                    s32 new_hp;
                    LibCharacterRecord* record = actor->record;
                    s32 hp;

                    if (read_character_max_hp(record) > 100000)
                    {
                        hp = D_3D7FF0[character_line].value * (read_character_max_hp(record) / 100);
                    }
                    else
                    {
                        hp = D_3D7FF0[character_line].value * read_character_max_hp(record) / 100;
                    }

                    change_hp(record, hp, new_hp);
                }
            }

            break;
        case 5:
            for (s32 i = 0; i < 11; i++)
            {
                BattleActor* actor = g_battle->app->characters->actors[i];

                if (actor != 0 && side == actor->record->stat_limit_type && !battle_actor_is_down(actor) && !is_out_of_battle((const BattleObjectB84*)actor))
                {
                    s32 new_mp;
                    LibCharacterRecord* record = actor->record;
                    s32 mp;

                    if (read_character_max_mp(record) > 100000)
                    {
                        mp = D_3D7FF0[character_line].value * (read_character_max_mp(record) / 100);
                    }
                    else
                    {
                        mp = D_3D7FF0[character_line].value * read_character_max_mp(record) / 100;
                    }

                    change_mp(record, mp, new_mp);
                }
            }

            break;
        }
    }
}

#pragma push
// TODO: My guess is this function was optimized more, only this level keeps the addresses of the color parts in registers.
#pragma optimization_level 4
/** @brief Draw the page that changes the background color and plays sounds. */
void BattleDebugMenu::update_color_and_sound_page()
{
    s32 color[4];
    s32 value;
    LibDisplay* display = (LibDisplay*)g_battle->app->display;
    u32 clear_color = display->clear_color;
    color[0] = clear_color & 0xFF;
    color[1] = (clear_color >> 8) & 0xFF;
    color[2] = (clear_color >> 16) & 0xFF;
    color[3] = 0x81;

    if (repeated & 0x10)
    {
        color_line--;
    }
    else if (repeated & 0x40)
    {
        color_line++;
    }

    if (color_line < 0)
    {
        color_line = 6;
    }

    if (color_line > 6)
    {
        color_line = 0;
    }

    if (color_line == 0)
    {
        value = color[0];
    }

    if (color_line == 1)
    {
        value = color[1];
    }

    if (color_line == 2)
    {
        value = color[2];
    }

    if (color_line == 4)
    {
        value = sound_number;
    }

    if (color_line == 5)
    {
        value = sound_pitch;
    }

    if (color_line == 6)
    {
        value = sound_volume;
    }

    if (repeated & 0x20)
    {
        value++;
    }
    else if (repeated & 0x800)
    {
        value += 10;
    }

    if (repeated & 0x80)
    {
        value--;
    }
    else if (repeated & 0x400)
    {
        value -= 10;
    }

    if (color_line < 3)
    {
        if (value > 0xFF)
        {
            value = 0;
        }

        if (value < 0)
        {
            value = 0xFF;
        }
    }
    else if (color_line == 4)
    {
        if (value > 0x237)
        {
            value = 0;
        }

        if (value < 0)
        {
            value = 0x237;
        }
    }
    else if (color_line == 5)
    {
        if (value > 0x1FFF)
        {
            value = -0x2000;
        }

        if (value < -0x2000)
        {
            value = 0x1FFF;
        }
    }
    else if (color_line == 6)
    {
        if (value > 0x7F)
        {
            value = 0;
        }

        if (value < 0)
        {
            value = 0x7F;
        }
    }

    if (color_line == 0)
    {
        color[0] = value;
    }

    if (color_line == 1)
    {
        color[1] = value;
    }

    if (color_line == 2)
    {
        color[2] = value;
    }

    if (color_line == 4)
    {
        sound_number = value;
    }

    if (color_line == 5)
    {
        sound_pitch = value;
    }

    if (color_line == 6)
    {
        sound_volume = value;
    }

    if (pressed & 0x2000)
    {
        if (color_line == 3)
        {
            func_001114E0((s32)g_sound, sound_handle, 0);
        }
        else if (color_line >= 4 && color_line < 7)
        {
            sound_handle = resident_sound_play(g_sound, sound_number, 0, 0, sound_volume, 0x40, sound_pitch);
        }
    }

    func_004F6F40(display, color[0], color[1], color[2], color[3]);
    resident_packet_add_rectangle(packet, 240, 128, 410, 300, 0xFFFFFE, color[0] | color[1] << 8 | color[2] << 16 | color[3] << 24);
    float scale_x = g_battle->area_scale_x;
    float scale_y = g_battle->area_scale_y;
    func_004D91E0(g_screen_text, 0x80808080, 24, 24);
    func_004D9980(g_screen_text, 96, (u32)(96.0f * scale_y / 2.0f));
    func_004D9590(g_screen_text, D_3E0510);

    float x;

    for (s32 i = 0; i < 7; i++)
    {
        char text[128];

        if (i == color_line)
        {
            x = 96.0f * scale_x;
            func_004D9980(g_screen_text, (u32)x, (u32)(scale_y * (i * 26 + 128) / 2.0f));
            func_004D9590(g_screen_text, D_3E04A0);
        }

        x = 128.0f * scale_x;
        func_004D9980(g_screen_text, (u32)x, (u32)(scale_y * (i * 26 + 128) / 2.0f));

        if (i < 3)
        {
            sprintf(text, D_3E0528, D_1B6048[i], color[i]);
        }
        else if (i == 3)
        {
            sprintf(text, D_3E0538);
        }
        else if (i == 4)
        {
            sprintf(text, D_3E0548, sound_number);
        }
        else if (i == 5)
        {
            sprintf(text, D_3E0558, sound_pitch);
        }
        else if (i == 6)
        {
            sprintf(text, D_3E0568, sound_volume);
        }

        func_004D9590(g_screen_text, text);
    }

    func_004D91E0(g_screen_text, 0x80808080, 16, 16);
}
#pragma pop

/** @brief Draw the page that lists how much of the pools is in use. */
void BattleDebugMenu::draw_information_page()
{
    char name[128];
    char text[128];
    // TODO: My guess is every text sets the position again, only then the conversions stay at each call.
    float x;
    float y;
    float scale_x = g_battle->area_scale_x;
    float scale_y = g_battle->area_scale_y;
    func_004D91E0(g_screen_text, 0x80808080, 16, 16);

    for (s32 i = 0; i < 8; i++)
    {
        s32 count;

        switch (i)
        {
        case 0:
            count = count_used_float_tracks(g_float_track_pool);
            break;
        case 1:
            count = count_used_vector_tracks(g_vector_track_pool);
            break;
        case 2:
            count = count_used_slerp_quaternion_tracks(g_slerp_quaternion_track_pool);
            break;
        case 3:
            count = count_used_float_curve_tracks(g_float_curve_track_pool);
            break;
        case 4:
            count = count_used_vector_curve_tracks(g_vector_curve_track_pool);
            break;
        case 5:
            count = count_used_float_quaternion_tracks(g_float_quaternion_track_pool);
            break;
        case 6:
            count = count_used_quaternion_curve_tracks(g_quaternion_curve_track_pool);
            break;
        case 7:
            count = count_used_packed_quaternion_tracks(g_quaternion_track_pool);
            break;
        }

        x = 64.0f * scale_x;
        y = scale_y * (i * 18 + 32) / 2.0f;
        func_004D9980(g_screen_text, (u32)x, (u32)y);
        sprintf(name, D_3E04A8, D_3D8170[i]);
        func_004D9590(g_screen_text, name);
        x = 380.0f * scale_x;
        y = scale_y * (i * 18 + 32) / 2.0f;
        func_004D9980(g_screen_text, (u32)x, (u32)y);
        sprintf(name, D_3DF438, count);
        func_004D9590(g_screen_text, name);
    }

    x = 64.0f * scale_x;
    y = 186.0f * scale_y / 2.0f;
    func_004D9980(g_screen_text, (u32)x, (u32)y);
    func_004D9590(g_screen_text, D_3E0578);
    BattleDebugLight* light = ((BattleDebugRenderer*)g_renderer)->glare;
    x = 380.0f * scale_x;
    y = 186.0f * scale_y / 2.0f;
    func_004D9980(g_screen_text, (u32)x, (u32)y);

    if (light->is_enabled)
    {
        func_004D9590(g_screen_text, D_3E0588);
    }
    else
    {
        func_004D9590(g_screen_text, D_3E0590);
    }

    x = 64.0f * scale_x;
    y = 204.0f * scale_y / 2.0f;
    func_004D9980(g_screen_text, (u32)x, (u32)y);
    func_004D9590(g_screen_text, D_3E0598);
    light = ((BattleDebugRenderer*)g_renderer)->flare;
    x = 380.0f * scale_x;
    y = 204.0f * scale_y / 2.0f;
    func_004D9980(g_screen_text, (u32)x, (u32)y);

    if (light->is_enabled)
    {
        func_004D9590(g_screen_text, D_3E0588);
    }
    else
    {
        func_004D9590(g_screen_text, D_3E0590);
    }

    x = 64.0f * scale_x;
    func_004D9980(g_screen_text, (u32)x, (u32)(240.0f * scale_y / 2.0f));
    sprintf(text, D_3E05B0, (s32)g_battle->ground_y, (s32)g_battle->ground_max_y);
    func_004D9590(g_screen_text, text);
    // TODO: My guess is this was the usual assignment, only then x is converted again without a new product.
    x = x;
    y = 258.0f * scale_y / 2.0f;
    func_004D9980(g_screen_text, (u32)x, (u32)y);
    func_004D9590(g_screen_text, D_3E05D8);
    x = 380.0f * scale_x;
    y = 258.0f * scale_y / 2.0f;
    func_004D9980(g_screen_text, (u32)x, (u32)y);
    sprintf(text, D_3E05E8, func_00460E50(g_field_runtime, 24));
    func_004D9590(g_screen_text, text);

    for (s32 i = 0; i < 5; i++)
    {
        BattleDebugPoolNames names = D_3D8270;
        x = 64.0f * scale_x;
        y = scale_y * (i * 18 + 294) / 2.0f;
        func_004D9980(g_screen_text, (u32)x, (u32)y);
        func_004D9590(g_screen_text, D_3E05F0);
        func_004D9590(g_screen_text, names.names[i]);
        x = 380.0f * scale_x;
        y = scale_y * (i * 18 + 294) / 2.0f;
        func_004D9980(g_screen_text, (u32)x, (u32)y);
        sprintf(text, D_3E05E8, func_0024A6D0(g_battle->app->effects, i));
        func_004D9590(g_screen_text, text);
    }
}

/** @brief Draw the main page: a bouncing cursor, the options and the messages. */
void BattleDebugMenu::draw_main_page()
{
    cursor_speed += 0.1f * g_frame_ticks;

    if (cursor_offset > 0.0f)
    {
        cursor_speed = -1.2f;
        cursor_offset = 0.0f;
    }

    cursor_offset += cursor_speed;
    float scale_x = g_battle->area_scale_x;
    float scale_y = g_battle->area_scale_y;
    func_004D91E0(g_screen_text, 0x80808080, 18, 14);
    func_004D9980(g_screen_text, (u32)((48.0f + cursor_offset) * scale_x), (u32)(scale_y * (line * 14 + 80) / 2.0f));
    func_004D9590(g_screen_text, D_3E04A0);

    // TODO: My guess is every text sets the position again, only then the conversions stay at each call.
    float x;
    u32 text_y;

    for (s32 i = 0; D_3D7D10[i].name != 0; i++)
    {
        if (line == i)
        {
            func_004D91E0(g_screen_text, 0x80808080, -1, -1);
        }
        else
        {
            func_004D91E0(g_screen_text, 0x30505050, -1, -1);
        }

        s32 y = scale_y * (i * 14 + 80) / 2.0f;
        x = 68.0f * scale_x;
        text_y = y;
        func_004D9980(g_screen_text, (u32)x, (u32)(u16)text_y);
        func_004D9590(g_screen_text, D_3D7D10[i].name);

        if (D_3D7D10[i].max > 0)
        {
            char value_text[64];
            x = 376.0f * scale_x;
            text_y = y;
            func_004D9980(g_screen_text, (u32)x, (u32)(u16)text_y);
            sprintf(value_text, D_3DF438, D_3D7D10[i].value);
            func_004D9590(g_screen_text, value_text);

            switch (i)
            {
            case 0:
            case 1:
            case 2:
            case 3:
            case 8:
            case 9:
            case 10:
            case 15:
            {
                char state_text[16];
                x = 420.0f * scale_x;
                text_y = y;
                func_004D9980(g_screen_text, (u32)x, (u32)(u16)text_y);
                sprintf(state_text, D_3E04A8, D_3D80D0[(s32)D_3D7D10[i].value]);
                func_004D9590(g_screen_text, state_text);
                break;
            }
            case 12:
            case 13:
            case 14:
            {
                char size_text[16];
                x = 420.0f * scale_x;
                text_y = y;
                func_004D9980(g_screen_text, (u32)x, (u32)(u16)text_y);
                // TODO: My guess is the unit went through a wider type, without the casts it's loaded before the value.
                s64 size = D_3D7D10[i].value * (s32)(s64)D_3D80E8[i - DEBUG_LINE_FIRST_MEMORY];

                if (size >= 0x400)
                {
                    sprintf(size_text, D_3E0630, size / 0x400, size % 0x400);
                }
                else
                {
                    sprintf(size_text, D_3E0640, size);
                }

                func_004D9590(g_screen_text, size_text);

                if (D_3D7D10[i].value > 0 && dummy_blocks[i - DEBUG_LINE_FIRST_MEMORY] == 0)
                {
                    if (line == i)
                    {
                        func_004D91E0(g_screen_text, 0x80404080, -1, -1);
                    }
                    else
                    {
                        func_004D91E0(g_screen_text, 0x30202050, -1, -1);
                    }

                    func_004D9590(g_screen_text, D_3E0648);

                    if (line == i)
                    {
                        func_004D91E0(g_screen_text, 0x80808080, -1, -1);
                    }
                    else
                    {
                        func_004D91E0(g_screen_text, 0x30505050, -1, -1);
                    }
                }

                break;
            }
            case DEBUG_LINE_DAMAGE_MODE:
            {
                char mode_text[16];
                x = 420.0f * scale_x;
                text_y = y;
                func_004D9980(g_screen_text, (u32)x, (u32)(u16)text_y);
                sprintf(mode_text, D_3E04A8, D_3D8100[(s32)D_3D7D10[i].value]);
                func_004D9590(g_screen_text, mode_text);
                break;
            }
            case DEBUG_LINE_QUICK_EXIT:
            {
                char outcome_text[16];
                x = 420.0f * scale_x;
                text_y = y;
                func_004D9980(g_screen_text, (u32)x, (u32)(u16)text_y);
                sprintf(outcome_text, D_3E04A8, D_3D8120[(s32)D_3D7D10[i].value]);
                func_004D9590(g_screen_text, outcome_text);
                break;
            }
            }
        }
    }

    if (is_full_active(g_battle->settings))
    {
        func_004D91E0(g_screen_text, 0x80208080, 19, 19);
        func_004D9980(g_screen_text, (u32)(460.0f * scale_x), (u32)(40.0f * scale_y / 2.0f));
        func_004D9590(g_screen_text, D_3E0650);
    }

    if (g_battle->app->can_take_snapshots)
    {
        func_004D91E0(g_screen_text, 0x80208080, 19, 19);
        func_004D9980(g_screen_text, (u32)(460.0f * scale_x), (u32)(64.0f * scale_y / 2.0f));
        func_004D9590(g_screen_text, D_3E0660);
    }

    if (item_message_x <= 700)
    {
        func_004D91E0(g_screen_text, 0x80208080, 19, 19);
        func_004D9980(g_screen_text, (u32)(item_message_x * scale_x), (u32)(60.0f * scale_y / 2.0f));
        func_004D9590(g_screen_text, D_3E0680);
        item_message_x += 12;
    }

    if (collection_message_x <= 700)
    {
        func_004D91E0(g_screen_text, 0x80204080, 19, 19);
        func_004D9980(g_screen_text, (u32)(collection_message_x * scale_x), (u32)(76.0f * scale_y / 2.0f));
        func_004D9590(g_screen_text, D_3E06A0);
        collection_message_x += 12;
    }
}

/** @brief Read the pad, then draw the page that is open and carry out its commands. */
void BattleDebugMenu::update()
{
    held = g_battle->pads->pads[0].held & g_battle->pads->pads[0].button_mask;
    pressed = g_battle->pads->pads[0].pressed & g_battle->pads->pads[0].button_mask;
    repeated = g_battle->pads->pads[0].repeated & g_battle->pads->pads[0].button_mask;

    if (page == DEBUG_PAGE_CLOSED)
    {
        full_active_presses = 0;
        return;
    }

    if (!(g_battle->status->requested_pause_flags & 1))
    {
        play_menu_sound(2);
        g_battle->app->stops_enemies = D_3D7D10[0].value;
        g_battle->app->stops_camera = D_3D7D10[1].value;
        g_battle->app->has_quick_attacks = D_3D7D10[2].value;
        g_battle->app->is_invincible = D_3D7D10[3].value;
        g_battle->app->damage_mode = D_3D7D10[4].value;
        g_battle->app->motion_blend_frames = D_3D7D10[5].value;
        g_battle->app->attack_space = D_3D7D10[6].value;
        g_battle->app->levitation_height = -D_3D7D10[7].value;
        g_battle->app->shows_movement_shapes = D_3D7D10[8].value;
        g_battle->app->shows_attack_shapes = D_3D7D10[9].value;
        g_battle->app->shows_extra_shapes = D_3D7D10[10].value;
        g_battle->app->motion_slot = D_3D7D10[11].value;
        g_battle->app->shows_sound_info = D_3D7D10[15].value;
        page = DEBUG_PAGE_CLOSED;
        return;
    }

    resident_packet_rewind(packet);
    packet->unk15 = 1;
    resident_packet_set_alpha_2((ResidentPacket*)packet, g_normal_blend_alpha[0]);
    resident_packet_add_rectangle(packet, 0, 0, g_battle->viewport_right - g_battle->viewport_left, g_battle->viewport_bottom - g_battle->viewport_top,
                                  0xFFFFFE, 0x58001020);

    switch (page)
    {
    case DEBUG_PAGE_MAIN:
    {
        s32 old_sizes[3];
        s32* old_size = old_sizes;
        old_sizes[2] = D_3D7D10[14].value;
        old_sizes[1] = D_3D7D10[13].value;
        old_sizes[0] = D_3D7D10[12].value;
        draw_main_page();
        line = move_cursor(line, DEBUG_LINE_COUNT, D_3D7D10);

        if (pressed & 0x2000)
        {
            switch (line)
            {
            case DEBUG_LINE_MEMORY_REPORT:
                play_menu_sound(1);
                break;
            case DEBUG_LINE_INFORMATION:
                page++;
                play_menu_sound(1);
                break;
            case DEBUG_LINE_COLOR_AND_SOUND:
                play_menu_sound(1);
                page += 2;
                break;
            case DEBUG_LINE_PLAYER_MENU:
            case DEBUG_LINE_ENEMY_MENU:
                play_menu_sound(1);
                page += 3;
                break;
            case DEBUG_LINE_QUICK_EXIT:
                if (D_3D7D10[21].value == 0)
                {
                    for (s32 i = 0; i < 11; i++)
                    {
                        BattleActor* actor = g_battle->app->characters->actors[i];

                        if (actor != 0 && ((BattleDebugActor*)actor)->side != 0 && !battle_actor_is_down(actor) && !is_out_of_battle((const BattleObjectB84*)actor))
                        {
                            try_instant_defeat(actor, 1, 1.0f);
                        }
                    }

                    g_battle->status->unk07_bits.outcome = 0;
                }
                else
                {
                    g_battle->status->unk07_bits.outcome = D_3D7D10[21].value - 1;
                }

                play_menu_sound(382);
                g_battle->status->requested_pause_flags &= ~1;
                g_battle->status->phase = 6;
                break;
            }
        }
        else if (pressed & 0x4000)
        {
            g_battle->status->requested_pause_flags &= ~1;
            play_menu_sound(2);
            page = DEBUG_PAGE_MAIN;
        }
        else if (pressed & 0x1000)
        {
            if (g_battle->status->phase == 4)
            {
                play_menu_sound(1);

                if (is_full_active(g_battle->settings))
                {
                    set_full_active(g_battle->settings, 0);
                }
                else
                {
                    set_full_active(g_battle->settings, 1);
                }

                full_active_presses++;

                if (full_active_presses >= 10)
                {
                    g_battle->app->can_take_snapshots = 1;
                }
            }
        }
        else if (pressed & 0x200)
        {
            if (g_battle->status->phase == 4)
            {
                item_message_x = -100;
                play_menu_sound(1);

                // TODO: My guess is the number of rounds was a constant, the registers need this loop around the items.
                for (s32 round = 0; round < 1; round++)
                {
                    BattleDebugItem* item = ((BattleDebugInventory*)D_1B6578)->items;

                    for (s32 i = 0; i < 750; i++, item++)
                    {
                        s16 factors[8];
                        u16 id = item->id + 1;
                        s32 quality = (u8)resident_random_below(100);
                        s32 stamina = (u8)(resident_random_below(36) + 1);

                        for (s32 j = 0; j < 8; j++)
                        {
                            if (resident_random_below(100) < 20)
                            {
                                factors[j] = 0;
                            }
                            else
                            {
                                factors[j] = 699;
                            }
                        }

                        func_0042F230(D_1B6578, id, quality, stamina, factors, 1);
                    }
                }
            }
        }
        else if (pressed & 0x100)
        {
            if (g_battle->status->phase == 4)
            {
                collection_message_x = -120;
                award_all_trophies(g_battle->status->trophies);
            }
        }

        for (s32 i = 0; i < 3; i++)
        {
            if (old_size[i] != D_3D7D10[i + DEBUG_LINE_FIRST_MEMORY].value)
            {
                if (dummy_blocks[i] != 0)
                {
                    if (i == 0)
                    {
                        operator delete(dummy_blocks[i]);
                    }
                    else if (i == 1)
                    {
                        if (g_battle->app->packet_heap != 0)
                        {
                            operator delete(dummy_blocks[i]);
                        }
                    }
                    else
                    {
                        func_00137038((s32)dummy_blocks[i]);
                    }

                    dummy_blocks[i] = 0;
                }

                if (D_3D7D10[i + DEBUG_LINE_FIRST_MEMORY].value > 0)
                {
                    if (i == 0)
                    {
                        void* heap = resident_exchange_allocation_heap(g_field_allocation_heap);
                        dummy_blocks[i] = new (327, D_3E06C0) u8[D_3D7D10[i + DEBUG_LINE_FIRST_MEMORY].value << 16];
                        resident_exchange_allocation_heap(heap);
                    }
                    else if (i == 1)
                    {
                        if (g_battle->app->packet_heap != 0)
                        {
                            void* heap = resident_exchange_allocation_heap((void*)g_battle->app->packet_heap);
                            dummy_blocks[i] = new (332, D_3E06C0) u8[D_3D7D10[i + DEBUG_LINE_FIRST_MEMORY].value << 18];
                            resident_exchange_allocation_heap(heap);
                        }
                    }
                    else
                    {
                        dummy_blocks[i] =
                            (void*)allocate_high_block((Battle1DF2F0Object*)g_battle->app, D_3D7D10[i + DEBUG_LINE_FIRST_MEMORY].value << 18, 0x80);
                    }
                }
            }
        }

        break;
    }
    case DEBUG_PAGE_INFORMATION:
        draw_information_page();

        if (pressed & 0x4000)
        {
            play_menu_sound(2);
            page = DEBUG_PAGE_MAIN;
        }

        break;
    case DEBUG_PAGE_COLOR_AND_SOUND:
        update_color_and_sound_page();

        if (pressed & 0x4000)
        {
            play_menu_sound(2);
            page = DEBUG_PAGE_MAIN;
        }

        break;
    case DEBUG_PAGE_CHARACTERS:
        update_character_page();

        if (pressed & 0x4000)
        {
            play_menu_sound(2);
            page = DEBUG_PAGE_MAIN;
        }

        break;
    }

    func_004D91E0(g_screen_text, 0x80808080, 16, 16);
    resident_packet_submit(packet, 0);
}

/** @brief Delete the packet and free the memory the menu took. */
BattleDebugMenu::~BattleDebugMenu()
{
    delete packet;
    packet = 0;

    if (dummy_blocks[0] != 0)
    {
        void* heap = resident_exchange_allocation_heap(g_field_allocation_heap);
        operator delete(dummy_blocks[0]);
        resident_exchange_allocation_heap(heap);
    }

    if (dummy_blocks[1] != 0)
    {
        operator delete(dummy_blocks[1]);
    }

    if (dummy_blocks[2] != 0)
    {
        func_00137038((s32)dummy_blocks[2]);
    }
}

/** @brief Start closed, with an empty packet and no memory taken. */
BattleDebugMenu::BattleDebugMenu()
{
    packet = new (112, D_3E06C0) LibPacketBuffer(0x40);
    FlushCache(0);
    dummy_blocks[0] = 0;
    dummy_blocks[1] = 0;
    dummy_blocks[2] = 0;
    page = DEBUG_PAGE_CLOSED;
    color_line = 0;
    sound_volume = 0x7F;
    sound_pitch = 0;
    sound_number = 0;
    sound_handle = -1;
    item_message_x = 800;
    collection_message_x = 800;
    character_line = 0;
    full_active_presses = 0;
}

/**
 * @brief Get the battle state for reading only.
 * @return The battle state.
 */
// TODO: My guess is the originals read the toggles through const accessors, the pointers are loaded again for each write.
static inline const BattleState* read_battle()
{
    return g_battle;
}

/** @brief Read the debug buttons, then advance and draw the stop watch. */
void BattleDebugKeys::update()
{
    if (pressed_buttons_of(g_battle->pads, 1) & 8)
    {
        if (read_battle()->app->shows_debug_texts == 1)
        {
            g_battle->app->shows_debug_texts = 0;
        }
        else
        {
            g_battle->app->shows_debug_texts = 1;
        }
    }

    if (pressed_buttons_of(g_battle->pads, 1) & 1)
    {
        if (read_battle()->app->unk1f4 == 1)
        {
            g_battle->app->unk1f4 = 0;
        }
        else
        {
            g_battle->app->unk1f4 = 1;
        }
    }

    if (is_stepping != 0)
    {
        g_battle->status->requested_pause_flags |= 1;
        is_stepping = 0;
    }
    else if ((pressed_buttons_of(g_battle->pads, 0) & 1) && (read_battle()->status->pause_flags & 1))
    {
        g_battle->status->requested_pause_flags &= ~1;
        is_stepping = 1;
    }

    if (is_always_enabled || g_battle->status->phase == 4)
    {
        if (pressed_buttons_of(g_battle->pads, 0) & 8)
        {
            u8 flags = read_battle()->status->pause_flags ^ 1;
            g_battle->status->requested_pause_flags = flags;

            if (menu != 0 && (flags & 1))
            {
                play_menu_sound(9);
                menu->open();
            }
        }
    }

    s32 watch_buttons = pressed_buttons_of(g_battle->pads, 1);

    if (watch_buttons & 0x2000)
    {
        if (times[1] == 0.0f)
        {
            is_timing ^= 1;
        }
        else
        {
            times[1] = 0.0f;
        }
    }
    else if (watch_buttons & 0x4000)
    {
        if (!is_timing)
        {
            times[0] = 0.0f;
            times[1] = 0.0f;
            times[2] = 0.0f;
            times[3] = 0.0f;
            times[4] = 0.0f;
            times[5] = 0.0f;
            times[6] = 0.0f;
            times[7] = 0.0f;
        }
        else
        {
            times[7] = times[6];
            times[6] = times[5];
            times[5] = times[4];
            times[4] = times[3];
            times[3] = times[2];
            times[2] = times[1];
            times[1] = times[0];
        }
    }

    if (is_timing)
    {
        times[0] += g_battle->frame_ticks;
    }

    if (times[1] > 0.0f || times[0] > 0.0f)
    {
        char text[32];
        func_004D9980(g_screen_text, 32u, 80u);
        func_004D91E0(g_screen_text, 0x80808080, 15, 10);
        func_004D9590(g_screen_text, D_3E06F0);
        func_004D91E0(g_screen_text, 0x802C7080, 34, 28);

        if (times[1] > 0.0f)
        {
            sprintf(text, D_3E0708, (s32)times[1]);
        }
        else if (times[0] > 0.0f)
        {
            sprintf(text, D_3E0708, (s32)times[0]);
        }

        func_004D9590(g_screen_text, text);
        func_004D91E0(g_screen_text, 0x80488080, 20, 18);

        for (s32 i = 1; i < 7; i++)
        {
            sprintf(text, D_3E0708, (s32)times[i + 1]);
            func_004D9590(g_screen_text, text);
        }

        func_004D91E0(g_screen_text, 0x80808080, 16, 16);
    }
}

/** @brief Destroy the menu. */
BattleDebugKeys::~BattleDebugKeys()
{
    if (menu != 0)
    {
        menu->detach_owner();
        menu->destroy();
        menu = 0;
    }
}
