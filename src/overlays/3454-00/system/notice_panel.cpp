#include "overlays/3454-00/system/notice_panel.h"
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/system/packet_helpers.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/system/screen_pass.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_packets.h"

class BattleActor;

class BattleEnemyActor;

extern s16 D_3DC190[];

struct Battle1F8F80Vertex
{
    u32 color;
    u8 unk04[0x4];
    s64 position;
};

struct Battle1F8F80Panel
{
    s64 unk00;
    s64 unk08;
    s64 unk10;
    Battle1F8F80Vertex vertices[4];
    s64 unk58;
};

struct Battle1F8F80Sprite
{
    s64 unk00;
    s64 unk08;
    s64 unk10;
    u32 color[2];
    float uv_start[2];
    s64 start;
    float uv_end[2];
    s64 end;
};

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Draw the background of the notice and the images of its header. Colors and images depend on the kind of the
 * notice.
 * @param self Notice panel.
 */
void draw_notice_panel(BattleNoticePanel* self)
{
    self->is_buffer_ready[self->fill_index] = 0;
    LibPacketBuffer* buffer = self->packets[self->fill_index];
    resident_packet_rewind(buffer);
    buffer->unk15 = 1;
    resident_packet_set_alpha_2((ResidentPacket*)buffer, *(s64*)0x4ED330);
    u16 page = g_battle->status->image_address;
    u16 block = g_battle->status->palette_address;
    resident_packet_set_tex0_2((ResidentPacket*)buffer, (((u64)block << 6) & ~0x3FULL) << 31 | 0x8000000621300000ULL);
    resident_packet_set_tex0_2((ResidentPacket*)buffer, (u64)page | 0x626C20000ULL | (u64)block << 37);
    s64* packet = (s64*)resident_packet_reserve((ResidentPacket*)buffer, 9);
    Battle1F8F80Panel* panel = (Battle1F8F80Panel*)packet;
    float alpha = self->opacity;
    float scale_x = self->area_scale_x;
    float scale_y = self->area_scale_y;
    float left = self->viewport_left;
    float top = self->viewport_top;
    float width = 35.0f + self->text_width;
    float height = 1.1f * self->text_height;

    if (width <= 150.0f)
    {
        width = 150.0f;
    }

    float x = left + (320.0f + (-320.0f + self->x)) * scale_x;
    float y = top + scale_y * (0.5f * (224.0f + (-172.0f + self->y) + 0.4f * self->text_height));
    u32 left_color;
    u32 right_color;

    if (self->kind == 0)
    {
        left_color = 0x7078A840;
        right_color = 0x8501802;
    }
    else if (self->kind == 1)
    {
        left_color = 0x7044B890;
        right_color = 0x8605010;
    }
    else
    {
        left_color = 0x7078B040;
        right_color = 0x8581802;
    }

    panel->unk00 = self->shaded_quad_tag[0];
    panel->unk08 = self->shaded_quad_tag[1];
    panel->unk10 = 0x24C;
    panel->vertices[0].color = scale_alpha(left_color, alpha);
    panel->vertices[0].position = pack_position(x, y, 0xFFF3E3);
    panel->vertices[1].color = scale_alpha(right_color, alpha);
    panel->vertices[1].position = (s64)(s32)(16.0f * y) << 16 | (s64)(s32)(16.0f * (x + (20.0f + width) * scale_x)) | (s64)0xFFF3E3 << 32;
    panel->vertices[2].color = scale_alpha(left_color, alpha);
    panel->vertices[2].position = pack_position(x, y + 0.5f * (scale_y * height), 0xFFF3E3);
    panel->vertices[3].color = scale_alpha(right_color, alpha);
    panel->vertices[3].position = pack_position(x + width * scale_x, y + 0.5f * (scale_y * height), 0xFFF3E3);
    panel->unk58 = 0;
    packet += 12;
    x += 18.0f * scale_x;
    y += 0.5f * height * scale_y;
    s32 first;
    s32 count;

    if (self->kind == 0)
    {
        count = 1;
        first = 0;
    }
    else if (self->kind == 1)
    {
        count = 2;
        first = 1;
    }
    else
    {
        count = 2;
        first = 3;
    }

    for (s32 i = first; i < count + first; i++)
    {
        BattleImageRegion* image = get_image(D_3DC190[i]);
        float image_width = (float)(u32)image->width * scale_x;
        float image_height = 1.08f * (0.5f * (float)(u32)image->height * scale_y);

        if (i == first)
        {
            y -= 1.08f * (0.5f * image_height);
        }

        Battle1F8F80Sprite* sprite = (Battle1F8F80Sprite*)packet;
        sprite->unk00 = self->sprite_tag[0];
        sprite->unk08 = self->sprite_tag[1];
        sprite->unk10 = 0x256;
        set_color(sprite->color, make_color(alpha, 0x508070));
        float* uv = sprite->uv_start;
        set_uv(uv, image->uv_start);
        sprite->start = pack_position(x, y, 0xFFF3E3);
        float* uv2 = sprite->uv_end;
        set_uv(uv2, image->uv_end);
        sprite->end = (s64)((s32)(x + image_width) << 4) | (s64)((s32)(y + image_height) << 4) << 16 | (s64)0xFFF3E3 << 32;
        x += image_width - 1.0f;
        packet += 8;
    }

    resident_packet_align_cursor((ResidentPacket*)buffer, (u8*)(s32)packet);
    self->is_buffer_ready[self->fill_index] = 1;
}
#pragma pop

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Set the text, colors and size for the current line of a notice, and measure it.
 * @param self Notice panel.
 */
