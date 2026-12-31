#include "include_asm.h"
#include "align.h"
#include "overlays/1067-00/credits.h"
#include "overlays/1067-00/DrawSetting.h"
#include "overlays/1067-00/BattleSwitcher.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/1067-00/menu_camera.h"
#include "overlays/1067-00/ChessManager.h"
#include "overlays/1067-00/save_data.h"
#include "overlays/1067-00/FldScenario.h"
#include "overlays/1067-00/script_sound_commands.h"
#include "main/dma_queue.h"
#include "overlays/1067-00/field_runtime.h"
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

// TODO: Lib defines this with an s32 mode, but this call only matches through a u8 prototype: the byte goes in
// without a conversion, so it loads after the buffer.
void lib_draw_buffer_end(LibDrawBuffer* buffer, u8 mode, float distance, s32 flag);

/** Eight bytes of stream data that tell a movie player the movie has ended. */
struct FieldMovieEndMarker
{
    u8 bytes[8];
};

/** The end marker of the credits movie, an MPEG padding packet header. */
extern FieldMovieEndMarker g_credits_movie_end_marker;

extern LibCamera* g_scene_camera;

/** Rectangle of one credits model in the credits texture. */
struct FieldCreditsModel
{
    float x;
    float y;
    float width;
    float height;
};

extern const FieldCreditsModel g_credits_models[];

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

enum
{
    CREDITS_TEXT_TINT = 0x607880,
    CREDITS_SHADOW_TINT = 0x101418
};

static const float CREDITS_SCREEN_WIDTH = 640.0f;

static const float CREDITS_SCREEN_HEIGHT = 448.0f;

/**
 * @brief Set or clear one packed flag in the resident runtime values.
 * @param index Flag index.
 * @param value New flag state; any nonzero value sets it.
 */
static inline void set_runtime_flag(s32 index, u32 value)
{
    FieldRuntimeValues* values = (FieldRuntimeValues*)resident_find_entry(resident_get_entry_table(resident_get_system()), RESIDENT_ENTRY_RUNTIME_VALUES);
    values->flags[index / 8] = (values->flags[index / 8] & ~(1 << (index % 8))) | ((value != 0) << (index % 8));
}

/** Steps of FieldSavePrompt::update. */
enum
{
    SAVE_PROMPT_START_CHECK = 0,
    SAVE_PROMPT_CHECK_CARDS = 1,
    SAVE_PROMPT_ASK = 2,
    SAVE_PROMPT_ANSWER = 3,
    SAVE_PROMPT_RETRY_ANSWER = 4,
    SAVE_PROMPT_ASK_RETRY = 0x7D,
    SAVE_PROMPT_MENU = 0x7E,
    SAVE_PROMPT_END = 0x7F
};

/** Script variables the save prompt shares with its script packets. */
enum
{
    SAVE_PROMPT_VAR_DONE = 0,
    SAVE_PROMPT_VAR_ANSWER = 27,
    SAVE_PROMPT_VAR_RUNNING = 29
};

/** Script flag the menu camera sets when the record-only card menu is cancelled. */
static const s32 SAVE_PROMPT_FLAG_RECORD_CANCELLED = 0x83E;

/** @brief Destroy the object. */
FieldSavePrompt::~FieldSavePrompt()
{
}

/** @brief Run the memory card check, then the script packets chosen by the script's answer variable. */
void FieldSavePrompt::update()
{
    ResidentContext* context = g_field_context_ref->context;
    FieldScript* script = context->script;
    FieldScriptRecord* record;

    switch (step)
    {
    case SAVE_PROMPT_START_CHECK:
        if (card_task == 0)
        {
            card_task = new (0) FieldSaveLoadTask;
        }

        if (card_task != 0 && static_cast<FieldSaveLoadTask*>(card_task)->create_card_objects(0))
        {
            g_update_list->append_node(card_task, -1);
            step = SAVE_PROMPT_CHECK_CARDS;
        }

        break;

    case SAVE_PROMPT_CHECK_CARDS:
        if (static_cast<FieldSaveLoadTask*>(card_task)->is_finished())
        {
            s32 first = static_cast<FieldSaveLoadTask*>(card_task)->get_slot_result(0);
            s32 second = static_cast<FieldSaveLoadTask*>(card_task)->get_slot_result(1);

            if (first > 0 || second > 0)
            {
                step = SAVE_PROMPT_ASK;
            }
            else
            {
                step = SAVE_PROMPT_END;
            }
        }

        break;

    case SAVE_PROMPT_ASK:
        record = script->find_resource_record(0);

        if (record != 0)
        {
            script->select_packet(record->offset, record->packet);
        }

        script->variables[SAVE_PROMPT_VAR_RUNNING] = 1;
        step = SAVE_PROMPT_ANSWER;
        break;
    case SAVE_PROMPT_ANSWER:
        if (script->variables[SAVE_PROMPT_VAR_RUNNING] == 0)
        {
            switch (script->variables[SAVE_PROMPT_VAR_ANSWER])
            {
            case 1:
                set_runtime_flag(SAVE_PROMPT_FLAG_RECORD_CANCELLED, 0);

                if (card_task != 0)
                {
                    lib_object_detach_owner(card_task);
                    card_task->release();
                    card_task = 0;
                }

                open_field_menu(g_field_context_ref->context->menu_camera, FIELD_MENU_CARD,
                                FIELD_MENU_CARD_LOAD | FIELD_MENU_CARD_RECORD_ONLY, 0.0f);
                step = SAVE_PROMPT_MENU;
                break;
            case 2:
                step = SAVE_PROMPT_ASK_RETRY;
                break;
            }
        }

        break;

    case SAVE_PROMPT_RETRY_ANSWER:
        if (script->variables[SAVE_PROMPT_VAR_RUNNING] == 0)
        {
            if (script->variables[SAVE_PROMPT_VAR_ANSWER] == 2)
            {
                step = SAVE_PROMPT_END;
            }
            else
            {
                step = SAVE_PROMPT_ASK;
            }
        }

        break;

    case SAVE_PROMPT_ASK_RETRY:
        record = script->find_resource_record(1);

        if (record != 0)
        {
            script->select_packet(record->offset, record->packet);
        }

        script->variables[SAVE_PROMPT_VAR_RUNNING] = 1;
        step = SAVE_PROMPT_RETRY_ANSWER;
        break;
    case SAVE_PROMPT_MENU:
        if (!context->state_flags.menu_open)
        {
            if (test_script_flag(context->script, SAVE_PROMPT_FLAG_RECORD_CANCELLED))
            {
                step = SAVE_PROMPT_ASK_RETRY;
            }
            else
            {
                step = SAVE_PROMPT_END;
            }
        }

        break;

    case SAVE_PROMPT_END:
        script->variables[SAVE_PROMPT_VAR_DONE] = 1;
        lib_object_detach_owner(this);
        release();
        break;
    }
}

/** @brief Detach and release the card task, then delete this object. */
void FieldSavePrompt::release()
{
    if (card_task != 0)
    {
        lib_object_detach_owner(card_task);
        card_task->release();
        card_task = 0;
    }

    delete this;
}

