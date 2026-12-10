#include "include_asm.h"
#include "overlays/1067-00/text_002F3310.h"
#include "main/dma_queue.h"
#include "overlays/1067-00/text_00200710.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/1067-00/text_00212560.h"
#include "overlays/1067-00/text_0024DE80.h"
#include "overlays/1067-00/text_002541F0.h"
#include "overlays/1067-00/text_00257750.h"
#include "overlays/1067-00/text_0027E520.h"
#include "overlays/1067-00/text_002AE9E0.h"
#include "overlays/1067-00/text_002E1870.h"
#include "overlays/lib/panel.h"
#include "overlays/lib/renderer.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "overlays/lib/transitions.h"
#include "sdk/main/libkernl_00121940.h"
#include "sdk/main/libc_guess_00137290.h"
#include "overlays/lib/camera.h"
#include "overlays/lib/render_buffer.h"
#include "overlays/1067-00/text_002BE0A0.h"
#include "main/archive.h"
#include "main/resource_queue.h"


extern "C" void* D_001B6610;

extern LibDisplayManager* g_scene_display_manager;

extern "C" void lib_draw_buffer_end(LibDrawBuffer* buffer, u8 mode, float distance, s32 flag);

/** Eight bytes of stream data that tell a movie player the movie has ended. */
struct FieldMovieEndMarker
{
    u8 bytes[8];
};

/** The end marker of the credits movie, an MPEG padding packet header. */
extern "C" FieldMovieEndMarker D_001B6018;

extern LibCamera* g_scene_camera;

struct FieldCreditsModel
{
    u8 unk00[0xC];
    float height;
};

extern "C" const FieldCreditsModel D_31C2A0[];

/**
 * @brief Set or clear one packed flag in the resident runtime values.
 * @param index Flag index.
 * @param value New flag state; any nonzero value sets it.
 */
static inline void set_runtime_flag(s32 index, u32 value)
{
    FieldRuntimeValues* values = (FieldRuntimeValues*)resident_find_entry(resident_get_entry_table(resident_get_system()), 4);
    values->unk04[index / 8] = (values->unk04[index / 8] & ~(1 << (index % 8))) | ((value != 0) << (index % 8));
}

/** @brief Destroy the object. */
FieldClass15BA10::~FieldClass15BA10()
{
}

/** @brief Run the memory card check, then the script events chosen by the script's result variables. */
void FieldClass15BA10::update()
{
    ResidentContext* context = g_field_context_ref->context;
    FieldClass151D40* script = reinterpret_cast<FieldClass151D40*>(context->unk38);
    FieldScriptRecord217590* record;

    switch (unk18)
    {
    case 0:
        if (unk14 == 0)
        {
            unk14 = new (0) FieldObject15B9A0;
        }

        if (unk14 != 0 && func_002EDB20(static_cast<FieldObject15B9A0*>(unk14), 0))
        {
            g_update_list->append_node(unk14, -1);
            unk18 = 1;
        }
        break;
    case 1:
        if (func_002ECF80(static_cast<FieldObject15B9A0*>(unk14)))
        {
            s32 first = func_002ECF90(static_cast<FieldObject15B9A0*>(unk14), 0);
            s32 second = func_002ECF90(static_cast<FieldObject15B9A0*>(unk14), 1);

            if (first > 0 || second > 0)
            {
                unk18 = 2;
            }
            else
            {
                unk18 = 0x7F;
            }
        }
        break;
    case 2:
        record = func_00217590(reinterpret_cast<FieldScriptObject151D40*>(script), 0);

        if (record != 0)
        {
            script->func_0021DC60(record->offset, record->packet);
        }

        script->variables[29] = 1;
        unk18 = 3;
        break;
    case 3:
        if (script->variables[29] == 0)
        {
            switch (script->variables[27])
            {
            case 1:
                set_runtime_flag(0x83E, 0);

                if (unk14 != 0)
                {
                    lib_object_detach_owner(unk14);
                    unk14->func_001DD7B0();
                    unk14 = 0;
                }

                func_00254230(g_field_context_ref->context->unk44, 7, 0x12, 0.0f);
                unk18 = 0x7E;
                break;
            case 2:
                unk18 = 0x7D;
                break;
            }
        }
        break;
    case 4:
        if (script->variables[29] == 0)
        {
            if (script->variables[27] == 2)
            {
                unk18 = 0x7F;
            }
            else
            {
                unk18 = 2;
            }
        }
        break;
    case 0x7D:
        record = func_00217590(reinterpret_cast<FieldScriptObject151D40*>(script), 1);

        if (record != 0)
        {
            script->func_0021DC60(record->offset, record->packet);
        }

        script->variables[29] = 1;
        unk18 = 4;
        break;
    case 0x7E:
        if (!context->unkdd.unk6)
        {
            if (func_00217600(context->unk38, 0x83E))
            {
                unk18 = 0x7D;
            }
            else
            {
                unk18 = 0x7F;
            }
        }
        break;
    case 0x7F:
        script->variables[0] = 1;
        lib_object_detach_owner(this);
        func_001DD7B0();
        break;
    }
}