void set_notice_line(BattleNoticePanel* self)
{
    float text_scale;
    float spacing;
    s32 tint;
    s32 draw_color;
    LibTextWidget* text;
    s32 text_resource;
    s32 message;
    LibCharacterRecord* record;
    u8 line_kind;
    text = self->text;

    if (text != 0)
    {
        text->enabled = 1;
        tint = 0x808080;
        BattleActor* actor = self->actor;
        draw_color = 0x20202;

        if (actor != 0)
        {
            record = actor->record;
        }
        else
        {
            record = 0;
        }

        s32 line = self->line;
        spacing = 1.8f;
        line_kind = self->line_kinds[line];

        switch (line_kind)
        {
        case 0:
            message = record->character_id;
            text_resource = g_battle->status->character_names;

            if (battle_get_side((BattleActor*)actor, 0) == 0)
            {
                message += 0x2BB;
            }

            break;
        case 1:
            text_resource = g_battle->status->battle_messages;

            if (is_status_immune((const BattleObjectB84*)actor) || !(self->actor->invincibility_timer < 672183.9f))
            {
                message = 9;
            }
            else
            {
                g_field_runtime->message_arguments[0] = character_hp(record);
                s32 max_hp = character_max_hp(record);
                message = 7;
                g_field_runtime->message_arguments[1] = max_hp;
            }

            break;
        case 2:
            text_resource = g_battle->status->battle_messages;

            if (is_status_immune((const BattleObjectB84*)actor) || !(self->actor->invincibility_timer < 673965.8f))
            {
                message = 10;
            }
            else
            {
                g_field_runtime->message_arguments[0] = character_mp(record);
                s32 max_mp = character_max_mp(record);
                message = 8;
                g_field_runtime->message_arguments[1] = max_mp;
            }

            break;
        case 3:
            text_resource = g_battle->status->battle_messages;
            message = self->line_numbers[line];
            break;
        case 4:
            text_resource = g_battle->status->item_names;
            message = self->line_numbers[line] + 0x543;
            tint = 0x207680;
            draw_color = 0x61420;
            break;
        case 5:
            text_resource = g_battle->status->battle_messages;
            message = self->line_numbers[line];
            tint = 0x807A6B;
            draw_color = 0x261306;
            break;
        case 6:
            text_resource = g_battle->status->item_names;
            message = self->line_numbers[line];
            tint = 0x807A6B;
            draw_color = 0x261306;
            spacing = 0.8f;
            break;
        }

        lib_text_set_resource((LibTextWidget*)text, text_resource, message, 0);
        text->tint = tint;
        text->needs_redraw = 1;
        text->draw_color = draw_color;
        text_scale = 1.0f;
        text->needs_redraw = 1;
        s32 glyph_count = func_004C6A40(text);

        if (line_kind == 0 || (u32)(line_kind - 4) <= 1 || line_kind == 6)
        {
            if (glyph_count >= 40)
            {
                text_scale = 0.82f;
            }
            else if (glyph_count >= 0x20)
            {
                text_scale = 0.86f;
            }
            else if (glyph_count >= 0x16)
            {
                text_scale = 0.9f;
            }
            else if (glyph_count >= 0xC)
            {
                text_scale = 0.95f;
            }
        }
        else if (line_kind == 3)
        {
            text_scale = 0.92f;
        }

        if (line_kind == 6 || line_kind == 4)
        {
            if (glyph_count >= 0x24)
            {
                spacing = 0.5f;
            }
            else if (glyph_count >= 0x1C)
            {
                spacing = 0.7f;
            }

            text_scale *= 0.95f;
        }

        text->draw_scale = 0.9166667f * text_scale;
        text->needs_redraw = 1;
        LibTextExtent* bounds = (LibTextExtent*)lib_text_measure_bounds((LibTextWidget*)text);
        self->text_width = bounds->width;
        self->text_height = bounds->height;

        if (line_kind == 6)
        {
            self->text_width *= 0.88f;
        }

        text->rect.x = -320.0f + self->x;
        text->rect.y = -172.0f;
        text->needs_redraw = 1;
        text->draw_alpha = 0.0f;
        text->needs_redraw = 1;
        text->unk88 = spacing;
        text->needs_redraw = 1;
    }
}
#pragma pop