/** @brief Clear the card task and the step, and script variable 0. */
FieldSavePrompt::FieldSavePrompt()
{
    step = 0;
    card_task = 0;
    g_field_context_ref->context->script->variables[0] = 0;
}

/** @brief Destroy the object. */
FieldCreditsScene::~FieldCreditsScene()
{
}

/**
 * @brief Report this object's default list kind.
 * @return Always 9.
 */
s32 FieldCreditsScene::get_default_list_kind()
{
    return 9;
}

/** @brief Step through the scene switch: hide the field, run the FieldCredits object, then restore the field. */
void FieldCreditsScene::update()
{
    switch (step)
    {
    case 0:
    {
        g_program_running = false;
        FieldDiscNotice* owner = g_field_context_ref->context->disc_notice;
        owner->suppressed = 1;
        owner->hidden = 1;

        if (g_field_context_ref->context->loader->map_window != 0)
        {
            g_field_context_ref->context->loader->map_window->release_texts();
        }

        step++;
        break;
    }
    case 3:
        rebuild_field_display(g_field_context_ref->context, 1, 0x7F000000);
        create_screen_text_drawer(g_field_context_ref->context->loader);
        step++;
        break;
    case 4:
        credits = new (0) FieldCredits(g_display);
        g_update_list->append_node(credits, -1);
        step++;
        break;
    case 5:
        if (!static_cast<FieldCredits*>(credits)->finished)
        {
            return;
        }

        lib_object_detach_owner(credits);
        step++;
        break;
    case 0xD:
        FlushCache(0);

        if (credits != 0)
        {
            credits->destroy();
            credits = 0;
        }

        step++;
        break;
    case 0x11:
        rebuild_field_display(g_field_context_ref->context, 0, 0x7F000000);
        create_screen_text_drawer(g_field_context_ref->context->loader);
        g_field_context_ref->context->disc_notice->suppressed = false;
        step++;
        break;
    case 0x12:
        g_program_running = 1;
        g_field_context_ref->context->script->variables[0] = 1;
        g_field_context_ref->context->state_flags.credits_active = false;
        lib_object_detach_owner(this);
        release();
        step++;
        break;
    default:
        step++;
        break;
    }
}

/** @brief Clear the credits object and the step, clear script variable 0 and mark the credits active. */
FieldCreditsScene::FieldCreditsScene()
{
    g_field_context_ref->context->script->variables[0] = 0;
    g_field_context_ref->context->state_flags.credits_active = 1;
    credits = 0;
    step = 0;
}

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

/**
 * @brief Append one vertex to a draw buffer's streams.
 * @param buffer Draw buffer.
 * @param position Vertex position.
 * @param normal Vertex normal.
 * @param texcoord Packed texture coordinates.
 * @param color Vertex color.
 */
static inline void add_vertex(LibDrawBuffer* buffer, const FieldVec4A& position, const FieldVec4A& normal, u32 texcoord, u32 color)
{
    *buffer->positions = position;
    buffer->positions++;
    *buffer->normals = normal;
    buffer->normals++;
    *buffer->texcoords++ = texcoord;
    *buffer->colors++ = color;
    buffer->vertex_count++;
}

/**
 * @brief Build the image's quad from a rectangle of its texture and queue the model for drawing.
 * @param x Left edge of the rectangle in the texture, in texels.
 * @param y Top edge of the rectangle in the texture.
 * @param width Rectangle width, which is also the quad's width.
 * @param height Rectangle height, which is also the quad's height.
 * @param color Vertex color.
 * @param depth Z position of the quad.
 */
void FieldImageQuad::set_rectangle(s32 x, s32 y, s32 width, s32 height, u32 color, s32 depth)
{
    LibDrawSettings settings;

    lib_draw_buffer_begin(draw_buffer, 0, 1);
    reset_draw_settings(&settings);
    settings.lighting = LIB_LIGHTING_NONE;
    settings.blend_mode = LIB_BLEND_ADD;
    settings.prim = GS_PRIM_TRIANGLE_STRIP | GS_PRIM_IIP | GS_PRIM_TME | GS_PRIM_ABE;
    settings.double_sided = 1;
    lib_draw_buffer_apply_settings(draw_buffer, &settings);
    lib_draw_buffer_begin_primitive(draw_buffer, 4);
    FieldVec4A normal(0.0f, 0.0f, -1.0f, 1.0f);

    if (centered)
    {
        float half_width = 0.5f * (float)width;
        float half_height = 0.5f * (float)height;
        add_vertex(draw_buffer, FieldVec4A(-half_width, -half_height, (float)depth, 1.0f), normal,
                   ((x << 12) / texture_width) | (((y << 12) / texture_height) << 16), color);
        add_vertex(draw_buffer, FieldVec4A(half_width, -half_height, (float)depth, 1.0f), normal,
                   (((y << 12) / texture_height) << 16) | (((x + width) << 12) / texture_width), color);
        add_vertex(draw_buffer, FieldVec4A(-half_width, half_height, (float)depth, 1.0f), normal,
                   ((x << 12) / texture_width) | ((((y + height) << 12) / texture_height) << 16), color);
        add_vertex(draw_buffer, FieldVec4A(half_width, half_height, (float)depth, 1.0f), normal,
                   (((x + width) << 12) / texture_width) | ((((y + height) << 12) / texture_height) << 16), color);
    }
    else
    {
        add_vertex(draw_buffer, FieldVec4A(0.0f, 0.0f, (float)depth, 1.0f), normal, ((x << 12) / texture_width) | (((y << 12) / texture_height) << 16), color);
        add_vertex(draw_buffer, FieldVec4A((float)width, 0.0f, (float)depth, 1.0f), normal,
                   (((y << 12) / texture_height) << 16) | (((x + width) << 12) / texture_width), color);
        add_vertex(draw_buffer, FieldVec4A(0.0f, (float)height, (float)depth, 1.0f), normal,
                   ((x << 12) / texture_width) | ((((y + height) << 12) / texture_height) << 16), color);
        add_vertex(draw_buffer, FieldVec4A((float)width, (float)height, (float)depth, 1.0f), normal,
                   (((x + width) << 12) / texture_width) | ((((y + height) << 12) / texture_height) << 16), color);
    }

    lib_draw_buffer_end(draw_buffer, end_mode, 500.0f, 0);
    model->attach_draw_buffer(draw_buffer);
    model->display_manager = g_scene_display_manager;
    model->draw_flags |= LIB_DRAW_FLAG_0400;
    static_cast<LibRenderer*>(g_renderer)->append_node(model, -1);
}

/** @brief Destroy the model. */
FieldImageQuad::~FieldImageQuad()
{
    if (model != 0)
    {
        model->destroy();
    }
}

/** @brief Start with no draw buffer or model, uncentred. */
inline FieldImageQuad::FieldImageQuad()
{
    draw_buffer = 0;
    model = 0;
    centered = 0;
    end_mode = 0;
}

/**
 * @brief Recreate the draw buffer and model and upload a texture.
 * @param texture Texture resource.
 */
