#include "overlays/3253-00/tutorial/battle_tutorial_script.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3253-00/characters/battle_field.h"
#include "overlays/3253-00/characters/character_damage.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/character_status.h"
#include "overlays/3253-00/interface/camera_motion.h"

class BattleActor;
struct ResidentResourceHeader;

class BattleEnemyActor;

struct Battle265660Object3;
class Battle2A0720Object4;

extern s32 D_1B665C;
extern FieldVec4A D_3DE430[];
extern s32 D_3DE550[];
extern float D_3DE5A0[];
extern float D_3DE7C0[];
extern float D_3DEA00[];
extern float D_3DEB50[];

void func_00496730(void* object0, void* object1);

void func_004E7600(void* object0, void* object1);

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

/**
 * @brief Show the marker that points at something on the screen.
 * @param self Tutorial.
 * @param x X on the screen.
 * @param y Y on the screen.
 * @param angle Angle in radians.
 */
void show_tutorial_marker(BattleTutorial* self, float x, float y, float angle)
{
    FieldVec4A axis;
    LibVector4 orientation;

    if (self->marker == 0)
    {
        self->marker = new (966, D_3EA970) BattleTutorialMarker;
        BattleTutorialMarker* marker = self->marker;

        if (func_004D7C30(marker, &marker->buffer))
        {
            marker->display_manager = (LibDisplayManager*)D_1B665C;

            if (func_0046A590(&marker->buffer, 2, 0xC00, 2, 8))
            {
                build_tutorial_marker(marker);
                marker->unk798_2 = 1;
                marker->header_dirty = 1;
            }
        }

        ((LibUpdateList*)g_renderer)->append_node(self->marker, -1);
        self->marker_alpha = 0.0f;
        self->marker_fades_out = 0;
    }

    self->marker->set_translation(x, y, 0.0f);
    axis.x = 0.0f;
    axis.y = 0.0f;
    axis.z = 1.0f;
    axis.w = angle;
    func_004E8230(&orientation, &axis);
    self->marker->set_orientation(&orientation);
}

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
    actor->destination = position;
    start_path_to_destination((BattleEnemyActor*)actor);
    battle_actor_set_state((Battle2A0720Object4*)actor, 1);
    actor->next_state = 0;
    actor->snaps_to_standing = 1;
}

/**
 * @brief Run the lesson's script until a command has to wait for something.
 * @param self Tutorial.
 */
