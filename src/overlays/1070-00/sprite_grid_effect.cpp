#include "include_asm.h"
#include "overlays/1070-00/text_00223F90.h"
#include "overlays/1070-00/text_00284BF0.h"
#include "overlays/lib/tracks.h"
#include "overlays/1067-00/object_lists.h"
#include "overlays/1067-00/sprite_grid_effect.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/1067-00/cell_drift_vu0.h"
#include "overlays/lib/grid_frame_vu0.h"
#include "ee.h"
#include "main/resident_data.h"
#include "vu0.h"
#include "main/object.h"
#include "overlays/lib/grid_emitter.h"
#include "overlays/lib/renderer.h"
#include "overlays/lib/camera_context.h"
#include "overlays/1067-00/field_delta.h"
#include "overlays/1067-00/field_random.h"
#include "main/utility.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "overlays/1067-00/field_class_154E20_inlines.h"
#include "overlays/1067-00/player_actor.h"
#include "overlays/1067-00/resource_requests.h"
#include "overlays/1067-00/buffer_slots.h"
#include "overlays/1067-00/field_change.h"
#include "sdk/main/libkernl_00121940.h"
#include "sdk/main/libc_guess_00137290.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/1067-00/menu_manager.h"
#include "overlays/1067-00/menu_runtime.h"
#include "angle.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/1067-00/enemy_actor.h"
#include "overlays/1067-00/event_actor.h"
#include "overlays/1067-00/field_transition.h"
#include "overlays/1067-00/shadow_object.h"
#include "overlays/1067-00/foot_placement.h"
#include "overlays/1067-00/height_map_object.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/1067-00/idle_command_list.h"
#include "overlays/1067-00/shape_channel.h"
#include "overlays/1067-00/field_frame.h"
#include "overlays/lib/clip_region.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/scene_objects.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/lib/shape.h"
#include "overlays/lib/shape_vu0.h"
#include "overlays/lib/transform_inlines.h"
#include "overlays/lib/link_system.h"
#include "overlays/lib/model.h"
#include "overlays/1067-00/animated_actor.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/1067-00/actor_face.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/1067-00/battle_resource_preloader.h"
#include "overlays/1067-00/resource_loader_list.h"
#include "clamp.h"
#include "overlays/lib/quaternion_track.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/1067-00/particle_effects.h"
#include "overlays/1067-00/script_flow_commands.h"
#include "overlays/1067-00/battle_start.h"
#include "overlays/1067-00/named_actor.h"
#include "overlays/1067-00/field_script.h"
#include "main/input.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/1067-00/retained_field.h"
#include "overlays/1067-00/camera_shake.h"
#include "overlays/1067-00/pad_vibration.h"
#include "overlays/lib/character.h"
#include "main/sound.h"
#include "main/sound_set.h"
#include "main/system.h"
#include "main/entry_table.h"
#include "overlays/lib/image_capture.h"
#include "overlays/lib/save_data.h"
#include "overlays/1067-00/field_settings.h"
#include "overlays/1067-00/script_camera_commands.h"
#include "sdk/main/libc_0013C6D0.h"
#include "overlays/lib/depth_of_field.h"
#include "overlays/1067-00/script_sound_commands.h"
#include "main/decode_stream.h"
#include "overlays/1067-00/field_archive.h"
#include "main/heap.h"
#include "overlays/1067-00/menu_camera.h"
#include "overlays/1067-00/door_state.h"
#include "overlays/1067-00/script_field_commands.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/1067-00/field_shapes.h"
#include "overlays/lib/light_list.h"
#include "overlays/lib/scene.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "overlays/1067-00/field_loader_storage.h"
#include "overlays/1067-00/named_actor_inlines.h"
#include "sdk/main/libc_guess_0013C948.h"
#include "sdk/main/libc_guess_0013CD50.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/1067-00/camera_motion.h"

/** Partial callback interface with a method at offset 0x58. */
class FieldCallbackDispatch58
{
public:
    virtual void slot08();

    virtual void slot0c();

    virtual void slot10();

    virtual void slot14();

    virtual void slot18();

    virtual void slot1c();

    virtual void slot20();

