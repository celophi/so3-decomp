#include "include_asm.h"
#include "main/archive.h"
#include "overlays/3454-00/battle_packets.h"
#include "overlays/3454-00/battle_data.h"
#include "overlays/3454-00/battle_objects.h"
#include "main/sound.h"
#include "overlays/1067-00/object_lists.h"
#include "overlays/lib/model.h"
#include "overlays/lib/render_channels.h"
#include "main/resident_data.h"
#include "overlays/lib/field_runtime.h"
#include "main/object.h"
#include "main/main.h"
#include "main/packet.h"
#include "sdk/main/libkernl_00121940.h"
#include "overlays/lib/clip_region.h"
#include "ee.h"
#include "overlays/lib/vector.h"
#include "overlays/lib/label_widgets.h"
#include "overlays/lib/text_widget.h"
#include "main/decode.h"
#include "overlays/3454-00/battle_draw.h"
#include "overlays/3454-00/battle_sprites.h"
#include "overlays/3454-00/battle_trophies.h"
#include "overlays/3454-00/battle_tutorial.h"
#include "vu0.h"
#include "main/entry_table.h"
#include "main/system.h"
#include "main/utility.h"
#include "overlays/lib/save_data.h"
#include "overlays/lib/model_entries.h"
#include "overlays/lib/render_buffer.h"
#include "overlays/lib/panel.h"
#include "overlays/3454-00/battle_vu0.h"
#include "gs.h"
#include "overlays/lib/image_capture.h"
#include "overlays/lib/image_header.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "overlays/lib/dma_callbacks_inlines.h"
#include "overlays/lib/link_vu0.h"

void resident_packet_submit(void* owner, void* object);

extern u8 D_15BE40[];

/** Partial LibTextWidget text widget. */
class SkillStatusText : public LibTextWidget
{
public:
    /**
     * @brief Show a string of a resource in a 320 x 240 box.
     * @param x Left edge.
     * @param y Top edge.
     * @param slot Resource slot.
     * @param key String key.
     */
    SkillStatusText(float x, float y, s32 slot, s32 key) : LibTextWidget(slot, key, 1, x, y, 320.0f, 240.0f)
    {
    }

    /** @brief Destroy the object. */
    virtual ~SkillStatusText();

    /** @brief Build the text packet once while there is text; without text, mark it unbuilt. */
    virtual void draw();
};

class Battle3D82D0Object3;

u8 func_004D6380(void* object0, void* object1);

extern s32 D_1B6630;

u8 func_00455EB0(void* object0, s32 value1, s32 value2, s32 value3, s32 value4);

void func_003DAC80(BattleClass170B80* self);

float func_004CD810(void* object0, void* object1);

void func_003D82D0(BattleClass170B30* self, float amount, float amount2, float amount3)
{
    FieldVec4A vector;
    LibVector4 orientation;

    if (self->marker == 0)
    {
        self->marker = new (0) BattleClass170B80;
        BattleClass170B80* marker = self->marker;

        if (func_004D6380(marker, &marker->buffer))
        {
            marker->display_manager = (LibDisplayManager*)D_1B6630;

            if (func_00455EB0(&marker->buffer, 2, 0xC00, 2, 8))
            {
                func_003DAC80(marker);
                marker->unk798_2 = 1;
                marker->header_dirty = 1;
            }
        }

        ((LibUpdateList*)g_renderer)->append_node(self->marker, -1);
        self->marker_alpha = 0.0f;
        self->marker_fades_out = 0;
    }

    self->marker->set_translation(amount, amount2, 0.0f);
    vector.x = 0.0f;
    vector.y = 0.0f;
    vector.z = 1.0f;
    vector.w = amount3;
    func_004CD810(&orientation, &vector);
    self->marker->set_orientation(&orientation);
}

/** Two widgets of the shared battle scene whose kind the tutorial changes. */
struct Battle3D8470Scene
{
    u8 unk00[0x28];
    LibWidget* unk28;
    LibWidget* unk2c;
};

void func_003D9F20(BattleClass170B30* self, s32 value);

void func_003DA0E0(BattleClass170B30* self, s32 value);

void func_003D82D0(BattleClass170B30* self, float amount, float amount2, float amount3);

struct Battle265660Object3;
struct BattleData_18_6c_78;

u8 func_00265660(BattleData_18_6c_78* self, void* object, Battle265660Object3* object2);

void func_0029FA80(BattleEnemyActor* self);

struct Battle2A0720Object4;

void func_002A0720(Battle2A0720Object4* self, u8 value);

void func_004CCBE0(void* object0, void* object1);

struct Battle2492C0Object6;

void func_002492C0(Battle2492C0Object6* self, s32 value, s32 value2);

struct Battle292EA0Object2;

void func_00292EA0(Battle292EA0Object2* self, s32 value);

struct Battle29EAA0Object2;

void func_0029EAA0(Battle29EAA0Object2* self, s32 value, s32 value2, s32 value3, s32 value4);

void func_00292CD0(BattleActor* self, s32 value);

void func_002944F0(BattleActor* self, s32 value);

void func_002949A0(BattleActor* self, s32 value);

struct Battle294670Object2;

void func_00294670(Battle294670Object2* self, bool force);

struct Battle294AA0Object3;

void func_00294AA0(Battle294AA0Object3* self, bool force, bool scripted);

/**
 * @brief Get an actor's position.
 * @param actor The actor.
 * @return Its position.
 */
static inline const FieldVec4A& actor_position(const BattleActor* actor)
{
    return actor->position;
}

/**
 * @brief Put an actor at a position and let it stand there.
 * @param actor The actor.
 * @param position The new position.
 */
static inline void place_actor(BattleActor* actor, const FieldVec4A& position)
{
    actor->unka30 = position;
    func_0029FA80((BattleEnemyActor*)actor);
    func_002A0720((Battle2A0720Object4*)actor, 1);
    actor->unk55f = 0;
    actor->unk545_bits.bit6 = 1;
}