inline void FieldImageQuad::set_texture(const LibImageResource* texture)
{
    if (draw_buffer != 0)
    {
        delete draw_buffer;
    }

    if (model != 0)
    {
        model->destroy();
    }

    draw_buffer = new (0) LibDrawBuffer;
    model = new (0) LibModel;
    draw_buffer->allocate_storage(1, 0x600, 2, 8);
    lib_draw_buffer_add_texture(draw_buffer, texture);
    const LibImageInfo* info = lib_image_info(texture);
    texture_width = 1 << info->width_log2;
    texture_height = 1 << info->height_log2;
}

/**
 * @brief Set a clip region's rectangle and clear its display.
 * @param clip Clip region.
 * @param left Left edge.
 * @param top Top edge.
 * @param right Right edge.
 * @param bottom Bottom edge.
 */
static inline void set_clip(LibClipRegion* clip, s32 left, s32 top, s32 right, s32 bottom)
{
    clip->left = left;
    clip->top = top;
    clip->right = right;
    clip->bottom = bottom;
    clip->display = 0;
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

/**
 * @brief Add a credits model from the credits texture below the screen, with a shadow copy for the music credits, and
 * clip it to the scrolling area unless the screen is widescreen.
 * @param model Index of the model's rectangle in the credits texture.
 * @param scale Model scale.
 */
void FieldCredits::add_credits_model(s32 model, float scale)
{
    s32 i = claim_model();

    if (!widescreen)
    {
        area_clips[i] = new (0) LibClipRegion;
        static_cast<LibRenderer*>(g_renderer)->append_node(area_clips[i], -1);
        set_clip(area_clips[i], 0, 45, 639, 403);
    }

    if (music_version == 1)
    {
        float shadow = 12.0f * (0.6f * base_scale);
        models[i] = new (0) FieldImageQuad;
        models[i]->centered = 1;
        models[i]->set_texture((const LibImageResource*)align_128(texture_buffer));
        models[i]->set_rectangle((s32)g_credits_models[model].x, (s32)g_credits_models[model].y, (s32)g_credits_models[model].width,
                                         (s32)g_credits_models[model].height, 0x80101418, 0);
        models[i]->model->set_scale(scale * zoom, scale * zoom, 1.0f);
        float base = widescreen ? 480.0f : 404.0f;
        float y = 4.0f * zoom + (shadow + base) - 224.0f +
                  0.5f * (zoom * (scale * g_credits_models[model].height));
        models[i]->model->set_translation(shadow, y, 0.0f);
        model_y[i] = y;
    }

    i = claim_model();
    models[i] = new (0) FieldImageQuad;
    models[i]->centered = 1;
    models[i]->set_texture((const LibImageResource*)align_128(texture_buffer));
    models[i]->set_rectangle((s32)g_credits_models[model].x, (s32)g_credits_models[model].y, (s32)g_credits_models[model].width,
                                     (s32)g_credits_models[model].height, 0x80607880, 0);
    models[i]->model->set_scale(scale * zoom, scale * zoom, 1.0f);
    float base = widescreen ? 480.0f : 404.0f;
    float y = 4.0f * zoom + base - 224.0f + 0.5f * (zoom * (scale * g_credits_models[model].height));
    models[i]->model->set_translation(center_x - 320.0f, y, 0.0f);
    model_y[i] = y;

    if (!widescreen)
    {
        screen_clips[i] = new (0) LibClipRegion;
        static_cast<LibRenderer*>(g_renderer)->append_node(screen_clips[i], -1);
        set_clip(screen_clips[i], 0, 0, 639, 447);
    }
}

/**
 * @brief Add a row of lines side by side, centred on the screen, each with a raised shadow line for the music credits.
 * @param object Credits screen.
 * @param count Number of lines.
 * @param keys Message key of each line.
 */
void add_line_row(FieldCredits* object, s32 count, const s32* keys)
{
    float music_scale = object->music_version == 1 ? 0.8f : 1.0f;
    float raise = object->music_version == 1 ? 12.0f * (0.8f * object->base_scale) : 0.0f;
    float spacing = 220.0f * object->base_scale;
    float x = object->center_x - 0.5f * (float)(count - 1) * spacing;

    for (s32 n = 0; n < count; n++)
    {
        if (object->music_version == 1)
        {
            s32 i = object->claim_line();
            object->lines[i] = new (0) LibTextWidget(object->message_slot, keys[n] + 3, 1, 0.0f, 0.0f, CREDITS_SCREEN_WIDTH, CREDITS_SCREEN_HEIGHT);
            object->lines[i]->set_scale(0.85f * object->x_scale * object->zoom);
            object->lines[i]->set_scale_y(0.85f * object->zoom);
            object->lines[i]->set_tint(CREDITS_TEXT_TINT);
            LibTextExtent* bounds = lib_text_measure_bounds(object->lines[i]);
            float base = object->widescreen ? 480.0f : 404.0f;
            object->lines[i]->set_position(x - 0.5f * bounds->width, 18.0f + (base - 0.5f * bounds->height));
            lib_container_attach_widget(object->music_line_container, object->lines[i]);
            object->line_y[i] = object->lines[i]->rect.y;
        }

        s32 i = object->claim_line();
        object->lines[i] = new (0) LibTextWidget(object->message_slot, keys[n] + 1, 1, 0.0f, 0.0f, CREDITS_SCREEN_WIDTH, CREDITS_SCREEN_HEIGHT);
        object->lines[i]->set_scale(music_scale * (0.85f * object->x_scale * object->zoom));
        object->lines[i]->set_scale_y(0.85f * object->zoom * music_scale);
        object->lines[i]->set_tint(object->music_version == 1 ? CREDITS_SHADOW_TINT : CREDITS_TEXT_TINT);
        LibTextExtent* bounds = lib_text_measure_bounds(object->lines[i]);
        float base = object->widescreen ? 480.0f : 404.0f;
        object->lines[i]->set_position(x - 0.5f * bounds->width, 18.0f + (raise + base - 0.5f * bounds->height));
        lib_container_attach_widget(object->line_container, object->lines[i]);
        object->line_y[i] = object->lines[i]->rect.y;
        x += spacing;
    }
}

/**
 * @brief Add a two-line credits title, with the music version's words beside it.
 * @param key Message key of the first line; the second follows it, the music version's words are key + 2 on.
 * @param tinted Nonzero to add the word after the second line.
 */
void FieldCredits::add_title(s32 key, s32 tinted)
{
    float music_scale = music_version == 1 ? 0.8f : 1.0f;
    float raise = music_version == 1 ? 12.0f * (0.8f * base_scale) : 0.0f;

    if (music_version == 1)
    {
        {
            s32 i = claim_line();
            lines[i] = new (0) LibTextWidget(0.0f, 0.0f, CREDITS_SCREEN_WIDTH, CREDITS_SCREEN_HEIGHT, message_slot, key + 3, 1);
            lines[i]->set_scale(0.7f * x_scale * zoom);
            lines[i]->set_scale_y(0.7f * zoom);
            lines[i]->set_tint(CREDITS_TEXT_TINT);
            LibTextExtent* bounds = lib_text_measure_bounds(lines[i]);
            float base = widescreen ? 480.0f : 404.0f;
            lines[i]->set_position(center_x - 12.0f - bounds->width, 20.0f + (base - 0.5f * bounds->height));
            lib_container_attach_widget(music_line_container, lines[i]);
            line_y[i] = lines[i]->rect.y;
        }

        {
            s32 i = claim_line();
            lines[i] = new (0) LibTextWidget(0.0f, 0.0f, CREDITS_SCREEN_WIDTH, CREDITS_SCREEN_HEIGHT, message_slot, key + 4, 1);
            lines[i]->set_scale(0.7f * x_scale * zoom);
            lines[i]->set_scale_y(0.7f * zoom);
            lines[i]->set_tint(CREDITS_TEXT_TINT);
            LibTextExtent* bounds = lib_text_measure_bounds(lines[i]);
            float base = widescreen ? 480.0f : 404.0f;
            lines[i]->set_position(center_x - 12.0f - bounds->width,
                                           60.0f + (base - 0.5f * bounds->height) - 12.0f * (1.0f / zoom));
            lib_container_attach_widget(music_line_container, lines[i]);
            line_y[i] = lines[i]->rect.y;
        }

        s32 i = claim_line();
        lines[i] = new (0) LibTextWidget(0.0f, 0.0f, CREDITS_SCREEN_WIDTH, CREDITS_SCREEN_HEIGHT, message_slot, key + 5, 1);
        lines[i]->set_scale(x_scale * zoom);
        lines[i]->set_scale_y(zoom);
        lines[i]->set_tint(CREDITS_TEXT_TINT);
        LibTextExtent* bounds = lib_text_measure_bounds(lines[i]);
        float base = widescreen ? 480.0f : 404.0f;
        float y = 40.0f + (base - 0.5f * bounds->height) - 6.0f * (1.0f / zoom);
        float x = 12.0f + center_x;
        float next = x + bounds->width + 8.0f * zoom;
        lines[i]->set_position(x, y);
        lib_container_attach_widget(music_line_container, lines[i]);
        line_y[i] = lines[i]->rect.y;

        if (tinted)
        {
            s32 i = claim_line();
            lines[i] = new (0) LibTextWidget(0.0f, 0.0f, CREDITS_SCREEN_WIDTH, CREDITS_SCREEN_HEIGHT, message_slot, key + 6, 1);
            lines[i]->set_scale(x_scale * zoom);
            lines[i]->set_scale_y(zoom);
            lines[i]->set_tint(CREDITS_TEXT_TINT);
            LibTextExtent* bounds = lib_text_measure_bounds(lines[i]);
            float base = widescreen ? 480.0f : 404.0f;
            lines[i]->set_position(next, 40.0f + (base - 0.5f * bounds->height) - 6.0f * (1.0f / zoom));
            lib_container_attach_widget(music_line_container, lines[i]);
            line_y[i] = lines[i]->rect.y;
        }
    }

    {
        s32 i = claim_line();
        lines[i] = new (0) LibTextWidget(0.0f, 0.0f, CREDITS_SCREEN_WIDTH, CREDITS_SCREEN_HEIGHT, message_slot, key, 1);
        lines[i]->set_scale(music_scale * (0.7f * x_scale * zoom));
        lines[i]->set_scale_y(0.7f * zoom * music_scale);
        lines[i]->set_tint(music_version == 1 ? CREDITS_SHADOW_TINT : CREDITS_TEXT_TINT);
        LibTextExtent* bounds = lib_text_measure_bounds(lines[i]);
        float base = widescreen ? 480.0f : 404.0f;
        lines[i]->set_position(raise + (center_x - 12.0f - bounds->width),
                                       20.0f + (raise + base - 0.5f * bounds->height));
        lib_container_attach_widget(line_container, lines[i]);
        line_y[i] = lines[i]->rect.y;
    }

    {
        s32 i = claim_line();
        lines[i] = new (0) LibTextWidget(0.0f, 0.0f, CREDITS_SCREEN_WIDTH, CREDITS_SCREEN_HEIGHT, message_slot, key + 1, 1);
        lines[i]->set_scale(music_scale * (0.7f * x_scale * zoom));
        lines[i]->set_scale_y(0.7f * zoom * music_scale);
        lines[i]->set_tint(music_version == 1 ? CREDITS_SHADOW_TINT : CREDITS_TEXT_TINT);
        LibTextExtent* bounds = lib_text_measure_bounds(lines[i]);
        float base = widescreen ? 480.0f : 404.0f;
        lines[i]->set_position(raise + (center_x - 12.0f - bounds->width),
                                       60.0f + (raise + base - 0.5f * bounds->height) - 12.0f * (1.0f / zoom));
        lib_container_attach_widget(line_container, lines[i]);
        line_y[i] = lines[i]->rect.y;
    }

    s32 i = claim_line();
    lines[i] = new (0) LibTextWidget(0.0f, 0.0f, CREDITS_SCREEN_WIDTH, CREDITS_SCREEN_HEIGHT, message_slot, key + 2, 1);
    lines[i]->set_scale(music_scale * (x_scale * zoom));
    lines[i]->set_scale_y(zoom * music_scale);
    lines[i]->set_tint(music_version == 1 ? CREDITS_SHADOW_TINT : CREDITS_TEXT_TINT);
    LibTextExtent* bounds = lib_text_measure_bounds(lines[i]);
    float base = widescreen ? 480.0f : 404.0f;
    float y = 40.0f + (raise + base - 0.5f * bounds->height) - 6.0f * (1.0f / zoom);
    float x = 12.0f + center_x + raise;
    float next = x + bounds->width + 8.0f * zoom;
    lines[i]->set_position(x, y);
    lib_container_attach_widget(line_container, lines[i]);
    line_y[i] = lines[i]->rect.y;

    if (tinted)
    {
        s32 i = claim_line();
        lines[i] = new (0) LibTextWidget(0.0f, 0.0f, CREDITS_SCREEN_WIDTH, CREDITS_SCREEN_HEIGHT, message_slot, key + 6, 1);
        lines[i]->set_scale(music_scale * (x_scale * zoom));
        lines[i]->set_scale_y(zoom * music_scale);
        lines[i]->set_tint(music_version == 1 ? CREDITS_SHADOW_TINT : CREDITS_TEXT_TINT);
        LibTextExtent* bounds = lib_text_measure_bounds(lines[i]);
        float base = widescreen ? 480.0f : 404.0f;
        lines[i]->set_position(next, 40.0f + (raise + base - 0.5f * bounds->height) - 6.0f * (1.0f / zoom));
        lib_container_attach_widget(line_container, lines[i]);
        line_y[i] = lines[i]->rect.y;
    }
}

/**
 * @brief Add a credits heading line: an optional small line before it, and an optional third word after it.
 * @param key Message key of the heading; the music variant's words follow it.
 * @param small Nonzero to add the small line before the heading.
 * @param tinted Nonzero to add the word after the heading.
 */
void FieldCredits::add_heading(s32 key, s32 small, s32 tinted)
{
    float music_scale = music_version == 1 ? 0.8f : 1.0f;
    float raise = music_version == 1 ? 12.0f * (0.8f * base_scale) : 0.0f;

    if (music_version == 1)
    {
        if (small)
        {
            s32 i = claim_line();
            lines[i] = new (0) LibTextWidget(0.0f, 0.0f, CREDITS_SCREEN_WIDTH, CREDITS_SCREEN_HEIGHT, message_slot, key + 2, 1);
            lines[i]->set_scale(0.7f * x_scale * zoom);
            lines[i]->set_scale_y(0.7f * zoom);
            lines[i]->set_tint(CREDITS_TEXT_TINT);
            LibTextExtent* bounds = lib_text_measure_bounds(lines[i]);
            float base = widescreen ? 480.0f : 404.0f;
            lines[i]->set_position(center_x - 12.0f - bounds->width, 20.0f + (base - 0.5f * bounds->height));
            lib_container_attach_widget(music_line_container, lines[i]);
            line_y[i] = lines[i]->rect.y;
        }

        s32 i = claim_line();
        lines[i] = new (0) LibTextWidget(0.0f, 0.0f, CREDITS_SCREEN_WIDTH, CREDITS_SCREEN_HEIGHT, message_slot, key + 3, 1);
        lines[i]->set_scale(x_scale * zoom);
        lines[i]->set_scale_y(zoom);
        lines[i]->set_tint(CREDITS_TEXT_TINT);
        LibTextExtent* bounds = lib_text_measure_bounds(lines[i]);
        float base = widescreen ? 480.0f : 404.0f;
        float y = 20.0f + (base - 0.5f * bounds->height);
        float x = 12.0f + center_x;
        float next = 8.0f * zoom + (x + bounds->width);
        lines[i]->set_position(x, y);
        lib_container_attach_widget(music_line_container, lines[i]);
        line_y[i] = lines[i]->rect.y;

        if (tinted)
        {
            s32 i = claim_line();
            lines[i] = new (0) LibTextWidget(0.0f, 0.0f, CREDITS_SCREEN_WIDTH, CREDITS_SCREEN_HEIGHT, message_slot, key + 4, 1);
            lines[i]->set_scale(x_scale * zoom);
            lines[i]->set_scale_y(zoom);
            lines[i]->set_tint(CREDITS_TEXT_TINT);
            LibTextExtent* bounds = lib_text_measure_bounds(lines[i]);
            float base = widescreen ? 480.0f : 404.0f;
            lines[i]->set_position(next, 20.0f + (base - 0.5f * bounds->height));
            lib_container_attach_widget(music_line_container, lines[i]);
            line_y[i] = lines[i]->rect.y;
        }
    }

    if (small)
    {
        s32 i = claim_line();
        lines[i] = new (0) LibTextWidget(0.0f, 0.0f, CREDITS_SCREEN_WIDTH, CREDITS_SCREEN_HEIGHT, message_slot, key, 1);
        lines[i]->set_scale(music_scale * (0.7f * x_scale * zoom));
        lines[i]->set_scale_y(0.7f * zoom * music_scale);
        lines[i]->set_tint(music_version == 1 ? CREDITS_SHADOW_TINT : CREDITS_TEXT_TINT);
        LibTextExtent* bounds = lib_text_measure_bounds(lines[i]);
        float base = widescreen ? 480.0f : 404.0f;
        lines[i]->set_position(raise + (center_x - 12.0f - bounds->width),
                                       20.0f + (raise + base - 0.5f * bounds->height));
        lib_container_attach_widget(line_container, lines[i]);
        line_y[i] = lines[i]->rect.y;
    }

    s32 i = claim_line();
    lines[i] = new (0) LibTextWidget(0.0f, 0.0f, CREDITS_SCREEN_WIDTH, CREDITS_SCREEN_HEIGHT, message_slot, key + 1, 1);
    lines[i]->set_scale(music_scale * (x_scale * zoom));
    lines[i]->set_scale_y(zoom * music_scale);
    lines[i]->set_tint(music_version == 1 ? CREDITS_SHADOW_TINT : CREDITS_TEXT_TINT);
    LibTextExtent* bounds = lib_text_measure_bounds(lines[i]);
    float base = widescreen ? 480.0f : 404.0f;
    float y = 20.0f + (raise + base - 0.5f * bounds->height);
    float x = 12.0f + center_x + raise;
    float next = 8.0f * zoom + (x + bounds->width);
    lines[i]->set_position(x, y);
    lib_container_attach_widget(line_container, lines[i]);
    line_y[i] = lines[i]->rect.y;

    if (tinted)
    {
        s32 i = claim_line();
        lines[i] = new (0) LibTextWidget(0.0f, 0.0f, CREDITS_SCREEN_WIDTH, CREDITS_SCREEN_HEIGHT, message_slot, key + 4, 1);
        lines[i]->set_scale(music_scale * (x_scale * zoom));
        lines[i]->set_scale_y(zoom * music_scale);
        lines[i]->set_tint(music_version == 1 ? CREDITS_SHADOW_TINT : CREDITS_TEXT_TINT);
        LibTextExtent* bounds = lib_text_measure_bounds(lines[i]);
        float base = widescreen ? 480.0f : 404.0f;
        lines[i]->set_position(next, 20.0f + (raise + base - 0.5f * bounds->height));
        lib_container_attach_widget(line_container, lines[i]);
        line_y[i] = lines[i]->rect.y;
    }
}

/**
 * @brief Add a raised credits line, with its music variant above it in the music version.
 * @param key Message key of the line; the music variant is key + 2.
 * @param small Nonzero to draw the line at 0.8 scale.
 */
void FieldCredits::add_raised_line(s32 key, u8 small)
{
    float music_scale = music_version == 1 ? 0.8f : 1.0f;
    float raise = music_version == 1 ? 12.0f * (0.8f * base_scale) : 0.0f;
    float scale = small ? 0.8f : 1.0f;

    if (music_version == 1)
    {
        s32 i = claim_line();
        lines[i] = new (0) LibTextWidget(0.0f, 0.0f, CREDITS_SCREEN_WIDTH, CREDITS_SCREEN_HEIGHT, message_slot, key + 2, 1);
        lines[i]->set_scale(scale * (0.9f * x_scale * zoom));
        lines[i]->set_scale_y(0.9f * zoom * scale);
        lines[i]->set_tint(CREDITS_TEXT_TINT);
        LibTextExtent* bounds = lib_text_measure_bounds(lines[i]);
        float base = widescreen ? 480.0f : 404.0f;
        lines[i]->set_position(center_x - 0.5f * bounds->width, 20.0f + (base - 0.5f * bounds->height));
        lib_container_attach_widget(music_line_container, lines[i]);
        line_y[i] = lines[i]->rect.y;
    }

    s32 i = claim_line();
    lines[i] = new (0) LibTextWidget(0.0f, 0.0f, CREDITS_SCREEN_WIDTH, CREDITS_SCREEN_HEIGHT, message_slot, key, 1);
    lines[i]->set_scale(scale * (music_scale * (0.9f * x_scale * zoom)));
    lines[i]->set_scale_y(scale * (0.9f * zoom * music_scale));
    lines[i]->set_tint(music_version == 1 ? CREDITS_SHADOW_TINT : CREDITS_TEXT_TINT);
    LibTextExtent* bounds = lib_text_measure_bounds(lines[i]);
    float base = widescreen ? 480.0f : 404.0f;
    lines[i]->set_position(raise + (center_x - 0.5f * bounds->width), raise + (20.0f + (base - 0.5f * bounds->height)));
    lib_container_attach_widget(line_container, lines[i]);
    line_y[i] = lines[i]->rect.y;
}

/**
 * @brief Add one name of a credits row, fading in after a delay.
 * @param key Message key of the name; the music version's words are key + 2 and key + 3.
 * @param column Column of this name in its row.
 * @param count Names in the row.
 * @param delay Time before the name fades in.
 * @param style 0 for the name alone, 1 or 2 to add the word before it, 2 shifted half a column.
 */
void FieldCredits::add_name(s32 key, s32 column, s32 count, float delay, s32 style)
{
    float spacing = 64.0f;

    switch (count)
    {
    case 1:
    case 2:
        spacing = 64.0f;
        break;
    case 3:
        spacing = 60.0f;
        break;
    case 4:
        spacing = 56.0f;
        break;
    case 5:
        spacing = 48.0f;
        break;
    }

    float span = base_scale * ((float)(count - 1) * spacing);

    if (music_version == 1)
    {
        if (style)
        {
            s32 i = claim_line();
            lines[i] = new (0) LibTextWidget(0.0f, 0.0f, CREDITS_SCREEN_WIDTH, CREDITS_SCREEN_HEIGHT, message_slot, key + 2, 1);
            lines[i]->set_scale(0.8f * (x_scale * zoom));
            lines[i]->set_scale_y(0.8f * zoom);
            lines[i]->set_tint(CREDITS_TEXT_TINT);
            lib_container_attach_widget(music_line_container, lines[i]);
            LibTextExtent* bounds = lib_text_measure_bounds(lines[i]);
            float x;
            float y;

            if (style == 1)
            {
                if (count >= 2)
                {
                    y = 224.0f + ((float)column * span / (float)(count - 1) - 0.5f * bounds->height) - 0.5f * span;
                }
                else
                {
                    y = 224.0f + ((float)column * span / (float)count - 0.5f * bounds->height) - 0.5f * span;
                }

                x = center_x - 20.0f - bounds->width;
            }
            else
            {
                if (count >= 2)
                {
                    y = 224.0f + (((float)column - 0.5f) * span / (float)(count - 1) - 0.5f * bounds->height) - 0.5f * span;
                }
                else
                {
                    y = 224.0f + (((float)column - 0.5f) * span / (float)count - 0.5f * bounds->height) - 0.5f * span;
                }

                x = center_x - 20.0f - bounds->width;
            }

            lines[i]->set_position(x, y);
            lines[i]->set_alpha(0.0f);
            fades[i].step = 1;
            fades[i].alpha = 0.0f;
            fades[i].time = delay;
            fades[i].duration = 0.5f;
            fades[i].drift = 0.15625f;
            LibTextWidget* line = lines[i];
            fades[i].x = line->rect.x;
            fades[i].y = line->rect.y;
        }

        s32 i = claim_line();
        lines[i] = new (0) LibTextWidget(0.0f, 0.0f, CREDITS_SCREEN_WIDTH, CREDITS_SCREEN_HEIGHT, message_slot, key + 3, 1);
        lines[i]->set_scale(x_scale * zoom);
        lines[i]->set_scale_y(zoom);
        lines[i]->set_tint(CREDITS_TEXT_TINT);
        lib_container_attach_widget(music_line_container, lines[i]);
        LibTextExtent* bounds = lib_text_measure_bounds(lines[i]);
        float y;

        if (count >= 2)
        {
            y = 224.0f + ((float)column * span / (float)(count - 1) - 0.5f * bounds->height) - 0.5f * span;
        }
        else
        {
            y = 224.0f + ((float)column * span / (float)count - 0.5f * bounds->height) - 0.5f * span;
        }

        lines[i]->set_position(20.0f + center_x, y);
        lines[i]->set_alpha(0.0f);
        fades[i].step = 1;
        fades[i].alpha = 0.0f;
        fades[i].time = delay;
        fades[i].duration = 0.5f;
        fades[i].drift = 0.15625f;
        LibTextWidget* line = lines[i];
        fades[i].x = line->rect.x;
        fades[i].y = line->rect.y;
    }

    float music_scale = music_version == 1 ? 0.8f : 1.0f;
    float raise = music_version == 1 ? 12.0f * base_scale : 0.0f;

    if (style)
    {
        s32 i = claim_line();
        lines[i] = new (0) LibTextWidget(0.0f, 0.0f, CREDITS_SCREEN_WIDTH, CREDITS_SCREEN_HEIGHT, message_slot, key, 1);
        lines[i]->set_scale(music_scale * (0.8f * (x_scale * zoom)));
        lines[i]->set_scale_y(0.8f * zoom * music_scale);
        lines[i]->set_tint(music_version == 1 ? CREDITS_SHADOW_TINT : CREDITS_TEXT_TINT);
        lib_container_attach_widget(line_container, lines[i]);
        LibTextExtent* bounds = lib_text_measure_bounds(lines[i]);
        float x;
        float y;

        if (style == 1)
        {
            if (count >= 2)
            {
                y = raise + (224.0f + ((float)column * span / (float)(count - 1) - 0.5f * bounds->height) - 0.5f * span);
            }
            else
            {
                y = raise + (224.0f + ((float)column * span / (float)count - 0.5f * bounds->height) - 0.5f * span);
            }

            x = raise + (center_x - 20.0f - bounds->width);
        }
        else
        {
            if (count >= 2)
            {
                y = raise + (224.0f + (((float)column - 0.5f) * span / (float)(count - 1) - 0.5f * bounds->height) -
                             0.5f * span);
            }
            else
            {
                y = raise + (224.0f + ((float)column * span / (float)(count - 1) - 0.5f * bounds->height) - 0.75f * span);
            }

            x = raise + (center_x - 20.0f - bounds->width);
        }

        lines[i]->set_position(x, y);
        lines[i]->set_alpha(0.0f);
        fades[i].step = 1;
        fades[i].alpha = 0.0f;
        fades[i].time = delay;
        fades[i].duration = 0.5f;
        fades[i].drift = 0.15625f;
        LibTextWidget* line = lines[i];
        fades[i].x = line->rect.x;
        fades[i].y = line->rect.y;
    }

    s32 i = claim_line();
    lines[i] = new (0) LibTextWidget(0.0f, 0.0f, CREDITS_SCREEN_WIDTH, CREDITS_SCREEN_HEIGHT, message_slot, key + 1, 1);
    lines[i]->set_scale(music_scale * (x_scale * zoom));
    lines[i]->set_scale_y(zoom * music_scale);
    lines[i]->set_tint(music_version == 1 ? CREDITS_SHADOW_TINT : CREDITS_TEXT_TINT);
    lib_container_attach_widget(line_container, lines[i]);
    LibTextExtent* bounds = lib_text_measure_bounds(lines[i]);
    float y;

    if (count >= 2)
    {
        y = raise + (224.0f + ((float)column * span / (float)(count - 1) - 0.5f * bounds->height) - 0.5f * span);
    }
    else
    {
        y = raise + (224.0f + ((float)column * span / (float)count - 0.5f * bounds->height) - 0.5f * span);
    }

    lines[i]->set_position(20.0f + center_x + raise, y);
    lines[i]->set_alpha(0.0f);
    fades[i].step = 1;
    fades[i].alpha = 0.0f;
    fades[i].time = delay;
    fades[i].duration = 0.5f;
    fades[i].drift = 0.15625f;
    LibTextWidget* line = lines[i];
    fades[i].x = line->rect.x;
    fades[i].y = line->rect.y;
}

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
    float rate = remaining / (pause + 0.0125f * total);

    scroll_rate = total / (remaining - rate * pause);
    return rate;
}

