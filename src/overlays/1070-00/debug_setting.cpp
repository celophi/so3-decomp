#include "include_asm.h"
#include "vu0.h"
#include "overlays/1067-00/character_resources.h"
#include "overlays/1067-00/field_sounds.h"
#include "overlays/1067-00/named_actor.h"
#include "overlays/1067-00/field_transition.h"
#include "overlays/1067-00/height_map_object.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/lib/model.h"
#include "overlays/lib/scene.h"
#include "sdk/main/libc_0013CA60.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/light_random.h"
#include "main/entry_table.h"
#include "sdk/main/libc_guess_0013CD50.h"
#include "overlays/lib/shape.h"
#include "overlays/lib/animation.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/1067-00/field_sounds_inlines.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/1067-00/script_field_commands.h"
#include "overlays/1067-00/particle_effects.h"
#include "overlays/1067-00/script_object.h"
#include "main/resident_data.h"
#include "overlays/1067-00/event_actor.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/1067-00/idle_command_list.h"
#include "angle.h"
#include "overlays/1067-00/field_shapes.h"
#include "overlays/lib/link_system.h"
#include "overlays/lib/renderer.h"
#include "overlays/lib/light_list.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "main/sound.h"
#include "overlays/1067-00/field_loader_storage.h"
#include "overlays/1067-00/named_actor_inlines.h"
#include "overlays/lib/depth_of_field.h"
#include "sdk/main/libc_guess_0013C948.h"
#include "main/system.h"
#include "overlays/lib/save_data.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/1067-00/camera_motion.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/1067-00/player_actor.h"
#include "overlays/1067-00/menu_camera.h"
#include "overlays/1067-00/camera_commands.h"
#include "overlays/1067-00/field_frame.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/label_widgets.h"
#include "overlays/1067-00/resource_channel.h"
#include "overlays/lib/message_window.h"
#include "overlays/1067-00/field_message_windows.h"
#include "overlays/lib/quaternion_inlines.h"
#include "main/utility.h"
#include "overlays/1067-00/grid_effect.h"
#include "overlays/1067-00/light_actor.h"
#include "overlays/1067-00/music_loader.h"
#include "ee.h"
#include "overlays/1067-00/segment_clamp_vu0.h"
#include "overlays/1067-00/field_settings.h"
#include "overlays/1067-00/actor_commands.h"
#include "overlays/1067-00/enemy_actor.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/1067-00/track_actor.h"
#include "overlays/1067-00/actor_face.h"
#include "overlays/1067-00/transform_list.h"
#include "main/archive.h"
#include "sdk/main/libkernl_00121940.h"
#include "overlays/lib/transitions.h"
#include "overlays/1067-00/resource_loader_list.h"
#include "overlays/1067-00/field_archive.h"
#include "overlays/1067-00/script_field_commands_inlines.h"
#include "overlays/1067-00/model_actor.h"
#include "types.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/emission.h"
#include "overlays/lib/image_model.h"
#include "main/release_queue.h"
#include "overlays/1067-00/field_delta.h"
#include "overlays/1067-00/animation_entries.h"
#include "overlays/1067-00/actor_base.h"
#include "overlays/1067-00/map_shapes.h"
#include "overlays/lib/clip_region.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/lib/color_model.h"
#include "overlays/lib/shape_vu0.h"
#include "overlays/lib/transform_inlines.h"
#include "overlays/1067-00/vector_load_vu0.h"
#include "overlays/1067-00/map_object_inlines.h"
#include "overlays/lib/camera_context.h"
#include "overlays/1067-00/retained_resource_loader.h"
#include "sdk/main/libc_guess_00137290.h"
#include "clamp.h"
#include "align.h"
#include "overlays/lib/character_record.h"
#include "overlays/lib/character.h"
#include "overlays/1067-00/shadow_object.h"
#include "overlays/lib/matrix.h"
#include "overlays/lib/matrix_vu0.h"
#include "overlays/1067-00/rigid_body.h"
#include "main/decode.h"
#include "overlays/lib/panel.h"
#include "overlays/lib/text_widget.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/lib/grid_emitter.h"
#include "overlays/1067-00/follow_camera.h"
#include "overlays/1067-00/timed_command_list.h"
#include "overlays/1067-00/object_lists.h"
#include "overlays/1067-00/battle_resource_preloader.h"
#include "overlays/1067-00/shape_channel.h"
#include "overlays/lib/tracks.h"
#include "overlays/lib/quaternion_track.h"
#include "overlays/1067-00/context_resource_loader.h"
#include "overlays/1067-00/path_motion.h"
#include "overlays/lib/battle_setup.h"
#include "main/sound_set.h"
#include "overlays/1067-00/resource_requests.h"
#include "overlays/1067-00/menu_resources.h"
#include "overlays/1067-00/menu_manager.h"
#include "overlays/1067-00/menu_runtime.h"
#include "overlays/1067-00/script_sound_commands.h"
#include "main/main.h"
#include "overlays/1067-00/field_class_154E20_inlines.h"
#include "overlays/lib/color_fade.h"
#include "overlays/1067-00/battle_start.h"
#include "overlays/1070-00/debug_setting.h"
#include "overlays/1070-00/character_cheat.h"
#include "overlays/lib/widget_aggregate.h"
#include "overlays/lib/widget_aggregate_inlines.h"
#include "overlays/lib/system_settings.h"
#include "overlays/1067-00/item_use.h"
#include "overlays/lib/sound_effects.h"
#include "overlays/lib/item_allocation.h"
#include "overlays/lib/counted_list.h"
#include "overlays/1067-00/script_actor_commands.h"

/** Partial receiver containing two checked halfword groups and their check words. */
struct FieldCheckedState00
{
    s16 unk00;
    s16 unk02;
    s16 unk04;
    s16 unk06;
    s16 unk08;
    s16 unk0a;
    u8 unk0c[0xDC];
    s32 unke8;
    s32 unkec;
    u8 unkf0[0x1C];
    s32 unk10c;
};

/**
 * @brief Clamp a value to 0..9999 through the biased range the receiver stores.
 * @param object Receiver the value belongs to (unused).
 * @param value Value to clamp.
 * @return value limited to 0..9999.
 */
s32 lib_equipment_limit_stamina(FieldCheckedState00* object, s32 value);

s32 lib_character_limit_agility(const LibCharacterRecord* record, s32 hit);

s32 lib_character_limit_intelligence(const LibCharacterRecord* record, s32 intelligence);

extern LibGameState* g_game_state;

extern const char g_debug_setting_cpp_name[];

enum
{
    FIELD_DEBUG_RESOURCE = 0x1275,
    FIELD_DEBUG_FONT = 0x363,
    FIELD_DEBUG_SOUND_ID = 0x12345678,
    FIELD_RESERVE_CHARACTER_COUNT = 10,
    DEBUG_FLAG_COUNT = 0xC00,
    DEBUG_FIRST_CHEAT_FLAG = 0x76C,
    DEBUG_END_CHEAT_FLAG = 0x800,
    DEBUG_SOUND_COUNT = 0x5EF,
    DEBUG_SOUND_CONFIRM = 4,
    DEBUG_SOUND_REFUSE = 3
};

/** Text colours of the rows. */
enum
{
    DEBUG_TEXT_WHITE = 0xFFFFFF,
    DEBUG_TEXT_GRAY = 0x404040,
    DEBUG_TEXT_OPAQUE_WHITE = 0x80FFFFFF
};

/** Keys of the texts in the settings screen's font resource. */
enum
{
    DEBUG_TEXT_SKILL_NAMES = 2999,
    DEBUG_TEXT_NO_SKILL = 3132,
    DEBUG_TEXT_MAP = 5000,
    DEBUG_TEXT_FLAG,
    DEBUG_TEXT_ON,
    DEBUG_TEXT_OFF,
    DEBUG_TEXT_CURSOR,
    DEBUG_TEXT_SOUND,
    DEBUG_TEXT_BATTLE,
    DEBUG_TEXT_BATTLE_AREA,
    DEBUG_TEXT_MUSIC,
    DEBUG_TEXT_CHEATS,
    DEBUG_TEXT_FOL = 5020,
    DEBUG_TEXT_VARIABLE = 5022,
    DEBUG_TEXT_CHARACTERS = 5029,
    DEBUG_TEXT_RELATIONSHIP = 5040,
    DEBUG_TEXT_RELATIONSHIP_VALUE,
    DEBUG_TEXT_RELATIONSHIP_TO,
    DEBUG_TEXT_LEVEL_UP,
    DEBUG_TEXT_LEVEL_VALUE,
    DEBUG_TEXT_SP,
    DEBUG_TEXT_SP_VALUE,
    DEBUG_TEXT_SKILL,
    DEBUG_TEXT_SKILL_VALUE,
    DEBUG_TEXT_DIFFICULTY,
    DEBUG_TEXT_DIFFICULTIES
};

s32 item_debugger_set_text_source(FieldDebugResourceView* view, s32 slot);

s32 func_004609B0(FieldRuntime* runtime, void* data);

s32 func_0040A180(LibCharacterEquipment* equipment, s32 character, s32 kind, s32 amount, s32 replace);

void func_00401E50(LibExperienceTable* table, LibCharacterRecord* record, LibCharacterEquipment* equipment);

s32 func_00400CD0(LibExperienceTable* table, LibCharacterRecord* record, LibCharacterEquipment* equipment);

s32 func_00400A60(LibExperienceTable* table, LibCharacterRecord* record, LibCharacterEquipment* equipment);

s32 func_00400620(LibExperienceTable* table, LibCharacterRecord* record, LibCharacterEquipment* equipment);

/**
 * @brief Clear a vector.
 * @param vector Vector to clear.
 * @return The vector.
 */
static inline const LibVector4* zero_origin(LibVector4* vector)
{
    set_vector(vector, 0.0f, 0.0f, 0.0f, 0.0f);
    return vector;
}

