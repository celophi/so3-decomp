#include "include_asm.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/1067-00/script_sound_commands.h"
#include "vu0.h"
#include "main/resident_data.h"
#include "main/main.h"
#include "ee.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/lib/renderer.h"
#include "main/sound_stream.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/lib/save_data.h"
#include "main/system.h"
#include "main/entry_table.h"
#include "overlays/1067-00/movie_player.h"

enum
{
    MOVIE_HEAP_COUNT = 6,
    MOVIE_SKIP_BUTTON = 0x8
};

/**
 * @brief Get the size of one of the movie player's heaps.
 * @param index Heap index.
 * @return Size in bytes, or zero for an index past the last heap.
 */
static inline u32 field_movie_heap_size(s32 index)
{
    if (index >= MOVIE_HEAP_COUNT)
    {
        return 0;
    }

    {
        switch (index)
        {
            case 0:
                return 0xC300;
            case 1:
                return 0xA0000;
            case 2:
                return 0x13C76C;
            case 3:
                return 0x15E7C0;
            case 4:
            case 5:
                return 0x118000;
        }
    }

    return 0;
}

// TODO: The game inlines the whole FieldPlacedSound constructor chain here, two levels more than the unit's
// default depth, so this function gets inline_depth(6).

#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/movie_player.h"
#include "overlays/1067-00/field_settings.h"

// TODO: func_0028B0E0 reads its (0, 0, 0, 1) temporaries back through their addresses, which only a copy through
// pointers gives.
/**
 * @brief Copy a vector through pointers.
 * @param output Destination.
 * @param value Vector to copy.
 */
static inline void copy_vector(FieldVec4B* output, const FieldVec4B* value)
{
    output->set(*value);
}

/** @brief Release the movie texture, then free the frame buffers. */
FieldMovieDecoderState::~FieldMovieDecoderState()
{
    g_texture_cache->release_texture('MpEg', 1);
}

/** Movie decoder state as the field's frame builder uses it, with its packet buffer after Lib's fields. */
struct FieldMovieState : public LibMovieState
{
    u8 unk8100[0x40];
    u64 packet[2];
};

/**
 * @brief Pack a screen vertex's whole coordinates into an XYZ2 value.
 * @param vertex Vertex in GS units.
 * @return The XYZ2 register value.
 */
static inline u64 movie_vertex_xyz(const FieldVec4B& vertex)
{
    return (s64)(s32)vertex.z << 32 | ((s64)(s32)vertex.x | (s64)(s32)vertex.y << 16);
}

/**
 * @brief Upload the shown movie frame in 16-pixel strips and draw each one as a textured quad placed in the scene.
 * @param state Decoder state, which holds the packet.
 * @param matrix Camera whose view and projection place the quads.
 * @param size Width and height of the picture.
 * @param placement Matrix that places the picture.
 * @param colour Quad colour; any alpha but 0x80 blends.
 * @return The packet's address, or zero when no frame is ready.
 */