/** States of FieldCredits::update. */
enum
{
    CREDITS_STATE_DELAY,
    CREDITS_STATE_LOAD,
    CREDITS_STATE_START,
    CREDITS_STATE_SCRIPT,
    CREDITS_STATE_FINISH
};

/** The credits script: float words, each command followed by its operands. */
extern const float g_credits_script[];

/**
 * @brief Run the credits a step (two while the movie plays): wait, load the resources and start the music or movie,
 * build the containers and measure the script once the music or movie is under way, then play the script and stop the
 * music or movie once it has run out.
 */
void FieldCredits::update()
{
    if (double_step && stepped)
    {
        stepped = 0;
        return;
    }

    if (finished)
    {
        return;
    }

    s32 steps = double_step ? 2 : 1;
    stepped = 1;

    for (s32 n = 0; n < steps; n++)
    {
        switch (state)
        {
        case CREDITS_STATE_DELAY:
            if (--start_delay <= 0)
            {
                state = CREDITS_STATE_LOAD;
            }

            break;
        case CREDITS_STATE_LOAD:
            if (resident_poll_resource_queue(g_resource_queue))
            {
                if (music_version == 1)
                {
                    resident_sound_play_music(g_sound, 4, 1, 0, 0);
                }
                else
                {
                    lib_movie_play(movie, 0x25, 1);
                }

                display->set_clear_color(0, 0, 0, 0x7F);
                text_buffer = resident_allocate_decode_buffer(g_resident_resource_decoder, resource, 0, 1);
                resident_decode_resource_block(g_resident_resource_decoder, resource, align_128(text_buffer), 0);
                texture_buffer = resident_allocate_decode_buffer(g_resident_resource_decoder, resource, 1, 1);
                resident_decode_resource_block(g_resident_resource_decoder, resource, align_128(texture_buffer), 1);
                message_slot = lib_load_resource_slot(g_field_runtime, align_128(text_buffer));
                state = CREDITS_STATE_START;
            }

            break;
        case CREDITS_STATE_START:
        {
            s32 started = 1;

            if (music_version == 1)
            {
                started = music_position(g_sound);
            }
            else
            {
                started = movie->decoder.state->current_frame * 2;
            }

            if (started > 0)
            {
                state = CREDITS_STATE_SCRIPT;
                script = g_credits_script;
                wait = 0.0f;
                time_left = music_version == 1 ? 424.0f : 294.0f;
                pause_rate = measure_script(g_credits_script, time_left);

                if (!widescreen)
                {
                    area_container = new (0) LibContainer(10, 0.0f, 0.0f, 0.0f);
                    area_back_container = new (0) LibContainer(7, 0.0f, 0.0f, 0.0f);
                    lib_queue_display_object(g_field_runtime, area_container);
                    lib_queue_display_object(g_field_runtime, area_back_container);
                    area_clip_widget = new (0) LibScissorWidget(0.0f, 45.0f, 640.0f, 358.0f);
                    clip_restore_widget = new (0) LibScissorWidget(1);
                    lib_container_attach_widget(area_container, area_clip_widget);
                    lib_container_attach_widget(area_back_container, clip_restore_widget);
                }

                music_line_container = new (0) LibContainer(8, 0.0f, 0.0f, 0.0f);
                lib_queue_display_object(g_field_runtime, music_line_container);
                line_container = new (0) LibContainer(9, 0.0f, 0.0f, 0.0f);
                lib_queue_display_object(g_field_runtime, line_container);
            }

            break;
        }
        case CREDITS_STATE_SCRIPT:
            if (run_script())
            {
                state = CREDITS_STATE_FINISH;
            }

            time_left -= g_frame_seconds;
            fade_lines();
            scroll();
            break;
        case CREDITS_STATE_FINISH:
            fade_lines();
            scroll();
            time_left -= g_frame_seconds;

            if (time_left <= -3.0f)
            {
                if (music_version == 1)
                {
                    if (!finished)
                    {
                        resident_sound_stop_music(g_sound, 0x3C, -1);
                        finished = 1;
                    }
                }
                else if (!finished && !movie->is_playing)
                {
                    movie->destroy();
                    movie = 0;
                    finished = 1;
                }
            }

            break;
        }
    }
}