void run_tutorial_script(BattleTutorial* self)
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
            set_tutorial_state(self, -1);
            self->state = 3;
            BattleState* game = g_battle;
            game->unk2c_bits.is_tutorial_finished = 1;
            self->titles_fade_out = 1;
            self->marker_fades_out = 1;
            break;
        case 2:
            self->script++;
            set_tutorial_state(self, (s16)self->next());
            break;
        case 3:
            self->script++;
            show_tutorial_title(self, (s32)self->next());
            break;
        case 4:
            self->script++;
            show_tutorial_title(self, (s32)self->next());
            set_tutorial_state(self, 1);
            break;
        case 5:
        {
            self->script++;
            float x = self->next();
            float y = self->next();
            show_tutorial_marker(self, x, y, 0.017453292f * self->next());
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
            self->awaited_action = (s32)self->next();
            break;
        case 9:
        {
            self->script++;
            self->warp_position = (g_battle->app->characters->actors)[(s32)self->next()]->position;
            BattleStageHolder* stage = g_battle->app->stage_holder;
            float height;

            if (stage != 0 && stage->stage != 0 && battle_sample_ground_height(stage->stage, &self->warp_position, (Battle265660Object3*)&height))
            {
                self->warp_position.y = height;
            }

            break;
        }
        case 10:
        {
            self->script++;
            BattleActor* actor = (g_battle->app->characters->actors)[(s32)self->next()];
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
            BattleActor* actor = (g_battle->app->characters->actors)[(s32)self->next()];
            FieldVec4A direction;
            func_004E7600(&actor->rotation, &direction);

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
            set_camera_mode((BattleCamera*)(g_battle->app->camera), 3, 0);
            self->keeps_target_camera = 1;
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
            set_tutorial_state(self, 9);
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
            self->shows_action_messages = 1;
            break;
        case 31:
            self->script++;
            self->shows_action_messages = 0;
            break;
        case 32:
            self->script++;
            g_battle->status->unk08_bits.are_enemies_undefeatable = 0;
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
            g_battle->disabled_menu_commands = 0x2F;
            break;
        case 36:
            self->script++;
            g_battle->disabled_menu_commands = 0x3F;
            break;
        case 37:
            self->script++;
            g_battle->disabled_menu_commands = 0x37;
            break;
        case 38:
            self->script++;
            g_battle->disabled_menu_commands = 0x3D;
            break;
        case 39:
            self->script++;
            g_battle->disabled_menu_commands = 0x3E;
            break;
        case 40:
            self->script++;
            g_battle->app->party_equipment[0]->unk38 = 5;
            g_battle->app->party_equipment[1]->unk38 = 5;
            break;
        case 41:
            self->script++;
            g_battle->disabled_menu_commands = 0x1F;
            break;
        case 42:
            self->script++;
            poison_actor((BattleActor*)(g_battle->app->characters->actors[0]), 0);
            break;
        case 43:
        {
            self->script++;
            BattleActor* actor = g_battle->app->characters->actors[0];
            lose_hp(actor, -1000, 1);
            cure_poison(actor, 0);
            cure_paralysis(actor, 0);
            end_stun(actor, 0);
            break;
        }
        case 44:
            self->script++;
            paralyze_actor((BattleActor*)(g_battle->app->characters->actors[0]), 0);
            break;
        case 45:
            self->script++;
            stun_actor((BattleActor*)(g_battle->app->characters->actors[0]), 0, 0);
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

/**
 * @brief Move the title below the open menu and fade the titles, the help, the message and the marker in or out.
 * @param self Tutorial.
 */
void update_tutorial_fades(BattleTutorial* self)
{
    float goal_y;
    float title_rate;
    float help_rate;
    float marker_rate;

    if (self->titles[0] != 0 && self->titles[1] != 0)
    {
        BattleStatus* status = g_battle->status;

        if (status->unk08_bits.is_skill_panel_open != 0)
        {
            goal_y = 84.0f;
        }
        else if (status->unk07_bits.is_menu_list_open != 0)
        {
            goal_y = 154.0f;
        }
        else
        {
            goal_y = 64.0f;
        }

        float title_y = self->title_y;

        if (title_y < goal_y)
        {
            float lowered_y = title_y + 12.0f * g_frame_ticks;
            self->title_y = lowered_y;
            self->title_y = ee_min(lowered_y, goal_y);
        }
        else if (!(title_y <= goal_y))
        {
            self->title_y -= 12.0f * g_frame_ticks;
            self->title_y = ee_max(self->title_y, goal_y);
        }

        self->titles[0]->set_position(32.0f, self->title_y);
        self->titles[1]->set_position(32.0f, self->title_y);
    }

    if (self->titles[self->title_index] != 0)
    {
        if (self->titles_fade_out != 0)
        {
            title_rate = -256.0f;
        }
        else
        {
            title_rate = 256.0f;
        }

        self->title_alphas[self->title_index] += g_frame_seconds * title_rate;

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
            help_rate = -256.0f;
        }
        else
        {
            help_rate = 256.0f;
        }

        float help_alpha = self->help_alpha + g_frame_seconds * help_rate;
        self->help_alpha = help_alpha;

        if (!(help_alpha <= 128.0f))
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
        float time_left = self->message_seconds;

        if (!(time_left <= 0.0f))
        {
            float lowered_time = time_left - g_frame_seconds;
            self->message_seconds = lowered_time;

            if (lowered_time < 0.0f)
            {
                self->message_seconds = 0.0f;
            }
        }
        else
        {
            float message_alpha = self->message_alpha - 256.0f * g_frame_seconds;
            self->message_alpha = message_alpha;

            if (message_alpha < 0.0f)
            {
                self->message->destroy();
                self->message = 0;
            }
            else
            {
                set_alpha(self->message, message_alpha);
            }
        }
    }

    if (self->marker != 0)
    {
        if (self->marker_fades_out != 0)
        {
            marker_rate = -2.0f;
        }
        else
        {
            marker_rate = 2.0f;
        }

        float new_marker_alpha = self->marker_alpha + g_frame_seconds * marker_rate;
        self->marker_alpha = new_marker_alpha;

        if (!(new_marker_alpha <= 1.0f))
        {
            self->marker_alpha = 1.0f;
        }

        if (self->marker_alpha < 0.0f)
        {
            self->marker->destroy();
            self->marker = 0;
            return;
        }

        FieldVec4A color(1.0f, 1.0f, 1.0f, self->marker_alpha);
        FieldVec4A* colour = &color;
        BattleTutorialMarker* marker = self->marker;
        *(FieldVec4A*)&marker->base_color_factor = *colour;
        vu0_multiply_xyzw(&marker->combined_color_factor, &marker->base_color_factor, &marker->color_modulation);
    }
}

float set_model_render_mode(void* object0, s32 value1);

float set_model_color_factor(void* object0, void* object1, s32 value2);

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
    u32 pressed = g_battle->pads->pads[0].pressed & g_battle->pads->pads[0].button_mask;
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
    BattleState* game = g_battle;
    return game->frame_ticks;
}