s32 build_movie_frame_packet(LibMovieState* state, const void* matrix, const float* size, const LibMatrix44Value* placement, u32 colour)
{
    if (!state->ready_count)
    {
        return 0;
    }

    state->unk80BC -= (s32)g_frame_ticks;

    if (state->unk80BC <= 0)
    {
        s32 next = (state->unk80A8 + 1) % 2;

        if (state->frame_states[next] == 2)
        {
            state->frame_states[state->unk80A8] = 1;
            state->unk80A8 = next;

            if (state->unk80BC < 0)
            {
                state->unk80BC = state->unk80B8 - 1;
            }
            else
            {
                state->unk80BC = state->unk80B8;
            }

            state->current_frame++;
        }
    }

    if (state->frame_states[state->unk80A8] != 2)
    {
        return 0;
    }

    s32 strips = state->width / 16;
    u64* packet = reinterpret_cast<u64*>(reinterpret_cast<u32>(static_cast<FieldMovieState*>(state)->packet) | 0x20000000);
    LibTextureRequest request;
    request.width = 0x40;
    request.height = state->height;
    request.size = ((state->height + 63) & ~63) << 8;
    request.width_log2 = 6;
    request.height_log2 = 10;
    request.psm = 0;
    u32 address = g_texture_cache->find_texture(&request, 'MpEg', 1, 0, 0, 1, 0);

    if (!address)
    {
        return 0;
    }

    FieldVec4B* vertices = new (0) FieldVec4B[strips * 4];
    s32 x = 0.5f * -size[0];
    s32 y = 0.5f * -size[1];
    s32 i;
    FieldVec4B* quad;
    float step = state->unk80C4 * (size[0] / strips);
    float height = state->unk80C8 * size[1];
    vu0_load_matrix(placement);

    for (i = 0; i < strips; i++)
    {
        quad = &vertices[i * 4];

        for (s32 j = 0; j < 4; j++)
        {
            copy_vector(&quad[j], &FieldVec4B(x, y, 0.0f, 1.0f));
        }

        quad[1].x = quad[3].x = x + step;
        quad[2].y = quad[3].y = y + height;

        for (s32 j = 0; j < 4; j++)
        {
            func_004336E0(&quad[j], &quad[j]);
        }

        if (i > 0)
        {
            FieldVec4B* previous = &vertices[(i - 1) * 4];
            quad[0].x = previous[1].x;
            quad[2].x = previous[3].x;
            quad[0].y = previous[1].y;
            quad[2].y = previous[3].y;
        }

        x = x + step;
    }

    LibMatrix44Value screen;
    screen = func_004CF7C0(static_cast<const LibCamera*>(matrix)->projection_matrix, static_cast<const LibCamera*>(matrix)->view_matrix);
    vu0_start_microprogram_1f0_vf5_vf8(&screen);
    u64 prim;
    u32 frame;
    s32 j;
    u64 buffer;
    u64 direction;
    u64 texture;

    if ((colour & 0xFF000000) == 0x80000000)
    {
        prim = 0x314;
    }
    else
    {
        prim = 0x354;
    }

    frame = reinterpret_cast<u32>(state->frames[state->unk80A8]);
    x = 0.5f * -size[0];

    for (i = 0; i < strips; i++)
    {
        quad = &vertices[i * 4];

        for (j = 0; j < 4; j++)
        {
            vu0_start_microprogram_vf5(&quad[j]);
            vu0_wait_microprogram();
            vu0_read_vf6(&quad[j]);
            quad[j].x *= 16.0f;
            quad[j].y *= 16.0f;
        }

        if (i > 0)
        {
            FieldVec4B* previous = &vertices[(i - 1) * 4];
            quad[0].x = previous[1].x;
            quad[2].x = previous[3].x;
            quad[0].y = previous[1].y;
            quad[2].y = previous[3].y;
        }

        *packet++ = DMA_TAG(8, DMA_TAG_ID_CNT, 0);
        packet++;
        *(unsigned __int128*)packet = 0;
        reinterpret_cast<u32*>(packet)[3] = VIF_DIRECTHL(6);
        packet += 2;
        *packet++ = GIF_TAG_NREG(1) | GIF_TAG_EOP | 4;
        *packet = 0;
        reinterpret_cast<GsGifTag*>(packet - 1)->fields.register0 = GIF_REGISTER_AD;
        packet++;
        buffer = (u64)(address >> 6) << 32 | (u64)1 << 48;
        *packet++ = buffer;
        *packet++ = GS_REGISTER_BITBLTBUF;
        *packet++ = 1;
        *packet++ = GS_REGISTER_TRXPOS;
        *packet++ = (u64)state->height << 32 | 16;
        *packet++ = GS_REGISTER_TRXREG;
        direction = 0;
        *packet++ = direction;
        *packet++ = GS_REGISTER_TRXDIR;
        *packet++ = (s64)(state->height * 64 / 16) | GIF_TAG_NREG(1) | GIF_TAG_FLG_IMAGE | GIF_TAG_EOP;
        packet++;
        *(unsigned __int128*)packet = 0;
        reinterpret_cast<u32*>(packet)[3] = VIF_DIRECTHL(state->height * 64 / 16);
        packet += 2;
        *packet++ = DMA_TAG(state->height * 64 / 16, DMA_TAG_ID_REF, frame);
        packet++;
        x = x + step;
        *packet++ = DMA_TAG(12, DMA_TAG_ID_CNT, 0);
        packet++;
        *(unsigned __int128*)packet = 0;
        reinterpret_cast<u32*>(packet)[3] = VIF_DIRECTHL(11);
        packet += 2;
        *packet++ = GIF_TAG_NREG(1) | GIF_TAG_EOP | 5;
        *packet = 0;
        reinterpret_cast<GsGifTag*>(packet - 1)->fields.register0 = GIF_REGISTER_AD;
        packet++;
        *packet++ = 0;
        *packet++ = GS_REGISTER_TEXFLUSH;
        texture = (u64)(address >> 6) | 0x98004000 | (u64)2 << 32;
        *packet++ = texture;
        *packet++ = GS_REGISTER_TEX0_2;
        *packet++ = prim;
        *packet++ = GS_REGISTER_PRIM;
        *packet++ = D_4ED330[0];
        *packet++ = GS_REGISTER_ALPHA_2;
        *packet++ = colour;
        *packet++ = GS_REGISTER_RGBAQ;
        *packet++ = GIF_TAG_NREG(8) | GIF_TAG_FLG_REGLIST | GIF_TAG_EOP | 1;
        *packet = 0;
        GsGifTag* strip = reinterpret_cast<GsGifTag*>(packet - 1);
        strip->fields.register0 = GIF_REGISTER_UV;
        strip->fields.register1 = GIF_REGISTER_XYZ2;
        strip->fields.register2 = GIF_REGISTER_UV;
        strip->fields.register3 = GIF_REGISTER_XYZ2;
        strip->fields.register4 = GIF_REGISTER_UV;
        strip->fields.register5 = GIF_REGISTER_XYZ2;
        strip->fields.register6 = GIF_REGISTER_UV;
        strip->fields.register7 = GIF_REGISTER_XYZ2;
        packet++;
        *packet++ = 0x80008;
        *packet++ = movie_vertex_xyz(quad[0]);
        *packet++ = 0x800F8;
        *packet++ = movie_vertex_xyz(quad[1]);
        *packet++ = (s32)((((state->height - 16) * 16 - 8) << 16) | 8);
        *packet++ = movie_vertex_xyz(quad[2]);
        *packet++ = (s32)((((state->height - 16) * 16 - 8) << 16) | 0xF8);
        *packet++ = movie_vertex_xyz(quad[3]);
        frame += state->height * 64 / 8 * 8;
    }

    *packet = DMA_TAG_ID_END;
    delete[] vertices;
    return reinterpret_cast<s32>(static_cast<FieldMovieState*>(state)->packet);
}