/** @brief Release the containers, lines, models, resource buffers, movie player and its heap. */
FieldCredits::~FieldCredits()
{
    s32 i;

    if (music_line_container != 0)
    {
        static_cast<LibCallbackTransform&>(*music_line_container).destroy();
    }

    if (line_container != 0)
    {
        static_cast<LibCallbackTransform&>(*line_container).destroy();
    }

    if (area_container != 0)
    {
        static_cast<LibCallbackTransform&>(*area_container).destroy();
    }

    if (area_back_container != 0)
    {
        static_cast<LibCallbackTransform&>(*area_back_container).destroy();
    }

    if (area_clip_widget != 0)
    {
        area_clip_widget->destroy();
    }

    if (clip_restore_widget != 0)
    {
        clip_restore_widget->destroy();
    }

    for (i = 0; i < FIELD_CREDITS_LINE_COUNT; i++)
    {
        if (lines[i] != 0)
        {
            lines[i]->destroy();
        }
    }

    for (s32 j = 0; j < FIELD_CREDITS_MODEL_COUNT; j++)
    {
        if (models[j] != 0)
        {
            lib_object_detach_owner(models[j]);
            models[j]->release();
        }

        if (area_clips[j] != 0)
        {
            lib_object_detach_owner(area_clips[j]);
            area_clips[j]->destroy();
        }

        if (screen_clips[j] != 0)
        {
            lib_object_detach_owner(screen_clips[j]);
            screen_clips[j]->destroy();
        }
    }

    delete[] resource;

    if (message_slot != 0)
    {
        lib_release_resource_slot(g_field_runtime, message_slot);
    }

    delete[] text_buffer;
    delete[] texture_buffer;
    static_cast<LibRenderer*>(g_renderer)->unk40ce = 1;

    if (movie != 0)
    {
        movie->destroy();
        movie = 0;
    }

    delete movie_heap;
}

