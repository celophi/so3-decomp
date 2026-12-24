#include "include_asm.h"
#include "overlays/1067-00/movie_player.h"
#include "overlays/1067-00/idle_command_list.h"
#include "overlays/1067-00/foot_placement.h"
#include "overlays/1067-00/script_list_window.h"
#include "overlays/1067-00/retained_resource_loader.h"
#include "overlays/1067-00/camera_shake.h"
#include "overlays/1067-00/field_transition.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/lib/animation.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/vector_inlines.h"
#include "vu0.h"
#include "overlays/1067-00/door_state.h"
#include "overlays/1067-00/enemy_actor.h"
#include "overlays/1067-00/height_map_object.h"
#include "main/resident_data.h"
#include "overlays/lib/scene.h"
#include "overlays/lib/animation_channels.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "main/main.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/1067-00/actor_commands.h"
#include "overlays/1067-00/attached_actor.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/1067-00/track_actor.h"
#include "overlays/1067-00/field_sounds_inlines.h"
#include "overlays/lib/light_random.h"
#include "overlays/lib/model.h"
#include "overlays/1067-00/actor_face.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/1067-00/script_actor_commands.h"
#include "overlays/lib/light.h"
#include "overlays/1067-00/resource_loader_list.h"
#include "overlays/1067-00/named_actor.h"
#include "overlays/1067-00/release_rings.h"
#include "sdk/main/libkernl_00121940.h"
#include "sdk/main/libc_guess_00137290.h"
#include "sdk/main/libc_guess_0013CD50.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/lib/quaternion.h"
#include "overlays/1067-00/field_light.h"
#include "overlays/1067-00/script_field_commands_inlines.h"
#include "overlays/1067-00/field_loader_storage.h"
#include "overlays/1067-00/retained_field.h"
#include "overlays/lib/texture_scroll_channel.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/lib/transform_vu0.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/lib/label_widgets.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "overlays/lib/marker_widget_inlines.h"
#include "overlays/lib/selection_box_inlines.h"
#include "overlays/lib/movement_widget_inlines.h"
#include "overlays/1067-00/buffer_slots.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/1067-00/field_map.h"
#include "overlays/lib/lod_controller.h"
#include "overlays/1067-00/record_selection.h"
#include "overlays/1067-00/menu_manager.h"
#include "overlays/1067-00/menu_runtime.h"
#include "main/system.h"
#include "main/utility.h"
#include "overlays/1067-00/field_random.h"
#include "overlays/1067-00/map_effects.h"
#include "overlays/lib/palette_blend_channel.h"
#include "overlays/1067-00/script_inventor_commands.h"
#include "overlays/1067-00/script_party_commands.h"
#include "overlays/lib/game_state.h"
#include "overlays/lib/sound_effects.h"
#include "overlays/lib/system_settings.h"
#include "overlays/1067-00/script_flow_commands.h"
#include "overlays/1067-00/battle_start.h"
#include "overlays/1067-00/field_script.h"
#include "main/input.h"
#include "overlays/1067-00/player_actor.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/1067-00/input_state.h"
#include "overlays/1067-00/script_sound_commands.h"
#include "ee.h"
#include "overlays/lib/renderer.h"
#include "main/sound_stream.h"
#include "overlays/lib/save_data.h"
#include "main/entry_table.h"
#include "overlays/lib/movie_player.h"
#include "overlays/1067-00/field_settings.h"
#include "overlays/1067-00/particle_effects.h"
#include "overlays/1067-00/sprite_grid_effect.h"
#include "overlays/1067-00/segment_clamp_vu0.h"
#include "overlays/1067-00/field_frame.h"
#include "main/object_list.h"
#include "overlays/lib/image_model.h"
#include "overlays/1067-00/field_class_154E20_inlines.h"
#include "overlays/1067-00/grid_frame.h"
#include "overlays/lib/grid_frame_vu0.h"
#include "overlays/1067-00/field_archive.h"
#include "overlays/1067-00/field_packet.h"
#include "sdk/main/libc_guess_0013C948.h"
#include "overlays/lib/color_fade.h"
#include "overlays/lib/render_channels.h"
#include "overlays/1070-00/debug_build.h"

extern const char D_335410[];
extern const char D_335430[];
extern const char D_335498[];
extern const char D_3354B0[];
extern const char D_3354D8[];
extern const char D_3354E8[];
extern const char D_3354F0[];
extern const char D_335510[];
extern const char D_335548[];
extern const char D_335550[];
extern const char D_334548[];

extern "C" s32 sceOpen(const char* name, s32 flags, ...);

extern "C" s32 sceWrite(s32 file, const void* buffer, s32 size);

extern "C" s32 sceClose(s32 file);

/** One movie of the field's movie table. */
struct FieldMovieEntry
{
    s32 movie;
    u8 stop_music;
    u8 unk05[3];
};

extern FieldMovieEntry D_3248D0[];

enum
{
    MOVIE_HEAP_COUNT = 6,
    MOVIE_SKIP_BUTTON = 0x8,
    MOVIE_WIDTH = 0x280,
    MOVIE_HEIGHT = 0x1C0,
    MOVIE_RECORD_TEXT = 0x4500000,
    MOVIE_RECORD_OPEN_FLAGS = 0x602
};

/** Partial display settings inside the system's settings record. */
struct FieldSettingsDisplay
{
    u8 unk00[4];
    u8 widescreen;
};

/** Partial settings record, entry 1 of the system's table. */
struct FieldSettingsRecord
{
    u8 unk00[0x120];
    FieldSettingsDisplay display;
};

/** Kinds of FieldMovieRecord. */
enum
{
    MOVIE_RECORD_MESSAGE = 0,
    MOVIE_RECORD_VOICE = 1
};

/** Message or voice line recorded at a movie frame, with vtable 0x171690 in main data. */
class FieldMovieRecord : public FieldListObject
{
public:
    /** @brief Start an empty record. */
    FieldMovieRecord()
    {
    }

    virtual ~FieldMovieRecord();

    s32 frame;
    s16 number;
    s16 voice;
    s8 kind;
};

// The game calls every small inline function of this unit out of line.
#pragma dont_inline on

s32 func_00288180(const LibMovieCapture* movie);

ResidentContext* func_00288640(const ResidentContextRef* ref);

s32 func_00288650(const void* sentinel, const void* node);

FieldListLinks* func_00288660(const FieldListLinks* node);

FieldListLinks* func_00288670(void* list);

char* func_00288680(FieldDebugState* state);