/**
 * @brief Test the first pad's buttons, with auto-repeat.
 * @param mask Buttons to test.
 * @return Nonzero when one of them was pressed or repeats.
 */
static inline u32 repeated_buttons(u32 mask)
{
    return g_field_context_ref->context->input->repeated[0] & mask;
}

/**
 * @brief Read one of the script's variables.
 * @param values Runtime values.
 * @param index Variable index.
 * @return Its value.
 */
static inline s32 script_variable(FieldRuntimeValues* values, s32 index)
{
    return values->variables[index];
}

/**
 * @brief Read one of the script's packed flags.
 * @param values Runtime values.
 * @param index Flag index.
 * @return One when the flag is set, otherwise zero.
 */
static inline u8 read_packed_flag(FieldRuntimeValues* values, s32 index)
{
    if (values->flags[index / 8] & (1 << (index % 8)))
    {
        return 1;
    }

    return 0;
}

/**
 * @brief Test one of the script's packed flags.
 * @param values Runtime values.
 * @param index Flag index.
 * @return One when the flag is set, otherwise zero.
 */
static inline u8 packed_flag(FieldRuntimeValues* values, s32 index)
{
    return read_packed_flag(values, index);
}

/**
 * @brief Set a number the texts can show.
 * @param runtime Field runtime.
 * @param index Argument index.
 * @param value Number to show.
 */
static inline void set_message_argument(FieldRuntime* runtime, s32 index, s32 value)
{
    runtime->message_arguments[index] = value;
}

/**
 * @brief Set one of the script's packed flags.
 * @param values Runtime values.
 * @param index Flag index.
 * @param value One to set the flag, zero to clear it.
 */
static inline void set_packed_flag(FieldRuntimeValues* values, s32 index, u8 value)
{
    values->flags[index / 8] = (values->flags[index / 8] & ~(1 << (index % 8))) | (value << (index % 8));
}

/**
 * @brief Read whether the settings' sealed record says the game was cleared, when the record passes its checksum.
 * @param settings System settings.
 * @return Whether the game was cleared; zero when the checksum fails.
 */
static inline u8 read_game_cleared(LibSystemSettings* settings)
{
    if (settings->sealed_record.checksum != lib_compute_checksum(settings->sealed_record.key * LIB_RECORD_CHECKSUM_KEY_FACTOR, &settings->sealed_record,
                                                                 (u8*)&settings->sealed_record.checksum - (u8*)&settings->sealed_record))
    {
        return 0;
    }

    return (settings->sealed_record.game_cleared ^ LIB_RECORD_XOR_BYTE) != 0;
}

/**
 * @brief Test whether the settings say the game was cleared.
 * @param settings System settings.
 * @return One when it was cleared, otherwise zero.
 */
static inline u8 settings_game_cleared(LibSystemSettings* settings)
{
    return read_game_cleared(settings);
}

/**
 * @brief Store whether the game was cleared in the settings' sealed record, when it passes its checksum.
 * @param settings System settings.
 * @param cleared Whether the game was cleared.
 */
static inline void set_settings_game_cleared(LibSystemSettings* settings, u8 cleared)
{
    if (settings->sealed_record.checksum == lib_compute_checksum(settings->sealed_record.key * LIB_RECORD_CHECKSUM_KEY_FACTOR, &settings->sealed_record,
                                                                 (u8*)&settings->sealed_record.checksum - (u8*)&settings->sealed_record))
    {
        settings->sealed_record.game_cleared = cleared ^ LIB_RECORD_XOR_BYTE;
        settings->sealed_record.key = resident_next_random_word();
        settings->sealed_record.checksum = lib_compute_checksum(settings->sealed_record.key * LIB_RECORD_CHECKSUM_KEY_FACTOR, &settings->sealed_record,
                                                                (u8*)&settings->sealed_record.checksum - (u8*)&settings->sealed_record);
    }
}

/**
 * @brief Read the Fol amount when the settings pass their checksum.
 * @param settings System settings.
 * @return Fol, or zero when the checksum fails.
 */
static inline s32 settings_fol(LibSystemSettings* settings)
{
    if (settings->checksum != lib_compute_checksum(settings->key, &settings->checksum_start, (u8*)&settings->checksum - &settings->checksum_start))
    {
        return 0;
    }

    return settings->encoded_fol ^ LIB_RECORD_XOR_WORD;
}

/**
 * @brief Read the difficulty when the settings pass their checksum.
 * @param settings System settings.
 * @return Difficulty, or zero when the checksum fails.
 */
static inline u8 settings_difficulty(LibSystemSettings* settings)
{
    if (settings->checksum != lib_compute_checksum(settings->key, &settings->checksum_start, (u8*)&settings->checksum - &settings->checksum_start))
    {
        return 0;
    }

    return settings->difficulty;
}

/**
 * @brief Store the difficulty and reseal the settings, when they pass their checksum.
 * @param settings System settings.
 * @param difficulty Difficulty.
 */
static inline void set_settings_difficulty(LibSystemSettings* settings, u8 difficulty)
{
    if (settings->checksum == lib_compute_checksum(settings->key, &settings->checksum_start, (u8*)&settings->checksum - &settings->checksum_start))
    {
        settings->difficulty = difficulty;
        settings->key = resident_next_random_word();
        settings->checksum = lib_compute_checksum(settings->key, &settings->checksum_start, (u8*)&settings->checksum - &settings->checksum_start);
    }
}

/** Sound the debug settings screen plays to audition a sound number. */
class FieldDebugSound : public FieldSound
{
    public:
        FieldDebugSound()
        {
        }

        virtual ~FieldDebugSound();

        /** @brief Start the sound once, then stop it when asked and release it when it has ended. */
        virtual void update();
};

/**
 * @brief Mark the owner's resource as read.
 * @param arg Unused.
 */
void FieldDebugResourceReader::on_notify(void* arg)
{
    owner->is_read = 1;
}

/** @brief Release the view, the buffers and the resource slot. */
FieldDebugResourceTask::~FieldDebugResourceTask()
{
    if (view)
    {
        lib_object_detach_owner(view);
        view->release();
        view = 0;
    }

    delete decoded;
    decoded = 0;
    delete compressed;
    compressed = 0;

    if (resource_slot != -1)
    {
        lib_release_resource_slot(g_field_runtime, resource_slot);
    }
}

/** @brief Read, decode and show the resource, one step at a time. */
void FieldDebugResourceTask::update()
{
    if (finished)
    {
        return;
    }

    if (!started)
    {
        started = 1;
        compressed = static_cast<u8*>(lib_memalign(0x80, resident_get_resource_size(g_resource_archive, FIELD_DEBUG_RESOURCE)));

        if (!compressed)
        {
            finished = 1;
            return;
        }

        resident_queue_resource_request(g_resource_queue, FIELD_DEBUG_RESOURCE, compressed, FIELD_RESOURCE_READ_TAG, FIELD_RESOURCE_PRIORITY, &reader,
                                        resident_get_resource_size(g_resource_archive, FIELD_DEBUG_RESOURCE), 0, RESIDENT_REQUEST_READ);
        return;
    }

    if (is_read && !decoding)
    {
        decoding = 1;
        decoded = resident_allocate_decode_buffer(g_resident_resource_decoder, reinterpret_cast<ResidentResourceHeader*>(compressed), 0, 1);

        if (!decoded)
        {
            delete compressed;
            compressed = 0;
            finished = 1;
            return;
        }

        if (!resident_decode_resource_block(g_resident_resource_decoder, reinterpret_cast<ResidentResourceHeader*>(compressed), align_128(decoded), 0))
        {
            delete compressed;
            compressed = 0;
            delete decoded;
            decoded = 0;
            finished = 1;
            return;
        }

        delete compressed;
        compressed = 0;
        resource_slot = func_00460B50(g_field_runtime, align_128(decoded));
        view = new (932, g_debug_setting_cpp_name) FieldDebugResourceView;
        item_debugger_set_text_source(view, resource_slot);
        view->start();
        g_update_list->append_node(view, -1);
    }

    if (view && view->is_done())
    {
        finished = 1;
    }
}

/**
 * @brief Mark the owner's font as read.
 * @param arg Unused.
 */
void FieldDebugSettingReader::on_notify(void* arg)
{
    owner->font_ready = 1;
}

/**
 * @brief Find a character's equipment record, first in the party, then among the characters out of it.
 * @param character Character ID.
 * @return The record, or null.
 */
LibCharacterEquipment* FieldDebugSetting::find_equipment(s8 character)
{
    ResidentEntryTable* table = resident_get_entry_table(resident_get_system());
    LibCharacterRecord* records = reinterpret_cast<LibCharacterRecord*>(resident_find_entry(table, RESIDENT_ENTRY_CHARACTER_RECORDS));
    LibCharacterEquipment* equipment = reinterpret_cast<LibCharacterEquipment*>(resident_find_entry(table, RESIDENT_ENTRY_CHARACTER_EQUIPMENT));

    for (s32 i = 0; i < LIB_CHARACTER_RECORD_COUNT; i++)
    {
        if (records[i].stat_limit_type == 0 && records[i].character_id == character)
        {
            return &equipment[i];
        }
    }

    FieldRuntimeValues* values = reinterpret_cast<FieldRuntimeValues*>(resident_find_entry(table, RESIDENT_ENTRY_RUNTIME_VALUES));
    records = values->reserve_records;
    equipment = values->reserve_equipment;

    for (s32 i = 0; i < FIELD_RESERVE_CHARACTER_COUNT; i++)
    {
        if (records[i].character_id == character && records[i].stat_limit_type == 0)
        {
            return &equipment[i];
        }
    }

    return 0;
}

/**
 * @brief Find a character's record, first in the party, then among the characters out of it.
 * @param character Character ID.
 * @return The record, or null.
 */