/**
 * @brief Wait for what the current state needs: a button, an action, a warp, some time or the end of the battle.
 * Also handles the question whether to leave the tutorial.
 * @param self Tutorial.
 */
void update_tutorial_state(BattleTutorial* self)
{
    FieldVec4A first_distance;
    FieldVec4A faded_color;
    FieldVec4A restored_color;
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
            set_tutorial_state(self, 2);
        }

        return;
    case 2:
        if (is_pressed(settings->confirm_buttons))
        {
            play_menu_sound(1);
            set_tutorial_state(self, -1);
            self->state = 3;
            BattleState* game = g_battle;
            game->unk2c_bits.is_tutorial_finished = 1;
            self->titles_fade_out = 1;
            self->marker_fades_out = 1;
            return;
        }

        if (is_pressed(settings->cancel_buttons))
        {
            play_menu_sound(2);
            set_tutorial_state(self, self->previous_state);
            return;
        }

        return;
    case 3:
        LibTextWidget* first_title = self->titles[0];

        if (first_title != 0 && self->title_alphas[0] <= 0.0f)
        {
            first_title->destroy();
            self->titles[0] = 0;
        }

        LibTextWidget* second_title = self->titles[1];

        if (second_title != 0 && self->title_alphas[1] <= 0.0f)
        {
            second_title->destroy();
            self->titles[1] = 0;
        }

        LibTextWidget* help_text = self->help;

        if (help_text != 0 && self->help_alpha <= 0.0f)
        {
            help_text->destroy();
            self->help = 0;
        }

        LibContainer* container = self->help_container;

        if (container != 0 && self->titles[0] == 0 && self->titles[1] == 0 && self->help == 0)
        {
            container->destroy();
            self->help_container = 0;
        }

        BattleTutorialMarker* shown_marker = self->marker;

        if (shown_marker != 0 && self->marker_alpha <= 0.0f)
        {
            shown_marker->destroy();
            self->marker = 0;
        }

        return;
    case 4:
        if (self->awaited_action == 0)
        {
            self->state = 0;
        }

        return;
    case 5:
        BattleCharacterManager* characters = g_battle->app->characters;

        if (characters->actors[0]->state == 0 && characters->actors[1]->state == 0)
        {
            self->state = 0;
        }

        return;
    case 0xD:
        s32 warp_step = self->warp_step;

        if (warp_step == 0)
        {
            BattleCharacterManager* warp_characters = g_battle->app->characters;
            BattleActor* first_actor = warp_characters->actors[0];

            if (first_actor->state == 0)
            {
                BattleActor* second_actor = warp_characters->actors[1];

                if (second_actor->state == 0)
                {
                    BattleActor* warped_actor = self->actor;
                    bool needs_warp = 0;

                    if (warped_actor == first_actor)
                    {
                        first_distance = actor_position(first_actor);
                        subtract(&first_distance, self->warp_position);

                        if (!(vector_length(&first_distance) < 30.0f))
                        {
                            needs_warp = 1;
                        }
                    }
                    else if (warped_actor == second_actor)
                    {
                        first_distance = actor_position(second_actor);
                        subtract(&first_distance, self->warp_position);

                        if (!(vector_length(&first_distance) < 30.0f))
                        {
                            needs_warp = 1;
                        }
                    }

                    if (!needs_warp)
                    {
                        self->warp_step = 0;
                        self->state = 0;
                    }
                    else
                    {
                        set_model_render_mode(self->actor, 2);
                        self->warp_step++;
                    }
                }
            }
        }
        else if (warp_step == 1)
        {
            faded_color = self->actor->color_factor;
            faded_color.w -= 0.05f * frame_scale();

            if (faded_color.w < 0.0f)
            {
                faded_color.w = 0.0f;
                self->actor->position = self->warp_position;
                self->warp_step++;
            }

            set_model_color_factor(self->actor, &faded_color, 1);
        }
        else
        {
            restored_color = self->actor->color_factor;
            restored_color.w += 0.05f * frame_scale();

            if (!(restored_color.w < 1.0f))
            {
                restored_color.w = 1.0f;
            }

            set_model_color_factor(self->actor, &restored_color, 1);

            if (!(restored_color.w < 1.0f))
            {
                self->warp_step = 0;
                self->state = 0;
                set_model_render_mode(self->actor, 0);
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
            set_tutorial_state(self, 2);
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
        float time_left = self->wait_seconds - g_frame_seconds;
        self->wait_seconds = time_left;

        if (time_left < 0.0f)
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
            set_tutorial_state(self, 2);
        }

        return;
    case 0xB:
        if (g_battle->status->phase >= 7)
        {
            self->titles_fade_out = 1;
            self->state = 0;
        }

        return;
    case 0xC:
        if (is_pressed(settings->confirm_buttons))
        {
            settings->unk22 = 0;
            play_menu_sound(1);
            self->state = 0;
        }

        if (is_pressed(settings->alternate_buttons))
        {
            settings->unk22 = 1;
            play_menu_sound(1);
            self->state = 0;
        }

        return;
    default:
        break;
    }
}