/**
 * @brief Build the next frame's packet at the player's screen position, fading its colour in.
 * @param matrix Matrix passed on to the frame packet builder.
 * @param context Opaque caller context; unused.
 */
void FieldMoviePlayer::build_packet(const void* matrix, void* context)
{
    LibMovieState* state;
    // TODO: The game's copy has room for a third float it never sets; only x and y are read.
    float position[3];
    u32 colour;
    s32 packet;

    unk63 = 0;
    unk62 = 0;
    state = decoder.state;
    position[0] = this->position[0];
    position[1] = this->position[1];

    if (fade_time < fade_duration)
    {
        float time = fade_time + g_frame_ticks;

        fade_time = time;

        if (time < 0.0f)
        {
            time = 0.0f;
        }

        u32 alpha = (this->colour >> 24) * (time / fade_duration);

        colour = alpha << 24;
        colour |= this->colour & 0xFFFFFF;
    }
    else
    {
        colour = this->colour;
    }

    packet = build_movie_frame_packet(state, matrix, position, &placement, colour);

    if (packet)
    {
        unk15E7A4 = packet;
        unk63 = 1;
    }
}

/** One movie of the field's movie table. */
struct FieldMovieEntry
{
    s32 movie;
    u8 stop_music;
    u8 unk05[3];
};

extern FieldMovieEntry g_field_movies[];

