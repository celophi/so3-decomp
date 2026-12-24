#ifndef SO3_OVERLAYS_1067_00_ITEM_PANEL_H
#define SO3_OVERLAYS_1067_00_ITEM_PANEL_H

#include "types.h"
#include "overlays/1067-00/field_message_windows.h"
#include "overlays/1067-00/target_shapes.h"

struct FieldVec4A;
class LibContainer;
class LibDrawBuffer;
class LibModel;
struct LibNumberWidget;

extern LibDisplayManager* g_scene_display_manager;

/**
 * Drop chain panel: counts item drops while a chain timer runs, shows the count and the remaining time, and gives a
 * reward from the 'ITEM' table when the chain ends.
 */
class FieldItemPanel : public FieldListObject, public FieldCallback
{
    public:
        static void* operator new(u32 size);

        /**
         * @brief Release storage through the Lib heap.
         * @param object Storage to release.
         */
        static void operator delete(void* object);

        FieldItemPanel();

        virtual ~FieldItemPanel();

        /**
         * @brief Report this object's list kind.
         * @return Always 4.
         */
        virtual s32 get_default_list_kind();

        /** @brief Release the display objects and add the object to the resident release queue. */
        virtual void release();

        virtual void update();

        /**
         * @brief Forget the reward message window once it closes.
         * @param arg Unused.
         */
        virtual void on_notify(void* arg);

        /** @brief Release the Lib container and clear its state bit. */
        void release_lib_container();

        /**
         * @brief Pick a random reward for a chain length from the reward table.
         * @param flag Receives the reward's game flag.
         * @param message Receives the reward's text key.
         * @param level Chain length; the first group whose threshold is above it is used, or the last group.
         * @return One when a reward was picked; zero without a table.
         */
        s32 pick_reward(u32* flag, s32* message, s32 level);

        /** @brief Load the reward table resource. */
        void load_level_table();

        /** @brief Make the action prompt skip its effect. */
        void skip_prompt_effect();

        /** @brief Release the model and draw buffer and delay the next update. */
        void release_retained_objects();

        /**
         * @brief Note a map load: end the chain when the flag turns on, remember the map and delay the next update.
         * @param flag Load option 0x40 of the new map.
         */
        void on_map_load(s32 flag);

        /**
         * @brief Drop an item at a position, count it and restart the chain timer.
         * @param position Position for the dropped item.
         * @return One when it was created; zero without a table or on allocation failure.
         */
        s32 spawn_item_drop(const FieldVec4A* position);

        /** @brief Step the chain timer down by three, to no less than one. */
        void step_timer();

        /** @brief End the drop chain and hide the panel. */
        void reset_timer();

        u32 unk18;
        u16* table;
        FieldRisingMessageWindow* reward_window;
#ifdef SO3_FIELD_1070
        // TODO: the older Field build (1070-00) prints the drop count as plain screen text.
        class LibScreenText* counter_text;
#endif
        float resume_delay;
        float slide_x;
        float linger_time;
        s32 texture_index;
        s32 map_index;
        s32 previous_map_index;
        s32 shown_count;
        LibDrawBuffer* draw_buffer;
        LibModel* model;
        FieldActionPrompt* action_prompt;
        // The older Field build (1070-00) has no counter widgets.
#ifndef SO3_FIELD_1070
        LibContainer* container;
        LibNumberWidget* number;
#endif
        s8 map_area;
        u8 unk55_0 : 1;
        u8 buffer_attached : 1;
        u8 model_hidden : 1;
        u8 widgets_created : 1;
        u8 unk55_4_7 : 4;
};

#endif
