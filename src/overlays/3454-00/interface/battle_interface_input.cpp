#include "overlays/3454-00/interface/battle_interface_input.h"

struct Battle220A60Object;
struct Battle220790Object4
{
    s16 unk00;
    u8 unk02[0xC2];
};

struct Battle220790Object5
{
    u8 unk00[0x20];
    u8 unk20[0xF4];
};

struct Battle220790Object2
{
    u8 unk00[0xC7E8];
    Battle220790Object4 unkc7e8[10];
    Battle220790Object5 unkcf90[10];
};

/**
 * @brief Find the equipment values of a character: first among the eight party records, then among the ten records of
 *        the field values.
 * @param battle Battle state, not used.
 * @param character_id Character to look for.
 * @return Values inside the character's equipment record, or 0 when there is no such character.
 */
void* func_00220790(void* battle, s32 character_id)
{
    BattleState* root = g_battle;
    Battle220790Object5* party_equipment = (Battle220790Object5*)root->party_equipment;
    Battle220790Object4* party_records = (Battle220790Object4*)root->party_records;

    for (s32 i = 0; i < 8; i++)
    {
        if (character_id == party_records[i].unk00)
        {
            party_equipment += i;
            return party_equipment->unk20;
        }
    }

    s32 j;
    Battle220790Object5* field_equipment;
    Battle220790Object4* field_records;
    Battle220790Object2* field_values = root->field_values;
    field_records = field_values->unkc7e8;
    field_equipment = field_values->unkcf90;

    for (j = 0; j < 10; j++)
    {
        if (character_id == field_records[j].unk00)
        {
            field_equipment += j;
            return field_equipment->unk20;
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
    if (self->unk2d_bits.bit2 != 0 && g_battle->settings->unk24_bits.bit4 != 0)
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
    vu0_load_matrix(battle->app->screen_matrix);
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

struct Battle220A60Object2
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
    BattleData_18* unk18;
    s32 unk1c;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    u8 unk2c[0x14];
    float unk40;
    u8 unk44[4];
    u8 unk48[4];
    float unk4c;
    float unk50;
};

struct Battle220A60Object
{
    u8 unk00[0x3C6C];
    s16 unk3c6c;
    s16 unk3c6e;
};

s32 memset_guess(void* object0, s32 value1, s32 value2);

/**
 * @brief Fill the shared battle state: controllers, the viewport of the display, and the system settings and party
 *        records of the resident data.
 * @param self Battle state.
 * @param app Battle application, which holds the controllers and the display.
 */
void init_battle_data(Battle220A60Object2* self, BattleData_18* app)
{
    memset_guess(self, 0, 120);
    self->unk18 = app;
    self->unk00 = app->pads;
    Battle220A60Object* display = (Battle220A60Object*)self->unk18->display;
    self->unk40 = 1.3333334f * (1.0714285f * display->unk3c6e) / display->unk3c6c;
    self->unk1c = 0x800 - display->unk3c6c / 2;
    self->unk20 = 0x800 - display->unk3c6e / 2;
    self->unk24 = 0x800 + display->unk3c6c / 2;
    self->unk28 = 0x800 + display->unk3c6e / 2;
    ((LibDisplay*)display)->get_area_scale((float*)self->unk44, (float*)self->unk48);
    self->unk4c = self->unk24 - self->unk1c;
    self->unk50 = self->unk28 - self->unk20;
    s32 entries = (s32)resident_get_entry_table(resident_get_system());
    self->unk04 = resident_find_entry((void*)entries, 1);
    self->unk08 = resident_find_entry((void*)entries, 2);
    self->unk0c = resident_find_entry((void*)entries, 3);
    self->unk10 = resident_find_entry((void*)entries, 7);
    self->unk14 = resident_find_entry((void*)entries, 4);
}

/**
 * @brief Construct the shared battle state with the frame time of the current frame.
 * @param self Battle state.
 * @return The battle state.
 */
void* construct_battle_data(BattleState* self)
{
    self->frame_ticks = g_frame_ticks;
    self->frame_step = g_frame_ticks;
    return self;
}