// TODO: The callers in the other units still use this name for the tutorial.
struct Battle3D9D20Object5 : public BattleTutorial
{
};

/**
 * @brief Tell the player in the tutorial, for about a second, whether the skill was started by cancelling another action.
 * @param self Tutorial.
 * @param is_cancel Nonzero for a cancelled action, 0 for a skill started without one.
 */
void show_tutorial_action_message(Battle3D9D20Object5* self, s32 is_cancel)
{
    if (self->shows_action_messages != 0)
    {
        if (self->message_container == 0)
        {
            self->message_container = new (370, D_3EA970) LibContainer(9, 0.0f, 0.0f, 0.0f);
            lib_queue_display_object(g_field_runtime, self->message_container);
        }

        if (self->message == 0)
        {
            self->message = new (375, D_3EA970) LibTextWidget(self->resource_slot, is_cancel != 0 ? 0xB : 10, 1, 32.0f, 307.0f, 280.0f, 24.0f);
            self->message_alpha = 128.0f;
            self->message_seconds = 1.0f;
            set_alpha(self->message, self->message_alpha);
            lib_container_attach_widget(self->message_container, self->message);
        }
        else
        {
            lib_text_set_resource(self->message, self->resource_slot, is_cancel != 0 ? 0xB : 10, 0);
            self->message_alpha = 128.0f;
            self->message_seconds = 1.0f;
        }

        play_menu_sound(is_cancel != 0 ? 4 : 3);
    }
}