/**
 * @brief Request the credits resource, clear the lines and models, fit the camera to the screen and create the movie
 * player in its own heap.
 * @param display Display context the lines are measured against.
 */
FieldCredits::FieldCredits(LibDisplay* display)
{
    this->display = display;
    music_line_container = 0;
    line_container = 0;
    area_container = 0;
    area_back_container = 0;
    area_clip_widget = 0;
    clip_restore_widget = 0;
    state = CREDITS_STATE_DELAY;
    start_delay = 30;
    finished = 0;
    resource = (ResidentResourceHeader*)memalign(0x40, resident_get_resource_size(g_resource_archive, 0x42));
    resident_queue_resource_request(g_resource_queue, 0x42, resource, 1, 0x34BC0, 0, 0, 0, RESIDENT_REQUEST_READ);
    text_buffer = 0;
    message_slot = 0;

    for (s32 i = 0; i < FIELD_CREDITS_MODEL_COUNT; i++)
    {
        models[i] = 0;
        area_clips[i] = 0;
        screen_clips[i] = 0;
        model_y[i] = -1000.0f;
    }

    texture_buffer = 0;
    static_cast<LibRenderer*>(g_renderer)->unk40ce = 0;

    for (s32 i = 0; i < FIELD_CREDITS_LINE_COUNT; i++)
    {
        lines[i] = 0;
        fades[i].step = 0;
        line_y[i] = -100.0f;
    }

    settings = (LibSystemSettings*)resident_find_entry(resident_get_entry_table(resident_get_system()), RESIDENT_ENTRY_SYSTEM_SETTINGS);

    if (settings->widescreen)
    {
        x_scale = 0.75f;
        widescreen = 1;
        base_scale = 1.2f;
        g_scene_camera->pixel_aspect = (4.0f * (1.3333334f * (1.0714285f * (float)this->display->display_area.height) /
                                                (float)this->display->display_area.width)) /
                                       3.0f;
        g_scene_camera->horizontal_fov = 1.855634f;
    }
    else
    {
        x_scale = 1.0f;
        widescreen = 0;
        base_scale = 0.9f;
        g_scene_camera->pixel_aspect =
            (1.3333334f * (1.0714285f * (float)this->display->display_area.height)) / (float)this->display->display_area.width;
        g_scene_camera->horizontal_fov = 1.5707964f;
    }

    center_x = 320.0f;
    music_version = 0;

    if (!music_version)
    {
        double_step = 0;
        movie_heap = new (0) ResidentHeap;
        movie_heap->alignment = 0x40;
        resident_heap_create_memory(movie_heap, 0x3C472C);
        void* heap = resident_exchange_allocation_heap(movie_heap);
        movie = new (0) LibMoviePlayer(320, 448);
        resident_exchange_allocation_heap(heap);
        movie->decoder.state->set_scale(1.0f, 1.0f);
        movie->decoder.state->set_words(0x770, 0x800, 0xFFE3D0);
        movie->stream.unk24 = 0x1C000;
        movie->decoder.unk15E644 = 0;
        FieldMovieEndMarker marker = g_credits_movie_end_marker;
        LibMoviePlayer* player = movie;
        player->unk15E797 = 1;

        for (s32 j = 0; j < 8; j++)
        {
            player->unk15E798[j] = marker.bytes[j];
        }

        player->unk15E7A0 = 0x13F9;
        base_scale *= 0.8f;
        center_x += 47.999996f;
        movie->decoder.unk15E645 = 0;
        movie->unk15E796 = 1;

        if (((LibSystemSettings*)resident_find_entry(resident_get_entry_table(resident_get_system()), RESIDENT_ENTRY_SYSTEM_SETTINGS))->widescreen)
        {
            center_x -= 16.0f;
            movie->decoder.state->set_scale(0.75f, 1.0f);
            movie->decoder.state->set_words(0x750, 0x800, 0xFFE3D0);
        }
    }
    else
    {
        movie_heap = 0;
        movie = 0;
    }

    zoom = base_scale;
    stepped = 0;
    resident_sound_stop_music(g_sound, 0, -1);
    unk1d48 = 0;
}

