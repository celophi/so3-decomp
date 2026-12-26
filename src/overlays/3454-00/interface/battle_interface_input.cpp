#include "overlays/3454-00/interface/battle_interface_input.h"
#include "overlays/1067-00/field_runtime.h"

/**
 * @brief Find the name of a character: first among the eight party records, then among the ten records of the field
 *        values.
 * @param character_id Character to look for.
 * @return Name inside the character's equipment record, or null when there is no such character.
 */
char* BattleCharacterNames::get_character_name(s32 character_id)
{
    BattleState* battle = g_battle;
    LibCharacterEquipment* equipment = battle->party_equipment;
    LibCharacterRecord* records = battle->party_records;

    for (s32 i = 0; i < 8; i++)
    {
        if (character_id == records[i].character_id)
        {
            equipment += i;
            return equipment->character_name;
        }
    }

    s32 i;
    LibCharacterEquipment* reserve_equipment;
    LibCharacterRecord* reserve_records;
    FieldRuntimeValues* field_values = battle->field_values;
    reserve_records = field_values->reserve_records;
    reserve_equipment = field_values->reserve_equipment;

    for (i = 0; i < 10; i++)
    {
        if (character_id == reserve_records[i].character_id)
        {
            reserve_equipment += i;
            return reserve_equipment->character_name;
        }
    }

    return 0;
}

struct Battle220840ObjectBits2d
{
    u8 bit0 : 2;
    u8 bit2 : 1;
    u8 bit3 : 5;
};

struct Battle220840Object
{
    u8 unk00[0x2D];
    union
    {
    u8 unk2d;
    Battle220840ObjectBits2d unk2d_bits;
    };
};

/**
 * @brief Play a voice of the announcer, when the bank is loaded and battle voices are on.
 * @param self Battle state.
 * @param sound_id Voice.
 * @return Sound handle, or -1.
 */
s32 play_announcer_voice(Battle220840Object* self, s32 sound_id)
{
    if (self->unk2d_bits.bit2 != 0 && g_battle->settings->battle_voices != 0)
    {
        return resident_sound_play(g_sound, sound_id, 7, 0, 0x7F, 0x40, 0);
    }

    return -1;
}

/**
 * @brief Check whether a position is outside of the picture or far from the camera.
 * @param battle Battle state.
 * @param position Position.
 * @return One when the position is not visible, else zero.
 */
s32 is_off_screen(BattleState* battle, const FieldVec4A* position)
{
    FieldVec4A offset;
    FieldVec4A screen_position;
    FieldVec4A* difference = &offset;
    vu0_subtract_loaded_xyz(difference, position, (void*)((s32)battle->app->camera + 0x20));

    if (!(vector_length(difference) < 1600.0f))
    {
        return 1;
    }

    float near_width = 640.0f;
    float x = battle->viewport_width;
    float height = 448.0f;
    float y = battle->viewport_height;
    vu0_set_vf20_vf21_vf22_vf23_vf30(near_width, x, height, y, 2048.0f);
    vu0_div_q_vf20x_vf21x();
    vu0_load_matrix(&battle->app->screen_matrix);
    vu0_load_position_vf5(position);
    vu0_link_wait_q();
    vu0_addq_x_vf31_vf0_q();
    vu0_skin_vertex_run_one_after_two_nops();
    vu0_battle_step6();
    vu0_link_wait_q();
    vu0_addq_y_vf31_vf0_q_mul_xy_vf6_vf6_vf31();
    vu0_read_vf6(&screen_position);

    if (!(screen_position.x <= 320.0f) || screen_position.x < -320.0f || !(screen_position.y <= 224.0f) || screen_position.y < -224.0f ||
        screen_position.z < 0.0f)
    {
        return 1;
    }

    return 0;
}

/**
 * @brief Fill the shared battle state: the pads, the viewport of the display, and the system settings and party
 *        records of the resident data.
 * @param app Battle app, which holds the pads and the display.
 */
void BattleState::init(BattleApp* app)
{
    memset(this, 0, sizeof(*this));
    this->app = app;
    pads = app->pads;
    LibDisplay* display = this->app->display;
    aspect_ratio = 1.3333334f * (1.0714285f * display->display_area.height) / display->display_area.width;
    viewport_left = 0x800 - display->display_area.width / 2;
    viewport_top = 0x800 - display->display_area.height / 2;
    viewport_right = 0x800 + display->display_area.width / 2;
    viewport_bottom = 0x800 + display->display_area.height / 2;
    display->get_area_scale(&area_scale_x, &area_scale_y);
    viewport_width = viewport_right - viewport_left;
    viewport_height = viewport_bottom - viewport_top;
    ResidentEntryTable* entries = resident_get_entry_table(resident_get_system());
    settings = (LibSystemSettings*)resident_find_entry(entries, 1);
    party_records = (LibCharacterRecord*)resident_find_entry(entries, 2);
    party_equipment = (LibCharacterEquipment*)resident_find_entry(entries, 3);
    bonus_values = (LibProtectedValues*)resident_find_entry(entries, 7);
    field_values = (FieldRuntimeValues*)resident_find_entry(entries, 4);
}

/** @brief Start with the frame time of the current frame. */
BattleState::BattleState()
{
    frame_ticks = g_frame_ticks;
    frame_step = g_frame_ticks;
}