void func_003D8470(BattleClass170B30* self)
{
    LibSystemSettings* settings = (LibSystemSettings*)resident_find_entry(resident_get_entry_table(resident_get_system()), 1);

    while (self->is_idle())
    {
        switch ((s32)*self->script)
        {
            case 0:
                return;
            case 1:
                self->script++;
                func_003D9F20(self, -1);
                self->state = 3;
                BattleData* game = D_1B6468;
                game->unk2c_bits.bit0 = 1;
                self->titles_fade_out = 1;
                self->marker_fades_out = 1;
                break;
            case 2:
                self->script++;
                func_003D9F20(self, (s16)self->next());
                break;
            case 3:
                self->script++;
                func_003DA0E0(self, (s32)self->next());
                break;
            case 4:
                self->script++;
                func_003DA0E0(self, (s32)self->next());
                func_003D9F20(self, 1);
                break;
            case 5:
            {
                self->script++;
                float x = self->next();
                float y = self->next();
                func_003D82D0(self, x, y, 0.017453292f * self->next());
                break;
            }
            case 6:
                self->script++;
                self->clear_flags(0x1);
                break;
            case 7:
                self->script++;
                self->set_flags(0x1);
                break;
            case 8:
                self->script++;
                self->unk16 = (s32)self->next();
                break;
            case 9:
            {
                self->script++;
                self->warp_position = (&D_1B6468->unk18->unk70->unk78)[(s32)self->next()]->position;
                BattleData_18_6c* stage = D_1B6468->unk18->unk6c;
                float height;

                if (stage != 0 && stage->unk78 != 0 && func_00265660(stage->unk78, &self->warp_position, (Battle265660Object3*)&height))
                {
                    self->warp_position.y = height;
                }

                break;
            }
            case 10:
            {
                self->script++;
                BattleActor* actor = (&D_1B6468->unk18->unk70->unk78)[(s32)self->next()];
                self->actor = actor;
                place_actor(actor, self->warp_position);
                break;
            }
            case 11:
                self->script++;
                self->marker_fades_out = 1;
                break;
            case 12:
                self->script++;
                self->clear_flags(0x80);
                break;
            case 13:
                self->script++;
                self->set_flags(0x80);
                break;
            case 14:
            {
                self->script++;
                BattleActor* actor = (&D_1B6468->unk18->unk70->unk78)[(s32)self->next()];
                FieldVec4A direction;
                func_004CCBE0(&actor->rotation, &direction);

                if (!(direction.x <= 0.0f) || direction.z < -0.5f || !(direction.z <= 0.5f))
                {
                    FieldVec4A position;
                    position.x = self->warp_position.x - 2.0f;
                    position.y = self->warp_position.y;
                    position.z = self->warp_position.z;
                    position.w = 1.0f;
                    place_actor(actor, position);
                }

                break;
            }
            case 15:
                self->script++;

                if (self->next() > 0.0f)
                {
                    settings->unk25_bit1 = 1;
                }
                else
                {
                    settings->unk25_bit1 = 0;
                }

                break;
            case 16:
                self->repeat_start = self->script++;
                break;
            case 17:
                self->script++;
                self->clear_flags(0x40);
                break;
            case 18:
                self->script++;
                self->set_flags(0x40);
                break;
            case 19:
                self->script++;
                self->clear_flags(0x20);
                break;
            case 20:
                self->script++;
                self->set_flags(0x20);
                break;
            case 21:
                self->script++;

                if (self->next() > 0.0f)
                {
                    settings->unk24_bit6 = 1;
                }
                else
                {
                    settings->unk24_bit6 = 0;
                }

                break;
            case 22:
                self->script++;
                func_002492C0((Battle2492C0Object6*)(D_1B6468->unk18->unk78), 3, 0);
                self->unk1d = 1;
                break;
            case 23:
                self->script++;
                self->clear_flags(0x200);
                break;
            case 24:
                self->script++;
                self->set_flags(0x200);
                break;
            case 25:
                self->script++;
                self->wait_seconds = self->next();
                func_003D9F20(self, 9);
                break;
            case 26:
                self->script++;
                self->clear_flags(0x2);
                self->clear_flags(0x4);
                break;
            case 27:
                self->script++;
                self->set_flags(0x2);
                self->set_flags(0x4);
                break;
            case 28:
                self->script++;
                self->clear_flags(0x8);
                break;
            case 29:
                self->script++;
                self->set_flags(0x8);
                break;
            case 30:
                self->script++;
                self->unk1e = 1;
                break;
            case 31:
                self->script++;
                self->unk1e = 0;
                break;
            case 32:
                self->script++;
                D_1B6468->unk68->unk08_bits.bit1 = 0;
                break;
            case 33:
                self->script++;
                self->clear_flags(0x10);
                break;
            case 34:
                self->script++;
                self->set_flags(0x10);
                break;
            case 35:
                self->script++;
                D_1B6468->unk2e = 0x2F;
                break;
            case 36:
                self->script++;
                D_1B6468->unk2e = 0x3F;
                break;
            case 37:
                self->script++;
                D_1B6468->unk2e = 0x37;
                break;
            case 38:
                self->script++;
                D_1B6468->unk2e = 0x3D;
                break;
            case 39:
                self->script++;
                D_1B6468->unk2e = 0x3E;
                break;
            case 40:
                self->script++;
                ((Battle3D8470Scene*)D_1B6468->unk18)->unk28->kind = 5;
                ((Battle3D8470Scene*)D_1B6468->unk18)->unk2c->kind = 5;
                break;
            case 41:
                self->script++;
                D_1B6468->unk2e = 0x1F;
                break;
            case 42:
                self->script++;
                func_00292EA0((Battle292EA0Object2*)(D_1B6468->unk18->unk70->unk78), 0);
                break;
            case 43:
            {
                self->script++;
                BattleActor* actor = D_1B6468->unk18->unk70->unk78;
                func_0029EAA0((Battle29EAA0Object2*)actor, -1000, 1, 0, 0);
                func_00292CD0(actor, 0);
                func_002944F0(actor, 0);
                func_002949A0(actor, 0);
                break;
            }
            case 44:
                self->script++;
                func_00294670((Battle294670Object2*)(D_1B6468->unk18->unk70->unk78), 0);
                break;
            case 45:
                self->script++;
                func_00294AA0((Battle294AA0Object3*)(D_1B6468->unk18->unk70->unk78), 0, 0);
                break;
        }
    }
}