/**
 * @brief Change what the tutorial waits for and show the matching help text.
 * @param self Tutorial.
 * @param new_state New state, or -1 to only fade the help out.
 */
void set_tutorial_state(BattleTutorial* self, s32 new_state)
{
    s32 state_id = (s16)new_state;
    s32 help_text = 1;

    switch (state_id)
    {
    case -1:
        self->help_fades_out = 1;
        return;
    case 1:
        help_text = 1;
        break;
    case 2:
        help_text = 2;
        break;
    case 4:
        help_text = 0;
        break;
    case 0xD:
    case 5:
        help_text = 0;
        break;
    case 6:
        help_text = 3;
        break;
    case 7:
        help_text = 4;
        break;
    case 8:
        help_text = 5;
        break;
    case 9:
        help_text = 0;
        break;
    case 10:
        help_text = 7;
        break;
    case 0xB:
        help_text = 0;
        break;
    case 0xC:
        help_text = 6;
        break;
    }

    if (help_text == 0)
    {
        if (self->help != 0)
        {
            self->help_fades_out = 1;
        }
    }
    else
    {
        LibTextWidget* shown_help = self->help;

        if (shown_help == 0)
        {
            self->help = new (352, D_3EA970) LibTextWidget(self->resource_slot, help_text, 1, 330.0f, 310.0f, 280.0f, 24.0f);
            self->help_alpha = 0.0f;
            set_alpha(self->help, self->help_alpha);
            self->help_fades_out = 0;
            lib_container_attach_widget(self->help_container, self->help);
        }
        else
        {
            lib_text_set_resource(shown_help, self->resource_slot, help_text, 0);
        }
    }

    self->state = new_state;
}

/**
 * @brief Show an instruction at the top of the screen, fading over from the one before.
 * @param self Tutorial.
 * @param text_id Text to show.
 */
void show_tutorial_title(BattleTutorial* self, s32 text_id)
{
    if (self->help_container == 0)
    {
        self->help_container = new (272, D_3EA970) LibContainer(9, 0.0f, 0.0f, 0.0f);
        lib_queue_display_object(g_field_runtime, self->help_container);
    }

    if (self->titles[0] == 0)
    {
        self->title_y = 64.0f;
        self->titles[0] = new (278, D_3EA970) SkillStatusText(32.0f, self->title_y, self->resource_slot, text_id);
        self->titles[1] = new (279, D_3EA970) SkillStatusText(32.0f, self->title_y, self->resource_slot, text_id);
        lib_container_attach_widget(self->help_container, self->titles[0]);
        lib_container_attach_widget(self->help_container, self->titles[1]);
        self->title_alphas[0] = 0.0f;
        self->title_alphas[1] = 0.0f;
        self->title_index = 0;
    }
    else
    {
        self->title_index ^= 1;
        func_00496730(self->help_container, self->titles[0]);
        func_00496730(self->help_container, self->titles[1]);
        lib_container_attach_widget(self->help_container, self->titles[self->title_index ^ 1]);
        lib_container_attach_widget(self->help_container, self->titles[self->title_index]);
        lib_text_set_resource(self->titles[self->title_index], self->resource_slot, text_id, 0);
    }

    self->titles_fade_out = 0;
}