LibCharacterRecord* FieldDebugSetting::find_character(s8 character)
{
    ResidentEntryTable* table = resident_get_entry_table(resident_get_system());
    LibCharacterRecord* records = reinterpret_cast<LibCharacterRecord*>(resident_find_entry(table, RESIDENT_ENTRY_CHARACTER_RECORDS));

    for (s32 i = 0; i < LIB_CHARACTER_RECORD_COUNT; i++)
    {
        if (records[i].stat_limit_type == 0 && records[i].character_id == character)
        {
            return &records[i];
        }
    }

    records = reinterpret_cast<FieldRuntimeValues*>(resident_find_entry(table, RESIDENT_ENTRY_RUNTIME_VALUES))->reserve_records;

    for (s32 i = 0; i < FIELD_RESERVE_CHARACTER_COUNT; i++)
    {
        if (records[i].character_id == character && records[i].stat_limit_type == 0)
        {
            return &records[i];
        }
    }

    return 0;
}

/**
 * @brief Create the text widget of a row and attach it.
 * @param row Row index.
 * @param x Horizontal position.
 * @param y Vertical position.
 * @param text Key of the text to show.
 * @param color Text colour.
 * @param scale Text scale.
 * @return The widget, or null when it can't be created.
 */
LibTextWidget* FieldDebugSetting::create_row(u8 row, float x, float y, s32 text, u32 color, float scale)
{
    rows[row] = new (833, g_debug_setting_cpp_name) LibTextWidget;
    LibTextWidget** widget = &rows[row];

    if (!*widget)
    {
        debug_report_error(835, g_debug_setting_cpp_name, 0xA0B7, 0, 0, 0, 0);
        return 0;
    }

    if (!lib_text_init_resource_rectangle(*widget, x, y, 544.0f, 48.0f, font_slot, text, 0))
    {
        return 0;
    }

    (*widget)->set_tint(color);
    (*widget)->set_scale(scale);
    lib_container_attach_widget(this, *widget);
    return *widget;
}

/** @brief Start the battle picked on the screen. */
void FieldDebugSetting::start_battle()
{
    s32 area = battle_area;

    if (area < 0)
    {
        area = g_field_context_ref->context->battle_area;
    }

    LibVector4 origin;
    FieldBattleStart* start = new (816, g_debug_setting_cpp_name) FieldBattleStart(zero_origin(&origin), battle, formation, area, 0);

    if (start)
    {
        g_update_list->append_node(start, -1);
        closing = 1;
    }
}

/**
 * @brief Step a value with the direction keys: left and right by one, up and down by ten, wrapping around.
 * @param value Value to step.
 * @param count One past the highest value.
 * @param low Lowest value.
 * @return The new value.
 */
s32 FieldDebugSetting::step_value(s32 value, s32 count, s32 low)
{
    u32 buttons = g_field_context_ref->context->input->repeated[0];

    if (buttons & 0x80)
    {
        value--;

        if (value < low)
        {
            value = count - 1;
        }
    }

    if (buttons & 0x20)
    {
        value++;

        if (value >= count)
        {
            value = low;
        }
    }

    if (buttons & 0x400)
    {
        value -= 10;

        if (value < low)
        {
            value = count - 1;
        }
    }

    if (buttons & 0x800)
    {
        value += 10;

        if (value >= count)
        {
            value = low;
        }
    }

    return value;
}

/**
 * @brief Allocate the sound that plays a debug track.
 * @return The sound, or null when it can't be allocated.
 */
static inline FieldDebugSound* create_debug_sound()
{
    return new (327, g_debug_setting_cpp_name) FieldDebugSound;
}

/** @brief Play the picked track as a sound in the field's sound list. */
inline void FieldDebugSetting::play_track()
{
    FieldDebugSound* voice = create_debug_sound();

    if (voice)
    {
        setup_sound(voice, FIELD_DEBUG_SOUND_ID, music + 0x1E0, 0x7F, 0x40, 0, 0);
        g_field_context_ref->context->sounds->append_node(voice, -1);
        sound = voice;
    }
}

/** @brief Play the picked music or track in place of the one playing. */
inline void FieldDebugSetting::play_music()
{
    if (sound)
    {
        sound->stop_or_suspend();
        sound = 0;
    }

    if (music < 0x4F)
    {
        if (switch_music_track(g_field_context_ref->context->sounds, music + 1, 0, 0))
        {
            music_changed = 1;
        }
    }
    else
    {
        play_track();

        if (music_changed)
        {
            music_changed = 0;
            switch_music_track(g_field_context_ref->context->sounds, -1, 0, 0);
        }
    }
}