/** @brief Draw in bucket 2. */
void FieldPanelTransform::set_default_draw_bucket()
{
    draw_bucket = 2;
}

/**
 * @brief Send the packet to channel 1 (VIF1) in normal mode.
 * @param channel DMA channel; unused.
 */
void FieldPanelTransform::submit_dma(u32 channel)
{
    dma_pending = 1;
    *D1_QWC = quadwords;
    *D1_MADR = resident_packet_get_address(packet);
    *D_STAT = D_STAT_CIS1;
    *D1_CHCR = DMA_CHCR_START | DMA_CHCR_DIR_FROM_MEMORY;
}

/**
 * @brief Finish the object's packet.
 * @param channel DMA channel; unused.
 */
void FieldPanelTransform::complete_dma(u32 channel)
{
    lib_finish_packet(this);
}

/** @brief Queue the object's DMA submission. */
void FieldPanelTransform::render()
{
    resident_dma_queue_push(g_vif1_dma_queue, this);
}

/**
 * @brief Rebuild the panel's packet while the panel and its container are shown and the panel is pending.
 * @param matrix View matrix; unused.
 * @param context Packet building context; unused.
 */
void FieldPanelTransform::build_packet(const void* matrix, void* context)
{
    LibPanel* panel = this->panel;

    if (panel == 0)
    {
        return;
    }

    if (!(panel->enabled && panel->visible))
    {
        return;
    }

    u32* direct;
    LibContainer* container = panel->container;

    if (container == 0)
    {
        return;
    }

    if (!(container->visible && container->draws_enabled))
    {
        return;
    }

    panel->draws_itself = !draws_panel;

    if (draws_panel)
    {
        resident_packet_rewind(packet);
        u64* buffer = reinterpret_cast<u64*>(resident_packet_reserve(packet, 0));
        buffer[0] = 0;
        u32* vif = reinterpret_cast<u32*>(buffer + 1);
        vif[0] = 0x06008000;
        direct = vif + 1;
        LibPanelDrawArgs args;
        args.position = &container->translation;
        args.rect = panel->transition_state == 0 ? &panel->rect : &panel->transition_rect;
        args.depth = container->depth + panel->depth_offset;
        args.colors = panel->colors;
        args.alpha = container->alpha * panel->draw_alpha / 128.0f;
        args.fill_level = panel->fill_level;
        args.depth_masked = panel->depth_masked;
        args.dim_fill = panel->dim_fill;
        u8* end = lib_panel_write_packet(panel, reinterpret_cast<u8*>(buffer) + 0x10, &args);
        resident_packet_align_cursor(packet, end);
        quadwords = resident_packet_end_unmask_path3(packet);
        *direct = VIF_DIRECTHL(quadwords - 2);
        packet_built = 1;
    }
}