/**
 * @brief Set the alpha a widget is drawn with.
 * @param widget The widget.
 * @param alpha New alpha, up to 128.
 */
static inline void set_alpha(LibWidget* widget, float alpha)
{
    widget->draw_alpha = alpha;
    widget->needs_redraw = 1;
}

void func_003D8DF0(BattleClass170B30* self)
{
    float scale7;
    float scale6;
    float scale8;
    float scale9;

    if (self->titles[0] != 0 && self->titles[1] != 0)
    {
        BattleData_68* target4 = D_1B6468->unk68;

        if (target4->unk08_bits.bit7 != 0)
        {
            scale7 = 84.0f;
        }
        else if (target4->unk07_bits.bit7 != 0)
        {
            scale7 = 154.0f;
        }
        else
        {
            scale7 = 64.0f;
        }

        float title_y = self->title_y;

        if (title_y < scale7)
        {
            float scale = title_y + 12.0f * g_frame_ticks;
            self->title_y = scale;
            self->title_y = ee_min(scale, scale7);
        }
        else if (!(title_y <= scale7))
        {
            self->title_y -= 12.0f * g_frame_ticks;
            self->title_y = ee_max(self->title_y, scale7);
        }

        self->titles[0]->set_position(32.0f, self->title_y);
        self->titles[1]->set_position(32.0f, self->title_y);
    }

    if (self->titles[self->title_index] != 0)
    {
        if (self->titles_fade_out != 0)
        {
            scale6 = -256.0f;
        }
        else
        {
            scale6 = 256.0f;
        }

        self->title_alphas[self->title_index] += g_frame_seconds * scale6;

        if (!(self->title_alphas[self->title_index] <= 128.0f))
        {
            self->title_alphas[self->title_index] = 128.0f;
        }

        if (self->title_alphas[self->title_index] < 0.0f)
        {
            self->title_alphas[self->title_index] = 0.0f;
        }

        set_alpha(self->titles[self->title_index], self->title_alphas[self->title_index]);
    }

    if (self->titles[self->title_index ^ 1] != 0)
    {
        self->title_alphas[self->title_index ^ 1] -= 256.0f * g_frame_seconds;

        if (self->title_alphas[self->title_index ^ 1] < 0.0f)
        {
            self->title_alphas[self->title_index ^ 1] = 0.0f;
        }

        set_alpha(self->titles[self->title_index ^ 1], self->title_alphas[self->title_index ^ 1]);
    }

    if (self->help != 0)
    {
        if (self->help_fades_out != 0)
        {
            scale8 = -256.0f;
        }
        else
        {
            scale8 = 256.0f;
        }

        float scale4 = self->help_alpha + g_frame_seconds * scale8;
        self->help_alpha = scale4;

        if (!(scale4 <= 128.0f))
        {
            self->help_alpha = 128.0f;
        }

        float alpha = self->help_alpha;

        if (alpha < 0.0f)
        {
            self->help->destroy();
            self->help = 0;
        }
        else
        {
            set_alpha(self->help, alpha);
        }
    }

    if (self->message != 0)
    {
        float seconds = self->message_seconds;

        if (!(seconds <= 0.0f))
        {
            float scale2 = seconds - g_frame_seconds;
            self->message_seconds = scale2;

            if (scale2 < 0.0f)
            {
                self->message_seconds = 0.0f;
            }
        }
        else
        {
            float scale3 = self->message_alpha - 256.0f * g_frame_seconds;
            self->message_alpha = scale3;

            if (scale3 < 0.0f)
            {
                self->message->destroy();
                self->message = 0;
            }
            else
            {
                set_alpha(self->message, scale3);
            }
        }
    }

    if (self->marker != 0)
    {
        if (self->marker_fades_out != 0)
        {
            scale9 = -2.0f;
        }
        else
        {
            scale9 = 2.0f;
        }

        float scale5 = self->marker_alpha + g_frame_seconds * scale9;
        self->marker_alpha = scale5;

        if (!(scale5 <= 1.0f))
        {
            self->marker_alpha = 1.0f;
        }

        float marker_alpha = self->marker_alpha;

        if (marker_alpha < 0.0f)
        {
            self->marker->destroy();
            self->marker = 0;
            return;
        }

        FieldVec4A vector;
        vector.x = 1.0f;
        vector.y = 1.0f;
        vector.z = 1.0f;
        vector.w = marker_alpha;
        FieldVec4A* colour = &vector;
        BattleClass170B80* marker = self->marker;
        *(FieldVec4A*)&marker->base_color_factor = *colour;
        marker->update_combined_color_factor();
    }
}

float func_00270480(void* object0, s32 value1);

float func_002705C0(void* object0, void* object1, s32 value2);

/**
 * @brief Play a menu sound.
 * @param sound The sound's number.
 */
static inline void play_menu_sound(s32 sound)
{
    resident_sound_play(g_sound, sound, 0, 0, 0x7F, 0x40, 0);
}

/**
 * @brief Check whether the first controller just pressed one of some buttons.
 * @param buttons The buttons.
 * @return True if one of them was pressed this frame.
 */
static inline bool is_pressed(u32 buttons)
{
    u32 pressed = D_1B6468->pads->pads[0].pressed & D_1B6468->pads->pads[0].button_mask;
    return (pressed & buttons) != 0;
}

/**
 * @brief Subtract a vector from another one.
 * @param a Vector to change.
 * @param b Vector to subtract.
 * @return The changed vector.
 */
static inline FieldVec4A subtract_in_place(FieldVec4A* a, const FieldVec4A& b)
{
    a->x -= b.x;
    a->y -= b.y;
    a->z -= b.z;
    return *a;
}

/**
 * @brief Subtract a vector from another one by way of a second copy.
 * @param a Vector to change.
 * @param b Vector to subtract.
 * @return The changed vector.
 */
static inline FieldVec4A subtract(FieldVec4A* a, const FieldVec4A& b)
{
    subtract_in_place(a, b);
    return *a;
}

