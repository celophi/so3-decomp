#ifndef SO3_OVERLAYS_1067_00_READ_INVENT_INFO_DATA_H
#define SO3_OVERLAYS_1067_00_READ_INVENT_INFO_DATA_H

#include "types.h"
#include "overlays/1067-00/ReadMapData.h"

/**
 * Context resource loader for the invention info scene, with vtable D_157240 in main data, created by
 * FieldInventionInfoEnter. It pauses the field's preloading and reads only while the music is settled.
 */
class FieldInventionInfoLoader : public FieldContextResourceLoader
{
public:
    FieldInventionInfoLoader()
    {
    }

    virtual ~FieldInventionInfoLoader();

    /**
     * @brief Advance the loader's requests.
     * @param must_wait One while another loader goes first, which drops a running read; zero to go on.
     */
    virtual void update_requests(s32 must_wait);

    u8 paused_preload;
};

#endif
