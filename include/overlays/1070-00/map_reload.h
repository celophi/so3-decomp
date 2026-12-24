#ifndef SO3_OVERLAYS_1070_00_MAP_RELOAD_H
#define SO3_OVERLAYS_1070_00_MAP_RELOAD_H

#include "overlays/1067-00/field_change.h"
#include "overlays/1067-00/field_object.h"

class FieldContextResourceLoader;

/**
 * Reload of the current map, started from the older Field build's debug screen: it drops the field's objects, waits for a
 * change request to load the map again, then puts the player and the camera back where the script last saved them.
 */
class FieldMapReload : public FieldListObject, public FieldCallback
{
public:
    /**
     * @brief Allocate storage through the Lib heap.
     * @param size Byte count.
     * @return Object storage.
     */
    static void* operator new(u32 size);

    /**
     * @brief Release storage through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);

    /** @brief Drop the field's objects, resources and saved records and queue a change request for the current map. */
    FieldMapReload();

    virtual ~FieldMapReload();

    /**
     * @brief Report this object's default list kind.
     * @return Always 9.
     */
    virtual s32 get_default_list_kind();

    /** @brief Detach this object and add it to the resident object queue. */
    virtual void release();

    /** @brief Start the scene once the map is loaded, then place the camera, call done_callback and release. */
    virtual void update();

    /**
     * @brief Take the loader the change request finished with.
     * @param arg Loader of the finished change request.
     */
    virtual void on_notify(void* arg);

    u8 unk18[4];
    FieldContextResourceLoader* loader;
    FieldCallback* done_callback;
    void* done_argument;
    s8 state;
    u8 change_done : 1;
    u8 unk29_1_7 : 7;
    u8 unk2a[2];
};

#endif