/**
 * @brief Get the battle's speed for this frame.
 * @return Its time scale.
 */
static inline float frame_scale()
{
    BattleData* game = D_1B6468;
    return game->unk58;
}

void func_003D9290(BattleClass170B30* self)
{
    FieldVec4A vector;
    FieldVec4A vector2;
    FieldVec4A vector3;
    LibSystemSettings* settings = (LibSystemSettings*)resident_find_entry(resident_get_entry_table(resident_get_system()), 1);

    switch (self->state)
    {
        case 1:
            if (is_pressed(settings->confirm_buttons))
            {
                play_menu_sound(1);
                self->state = 0;
            }

            if (is_pressed(1))
            {
                self->previous_state = self->state;
                play_menu_sound(2);
                func_003D9F20(self, 2);
            }

            return;
        case 2:
            if (is_pressed(settings->confirm_buttons))
            {
                play_menu_sound(1);
                func_003D9F20(self, -1);
                self->state = 3;
                BattleData* game = D_1B6468;
                game->unk2c_bits.bit0 = 1;
                self->titles_fade_out = 1;
                self->marker_fades_out = 1;
                return;
            }

            if (is_pressed(settings->cancel_buttons))
            {
                play_menu_sound(2);
                func_003D9F20(self, self->previous_state);
                return;
            }

            return;
        case 3:
            LibTextWidget* target = self->titles[0];

            if (target != 0 && self->title_alphas[0] <= 0.0f)
            {
                target->destroy();
                self->titles[0] = 0;
            }

            LibTextWidget* target2 = self->titles[1];

            if (target2 != 0 && self->title_alphas[1] <= 0.0f)
            {
                target2->destroy();
                self->titles[1] = 0;
            }

            LibTextWidget* target3 = self->help;

            if (target3 != 0 && self->help_alpha <= 0.0f)
            {
                target3->destroy();
                self->help = 0;
            }

            LibContainer* container = self->help_container;

            if (container != 0 && self->titles[0] == 0 && self->titles[1] == 0 && self->help == 0)
            {
                container->destroy();
                self->help_container = 0;
            }

            BattleClass170B80* target4 = self->marker;

            if (target4 != 0 && self->marker_alpha <= 0.0f)
            {
                target4->destroy();
                self->marker = 0;
            }

            return;
        case 4:
            if (self->unk16 == 0)
            {
                self->state = 0;
            }

            return;
        case 5:
            BattleData_18_70* target7 = D_1B6468->unk18->unk70;

            if (target7->unk78->unk55e == 0 && target7->unk7c->unk55e == 0)
            {
                self->state = 0;
            }

            return;
        case 0xD:
            s32 warp_step = self->warp_step;

            if (warp_step == 0)
            {
                BattleData_18_70* target8 = D_1B6468->unk18->unk70;
                BattleActor* target10 = target8->unk78;

                if (target10->unk55e == 0)
                {
                    BattleActor* target9 = (BattleActor*)target8->unk7c;

                    if (target9->unk55e == 0)
                    {
                        BattleActor* target6 = self->actor;
                        bool state2 = 0;

                        if (target6 == target10)
                        {
                            vector = actor_position(target10);
                            subtract(&vector, self->warp_position);

                            if (!(vector_length(&vector) < 30.0f))
                            {
                                state2 = 1;
                            }
                        }
                        else if (target6 == target9)
                        {
                            vector = actor_position(target9);
                            subtract(&vector, self->warp_position);

                            if (!(vector_length(&vector) < 30.0f))
                            {
                                state2 = 1;
                            }
                        }

                        if (!state2)
                        {
                            self->warp_step = 0;
                            self->state = 0;
                        }
                        else
                        {
                            func_00270480(self->actor, 2);
                            self->warp_step++;
                        }
                    }
                }
            }
            else if (warp_step == 1)
            {
                vector2 = self->actor->unk30;
                vector2.w -= 0.05f * frame_scale();

                if (vector2.w < 0.0f)
                {
                    vector2.w = 0.0f;
                    self->actor->position = self->warp_position;
                    self->warp_step++;
                }

                func_002705C0(self->actor, &vector2, 1);
            }
            else
            {
                vector3 = self->actor->unk30;
                vector3.w += 0.05f * frame_scale();

                if (!(vector3.w < 1.0f))
                {
                    vector3.w = 1.0f;
                }

                func_002705C0(self->actor, &vector3, 1);

                if (!(vector3.w < 1.0f))
                {
                    self->warp_step = 0;
                    self->state = 0;
                    func_00270480(self->actor, 0);
                }
            }

            return;
        case 6:
            if (is_pressed(settings->confirm_buttons))
            {
                play_menu_sound(1);
                self->state = 0;
            }

            if (is_pressed(settings->alternate_buttons))
            {
                play_menu_sound(1);
                self->state = 0;
                self->script = self->repeat_start;
            }

            if (is_pressed(1))
            {
                self->previous_state = self->state;
                play_menu_sound(2);
                func_003D9F20(self, 2);
            }

            return;
        case 7:
            if (is_pressed(settings->confirm_buttons))
            {
                settings->unk25_bit1 = 1;
                play_menu_sound(1);
                self->state = 0;
            }

            if (is_pressed(settings->alternate_buttons))
            {
                settings->unk25_bit1 = 0;
                play_menu_sound(1);
                self->state = 0;
            }

            return;
        case 8:
            if (is_pressed(settings->confirm_buttons))
            {
                settings->unk24_bit6 = 0;
                play_menu_sound(1);
                self->state = 0;
            }

            if (is_pressed(settings->alternate_buttons))
            {
                settings->unk24_bit6 = 1;
                play_menu_sound(1);
                self->state = 0;
            }

            return;
        case 9:
            float scale3 = self->wait_seconds - g_frame_seconds;
            self->wait_seconds = scale3;

            if (scale3 < 0.0f)
            {
                self->wait_seconds = 0.0f;
                self->state = 0;
                return;
            }

            break;
        case 10:
            if (is_pressed(settings->alternate_buttons))
            {
                play_menu_sound(1);
                self->state = 0;
            }

            if (is_pressed(1))
            {
                self->previous_state = self->state;
                play_menu_sound(2);
                func_003D9F20(self, 2);
            }

            return;
        case 0xB:
            if (D_1B6468->unk68->unk01 >= 7)
            {
                self->titles_fade_out = 1;
                self->state = 0;
            }

            return;
        case 0xC:
            if (is_pressed(settings->confirm_buttons))
            {
                settings->unk24_low = 0;
                play_menu_sound(1);
                self->state = 0;
            }

            if (is_pressed(settings->alternate_buttons))
            {
                settings->unk24_low = 1;
                play_menu_sound(1);
                self->state = 0;
            }

            return;
        default:
            break;
    }
}