/** @brief Handle the keys and rewrite the rows. */
void FieldDebugSetting::update()
{
    if (closing)
    {
        if (!font_data || font_ready)
        {
            destroy();
            g_field_context_ref->context->debug_state->setting = 0;
        }
    }
    else
    {
        FieldRuntimeValues* values = reinterpret_cast<FieldRuntimeValues*>(resident_find_entry(resident_get_entry_table(resident_get_system()), RESIDENT_ENTRY_RUNTIME_VALUES));
        LibSystemSettings* settings = reinterpret_cast<LibSystemSettings*>(resident_find_entry(resident_get_entry_table(resident_get_system()), RESIDENT_ENTRY_SYSTEM_SETTINGS));

        if (!font_ready || !font_data)
        {
            return;
        }

        if (font_ready && !rows_created)
        {
            rows_created = 1;
            void* heap = resident_exchange_allocation_heap(0);
            font_slot = func_004609B0(g_field_runtime, align_128(font_data));
            set_message_argument(g_field_runtime, 0, map);
            set_message_argument(g_field_runtime, 1, flag);
            set_message_argument(g_field_runtime, 2, sound_number);
            set_message_argument(g_field_runtime, 3, battle);
            set_message_argument(g_field_runtime, 4, battle_area);
            set_message_argument(g_field_runtime, 5, music + 1);
            set_message_argument(g_field_runtime, 6, formation);
            set_message_argument(g_field_runtime, 7, fol);
            set_message_argument(g_field_runtime, 8, 0);
            set_message_argument(g_field_runtime, 9, 0);
            LibCharacterRecord* record = find_character(1);
            LibCharacterEquipment* equipment = find_equipment(1);
            set_message_argument(g_field_runtime, 10, character_level(record));
            set_message_argument(g_field_runtime, 11, equipment_sp(equipment));
            sp = equipment_sp(equipment);
            s32 kind;
            s32 value;
            s32 mastery;
            s32 remainder;
            s32 learned = lib_resolve_detail_entry(equipment, 1, 0, &kind, &value, &mastery, &remainder);
            set_message_argument(g_field_runtime, 12, mastery);
            create_row(4, 16.0f, 16.0f, DEBUG_TEXT_CURSOR, DEBUG_TEXT_WHITE, 1.0f);
            create_row(0, 48.0f, 16.0f, DEBUG_TEXT_MAP, DEBUG_TEXT_WHITE, 1.0f);
            create_row(1, 240.0f, 16.0f, map + 1, DEBUG_TEXT_WHITE, 0.75f);
            create_row(2, 48.0f, 44.0f, DEBUG_TEXT_FLAG, DEBUG_TEXT_WHITE, 1.0f);
            create_row(3, 288.0f, 44.0f, packed_flag(values, flag) ? DEBUG_TEXT_ON : DEBUG_TEXT_OFF, DEBUG_TEXT_WHITE, 1.0f);
            create_row(5, 48.0f, 72.0f, DEBUG_TEXT_SOUND, DEBUG_TEXT_WHITE, 1.0f);
            create_row(8, 48.0f, 100.0f, DEBUG_TEXT_MUSIC, DEBUG_TEXT_WHITE, 1.0f);
            create_row(6, 48.0f, 128.0f, DEBUG_TEXT_BATTLE, DEBUG_TEXT_WHITE, 1.0f);
            create_row(7, 48.0f, 156.0f, DEBUG_TEXT_BATTLE_AREA, DEBUG_TEXT_WHITE, 1.0f);
            create_row(9, 48.0f, 184.0f, DEBUG_TEXT_CHEATS, DEBUG_TEXT_WHITE, 1.0f);
            create_row(10, 48.0f, 212.0f, DEBUG_TEXT_FOL, DEBUG_TEXT_WHITE, 1.0f);
            create_row(11, 48.0f, 240.0f, script_variable(values, 24) + DEBUG_TEXT_VARIABLE, DEBUG_TEXT_WHITE, 1.0f);
            create_row(12, 48.0f, 268.0f, DEBUG_TEXT_RELATIONSHIP, DEBUG_TEXT_WHITE, 1.0f);
            create_row(13, 144.0f, 268.0f, DEBUG_TEXT_CHARACTERS + 1, DEBUG_TEXT_WHITE, 1.0f);
            create_row(14, 272.0f, 268.0f, DEBUG_TEXT_RELATIONSHIP_TO, DEBUG_TEXT_WHITE, 1.0f);
            create_row(15, 304.0f, 268.0f, DEBUG_TEXT_CHARACTERS + 1, DEBUG_TEXT_WHITE, 1.0f);
            create_row(16, 432.0f, 268.0f, DEBUG_TEXT_RELATIONSHIP_VALUE, DEBUG_TEXT_WHITE, 1.0f);
            create_row(17, 48.0f, 296.0f, DEBUG_TEXT_LEVEL_UP, DEBUG_TEXT_WHITE, 1.0f);
            create_row(18, 144.0f, 296.0f, DEBUG_TEXT_CHARACTERS + 1, DEBUG_TEXT_WHITE, 1.0f);
            create_row(19, 272.0f, 296.0f, DEBUG_TEXT_LEVEL_VALUE, DEBUG_TEXT_WHITE, 1.0f);
            create_row(20, 48.0f, 324.0f, DEBUG_TEXT_SP, DEBUG_TEXT_WHITE, 1.0f);
            create_row(21, 144.0f, 324.0f, DEBUG_TEXT_CHARACTERS + 1, DEBUG_TEXT_WHITE, 1.0f);
            create_row(22, 272.0f, 324.0f, DEBUG_TEXT_SP_VALUE, DEBUG_TEXT_WHITE, 1.0f);
            create_row(23, 48.0f, 352.0f, DEBUG_TEXT_SKILL, DEBUG_TEXT_WHITE, 1.0f);
            create_row(24, 144.0f, 352.0f, DEBUG_TEXT_CHARACTERS + 1, DEBUG_TEXT_WHITE, 0.75f);
            lib_numeric_widget_init_rectangle(&numbers[0], 0, 0, 0, 240.0f, 352.0f, 0.0f, 0.0f);
            numbers[0].set_horizontal_align(0);
            lib_container_attach_widget(this, &numbers[0]);
            create_row(25, 268.0f, 352.0f, kind <= 0 ? DEBUG_TEXT_NO_SKILL : kind + DEBUG_TEXT_SKILL_NAMES, learned == 0 ? DEBUG_TEXT_GRAY : DEBUG_TEXT_WHITE,
                       0.75f);
            create_row(26, 512.0f, 352.0f, DEBUG_TEXT_SKILL_VALUE, DEBUG_TEXT_WHITE, 1.0f);
            create_row(27, 48.0f, 380.0f, DEBUG_TEXT_DIFFICULTY, DEBUG_TEXT_WHITE, 1.0f);
            create_row(28, 144.0f, 380.0f, difficulty + DEBUG_TEXT_DIFFICULTIES, DEBUG_TEXT_WHITE, 1.0f);
            resident_exchange_allocation_heap(heap);
        }

        if (frame && frame->in_transition_state(LIB_PANEL_IDLE))
        {
            s16 previous_line = line;

            if (repeated_buttons(0x10))
            {
                line--;

                if (line < 0)
                {
                    line = DEBUG_SETTING_LINE_COUNT - 1;
                }
            }

            if (repeated_buttons(0x40))
            {
                line++;

                if (line >= DEBUG_SETTING_LINE_COUNT)
                {
                    line = 0;
                }
            }

            if (line != previous_line)
            {
                release_row(4);
                create_row(4, 16.0f, line * 28 + 16, DEBUG_TEXT_CURSOR, DEBUG_TEXT_WHITE, 1.0f);
            }

            switch (line)
            {
            case DEBUG_SETTING_MAP:
                if (pressed_buttons(0x3000))
                {
                    FieldMapChange* change = new FieldMapChange;

                    if (!change)
                    {
                        debug_report_error(237, g_debug_setting_cpp_name, 0xA0B6, 0, 0, 0, 0);
                        break;
                    }

                    change->start_map_change(map, &FieldVec4B(0.0f, 0.0f, 0.0f, 1.0f), -1.0f, 0.0f, 0x4000, 0, 0);
                    field_set_update_callback(g_field_context_ref->context, change);
                    g_field_context_ref->context->debug_state->options_locked = 0;
                    closing = 1;
                }
                else
                {
                    s16 previous = map;
                    map = step_value(previous, map_count, 0);

                    if (map != previous)
                    {
                        set_message_argument(g_field_runtime, 0, map);
                        release_row(0);
                        create_row(0, 48.0f, 16.0f, DEBUG_TEXT_MAP, DEBUG_TEXT_WHITE, 1.0f);
                        release_row(1);
                        create_row(1, 240.0f, 16.0f, map + 1, DEBUG_TEXT_WHITE, 0.75f);
                    }
                }

                break;
            case DEBUG_SETTING_FLAG:
            {
                FieldRuntimeValues* values = reinterpret_cast<FieldRuntimeValues*>(resident_find_entry(resident_get_entry_table(resident_get_system()), RESIDENT_ENTRY_RUNTIME_VALUES));
                bool changed = false;

                if (pressed_buttons(0x3000))
                {
                    if (flag >= 0)
                    {
                        set_packed_flag(values, flag, !packed_flag(values, flag));
                    }
                    else
                    {
                        set_settings_game_cleared(settings, !settings_game_cleared(settings));
                    }

                    changed = true;
                }

                s16 previous = flag;
                flag = step_value(previous, DEBUG_FLAG_COUNT, -1);

                if (flag != previous)
                {
                    set_message_argument(g_field_runtime, 1, flag);
                    release_row(2);
                    create_row(2, 48.0f, 44.0f, DEBUG_TEXT_FLAG, DEBUG_TEXT_WHITE, 1.0f);
                    changed = true;
                }

                if (changed)
                {
                    release_row(3);
                    s32 text;

                    if (flag >= 0)
                    {
                        text = packed_flag(values, flag) ? DEBUG_TEXT_ON : DEBUG_TEXT_OFF;
                    }
                    else
                    {
                        text = settings_game_cleared(g_field_context_ref->settings_record) ? DEBUG_TEXT_ON : DEBUG_TEXT_OFF;
                    }

                    create_row(3, 288.0f, 44.0f, text, DEBUG_TEXT_WHITE, 1.0f);
                }

                break;
            }
            case DEBUG_SETTING_SOUND:
            {
                if (pressed_buttons(0x3000))
                {
                    if (sound_handle != -1)
                    {
                        resident_sound_stop(g_sound, sound_handle, 0);
                    }

                    sound_handle = resident_sound_play(g_sound, sound_number, 0, 0, 0x7F, 0x40, 0);
                }

                s16 previous = sound_number;
                sound_number = step_value(previous, DEBUG_SOUND_COUNT, 0);

                if (sound_number != previous)
                {
                    set_message_argument(g_field_runtime, 2, sound_number);
                    release_row(5);
                    create_row(5, 48.0f, 72.0f, DEBUG_TEXT_SOUND, DEBUG_TEXT_WHITE, 1.0f);
                }

                break;
            }
            case DEBUG_SETTING_MUSIC:
            {
                if (pressed_buttons(0x3000))
                {
                    play_music();
                }

                s16 previous = music;
                music = step_value(previous, 0x58, 0);

                if (music != previous)
                {
                    set_message_argument(g_field_runtime, 5, music + 1);
                    release_row(8);
                    create_row(8, 48.0f, 100.0f, DEBUG_TEXT_MUSIC, DEBUG_TEXT_WHITE, 1.0f);
                }

                break;
            }
            case DEBUG_SETTING_BATTLE:
                if (pressed_buttons(0x3000))
                {
                    start_battle();
                }
                else
                {
                    s16 previous = battle;
                    battle = step_value(previous, 0x14B, 0);
                    s16 previous_formation = formation;

                    if (repeated_buttons(0x100))
                    {
                        formation--;

                        if (formation < 0)
                        {
                            formation = 9;
                        }
                    }

                    if (repeated_buttons(0x200))
                    {
                        formation++;

                        if (formation >= 10)
                        {
                            formation = 0;
                        }
                    }

                    if (battle != previous || formation != previous_formation)
                    {
                        set_message_argument(g_field_runtime, 3, battle);
                        set_message_argument(g_field_runtime, 6, formation);
                        release_row(6);
                        create_row(6, 48.0f, 128.0f, DEBUG_TEXT_BATTLE, DEBUG_TEXT_WHITE, 1.0f);
                    }
                }

                break;
            case DEBUG_SETTING_BATTLE_AREA:
                if (pressed_buttons(0x3000))
                {
                    start_battle();
                }
                else
                {
                    s16 previous = battle_area;
                    battle_area = step_value(previous, 0x37, -1);

                    if (battle_area != previous)
                    {
                        set_message_argument(g_field_runtime, 4, battle_area);
                        release_row(7);
                        create_row(7, 48.0f, 156.0f, DEBUG_TEXT_BATTLE_AREA, DEBUG_TEXT_WHITE, 1.0f);
                    }
                }

                break;
            case DEBUG_SETTING_CHEAT:
                if (pressed_buttons(0x3000))
                {
                    resident_sound_play(g_sound, DEBUG_SOUND_CONFIRM, 0, 0, 0x7F, 0x40, 0);

                    if (cheat < DEBUG_CHEAT_ITEMS)
                    {
                        ResidentEntryTable* table = resident_get_entry_table(resident_get_system());
                        LibCharacterRecord* record = reinterpret_cast<LibCharacterRecord*>(resident_find_entry(table, RESIDENT_ENTRY_CHARACTER_RECORDS));
                        LibCharacterEquipment* equipment = reinterpret_cast<LibCharacterEquipment*>(resident_find_entry(table, RESIDENT_ENTRY_CHARACTER_EQUIPMENT));

                        for (s32 i = 0; i < LIB_CHARACTER_RECORD_COUNT; i++, record++, equipment++)
                        {
                            if (record->stat_limit_type == 0 && record->character_id != 0)
                            {
                                switch (cheat)
                                {
                                case DEBUG_CHEAT_CHARACTERS:
                                    replace_character_flags(record, 0);
                                    cheat_base_level(record, 255);
                                    cheat_level(record, 255);
                                    set_character_experience(record, 999999999);
                                    cheat_max_hp(record, 99999);
                                    cheat_base_hp(record, 99999);
                                    cheat_hp(record, 99999);
                                    cheat_max_mp(record, 99999);
                                    cheat_base_mp(record, 99999);
                                    cheat_mp(record, 99999);
                                    cheat_max_fury(record, 100.0f);
                                    record->unk28 = 16.0f * clamp_fury(100.0f);
                                    set_character_fury(record, 100.0f);
                                    cheat_effective_attack(record, 9999);
                                    cheat_base_attack(record, 9999);
                                    cheat_attack(record, 9999);
                                    cheat_effective_defense(record, 9999);
                                    cheat_base_defense(record, 9999);
                                    cheat_defense(record, 9999);
                                    cheat_effective_agility(record, 9999);
                                    cheat_base_agility(record, 9999);
                                    cheat_agility(record, 9999);
                                    cheat_effective_hit(record, 9999);
                                    cheat_base_hit(record, 9999);
                                    cheat_hit(record, 9999);
                                    cheat_effective_intelligence(record, 9999);
                                    cheat_base_intelligence(record, 9999);
                                    cheat_intelligence(record, 9999);
                                    cheat_effective_critical_rate(record, 255);
                                    cheat_base_critical_rate(record, 255);
                                    cheat_critical_rate(record, 255);
                                    cheat_effective_luck(equipment, 255);
                                    cheat_base_luck(equipment, 255);
                                    cheat_luck(equipment, 255);
                                    cheat_effective_stamina(equipment, 9999);
                                    cheat_base_stamina(equipment, 9999);
                                    cheat_stamina(equipment, 9999);
                                    cheat_sp(equipment, 999);
                                    cheat_tactical_state(equipment, 0, 1);
                                    cheat_tactical_state(equipment, 1, 1);
                                    cheat_tactical_state(equipment, 2, 1);
                                    cheat_tactical_state(equipment, 3, 1);
                                    cheat_tactical_state(equipment, 4, 6);
                                    cheat_tactical_state(equipment, 5, 1);
                                    cheat_tactical_state(equipment, 6, 1);
                                    cheat_tactical_state(equipment, 7, 1);
                                    cheat_cp(equipment, 15);
                                    equipment->encoded_anti_attack_aura_mask = 0x3F ^ 0x77;
                                    break;
                                case 1:
                                    break;
                                case 2:
                                    break;
                                }
                            }
                        }
                    }
                    else
                    {
                        switch (cheat)
                        {
                        case DEBUG_CHEAT_ITEMS:
                            for (s32 i = 1; i <= 0x2EE; i++)
                            {
                                g_game_state->create_item(i, 0, 0, 0, 0);
                            }

                            break;
                        case DEBUG_CHEAT_FLAGS:
                            for (s32 i = DEBUG_FIRST_CHEAT_FLAG; i < DEBUG_END_CHEAT_FLAG; i++)
                            {
                                set_packed_flag(values, i, 1);
                            }

                            break;
                        }
                    }

                    return;
                }
                else
                {
                    s8 previous = cheat;
                    cheat = step_value(cheat, DEBUG_CHEAT_COUNT, 0);

                    if (cheat != previous)
                    {
                        release_row(9);
                        create_row(9, 48.0f, 184.0f, cheat + DEBUG_TEXT_CHEATS, DEBUG_TEXT_WHITE, 1.0f);
                    }
                }

                break;
            case DEBUG_SETTING_FOL:
            {
                s32 previous = fol;

                if (repeated_buttons(0x80))
                {
                    fol -= 10;
                }

                if (repeated_buttons(0x20))
                {
                    fol += 10;
                }

                if (repeated_buttons(0x400))
                {
                    fol -= 1000;
                }

                if (repeated_buttons(0x800))
                {
                    fol += 1000;
                }

                if (repeated_buttons(0x100))
                {
                    fol -= 100000;
                }

                if (repeated_buttons(0x200))
                {
                    fol += 100000;
                }

                if (pressed_buttons(0x3000))
                {
                    LibSystemSettings* settings = reinterpret_cast<LibSystemSettings*>(resident_find_entry(resident_get_entry_table(resident_get_system()), RESIDENT_ENTRY_SYSTEM_SETTINGS));
                    set_checked_fol(settings, fol + settings_fol(settings));
                    fol = 0;
                }

                if (fol != previous)
                {
                    set_message_argument(g_field_runtime, 7, fol);
                    release_row(10);
                    create_row(10, 48.0f, 212.0f, DEBUG_TEXT_FOL, DEBUG_TEXT_WHITE, 1.0f);
                }

                break;
            }
            case DEBUG_SETTING_VARIABLE:
            {
                s32 value = script_variable(values, 24);

                if (repeated_buttons(0x80))
                {
                    value--;

                    if (value < 0)
                    {
                        value = 4;
                    }
                }

                if (repeated_buttons(0x20))
                {
                    value++;

                    if (value > 4)
                    {
                        value = 0;
                    }
                }

                if (value != script_variable(values, 24))
                {
                    values->variables[24] = value;
                    release_row(11);
                    create_row(11, 48.0f, 240.0f, script_variable(values, 24) + DEBUG_TEXT_VARIABLE, DEBUG_TEXT_WHITE, 1.0f);
                }
            }

            // TODO: the target has no break here, so stepping the variable also steps the relationship below; probably an
            // oversight in the original.
            case DEBUG_SETTING_RELATIONSHIP:
            {
                s8 previous_row = relationship_row;
                s8 previous_column = relationship_column;
                bool changed = false;

                if (repeated_buttons(0x400))
                {
                    relationship_column--;

                    if (relationship_column <= 0)
                    {
                        relationship_column = 10;
                    }
                }

                if (repeated_buttons(0x800))
                {
                    relationship_column++;

                    if (relationship_column > 10)
                    {
                        relationship_column = 1;
                    }
                }

                if (repeated_buttons(0x100))
                {
                    relationship_row--;

                    if (relationship_row <= 0)
                    {
                        relationship_row = 10;
                    }
                }

                if (repeated_buttons(0x200))
                {
                    relationship_row++;

                    if (relationship_row > 10)
                    {
                        relationship_row = 1;
                    }
                }

                if (relationship_column != previous_column)
                {
                    release_row(13);
                    create_row(13, 144.0f, 268.0f, relationship_column + DEBUG_TEXT_CHARACTERS, DEBUG_TEXT_WHITE, 1.0f);
                    changed = true;
                }

                if (relationship_row != previous_row)
                {
                    release_row(15);
                    create_row(15, 304.0f, 268.0f, relationship_row + DEBUG_TEXT_CHARACTERS, DEBUG_TEXT_WHITE, 1.0f);
                    changed = true;
                }

                s16 previous = relationship;

                if (repeated_buttons(0x80))
                {
                    relationship--;
                }

                if (repeated_buttons(0x20))
                {
                    relationship++;
                }

                if (previous != relationship)
                {
                    changed = true;
                }

                if (pressed_buttons(0x3000))
                {
                    if (relationship_column != relationship_row)
                    {
                        resident_sound_play(g_sound, DEBUG_SOUND_CONFIRM, 0, 0, 0x7F, 0x40, 0);
                        lib_set_relationship(settings, relationship_row, relationship_column, relationship);
                        changed = true;
                    }
                    else
                    {
                        resident_sound_play(g_sound, DEBUG_SOUND_REFUSE, 0, 0, 0x7F, 0x40, 0);
                    }
                }

                if (changed)
                {
                    set_message_argument(g_field_runtime, 8, relationship);
                    set_message_argument(g_field_runtime, 9, lib_get_relationship(settings, relationship_row, relationship_column));
                    release_row(16);
                    create_row(16, 432.0f, 268.0f, DEBUG_TEXT_RELATIONSHIP_VALUE, DEBUG_TEXT_WHITE, 1.0f);
                }

                break;
            }
            case DEBUG_SETTING_LEVEL_UP:
            {
                s8 previous = level_character;

                if (repeated_buttons(0x400))
                {
                    level_character--;

                    if (level_character <= 0)
                    {
                        level_character = 8;
                    }
                }

                if (repeated_buttons(0x800))
                {
                    level_character++;

                    if (level_character > 10)
                    {
                        level_character = 1;
                    }
                }

                bool changed = false;

                if (previous != level_character)
                {
                    release_row(18);
                    create_row(18, 144.0f, 296.0f, level_character + DEBUG_TEXT_CHARACTERS, DEBUG_TEXT_WHITE, 1.0f);
                    changed = true;
                }

                LibCharacterRecord* record = find_character(level_character);

                if (pressed_buttons(0x3000))
                {
                    if (record && character_level(record) < 255)
                    {
                        LibCharacterEquipment* equipment = find_equipment(level_character);
                        s32 total = character_experience(record);
                        set_character_experience(record, total + lib_experience_needed(&experience, character_level(record) + 1, record, 0));
                        func_00401E50(&experience, record, equipment);

                        while (func_00400CD0(&experience, record, equipment))
                        {
                        }

                        while (func_00400A60(&experience, record, equipment))
                        {
                        }

                        while (func_00400620(&experience, record, equipment))
                        {
                        }

                        resident_sound_play(g_sound, DEBUG_SOUND_CONFIRM, 0, 0, 0x7F, 0x40, 0);
                        changed = true;
                    }
                    else
                    {
                        resident_sound_play(g_sound, DEBUG_SOUND_REFUSE, 0, 0, 0x7F, 0x40, 0);
                    }
                }

                if (changed)
                {
                    if (record)
                    {
                        set_message_argument(g_field_runtime, 10, character_level(record));
                    }
                    else
                    {
                        set_message_argument(g_field_runtime, 10, 0);
                    }

                    release_row(19);
                    create_row(19, 272.0f, 296.0f, DEBUG_TEXT_LEVEL_VALUE, DEBUG_TEXT_WHITE, 1.0f);
                }

                break;
            }
            case DEBUG_SETTING_SP:
            {
                s8 previous_character = sp_character;
                s16 previous = sp;

                if (repeated_buttons(0x400))
                {
                    sp_character--;

                    if (sp_character <= 0)
                    {
                        sp_character = 8;
                    }
                }

                if (repeated_buttons(0x800))
                {
                    sp_character++;

                    if (sp_character > 10)
                    {
                        sp_character = 1;
                    }
                }

                if (previous_character != sp_character)
                {
                    release_row(21);
                    create_row(21, 144.0f, 324.0f, sp_character + DEBUG_TEXT_CHARACTERS, DEBUG_TEXT_WHITE, 1.0f);
                    LibCharacterEquipment* equipment = find_equipment(sp_character);

                    if (equipment)
                    {
                        sp = equipment_sp(equipment);
                    }
                    else
                    {
                        sp = 0;
                    }
                }

                if (repeated_buttons(0x80))
                {
                    sp--;
                }

                if (repeated_buttons(0x20))
                {
                    sp++;
                }

                if (pressed_buttons(0x3000))
                {
                    LibCharacterEquipment* equipment = find_equipment(sp_character);

                    if (equipment)
                    {
                        cheat_sp(equipment, sp);
                        sp = equipment_sp(equipment);
                        resident_sound_play(g_sound, DEBUG_SOUND_CONFIRM, 0, 0, 0x7F, 0x40, 0);
                    }
                    else
                    {
                        resident_sound_play(g_sound, DEBUG_SOUND_REFUSE, 0, 0, 0x7F, 0x40, 0);
                    }
                }

                if (previous != sp)
                {
                    set_message_argument(g_field_runtime, 11, sp);
                    release_row(22);
                    create_row(22, 272.0f, 324.0f, DEBUG_TEXT_SP_VALUE, DEBUG_TEXT_WHITE, 1.0f);
                }

                break;
            }
            case DEBUG_SETTING_SKILL:
            {
                s8 previous_character = skill_character;
                bool changed = false;
                s8 previous_skill = skill;

                if (repeated_buttons(0x400))
                {
                    skill_character--;

                    if (skill_character <= 0)
                    {
                        skill_character = 8;
                    }
                }

                if (repeated_buttons(0x800))
                {
                    skill_character++;

                    if (skill_character > 8)
                    {
                        skill_character = 1;
                    }
                }

                if (previous_character != skill_character)
                {
                    release_row(24);
                    create_row(24, 144.0f, 352.0f, skill_character + DEBUG_TEXT_CHARACTERS, DEBUG_TEXT_OPAQUE_WHITE, 0.75f);
                    skill = 0;
                    previous_skill = -1;
                    changed = true;
                }

                if (repeated_buttons(0x80))
                {
                    skill--;

                    if (skill < 0)
                    {
                        skill = 0;
                    }
                }

                if (repeated_buttons(0x20))
                {
                    skill++;

                    if (skill >= 42)
                    {
                        skill = 41;
                    }
                }

                LibCharacterEquipment* equipment = find_equipment(skill_character);
                s32 kind = -1;
                s32 value;
                s32 mastery = 0;
                s32 remainder;
                s32 learned = 0;

                if (equipment)
                {
                    learned = lib_resolve_detail_entry(equipment, skill_character, skill, &kind, &value, &mastery, &remainder);
                }

                if (previous_skill != skill)
                {
                    release_row(25);
                    create_row(25, 268.0f, 352.0f, kind <= 0 ? DEBUG_TEXT_NO_SKILL : kind + DEBUG_TEXT_SKILL_NAMES,
                               learned == 0 ? DEBUG_TEXT_GRAY : DEBUG_TEXT_WHITE, 0.75f);
                    numbers[0].numeric_value = skill;
                    numbers[0].needs_redraw = 1;
                    changed = true;
                }

                if (pressed_buttons(0x3000))
                {
                    if (equipment && kind >= 0 && learned)
                    {
                        resident_sound_play(g_sound, DEBUG_SOUND_CONFIRM, 0, 0, 0x7F, 0x40, 0);
                        func_0040A180(equipment, skill_character, kind, remainder, 0);
                        changed = true;
                    }
                    else
                    {
                        resident_sound_play(g_sound, DEBUG_SOUND_REFUSE, 0, 0, 0x7F, 0x40, 0);
                    }
                }

                if (changed)
                {
                    if (equipment)
                    {
                        lib_resolve_detail_entry(equipment, skill_character, skill, &kind, &value, &mastery, &remainder);
                    }
                    else
                    {
                        mastery = 0;
                    }

                    set_message_argument(g_field_runtime, 12, mastery);
                    release_row(26);
                    create_row(26, 512.0f, 352.0f, DEBUG_TEXT_SKILL_VALUE, DEBUG_TEXT_WHITE, 1.0f);
                }

                break;
            }
            case DEBUG_SETTING_DIFFICULTY:
            {
                s8 previous = difficulty;

                if (repeated_buttons(0x80))
                {
                    difficulty--;

                    if (difficulty < 0)
                    {
                        difficulty = 3;
                    }
                }

                if (repeated_buttons(0x20))
                {
                    difficulty++;

                    if (difficulty >= 4)
                    {
                        difficulty = 0;
                    }
                }

                if (previous != difficulty)
                {
                    set_settings_difficulty(settings, difficulty);
                    release_row(28);
                    create_row(28, 144.0f, 380.0f, difficulty + DEBUG_TEXT_DIFFICULTIES, DEBUG_TEXT_WHITE, 1.0f);
                }

                break;
            }
            }
        }
    }
}