/** Field input state viewed for the first pad's held buttons. */
struct FieldMovieInput28CA60
{
    u8 unk00[0x14];
    u32 held_buttons;
};

/** @brief Start the queued movie once the music and resources allow it, and tear everything down after it ends. */
void FieldMovieSlot::update()
{
    if (finished)
    {
        if (g_resource_archive->read_busy)
        {
            return;
        }

        delete heap;
        heap = 0;
        g_field_context_ref->context->script->movie_slot = 0;
        release();
        return;
    }

    if (!heap || !player)
    {
        return;
    }

    if (delay > 0)
    {
        delay--;
        return;
    }

    if (this->playing || failed)
    {
        u8 playing = player->is_playing;

        if (!playing || failed || (playing && (reinterpret_cast<FieldMovieInput28CA60*>(g_field_context_ref->context->input)->held_buttons & MOVIE_SKIP_BUTTON)))
        {
            this->playing = 0;
            finished = 1;
            FlushCache(0);

            if (player)
            {
                player->destroy();
                player = 0;
            }
        }
    }

    if (play_pending)
    {
        if (resident_sound_is_music_playing(g_sound, -1))
        {
            switch_music_track(reinterpret_cast<FieldSoundList*>(g_field_context_ref->context->sounds), FIELD_MUSIC_NONE, 0, 0);
            return;
        }

        if (g_resource_archive->read_busy || resident_update_resource_queue(g_resource_queue))
        {
            return;
        }

        lib_movie_play(player, g_field_movies[movie].movie, 0);
        play_pending = 0;
        this->playing = 1;
        delay = 8;
        return;
    }
}

/**
 * @brief Detach the object and add it to the resident release queue.
 * @param object Object to release.
 */
void func_0028CCE0(void* object)
{
    lib_object_detach_owner(object);
    resident_enqueue_object(g_resident_release_queues, object);
}

/**
 * @brief Set up a movie: make its heap, player and decoder state, place the player and add it to the renderer.
 * @param key Movie to play; nothing happens if it's already the slot's movie.
 * @param colour Colour the player fades in to.
 * @param fade_duration Fade-in time.
 * @param x Screen x.
 * @param y Screen y.
 * @param width Frame width.
 * @param height Frame height.
 * @param translation Aligned placement translation.
 * @param rotation Aligned placement rotation.
 */
void FieldMovieSlot::setup_movie(s32 key, s32 colour, float fade_duration, float x, float y, float width, float height, const FieldVec4A* translation,
                                 const FieldVec4A* rotation)
{
    if (this->movie == key)
    {
        return;
    }

    this->movie = key;
    play_pending = 1;
    unk24_2 = 0;
    finished = 0;
    this->heap = new (0) ResidentHeap;

    if (!this->heap)
    {
        this->failed = 1;
        return;
    }

    this->heap->alignment = 0x40;

    // TODO: Guessed split; the game adds these sizes one at a time without folding the constants.
    u32 base = (s32)width * (s32)height * 9 / 2 + 0x16976C;
    u32 frames = base + (s32)width * (s32)height * 8;
    u32 streams = frames + 0xA57C0;
    u32 padded = streams + 0x7FFF;

    if (!resident_heap_create_memory(this->heap, padded + 0x4141))
    {
        this->failed = 1;
        return;
    }

    void* previous = resident_exchange_allocation_heap(this->heap);
    this->player = new (0) FieldMoviePlayer((s32)width, (s32)height);
    FieldMovieDecoderState* state = new (0) FieldMovieDecoderState;
    FieldMoviePlayer* player = this->player;

    if (!player || !state)
    {
        delete this->player;
        this->player = 0;
        delete state;
        resident_exchange_allocation_heap(previous);
        return;
    }

    player->decoder.func_004164B0();
    s32 frame_height = player->height;
    state->func_00419330(player->width, frame_height);
    player->decoder.func_00416450(state);
    resident_exchange_allocation_heap(previous);
    FieldMoviePlayer* movie = this->player;
    movie->translation = *translation;
    movie->rotation = *rotation;
    vu0_load_rotation_vf5(&movie->rotation);
    vu0_load_translation_vf16(&movie->translation);
    vu0_start_microprogram_728();
    matrix_row_vector(movie->placement, 3).x = 0.0f;
    matrix_row_vector(movie->placement, 3).y = 0.0f;
    matrix_row_vector(movie->placement, 3).z = 0.0f;
    matrix_row_vector(movie->placement, 3).w = 1.0f;
    vu0_wait_microprogram();
    vu0_store_rows_vf8_vf10(&movie->placement);
    movie->position[0] = x;
    movie->position[1] = y;
    movie->colour = colour;
    movie->fade_duration = fade_duration;
    movie->fade_time = -6.0f;
    this->player->decoder.state->set_scale(1.0f, 1.0f);
    this->player->decoder.state->set_words(0x800, 0x800, 0xF42400);
    lib_object_detach_owner(this->player);
    LibRenderer* renderer = static_cast<LibRenderer*>(g_renderer);
    void* self = renderer;
    renderer->insert_node_after(self, this->player, -1);
    resident_sound_do_nothing(this->heap);
}

