#ifndef SO3_OVERLAYS_LIB_CAMERA_COPY_H
#define SO3_OVERLAYS_LIB_CAMERA_COPY_H

#include "types.h"
#include "overlays/lib/display_manager.h"

#ifdef __cplusplus

/** List object that copies its first display manager's camera state to the others, with vtable D_174D70 in main data. */
class LibClass174D70 : public LibListObject
{
public:
    /** @brief Start with no objects and flag 0x1 set. */
    LibClass174D70();

    /** @brief Free the buffer and detach. */
    virtual ~LibClass174D70();

    /**
     * @brief Report the list kind.
     * @return Nine.
     */
    virtual s32 get_default_list_kind();

    /** @brief Copy the first display manager's camera transform (flag 0x1), fog (0x2) and view (0x4) to the others. */
    virtual void update();

    u8 count;
    u8 flags;
    u8 unk16[2];
    LibDisplayManager* managers[9];
    u8* unk3c;
};
#endif

#endif
