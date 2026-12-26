#include "overlays/3253-00/interface/command_list.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"

/**
 * @brief Run the animation of one menu command: fade in or out, slide, turn, change of member, or the pulse of the
 *        selected one.
 * @param self Menu command.
 */
void update_command_entry(BattleCommandEntry* self)
{
    float rate;
    float alpha;
    float fade_rate;
    float faded_alpha;
    float pulse_angle;
    float pulse_speed;
    float new_angle;

    switch ((u32)self->state)
    {
    case COMMAND_FADING_IN:
        if (self->state_step == 0)
        {
            self->drawn_row = self->row;
            self->opacity = 0.0f;
            self->is_visible = 1;
            self->state_step++;
        }

        rate = g_field_runtime->rate;
        alpha = self->opacity + 32.0f * rate;

        if (!(alpha < 128.0f))
        {
            self->state = COMMAND_SHOWN;
            alpha = 128.0f;
            (*self->finished_count)++;
        }

        self->opacity = alpha;
        break;
    case COMMAND_FADING_OUT:
        fade_rate = g_field_runtime->rate;
        faded_alpha = self->opacity - 32.0f * fade_rate;
        self->opacity = faded_alpha;

        if (faded_alpha <= 0.0f)
        {
            self->is_visible = 0;
            self->state = COMMAND_IDLE;
            (*self->finished_count)++;
            return;
        }
    default:
        break;
    case COMMAND_SLIDING_IN:
        update_command_slide_in(self);
        break;
    case COMMAND_SLIDING_OUT:
        update_command_slide_out(self);
        break;
    case COMMAND_TURNING:
        update_command_turn(self);
        break;
    case COMMAND_CHANGING_MEMBER:
        update_command_change(self);
        break;
    case COMMAND_SHOWN:
        if (self->row == 0)
        {
            pulse_angle = self->pulse_angle;

            if (pulse_angle < 90.0f)
            {
                pulse_speed = 9.0f;
            }
            else
            {
                pulse_speed = 3.0f;
            }

            new_angle = pulse_angle;
            new_angle += pulse_speed * g_field_runtime->rate;
            self->pulse_angle = new_angle;
            self->brightness = 128.0f + 80.0f * ee_abs(lib_sine_degree9(3.1415927f * new_angle / 180.0f));
        }

        break;
    }
}

/**
 * @brief Unfold a menu command again after the member changed, with the blocked mark of the new member.
 * @param self Menu command.
 */
void update_command_change(BattleCommandEntry* self)
{
    if (self->state_step == 0)
    {
        self->is_blocked = self->state_values[0];
        self->label.scale_x = 0.0f;
        self->offset_y = 0.0f;
        self->offset_x = 0.0f;
        self->speed = 0.09f;
        self->state_step++;
        return;
    }

    float speed = self->speed;
    float progress = self->label.scale_x;
    progress += speed * g_field_runtime->rate;

    if (!(progress < 1.0f))
    {
        progress = 1.0f;
    }

    self->label.scale_x = progress;
    float new_progress = self->state_work[0];
    new_progress += speed * g_field_runtime->rate;
    progress = new_progress;

    if (!(progress < 1.0f))
    {
        self->state = COMMAND_SHOWN;
        progress = 1.0f;
        (*self->finished_count)++;
    }

    self->state_work[0] = progress;
    float distance = self->drawn_row;
    self->offset_x = 12.0f * distance * progress;
    self->offset_y = -14.0f * distance * progress;
    speed -= 0.006f;

    if (speed < 0.05f)
    {
        speed = 0.05f;
    }

    self->speed = speed;
}

/**
 * @brief Move a menu command to its new row when the selection turns.
 * @param self Menu command.
 */
void update_command_turn(BattleCommandEntry* self)
{
    float position;

    if (self->state_step == 0)
    {
        self->state_work[0] = self->state_values[0];
        self->drawn_row = self->row;
        self->speed = (self->state_work[0] - self->drawn_row) / 4.0f;
        self->state_step++;
    }

    float goal = self->state_work[0];
    position = self->drawn_row + self->speed * g_field_runtime->rate;

    if ((!(self->speed < 0.0f) && !(position < goal)) || (self->speed < 0.0f && position <= goal))
    {
        self->state = COMMAND_SHOWN;
        position = goal;
        (*self->finished_count)++;
    }

    self->drawn_row = position;
    self->offset_x = 12.0f * position;
    self->offset_y = -14.0f * position;
    self->row = (s32)position;
}