// TODO: The callers in the other units still use this name for the tutorial.
struct Battle3D9D20Object5 : public BattleClass170B30
{
};

void func_003D9D20(Battle3D9D20Object5* self, s32 value)
{
    if (self->unk1e != 0)
    {
        if (self->message_container == 0)
        {
            self->message_container = new (0) LibContainer(9, 0.0f, 0.0f, 0.0f);
            lib_queue_display_object(g_field_runtime, self->message_container);
        }

        if (self->message == 0)
        {
            self->message = new (0) LibTextWidget(self->resource_slot, value != 0 ? 0xB : 10, 1, 32.0f, 300.0f, 280.0f, 24.0f);
            self->message_alpha = 128.0f;
            self->message_seconds = 1.0f;
            set_alpha(self->message, self->message_alpha);
            lib_container_attach_widget(self->message_container, self->message);
        }
        else
        {
            lib_text_set_resource(self->message, self->resource_slot, value != 0 ? 0xB : 10, 0);
            self->message_alpha = 128.0f;
            self->message_seconds = 1.0f;
        }

        play_menu_sound(value != 0 ? 4 : 3);
    }
}

void func_003D9F20(BattleClass170B30* self, s32 value)
{
    s32 state2 = (s16)value;
    s32 state = 1;

    switch (state2)
    {
        case -1:
            self->help_fades_out = 1;
            return;
        case 1:
            state = 1;
            break;
        case 2:
            state = 2;
            break;
        case 4:
            state = 0;
            break;
        case 0xD:
        case 5:
            state = 0;
            break;
        case 6:
            state = 3;
            break;
        case 7:
            state = 4;
            break;
        case 8:
            state = 5;
            break;
        case 9:
            state = 0;
            break;
        case 10:
            state = 7;
            break;
        case 0xB:
            state = 0;
            break;
        case 0xC:
            state = 6;
            break;
    }

    if (state == 0)
    {
        if (self->help != 0)
        {
            self->help_fades_out = 1;
        }
    }
    else
    {
        LibTextWidget* help = self->help;

        if (help == 0)
        {
            self->help = new (0) LibTextWidget(self->resource_slot, state, 1, 330.0f, 310.0f, 280.0f, 24.0f);
            self->help_alpha = 0.0f;
            set_alpha(self->help, self->help_alpha);
            self->help_fades_out = 0;
            lib_container_attach_widget(self->help_container, self->help);
        }
        else
        {
            lib_text_set_resource(help, self->resource_slot, state, 0);
        }
    }

    self->state = value;
}

void func_004C6120(void* object0, void* object1);

void func_003DA0E0(BattleClass170B30* self, s32 value)
{
    if (self->help_container == 0)
    {
        self->help_container = new (0) LibContainer(9, 0.0f, 0.0f, 0.0f);
        lib_queue_display_object(g_field_runtime, self->help_container);
    }

    if (self->titles[0] == 0)
    {
        self->title_y = 64.0f;
        self->titles[0] = new (0) SkillStatusText(32.0f, self->title_y, self->resource_slot, value);
        self->titles[1] = new (0) SkillStatusText(32.0f, self->title_y, self->resource_slot, value);
        lib_container_attach_widget(self->help_container, self->titles[0]);
        lib_container_attach_widget(self->help_container, self->titles[1]);
        self->title_alphas[0] = 0.0f;
        self->title_alphas[1] = 0.0f;
        self->title_index = 0;
    }
    else
    {
        self->title_index ^= 1;
        func_004C6120(self->help_container, self->titles[0]);
        func_004C6120(self->help_container, self->titles[1]);
        lib_container_attach_widget(self->help_container, self->titles[self->title_index ^ 1]);
        lib_container_attach_widget(self->help_container, self->titles[self->title_index]);
        lib_text_set_resource(self->titles[self->title_index], self->resource_slot, value, 0);
    }

    LibTextWidget* title = self->titles[self->title_index];

    if (title != 0)
    {
        title->unk88 = 0.75f;
        title->needs_redraw = 1;
    }

    self->titles_fade_out = 0;
}

void operator delete[](void* object);

extern float D_3DDF80[];

extern float D_3DE1A0[];
extern float D_3DE3E0[];
extern float D_3DE530[];

