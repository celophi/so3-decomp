#ifndef SO3_OVERLAYS_1067_00_ITEM_PANEL_H
#define SO3_OVERLAYS_1067_00_ITEM_PANEL_H

#include "types.h"
#include "overlays/1067-00/field_message_windows.h"
#include "overlays/1067-00/target_shapes.h"

#ifdef __cplusplus
struct FieldVec4A;
class LibContainer;
class LibDrawBuffer;
class LibModel;
struct LibObject174F20;
#else
typedef struct FieldVec4A FieldVec4A;
typedef struct LibContainer LibContainer;
typedef struct LibDrawBuffer LibDrawBuffer;
typedef struct LibModel LibModel;
typedef struct LibObject174F20 LibObject174F20;
#endif

extern LibDisplayManager* g_scene_display_manager;
#ifdef __cplusplus

/** Retained field attachment with a context callback; it owns a level table and its display objects. */
class FieldClass15B0E0 : public FieldListObject, public FieldClass1DD400
{
    public:
        static void* operator new(u32 size);

        /**
         * @brief Release storage through the Lib heap.
         * @param object Storage to release.
         */
        static void operator delete(void* object);

        FieldClass15B0E0();

        virtual ~FieldClass15B0E0();

        /**
         * @brief Report this object's list kind.
         * @return Always 4.
         */
        virtual s32 get_default_list_kind();

        /** @brief Release the display objects and add the object to the resident release queue. */
        virtual void func_001DD7B0();

        virtual void update();

        /**
         * @brief Clear the display object at offset 0x20.
         * @param arg Unused.
         */
        virtual void func_001DDB30(void* arg);

        /** @brief Release the Lib container and clear its state bit. */
        void func_002D1D70();

        /**
         * @brief Pick a random entry pair from the level table.
         * @param first Receives the entry's first value.
         * @param second Receives the entry's second value.
         * @param level Level to look up; the first group above it is used, or the last group.
         * @return One when an entry was picked; zero without a table.
         */
        s32 func_002D1DE0(u32* first, s32* second, s32 level);

        /** @brief Load the level table resource. */
        void func_002D1FD0();

        /** @brief Set flag 3 on the attached field object. */
        void func_002D2020();

        /** @brief Release the retained objects and reset the timer. */
        void func_002D2170();

        /**
         * @brief Record the flag and the context's current value, and reset the timer.
         * @param flag New value of flag 0.
         */
        void func_002D2210(s32 flag);

        /**
         * @brief Create and register a FieldClass15B090 at a position.
         * @param position Position for the new object.
         * @return One when it was created; zero without a table or on allocation failure.
         */
        s32 func_002D22B0(const FieldVec4A* position);

        /** @brief Step the resident entry's timer down by three, to no less than one. */
        void func_002D23B0();

        /** @brief Clear the resident entry's timer state and reset the angle. */
        void func_002D3920();

        u32 unk18;
        u16* table;
        FieldClass1538D0* unk20;
        float unk24;
        float unk28;
        float unk2c;
        s32 texture_index;
        s32 unk34;
        s32 unk38;
        s32 shown_count;
        LibDrawBuffer* draw_buffer;
        LibModel* model;
        FieldClass1504F0* unk48;
        LibContainer* container;
        LibObject174F20* number;
        s8 unk54;
        u8 unk55_0 : 1;
        u8 unk55_1 : 1;
        u8 unk55_2 : 1;
        u8 unk55_3 : 1;
        u8 unk55_4_7 : 4;
};
#endif

#endif