/** @brief Destroy the transform once the panel has let go of it. */
void FieldPanelTransform::update()
{
    if (panel == 0)
    {
        destroy();
    }
}

/**
 * @brief Attach the panel and allocate the transform's packet.
 * @param object Transform to set up.
 * @param panel Owning panel.
 * @return 1 when the packet was allocated, else 0.
 */
s32 attach_panel(FieldPanelTransform* object, LibPanel* panel)
{
    object->panel = panel;
    object->packet = new (0) LibPacketBuffer(0x100);

    if (object->packet == 0)
    {
        return 0;
    }

    return 1;
}

// TODO: The target inlines all six Lib base destructors, one more level than the default depth allows.
#pragma push
#pragma inline_depth(6)

/** @brief Free the packet buffer. */
FieldPanelTransform::~FieldPanelTransform()
{
    if (packet != 0)
    {
        delete packet;
        packet = 0;
    }
}
#pragma pop

/** @brief Set up the transform with draw flag 0x400 and type 0x6FF9, with no packet and no panel. */
FieldPanelTransform::FieldPanelTransform()
{
    build_pass = 0;
    set_draw_flags(LIB_DRAW_FLAG_0400);
    set_type_id(0x6FF9);
    packet = 0;
    panel = 0;
    draws_panel = 0;
}