/**
 * @brief Checksum a byte array.
 * @param object Unused receiver.
 * @param data Bytes to checksum.
 * @param count Number of bytes.
 * @return Checksum.
 */
u32 checksum_bytes(void* object, const u8* data, s32 count)
{
    u32 checksum = 0x8D3C43F9;
    s32 i;

    for (i = 0; i < count; i++)
    {
        checksum ^= *data++;
        checksum = checksum * 2 + 0x31;
    }

    return checksum;
}

/**
 * @brief Store stamina, limited to zero through 9999 and the effective stamina.
 * @param equipment Character equipment record.
 * @param stamina Stamina to store.
 * @return Stored stamina, or zero for an invalid checksum.
 */
s32 lib_equipment_set_stamina(LibCharacterEquipment* equipment, s32 stamina)
{
    if (equipment->stamina_checksum !=
        (equipment->checksum_salt ^ (equipment->encoded_stamina ^ (equipment->encoded_base_stamina + equipment->encoded_effective_stamina))))
    {
        return 0;
    }

    stamina = limit_value(stamina, 0, 9999);

    if (stamina > (equipment->encoded_effective_stamina ^ 0x7E93))
    {
        stamina = equipment->encoded_effective_stamina ^ 0x7E93;
    }

    equipment->encoded_stamina = stamina ^ 0x7E93;
    equipment->stamina_checksum = stamina_checksum(equipment);
    return stamina;
}