/**
 * @brief Take the next notice from the ring and list the lines it shows: a battle trophy, or name, HP, MP, elements
 * and items of an actor.
 * @param self Notice panel.
 * @return One when a notice was started, zero when there is none or the battle blocks it.
 */
s32 start_next_notice(BattleNoticePanel* self)
{
    // TODO: the volatile read is only there to make unk68 load again; I haven't found the original reason.
    if (g_battle->status->battle_id == 0xF6 && ((volatile BattleState*)g_battle)->status->phase >= 5)
    {
        return 0;
    }

    s32 index = self->read_index;
    self->actor = self->queued_actors[index];
    self->kind = self->queued_kinds[index];
    self->number = self->queued_numbers[index];

    if (self->actor == 0 && self->number <= -1)
    {
        return 0;
    }

    s32 count = 0;

    if (self->kind == 2)
    {
        self->line_kinds[count] = 6;
        self->line_numbers[count] = self->number + 0x3F5;
        count++;
    }
    else
    {
        for (s32 kind = 0; kind < 7; kind++)
        {
            switch (kind)
            {
            case 0:
            case 1:
            case 2:
                self->line_kinds[count] = kind;
                count++;
                break;
            case 3:
                for (s32 i = 0; i < 4; i++)
                {
                    s32 message = 0;

                    switch (self->actor->elemental_responses[i])
                    {
                    case 5:
                    case 4:
                        message = 0xB;
                        message += i;
                        break;
                    case 1:
                    case 2:
                    case 3:
                        message = 0xF;
                        message += i;
                        break;
                    }

                    if (message != 0)
                    {
                        self->line_kinds[count] = kind;
                        self->line_numbers[count] = message;
                        count++;
                    }
                }

                break;
            case 4:
                if (self->kind == 1 && battle_get_side((BattleActor*)self->actor, 0) == 1)
                {
                    BattleActor* enemy = self->actor;

                    for (s32 j = 0; j < 2; j++)
                    {
                        if (enemy->get_drop_item(j) != 0 && enemy->get_drop_chance(j) != 0)
                        {
                            self->line_kinds[count] = kind;
                            self->line_numbers[count] = enemy->get_drop_item(j);
                            count++;
                        }
                    }
                }

                break;
            case 5:
                break;
            }
        }
    }

    self->line_count = count;
    self->line = 0;
    return 1;
}

struct Battle1FA0A0Object
{
    u8 unk00[0xF00];
    u8 unkf00;
};

/**
 * @brief Decode the chance that an enemy drops one of its items.
 * @param index Index of the item.
 * @return Drop chance.
 */
s32 BattleEnemyActor::get_drop_chance(s32 index)
{
    Battle1FA0A0Object* entry = (Battle1FA0A0Object*)(index + (s32)this);
    return entry->unkf00 ^ (drop_chance_key & 0x3D);
}

/**
 * @brief Decode the id of an item that an enemy can drop.
 * @param index Index of the item.
 * @return Item id, zero for none.
 */
