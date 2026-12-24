#include "include_asm.h"
#include "overlays/1070-00/text_00305890.h"
#include "overlays/lib/save_data.h"
#include "overlays/lib/memory_card.h"
#include "overlays/1067-00/save_data.h"
#include "overlays/1067-00/buffer_slots.h"
#include "overlays/1067-00/menu_runtime.h"
#include "overlays/lib/battle_setup.h"
#include "overlays/lib/system_settings.h"
#include "main/utility.h"
#include "main/entry_table.h"
#include "main/system.h"
#include "main/release_queue.h"
#include "main/resident_data.h"
#include "main/input.h"
#include "overlays/1067-00/field_duration.h"
#include "overlays/1067-00/field_loader_storage.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "sdk/main/libc_guess_0013C948.h"
#include "sdk/main/libc_0013C6D0.h"
#include "sdk/main/libc_0013CA60.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/1067-00/credits.h"
#include "overlays/1067-00/battle_start.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/1067-00/menu_camera.h"
#include "overlays/1067-00/paired_actors.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/1067-00/script_sound_commands.h"
#include "main/dma_queue.h"
#include "overlays/lib/label_widgets.h"
#include "overlays/lib/panel.h"
#include "overlays/lib/renderer.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "overlays/lib/transitions.h"
#include "sdk/main/libkernl_00121940.h"
#include "sdk/main/libc_guess_00137290.h"
#include "overlays/lib/camera.h"
#include "overlays/lib/render_buffer.h"
#include "main/archive.h"
#include "main/resource_queue.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/1070-00/text_00315E30.h"
#include "overlays/1067-00/window_model.h"
#include "overlays/1067-00/object_slots.h"
#include "overlays/lib/object_registry.h"
#include "main/decode.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/1067-00/workshop.h"
#include "overlays/1067-00/event_actor.h"
#include "overlays/1067-00/field_script.h"
#include "overlays/1067-00/shop.h"
#include "overlays/lib/item_allocation.h"
#include "overlays/lib/code_widgets.h"
#include "overlays/lib/game_state.h"
#include "overlays/1067-00/status_window.h"

/** @brief Destroy the object. */
FieldCreditsScene::~FieldCreditsScene()
{
}