/** @brief Load the tutorial's texts once they are read, run its script and fade what it shows. */
void BattleClass170B30::update()
{
    BattleData_68* target;
    void* resource = (void*)D_1B6468->unk6c;

    if (resource != 0)
    {
        resource_buffer = (s32)resident_allocate_decode_buffer((ResidentDecodeObject*)g_resident_resource_decoder, (ResidentResourceHeader*)resource, 0, 1);
        resident_decode_resource_block((ResidentDecodeObject*)g_resident_resource_decoder, (ResidentResourceHeader*)resource, (void*)((resource_buffer + 0x7F) & ~0x7F), 0);
        operator delete[]((void*)resource);
        D_1B6468->unk6c = 0;
        resource_slot = lib_load_resource_slot((FieldRuntime*)g_field_runtime, (void*)(((resource_buffer + 0x7F) & ~0x7F)));
    }

    if (unk16 == 10 && ((target = D_1B6468->unk68 , target->unk07_bits.bit7 != 0) || target->unk08_bits.bit7 != 0))
    {
        unk16 = 0;
    }

    if (unk16 == 0xB)
    {
        BattleData_18_8c* target11 = D_1B6468->unk18->unk8c;

        if (target11 != 0)
        {
            BattleData_68* target2 = D_1B6468->unk68;

            if (target2->unk07_bits.bit7 == 0 && target2->unk08_bits.bit7 == 0 && target11->unk14 == 0)
            {
                unk16 = 0;
            }
        }
    }

    if (resource_slot != 0)
    {
        func_003D8DF0(this);

        if (state != 0)
        {
            func_003D9290(this);
            return;
        }

        switch (lesson)
        {
            case 1:
                switch (step)
                {
                    case 0:
                        if (D_1B6468->unk68->unk01 >= 4)
                        {
                            D_1B6468->unk68->unk08_bits.bit1 = 1;
                            D_1B6468->unk68->unk08_bits.bit4 = 1;
                            D_1B6468->unk2e = 0x3F;
                            flags = 0x3FF;
                            script = D_3DDF80;
                            D_1B6468->unk68->unk00 = 0;
                            step++;
                        }

                        break;
                    case 1:
                        func_003D8470(this);
                        break;
                }

                return;
            case 2:
                switch (step)
                {
                    case 0:
                        if (D_1B6468->unk68->unk01 >= 4)
                        {
                            D_1B6468->unk68->unk08_bits.bit1 = 1;
                            D_1B6468->unk68->unk08_bits.bit4 = 1;
                            D_1B6468->unk2e = 0x3F;
                            flags = 0x3FF;
                            script = D_3DE1A0;
                            D_1B6468->unk68->unk00 = 0;
                            step++;
                            return;
                        }

                        break;
                    case 1:
                        func_003D8470(this);
                        return;
                }

                break;
            case 3:
                switch (step)
                {
                    case 0:
                        if (D_1B6468->unk68->unk01 >= 4)
                        {
                            D_1B6468->unk68->unk08_bits.bit1 = 1;
                            D_1B6468->unk68->unk08_bits.bit4 = 1;
                            D_1B6468->unk2e = 0x3F;
                            flags = 0x3FF;
                            script = D_3DE3E0;
                            D_1B6468->unk68->unk00 = 0;
                            step++;
                            return;
                        }

                        break;
                    case 1:
                        func_003D8470(this);
                        return;
                }

                break;
            case 4:
                switch (step)
                {
                    case 0:
                        if (D_1B6468->unk68->unk01 >= 4)
                        {
                            D_1B6468->unk68->unk08_bits.bit1 = 1;
                            D_1B6468->unk68->unk08_bits.bit4 = 1;
                            D_1B6468->unk2e = 0x3F;
                            flags = 0x3FF;
                            script = D_3DE530;
                            D_1B6468->unk68->unk00 = 0;
                            step++;
                            return;
                        }

                        break;
                    case 1:
                        func_003D8470(this);
                        break;
                }

                break;
        }
    }
}

/**
 * @brief Destroy an object that a field points to and clear the field.
 * @param object The field.
 */
template <class T>
static inline void destroy_member(T*& object)
{
    T* target = object;

    if (target != 0)
    {
        target->destroy();
        object = 0;
    }
}

void func_003DA850(BattleClass170B30* self)
{
    operator delete[]((void*)self->resource_buffer);
    self->resource_buffer = 0;
    destroy_member(self->help_container);
    destroy_member(self->unk30);
    destroy_member(self->message_container);
    destroy_member(self->titles[0]);
    destroy_member(self->titles[1]);
    destroy_member(self->help);
    destroy_member(self->message);
    destroy_member(self->marker);
    s32 slot = self->resource_slot;

    if (slot != 0)
    {
        lib_release_resource_slot(g_field_runtime, slot);
        self->resource_slot = 0;
    }
}

/** @brief Release the tutorial's resources and delete the object. */
void BattleClass170B30::destroy()
{
    func_003DA850(this);
    delete this;
}

extern u8 D_15BE60[];

extern u8 D_15BE50[];

void operator delete(void* object);

BattleClass170B30::~BattleClass170B30()
{
    func_003DA850(this);
}

BattleClass170B30::BattleClass170B30()
{
    lesson = D_1B6468->unk68->unk10;
    step = 0;
    actor = 0;
    help_container = 0;
    unk30 = 0;
    message_container = 0;
    titles[0] = 0;
    titles[1] = 0;
    help = 0;
    message = 0;
    resource_slot = 0;
    flags = 0;
    state = 0;
    title_index = 0;
    marker = 0;
    marker_alpha = 0.0f;
    message_alpha = 0.0f;
    message_seconds = 0.0f;
    unk1d = 0;
    wait_seconds = 0.0f;
    unk1e = 0;
    warp_step = 0;
    g_update_list->append_node(this, -1);
}

/** @brief Turn and bounce the marker while it is shown and not paused. */
void BattleClass170B80::update()
{
    if (!(draw_flags & 1))
    {
        if (is_paused == 0 && !(D_1B6468->unk68->unk02 & 8))
        {
            float ticks = D_1B6468->unk58;
            float scale = angle + 0.15f * ticks;
            angle = scale;

            if (!(scale < 50000.0f))
            {
                angle = 0.0f;
            }

            if (is_rising == 0)
            {
                float scale2 = height + 1.1f * ticks;
                height = scale2;

                if (!(scale2 < 0.0f))
                {
                    height = 0.0f;
                    is_rising++;
                }
            }
            else
            {
                float scale3 = height - 0.5f * ticks;
                height = scale3;

                if (scale3 <= -9.5f)
                {
                    height = -9.5f;
                    is_rising = 0;
                }
            }
        }

        func_003DAC80(this);
    }
}

static inline void add_vertex(LibDrawBuffer* buffer, const FieldVec4A& position, const FieldVec4A& normal, u32 texcoord)
{
    *buffer->positions = position;
    buffer->positions++;
    *buffer->normals = normal;
    buffer->normals++;
    *buffer->texcoords++ = texcoord;
}

extern s32 D_3DDF30[];

float func_004CC690(float value0);

extern FieldVec4A D_3DDE10[];

