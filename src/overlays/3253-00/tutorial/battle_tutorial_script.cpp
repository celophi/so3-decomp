#include "overlays/3253-00/tutorial/battle_tutorial_script.h"
#include "align.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3253-00/characters/battle_field.h"
#include "overlays/3253-00/characters/character_damage.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/character_status.h"
#include "overlays/3253-00/interface/camera_motion.h"
#include "overlays/3454-00/battle_stage.h"
#include "overlays/lib/camera_context.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/lib/panel.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/render_buffer.h"
#include "overlays/lib/vector.h"

class BattleActor;
struct ResidentResourceHeader;

class BattleEnemyActor;

class Battle2A0720Object4;

extern s32 D_1B665C;
extern FieldVec4A D_3DE430[];
extern s32 D_3DE550[];
extern float D_3DE5A0[];
extern float D_3DE7C0[];
extern float D_3DEA00[];
extern float D_3DEB50[];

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
 * @param x X on the screen.
 * @param y Y on the screen.
 * @param angle Angle in radians.
 */
void BattleTutorial::show_tutorial_marker(float x, float y, float angle)
{
    FieldVec4A axis;
    LibVector4 orientation;

    if (this->marker == 0)
    {
        this->marker = new (966, g_battletutorial_cpp_name) BattleTutorialMarker;
        BattleTutorialMarker* marker = this->marker;

        if (marker->set_resource(&marker->buffer))
        {
            marker->display_manager = (LibDisplayManager*)D_1B665C;

            if (marker->buffer.allocate_storage(2, 0xC00, 2, 8))
            {
                marker->build_tutorial_marker();
                marker->unk798_2 = 1;
                marker->header_dirty = 1;
            }
        }

        ((LibUpdateList*)g_renderer)->append_node(this->marker, -1);
        marker_alpha = 0.0f;
        marker_fades_out = 0;
    }

    this->marker->set_translation(x, y, 0.0f);
    axis.x = 0.0f;
    axis.y = 0.0f;
    axis.z = 1.0f;
    axis.w = angle;
    lib_quaternion_from_axis_angle((FieldVec4B*)&orientation, (const LibVector4*)&axis);
    this->marker->set_orientation(&orientation);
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
    ((BattleEnemyActor*)actor)->start_path_to_destination();
    battle_actor_set_state((Battle2A0720Object4*)actor, 1);
    actor->next_state = 0;
    actor->snaps_to_standing = 1;
}

/**
 * @brief Run the lesson's script until a command has to wait for something.
 */
