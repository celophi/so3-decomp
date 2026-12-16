#ifndef SO3_OVERLAYS_1067_00_RETAINED_RESOURCE_LOADER_H
#define SO3_OVERLAYS_1067_00_RETAINED_RESOURCE_LOADER_H

#include "types.h"
#include "overlays/1067-00/context_resource_loader.h"

#ifdef __cplusplus

/** Context resource loader with vtable D_157240 in main data, created by FieldClass15B830. */
class FieldClass157240 : public FieldContextResourceLoader
{
public:
    FieldClass157240()
    {
    }

    virtual ~FieldClass157240();

    /**
     * @brief Advance the loader's requests.
     * @param cancel_request One requests cancellation; zero advances loading.
     */
    virtual void update_requests(s32 cancel_request);

    u8 unk4c;
};
#endif

#endif