/**
 * @brief Slide a menu command out to the left and fade it out.
 * @param entry Menu command.
 */
void update_command_slide_out(BattleCommandEntry* entry)
{
    if (entry->state_step == 0)
    {
        entry->speed = 0.0f;
        entry->state_work[0] = entry->offset_x;
        entry->state_step++;
    }

    float speed = 1.68f + entry->speed;
    entry->speed = speed;
    float x = entry->offset_x;
    x -= speed * g_field_runtime->rate;
    entry->offset_x = x;
    float alpha = 128.0f * (1.0f - ee_abs(x - entry->state_work[0]) / 128.0f);
    entry->opacity = alpha;

    if (alpha <= 0.0f)
    {
        entry->is_visible = 0;
        entry->state = COMMAND_IDLE;
        (*entry->finished_count)++;
    }
}

/**
 * @brief Slide a menu command in from the right and fade it in.
 * @param self Menu command.
 */
void update_command_slide_in(BattleCommandEntry* self)
{
    if (self->state_step == 0)
    {
        float row = self->row;
        self->drawn_row = row;
        self->offset_y = -14.0f * row;
        self->state_work[0] = 12.0f * row;
        self->offset_x = 256.0f + 12.0f * row;
        self->speed = 30.0f;
        self->opacity = 0.0f;
        self->is_visible = 1;
        self->state_step++;
    }

    float speed = self->speed - 1.68f;

    if (speed < 1.0f)
    {
        speed = 1.0f;
    }

    self->speed = speed;
    float goal_x = self->state_work[0];
    float x = self->offset_x - speed * g_field_runtime->rate;

    if (x <= goal_x)
    {
        self->state = COMMAND_SHOWN;
        x = goal_x;
        (*self->finished_count)++;
    }

    self->offset_x = x;
    self->opacity = 128.0f * (1.0f - ee_abs(x - goal_x) / 256.0f);
}

/**
 * @brief Put an alpha value on top of a color.
 * @param alpha Alpha value.
 * @param color Packed color without alpha.
 * @return Packed color.
 */
static inline s64 make_vertex_color(float alpha, s64 color)
{
    return (s32)alpha << 24 | color;
}

/**
 * @brief Write the packet of one menu command: a bar behind the selected one, the images, and the mark on a blocked
 *        one.
 * @param self Menu command.
 * @param packet Packet cursor to advance.
 * @param origin Position of the command list.
 * @param z Depth.
 * @param alpha Opacity of the whole list.
 */