/**
 * @brief Decode stamina after validating its checksum.
 * @param equipment Character equipment record.
 * @return Stamina, or zero for an invalid checksum.
 */
s32 lib_equipment_get_stamina(const LibCharacterEquipment* equipment)
{
    return equipment_stamina(equipment);
}

/**
 * @brief Limit stamina to zero through 9999.
 * @param stamina Stamina to limit.
 * @return Limited stamina.
 */
s32 LibCharacterEquipment::lib_equipment_limit_stamina(s32 stamina) const
{
    return limit_value(stamina, 0, 9999);
}

/**
 * @brief Store luck, limited to zero through 255 and the effective luck.
 * @param equipment Character equipment record.
 * @param luck Luck to store.
 * @return Stored luck, or zero for an invalid checksum.
 */
s32 lib_equipment_set_luck(LibCharacterEquipment* equipment, s32 luck)
{
    if (equipment->luck_checksum != (equipment->checksum_salt ^ (equipment->encoded_luck ^ (equipment->encoded_base_luck + equipment->encoded_effective_luck))))
    {
        return 0;
    }

    luck = limit_value(luck, 0, 255);

    if (luck > (equipment->encoded_effective_luck ^ 0x7E93))
    {
        luck = equipment->encoded_effective_luck ^ 0x7E93;
    }

    equipment->encoded_luck = luck ^ 0x7E93;
    equipment->luck_checksum = luck_checksum(equipment);
    return luck;
}

/**
 * @brief Decode luck after validating its checksum.
 * @param equipment Character equipment record.
 * @return Luck, or zero for an invalid checksum.
 */
s32 lib_equipment_get_luck(const LibCharacterEquipment* equipment)
{
    return equipment_luck(equipment);
}

/**
 * @brief Limit luck to zero through 255.
 * @param luck Luck to limit.
 * @return Limited luck.
 */
s32 LibCharacterEquipment::lib_equipment_limit_luck(s32 luck) const
{
    return limit_value(luck, 0, 255);
}

/**
 * @brief Store the critical rate, limited to zero through 255 and the effective rate.
 * @param record Character record.
 * @param rate Critical rate to store.
 * @return Stored rate, or zero for an invalid checksum.
 */
s32 lib_character_set_critical_rate(LibCharacterRecord* record, s32 rate)
{
    if (record->critical_rate_checksum !=
        (record->checksum_salt ^ (record->encoded_critical_rate ^ (record->encoded_base_critical_rate + record->encoded_effective_critical_rate))))
    {
        return 0;
    }

    rate = limit_value(rate, 0, 255);

    if (rate > (record->encoded_effective_critical_rate ^ 0x7E93))
    {
        rate = record->encoded_effective_critical_rate ^ 0x7E93;
    }

    record->encoded_critical_rate = rate ^ 0x7E93;
    record->critical_rate_checksum = critical_rate_checksum(record);
    return rate;
}

/**
 * @brief Decode the critical rate after validating the critical rate checksum.
 * @param record Character record.
 * @return Decoded value, or zero for an invalid checksum.
 */
s32 lib_character_get_critical_rate(const LibCharacterRecord* record)
{
    if (record->critical_rate_checksum !=
        (record->checksum_salt ^ (record->encoded_critical_rate ^ (record->encoded_base_critical_rate + record->encoded_effective_critical_rate))))
    {
        return 0;
    }

    return record->encoded_critical_rate ^ 0x7E93;
}

/**
 * @brief Limit the critical rate to zero through 255.
 * @param rate Critical rate to limit.
 * @return Limited rate.
 */
s32 LibCharacterRecord::lib_character_limit_critical_rate(s32 rate) const
{
    return limit_value(rate, 0, 255);
}

/**
 * @brief Store intelligence, limited by type to 9999 and to the effective intelligence.
 * @param record Character record.
 * @param intelligence Intelligence to store.
 * @return Stored intelligence, or zero for an invalid checksum.
 */
s32 lib_character_set_intelligence(LibCharacterRecord* record, s32 intelligence)
{
    if (record->hit_checksum != (record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit))))
    {
        return 0;
    }

    intelligence = limit_by_type(record, intelligence, 9999, 9999);

    if (intelligence > (record->encoded_effective_intelligence ^ LIB_CHARACTER_XOR_WORD))
    {
        intelligence = record->encoded_effective_intelligence ^ LIB_CHARACTER_XOR_WORD;
    }

    record->encoded_intelligence = intelligence ^ LIB_CHARACTER_XOR_WORD;
    record->hit_checksum = hit_checksum(record);
    return intelligence;
}