/** @brief Release the held list object, then delete this object. */
void FieldClass15BA10::func_001DD7B0()
{
    if (unk14 != 0)
    {
        lib_object_detach_owner(unk14);
        unk14->func_001DD7B0();
        unk14 = 0;
    }

    delete this;
}

/** @brief Clear the child and the state byte, and script variable 0. */
FieldClass15BA10::FieldClass15BA10()
{
    unk18 = 0;
    unk14 = 0;
    reinterpret_cast<FieldClass150DC0*>(g_field_context_ref->context->unk38)->variables[0] = 0;
}

/** @brief Destroy the object. */
FieldClass15BA30::~FieldClass15BA30()
{
}

/**
 * @brief Report this object's default list kind.
 * @return Always 9.
 */
s32 FieldClass15BA30::get_default_list_kind()
{
    return 9;
}

/** @brief Step through the scene switch: hide the field, run the FieldClass15BA70 object, then restore the field. */
void FieldClass15BA30::update()
{
    switch (unk18)
    {
    case 0:
    {
        g_program_running = false;
        FieldClass156B50* owner = static_cast<FieldClass156B50*>(g_field_context_ref->context->unk20);
        owner->unk34_5 = 1;
        owner->unk34_4 = 1;

        if (g_field_context_ref->context->unk08->unke0 != 0)
        {
            func_0024E7C0(reinterpret_cast<FieldOwner24E860*>(g_field_context_ref->context->unk08->unke0));
        }

        unk18++;
        break;
    }
    case 3:
        func_002B0D80(g_field_context_ref->context, 1, 0x7F000000);
        func_00258170(g_field_context_ref->context->unk08);
        unk18++;
        break;
    case 4:
        unk14 = new (0) FieldClass15BA70(g_display);
        g_update_list->append_node(unk14, -1);
        unk18++;
        break;
    case 5:
        if (!static_cast<FieldClass15BA70*>(unk14)->unk1d44)
        {
            return;
        }

        lib_object_detach_owner(unk14);
        unk18++;
        break;
    case 0xD:
        FlushCache(0);

        if (unk14 != 0)
        {
            unk14->destroy();
            unk14 = 0;
        }

        unk18++;
        break;
    case 0x11:
        func_002B0D80(g_field_context_ref->context, 0, 0x7F000000);
        func_00258170(g_field_context_ref->context->unk08);
        static_cast<FieldClass156B50*>(g_field_context_ref->context->unk20)->unk34_5 = false;
        unk18++;
        break;
    case 0x12:
        g_program_running = 1;
        reinterpret_cast<FieldClass150DC0*>(g_field_context_ref->context->unk38)->variables[0] = 1;
        g_field_context_ref->context->unkdd.unk0 = false;
        lib_object_detach_owner(this);
        func_001DD7B0();
        unk18++;
        break;
    default:
        unk18++;
        break;
    }
}

/** @brief Clear the child and the state, clear script variable 0 and set context flag 0xDD bit 0. */
FieldClass15BA30::FieldClass15BA30()
{
    reinterpret_cast<FieldClass150DC0*>(g_field_context_ref->context->unk38)->variables[0] = 0;
    g_field_context_ref->context->unkdd.unk0 = 1;
    unk14 = 0;
    unk18 = 0;
}