void draw_command_entry(BattleCommandEntry* self, u64** packet, const LibVector4* origin, s32 z, float alpha)
{
    if (self->opacity > 0.0f)
    {
        FieldVec4A position;
        position.x = origin->x + self->offset_x;
        position.y = origin->y + self->offset_y;
        alpha = alpha * self->opacity / 128.0f;
        float distance = ee_abs(self->drawn_row);

        if (distance < 1.0f)
        {
            float scale_x = g_field_runtime->screen_scale_x;
            float scale_y = g_field_runtime->screen_scale_y;
            float offset_y = g_field_runtime->screen_offset_y;
            float offset_x = g_field_runtime->screen_offset_x;
            s32 left;
            s32 left2;
            s32 top;
            s32 bottom;
            float y = position.y;
            float x = position.x;
            top = (s32)(offset_y + (4.0f + y) * scale_y);
            bottom = (s32)(offset_y + (18.0f + y) * scale_y);
            left = (s32)(offset_x + (-24.0f + x) * scale_x);
            left2 = (s32)(offset_x + (-40.0f + x) * scale_x);
            float width = (float)(u32)g_menu_command_widths[self->command] * self->label.scale_x;
            s32 right = (s32)(offset_x + scale_x * (84.0f + width + x));
            s32 right2 = (s32)(offset_x + scale_x * (68.0f + width + x));
            float opacity = (1.0f - distance) * alpha;
            s64* data = (s64*)*packet;
            *data++ = GIF_TAG_NREG(10) | GIF_TAG_FLG_REGLIST | GIF_TAG_EOP | 1;
            *data++ = 0x15151510 | (s64)0xF5 << 32;
            *data++ = 0x24C;
            *data++ = make_vertex_color(opacity, 0x683028);
            *data++ = (s64)left | (s64)top << 16 | (s64)z << 32;
            *data++ = make_vertex_color(0.0625f * opacity, 0x342420);
            *data++ = (s64)right | (s64)top << 16 | (s64)z << 32;
            *data++ = make_vertex_color(opacity, 0x683028);
            *data++ = (s64)left2 | (s64)bottom << 16 | (s64)z << 32;
            *data++ = make_vertex_color(0.0625f * opacity, 0x342420);
            *data++ = (s64)right2 | (s64)bottom << 16 | (s64)z << 32;
            *data++ = 0;
            *packet = (u64*)data;
        }

        float size = self->brightness > 0.0f ? self->brightness : distance < 1.0f ? 128.0f - 48.0f * distance : 80.0f;
        self->label.red = size;
        self->label.green = size;
        self->label.blue = size;
        self->image.red = size;
        self->image.green = size;
        self->image.blue = size;
        self->blocked_mark.red = size;
        self->blocked_mark.green = size;
        self->blocked_mark.blue = size;
        self->image.clut_offset = self->row == 0 ? -1 : 9;
        float shade;

        if (self->drawn_row < 0.0f)
        {
            shade = 128.0f - 96.0f * distance;
        }
        else if (self->drawn_row < 1.0f)
        {
            shade = 128.0f - 104.0f * distance;
        }
        else
        {
            shade = 104.0f - 16.0f * distance;
        }

        shade = shade * alpha / 128.0f;
        lib_write_animation_quad(&self->label, packet, (const LibVector4*)&position, z, shade);
        lib_write_animation_quad(&self->image, packet, (const LibVector4*)&position, z, shade);

        if (self->is_blocked != 0)
        {
            lib_write_animation_quad(&self->blocked_mark, packet, (const LibVector4*)&position, z, shade);
        }
    }
}

/**
 * @brief Start the same animation on all six commands.
 * @param list Command list.
 * @param state Animation, a BattleCommandState.
 */
static inline void set_all_commands(BattleCommandList* list, s32 state)
{
    BattleCommandEntry* entry = list->entries;

    for (s32 i = 0; i < 6; i++, entry++)
    {
        entry->set_state(state);
    }
}

/**
 * @brief Run the animation of the menu's command list, then that of its six commands.
 * @param self Command list.
 */
void update_command_list(BattleCommandList* self)
{
    switch (self->state)
    {
    case COMMAND_LIST_OPENING:
        open_command_list(self);
        break;
    case COMMAND_LIST_CLOSING:
        close_command_list(self);
        break;
    case COMMAND_LIST_TURNING:
        self->turn_command_list();
        break;
    case COMMAND_LIST_RETURNING:
        if (self->state_step == 0)
        {
            set_all_commands(self, COMMAND_FADING_IN);
            self->state_step++;
        }
        else if (self->finished_count == 6)
        {
            self->state = COMMAND_LIST_IDLE;
        }

        break;
    case COMMAND_LIST_LEAVING:
        if (self->state_step == 0)
        {
            set_all_commands(self, COMMAND_FADING_OUT);
            self->state_step++;
        }
        else if (self->finished_count == 6)
        {
            self->state = COMMAND_LIST_IDLE;
        }

        break;
    case COMMAND_LIST_CHANGING_MEMBER:
        if (self->state_step == 0)
        {
            u32 blocked_commands = self->state_values[0];
            BattleCommandEntry* entry = self->entries;

            for (s32 i = 0; i < 6; i++, entry++)
            {
                s32 is_blocked = blocked_commands & 1;
                entry->set_state(COMMAND_CHANGING_MEMBER, is_blocked);
                blocked_commands >>= 1;
            }

            self->state_step++;
        }
        else if (self->finished_count == 6)
        {
            self->state = COMMAND_LIST_IDLE;
        }

        break;
    }

    BattleCommandEntry* entry = self->entries;

    for (s32 i = 0; i < 6; i++, entry++)
    {
        update_command_entry(entry);
    }
}