s32 BattleEnemyActor::get_drop_item(s32 index)
{
    BattleEnemyActor* self = this;
    return self->encoded_drop_items[index] ^ (self->drop_item_key ^ 0x4CC45916);
}

/**
 * @brief Queue a line, when there is room.
 * @param actor Actor the line is about.
 * @param kind Kind of line.
 * @param number Number shown in the line.
 */
void BattleNoticePanel::queue_notice(BattleActor* actor, s8 kind, s32 number)
{
    s32 index = write_index;

    if (((index + 1) & 0x2F) != read_index)
    {
        queued_actors[index] = actor;
        queued_kinds[index] = kind;
        queued_numbers[index] = number;
        index++;

        if (index >= 48)
        {
            index = 0;
        }

        write_index = index;
    }
}

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Decode a tactical skill state after validating the state checksum and the index.
 * @param equipment Character equipment record.
 * @param index State index.
 * @return State, or zero for an invalid checksum or index.
 */
static inline s32 checked_tactical_skill_state(const LibCharacterEquipment* equipment, s32 index)
{
    u32 checksum = 0x8D3C43F9;

    for (s32 entry = 0; entry < 7; entry++)
    {
        checksum ^= equipment->encoded_tactical_skill_states[entry];
        checksum = checksum * 2 + 0x31;
    }

    if (equipment->tactical_skill_states_checksum != checksum)
    {
        return 0;
    }

    if (index < 0)
    {
        return 0;
    }

    if ((u32)index >= 7)
    {
        return 0;
    }

    return (s8)equipment->encoded_tactical_skill_states[(u32)index] ^ 0x77;
}

/**
 * @brief Show the notices one after the other: slide each line in, hold it, fade it out, and move below an open menu
 * list.
 */
void BattleNoticePanel::update()
{
    BattleNoticePanel* self = (BattleNoticePanel*)this;
    float goal_y;
    float frame_ticks = ((BattleState*)g_battle)->frame_ticks;
    BattleStatus* status = (BattleStatus*)((BattleState*)g_battle)->status;
    s32 phase = status->phase;

    if (phase > 0)
    {
        if (phase >= 9)
        {
            self->is_packet_ready = 0;
            lib_object_detach_owner(self);
            self->destroy();
            return;
        }

        if (!(status->pause_flags & 0x29))
        {
            switch (self->step)
            {
            case 0:
                if (start_next_notice((BattleNoticePanel*)self) != 0)
                {
                    if (self->kind == 2)
                    {
                        resident_sound_play(g_sound, 20, 0, 0, 0x7F, 0x40, 0);
                    }
                    else
                    {
                        resident_sound_play(g_sound, 8, 0, 0, 0x7F, 0x40, 0);
                    }

                    self->step++;
                }

                break;
            case 1:
                set_notice_line((BattleNoticePanel*)self);
                self->goal_x = 0.0f;
                self->x = -(40.0f + self->text_width);
                self->opacity = 1.0f;
                self->step++;
            case 2:
                float x = approach_over_time(self, 3.0f, self->x, self->goal_x);
                self->x = x;

                if (!(x < self->goal_x))
                {
                    s32 line_kind = self->line_kinds[self->line];

                    if (line_kind == 6 || line_kind == 5)
                    {
                        self->hold_time = 70.0f;
                    }
                    else
                    {
                        self->hold_time = 50.0f;
                    }

                    self->step++;
                }

                break;
            case 3:
                float time_left = self->hold_time - frame_ticks;
                self->hold_time = time_left;

                if (time_left <= 0.0f)
                {
                    self->hold_time = 0.0f;
                    self->goal_x = -(40.0f + self->text_width);
                    self->unk29c = 0.0f;
                    self->step++;
                }

                break;
            default:
                self->x = approach_over_time(self, 6.0f, self->x, self->goal_x);
                float opacity = self->opacity - 0.125f * frame_ticks;
                self->opacity = opacity;

                if (opacity <= 0.0f)
                {
                    self->x = self->goal_x;
                    self->opacity = 0.0f;
                    self->text->enabled = 0;
                    self->line++;

                    if (self->line >= self->line_count)
                    {
                        s32 index = self->read_index;
                        self->queued_actors[index] = 0;
                        index++;

                        if (index >= 0x30)
                        {
                            index = 0;
                        }

                        self->read_index = index;
                        self->step = 0;
                    }
                    else
                    {
                        self->step = 1;
                    }
                }

                break;
            }

            if (self->step >= 2)
            {
                BattleActor* actor = self->actor;
                s32 shown_line_kind = self->line_kinds[self->line];

                if (actor != 0 && !is_status_immune((const BattleObjectB84*)actor))
                {
                    LibCharacterRecord* record = self->actor->record;

                    if (shown_line_kind == 1)
                    {
                        g_field_runtime->message_arguments[0] = character_hp(record);
                        g_field_runtime->message_arguments[1] = character_max_hp(record);
                        self->text->needs_redraw = 1;
                    }
                    else if (shown_line_kind == 2)
                    {
                        g_field_runtime->message_arguments[0] = character_mp(record);
                        g_field_runtime->message_arguments[1] = character_max_mp(record);
                        self->text->needs_redraw = 1;
                    }
                }
            }

            if (self->step > 0)
            {
                BattleStatus* panel_status = (BattleStatus*)((BattleState*)g_battle)->status;

                if (panel_status->unk08_bits.is_skill_panel_open != 0)
                {
                    LibCharacterEquipment* equipment = (LibCharacterEquipment*)((BattleState*)g_battle)
                                                           ->app->characters->actors[((BattleStatus*)((volatile BattleState*)((BattleState*)g_battle))->status)->controlled_member]
                                                           ->get_equipment();
                    float panel_height = 0.0f;

                    for (s32 i = 0; i < 7; i++)
                    {
                        if (checked_tactical_skill_state(equipment, i) != 0)
                        {
                            panel_height += 26.5f;
                        }
                    }

                    goal_y = 20.5f + panel_height;
                }
                else if (panel_status->unk07_bits.is_menu_list_open != 0)
                {
                    goal_y = 102.0f;
                }
                else
                {
                    goal_y = 0.0f;
                }

                self->y = approach_over_time(self, 3.0f, self->y, goal_y);
            }
        }

        if (self->step > 0)
        {
            LibTextWidget* text = self->text;

            if (text != 0)
            {
                float y = -172.0f + self->y;
                text->rect.x = -302.0f + self->x;
                text->rect.y = y;
                text->needs_redraw = 1;
                text->draw_alpha = 128.0f * self->opacity;
                text->needs_redraw = 1;
            }
        }

        if (!(self->opacity <= 0.0f) && self->step > 0)
        {
            draw_notice_panel((BattleNoticePanel*)self);
            self->is_packet_ready = 1;
            return;
        }

        self->is_packet_ready = 0;
    }
}
#pragma pop