/** @brief Detach this object, release the held list object and delete this object. */
void FieldClass15BA50::func_001DD7B0()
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
void FieldClass15BA50::set_rectangle(s32 x, s32 y, s32 width, s32 height, u32 color, s32 depth)
{
    LibDrawSettings settings;

    lib_draw_buffer_begin(draw_buffer, 0, 1);
    func_002BE0A0(&settings);
    settings.unk06 = 0;
    settings.blend_mode = 1;
    settings.prim = 0x5C;
    settings.unk05 = 1;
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

/** @brief Release the held list object and destroy this object. */
FieldClass15BA50::~FieldClass15BA50()
{
    if (model != 0)
    {
        model->destroy();
    }
}

/** @brief Scroll the lines up, dropping each one that leaves the top, and move the models with them. */
void FieldClass15BA70::scroll()
{
    s32 i;

    for (i = 0; i < 200; i++)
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
                lines[i]->set_position(lines[i]->unk18.unk00, line_y[i]);
            }
        }
    }

    for (s32 j = 0; j < 10; j++)
    {
        if (!(model_y[j] < -900.0f) && models[j] != 0)
        {
            model_y[j] -= 0.93333334f * speed * g_frame_seconds;

            if (model_y[j] < -374.0f)
            {
                lib_object_detach_owner(models[j]);
                models[j]->func_001DD7B0();
                models[j] = 0;

                if (unk374[j] != 0)
                {
                    lib_object_detach_owner(unk374[j]);
                    unk374[j]->func_001DD7B0();
                    unk374[j] = 0;
                }

                if (unk39c[j] != 0)
                {
                    lib_object_detach_owner(unk39c[j]);
                    unk39c[j]->func_001DD7B0();
                    unk39c[j] = 0;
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
void FieldClass15BA70::fade_lines()
{
    s32 i;

    for (i = 0; i < 200; i++)
    {
        FieldLineFade15BA70* fade = &fades[i];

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

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002F3310", func_002F4730);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002F3310", func_002F4E40);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002F3310", func_002F52D0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002F3310", func_002F61A0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002F3310", add_raised_line__16FieldClass15BA70FiUc);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002F3310", func_002F70D0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002F3310", func_002F7CD0);

/**
 * @brief Measure a credits script: sum its pauses, fixed gaps and model heights, then work out the scroll rate.
 * @param object Credits scene; the scroll spacing is stored at 0x1D3C.
 * @param command Script of float words, each command followed by its operands.
 * @param duration Time the scroll should take.
 * @return Scroll rate.
 */
extern "C" float func_002F8590(FieldClass15BA70* object, const float* command, float duration)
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
        case 4:
            wait += *command++;
            break;
        case 24:
            if (!object->unk1cfc)
            {
                wait += *command++;
            }
            else
            {
                command++;
            }

            break;
        case 2:
            pause += *command++;
            break;
        case 5:
        case 6:
        case 7:
            command++;
            break;
        case 12:
            height += 40.0f * *command++;
            break;
        case 13:
        case 20:
            command++;
            height += 40.0f;
            break;
        case 14:
        case 21:
            command++;
            height += 68.0f;
            break;
        case 25:
            if (object->unk1cfc == 1)
            {
                height += 40.0f;
            }

            command++;
            break;
        case 15:
        case 22:
            command++;
            height += 40.0f;
            break;
        case 11:
            command++;
            height += 40.0f;
            break;
        case 19:
            command++;
            height += 0.8f * 36.0f;
            break;
        case 17:
            command += 2;
            height += 36.0f;
            break;
        case 18:
            command += 3;
            height += 36.0f;
            break;
        case 23:
        {
            s32 model = (s32)command[0];
            float scale = command[1];
            command += 2;
            height += 1.2857143f * (8.0f + scale * D_31C2A0[model].height);
            break;
        }
        case 8:
            command++;
            break;
        case 1:
            running = false;
            break;
        case 0:
        case 3:
        case 9:
        case 10:
        case 16:
            break;
        }
    } while (running);

    float remaining = duration - wait;
    float total = 840.0f + height;
    float rate = remaining / (pause + 0.0125f * total);

    object->unk1d3c = total / (remaining - rate * pause);
    return rate;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002F3310", update__16FieldClass15BA70Fv);

/** @brief Release the containers, lines, models, resource buffers, movie player and its heap. */
FieldClass15BA70::~FieldClass15BA70()
{
    s32 i;

    if (unk1c != 0)
    {
        static_cast<LibCallbackTransform&>(*unk1c).destroy();
    }

    if (unk18 != 0)
    {
        static_cast<LibCallbackTransform&>(*unk18).destroy();
    }

    if (unk14 != 0)
    {
        static_cast<LibCallbackTransform&>(*unk14).destroy();
    }

    if (unk20 != 0)
    {
        static_cast<LibCallbackTransform&>(*unk20).destroy();
    }

    if (unk344 != 0)
    {
        unk344->destroy();
    }

    if (unk348 != 0)
    {
        unk348->destroy();
    }

    for (i = 0; i < 200; i++)
    {
        if (lines[i] != 0)
        {
            lines[i]->destroy();
        }
    }

    for (s32 j = 0; j < 10; j++)
    {
        if (models[j] != 0)
        {
            lib_object_detach_owner(models[j]);
            models[j]->func_001DD7B0();
        }

        if (unk374[j] != 0)
        {
            lib_object_detach_owner(unk374[j]);
            unk374[j]->func_001DD7B0();
        }

        if (unk39c[j] != 0)
        {
            lib_object_detach_owner(unk39c[j]);
            unk39c[j]->func_001DD7B0();
        }
    }

    delete[] unk1d08;

    if (unk1d18 != 0)
    {
        lib_release_resource_slot(g_field_runtime, unk1d18);
    }

    delete[] unk1d0c;
    delete[] unk1d10;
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
FieldClass15BA70::FieldClass15BA70(LibCameraContext* display)
{
    this->display = display;
    unk1c = 0;
    unk18 = 0;
    unk14 = 0;
    unk20 = 0;
    unk344 = 0;
    unk348 = 0;
    state = 0;
    unk1d1c = 30;
    unk1d44 = 0;
    unk1d08 = (ResidentResourceHeader*)memalign(0x40, resident_get_resource_size(g_resource_archive, 0x42));
    resident_queue_resource_request(g_resource_queue, 0x42, unk1d08, 1, 0x34BC0, 0, 0, 0, 1);
    unk1d0c = 0;
    unk1d18 = 0;

    for (s32 i = 0; i < 10; i++)
    {
        models[i] = 0;
        unk374[i] = 0;
        unk39c[i] = 0;
        model_y[i] = -1000.0f;
    }

    unk1d10 = 0;
    static_cast<LibRenderer*>(g_renderer)->unk40ce = 0;

    for (s32 i = 0; i < 200; i++)
    {
        lines[i] = 0;
        fades[i].step = 0;
        line_y[i] = -100.0f;
    }

    settings = (LibSystemSettings*)resident_find_entry(resident_get_entry_table(resident_get_system()), 1);

    if (settings->widescreen)
    {
        unk1d2c = 0.75f;
        unk1d38 = 1;
        unk1d30 = 1.2f;
        g_scene_camera->pixel_aspect = (4.0f * (1.3333334f * (1.0714285f * (float)this->display->display_area.height) /
                                                (float)this->display->display_area.width)) /
                                       3.0f;
        g_scene_camera->horizontal_fov = 1.855634f;
    }
    else
    {
        unk1d2c = 1.0f;
        unk1d38 = 0;
        unk1d30 = 0.9f;
        g_scene_camera->pixel_aspect =
            (1.3333334f * (1.0714285f * (float)this->display->display_area.height)) / (float)this->display->display_area.width;
        g_scene_camera->horizontal_fov = 1.5707964f;
    }

    unk1d34 = 320.0f;
    unk1cfc = 0;

    if (!unk1cfc)
    {
        unk1d45 = 0;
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
        FieldMovieEndMarker marker = D_001B6018;
        LibMoviePlayer* player = movie;
        player->unk15E797 = 1;

        for (s32 j = 0; j < 8; j++)
        {
            player->unk15E798[j] = marker.bytes[j];
        }

        player->unk15E7A0 = 0x13F9;
        unk1d30 *= 0.8f;
        unk1d34 += 47.999996f;
        movie->decoder.unk15E645 = 0;
        movie->unk15E796 = 1;

        if (((LibSystemSettings*)resident_find_entry(resident_get_entry_table(resident_get_system()), 1))->widescreen)
        {
            unk1d34 -= 16.0f;
            movie->decoder.state->set_scale(0.75f, 1.0f);
            movie->decoder.state->set_words(0x750, 0x800, 0xFFE3D0);
        }
    }
    else
    {
        movie_heap = 0;
        movie = 0;
    }

    unk1d28 = unk1d30;
    unk1d46 = 0;
    resident_sound_stop_music(g_sound, 0, -1);
    unk1d48 = 0;
}

/** @brief Draw in bucket 2. */
void FieldClass15BA90::set_default_draw_bucket()
{
    draw_bucket = 2;
}

/**
 * @brief Send the packet to channel 1 (VIF1) in normal mode.
 * @param channel DMA channel; unused.
 */
void FieldClass15BA90::submit_dma(u32 channel)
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
void FieldClass15BA90::complete_dma(u32 channel)
{
    lib_finish_packet(this);
}

/** @brief Queue the object's DMA submission. */
void FieldClass15BA90::render()
{
    resident_dma_queue_push(reinterpret_cast<ResidentDmaQueue*>(D_001B6610), this);
}

/**
 * @brief Rebuild the panel's packet while the panel and its container are shown and the panel is pending.
 * @param matrix View matrix; unused.
 * @param context Packet building context; unused.
 */
void FieldClass15BA90::build_packet(const void* matrix, void* context)
{
    LibPanel* panel = this->panel;

    if (panel == 0)
    {
        return;
    }

    if (!(panel->unk3d && panel->visible))
    {
        return;
    }

    u32* direct;
    LibContainer* container = panel->container;

    if (container == 0)
    {
        return;
    }

    if (!(container->unkab && container->unkad))
    {
        return;
    }

    panel->unk8c = !pending;

    if (pending)
    {
        resident_packet_rewind(packet);
        u64* buffer = reinterpret_cast<u64*>(resident_packet_reserve(packet, 0));
        buffer[0] = 0;
        u32* vif = reinterpret_cast<u32*>(buffer + 1);
        vif[0] = 0x06008000;
        direct = vif + 1;
        LibPanelDrawArgs args;
        args.position = &container->translation;
        args.rect = panel->transition_state == 0 ? &panel->unk18 : &panel->unk50;
        args.address = container->unka4 + panel->unk34;
        args.colors = panel->colors;
        args.alpha = container->unkE0 * panel->draw_alpha / 128.0f;
        args.unk84 = panel->unk84;
        args.unk8b = panel->unk8b;
        args.unk8a = panel->unk8a;
        u8* end = func_004C4B90(panel, reinterpret_cast<u8*>(buffer) + 0x10, &args);
        resident_packet_align_cursor(packet, end);
        quadwords = resident_packet_end_unmask_path3(packet);
        *direct = VIF_DIRECTHL(quadwords - 2);
        unk63 = 1;
    }
}

/** @brief Destroy the transform once the panel has let go of it. */
void FieldClass15BA90::update()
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
extern "C" s32 func_002F99F0(FieldClass15BA90* object, LibPanel* panel)
{
    object->panel = panel;
    object->packet = new (0) FieldClass1525F0(0x100);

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
FieldClass15BA90::~FieldClass15BA90()
{
    if (packet != 0)
    {
        delete packet;
        packet = 0;
    }
}

#pragma pop

/** @brief Set up the transform with draw flag 0x400 and type 0x6FF9, with no packet and no panel. */
FieldClass15BA90::FieldClass15BA90()
{
    unk65 = 0;
    set_draw_flags(LIB_DRAW_FLAG_0400);
    set_type_id(0x6FF9);
    packet = 0;
    panel = 0;
    pending = 0;
}