void BattleTutorial::run_tutorial_script()
{
    LibSystemSettings* settings = (LibSystemSettings*)resident_find_entry(resident_get_entry_table(resident_get_system()), RESIDENT_ENTRY_SYSTEM_SETTINGS);

    while (is_idle())
    {
        switch ((s32)*script)
        {
        case 0:
            return;
        case 1:
            script++;
            set_tutorial_state(-1);
            state = 3;
            BattleState* game = g_battle;
            game->unk2c_bits.is_tutorial_finished = 1;
            titles_fade_out = 1;
            marker_fades_out = 1;
            break;
        case 2:
            script++;
            set_tutorial_state((s16)next());
            break;
        case 3:
            script++;
            show_tutorial_title((s32)next());
            break;
        case 4:
            script++;
            show_tutorial_title((s32)next());
            set_tutorial_state(1);
            break;
        case 5:
        {
            script++;
            float x = next();
            float y = next();
            show_tutorial_marker(x, y, 0.017453292f * next());
            break;
        }
        case 6:
            script++;
            clear_flags(0x1);
            break;
        case 7:
            script++;
            set_flags(0x1);
            break;
        case 8:
            script++;
            awaited_action = (s32)next();
            break;
        case 9:
        {
            script++;
            warp_position = (g_battle->app->characters->actors)[(s32)next()]->position;
            BattleStageHolder* stage = g_battle->app->stage_holder;
            float height;

            if (stage != 0 && stage->stage != 0 && stage->stage->sample_ground_height(&warp_position, (float*)&height))
            {
                warp_position.y = height;
            }

            break;
        }
        case 10:
        {
            script++;
            BattleActor* actor = (g_battle->app->characters->actors)[(s32)next()];
            this->actor = actor;
            place_actor(actor, warp_position);
            break;
        }
        case 11:
            script++;
            marker_fades_out = 1;
            break;
        case 12:
            script++;
            clear_flags(0x80);
            break;
        case 13:
            script++;
            set_flags(0x80);
            break;
        case 14:
        {
            script++;
            BattleActor* actor = (g_battle->app->characters->actors)[(s32)next()];
            FieldVec4A direction;
            ((FieldVec4B*)&actor->rotation)->lib_quaternion_inverse_z_direction(&direction);

            if (!(direction.x <= 0.0f) || direction.z < -0.5f || !(direction.z <= 0.5f))
            {
                FieldVec4A position;
                position.x = warp_position.x - 2.0f;
                position.y = warp_position.y;
                position.z = warp_position.z;
                position.w = 1.0f;
                place_actor(actor, position);
            }

            break;
        }
        case 15:
            script++;

            if (next() > 0.0f)
            {
                settings->unk25_bit1 = 1;
            }
            else
            {
                settings->unk25_bit1 = 0;
            }

            break;
        case 16:
            repeat_start = script++;
            break;
        case 17:
            script++;
            clear_flags(0x40);
            break;
        case 18:
            script++;
            set_flags(0x40);
            break;
        case 19:
            script++;
            clear_flags(0x20);
            break;
        case 20:
            script++;
            set_flags(0x20);
            break;
        case 21:
            script++;

            if (next() > 0.0f)
            {
                settings->unk24_bit6 = 1;
            }
            else
            {
                settings->unk24_bit6 = 0;
            }

            break;
        case 22:
            script++;
            (g_battle->app->camera)->set_camera_mode(3, 0);
            keeps_target_camera = 1;
            break;
        case 23:
            script++;
            clear_flags(0x200);
            break;
        case 24:
            script++;
            set_flags(0x200);
            break;
        case 25:
            script++;
            wait_seconds = next();
            set_tutorial_state(9);
            break;
        case 26:
            script++;
            clear_flags(0x2);
            clear_flags(0x4);
            break;
        case 27:
            script++;
            set_flags(0x2);
            set_flags(0x4);
            break;
        case 28:
            script++;
            clear_flags(0x8);
            break;
        case 29:
            script++;
            set_flags(0x8);
            break;
        case 30:
            script++;
            shows_action_messages = 1;
            break;
        case 31:
            script++;
            shows_action_messages = 0;
            break;
        case 32:
            script++;
            g_battle->status->unk08_bits.are_enemies_undefeatable = 0;
            break;
        case 33:
            script++;
            clear_flags(0x10);
            break;
        case 34:
            script++;
            set_flags(0x10);
            break;
        case 35:
            script++;
            g_battle->disabled_menu_commands = 0x2F;
            break;
        case 36:
            script++;
            g_battle->disabled_menu_commands = 0x3F;
            break;
        case 37:
            script++;
            g_battle->disabled_menu_commands = 0x37;
            break;
        case 38:
            script++;
            g_battle->disabled_menu_commands = 0x3D;
            break;
        case 39:
            script++;
            g_battle->disabled_menu_commands = 0x3E;
            break;
        case 40:
            script++;
            g_battle->app->party_equipment[0]->battle_strategy = 5;
            g_battle->app->party_equipment[1]->battle_strategy = 5;
            break;
        case 41:
            script++;
            g_battle->disabled_menu_commands = 0x1F;
            break;
        case 42:
            script++;
            (g_battle->app->characters->actors[0])->poison_actor(0);
            break;
        case 43:
        {
            script++;
            BattleActor* actor = g_battle->app->characters->actors[0];
            lose_hp(actor, -1000, 1);
            actor->cure_poison(0);
            actor->cure_paralysis(0);
            actor->end_stun(0);
            break;
        }
        case 44:
            script++;
            (g_battle->app->characters->actors[0])->paralyze_actor(0);
            break;
        case 45:
            script++;
            (g_battle->app->characters->actors[0])->stun_actor(0, 0);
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
 */
void BattleTutorial::update_tutorial_fades()
{
    float goal_y;
    float title_rate;
    float help_rate;
    float marker_rate;

    if (titles[0] != 0 && titles[1] != 0)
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

        float title_y = this->title_y;

        if (title_y < goal_y)
        {
            float lowered_y = title_y + 12.0f * g_frame_ticks;
            this->title_y = lowered_y;
            this->title_y = ee_min(lowered_y, goal_y);
        }
        else if (!(title_y <= goal_y))
        {
            this->title_y -= 12.0f * g_frame_ticks;
            this->title_y = ee_max(this->title_y, goal_y);
        }

        titles[0]->set_position(32.0f, this->title_y);
        titles[1]->set_position(32.0f, this->title_y);
    }

    if (titles[title_index] != 0)
    {
        if (titles_fade_out != 0)
        {
            title_rate = -256.0f;
        }
        else
        {
            title_rate = 256.0f;
        }

        title_alphas[title_index] += g_frame_seconds * title_rate;

        if (!(title_alphas[title_index] <= 128.0f))
        {
            title_alphas[title_index] = 128.0f;
        }

        if (title_alphas[title_index] < 0.0f)
        {
            title_alphas[title_index] = 0.0f;
        }

        set_alpha(titles[title_index], title_alphas[title_index]);
    }

    if (titles[title_index ^ 1] != 0)
    {
        title_alphas[title_index ^ 1] -= 256.0f * g_frame_seconds;

        if (title_alphas[title_index ^ 1] < 0.0f)
        {
            title_alphas[title_index ^ 1] = 0.0f;
        }

        set_alpha(titles[title_index ^ 1], title_alphas[title_index ^ 1]);
    }

    if (help != 0)
    {
        if (help_fades_out != 0)
        {
            help_rate = -256.0f;
        }
        else
        {
            help_rate = 256.0f;
        }

        float help_alpha = this->help_alpha + g_frame_seconds * help_rate;
        this->help_alpha = help_alpha;

        if (!(help_alpha <= 128.0f))
        {
            this->help_alpha = 128.0f;
        }

        float alpha = this->help_alpha;

        if (alpha < 0.0f)
        {
            help->destroy();
            help = 0;
        }
        else
        {
            set_alpha(help, alpha);
        }
    }

    if (message != 0)
    {
        float time_left = message_seconds;

        if (!(time_left <= 0.0f))
        {
            float lowered_time = time_left - g_frame_seconds;
            message_seconds = lowered_time;

            if (lowered_time < 0.0f)
            {
                message_seconds = 0.0f;
            }
        }
        else
        {
            float message_alpha = this->message_alpha - 256.0f * g_frame_seconds;
            this->message_alpha = message_alpha;

            if (message_alpha < 0.0f)
            {
                message->destroy();
                message = 0;
            }
            else
            {
                set_alpha(message, message_alpha);
            }
        }
    }

    if (this->marker != 0)
    {
        if (marker_fades_out != 0)
        {
            marker_rate = -2.0f;
        }
        else
        {
            marker_rate = 2.0f;
        }

        float new_marker_alpha = marker_alpha + g_frame_seconds * marker_rate;
        marker_alpha = new_marker_alpha;

        if (!(new_marker_alpha <= 1.0f))
        {
            marker_alpha = 1.0f;
        }

        if (marker_alpha < 0.0f)
        {
            this->marker->destroy();
            this->marker = 0;
            return;
        }

        FieldVec4A color(1.0f, 1.0f, 1.0f, marker_alpha);
        FieldVec4A* colour = &color;
        BattleTutorialMarker* marker = this->marker;
        *(FieldVec4A*)&marker->base_color_factor = *colour;
        vu0_multiply_xyzw(&marker->combined_color_factor, &marker->base_color_factor, &marker->color_modulation);
    }
}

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
 */
void BattleTutorial::update_tutorial_state()
{
    FieldVec4A first_distance;
    FieldVec4A faded_color;
    FieldVec4A restored_color;
    LibSystemSettings* settings = (LibSystemSettings*)resident_find_entry(resident_get_entry_table(resident_get_system()), RESIDENT_ENTRY_SYSTEM_SETTINGS);

    switch (state)
    {
    case 1:
        if (is_pressed(settings->confirm_buttons))
        {
            play_menu_sound(1);
            state = 0;
        }

        if (is_pressed(1))
        {
            previous_state = state;
            play_menu_sound(2);
            set_tutorial_state(2);
        }

        return;
    case 2:
        if (is_pressed(settings->confirm_buttons))
        {
            play_menu_sound(1);
            set_tutorial_state(-1);
            state = 3;
            BattleState* game = g_battle;
            game->unk2c_bits.is_tutorial_finished = 1;
            titles_fade_out = 1;
            marker_fades_out = 1;
            return;
        }

        if (is_pressed(settings->cancel_buttons))
        {
            play_menu_sound(2);
            set_tutorial_state(previous_state);
            return;
        }

        return;
    case 3:
        LibTextWidget* first_title = titles[0];

        if (first_title != 0 && title_alphas[0] <= 0.0f)
        {
            first_title->destroy();
            titles[0] = 0;
        }

        LibTextWidget* second_title = titles[1];

        if (second_title != 0 && title_alphas[1] <= 0.0f)
        {
            second_title->destroy();
            titles[1] = 0;
        }

        LibTextWidget* help_text = help;

        if (help_text != 0 && help_alpha <= 0.0f)
        {
            help_text->destroy();
            help = 0;
        }

        LibContainer* container = help_container;

        if (container != 0 && titles[0] == 0 && titles[1] == 0 && help == 0)
        {
            container->destroy();
            help_container = 0;
        }

        BattleTutorialMarker* shown_marker = marker;

        if (shown_marker != 0 && marker_alpha <= 0.0f)
        {
            shown_marker->destroy();
            marker = 0;
        }

        return;
    case 4:
        if (awaited_action == 0)
        {
            state = 0;
        }

        return;
    case 5:
        BattleCharacterManager* characters = g_battle->app->characters;

        if (characters->actors[0]->state == 0 && characters->actors[1]->state == 0)
        {
            state = 0;
        }

        return;
    case 0xD:
        s32 warp_step = this->warp_step;

        if (warp_step == 0)
        {
            BattleCharacterManager* warp_characters = g_battle->app->characters;
            BattleActor* first_actor = warp_characters->actors[0];

            if (first_actor->state == 0)
            {
                BattleActor* second_actor = warp_characters->actors[1];

                if (second_actor->state == 0)
                {
                    BattleActor* warped_actor = actor;
                    bool needs_warp = 0;

                    if (warped_actor == first_actor)
                    {
                        first_distance = actor_position(first_actor);
                        subtract(&first_distance, warp_position);

                        if (!(vector_length(&first_distance) < 30.0f))
                        {
                            needs_warp = 1;
                        }
                    }
                    else if (warped_actor == second_actor)
                    {
                        first_distance = actor_position(second_actor);
                        subtract(&first_distance, warp_position);

                        if (!(vector_length(&first_distance) < 30.0f))
                        {
                            needs_warp = 1;
                        }
                    }

                    if (!needs_warp)
                    {
                        this->warp_step = 0;
                        state = 0;
                    }
                    else
                    {
                        actor->set_model_render_mode(2);
                        this->warp_step++;
                    }
                }
            }
        }
        else if (warp_step == 1)
        {
            faded_color = actor->color_factor;
            faded_color.w -= 0.05f * frame_scale();

            if (faded_color.w < 0.0f)
            {
                faded_color.w = 0.0f;
                actor->position = warp_position;
                this->warp_step++;
            }

            set_model_color_factor(actor, &faded_color, 1);
        }
        else
        {
            restored_color = actor->color_factor;
            restored_color.w += 0.05f * frame_scale();

            if (!(restored_color.w < 1.0f))
            {
                restored_color.w = 1.0f;
            }

            set_model_color_factor(actor, &restored_color, 1);

            if (!(restored_color.w < 1.0f))
            {
                this->warp_step = 0;
                state = 0;
                actor->set_model_render_mode(0);
            }
        }

        return;
    case 6:
        if (is_pressed(settings->confirm_buttons))
        {
            play_menu_sound(1);
            state = 0;
        }

        if (is_pressed(settings->alternate_buttons))
        {
            play_menu_sound(1);
            state = 0;
            script = repeat_start;
        }

        if (is_pressed(1))
        {
            previous_state = state;
            play_menu_sound(2);
            set_tutorial_state(2);
        }

        return;
    case 7:
        if (is_pressed(settings->confirm_buttons))
        {
            settings->unk25_bit1 = 1;
            play_menu_sound(1);
            state = 0;
        }

        if (is_pressed(settings->alternate_buttons))
        {
            settings->unk25_bit1 = 0;
            play_menu_sound(1);
            state = 0;
        }

        return;
    case 8:
        if (is_pressed(settings->confirm_buttons))
        {
            settings->unk24_bit6 = 0;
            play_menu_sound(1);
            state = 0;
        }

        if (is_pressed(settings->alternate_buttons))
        {
            settings->unk24_bit6 = 1;
            play_menu_sound(1);
            state = 0;
        }

        return;
    case 9:
        float time_left = wait_seconds - g_frame_seconds;
        wait_seconds = time_left;

        if (time_left < 0.0f)
        {
            wait_seconds = 0.0f;
            state = 0;
            return;
        }

        break;
    case 10:
        if (is_pressed(settings->alternate_buttons))
        {
            play_menu_sound(1);
            state = 0;
        }

        if (is_pressed(1))
        {
            previous_state = state;
            play_menu_sound(2);
            set_tutorial_state(2);
        }

        return;
    case 0xB:
        if (g_battle->status->phase >= 7)
        {
            titles_fade_out = 1;
            state = 0;
        }

        return;
    case 0xC:
        if (is_pressed(settings->confirm_buttons))
        {
            settings->unk22 = 0;
            play_menu_sound(1);
            state = 0;
        }

        if (is_pressed(settings->alternate_buttons))
        {
            settings->unk22 = 1;
            play_menu_sound(1);
            state = 0;
        }

        return;
    default:
        break;
    }
}

/**
 * @brief Tell the player in the tutorial, for about a second, whether the skill was started by cancelling another action.
 * @param self Tutorial.
 * @param is_cancel Nonzero for a cancelled action, 0 for a skill started without one.
 */
void show_tutorial_action_message(BattleTutorial* self, s32 is_cancel)
{
    if (self->shows_action_messages != 0)
    {
        if (self->message_container == 0)
        {
            self->message_container = new (370, g_battletutorial_cpp_name) LibContainer(9, 0.0f, 0.0f, 0.0f);
            lib_queue_display_object(g_field_runtime, self->message_container);
        }

        if (self->message == 0)
        {
            self->message = new (375, g_battletutorial_cpp_name) LibTextWidget(self->resource_slot, is_cancel != 0 ? 0xB : 10, 1, 32.0f, 307.0f, 280.0f, 24.0f);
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
 * @param new_state New state, or -1 to only fade the help out.
 */
void BattleTutorial::set_tutorial_state(s32 new_state)
{
    s32 state_id = (s16)new_state;
    s32 help_text = 1;

    switch (state_id)
    {
    case -1:
        help_fades_out = 1;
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
        if (help != 0)
        {
            help_fades_out = 1;
        }
    }
    else
    {
        LibTextWidget* shown_help = help;

        if (shown_help == 0)
        {
            help = new (352, g_battletutorial_cpp_name) LibTextWidget(resource_slot, help_text, 1, 330.0f, 310.0f, 280.0f, 24.0f);
            help_alpha = 0.0f;
            set_alpha(help, help_alpha);
            help_fades_out = 0;
            lib_container_attach_widget(help_container, help);
        }
        else
        {
            lib_text_set_resource(shown_help, resource_slot, help_text, 0);
        }
    }

    state = new_state;
}

/**
 * @brief Show an instruction at the top of the screen, fading over from the one before.
 * @param text_id Text to show.
 */
void BattleTutorial::show_tutorial_title(s32 text_id)
{
    if (help_container == 0)
    {
        help_container = new (272, g_battletutorial_cpp_name) LibContainer(9, 0.0f, 0.0f, 0.0f);
        lib_queue_display_object(g_field_runtime, help_container);
    }

    if (titles[0] == 0)
    {
        title_y = 64.0f;
        titles[0] = new (278, g_battletutorial_cpp_name) SkillStatusText(32.0f, title_y, resource_slot, text_id);
        titles[1] = new (279, g_battletutorial_cpp_name) SkillStatusText(32.0f, title_y, resource_slot, text_id);
        lib_container_attach_widget(help_container, titles[0]);
        lib_container_attach_widget(help_container, titles[1]);
        title_alphas[0] = 0.0f;
        title_alphas[1] = 0.0f;
        title_index = 0;
    }
    else
    {
        title_index ^= 1;
        help_container->detach_widget(titles[0]);
        help_container->detach_widget(titles[1]);
        lib_container_attach_widget(help_container, titles[title_index ^ 1]);
        lib_container_attach_widget(help_container, titles[title_index]);
        lib_text_set_resource(titles[title_index], resource_slot, text_id, 0);
    }

    titles_fade_out = 0;
}

/** @brief Load the tutorial's texts once they are read, run the lesson's script and fade what it shows. */
void BattleTutorial::update()
{
    BattleStatus* status;
    void* resource = (void*)g_battle->tutorial_resource;

    if (resource != 0)
    {
        resource_buffer = (s32)resident_allocate_decode_buffer(g_resident_resource_decoder, (ResidentResourceHeader*)resource, 0, 1);
        resident_decode_resource_block(g_resident_resource_decoder, (ResidentResourceHeader*)resource, (void*)align_128(resource_buffer), 0);
        operator delete[](resource);
        g_battle->tutorial_resource = 0;
        resource_slot = lib_load_resource_slot(g_field_runtime, (void*)align_128(resource_buffer));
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
        update_tutorial_fades();

        if (state != 0)
        {
            update_tutorial_state();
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
                run_tutorial_script();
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
                run_tutorial_script();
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
                run_tutorial_script();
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
                run_tutorial_script();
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
 */
void BattleTutorial::release_tutorial()
{
    operator delete[]((void*)resource_buffer);
    resource_buffer = 0;
    destroy_member(help_container);
    destroy_member(unused_container);
    destroy_member(message_container);
    destroy_member(titles[0]);
    destroy_member(titles[1]);
    destroy_member(help);
    destroy_member(message);
    destroy_member(marker);
    s32 slot = resource_slot;

    if (slot != 0)
    {
        lib_release_resource_slot(g_field_runtime, slot);
        resource_slot = 0;
    }
}

/** @brief Release the tutorial's resources and delete the object. */
void BattleTutorial::destroy()
{
    release_tutorial();
    delete this;
}

/** @brief Release the tutorial's resources. */
BattleTutorial::~BattleTutorial()
{
    release_tutorial();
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

        build_tutorial_marker();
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
 */
void BattleTutorialMarker::build_tutorial_marker()
{
    LibDrawBuffer* buffer = &this->buffer;
    lib_draw_buffer_begin(buffer, 4, 1);
    LibDrawSettings settings;
    init_quad_settings(&settings);
    settings.prim |= GS_PRIM_ABE;
    settings.blend_mode = LIB_BLEND_ALPHA;
    settings.lighting = LIB_LIGHTING_NONE;
    settings.double_sided = 1;
    lib_draw_buffer_apply_settings(buffer, &settings);

    for (s32 i = 0; i < 6; i++)
    {
        lib_draw_buffer_begin_primitive(buffer, 3);

        for (s32 j = 0; j < 3; j++)
        {
            float brightness = 0.8f + 0.2f * lib_sine_degree9(angle);
            s32 index = j + i * 3;
            u32 color = D_3DE550[index];
            FieldVec4A position = D_3DE430[index];
            position.y += height;
            add_vertex(buffer, position, *(const FieldVec4A*)0x51DE50, 0);
            *buffer->colors++ = scale_rgb(color, brightness);
            buffer->vertex_count++;
        }
    }

    lib_draw_buffer_end(buffer, 1, 100.0f, 0);
    sets_alpha_bit = 1;
    header_dirty = 1;
    invalidate();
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
    lib_object_detach_owner(argument);
}

/** @brief Draw in bucket 9. */
void BattleTutorialMarker::set_default_draw_bucket()
{
    draw_bucket = 9;
}