    virtual void slot24();

    virtual void slot28();

    virtual void slot2c();

    virtual void slot30();

    virtual void slot34();

    virtual void slot38();

    virtual void slot3c();

    virtual void slot40();

    virtual void slot44();

    virtual void slot48();

    virtual void slot4c();

    virtual void slot50();

    virtual void slot54();

    virtual void callback(u32 first, u32 second);
};

struct FieldFloatTargetD690
{
    u8 pad00[0x28];
    u32 value28;
    u8 pad2c[0xB8];
    float valueE4;
};

struct FieldFloatSourceD690
{
    u8 pad00[0xAF0];
    float valueAF0;
};

struct FieldOptionalValue2F170
{
    u8 pad00[0x618];
    u32 present;
};

struct FieldIndexedTable2FCE0
{
    u8 pad00[0x10];
    s32 count;
    u8 pad14[0x0C];
    void* table;
};

s32 func_0022D5F0(void* object)
{
    return 0;
}

FieldPrecipitationGrid::~FieldPrecipitationGrid()
{
}

s32 func_0022D680(void* object)
{
    return 3;
}

void func_0022D690(void* object, const void* source)
{
    FieldFloatTargetD690* target = (FieldFloatTargetD690*)object;
    const FieldFloatSourceD690* input = (const FieldFloatSourceD690*)source;
    target->value28 = 0;
    target->valueE4 = input->valueAF0;
}

float func_0022D6A0(void* object)
{
    return 2500.0f;
}