void func_003DAC80(BattleClass170B80* self)
{
    LibDrawBuffer* buffer = &self->buffer;
    lib_draw_buffer_begin(buffer, 4, 1);
    LibDrawSettings settings;
    init_quad_settings(&settings);
    settings.prim |= 0x40;
    settings.blend_mode = 2;
    settings.unk06 = 0;
    settings.unk05 = 1;
    lib_draw_buffer_apply_settings(buffer, &settings);

    for (s32 i = 0; i < 6; i++)
    {
        lib_draw_buffer_begin_primitive(buffer, 3);

        for (s32 j = 0; j < 3; j++)
        {
            float scale = 0.8f + 0.2f * func_004CC690(self->angle);
            s32 index = j + i * 3;
            u32 color = D_3DDF30[index];
            FieldVec4A vector = D_3DDE10[index];
            vector.y += self->height;
            add_vertex(buffer, vector, *(const FieldVec4A*)0x50CAD0, 0);
            *buffer->colors++ = scale_rgb(color, scale);
            buffer->vertex_count++;
        }
    }

    lib_draw_buffer_end(buffer, 1, 100.0f, 0);
    self->sets_alpha_bit = 1;
    self->header_dirty = 1;
    self->invalidate();
}

BattleClass170B80::~BattleClass170B80()
{
}

#pragma push
#pragma optimization_level 4
/** @brief Destroy the object. */
SkillStatusText::~SkillStatusText()
{
}
#pragma pop

/**
 * @brief Disc power-off callback: wake the power-off thread.
 * @param argument Power-off thread.
 */
void func_003DB180(void* argument)
{
    resident_thread_wakeup(argument);
}

/** @brief Draw in bucket 9. */
void BattleClass170B80::set_default_draw_bucket()
{
    draw_bucket = 9;
}

extern s32 D_3DE5E0[];

/** @brief After the delay, write the clock, the trophy's key and the captured picture in grey into the record. */
void BattleClass170C80::update()
{
    if (delay != 0)
    {
        delay--;
        return;
    }

    ResidentClock clock;
    resident_archive_get_clock((ResidentArchive*)g_resource_archive, &clock);

    if (clock.status == 0)
    {
        record->clock = clock;
    }
    else
    {
        clock.year = 3;
        clock.month = 2;
        clock.day = 0x1B;
        clock.hour = 0xC;
        clock.status = 0;
        clock.minute = 0;
        clock.second = 0;
        record->clock = clock;
    }

    LibSystemSettings* settings = (LibSystemSettings*)resident_find_entry(resident_get_entry_table(resident_get_system()), 1);
    s32 key = settings->trophy_flags.trophy_key ^ 0x23DACE93;
    s32 entry = D_3DE5E0[trophy] ^ 0x943FED16;
    record->trophy_key = entry ^ key;

    u8* out = record->shades;
    u16 bits = 0;
    s32 bit_count = 0;
    u16* pixels = (u16*)capture->pixels;

    for (s32 row = 0; row < 0x60; row++)
    {
        for (s32 column = 0; column < 0x40; column++)
        {
            u16 pixel = *pixels++;
            s32 red = pixel & 0x1F;
            s32 green = (pixel >> 5) & 0x1F;
            s32 blue = (pixel >> 10) & 0x1F;
            u16 level = (red * 3 + green * 6 + blue) / 10;
            u16 shifted = level << bit_count;
            bits |= shifted;

            bit_count += 5;

            if (bit_count >= 8)
            {
                *out++ = bits;
                bit_count -= 8;
                bits >>= 8;
            }
        }
    }

    if (bit_count != 0)
    {
        *out = bits;
    }

    lib_trophy_record_encode(record);
    lib_object_detach_owner(capture);
    capture->destroy();
    capture = 0;
    lib_object_detach_owner(this);
    destroy();
}

BattleClass170C80::~BattleClass170C80()
{
}

BattleClass170C80::BattleClass170C80(BattleClass170CA0* capture, BattleTrophyNotice* record, s32 trophy, s32 delay)
{
    this->capture = capture;
    this->record = record;
    this->delay = delay + 1;
    this->trophy = trophy;
}

void BattleClass170CA0::on_packet_complete(u32 value)
{
    lib_finish_packet(this);
}

void BattleClass170CA0::render()
{
    dma_pending = 1;
    resident_packet_submit(packet, (LibDmaCallbacks*)this);
}

void func_004D5870(const void* object0);

u32 func_004D93A0(void* object0, void* object1, u32 value2, s32 value3, s32 value4, s32 value5, u16 value6, s32 value7);

void func_004A7030(void* object0);

void func_004333A0(void* object0, void* object1, s16 value2, s16 value3, s16 value4, s16 value5, s16 value6, s16 value7, s16 value8);

s32 func_004DBC70(void* object0);

u64 func_004DBCA0(void* object0, s32 value1);