/** @brief Delete the text, then destroy the panel. */
BattleNoticePanel::~BattleNoticePanel()
{
    if (text != 0)
    {
        text->destroy();
        text = 0;
    }
}

/** @brief Create the packets and the text, and start with an empty ring of notices. */
BattleNoticePanel::BattleNoticePanel() : BattleScreenCallbackPass(1)
{
    BattleNoticePanel* self = (BattleNoticePanel*)this;
    type_id = 0x4013;

    create_packets(self->packets, 0x4C);
    self->opacity = 0;
    self->step = 0;
    self->unke1 = 0;
    self->unke2 = 0;
    self->unke3 = 0;
    self->write_index = 0;
    self->read_index = 0;

    for (s32 i = 0; i < 0x30; i++)
    {
        self->queued_actors[i] = 0;
        self->queued_numbers[i] = -1;
    }

    init_shaded_quad_tag((GsGifTag*)self->shaded_quad_tag);
    init_sprite_tag((GsGifTag*)self->sprite_tag);
    LibTextWidget* text = new (0) LibTextWidget;

    if (text != 0)
    {
        text->init_resource_rectangle(-320.0f, -172.0f, 0.0f, 0.0f, g_battle->status->technique_names, 1, 1);
        text->draw_scale_y = 0.9166667f;
        text->draw_scale = 0.9166667f;
        text->needs_redraw = 1;
        text->unk88 = 1.8f;
        text->needs_redraw = 1;
        text->enabled = 0;
        lib_container_attach_widget(g_battle->app->layers[LAYER_BACK], text);
    }

    self->text_width = 0;
    self->text_height = 0;
    self->hold_time = 0;
    self->goal_x = 0;
    self->unk29c = 0;
    self->x = 0;
    self->y = 0;
    self->hold_time = 0;
    self->text = text;
}