/**
 * @brief Decode intelligence after validating the HIT checksum.
 * @param record Character record.
 * @return Decoded value, or zero for an invalid checksum.
 */
s32 lib_character_get_intelligence(const LibCharacterRecord* record)
{
    if (record->hit_checksum != (record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit))))
    {
        return 0;
    }

    return record->encoded_intelligence ^ LIB_CHARACTER_XOR_WORD;
}

/**
 * @brief Limit intelligence by type to 9999.
 * @param record Character record.
 * @param intelligence Intelligence to limit.
 * @return Limited intelligence.
 */
s32 lib_character_limit_intelligence(const LibCharacterRecord* record, s32 intelligence)
{
    return limit_by_type(record, intelligence, 9999, 9999);
}

/**
 * @brief Store HIT, limited by type to 9999 and to the effective HIT.
 * @param record Character record.
 * @param hit HIT to store.
 * @return Stored HIT, or zero for an invalid checksum.
 */
s32 lib_character_set_hit(LibCharacterRecord* record, s32 hit)
{
    if (record->hit_checksum != (record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit))))
    {
        return 0;
    }

    hit = limit_by_type(record, hit, 9999, 9999);

    if (hit > (record->encoded_effective_hit ^ LIB_CHARACTER_XOR_WORD))
    {
        hit = record->encoded_effective_hit ^ LIB_CHARACTER_XOR_WORD;
    }

    record->encoded_hit = hit ^ LIB_CHARACTER_XOR_WORD;
    record->hit_checksum = hit_checksum(record);
    return hit;
}

/**
 * @brief Decode HIT after validating the HIT checksum.
 * @param record Character record.
 * @return HIT, or zero for an invalid checksum.
 */
s32 decode_hit(const LibCharacterRecord* record)
{
    u32 check = record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit));

    if (record->hit_checksum != check)
    {
        return 0;
    }

    return record->encoded_hit ^ LIB_CHARACTER_XOR_WORD;
}

/**
 * @brief Limit agility by type to 9999.
 * @param record Character record.
 * @param agility Agility to limit.
 * @return Limited agility.
 */
s32 lib_character_limit_hit(const LibCharacterRecord* record, s32 agility)
{
    return limit_by_type(record, agility, 9999, 9999);
}

/**
 * @brief Store the effective agility, limited by type to 9999.
 *
 * It then compares the new value with the effective agility it just stored, so
 * the recursive step never runs.
 * @param record Character record.
 * @param agility Effective agility.
 * @return Stored effective agility, or zero for an invalid checksum.
 */
s32 lib_character_set_effective_agility(LibCharacterRecord* record, s32 agility)
{
    if (record->agility_checksum != (record->checksum_salt ^ (record->encoded_agility ^ (record->encoded_base_agility + record->encoded_effective_agility))))
    {
        return 0;
    }

    agility = limit_by_type(record, agility, 9999, 9999);
    record->encoded_effective_agility = agility ^ LIB_CHARACTER_XOR_WORD;
    record->agility_checksum = agility_checksum(record);

    if (agility < character_effective_agility(record))
    {
        set_effective_agility_again(record, agility);
    }

    return agility;
}

/**
 * @brief Decode the effective agility after validating the agility checksum.
 * @param record Character record.
 * @return Decoded value, or zero for an invalid checksum.
 */
s32 lib_character_get_effective_agility(const LibCharacterRecord* record)
{
    if (record->agility_checksum != (record->checksum_salt ^ (record->encoded_agility ^ (record->encoded_base_agility + record->encoded_effective_agility))))
    {
        return 0;
    }

    return record->encoded_effective_agility ^ LIB_CHARACTER_XOR_WORD;
}

/**
 * @brief Limit HIT by type to 9999.
 * @param record Character record.
 * @param hit HIT to limit.
 * @return Limited HIT.
 */
s32 lib_character_limit_agility(const LibCharacterRecord* record, s32 hit)
{
    return limit_by_type(record, hit, 9999, 9999);
}

/**
 * @brief Store defense, limited by type to 9999 or 99999 and to the effective defense.
 * @param record Character record.
 * @param defense Defense to store.
 * @return Stored defense, or zero for an invalid checksum.
 */
s32 lib_character_set_defense(LibCharacterRecord* record, s32 defense)
{
    if (record->defense_checksum != (record->checksum_salt ^ (record->encoded_defense ^ (record->encoded_base_defense + record->encoded_effective_defense))))
    {
        return 0;
    }

    defense = limit_by_type_above(record, defense, 9999, 9999, 99999, 99999);

    if (defense > (record->encoded_effective_defense ^ LIB_CHARACTER_XOR_WORD))
    {
        defense = record->encoded_effective_defense ^ LIB_CHARACTER_XOR_WORD;
    }

    record->encoded_defense = defense ^ LIB_CHARACTER_XOR_WORD;
    record->defense_checksum = defense_checksum(record);
    return defense;
}

/**
 * @brief Decode defense after validating the defense checksum.
 * @param record Character record.
 * @return Defense, or zero for an invalid checksum.
 */
s32 decode_defense(const LibCharacterRecord* record)
{
    u32 check = record->checksum_salt ^ (record->encoded_defense ^ (record->encoded_base_defense + record->encoded_effective_defense));

    if (record->defense_checksum != check)
    {
        return 0;
    }

    return record->encoded_defense ^ LIB_CHARACTER_XOR_WORD;
}

/**
 * @brief Limit defense by type to 9999 or 99999.
 * @param record Character record.
 * @param defense Defense to limit.
 * @return Limited defense.
 */
s32 lib_character_limit_defense(const LibCharacterRecord* record, s32 defense)
{
    return limit_by_type_above(record, defense, 9999, 9999, 99999, 99999);
}

/**
 * @brief Store attack, limited by type to 9999 or 99999 and to the effective attack.
 * @param record Character record.
 * @param attack Attack to store.
 * @return Stored attack, or zero for an invalid checksum.
 */
s32 lib_character_set_attack(LibCharacterRecord* record, s32 attack)
{
    if (record->attack_checksum != (record->checksum_salt ^ (record->encoded_attack ^ (record->encoded_base_attack + record->encoded_effective_attack))))
    {
        return 0;
    }

    attack = limit_by_type(record, attack, 9999, 99999);

    if (attack > (record->encoded_effective_attack ^ LIB_CHARACTER_XOR_WORD))
    {
        attack = record->encoded_effective_attack ^ LIB_CHARACTER_XOR_WORD;
    }

    record->encoded_attack = attack ^ LIB_CHARACTER_XOR_WORD;
    record->attack_checksum = attack_checksum(record);
    return attack;
}

/**
 * @brief Decode attack after validating the attack checksum.
 * @param record Character record.
 * @return Attack, or zero for an invalid checksum.
 */
s32 decode_attack(const LibCharacterRecord* record)
{
    u32 check = record->checksum_salt ^ (record->encoded_attack ^ (record->encoded_base_attack + record->encoded_effective_attack));

    if (record->attack_checksum != check)
    {
        return 0;
    }

    return record->encoded_attack ^ LIB_CHARACTER_XOR_WORD;
}

/**
 * @brief Limit attack by type to 9999 or 99999.
 * @param record Character record.
 * @param attack Attack to limit.
 * @return Limited attack.
 */
s32 lib_character_limit_attack(const LibCharacterRecord* record, s32 attack)
{
    return limit_by_type(record, attack, 9999, 99999);
}

/**
 * @brief Store fury, limited to zero through the maximum.
 * @param fury Displayed fury.
 * @return Stored fury.
 */
float LibCharacterRecord::lib_character_set_fury(float fury)
{
    return set_character_fury(this, fury);
}

/**
 * @brief Decode the displayed fury.
 * @param record Character record.
 * @return Fury.
 */
float lib_character_get_fury(const LibCharacterRecord* record)
{
    return character_fury(record);
}

/**
 * @brief Limit fury to zero through one hundred.
 * @param fury Displayed fury.
 * @return Limited fury.
 */
float LibCharacterRecord::func_00406AB0(float value)
{
    return clamp_fury(value);
}

/**
 * @brief Store MP, limited by type and to the maximum MP, and update the down flag.
 *
 * Flag bit 0 is set when MP or HP is zero and cleared once both are above it.
 * @param record Character record.
 * @param mp MP to store.
 * @return Stored MP, or zero for an invalid checksum.
 */
s32 lib_character_set_mp(LibCharacterRecord* record, s32 mp)
{
    if (record->mp_checksum != (record->checksum_salt ^ (record->encoded_mp ^ (record->encoded_base_mp + record->encoded_max_mp))))
    {
        add_character_flags(record, 1);
        return 0;
    }

    mp = limit_by_type(record, mp, 99999, 99999999);

    if (mp > decoded_max_mp(record))
    {
        mp = decoded_max_mp(record);
    }

    if (mp == 0)
    {
        add_character_flags(record, 1);
    }

    if (mp != 0 && (record->encoded_hp ^ LIB_CHARACTER_XOR_WORD) != 0)
    {
        remove_character_flags(record, 1);
    }

    record->encoded_mp = mp ^ LIB_CHARACTER_XOR_WORD;
    record->mp_checksum = record->checksum_salt ^ (record->encoded_mp ^ (record->encoded_base_mp + record->encoded_max_mp));
    return mp;
}

/**
 * @brief Decode current MP, flagging the record when its checksum fails.
 * @param record Character record.
 * @return Current MP, or zero for an invalid checksum.
 */