void BattleClass170CA0::build_packet(const void* matrix, void* context)
{
    if (delay != 0)
    {
        delay--;
        return;
    }

    if (follows_position != 0)
    {
        FieldVec4A screen;
        func_004D5870(matrix);
        vu0_wait_microprogram();
        vu0_start_microprogram_vf5(&position);
        vu0_wait_microprogram();
        vu0_store_vf6(&screen);
        s32 width = this->width;
        s32 height = this->height;
        this->left = 16.0f * screen.x - 28672.0f - width / 2;
        this->top = 16.0f * screen.y - 29440.0f - height / 2;
        this->left = ee_movn(this->left, 0, this->left < 0);
        this->top = ee_movn(this->top, 0, this->top < 0);

        s32 max_width = 0x2000;
        s32 max_height = 0x1A00;

        if (this->left + width > max_width)
        {
            this->left = max_width - width;
        }

        if (this->left < 0)
        {
            this->left = 0;
            height = height * max_width / width;
            width = max_width;
        }

        if (this->top + height > max_height)
        {
            this->top = max_height - height;
        }

        if (this->top < 0)
        {
            this->top = 0;
            width = width * max_height / height;
            height = max_height;
        }

        right = width + this->left;
        bottom = height + this->top;
    }

    resident_packet_rewind(packet);
    u64* cursor = (u64*)resident_packet_reserve(packet, 0);
    *cursor++ = 0;
    *(u32*)cursor = 0x06008000;
    g_texture_cache->stamp = 1;
    cursor++;
    LibImageInfo request;
    Battle3DB590Area* area = &display->area;
    request.data_size = 0x3000;
    request.width = 0x40;
    request.height = 0x60;
    request.psm = 2;
    request.width_log2 = 6;
    request.height_log2 = 7;
    address = func_004D93A0(g_texture_cache, &request, 0x42634069, 1, 0, 0, 1, 0);

    if (address == 0)
    {
        func_004A7030(g_texture_cache);
        packet_built = 0;
        return;
    }

    func_004333A0(capture, pixels, address >> 6, 1, 2, 0, 0, 0x40, 0x60);
    func_004A7030(g_texture_cache);
    s32 left = (0x800 - area->width / 2) * 16;
    s32 top = (0x800 - area->height / 2) * 16;
    *cursor++ = GIF_TAG_NREG(1) | 0xC;
    *cursor = 0;
    reinterpret_cast<GsGifTag*>(cursor - 1)->fields.register0 = GIF_REGISTER_AD;
    cursor++;
    s64 depth = 0x32000000 | ((s64)1 << 32);
    *cursor++ = depth;
    *cursor++ = GS_REGISTER_ZBUF_1;
    s32 offset_x = 0;
    s32 offset_y = 0;
    *cursor++ = (s64)(((0x800 - (area->width >> 1)) << 4) + offset_x) | ((((s64)0x800 - (s64)(area->height >> 1)) << 4) + offset_y) << 32;
    *cursor++ = GS_REGISTER_XYOFFSET_1;
    *cursor++ = 0xFFFFFFFF5ULL;
    *cursor++ = GS_REGISTER_CLAMP_1;
    *cursor++ = 0;
    *cursor++ = GS_REGISTER_FBA_1;
    *cursor++ = 0;
    *cursor++ = GS_REGISTER_TEXFLUSH;
    *cursor++ = address >> 11 | 0x2010000;
    *cursor++ = GS_REGISTER_FRAME_1;
    *cursor++ = 0x3F0000 | (u64)0x7F0000 << 32;
    *cursor++ = GS_REGISTER_SCISSOR_1;
    *cursor++ = 0x44;
    *cursor++ = GS_REGISTER_ALPHA_1;
    *cursor++ = 0x30000;
    *cursor++ = GS_REGISTER_TEST_1;
    u32 base = (u32)(func_004DBC70(display) << 13) >> 8;
    *cursor++ = (s64)(s32)(area->pixel_format << 20 | (base | (area->width / 64) << 14) | 0x28000000) | (0x8000ULL << 16 | 6ULL << 32);
    *cursor++ = GS_REGISTER_TEX0_1;
    *cursor++ = 0x8080ULL << 16 | 0x8080;
    *cursor++ = GS_REGISTER_RGBAQ;
    *cursor++ = 0x116;
    *cursor++ = GS_REGISTER_PRIM;
    *cursor++ = 1 | GIF_TAG_NREG(4) | GIF_TAG_FLG_REGLIST;
    *cursor = 0;
    GsGifTag* tag = reinterpret_cast<GsGifTag*>(cursor - 1);
    tag->fields.register0 = GIF_REGISTER_UV;
    tag->fields.register1 = GIF_REGISTER_XYZ2;
    tag->fields.register2 = GIF_REGISTER_UV;
    tag->fields.register3 = GIF_REGISTER_XYZ2;
    cursor++;
    *cursor++ = (s64)(s32)(this->left | this->top << 16);
    *cursor++ = (s64)left | (s64)top << 16;
    *cursor++ = (s64)(s32)(right | bottom << 16);
    *cursor++ = (s64)(left + 0x400) | (s64)(top + 0x600) << 16;
    *cursor++ = GIF_TAG_NREG(1) | 7;
    *cursor = 0;
    reinterpret_cast<GsGifTag*>(cursor - 1)->fields.register0 = GIF_REGISTER_AD;
    cursor++;
    *cursor++ = 0;
    *cursor++ = GS_REGISTER_TEXFLUSH;
    *cursor++ = func_004DBCA0(display, 0);
    *cursor++ = GS_REGISTER_FRAME_1;
    *cursor++ = func_004DBCA0(display, 1);
    *cursor++ = GS_REGISTER_ZBUF_1;
    *cursor++ = func_004DBCA0(display, 2);
    *cursor++ = GS_REGISTER_XYOFFSET_1;
    *cursor++ = func_004DBCA0(display, 3);
    *cursor++ = GS_REGISTER_SCISSOR_1;
    *cursor++ = func_004DBCA0(display, 4);
    *cursor++ = GS_REGISTER_TEST_1;
    *cursor++ = 0xFFFFFFFF0ULL;
    *cursor++ = GS_REGISTER_CLAMP_1;
    resident_packet_align_cursor(packet, (u8*)cursor);
    packet_built = 1;
}

void BattleClass170CA0::destroy()
{
    if (capture != 0)
    {
        capture->detach_owner();
        capture->destroy();
        capture = 0;
    }

    LibTransformOwner::destroy();
}

#pragma push
#pragma inline_depth(6)
BattleClass170CA0::~BattleClass170CA0()
{
    delete packet;
    operator delete(pixels);
}
#pragma pop

BattleClass170CA0::BattleClass170CA0(Battle3DB590Display* display, s32 delay)
{
    build_pass = 1;
    type_id = 0xF000;
    draw_flags = 0x400;
    this->display = display;
    packet = new (0) LibPacketBuffer(0x80);
    FlushCache(0);
    unka8 = 0;
    this->delay = delay;
    pixels = new (0) u8[0x3000];
    capture = new (0) LibImageCapture;
    capture->build_pass = 1;
    capture->default_draw_bucket = 10;
    ((LibUpdateList*)g_renderer)->append_node(this, -1);
    ((LibUpdateList*)g_renderer)->append_node(capture, -1);
    follows_position = 0;
}

void BattleClass170CA0::set_default_draw_bucket()
{
    draw_bucket = 10;
}