FieldDebugState* func_00288690(const ResidentContextRef* ref);

u8 func_002886A0(const LibMovieCapture* movie);

void func_002886B0(const ResidentContextRef* ref, FieldMovieManager* manager);

void func_002886C0(FieldMovieManager* manager);

void func_00288710(ResidentContext* context, s32 value);

void func_00288820(LibMovieCapture* movie, s32 value);

u64 func_002893B0(s32 index);

LibMatrix44Value func_002893D0(LibMatrix44Value* destination, const LibMatrix44Value& source);

LibMatrix44Value func_00289440(const LibMatrix44Value& first, const LibMatrix44Value& second);

s32 func_00289470(const LibMovieState* state);

void func_00289660(LibMoviePlayer* player, s32 packet);

float func_00289670(const ResidentContextRef* ref);

LibMovieState* func_00289680(const LibMovieDecoder* decoder);

LibMovieDecoder* func_00289690(LibMoviePlayer* player);

s32 func_00288830(LibMovieState* state, const void* matrix, const FieldVec4B* size, const LibMatrix44Value* placement, u32 colour);

void func_002896A0(FieldMoviePlayer* player, const FieldVec4A* translation, const FieldVec4A* rotation, u32 colour, float x, float y,
                   float fade_duration);

void func_00289790(const FieldVec4A* rotation, LibMatrix44Value* placement, const FieldVec4B* translation);

FieldVec4A* func_00289830(LibMatrix44Value* matrix, s32 row);

void func_00289840(LibMoviePlayer* player, LibMovieState* state);

void func_002898B0(LibMoviePlayer* player, LibMovieState* state);

s32 func_002898D0(const LibMoviePlayer* player);

s32 func_002898E0(const LibMoviePlayer* player);

void func_002898F0(LibMoviePlayer* player);

void func_002899A0(LibTransformOwner* object, u16 mask);

void func_002899B0(LibTransformOwner* object, s32 type);

u32 func_002899D0(s32 index, s32 width, s32 height);

u32 func_00289CC0(const ResidentContextRef* ref, s32 index);

u8 func_00289CE0(const LibMoviePlayer* player);

u8 func_00289CF0(const ResidentArchive* archive);

FieldSoundList* func_00289D00(const ResidentContextRef* ref);

void func_00289D40(FieldDisplayScript* script);

FieldDisplayScript* func_00289D50(const ResidentContextRef* ref);

void func_0028A0A0(LibMoviePlayer* player, s32 first, s32 second, s32 third);

void func_0028A100(LibMovieState* state, s32 first, s32 second, s32 third);

void func_0028A130(LibMoviePlayer* player, float first, float second);

void func_0028A180(LibMovieState* state, float first, float second);

s32 func_0028A250(s32 width, s32 height);

void func_0028A290(ResidentHeap* heap, s32 alignment);

void func_0028A790(LibMoviePlayer* player, s32 widescreen);

void func_0028A7D0(LibMovieState* state, s32 widescreen);

s32 func_0028A7E0(const FieldSettingsRecord* record);

s32 func_0028A800(const FieldSettingsDisplay* settings);

FieldResourceLoaderList* func_0028A810(const ResidentContextRef* ref);

FieldReleaseRings* func_0028A820(const ResidentContextRef* ref);

FieldArchiveList* func_0028A830(const ResidentContextRef* ref);

void func_0028A840(FieldMotionList* list);

FieldMotionList* func_0028A8B0(const FieldPlayerActor* actor);

FieldPlayerActor* func_0028A8C0(const ResidentContextRef* ref);

FieldUpdateList* func_0028A8D0(FieldDebugState* state);

void func_0028AFB0(FieldDisplayScript* script);

void func_0028B070(FieldPacketDrawer* text, s32 depth);

void func_0028B080(FieldPacketDrawer* text, u8 value);

s32 func_0028B150(const FieldSoundList* sounds);

u32 func_0028B170(const FieldColorTransition* transition);

FieldColorTransition* func_0028B180(const FieldDisplayScript* script, u8 index);

FieldEventShapeList* func_0028B1A0(const ResidentContextRef* ref);

FieldCamera* func_0028B1B0(const ResidentContextRef* ref);

void func_0028B1C0(FieldChangeRequest* change, FieldCallback* callback);

FieldEffectList* func_0028B1D0(const ResidentContextRef* ref);

FieldObjectManager* func_0028B1E0(const ResidentContextRef* ref);

FieldControllerList* func_0028B1F0(const ResidentContextRef* ref);

s32 func_0028B200(const FieldContextResourceLoader* loader);

FieldContextResourceLoader* func_0028B210(const FieldChangeRequest* change);

void func_0028B220(ResidentContext* context, s32 value);

void func_0028B240(FieldDisplayScript* script);

/**
 * @brief Report this player's default list kind.
 * @return Always 4.
 */
s32 FieldMoviePlayer::get_default_list_kind()
{
    return 4;
}

/** @brief Destroy the movie player. */
FieldMoviePlayer::~FieldMoviePlayer()
{
}

/**
 * @brief Copy all four components.
 * @param destination Vector to write.
 * @param source Vector to copy.
 */
void func_002880B0(FieldVec4A* destination, const FieldVec4A* source)
{
    *(unsigned __int128*)destination = *(const unsigned __int128*)source;
}

void FieldMovieManager::record_voice(s32 music, s32 voice)
{
    if (options & 1)
    {
        FieldMovieRecord* record = new (787, D_335410) FieldMovieRecord;
        record->frame = func_00288180(movie);
        record->number = music;
        record->voice = voice;
        record->kind = MOVIE_RECORD_VOICE;
        append_node(record, DEFAULT_NODE_KIND);
    }
}

/**
 * @brief Read the frame the movie is on.
 * @param movie Movie.
 * @return Frame number.
 */
s32 func_00288180(const LibMovieCapture* movie)
{
    return movie->frame;
}

void FieldMovieManager::record_message(s32 message)
{
    if (options & 1)
    {
        FieldMovieRecord* record = new (775, D_335410) FieldMovieRecord;
        record->frame = func_00288180(movie);
        record->number = message;
        record->voice = 0;
        record->kind = MOVIE_RECORD_MESSAGE;
        append_node(record, DEFAULT_NODE_KIND);
    }
}