u32 lib_character_get_mp(LibCharacterRecord* record)
{
    u32 first = record->encoded_base_mp;
    u32 salt = record->encoded_max_mp;
    u32 key = character_checksum_salt(record);
    u32 encoded = record->encoded_mp;
    u32 checksum = record->mp_checksum;

    if (checksum != ((first + salt) ^ encoded ^ key))
    {
        u32 flags = record->encoded_flags;
        s32 flag_salt = record->encoded_experience;

        if (record->flags_experience_checksum == ((flags + key) ^ flag_salt ^ key))
        {
            record->encoded_flags = ((flags ^ LIB_CHARACTER_XOR_WORD) | 1) ^ LIB_CHARACTER_XOR_WORD;
            s32 current_salt = record->encoded_experience;
            record->flags_experience_checksum = ((record->encoded_flags + record->checksum_salt) ^ current_salt) ^ record->checksum_salt;
        }

        return 0;
    }

    return encoded ^ LIB_CHARACTER_XOR_WORD;
}

/**
 * @brief Limit MP by type to 99999 or 99999999.
 * @param record Character record.
 * @param mp MP to limit.
 * @return Limited MP.
 */
s32 lib_character_limit_mp(const LibCharacterRecord* record, s32 mp)
{
    return limit_by_type(record, mp, 99999, 99999999);
}

/**
 * @brief Keep only the given flag bits after validating the flags/experience checksum.
 * @param record Character record.
 * @param bits Bits to keep.
 * @return Updated flags, or five for an invalid checksum.
 */
u32 lib_character_mask_flags(LibCharacterRecord* record, u32 bits)
{
    if (record->flags_experience_checksum != (((record->encoded_flags + record->checksum_salt) ^ record->encoded_experience) ^ record->checksum_salt))
    {
        return 5;
    }

    u32 value = record->encoded_flags;
    record->encoded_flags = ((value ^ LIB_CHARACTER_XOR_WORD) & bits) ^ LIB_CHARACTER_XOR_WORD;
    record->flags_experience_checksum = ((record->encoded_flags + record->checksum_salt) ^ record->encoded_experience) ^ record->checksum_salt;
    return record->encoded_flags ^ LIB_CHARACTER_XOR_WORD;
}

/**
 * @brief Store HP, limited by type and to the maximum HP, and update the down flag.
 *
 * Flag bit 0 is set when HP or MP is zero and cleared once both are above it.
 * @param record Character record.
 * @param hp HP to store.
 * @return Stored HP, or zero for an invalid checksum.
 */
s32 lib_character_set_hp(LibCharacterRecord* record, s32 hp)
{
    if (record->hp_checksum != (record->checksum_salt ^ (record->encoded_hp ^ (record->encoded_base_hp + record->encoded_max_hp))))
    {
        add_character_flags(record, 1);
        return 0;
    }

    hp = limit_by_type(record, hp, 99999, 99999999);

    if (hp > decoded_max_hp(record))
    {
        hp = decoded_max_hp(record);
    }

    if (hp == 0)
    {
        add_character_flags(record, 1);
    }

    if (hp != 0 && (record->encoded_mp ^ LIB_CHARACTER_XOR_WORD) != 0)
    {
        remove_character_flags(record, 1);
    }

    record->encoded_hp = hp ^ LIB_CHARACTER_XOR_WORD;
    record->hp_checksum = record->checksum_salt ^ (record->encoded_hp ^ (record->encoded_base_hp + record->encoded_max_hp));
    return hp;
}

/**
 * @brief Decode current HP, flagging the record when its checksum fails.
 * @param record Character record.
 * @return Current HP, or zero for an invalid checksum.
 */
u32 lib_character_get_hp(LibCharacterRecord* record)
{
    u32 first = record->encoded_base_hp;
    u32 salt = record->encoded_max_hp;
    u32 key = character_checksum_salt(record);
    u32 encoded = record->encoded_hp;
    u32 checksum = record->hp_checksum;

    if (checksum != ((first + salt) ^ encoded ^ key))
    {
        u32 flags = record->encoded_flags;
        s32 flag_salt = record->encoded_experience;

        if (record->flags_experience_checksum == ((flags + key) ^ flag_salt ^ key))
        {
            record->encoded_flags = ((flags ^ LIB_CHARACTER_XOR_WORD) | 1) ^ LIB_CHARACTER_XOR_WORD;
            s32 current_salt = record->encoded_experience;
            record->flags_experience_checksum = ((record->encoded_flags + record->checksum_salt) ^ current_salt) ^ record->checksum_salt;
        }

        return 0;
    }

    return encoded ^ LIB_CHARACTER_XOR_WORD;
}

/**
 * @brief Limit HP by type to 99999 or 99999999.
 * @param record Character record.
 * @param hp HP to limit.
 * @return Limited HP.
 */
s32 lib_character_limit_hp(const LibCharacterRecord* record, s32 hp)
{
    return limit_by_type(record, hp, 99999, 99999999);
}

/**
 * @brief Set flag bits after validating the flags/experience checksum.
 * @param record Character record.
 * @param bits Bits to set.
 * @return Updated flags, or five for an invalid checksum.
 */
u32 lib_character_add_flags(LibCharacterRecord* record, u32 bits)
{
    if (record->flags_experience_checksum != (((record->encoded_flags + record->checksum_salt) ^ record->encoded_experience) ^ record->checksum_salt))
    {
        return 5;
    }

    u32 value = record->encoded_flags;
    record->encoded_flags = ((value ^ LIB_CHARACTER_XOR_WORD) | bits) ^ LIB_CHARACTER_XOR_WORD;
    record->flags_experience_checksum = ((record->encoded_flags + record->checksum_salt) ^ record->encoded_experience) ^ record->checksum_salt;
    return record->encoded_flags ^ LIB_CHARACTER_XOR_WORD;
}

/**
 * @brief Limit the level to zero through 255.
 * @param level Level to limit.
 * @return Limited level.
 */
s32 LibCharacterRecord::lib_character_limit_level(s32 level) const
{
    return limit_value(level, 0, 255);
}

inline LibAggregateFrame::LibAggregateFrame()
{
    kind = 2;
}

/** @brief Detach the screen and queue its release. */
void FieldDebugSetting::destroy()
{
    LibCallbackTransform::destroy();
}

/** @brief Free the font and its slot, stop the sound and release the widgets. */
FieldDebugSetting::~FieldDebugSetting()
{
    if (font_slot)
    {
        lib_release_resource_slot(g_field_runtime, font_slot);
    }

    if (font_data)
    {
        delete[] font_data;
        font_data = 0;
    }

    if (sound_handle != -1)
    {
        resident_sound_stop(g_sound, sound_handle, 0);
    }

    if (sound)
    {
        sound->stop_or_suspend();
        sound = 0;
    }
}

/** @brief Start on the current map, read the font and create the frame. */
FieldDebugSetting::FieldDebugSetting()
{
    font_ready = 0;
    closing = 0;
    rows_created = 0;
    font_slot = 0;

    for (s32 i = 0; i < FIELD_DEBUG_SETTING_ROWS; i++)
    {
        rows[i] = 0;
    }

    sound = 0;
    map = g_field_context_ref->context->loader->map_index;
    flag = 0;
    line = 0;
    map_count = 0;
    sound_number = 0;
    music = 0;
    battle = 0;
    formation = 0;
    battle_area = -1;
    cheat = 0;
    sound_handle = -1;
    fol = 0;
    relationship = 0;
    relationship_column = 1;
    relationship_row = 1;
    level_character = 1;
    sp_character = 1;
    skill_character = 1;
    sp = 0;
    skill = 0;
    music_changed = 0;

    for (map_count = 0; g_field_resources[map_count].byte_count; map_count++)
    {
    }

    reader.owner = this;
    difficulty = settings_difficulty(reinterpret_cast<LibSystemSettings*>(resident_find_entry(resident_get_entry_table(resident_get_system()), RESIDENT_ENTRY_SYSTEM_SETTINGS)));
    font_data = static_cast<u8*>(lib_memalign(0x80, resident_get_resource_size(g_resource_archive, FIELD_DEBUG_FONT)));

    if (!font_data)
    {
        debug_report_error(67, g_debug_setting_cpp_name, 0xA0B4, 0, 0, 0, 0);
        return;
    }

    resident_queue_resource_request(g_resource_queue, FIELD_DEBUG_FONT, reinterpret_cast<void*>(ALIGN_128(reinterpret_cast<u32>(font_data))),
                                    FIELD_RESOURCE_READ_TAG, FIELD_RESOURCE_PRIORITY, &reader, resident_get_resource_size(g_resource_archive, FIELD_DEBUG_FONT),
                                    0, RESIDENT_REQUEST_READ);
    lib_container_init(this, 32.0f, 16.0f, 5, 0, 0.0f, 0);
    frame = new (75, g_debug_setting_cpp_name) LibAggregateFrame;

    if (!frame)
    {
        debug_report_error(77, g_debug_setting_cpp_name, 0xA0B5, 0, 0, 0, 0);
        return;
    }

    if (!frame->init_frame(576.0f, 432.0f))
    {
        return;
    }

    lib_container_attach_widget(this, frame);
    frame->enabled = 1;
    frame->transition_state = LIB_PANEL_OPEN;
    type_id = 0x4009;
}

// TODO: the file this function came from was built with other compiler settings than the rest of this unit.
#pragma push
#pragma optimization_level 4
/** @brief Destroy the sound object. */
FieldDebugSound::~FieldDebugSound()
{
}
#pragma pop

/** @brief Start the sound once, then stop it when asked and release it when it has ended. */
void FieldDebugSound::update()
{
    if (handle == SOUND_HANDLE_NONE && !start_playback())
    {
        return;
    }

    if (suspended && handle > SOUND_HANDLE_NONE)
    {
        if (resident_sound_stop(g_sound, handle, 0))
        {
            handle = SOUND_HANDLE_NONE;
        }
        else if (!resident_sound_is_active(g_sound, handle))
        {
            handle = SOUND_HANDLE_NONE;
            lib_object_detach_owner(this);
            release();
            return;
        }
    }
}

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00215EB0(void* object)
{
}

/**
 * @brief Report this object's default list kind.
 * @return Always one.
 */
s32 FieldDebugSetting::get_default_list_kind()
{
    return 1;
}