/**
 * @brief Turn the command list to a new selection.
 */
void BattleCommandList::turn_command_list()
{
    s32 shift;

    if (state_step == 0)
    {
        if (state_values[0] == 0 && selected_command == 5)
        {
            shift = 1;
        }
        else if (selected_command == 0 && state_values[0] == 5)
        {
            shift = -1;
        }
        else
        {
            shift = state_values[0] - selected_command;
        }

        BattleCommandEntry* entry = entries;

        for (s32 i = 0; i < 6; i++, entry++)
        {
            s32 row = entry->row - shift;

            if (row <= -2)
            {
                row = 4;
            }
            else if (row > 4)
            {
                row = -1;
            }

            entry->set_state(COMMAND_TURNING, row);
        }

        selected_command = state_values[0];
        state_step++;
        return;
    }

    if (finished_count == 6)
    {
        state = COMMAND_LIST_IDLE;
    }
}

/**
 * @brief Close the command list: the commands slide out one after the other.
 * @param list Command list.
 */
void close_command_list(BattleCommandList* list)
{
    switch (list->state_step)
    {
    case 0:
        list->state_values[0] = list->selected_command + 5;
        list->state_values[1] = 5;
        list->state_step++;
        break;
    case 1:
        float delay = list->entry_delay - g_field_runtime->rate;

        if (delay <= 0.0f)
        {
            list->state_values[0]--;
            list->state_values[1]--;
            s32 index = list->state_values[0];

            if (index >= 0)
            {
                index = index % 6;
            }
            else
            {
                index = 5;
            }

            BattleCommandEntry* entry = &list->entries[index];
            entry->set_state(COMMAND_SLIDING_OUT);

            if (list->state_values[1] >= 0)
            {
                delay = 1.2f;
            }
            else
            {
                list->state_step++;
            }
        }

        list->entry_delay = delay;
        break;
    case 2:
        if (list->finished_count == 6)
        {
            list->state = COMMAND_LIST_IDLE;
        }

        break;
    }
}

/**
 * @brief Open the command list: the commands slide in one after the other.
 * @param self Command list.
 */
void open_command_list(BattleCommandList* self)
{
    switch (self->state_step)
    {
    case 0:
        for (s32 i = 0; i < 6; i++)
        {
            self->entries[i].is_visible = 0;
        }

        self->state_values[0] = self->selected_command + 5;
        self->state_values[1] = 5;
        self->state_step++;
    case 1:
        float delay = self->entry_delay - g_field_runtime->rate;

        if (delay <= 0.0f)
        {
            self->state_values[0]--;
            self->state_values[1]--;
            s32 index = self->state_values[0];

            if (index >= 0)
            {
                index = index % 6;
            }
            else
            {
                index = 5;
            }

            BattleCommandEntry* entry = &self->entries[index];
            s32 row = self->state_values[1];
            entry->set_state(COMMAND_SLIDING_IN);
            entry->row = row;

            if (self->state_values[1] >= 0)
            {
                delay = 1.2f;
            }
            else
            {
                self->state_step++;
            }
        }

        self->entry_delay = delay;
        break;
    case 2:
        if (self->finished_count == 6)
        {
            self->state = COMMAND_LIST_IDLE;
        }

        break;
    }
}

/** Command to draw, with the row that decides the order. */
struct BattleDrawnCommand
{
    BattleCommandEntry* entry;
    s32 row;
};

/**
 * @brief Draw the visible menu commands, from the last row to the first.
 * @param self Command list.
 * @return Whether anything was drawn.
 */