s32 func_003106C0(void* object)
{
    return 9;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/credits", func_003106D0);

void func_003108C0(void* object)
{
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/credits", func_003108D0);

/** @brief Detach this object, destroy its model and delete this object. */
void FieldImageQuad::release()
{
    lib_object_detach_owner(this);

    if (model != 0)
    {
        lib_object_detach_owner(this);
        model->destroy();
    }

    model = 0;
    delete this;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/credits", func_003109B0);

/** @brief Destroy the model. */
FieldImageQuad::~FieldImageQuad()
{
    if (model != 0)
    {
        model->destroy();
    }
}

/** @brief Scroll the lines up, dropping each one that leaves the top, and move the models with them. */
void FieldCredits::scroll()
{
    s32 i;

    for (i = 0; i < FIELD_CREDITS_LINE_COUNT; i++)
    {
        if (!(line_y[i] < -32.0f) && lines[i] != 0)
        {
            line_y[i] -= speed * g_frame_seconds;

            if (line_y[i] < -32.0f)
            {
                lines[i]->destroy();
                lines[i] = 0;
                line_y[i] = -100.0f;
            }
            else
            {
                lines[i]->set_position(lines[i]->rect.x, line_y[i]);
            }
        }
    }

    for (s32 j = 0; j < FIELD_CREDITS_MODEL_COUNT; j++)
    {
        if (!(model_y[j] < -900.0f) && models[j] != 0)
        {
            model_y[j] -= 0.93333334f * speed * g_frame_seconds;

            if (model_y[j] < -374.0f)
            {
                lib_object_detach_owner(models[j]);
                models[j]->release();
                models[j] = 0;

                if (area_clips[j] != 0)
                {
                    lib_object_detach_owner(area_clips[j]);
                    area_clips[j]->destroy();
                    area_clips[j] = 0;
                }

                if (screen_clips[j] != 0)
                {
                    lib_object_detach_owner(screen_clips[j]);
                    screen_clips[j]->destroy();
                    screen_clips[j] = 0;
                }

                model_y[j] = -1000.0f;
            }
            else
            {
                FieldVec4A position = *reinterpret_cast<FieldVec4A*>(&models[j]->model->translation);
                position.y = model_y[j];
                models[j]->model->set_translation_vector(reinterpret_cast<LibVector4*>(&position));
            }
        }
    }
}

/** @brief Step each line's fade in, hold and fade out. */
void FieldCredits::fade_lines()
{
    s32 i;

    for (i = 0; i < FIELD_CREDITS_LINE_COUNT; i++)
    {
        FieldCreditsLineFade* fade = &fades[i];

        if (fade->step != 0 && lines[i] != 0)
        {
            fade->time -= g_frame_seconds;

            switch (fade->step)
            {
            case 1:
                fade->alpha += 128.0f / fade->duration * g_frame_seconds;

                if (fade->alpha >= 128.0f)
                {
                    fade->alpha = 128.0f;
                    fade->step++;
                }

                lines[i]->set_position(fade->x, fade->y + fade->drift * (128.0f - fade->alpha));
                lines[i]->set_alpha(fade->alpha);
                break;
            case 2:
                if (fade->time <= fade->duration / 1.5f)
                {
                    fade->step++;
                }

                break;

            case 3:
                fade->alpha -= 192.0f / fade->duration * g_frame_seconds;

                if (fade->alpha <= 0.0f)
                {
                    fade->alpha = 0.0f;
                    fade->step = 0;
                    lines[i]->destroy();
                    lines[i] = 0;
                }
                else
                {
                    lines[i]->set_position(fade->x + 1.5f * (fade->drift * (128.0f - fade->alpha)), fade->y);
                    lines[i]->set_alpha(fade->alpha);
                }

                break;

            }
        }
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/credits", func_003115A0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/credits", func_00311CF0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/credits", func_00312190);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/credits", func_003130A0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/credits", func_00313B90);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/credits", func_00314010);

/** Rectangle of one credits model in the credits texture. */
struct FieldCreditsModel
{
    float x;
    float y;
    float width;
    float height;
};

extern const FieldCreditsModel g_credits_models[];

void add_line_row(FieldCredits* object, s32 count, const s32* keys);

/** Commands of the credits script, each followed by its operands. */
enum
{
    CREDITS_NOP = 0,
    CREDITS_END,
    CREDITS_NAME_ROW,
    CREDITS_BREAK,
    CREDITS_WAIT,
    CREDITS_NAME_WORD,
    CREDITS_NAME,
    CREDITS_NAME_WORD_SHIFTED,
    CREDITS_SCALE,
    CREDITS_SCROLL,
    CREDITS_OP_10,
    CREDITS_LINE,
    CREDITS_GAP,
    CREDITS_HEADING_SMALL,
    CREDITS_TITLE,
    CREDITS_HEADING,
    CREDITS_ROW_1,
    CREDITS_ROW_2,
    CREDITS_ROW_3,
    CREDITS_SMALL_LINE,
    CREDITS_HEADING_SMALL_WORD,
    CREDITS_TITLE_WORD,
    CREDITS_HEADING_WORD,
    CREDITS_MODEL,
    CREDITS_MOVIE_WAIT,
    CREDITS_MUSIC_HEADING_SMALL
};

// TODO: the file this function came from was built with other compiler settings than the rest of this unit.
#pragma push
#pragma optimization_level 4
/**
 * @brief Run the credits script until it waits or ends.
 * @return True once the script has ended.
 */
bool FieldCredits::run_script()
{
    if (wait > 0.0f && (wait -= g_frame_seconds) > 0.0f)
    {
        return 0;
    }

    bool ended = false;
    bool running = true;
    s32 column = 0;
    s32 count;
    s32 keys[5];

    do
    {
        switch ((s32)*script++)
        {
        case CREDITS_WAIT:
            running = 0;
            wait += *script++;
            break;
        case CREDITS_MOVIE_WAIT:
            if (!music_version)
            {
                running = 0;
                wait += *script++;
            }
            else
            {
                script++;
            }

            break;
        case CREDITS_NAME_ROW:
        {
            count = 0;
            wait += pause_rate * *script++;
            const float* scan = script;

            for (;;)
            {
                s32 op = *scan++;

                if (op == CREDITS_BREAK)
                {
                    break;
                }

                switch (op)
                {
                case CREDITS_NAME_WORD:
                case CREDITS_NAME:
                case CREDITS_NAME_WORD_SHIFTED:
                    scan++;
                    count++;
                    break;
                case CREDITS_SCALE:
                    scan++;
                    break;
                }
            }

            column = 0;
            break;
        }
        case CREDITS_NAME_WORD:
            add_name(*script++, column, count, 0.5f + wait, 1);
            column++;
            break;
        case CREDITS_NAME:
            add_name(*script++, column, count, 0.5f + wait, 0);
            column++;
            break;
        case CREDITS_NAME_WORD_SHIFTED:
            add_name(*script++, column, count, 0.5f + wait, 2);
            column++;
            break;
        case CREDITS_SCROLL:
            speed = zoom * scroll_rate;
            break;
        case CREDITS_LINE:
            add_raised_line(*script++, 0);
            running = 0;
            wait += 40.0f * zoom / speed;
            break;
        case CREDITS_SMALL_LINE:
            add_raised_line(*script++, 1);
            wait += 40.0f * (0.8f * zoom) / speed;
            running = 0;
            break;
        case CREDITS_GAP:
            running = 0;
            wait += 40.0f * *script++ / speed;
            break;
        case CREDITS_HEADING_SMALL:
            add_heading(*script++, 1, 0);
            running = 0;
            wait += 40.0f * zoom / speed;
            break;
        case CREDITS_MUSIC_HEADING_SMALL:
            if (music_version == 1)
            {
                add_heading(*script++, 1, 0);
                running = 0;
                wait += 40.0f * zoom / speed;
            }
            else
            {
                script++;
            }

            break;
        case CREDITS_HEADING_SMALL_WORD:
            add_heading(*script++, 1, 1);
            running = 0;
            wait += 40.0f * zoom / speed;
            break;
        case CREDITS_TITLE:
            add_title(*script++, 0);
            running = 0;
            wait += 34.0f * (2.0f * zoom) / speed;
            break;
        case CREDITS_TITLE_WORD:
            add_title(*script++, 1);
            running = 0;
            wait += 34.0f * (2.0f * zoom) / speed;
            break;
        case CREDITS_HEADING:
            add_heading(*script++, 0, 0);
            running = 0;
            wait += 40.0f * zoom / speed;
            break;
        case CREDITS_HEADING_WORD:
            add_heading(*script++, 0, 1);
            running = 0;
            wait += 40.0f * zoom / speed;
            break;
        case CREDITS_ROW_1:
            keys[0] = *script++;
            add_line_row(this, 1, keys);
            running = 0;
            wait += 36.0f * zoom / speed;
            break;
        case CREDITS_ROW_2:
            keys[0] = *script++;
            keys[1] = *script++;
            add_line_row(this, 2, keys);
            running = 0;
            wait += 36.0f * zoom / speed;
            break;
        case CREDITS_ROW_3:
            keys[0] = *script++;
            keys[1] = *script++;
            keys[2] = *script++;
            add_line_row(this, 3, keys);
            running = 0;
            wait += 36.0f * zoom / speed;
            break;
        case CREDITS_MODEL:
        {
            s32 model = *script++;
            float scale = *script++;
            wait += 1.2f * (1.0714285f * zoom) * (8.0f + scale * g_credits_models[model].height) /
                               speed;
            add_credits_model(model, scale);
            running = 0;
            break;
        }
        case CREDITS_SCALE:
            zoom = base_scale * *script++;
            break;
        case CREDITS_BREAK:
            running = 0;
            break;
        case CREDITS_END:
            ended = 1;
            running = 0;
            break;
        case CREDITS_NOP:
        case CREDITS_OP_10:
            break;
        }
    } while (running);

    return ended;
}
#pragma pop

// TODO: the file this function came from was built with other compiler settings than the rest of this unit.
#pragma push
#pragma optimization_level 4
/**
 * @brief Measure a credits script: sum its pauses, fixed gaps and model heights, then work out the scroll rate.
 * @param command Script of float words, each command followed by its operands.
 * @param duration Time the scroll should take.
 * @return Scroll rate.
 */
float FieldCredits::measure_script(const float* command, float duration)
{
    float pause = 0.0f;
    float wait = 0.0f;
    float height = 0.0f;
    bool running = true;

    do
    {
        s32 op = *command;
        command++;

        switch (op)
        {
        case CREDITS_WAIT:
            wait += *command++;
            break;
        case CREDITS_MOVIE_WAIT:
            if (!music_version)
            {
                wait += *command++;
            }
            else
            {
                command++;
            }

            break;
        case CREDITS_NAME_ROW:
            pause += *command++;
            break;
        case CREDITS_NAME_WORD:
        case CREDITS_NAME:
        case CREDITS_NAME_WORD_SHIFTED:
            command++;
            break;
        case CREDITS_GAP:
            height += 40.0f * *command++;
            break;
        case CREDITS_HEADING_SMALL:
        case CREDITS_HEADING_SMALL_WORD:
            command++;
            height += 40.0f;
            break;
        case CREDITS_TITLE:
        case CREDITS_TITLE_WORD:
            command++;
            height += 68.0f;
            break;
        case CREDITS_MUSIC_HEADING_SMALL:
            if (music_version == 1)
            {
                height += 40.0f;
            }

            command++;
            break;
        case CREDITS_HEADING:
        case CREDITS_HEADING_WORD:
            command++;
            height += 40.0f;
            break;
        case CREDITS_LINE:
            command++;
            height += 40.0f;
            break;
        case CREDITS_SMALL_LINE:
            command++;
            height += 0.8f * 36.0f;
            break;
        case CREDITS_ROW_2:
            command += 2;
            height += 36.0f;
            break;
        case CREDITS_ROW_3:
            command += 3;
            height += 36.0f;
            break;
        case CREDITS_MODEL:
        {
            s32 model = (s32)command[0];
            float scale = command[1];
            command += 2;
            height += 1.2857143f * (8.0f + scale * g_credits_models[model].height);
            break;
        }
        case CREDITS_SCALE:
            command++;
            break;
        case CREDITS_END:
            running = false;
            break;
        case CREDITS_NOP:
        case CREDITS_BREAK:
        case CREDITS_SCROLL:
        case CREDITS_OP_10:
        case CREDITS_ROW_1:
            break;
        }
    } while (running);

    float remaining = duration - wait;
    float total = 840.0f + height;
    float rate = remaining / (pause + 0.0176f * total);

    scroll_rate = total / (remaining - rate * pause);
    return rate;
}
#pragma pop

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/credits", func_003156E0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/credits", func_00315E30);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/credits", func_003160A0);