bool FieldMovieManager::update_playback()
{
    if (!movie)
    {
        func_002886C0(this);
        func_002886B0(g_field_context_ref, 0);
        return false;
    }

    if (!started)
    {
        if (start_delay)
        {
            start_delay--;
            return true;
        }

        started = true;
        movie->func_0042D8D0();
    }

    if (!func_002886A0(movie))
    {
        if (options & 1)
        {
            char* text = reinterpret_cast<char*>(MOVIE_RECORD_TEXT);
            text += sprintf(text, D_335430, func_00288680(func_00288690(g_field_context_ref)));
            s32 index = 0;
            FieldListLinks* node = func_00288670(this);

            for (;;)
            {
                node = func_00288660(node);

                if (func_00288650(this, node))
                {
                    break;
                }

                FieldMovieRecord* record = static_cast<FieldMovieRecord*>(node);

                if (record->kind == MOVIE_RECORD_MESSAGE)
                {
                    text += sprintf(text, D_335498, index, record->number, record->frame);
                    index++;
                }
            }

            text += sprintf(text, D_3354B0);
            index = 0;
            node = func_00288670(this);

            for (;;)
            {
                node = func_00288660(node);

                if (func_00288650(this, node))
                {
                    break;
                }

                FieldMovieRecord* record = static_cast<FieldMovieRecord*>(node);

                if (record->kind == MOVIE_RECORD_VOICE)
                {
                    text += sprintf(text, D_3354D8, index, record->number, record->voice, record->frame);
                    index++;
                }
            }

            text += sprintf(text, D_3354E8);
            char name[256];
            sprintf(name, D_3354F0, path);
            s32 file = sceOpen(name, MOVIE_RECORD_OPEN_FLAGS);
            sceWrite(file, reinterpret_cast<const void*>(MOVIE_RECORD_TEXT), reinterpret_cast<u32>(text) - MOVIE_RECORD_TEXT);
            sceClose(file);
            printf(D_335510, name);
        }

        func_002886C0(this);
        func_002886B0(g_field_context_ref, 0);
        field_update_time_step(func_00288640(g_field_context_ref), 1.0f);
        return false;
    }

    if (holding && hold_delay)
    {
        hold_delay--;
        return true;
    }

    bool busy = movie->func_0042BFA0();

    if (busy)
    {
        if (!holding)
        {
            hold_delay = 3;
        }

        holding = true;
    }
    else
    {
        holding = 0;
    }

    return busy;
}

/**
 * @brief Get the current field context.
 * @param ref Holder of the field context.
 * @return Field context.
 */
ResidentContext* func_00288640(const ResidentContextRef* ref)
{
    return ref->context;
}

/**
 * @brief Test whether a list walk is back at its start.
 * @param sentinel List sentinel.
 * @param node Current node.
 * @return Nonzero at the end of the list.
 */
s32 func_00288650(const void* sentinel, const void* node)
{
    return sentinel == node;
}

/**
 * @brief Get the node after a node.
 * @param node Node or list sentinel.
 * @return Next node.
 */
FieldListLinks* func_00288660(const FieldListLinks* node)
{
    return node->next;
}

/**
 * @brief Get a list's sentinel.
 * @param list List.
 * @return Sentinel at the start of the list.
 */
FieldListLinks* func_00288670(void* list)
{
    return static_cast<FieldListLinks*>(list);
}

/**
 * @brief Get the debug state's text at offset 0x140.
 * @param state Debug state.
 * @return The text, which starts the written movie record.
 */
char* func_00288680(FieldDebugState* state)
{
    return reinterpret_cast<char*>(state) + 0x140;
}

/**
 * @brief Get the debug state.
 * @param ref Holder of the field context.
 * @return Debug state.
 */
FieldDebugState* func_00288690(const ResidentContextRef* ref)
{
    return ref->context->debug_state;
}

/**
 * @brief Test whether the movie is still playing.
 * @param movie Movie.
 * @return Nonzero while it plays.
 */
u8 func_002886A0(const LibMovieCapture* movie)
{
    return movie->is_playing;
}

/**
 * @brief Set the context's movie manager.
 * @param ref Holder of the field context.
 * @param manager Movie manager, or null.
 */
void func_002886B0(const ResidentContextRef* ref, FieldMovieManager* manager)
{
    ref->context->movie_manager = manager;
}

/**
 * @brief Clear the context's flag the manager's movie set, then delete the manager.
 * @param manager Movie manager, or null.
 */
void func_002886C0(FieldMovieManager* manager)
{
    func_00288710(func_00288640(g_field_context_ref), 0);
    delete manager;
}

/**
 * @brief Set the context flag that is on while the manager's movie exists.
 * @param context Field context.
 * @param value New value.
 */
void func_00288710(ResidentContext* context, s32 value)
{
    context->unkde_3 = value;
}

void FieldMovieManager::start(const char* path, float length, s32 options)
{
    movie = new (672, D_335410) LibMovieCapture;

    if (movie)
    {
        func_00288710(func_00288640(g_field_context_ref), 1);
        movie->func_0042D940(g_display, g_display_manager, g_light_list, (s32)length);
        func_00288820(movie, 0x4000000);
        movie->func_0042D910(path);
        start_delay = 1;
        this->options = options;
        strcpy(this->path, path);
    }
}

/**
 * @brief Set the movie's first word.
 * @param movie Movie.
 * @param value New value.
 */