/** @brief Destroy the movie player. */
FieldMoviePlayer::~FieldMoviePlayer()
{
}

/** @brief Start with no movie, heap or player. */
FieldMovieSlot::FieldMovieSlot()
{
    movie = -1;
    playing = 0;
    play_pending = 0;
    unk24_2 = 1;
    finished = 0;
    failed = 0;
    heap = 0;
    player = 0;
    delay = 0;
}

/**
 * @brief Create the movie player's heaps, resuming after the last one made.
 * @return 1 when every heap exists, 0 when the player has no heap or one can't be made.
 */
u32 FieldChangeMovie::create_heaps()
{
    ResidentHeap* heap = this->heap;

    if (!heap)
    {
        return 0;
    }

    void* previous = resident_exchange_allocation_heap(0);

    for (s32 i = heap_count; i < MOVIE_HEAP_COUNT; i++)
    {
        u32 size = field_movie_heap_size(i) + 0x80;

        if (i == 0)
        {
            if (!resident_heap_create_memory(this->heap, size))
            {
                heap_count = i;
                resident_exchange_allocation_heap(previous);
                return 0;
            }
        }
        else if (!resident_heap_add_child(this->heap, size))
        {
            heap_count = i;
            resident_exchange_allocation_heap(previous);
            return 0;
        }
    }

    resident_exchange_allocation_heap(previous);
    return 1;
}

void func_004DD310(LibCameraContext* display, s32 index, u8 red, u8 green, u8 blue, u8 alpha);

/**
 * @brief Run the movie: stop the field and request the next scene, build the player once the resources are free, play
 *        the movie when the music has stopped, and release everything when it ends or is skipped.
 */