/** @brief Load the tutorial's texts once they are read, run the lesson's script and fade what it shows. */
void BattleTutorial::update()
{
    BattleStatus* status;
    void* resource = (void*)g_battle->tutorial_resource;

    if (resource != 0)
    {
        resource_buffer = (s32)resident_allocate_decode_buffer(g_resident_resource_decoder, (ResidentResourceHeader*)resource, 0, 1);
        resident_decode_resource_block(g_resident_resource_decoder, (ResidentResourceHeader*)resource, (void*)((resource_buffer + 0x7F) & ~0x7F), 0);
        operator delete[](resource);
        g_battle->tutorial_resource = 0;
        resource_slot = func_00460B50(g_field_runtime, (void*)(((resource_buffer + 0x7F) & ~0x7F)));
    }

    if (awaited_action == 10 && ((status = g_battle->status, status->unk07_bits.is_menu_list_open != 0) || status->unk08_bits.is_skill_panel_open != 0))
    {
        awaited_action = 0;
    }

    if (awaited_action == 0xB)
    {
        BattleMenuControl* menu = g_battle->app->menu;

        if (menu != 0)
        {
            BattleStatus* menu_status = g_battle->status;

            if (menu_status->unk07_bits.is_menu_list_open == 0 && menu_status->unk08_bits.is_skill_panel_open == 0 && menu->step == 0)
            {
                awaited_action = 0;
            }
        }
    }

    if (resource_slot != 0)
    {
        update_tutorial_fades(this);

        if (state != 0)
        {
            update_tutorial_state(this);
            return;
        }

        switch (lesson)
        {
        case 1:
            switch (step)
            {
            case 0:
                if (g_battle->status->phase >= 4)
                {
                    g_battle->status->unk08_bits.are_enemies_undefeatable = 1;
                    g_battle->status->unk08_bits.are_members_undefeatable = 1;
                    g_battle->disabled_menu_commands = 0x3F;
                    flags = 0x3FF;
                    script = D_3DE5A0;
                    g_battle->status->controlled_member = 0;
                    step++;
                }

                break;
            case 1:
                run_tutorial_script(this);
                break;
            }

            return;
        case 2:
            switch (step)
            {
            case 0:
                if (g_battle->status->phase >= 4)
                {
                    g_battle->status->unk08_bits.are_enemies_undefeatable = 1;
                    g_battle->status->unk08_bits.are_members_undefeatable = 1;
                    g_battle->disabled_menu_commands = 0x3F;
                    flags = 0x3FF;
                    script = D_3DE7C0;
                    g_battle->status->controlled_member = 0;
                    step++;
                    return;
                }

                break;
            case 1:
                run_tutorial_script(this);
                return;
            }

            break;
        case 3:
            switch (step)
            {
            case 0:
                if (g_battle->status->phase >= 4)
                {
                    g_battle->status->unk08_bits.are_enemies_undefeatable = 1;
                    g_battle->status->unk08_bits.are_members_undefeatable = 1;
                    g_battle->disabled_menu_commands = 0x3F;
                    flags = 0x3FF;
                    script = D_3DEA00;
                    g_battle->status->controlled_member = 0;
                    step++;
                    return;
                }

                break;
            case 1:
                run_tutorial_script(this);
                return;
            }

            break;
        case 4:
            switch (step)
            {
            case 0:
                if (g_battle->status->phase >= 4)
                {
                    g_battle->status->unk08_bits.are_enemies_undefeatable = 1;
                    g_battle->status->unk08_bits.are_members_undefeatable = 1;
                    g_battle->disabled_menu_commands = 0x3F;
                    flags = 0x3FF;
                    script = D_3DEB50;
                    g_battle->status->controlled_member = 0;
                    step++;
                    return;
                }

                break;
            case 1:
                run_tutorial_script(this);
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
template <class T> static inline void destroy_member(T*& object)
{
    T* target = object;

    if (target != 0)
    {
        target->destroy();
        object = 0;
    }
}

/**
 * @brief Free the tutorial's texts and destroy its widgets and marker.
 * @param self Tutorial.
 */
void release_tutorial(BattleTutorial* self)
{
    operator delete[]((void*)self->resource_buffer);
    self->resource_buffer = 0;
    destroy_member(self->help_container);
    destroy_member(self->unused_container);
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
void BattleTutorial::destroy()
{
    release_tutorial(this);
    delete this;
}

/** @brief Release the tutorial's resources. */
BattleTutorial::~BattleTutorial()
{
    release_tutorial(this);
}

/** @brief Start the lesson chosen by the battle setup, without texts or widgets, and register for updates. */
BattleTutorial::BattleTutorial()
{
    lesson = g_battle->status->tutorial_id;
    step = 0;
    actor = 0;
    help_container = 0;
    unused_container = 0;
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
    keeps_target_camera = 0;
    wait_seconds = 0.0f;
    shows_action_messages = 0;
    warp_step = 0;
    g_update_list->append_node(this, -1);
}

/** @brief Turn and bounce the marker while it is shown and not paused. */
void BattleTutorialMarker::update()
{
    if (!(draw_flags & 1))
    {
        if (is_paused == 0 && !(g_battle->status->pause_flags & 8))
        {
            float ticks = g_battle->frame_ticks;
            float new_angle = angle + 0.15f * ticks;
            angle = new_angle;

            if (!(new_angle < 50000.0f))
            {
                angle = 0.0f;
            }

            if (is_rising == 0)
            {
                float lowered_height = height + 1.1f * ticks;
                height = lowered_height;

                if (!(lowered_height < 0.0f))
                {
                    height = 0.0f;
                    is_rising++;
                }
            }
            else
            {
                float raised_height = height - 0.5f * ticks;
                height = raised_height;

                if (raised_height <= -9.5f)
                {
                    height = -9.5f;
                    is_rising = 0;
                }
            }
        }

        build_tutorial_marker(this);
    }
}

/**
 * @brief Add a vertex to a draw buffer.
 * @param buffer Buffer to extend.
 * @param position Position of the vertex.
 * @param normal Normal of the vertex.
 * @param texcoord Packed texture coordinates.
 */
static inline void add_vertex(LibDrawBuffer* buffer, const FieldVec4A& position, const FieldVec4A& normal, u32 texcoord)
{
    *buffer->positions = position;
    buffer->positions++;
    *buffer->normals = normal;
    buffer->normals++;
    *buffer->texcoords++ = texcoord;
}

/**
 * @brief Build the six triangles of the marker at its current height, with a pulsing brightness.
 * @param self Tutorial marker.
 */
void build_tutorial_marker(BattleTutorialMarker* self)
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
            float brightness = 0.8f + 0.2f * func_004E70B0(self->angle);
            s32 index = j + i * 3;
            u32 color = D_3DE550[index];
            FieldVec4A position = D_3DE430[index];
            position.y += self->height;
            add_vertex(buffer, position, *(const FieldVec4A*)0x51DE50, 0);
            *buffer->colors++ = scale_rgb(color, brightness);
            buffer->vertex_count++;
        }
    }

    lib_draw_buffer_end(buffer, 1, 100.0f, 0);
    self->sets_alpha_bit = 1;
    self->header_dirty = 1;
    self->invalidate();
}

/** @brief Destroy the marker and its draw buffer. */
BattleTutorialMarker::~BattleTutorialMarker()
{
}

#pragma push
#pragma optimization_level 4
/** @brief Destroy the text. */
SkillStatusText::~SkillStatusText()
{
}
#pragma pop

/**
 * @brief Disc power-off callback: wake the power-off thread.
 * @param argument Power-off thread.
 */
void wake_power_off_thread(void* argument)
{
    resident_thread_wakeup(argument);
}

/** @brief Draw in bucket 9. */
void BattleTutorialMarker::set_default_draw_bucket()
{
    draw_bucket = 9;
}