void func_00288820(LibMovieCapture* movie, s32 value)
{
    movie->unk00 = value;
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

/** Screen matrix of the movie, wrapped so that its constructor is called out of line. */
struct FieldMovieScreen
{
    LibMatrix44Value matrix;
};

/**
 * @brief Set one corner of a movie strip.
 * @param corner Corner to set.
 * @param x Horizontal position.
 * @param y Vertical position.
 */
static inline void set_strip_corner(FieldVec4B* corner, float x, float y)
{
    corner->set(FieldVec4A(x, y, 0.0f, 1.0f));
}

/**
 * @brief Combine a camera's view and projection.
 * @param screen Matrix to write.
 * @param camera Camera.
 */
static inline void set_movie_screen(FieldMovieScreen* screen, const LibCamera* camera)
{
    func_002893D0(&screen->matrix, func_00289440(camera->projection_matrix, camera->view_matrix));
}

#pragma push
#pragma dont_inline off
// TODO: The game inlines only the VU0 helpers here; this depth keeps the vector and matrix functions as calls.
#pragma inline_depth(1)
/**
 * @brief Upload the shown movie frame in 16-pixel strips and draw each one as a textured quad placed in the scene.
 * @param state Decoder state, which holds the packet.
 * @param matrix Camera whose view and projection place the quads.
 * @param size Width and height of the picture.
 * @param placement Matrix that places the picture.
 * @param colour Quad colour; any alpha but 0x80 blends.
 * @return The packet's address, or zero when no frame is ready.
 */
s32 func_00288830(LibMovieState* state, const void* matrix, const FieldVec4B* size, const LibMatrix44Value* placement, u32 colour)
{
    if (func_00289470(state))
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
    s64* packet = reinterpret_cast<s64*>(reinterpret_cast<u32>(static_cast<FieldMovieState*>(state)->packet) | 0x20000000);
    LibImageInfo request;
    request.width = 0x40;
    request.height = state->height;
    request.data_size = ((state->height + 63) & ~63) << 8;
    request.width_log2 = 6;
    request.height_log2 = 10;
    request.psm = 0;
    u32 address = g_texture_cache->find_texture(&request, 'MpEg', 1, 0, 0, 1, 0);

    if (!address)
    {
        return 0;
    }

    FieldVec4B* vertices = new (513, D_335410) FieldVec4B[strips * 4];
    s32 x = 0.5f * -size->x;
    s32 y = 0.5f * -size->y;
    float step = state->unk80C4 * (size->x / strips);
    float height = state->unk80C8 * size->y;
    vu0_load_matrix(placement);

    for (s32 i = 0; i < strips; i++)
    {
        FieldVec4B* quad = &vertices[i * 4];

        for (s32 j = 0; j < 4; j++)
        {
            set_strip_corner(&quad[j], x, y);
        }

        quad[1].x = quad[3].x = x + step;
        quad[2].y = quad[3].y = y + height;

        for (s32 j = 0; j < 4; j++)
        {
            lib_transform_vector_loaded(&quad[j], &quad[j]);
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

    FieldMovieScreen screen;
    set_movie_screen(&screen, static_cast<const LibCamera*>(matrix));
    vu0_start_microprogram_1f0_vf5_vf8(&screen);
    u64 prim;
    u32 frame;
    s32 j;
    u64 buffer;
    u64 position;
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
    x = 0.5f * -size->x;

    for (s32 i = 0; i < strips; i++)
    {
        FieldVec4B* quad = &vertices[i * 4];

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
        position = 1;
        *packet++ = position;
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
        *packet++ = func_002893B0(2);
        *packet++ = GS_REGISTER_ALPHA_2;
        *packet++ = colour;
        *packet++ = GS_REGISTER_RGBAQ;
        x = x + step;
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

extern const u64 g_blend_mode_alphas[];
#pragma pop

/**
 * @brief Read a GS alpha setting.
 * @param index Index of the setting.
 * @return ALPHA register value.
 */
u64 func_002893B0(s32 index)
{
    return g_blend_mode_alphas[index];
}

/**
 * @brief Copy a matrix.
 * @param destination Matrix to write.
 * @param source Matrix to copy.
 * @return A copy of the written matrix.
 */
LibMatrix44Value func_002893D0(LibMatrix44Value* destination, const LibMatrix44Value& source)
{
    unsigned __int128* output = reinterpret_cast<unsigned __int128*>(destination);
    const unsigned __int128* input = reinterpret_cast<const unsigned __int128*>(&source);
    output[0] = input[0];
    output[1] = input[1];
    output[2] = input[2];
    output[3] = input[3];
    return *destination;
}

/**
 * @brief Multiply two matrices.
 * @param first First matrix.
 * @param second Second matrix.
 * @return The product.
 */
LibMatrix44Value func_00289440(const LibMatrix44Value& first, const LibMatrix44Value& second)
{
    return lib_multiply_matrices(first, second);
}

/**
 * @brief Test whether no decoded frame is ready.
 * @param state Decoder state.
 * @return Nonzero when none is.
 */
s32 func_00289470(const LibMovieState* state)
{
    return state->ready_count == 0;
}

/**
 * @brief Build the next frame's packet at the player's screen position, fading its colour in.
 * @param matrix Matrix passed on to the frame packet builder.
 * @param context Opaque caller context; unused.
 */
void FieldMoviePlayer::build_packet(const void* matrix, void* context)
{
    packet_built = 0;
    packet_done = 0;
    LibMovieState* state = func_00289680(func_00289690(this));
    FieldVec4B size;
    size.x = position[0];
    size.y = position[1];
    u32 colour;

    if (fade_time < fade_duration)
    {
        fade_time += func_00289670(g_field_context_ref);
        float time = fade_time;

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

    s32 packet = func_00288830(state, matrix, &size, &placement, colour);

    if (packet)
    {
        func_00289660(this, packet);
        packet_built = 1;
    }
}

/**
 * @brief Set the packet the player submits.
 * @param player Movie player.
 * @param packet Address of the frame packet.
 */
void func_00289660(LibMoviePlayer* player, s32 packet)
{
    player->frame_packet = packet;
}

/**
 * @brief Get the length of the current field step.
 * @param ref Holder of the field context; unused.
 * @return Step length in frames.
 */
float func_00289670(const ResidentContextRef* ref)
{
    return g_frame_ticks;
}

/**
 * @brief Get the decoder's state.
 * @param decoder Movie decoder.
 * @return Decoder state.
 */
LibMovieState* func_00289680(const LibMovieDecoder* decoder)
{
    return decoder->state;
}

/**
 * @brief Get the player's decoder.
 * @param player Movie player.
 * @return Movie decoder.
 */
LibMovieDecoder* func_00289690(LibMoviePlayer* player)
{
    return &player->decoder;
}

/**
 * @brief Place the player and start its fade.
 * @param player Movie player.
 * @param translation Placement translation.
 * @param rotation Placement rotation.
 * @param colour Colour to fade in to.
 * @param x Screen x.
 * @param y Screen y.
 * @param fade_duration Fade-in time.
 */
void func_002896A0(FieldMoviePlayer* player, const FieldVec4A* translation, const FieldVec4A* rotation, u32 colour, float x, float y,
                   float fade_duration)
{
    player->translation.set(*translation);
    func_002880B0(&player->rotation, rotation);
    func_00289790(&player->rotation, &player->placement, &player->translation);
    player->position[0] = x;
    player->position[1] = y;
    player->colour = colour;
    player->fade_duration = fade_duration;
    player->fade_time = -6.0f;
}

#pragma push
#pragma dont_inline off
/**
 * @brief Build a placement matrix from a rotation and a translation.
 * @param rotation Rotation quaternion.
 * @param placement Matrix to write.
 * @param translation Translation.
 */
void func_00289790(const FieldVec4A* rotation, LibMatrix44Value* placement, const FieldVec4B* translation)
{
    vu0_load_rotation_vf5(rotation);
    vu0_load_translation_vf16(translation);
    vu0_start_microprogram_728();
    func_00289830(placement, 3)->x = 0.0f;
    func_00289830(placement, 3)->y = 0.0f;
    func_00289830(placement, 3)->z = 0.0f;
    func_00289830(placement, 3)->w = 1.0f;
    vu0_wait_microprogram();
    vu0_store_rows_vf8_vf10(placement);
}
#pragma pop

/**
 * @brief Get a matrix row as a vector.
 * @param matrix Matrix.
 * @param row Row index.
 * @return The row.
 */
FieldVec4A* func_00289830(LibMatrix44Value* matrix, s32 row)
{
    return &reinterpret_cast<FieldVec4A*>(matrix)[row];
}

/**
 * @brief Give the player's decoder another state, with frame buffers for the player's size.
 * @param player Movie player.
 * @param state New decoder state.
 */
void func_00289840(LibMoviePlayer* player, LibMovieState* state)
{
    func_002898F0(player);
    s32 width = func_002898E0(player);
    s32 height = func_002898D0(player);
    state->allocate_frames(width, height);
    func_002898B0(player, state);
}

/**
 * @brief Replace the player's decoder state.
 * @param player Movie player.
 * @param state New decoder state.
 */
void func_002898B0(LibMoviePlayer* player, LibMovieState* state)
{
    player->decoder.replace_state(state);
}

/**
 * @brief Get the player's frame height.
 * @param player Movie player.
 * @return Height in pixels.
 */
s32 func_002898D0(const LibMoviePlayer* player)
{
    return player->height;
}

/**
 * @brief Get the player's frame width.
 * @param player Movie player.
 * @return Width in pixels.
 */
s32 func_002898E0(const LibMoviePlayer* player)
{
    return player->width;
}

/**
 * @brief Delete the player's decoder state.
 * @param player Movie player.
 */
void func_002898F0(LibMoviePlayer* player)
{
    player->decoder.delete_state();
}

/**
 * @brief Initialize the player for a frame size.
 * @param width Frame width.
 * @param height Frame height.
 */
FieldMoviePlayer::FieldMoviePlayer(s32 width, s32 height) : LibMoviePlayer(width, height)
{
    func_002899B0(this, 0xC00);
    func_002899A0(this, 0xFBFF);
}

/**
 * @brief Clear draw flags.
 * @param object Object to change.
 * @param mask Flags to keep.
 */
void func_002899A0(LibTransformOwner* object, u16 mask)
{
    object->draw_flags &= mask;
}

/**
 * @brief Set the object's type.
 * @param object Object to change.
 * @param type New type.
 */
void func_002899B0(LibTransformOwner* object, s32 type)
{
    object->type_id = type;
}

/**
 * @brief Get the size of one of the movie player's heaps.
 * @param index Heap index.
 * @param width Frame width.
 * @param height Frame height.
 * @return Size in bytes, or zero for an index past the last heap.
 */
u32 func_002899D0(s32 index, s32 width, s32 height)
{
    if (index >= MOVIE_HEAP_COUNT)
    {
        return 0;
    }

    switch (index)
    {
    case 0:
        return 0xC300;
    case 1:
        return 0x70000;
    case 2:
        return width * height * 9 / 2 + 0x176C;
    case 3:
        return 0x15E7C0;
    case 4:
    case 5:
        return width * height * 4;
    }

    return 0;
}

/** @brief Start the queued movie once the music and resources allow it, and tear everything down after it ends. */
void FieldMovieSlot::update()
{
    if (finished)
    {
        delete heap;
        heap = 0;
        func_00289D40(func_00289D50(g_field_context_ref));
        release();
        return;
    }

    if (!heap || !player)
    {
        return;
    }

    if (play_pending)
    {
        if (resident_sound_is_music_playing(g_sound, -1))
        {
            switch_music_track(func_00289D00(g_field_context_ref), FIELD_MUSIC_NONE, 0, 0);
            return;
        }

        if (func_00289CF0(g_resource_archive) || resident_update_resource_queue(g_resource_queue))
        {
            return;
        }

        lib_movie_play(player, D_3248D0[movie].movie, 0);
        play_pending = 0;
        playing = true;
    }

    if (playing || failed)
    {
        if (!func_00289CE0(player) || failed || (func_00289CE0(player) && (func_00289CC0(g_field_context_ref, 0) & MOVIE_SKIP_BUTTON)))
        {
            playing = 0;
            finished = true;
            lib_movie_stop(player);
            FlushCache(0);

            if (player)
            {
                player->destroy();
                player = 0;
            }
        }
    }
}

/**
 * @brief Read the buttons a controller has just pressed.
 * @param ref Holder of the field context.
 * @param index Controller port.
 * @return Pressed buttons.
 */
u32 func_00289CC0(const ResidentContextRef* ref, s32 index)
{
    return ref->context->input->pressed[index];
}

/**
 * @brief Test whether the player is playing its movie.
 * @param player Movie player.
 * @return Nonzero while it plays.
 */
u8 func_00289CE0(const LibMoviePlayer* player)
{
    return player->is_playing;
}

/**
 * @brief Test whether the archive is reading.
 * @param archive Resource archive.
 * @return Nonzero while a read is running.
 */
u8 func_00289CF0(const ResidentArchive* archive)
{
    return archive->read_busy;
}

/**
 * @brief Get the field's sound list.
 * @param ref Holder of the field context.
 * @return Sound list.
 */
FieldSoundList* func_00289D00(const ResidentContextRef* ref)
{
    return ref->context->sounds;
}

/** @brief Detach the object and add it to the resident release queue. */
void FieldMovieSlot::release()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

/**
 * @brief Clear the script's movie slot.
 * @param script Field script.
 */
void func_00289D40(FieldDisplayScript* script)
{
    script->movie_slot = 0;
}

/**
 * @brief Get the field's script.
 * @param ref Holder of the field context.
 * @return Field script.
 */
FieldDisplayScript* func_00289D50(const ResidentContextRef* ref)
{
    return ref->context->script;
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
    if (movie != key)
    {
        movie = key;
        play_pending = true;
        unk24_2 = 0;
        finished = 0;
        heap = new (315, D_335410) ResidentHeap;

        if (!heap)
        {
            failed = true;
            return;
        }

        void* previous;
        func_0028A290(heap, 0x40);
        s32 frame_height = (s32)height;
        s32 frame_width = (s32)width;

        if (!heap->create_memory(func_0028A250(frame_width, frame_height) + 0x7FFF + 0x4141))
        {
            failed = true;
            return;
        }

        printf(D_335548, func_0028A250(frame_width, frame_height) + 0x7FFF + 0x4141);
        previous = resident_exchange_allocation_heap(heap);
        player = new (330, D_335410) FieldMoviePlayer(frame_width, frame_height);
        FieldMovieDecoderState* state = new (331, D_335410) FieldMovieDecoderState;

        if (!player || !state)
        {
            delete player;
            player = 0;
            delete state;
            resident_exchange_allocation_heap(previous);
            return;
        }

        func_00289840(player, state);
        resident_exchange_allocation_heap(previous);
        func_002896A0(player, translation, rotation, colour, x, y, fade_duration);
        func_0028A130(player, 1.0f, 1.0f);
        func_0028A0A0(player, 0x800, 0x800, 0xF42400);
        lib_object_detach_owner(player);
        static_cast<LibRenderer*>(g_renderer)->insert_node_after(func_00288670(g_renderer), player, -1);
        heap->report_used_blocks();
    }
}

/**
 * @brief Store the player's decoder words at offset 0x80AC.
 * @param player Movie player.
 * @param first First word.
 * @param second Second word.
 * @param third Third word.
 */
void func_0028A0A0(LibMoviePlayer* player, s32 first, s32 second, s32 third)
{
    func_0028A100(func_00289680(&player->decoder), first, second, third);
}

/**
 * @brief Store the three words at offset 0x80AC.
 * @param state Decoder state.
 * @param first First word.
 * @param second Second word.
 * @param third Third word.
 */
void func_0028A100(LibMovieState* state, s32 first, s32 second, s32 third)
{
    state->unk80AC = first;
    state->unk80B0 = second;
    state->unk80B4 = third;
}

/**
 * @brief Set the player's picture scale.
 * @param player Movie player.
 * @param first First scale.
 * @param second Second scale.
 */
void func_0028A130(LibMoviePlayer* player, float first, float second)
{
    func_0028A180(func_00289680(&player->decoder), first, second);
}

/**
 * @brief Store the two scale words at offset 0x80C4.
 * @param state Decoder state.
 * @param first First scale.
 * @param second Second scale.
 */
void func_0028A180(LibMovieState* state, float first, float second)
{
    state->unk80C4 = first;
    state->unk80C8 = second;
}

FieldMovieDecoderState::~FieldMovieDecoderState()
{
}

FieldMovieDecoderState::FieldMovieDecoderState()
{
}

/**
 * @brief Get the memory a movie of a frame size needs, without its decoder state.
 * @param width Frame width.
 * @param height Frame height.
 * @return Size in bytes.
 */
s32 func_0028A250(s32 width, s32 height)
{
    s32 product = width * height;
    s32 half = product * 9 / 2;
    s32 subtotal = half + 1283948;
    return subtotal + product * 8 + 677824;
}

/**
 * @brief Set a heap's allocation alignment.
 * @param heap Heap.
 * @param alignment Alignment in bytes.
 */
void func_0028A290(ResidentHeap* heap, s32 alignment)
{
    heap->alignment = alignment;
}

/** @brief Start with no movie, heap or player. */
FieldMovieSlot::FieldMovieSlot()
{
    movie = -1;
    playing = 0;
    play_pending = 0;
    unk24_2 = true;
    finished = 0;
    failed = 0;
    heap = 0;
    player = 0;
}

/**
 * @brief Create the movie player's heaps, resuming after the last one made.
 * @return 1 when every heap exists, 0 when the player has no heap or one can't be made.
 */
u32 FieldChangeMovie::create_heaps()
{
    if (!heap)
    {
        return 0;
    }

    void* previous = resident_exchange_allocation_heap(0);

    for (s32 i = heap_count; i < MOVIE_HEAP_COUNT; i++)
    {
        u32 size = func_002899D0(i, MOVIE_WIDTH, MOVIE_HEIGHT) + 0x80;

        if (i == 0)
        {
            if (!heap->create_memory(size))
            {
                heap_count = i;
                resident_exchange_allocation_heap(previous);
                return 0;
            }
        }
        else if (!resident_heap_add_child(heap, size))
        {
            heap_count = i;
            resident_exchange_allocation_heap(previous);
            return 0;
        }
    }

    resident_exchange_allocation_heap(previous);
    return 1;
}

/**
 * @brief Build the player once the field change has released the old field: unload the player character, empty the release
 * queues, then make the heaps and the movie player.
 * @param arg Unused.
 */
void FieldChangeMovie::on_notify(void* arg)
{
    func_0028A8D0(func_00288690(g_field_context_ref))->release_nodes();
    FieldPlayerActor* actor = func_0028A8C0(g_field_context_ref);

    if (unload_player)
    {
        actor->unload(0);
    }

    actor->stop_motion();
    FieldMotionList* motion = func_0028A8B0(actor);

    if (motion)
    {
        func_0028A840(motion);
    }

    func_0028A830(g_field_context_ref)->destroy_listed((unload_player != 0) ^ 1);

    for (s32 i = 0; i < 9; i++)
    {
        func_0028A820(g_field_context_ref)->release_queued(0);
        resident_drain_release_queues(g_resident_release_queues);
    }

    heap = new (213, D_335410) ResidentHeap;

    if (!heap)
    {
        failed = true;
        return;
    }

    func_0028A290(heap, 0x40);
    lib_settle_c_heap();

    if (!create_heaps())
    {
        FieldResourceLoaderList* list = func_0028A810(g_field_context_ref);
        FieldListLinks* node = func_00288670(&list->sentinel);

        for (;;)
        {
            node = func_00288660(node);

            if (func_00288650(&list->sentinel, node))
            {
                break;
            }

            FieldResourceLoadTask* task = static_cast<FieldResourceLoadTask*>(node);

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
    player = new (242, D_335410) LibMoviePlayer(MOVIE_WIDTH, MOVIE_HEIGHT);
    resident_exchange_allocation_heap(previous);

    if (!player)
    {
        failed = true;
        return;
    }

    heap->report_used_blocks();
    s32 widescreen = func_0028A7E0(reinterpret_cast<FieldSettingsRecord*>(resident_find_entry(resident_get_entry_table(resident_get_system()), 1)));
    func_0028A790(player, widescreen);
    func_0028A130(player, 1.0f, 1.0f);
    func_0028A0A0(player, 0x800, 0x800, 0xF42400);
    lib_object_detach_owner(player);
    static_cast<LibRenderer*>(g_renderer)->insert_node_after(func_00288670(g_renderer), player, -1);
}

/**
 * @brief Tell the player's decoder whether the display is widescreen.
 * @param player Movie player.
 * @param widescreen Nonzero for widescreen.
 */
void func_0028A790(LibMoviePlayer* player, s32 widescreen)
{
    func_0028A7D0(func_00289680(&player->decoder), widescreen);
}

/**
 * @brief Set the decoder's widescreen flag.
 * @param state Decoder state.
 * @param widescreen Nonzero for widescreen.
 */
void func_0028A7D0(LibMovieState* state, s32 widescreen)
{
    state->widescreen = widescreen;
}

/**
 * @brief Read the widescreen setting.
 * @param record Settings record.
 * @return Nonzero for widescreen.
 */
s32 func_0028A7E0(const FieldSettingsRecord* record)
{
    return func_0028A800(&record->display);
}

/**
 * @brief Read the widescreen setting.
 * @param settings Display settings.
 * @return Nonzero for widescreen.
 */
s32 func_0028A800(const FieldSettingsDisplay* settings)
{
    return settings->widescreen;
}

/**
 * @brief Get the field's resource loaders.
 * @param ref Holder of the field context.
 * @return Loader list.
 */
FieldResourceLoaderList* func_0028A810(const ResidentContextRef* ref)
{
    return ref->context->loader_list;
}

/**
 * @brief Get the field's release rings.
 * @param ref Holder of the field context.
 * @return Release rings.
 */
FieldReleaseRings* func_0028A820(const ResidentContextRef* ref)
{
    return ref->context->release_rings;
}

/**
 * @brief Get the field's archives.
 * @param ref Holder of the field context.
 * @return Archive list.
 */
FieldArchiveList* func_0028A830(const ResidentContextRef* ref)
{
    return ref->context->archives;
}

/**
 * @brief Drop the current motion and release the two cached ones.
 * @param list Motion list.
 */
void func_0028A840(FieldMotionList* list)
{
    list->current = 0;

    for (s32 i = 0; i < 2; i++)
    {
        if (list->cache[i])
        {
            list->cache[i]->release();
            list->cache[i] = 0;
        }
    }
}

/**
 * @brief Get the player character's motion list.
 * @param actor Player character.
 * @return Motion list, or null.
 */
FieldMotionList* func_0028A8B0(const FieldPlayerActor* actor)
{
    return actor->motion_list;
}

/**
 * @brief Get the player character.
 * @param ref Holder of the field context.
 * @return Player character.
 */
FieldPlayerActor* func_0028A8C0(const ResidentContextRef* ref)
{
    return ref->context->player;
}

/**
 * @brief Get the debug state's list of missing records.
 * @param state Debug state.
 * @return Record list.
 */
FieldUpdateList* func_0028A8D0(FieldDebugState* state)
{
    return &state->missing_records;
}

/**
 * @brief Run the movie: stop the field and request the next scene, play the movie when the music has stopped, and release
 *        everything when it ends or is skipped.
 */
void FieldChangeMovie::update()
{
    if (finished)
    {
        if (release_delay > 0.0f)
        {
            release_delay -= func_00289670(g_field_context_ref);
            return;
        }

        delete heap;
        heap = 0;
        func_0028B240(func_00289D50(g_field_context_ref));
        release();
        rebuild_field_display(func_00288640(g_field_context_ref), 0, 0x7F000000);
        return;
    }

    if (!change_requested)
    {
        bool load_auxiliary = true;
        FieldResourceLoaderList* list = func_0028A810(g_field_context_ref);
        FieldListLinks* node = func_00288670(&list->sentinel);

        for (;;)
        {
            node = func_00288660(node);

            if (func_00288650(&list->sentinel, node))
            {
                break;
            }

            if (static_cast<FieldResourceLoadTask*>(node)->get_load_kind() == FIELD_LOAD_KIND_MUSIC)
            {
                field_index = -1;
                load_auxiliary = false;
                func_0028B220(func_00288640(g_field_context_ref), 1);
                break;
            }
        }

        FieldChangeRequest* change = new FieldChangeRequest(
            field_index, (load_auxiliary ? FIELD_CHANGE_KEEP_FLAGGED_ARCHIVES : 0) | FIELD_CHANGE_RELEASE_LOADER_NODES);

        if (!change)
        {
            return;
        }

        FieldContextResourceLoader* loader = func_0028B210(change);

        if (loader)
        {
            lib_object_detach_owner(loader);
            list->insert_node_after(func_00288670(&list->sentinel), loader, -1);
            unload_player = func_0028B200(loader);
        }
        else
        {
            unload_player = !load_auxiliary;
        }

        func_0028B1F0(g_field_context_ref)->release_nodes();
        func_0028B1E0(g_field_context_ref)->release_character_shadows();
        reinterpret_cast<FieldListLinks*>(func_0028B1E0(g_field_context_ref))->release_objects(1);
        func_0028B1D0(g_field_context_ref)->release_nodes();
        func_0028B1C0(change, this);
        g_update_list->append_node(change, -1);
        func_0028B1B0(g_field_context_ref)->reset_to_default(0);
        FieldSoundList* music = func_00289D00(g_field_context_ref);
        music->stop_sounds();
        music->release_nodes();
        release_resource_buffers(field_context_loader(g_field_context_ref), 0, 1);
        func_0028A8C0(g_field_context_ref)->set_visible(0, 1);
        func_0028B1A0(g_field_context_ref)->release_nodes();
        release_script_label(func_00289D50(g_field_context_ref));
        u32 color = 0x7F000000;
        FieldColorTransition* transition = func_0028B180(func_00289D50(g_field_context_ref), 0);

        if (transition)
        {
            color = func_0028B170(transition);
        }

        rebuild_field_display(func_00288640(g_field_context_ref), 1, color);
        change_requested = true;

        if (D_3248D0[movie_index].stop_music)
        {
            switch_music_track(music, FIELD_MUSIC_NONE, 0, 0);
        }
        else if (!func_0028B150(music))
        {
            switch_music_track(music, FIELD_MUSIC_NONE, 0, 0);
        }

        delete g_screen_text;
        g_screen_text = 0;
        g_screen_text = new (140, D_335410) FieldPacketDrawer(0x1000);
        func_0028B080(g_screen_text, 1);
        g_screen_text->load_font();
        func_0028B070(g_screen_text, g_screen_overlay_depth);
        reinterpret_cast<LibScreenText*>(g_screen_text)->begin(16, 16);
        return;
    }

    if (!heap || !player)
    {
        return;
    }

    if (play_pending)
    {
        if (func_00289CF0(g_resource_archive) || resident_update_resource_queue(g_resource_queue))
        {
            return;
        }

        if (!func_0028B150(func_00289D00(g_field_context_ref)))
        {
            if (resident_sound_is_stream_state_set(g_sound) || resident_sound_is_music_playing(g_sound, -1))
            {
                return;
            }
        }

        printf(D_335550, movie_index);
        s32 movie = D_3248D0[movie_index].movie;
        lib_movie_play(player, movie, movie != 0x1C);
        play_pending = 0;
        playing = true;
        func_0028AFB0(func_00289D50(g_field_context_ref));
    }

    if (playing || failed)
    {
        if (failed || !player || !func_00289CE0(player) ||
            (func_00289CE0(player) && (func_00289CC0(g_field_context_ref, 0) & MOVIE_SKIP_BUTTON)))
        {
            playing = 0;
            finished = true;

            if (player)
            {
                lib_movie_stop(player);
            }

            FlushCache(0);

            if (player)
            {
                player->destroy();
                player = 0;
            }

            delete g_screen_text;
            g_screen_text = 0;
            release_delay = 2.0f;
        }
    }
}

/**
 * @brief Release the script's screen objects and its texture transition.
 * @param script Field script.
 */
void func_0028AFB0(FieldDisplayScript* script)
{
    for (s32 i = 0; i < 8; i++)
    {
        if (script->effects.objects[i])
        {
            script->effects.objects[i]->release();
            script->effects.objects[i] = 0;
        }
    }

    if (script->texture_transition)
    {
        script->texture_transition->destroy();
        script->texture_transition = 0;
    }
}

/**
 * @brief Test whether the sound system's stream is in use.
 * @param sound Resident sound state.
 * @return Nonzero while it is.
 */
s32 resident_sound_is_stream_state_set(ResidentSound* sound)
{
    return resident_stream_query(sound->stream, 0, 0, 0, 1) != 0;
}

/**
 * @brief Set the depth the screen text draws at.
 * @param text Screen text.
 * @param depth New depth.
 */
void func_0028B070(FieldPacketDrawer* text, s32 depth)
{
    text->depth = depth;
}

/**
 * @brief Set the screen text's byte at offset 0x18.
 * @param text Screen text.
 * @param value New value.
 */
void func_0028B080(FieldPacketDrawer* text, u8 value)
{
    text->unk18 = value;
}

/**
 * @brief Start without a font, with a text packet of the given size.
 * @param quadwords Packet size in quadwords.
 */
FieldPacketDrawer::FieldPacketDrawer(s32 quadwords)
    : shared_font(0), font_image(0), packet(reinterpret_cast<FieldGsPacket*>(new (38, D_334548) LibPacketBuffer(quadwords)))
{
    unk18 = 0;
    depth = 0xFFFF;
}

/**
 * @brief Test whether the music comes from a loaded file.
 * @param sounds Sound list.
 * @return Nonzero when it does.
 */
s32 func_0028B150(const FieldSoundList* sounds)
{
    return sounds->music == FIELD_MUSIC_LOADED_FILE;
}

/**
 * @brief Get a screen transition's colour.
 * @param transition Screen transition.
 * @return Packed colour.
 */
u32 func_0028B170(const FieldColorTransition* transition)
{
    return transition->color;
}

/**
 * @brief Get one of the script's screen transitions.
 * @param script Field script.
 * @param index Transition slot.
 * @return Transition, or null.
 */
FieldColorTransition* func_0028B180(const FieldDisplayScript* script, u8 index)
{
    return script->effects.transitions[index];
}

/**
 * @brief Get the field's event shapes.
 * @param ref Holder of the field context.
 * @return Event shape list.
 */
FieldEventShapeList* func_0028B1A0(const ResidentContextRef* ref)
{
    return ref->context->event_shapes;
}

/**
 * @brief Get the field's camera.
 * @param ref Holder of the field context.
 * @return Camera.
 */
FieldCamera* func_0028B1B0(const ResidentContextRef* ref)
{
    return ref->context->camera;
}

/**
 * @brief Set the object a field change reports to.
 * @param change Field change.
 * @param callback Object to notify.
 */
void func_0028B1C0(FieldChangeRequest* change, FieldCallback* callback)
{
    change->done_callback = callback;
}

/**
 * @brief Get the field's effects.
 * @param ref Holder of the field context.
 * @return Effect list.
 */
FieldEffectList* func_0028B1D0(const ResidentContextRef* ref)
{
    return ref->context->effects;
}

/**
 * @brief Get the field's object manager.
 * @param ref Holder of the field context.
 * @return Object manager.
 */
FieldObjectManager* func_0028B1E0(const ResidentContextRef* ref)
{
    return ref->context->object_manager;
}

/**
 * @brief Get the field's controllers.
 * @param ref Holder of the field context.
 * @return Controller list.
 */
FieldControllerList* func_0028B1F0(const ResidentContextRef* ref)
{
    return ref->context->controllers;
}

/**
 * @brief Test whether a loader also loads the auxiliary file.
 * @param loader Context loader.
 * @return Nonzero when it does.
 */
s32 func_0028B200(const FieldContextResourceLoader* loader)
{
    return loader->load_auxiliary;
}

/**
 * @brief Get the loader of a field change.
 * @param change Field change.
 * @return Context loader, or null.
 */
FieldContextResourceLoader* func_0028B210(const FieldChangeRequest* change)
{
    return change->loader;
}

/**
 * @brief Set the flag that says a movie finished without a field to change to.
 * @param context Field context.
 * @param value New value.
 */
void func_0028B220(ResidentContext* context, s32 value)
{
    context->state_flags.movie_finished = value;
}

/**
 * @brief Clear the script's field-change movie.
 * @param script Field script.
 */
void func_0028B240(FieldDisplayScript* script)
{
    script->movie = 0;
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
    change_requested = true;
    finished = 0;
    failed = 0;
    heap = 0;
    player = 0;
}

FieldMovieRecord::~FieldMovieRecord()
{
}

FieldMovieSlot::~FieldMovieSlot()
{
}

/**
 * @brief Report this slot's default list kind.
 * @return Always 4.
 */
s32 FieldMovieSlot::get_default_list_kind()
{
    return 4;
}

FieldChangeMovie::~FieldChangeMovie()
{
}

/**
 * @brief Report this object's default list kind.
 * @return Always 9.
 */
s32 FieldChangeMovie::get_default_list_kind()
{
    return 9;
}