void FieldChangeMovie::update()
{
    if (finished)
    {
        if (release_delay > 0.0f)
        {
            release_delay -= g_frame_ticks;
            return;
        }

        if (g_resource_archive->read_busy)
        {
            return;
        }

        delete heap;
        heap = 0;
        g_field_context_ref->context->script->movie_player = 0;
        release();
        rebuild_field_display(g_field_context_ref->context, 0, 0x7F000000);
        return;
    }

    if (!change_requested)
    {
        bool load_auxiliary = true;
        FieldResourceLoaderList* list = static_cast<FieldResourceLoaderList*>(g_field_context_ref->context->loader_list);
        FieldResourceLoadTask* task = reinterpret_cast<FieldResourceLoadTask*>(&list->sentinel);

        for (;;)
        {
            task = static_cast<FieldResourceLoadTask*>(task->next);

            if (static_cast<void*>(&list->sentinel) == task)
            {
                break;
            }

            if (task->get_load_kind() == FIELD_LOAD_KIND_MUSIC)
            {
                field_index = -1;
                load_auxiliary = false;
                g_field_context_ref->context->state_flags.movie_finished = 1;
                break;
            }
        }

        FieldChangeRequest* change = new FieldChangeRequest(
            field_index, (load_auxiliary ? FIELD_CHANGE_KEEP_FLAGGED_ARCHIVES : 0) | FIELD_CHANGE_RELEASE_LOADER_NODES);

        if (!change)
        {
            return;
        }

        FieldContextResourceLoader* loader = change->loader;

        if (loader)
        {
            lib_object_detach_owner(loader);
            list->insert(loader);
            unload_player = loader->load_auxiliary;
        }
        else
        {
            unload_player = !load_auxiliary;
        }

        g_field_context_ref->context->controllers->release_nodes();
        static_cast<FieldObjectManager*>(g_field_context_ref->context->object_manager)->release_character_shadows();
        static_cast<FieldListLinks*>(g_field_context_ref->context->object_manager)->field_release_objects(1);
        static_cast<FieldEffectList*>(g_field_context_ref->context->effects)->release_nodes();
        change->done_callback = this;
        g_update_list->append_node(change, -1);
        (static_cast<FieldCamera*>(g_field_context_ref->context->camera))->reset_to_default(0);
        FieldSoundList* music = reinterpret_cast<FieldSoundList*>(g_field_context_ref->context->sounds);
        music->stop_sounds();
        music->release_nodes();
        release_resource_buffers(reinterpret_cast<FieldLoader*>(g_field_context_ref->context->loader), 0, 1);
        static_cast<FieldAnimatedActor*>(g_field_context_ref->context->player)->set_visible(0, 1);
        static_cast<FieldEventShapeList*>(g_field_context_ref->context->event_shapes)->release_nodes();
        release_script_label(reinterpret_cast<FieldDisplayScript*>(g_field_context_ref->context->script));
        static_cast<FieldDiscNotice*>(g_field_context_ref->context->disc_notice)->release_widgets();
        reinterpret_cast<FieldItemPanel*>(g_field_context_ref->context->item_panel)->release_lib_container();

        if (g_field_context_ref->context->loader->map_window)
        {
            field_map_release_texts(reinterpret_cast<FieldMapWindowTexts*>(g_field_context_ref->context->loader->map_window));
        }

        u32 color = 0x7F000000;
        FieldColorTransition* transition = reinterpret_cast<FieldDisplayScript*>(g_field_context_ref->context->script)->effects.transitions[0];

        if (transition)
        {
            color = transition->color;
        }

        rebuild_field_display(g_field_context_ref->context, 1, color);
        change_requested = true;

        if (g_field_movies[movie_index].stop_music)
        {
            switch_music_track(music, FIELD_MUSIC_NONE, 0, 0);
        }
        else if (music->music != FIELD_MUSIC_LOADED_FILE)
        {
            switch_music_track(music, FIELD_MUSIC_NONE, 0, 0);
        }

        return;
    }

    if (!player_built && field_released)
    {
        if (g_resource_archive->read_busy || resident_update_resource_queue(g_resource_queue) || g_resource_queue->unk30)
        {
            return;
        }

        player_built = true;
        s32 i;
        FieldAnimatedActor* actor = static_cast<FieldAnimatedActor*>(g_field_context_ref->context->player);

        if (unload_player)
        {
            actor->unload(0);
        }

        actor->stop_motion();
        FieldMotionList* motion = actor->motion_list;

        if (motion)
        {
            motion->current = 0;

            for (i = 0; i < 2; i++)
            {
                if (motion->cache[i])
                {
                    motion->cache[i]->release();
                    motion->cache[i] = 0;
                }
            }
        }

        heap = new (0) ResidentHeap;

        if (!heap)
        {
            failed = true;
            return;
        }

        heap->alignment = 0x40;
        func_00433AA0();

        if (!create_heaps())
        {
            FieldResourceLoaderList* list = static_cast<FieldResourceLoaderList*>(g_field_context_ref->context->loader_list);
            FieldResourceLoadTask* task = reinterpret_cast<FieldResourceLoadTask*>(&list->sentinel);

            for (;;)
            {
                task = static_cast<FieldResourceLoadTask*>(task->next);

                if (static_cast<void*>(&list->sentinel) == task)
                {
                    break;
                }

                if (task->get_load_kind() == FIELD_LOAD_KIND_CONTEXT || task->get_load_kind() == FIELD_LOAD_KIND_BATTLE)
                {
                    task->poll_request_release();
                }
            }

            if (!create_heaps())
            {
                failed = true;
                return;
            }
        }

        void* previous = resident_exchange_allocation_heap(heap);
        player = new (0) LibMoviePlayer(0x280, 0x1C0);
        resident_exchange_allocation_heap(previous);

        if (!player)
        {
            failed = true;
            return;
        }

        LibSystemSettings* settings = field_system_settings();
        player->decoder.state->widescreen = settings->widescreen;
        player->decoder.state->set_scale(1.0f, 1.0f);
        player->decoder.state->set_words(0x800, 0x800, 0xF42400);
        lib_object_detach_owner(player);
        LibRenderer* renderer = static_cast<LibRenderer*>(g_renderer);
        void* self = renderer;
        renderer->insert_node_after(self, player, -1);
    }

    if (heap && player && play_pending)
    {
        if (g_resource_archive->read_busy || resident_update_resource_queue(g_resource_queue))
        {
            return;
        }

        if (g_field_context_ref->context->sounds->music_track != FIELD_MUSIC_LOADED_FILE)
        {
            if (resident_stream_query(g_sound->stream, 0, 0, 0, 1) || resident_sound_is_music_playing(g_sound, -1))
            {
                return;
            }
        }

        s32 movie = g_field_movies[movie_index].movie;
        lib_movie_play(player, movie, movie != 0x23);
        play_pending = 0;
        this->playing = true;
        FieldDisplayScript* display = reinterpret_cast<FieldDisplayScript*>(g_field_context_ref->context->script);

        for (s32 i = 0; i < 8; i++)
        {
            if (display->effects.objects[i])
            {
                display->effects.objects[i]->release();
                display->effects.objects[i] = 0;
            }
        }

        if (display->texture_transition)
        {
            display->texture_transition->release();
            display->texture_transition = 0;
        }

        return;
    }

    if (this->playing || failed)
    {
        u8 playing;

        if (failed || !player || !(playing = player->is_playing) ||
            (playing && (reinterpret_cast<FieldMovieInput28CA60*>(g_field_context_ref->context->input)->held_buttons & MOVIE_SKIP_BUTTON)))
        {
            this->playing = 0;
            finished = true;
            g_field_context_ref->context->movie_skipped = true;
            reinterpret_cast<FieldScript*>(g_field_context_ref->context->script)->destroy_attachments();
            FlushCache(0);

            if (player)
            {
                player->destroy();
                player = 0;
            }

            release_delay = 2.0f;
            g_display->set_clear_color(0, 0, 0, 0x7F);
            func_004DD310(g_display, 0, 0, 0, 0, 0x7F);
            func_004DD310(g_display, 1, 0, 0, 0, 0x7F);
        }
    }
}