bool draw_command_list(BattleCommandList* self)
{
    BattleDrawnCommand commands[9];
    BattleDrawnCommand* command = commands;
    BattleCommandEntry* entry = self->entries;
    s32 count = 0;

    for (s32 i = 0; i < 6; i++, entry++)
    {
        if (entry->is_visible != 0)
        {
            command->entry = entry;
            count++;
            command->row = entry->row;
            command++;
        }
    }

    if (count == 0)
    {
        return false;
    }

    if (count >= 2)
    {
        for (s32 i = 0; i < count - 1; i++)
        {
            s32 j = count - 1;
            BattleDrawnCommand* current = &commands[j];
            BattleDrawnCommand* previous = current - 1;

            for (; j > i; j--, current--, previous--)
            {
                BattleCommandEntry* swapped;
                s32 row = previous->row;

                if (row < current->row)
                {
                    swapped = previous->entry;
                    previous->entry = current->entry;
                    previous->row = current->row;
                    current->entry = swapped;
                    current->row = row;
                }
            }
        }
    }

    const LibVector4* origin = &self->translation;
    s32 depth;
    BattleDrawnCommand* drawn;
    s32 i;
    u64* start = (u64*)self->storage.dma_address;
    u64* cursor = start;
    cursor += 2;
    depth = self->depth;
    float opacity = self->opacity;

    drawn = commands;

    for (i = 0; i < count; i++, drawn++)
    {
        draw_command_entry(drawn->entry, &cursor, origin, depth, opacity);
    }

    *start = (u64)(((u32)cursor - (u32)start - 0x10) / 16) | 0x70000000;
    return true;
}

/**
 * @brief Finish the packet.
 * @param value Notification value, not used.
 */
void BattleCommandList::on_packet_complete(u32 value)
{
    lib_finish_packet(this);
}

/** @brief Mark the packet active and queue it. */
void BattleCommandList::render()
{
    dma_pending = 1;
    func_461830(&storage, (LibDmaCallbacks*)this);
}

/**
 * @brief Update the command list, then draw it.
 * @param first Whether to do anything.
 * @param second Whether to update.
 * @param third Whether to draw.
 */
void BattleCommandList::update_and_draw(bool first, bool second, bool third)
{
    if (first)
    {
        if (second)
        {
            update_command_list(this);
        }

        if (third && draw_command_list(this))
        {
            packet_built = 1;
        }
    }
}

// TODO: this one only matches with loop-invariant motion off; I haven't worked out what the original did.
#pragma push
#pragma opt_loop_invariants off
/**
 * @brief Set the command list up with the images of its six commands, all hidden.
 * @param self Command list.
 * @return One on success, else zero.
 */
s32 init_command_list(BattleCommandList* self)
{
    self->type_id = 0x7FF0;
    self->translation.x = 0.0f;
    self->translation.y = 0.0f;
    self->translation.z = 0.0f;
    self->translation.w = 1.0f;

    if (lib_allocate_drawing_storage((LibStorageBlock0C*)&self->storage, 410) == 0)
    {
        return 0;
    }

    BattleCommandEntry* entry = self->entries;
    s32 index = 0;

    do
    {
        entry->finished_count = &self->finished_count;
        entry->image.lib_draw_state_init();
        entry->image.set_display_chunk(MENU_IMAGE_COMMAND_ICONS + index);
        entry->image.start(0);
        entry->image.pivot_x = 20.0f;
        entry->image.pivot_y = 16.0f;
        entry->label.lib_draw_state_init();
        entry->label.set_display_chunk(MENU_IMAGE_COMMAND_LABELS + index);
        entry->label.start(0);
        entry->label.pivot_x = -20.0f;
        entry->label.pivot_y = 4.0f;
        entry->blocked_mark.lib_draw_state_init();
        entry->blocked_mark.set_display_chunk(MENU_IMAGE_BLOCKED_MARK);
        entry->blocked_mark.start(0);
        entry->blocked_mark.pivot_x = 20.0f;
        entry->blocked_mark.pivot_y = 20.0f;
        entry->state = 0;
        entry->command = index;
        entry->is_blocked = 0;
        index++;
        entry->is_visible = 0;
        entry++;
    } while (index < 6);

    self->opacity = 128.0f;
    self->state = 0;
    self->state_step = 0;
    self->selected_command = 0;
    return 1;
}
#pragma pop
