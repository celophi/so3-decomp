#ifndef SO3_OVERLAYS_1070_00_DEBUG_SETTING_H
#define SO3_OVERLAYS_1070_00_DEBUG_SETTING_H

#include "types.h"
#include "overlays/1070-00/debug_build.h"
#include "overlays/1070-00/item_debugger.h"
#include "overlays/lib/panel.h"
#include "overlays/lib/label_widgets.h"
#include "overlays/lib/draw_widget.h"
#include "overlays/lib/experience_table.h"
#include "overlays/1067-00/CharacterManager.h"

class FieldDebugSetting;
class FieldDebugSound;
class LibAggregateFrame;
struct FieldRuntimeValues;
struct LibCharacterEquipment;
struct LibCharacterRecord;
struct LibTextWidget;

/** Lines of the settings screen, in the order the cursor goes through them. */
enum
{
    DEBUG_SETTING_MAP,
    DEBUG_SETTING_FLAG,
    DEBUG_SETTING_SOUND,
    DEBUG_SETTING_MUSIC,
    DEBUG_SETTING_BATTLE,
    DEBUG_SETTING_BATTLE_AREA,
    DEBUG_SETTING_CHEAT,
    DEBUG_SETTING_FOL,
    DEBUG_SETTING_VARIABLE,
    DEBUG_SETTING_RELATIONSHIP,
    DEBUG_SETTING_LEVEL_UP,
    DEBUG_SETTING_SP,
    DEBUG_SETTING_SKILL,
    DEBUG_SETTING_DIFFICULTY,
    DEBUG_SETTING_LINE_COUNT
};

/** What the cheat line does: raise characters to their limits, hand out every item or clear a range of flags. */
enum
{
    DEBUG_CHEAT_CHARACTERS,
    DEBUG_CHEAT_ITEMS = 3,
    DEBUG_CHEAT_FLAGS = 4,
    DEBUG_CHEAT_COUNT
};

enum
{
    FIELD_DEBUG_SETTING_ROWS = 29
};

/** Tells the settings screen that its font has been read. */
class FieldDebugSettingReader : public FieldCallback
{
    public:
        /** @brief Mark the owner's font as read. */
        virtual void on_notify(void* arg);

        FieldDebugSetting* owner;
};

/** Settings screen of the older Field build: picks the map, battle, character, sound and message to jump to or play. */
class FieldDebugSetting : public LibContainer
{
    public:
        /** @brief Start on the current map, read the font and create the frame. */
        FieldDebugSetting();

        /** @brief Free the font and its slot, stop the sound and release the widgets. */
        virtual ~FieldDebugSetting();

        /** @brief Detach the screen and queue its release. */
        virtual void destroy();

        /**
         * @brief Report this object's default list kind.
         * @return Always one.
         */
        virtual s32 get_default_list_kind();

        /** @brief Handle the keys and rewrite the rows. */
        virtual void update();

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
        LibTextWidget* create_row(u8 row, float x, float y, s32 text, u32 color, float scale);

        void play_track();

        void play_music();

        /** @brief Start the battle picked on the screen. */
        void start_battle();

        /**
         * @brief Find a character's record, first in the party, then among the characters out of it.
         * @param character Character ID.
         * @return The record, or null.
         */
        LibCharacterRecord* find_character(s8 character);

        /**
         * @brief Find a character's equipment record, first in the party, then among the characters out of it.
         * @param character Character ID.
         * @return The record, or null.
         */
        LibCharacterEquipment* find_equipment(s8 character);

        /**
         * @brief Step a value with the direction keys: left and right by one, up and down by ten, wrapping around.
         * @param value Value to step.
         * @param count One past the highest value.
         * @param low Lowest value.
         * @return The new value.
         */
        s32 step_value(s32 value, s32 count, s32 low);

        /**
         * @brief Release a row's widget.
         * @param row Row index.
         */
        void release_row(s32 row)
        {
            if (rows[row])
            {
                rows[row]->destroy();
                rows[row] = 0;
            }
        }

        u8* font_data;
        s32 font_slot;
        LibAggregateFrame* frame;
        LibTextWidget* rows[FIELD_DEBUG_SETTING_ROWS];
        LibNumberWidget numbers[1];
        FieldDebugSettingReader reader;
        FieldDebugSound* sound;
        LibExperienceTable experience;
        s32 fol;
        s32 sound_handle;
        s16 map;
        s16 map_count;
        s16 flag;
        s16 line;
        s16 sound_number;
        s16 music;
        s16 battle;
        s16 formation;
        s16 battle_area;
        s16 relationship;
        s16 cheat;
        s16 sp;
        s8 relationship_row;
        s8 relationship_column;
        s8 level_character;
        s8 sp_character;
        s8 skill_character;
        s8 skill;
        s8 difficulty;
        u8 font_ready : 1;
        u8 closing : 1;
        u8 music_changed : 1;
        u8 rows_created : 1;
        u8 unk7af_4_7 : 4;
};

/** Tells the resource task that its resource has been read. */
class FieldDebugResourceReader : public FieldCallback
{
    public:
        /** @brief Mark the owner's resource as read. */
        virtual void on_notify(void* arg);

        FieldDebugResourceTask* owner;
};

/** The debug menu's third screen, which shows the text bank read by FieldDebugResourceTask. */
typedef FieldItemDebugger FieldDebugResourceView;

/** Reads and decodes resource 0x1275 and shows it until its view is done, for the debug state's third screen. */
class FieldDebugResourceTask : public FieldListObject
{
    public:
        FieldDebugResourceTask()
        {
            started = 0;
            finished = 0;
            is_read = 0;
            decoding = 0;
            compressed = 0;
            decoded = 0;
            view = 0;
            resource_slot = -1;
            reader.owner = this;
        }

        /** @brief Release the view, the buffers and the resource slot. */
        virtual ~FieldDebugResourceTask();

        /** @brief Read, decode and show the resource, one step at a time. */
        virtual void update();

        FieldDebugResourceReader reader;
        FieldDebugResourceView* view;
        u8* compressed;
        u8* decoded;
        s32 resource_slot;
        u8 started : 1;
        u8 is_read : 1;
        u8 decoding : 1;
        u8 finished : 1;
        u8 unk2c_4_7 : 4;
};

inline void FieldDebugState::close_setting()
{
    if (setting)
    {
        setting->destroy();
        setting = 0;
    }
}

#endif