/**
 * @brief Queue a movie and the field to change to, unless that movie is already queued.
 * @param index Movie table index.
 * @param field_index Field resource index to change to.
 */
void FieldChangeMovie::queue_movie(s32 index, u32 field_index)
{
    if (movie_index != index)
    {
        movie_index = index;
        this->field_index = field_index;
        play_pending = 1;
        change_requested = 0;
    }
}

/** @brief Start with no movie queued, no heaps and no player. */
FieldChangeMovie::FieldChangeMovie()
{
    heap_count = 0;
    movie_index = -1;
    playing = 0;
    play_pending = 0;
    change_requested = 1;
    finished = 0;
    failed = 0;
    field_released = 0;
    player_built = 0;
    heap = 0;
    player = 0;
}

s32 func_0028E090(void* object)
{
    return 4;
}

FieldMovieSlot::~FieldMovieSlot()
{
}

s32 func_0028E130(FieldObject157020* object)
{
    return 4;
}

FieldChangeMovie::~FieldChangeMovie()
{
}

s32 FieldChangeMovie::get_default_list_kind()
{
    return 2;
}

/**
 * @brief Note that the field change has released the old field, so the player can be built.
 * @param arg Unused.
 */
void FieldChangeMovie::on_notify(void* arg)
{
    field_released = 1;
}