s32 func_0022D6C0(void* object)
{
    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/sprite_grid_effect", func_0022D6D0);

/** @brief Start with a zero vector and a zero scalar. */
FieldPrecipitationCell::FieldPrecipitationCell()
{
    floor = 0.0f;
    velocity = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
}

FieldPrecipitationCell::~FieldPrecipitationCell()
{
}

/**
 * @brief Move the live cells by their velocity, copy them into an output batch with the column offsets applied,
 *        grow the vf26/vf27 bounds and retire cells whose time runs out above their height limit.
 * @param capacity Output budget, counted in steps of the column count.
 * @param output FieldParticleOutput records, one per column.
 * @return Entries used.
 */
s32 FieldPrecipitationGrid::fill_batch(s32 capacity, void* output)
{
    FieldParticleOutput* record = static_cast<FieldParticleOutput*>(output);
    s32 processed = 0;
    float frame = g_frame_seconds;
    FieldVec4A step;
    step.w = 60.0f * frame;
    // TODO: Named constants in this order are the only shape I found that gives the target's float registers.
    float zero = 0.0f;
    float decay = 2.0f * frame;
    float offset = 500.0f;
    float first_rise = 125.0f;
    float third_rise = 50.0f;
    float second_rise = 75.0f;
    vu0_load_drift_step(&step);

    while (processed < capacity && cursor < cell_count)
    {
        if (!live_cells->test(cursor))
        {
            cursor++;
            continue;
        }

        FieldPrecipitationCell* cell = &cells[cursor];
        FieldVec4A* position = &cell->position;
        FieldVec4A* velocity = &cell->velocity;
        vu0_load_cell_motion(position, velocity);
        FieldVec4A* colour = &cell->color;
        record->colour.set(*colour);
        float life = cell->life;
        record->colour.w = sprite_scale * life;
        vu0_scale_cell_velocity();
        record->size.y = record->size.z = cell->size;
        vu0_move_cell();
        *(u32*)&record->size.w = cell->variant & 0xFF;
        vu0_store_vf1_twice(position, &record->position);
        record->size.x = velocity->w;
        vu0_extend_bounds_vf1();

        for (s32 i = 1; i < columns; i++)
        {
            record[i].position = record[0].position;
            record[i].colour = record[0].colour;
            record[i].size = record[0].size;
            FieldParticleOutput* copy = &record[i];

            switch (i)
            {
            case 1:
                copy->position.x -= offset;
                copy->position.y += first_rise;
                break;

            case 2:
                copy->position.z -= offset;
                copy->position.y += second_rise;
                break;

            case 3:
                copy->position.x -= offset;
                copy->position.y += third_rise;
                copy->position.z -= offset;
                break;
            }

            if (columns - 1 == i)
            {
                vu0_load_vf1(&record[i]);
                vu0_extend_bounds_vf1();
            }
        }

        float limit = cell->floor;

        if (cell->position.y > limit)
        {
            cell->life -= decay;

            if (cell->life <= zero)
            {
                live_cells->reset(cursor);
            }
        }

        processed += columns;
        record += columns;
        cursor++;
    }

    return processed;
}

void func_0022DE80(void* object)
{
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/sprite_grid_effect", func_0022DE90);

/** @brief Create the linked objects once the field has a current object, then run the queued steps after the delay. */
void FieldPrecipitationEffect::update()
{
    if (!model_created)
    {
        if (g_field_context_ref->context->loader->current_object)
        {
            create_model();
            model_created = 1;
        }
    }
    else
    {
        if (prewarm_pending)
        {
            if (ramp_and_wind.z > 0.0f)
            {
                ramp_and_wind.z -= g_frame_ticks;
                return;
            }

            if (image_model != 0)
            {
                image_model->update_transform_matrix();
            }

            for (s32 i = 0; i < GRID_EFFECT_EXTRA_MODEL_COUNT; i++)
            {
                if (extra_models[i] != 0)
                {
                    extra_models[i]->update_transform_matrix();
                }
            }

            lib_renderer_update_lights(static_cast<LibRenderer*>(g_renderer));

            for (s32 step = 0; step < prewarm_step_count(); step++)
            {
                emit_step();

                if (image_model != 0 && !(image_model->draw_flags & LIB_DRAW_CULLED))
                {
                    image_model->update();
                }

                for (s32 j = 0; j < GRID_EFFECT_EXTRA_MODEL_COUNT; j++)
                {
                    if (extra_models[j] != 0 && !(extra_models[j]->draw_flags & LIB_DRAW_CULLED))
                    {
                        extra_models[j]->update();
                    }
                }
            }

            prewarm_pending = 0;
        }

        emit_step();
    }
}

s32 func_0022EAB0(void* object)
{
    return 240;
}

/**
 * @brief Set up the linked image model: primitive scaled by primitive_scale (its sign picks the mode), fog on, flags and
 *        FISP image 0.
 * @param target Linked image model.
 */
void FieldPrecipitationEffect::setup_model(LibImageModel* target)
{
    target->set_primitive(3, !(primitive_scale < 0.0f), 1, primitive_scale);
    target->set_fog_enabled(1);
    target->pauses_when_culled = 0;
    target->culled_grace_time = 0.0f;
    target->blend_bucket = 1;
    target->bounds_padding = 1.0f;

    void* data = g_field_context_ref->context->archives->find_entry_data(LIB_IMAGE_SET_CHUNK_MAGIC, 0, 0);

    if (data)
    {
        target->set_image(reinterpret_cast<LibResourceChunkHeader*>((reinterpret_cast<u32>(data) + 0x7F) & ~0x7F), 0);
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/sprite_grid_effect", func_0022EB80);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/sprite_grid_effect", func_0022EE90);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/sprite_grid_effect", func_0022F050);

FieldScaledImageModel::~FieldScaledImageModel()
{
}

s32 func_0022F140(void* object)
{
    return 7;
}

s32 func_0022F150(void* object)
{
    return 0;
}

s32 func_0022F160(void* object)
{
    return 0;
}

void* func_0022F170(const void* object)
{
    const FieldOptionalValue2F170* state = (const FieldOptionalValue2F170*)object;

    if (state->present != 0)
    {
        return (u8*)object + 0x620;
    }

    return 0;
}

/** @brief Release both extra image models, then destroy the object. */
FieldPrecipitationEffect::~FieldPrecipitationEffect()
{
    for (s32 i = 0; i < GRID_EFFECT_EXTRA_MODEL_COUNT; i++)
    {
        if (extra_models[i] != 0)
        {
            lib_image_model_release(extra_models[i]);

            if (extra_models[i] != 0)
            {
                lib_object_detach_owner(extra_models[i]);
                extra_models[i]->destroy();
                extra_models[i] = 0;
            }
        }
    }
}

/** @brief Release both extra image models, the linked image model and any unborrowed grid. */
void FieldPrecipitationEffect::release_model_and_grid()
{
    for (s32 i = 0; i < GRID_EFFECT_EXTRA_MODEL_COUNT; i++)
    {
        if (extra_models[i] != 0)
        {
            lib_image_model_release(extra_models[i]);
        }

        if (extra_models[i] != 0)
        {
            extra_models[i]->destroy();
            extra_models[i] = 0;
        }
    }

    if (image_model != 0)
    {
        lib_image_model_release(image_model);

        if (image_model != 0)
        {
            image_model->destroy();
            image_model = 0;
        }
    }

    if (particle_grid != 0 && particle_grid->borrowed == 0)
    {
        delete particle_grid;
        particle_grid = 0;
    }
}

/**
 * @brief Set or clear bit 0 of the draw flags of every linked image model.
 * @param enabled Nonzero to set the flag.
 */
void FieldPrecipitationEffect::set_hidden(s32 enabled)
{
    s32 i;

    if (image_model != 0)
    {
        if (enabled)
        {
            image_model->draw_flags |= 1;
        }
        else
        {
            image_model->draw_flags = image_model->draw_flags & ~1;
        }
    }

    for (i = 0; i < GRID_EFFECT_EXTRA_MODEL_COUNT; i++)
    {
        if (extra_models[i] != 0)
        {
            if (enabled)
            {
                extra_models[i]->draw_flags |= 1;
            }
            else
            {
                extra_models[i]->draw_flags = extra_models[i]->draw_flags & ~1;
            }
        }
    }
}

/**
 * @brief Advance the active cells' frame vectors and playback state into an output batch.
 * @param capacity Output budget, counted in steps of the column count.
 * @param output FieldGridOutputRecord records, each cell written at the start of its row.
 * @param preserve_row_vector Nonzero to keep the first secondary element's vector.
 */
void FieldAnimatedPrecipitationBatch::advance_into_batch(s32 capacity, void* output, s32 preserve_row_vector)
{
    if (frame_header == 0)
    {
        return;
    }

    FieldGridOutputRecord* record = static_cast<FieldGridOutputRecord*>(output);
    s32 columns = this->columns;
    s32 index = cursor;
    s32 cells = cell_count;
    u64* words = live_cells->bits;
    u64 mask = (u64)1 << (index & 63);
    s32 word_index = index / 64;
    u64 active_word = words[word_index++];

    if (skip_frame_playback != 0)
    {
        s32 consumed = 0;
        vu0_set_grid_frame_delta(g_frame_seconds);

        if (columns == 1)
        {
            while (consumed < capacity && index < cells)
            {
                u64 active = active_word & mask;
                mask <<= 1;

                if (mask == 0)
                {
                    mask = 1;
                    active_word = words[word_index++];
                }

                if (active == 0)
                {
                    index++;
                    continue;
                }

                FieldGridFrameMotion* state = &this->cells[index];
                vu0_load_grid_frame_vectors(&state->value, &state->rate);
                index++;
                ee_prefetch(&this->cells[index]);
                vu0_advance_grid_frame_vector();
                consumed += columns;
                vu0_store_grid_frame_vector(&record->frame_vector);
                vu0_store_grid_frame_vector(&state->value);
                record += columns;
            }
        }
        else
        {
            while (consumed < capacity && index < cells)
            {
                u64 active = active_word & mask;
                mask <<= 1;

                if (mask == 0)
                {
                    mask = 1;
                    active_word = words[word_index++];
                }

                if (active == 0)
                {
                    index++;
                    continue;
                }

                FieldGridFrameMotion* state = &this->cells[index];

                if (sub_elements != 0)
                {
                    FieldGridFrameVector* previous = &sub_elements[index * (columns - 1)].frame_vector;

                    if (preserve_row_vector == 0)
                    {
                        previous->packed = state->value.packed;
                    }

                    previous->components.frame_index = 0;
                }

                vu0_load_grid_frame_vectors(&state->value, &state->rate);
                index++;
                ee_prefetch(&this->cells[index]);
                vu0_advance_grid_frame_vector();
                consumed += columns;
                vu0_store_grid_frame_vector(&record->frame_vector);
                vu0_store_grid_frame_vector(&state->value);
                record += columns;
            }
        }
    }
    else
    {
        s32 consumed = 0;
        s32 frame_count = frame_header->frame_count;
        s32 loop_mode = frame_header->loop_mode;
        float frame_seconds = 1.0f / 60.0f;
        vu0_set_grid_frame_delta(g_frame_seconds);

        if (columns == 1)
        {
            while (consumed < capacity && index < cells)
            {
                u64 active = active_word & mask;
                mask <<= 1;

                if (mask == 0)
                {
                    mask = 1;
                    active_word = words[word_index++];
                }

                if (active == 0)
                {
                    index++;
                    continue;
                }

                FieldGridFrameMotion* state = &this->cells[index];
                FieldGridFrameState* frame = &state->frame;
                frame->remaining_time -= g_frame_seconds;
                s32 frame_index = frame->frame_index;
                vu0_load_grid_frame_vectors(&state->value, &state->rate);

                while (frame->remaining_time <= 0.0f)
                {
                    frame_index += frame->reverse != 0 ? -1 : 1;

                    if (frame_index >= frame_count)
                    {
                        switch (loop_mode)
                        {
                        case FIELD_GRID_FRAME_WRAP:
                            frame_index = 0;
                            break;

                        case FIELD_GRID_FRAME_PING_PONG:
                            frame->reverse = 1;
                            frame_index--;
                            break;

                        case FIELD_GRID_FRAME_HOLD_LAST:
                            frame_index--;
                            break;
                        }

                        frame->boundary_count++;
                    }
                    else if (frame_index < 0)
                    {
                        frame->reverse = 0;
                        frame_index = 0;
                        frame->boundary_count++;
                    }

                    frame->frame_index = frame_index;
                    frame->remaining_time += frame_seconds * frame_records[frame_index].duration_frames;
                }

                index++;
                ee_prefetch(&this->cells[index]);
                vu0_advance_grid_frame_vector();
                consumed += columns;
                vu0_store_grid_frame_vector(&record->frame_vector);
                record->frame_vector.components.frame_index = frame_index;
                vu0_store_grid_frame_vector(&state->value);
                record += columns;
            }
        }
        else
        {
            while (consumed < capacity && index < cells)
            {
                u64 active = active_word & mask;
                mask <<= 1;

                if (mask == 0)
                {
                    mask = 1;
                    active_word = words[word_index++];
                }

                if (active == 0)
                {
                    index++;
                    continue;
                }

                FieldGridFrameMotion* state = &this->cells[index];
                FieldGridFrameState* frame = &state->frame;
                frame->remaining_time -= g_frame_seconds;
                s32 frame_index = frame->frame_index;

                if (sub_elements != 0)
                {
                    FieldGridFrameVector* previous = &sub_elements[index * (columns - 1)].frame_vector;

                    if (preserve_row_vector == 0)
                    {
                        previous->packed = state->value.packed;
                    }

                    previous->components.frame_index = frame_index;
                }

                vu0_load_grid_frame_vectors(&state->value, &state->rate);

                while (frame->remaining_time <= 0.0f)
                {
                    frame_index += frame->reverse != 0 ? -1 : 1;

                    if (frame_index >= frame_count)
                    {
                        switch (loop_mode)
                        {
                        case FIELD_GRID_FRAME_WRAP:
                            frame_index = 0;
                            break;

                        case FIELD_GRID_FRAME_PING_PONG:
                            frame->reverse = 1;
                            frame_index--;
                            break;

                        case FIELD_GRID_FRAME_HOLD_LAST:
                            frame_index--;
                            break;
                        }

                        frame->boundary_count++;
                    }
                    else if (frame_index < 0)
                    {
                        frame->reverse = 0;
                        frame_index = 0;
                        frame->boundary_count++;
                    }

                    frame->frame_index = frame_index;
                    frame->remaining_time += frame_seconds * frame_records[frame_index].duration_frames;
                }

                index++;
                ee_prefetch(&this->cells[index]);
                vu0_advance_grid_frame_vector();
                consumed += columns;
                vu0_store_grid_frame_vector(&record->frame_vector);
                record->frame_vector.components.frame_index = frame_index;
                vu0_store_grid_frame_vector(&state->value);
                record += columns;
            }
        }
    }
}

void func_0022FA30(FieldByteSourceState* object, const u8* source, u32 value)
{
    object->source = source;
    object->unk30 = value;

    if (*object->source == 1)
    {
        object->unk34 = 1;
    }
    else
    {
        object->unk34 = 0;
    }
}

s32 func_0022FA70(void* object)
{
    return 0;
}

void func_0022FA80(void* object)
{
}

float func_0022FA90(void* object)
{
    return 100.0f;
}

void func_0022FAA0(void* object)
{
}

void func_0022FAB0(void* object)
{
}

void func_0022FAC0(void* object)
{
}

void func_0022FAD0(void* object)
{
}

void func_0022FAE0(void* object)
{
}

void func_0022FAF0(void* object)
{
}

s32 func_0022FB00(void* object)
{
    return 0;
}

void func_0022FB10(void* object)
{
}

void func_0022FB20(void* object)
{
}

void func_0022FB30(void* object)
{
}

s32 func_0022FB40(void* object)
{
    return 0;
}

void func_0022FB50(void* object)
{
}

void func_0022FB60(void* object)
{
}

void func_0022FB70(void* object)
{
}

void func_0022FB80(void* object)
{
}

void func_0022FB90(void* object)
{
}

s32 func_0022FBA0(void* object)
{
    return 0;
}

void func_0022FBB0(void* object)
{
}

s32 func_0022FBC0(void* object)
{
    return 0;
}

void func_0022FBD0(void* object)
{
}

float func_0022FBE0(void* object)
{
    return 0.0f;
}

void func_0022FBF0(void* object)
{
}

void func_0022FC00(void* object)
{
}

s32 func_0022FC10(void* object)
{
    return 0;
}

void func_0022FC20(void* object)
{
}

s32 func_0022FC30(void* object)
{
    return 0;
}

void func_0022FC40(void* object)
{
}

float func_0022FC50(void* object)
{
    return 0.0f;
}

void func_0022FC60(void* object)
{
}

/** @brief Start with no storage. */
FieldPrecipitationCellArray::FieldPrecipitationCellArray()
{
    track_bounds = 0;
    cells = 0;
    cell_storage = 0;
    live_cells = 0;
    sub_elements = 0;
    sub_element_storage = 0;
}

void* func_0022FCD0(const void* object, u32 index)
{
    const u32* table = (const u32*)((const u8*)object + 0x14);
    return (void*)(*table + (index << 7));
}

void* func_0022FCE0(const void* object, s32 index, s32 row)
{
    const FieldIndexedTable2FCE0* table = (const FieldIndexedTable2FCE0*)object;
    s32 offset = index * (table->count - 1) + row;
    return (u8*)table->table + (offset << 6);
}

u32 func_0022FD00(const void* object)
{
    return *(const u32*)((const u8*)object + 0x1C);
}

u32 func_0022FD10(const void* object)
{
    return *(const u32*)((const u8*)object + 0x0C);
}

u32 func_0022FD20(const void* object)
{
    return *(const u32*)((const u8*)object + 0x10);
}

s32 func_0022FD30(void* object)
{
    return 32;
}

s32 func_0022FD40(const void* object)
{
    const u32* value = (const u32*)((const u8*)object + 0x14);
    return *value != 0;
}

void func_0022FD50(void* object, const void* source)
{
    u32* destinationWords = (u32*)object;
    const u32* sourceWords = (const u32*)source;
    destinationWords[3] = sourceWords[3];
    destinationWords[4] = sourceWords[4];
    ((FieldCallbackDispatch58*)object)->callback(destinationWords[3], destinationWords[4]);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/sprite_grid_effect", func_0022FD90);

FieldPrecipitationCellArray::~FieldPrecipitationCellArray()
{
    delete[] cell_storage;
    delete live_cells;
    delete[] sub_element_storage;
}

float func_002303D0(void* object)
{
    return 1.0f;
}
