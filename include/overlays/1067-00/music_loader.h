#ifndef SO3_OVERLAYS_1067_00_MUSIC_LOADER_H
#define SO3_OVERLAYS_1067_00_MUSIC_LOADER_H

#include "types.h"
#include "overlays/1067-00/resource_requests.h"

#ifdef __cplusplus

/** Resource loader with vtable D_15B040 in main data, attached to the field context's object at offset 0x58. */
class FieldClass15B040 : public FieldResourceLoader
{
    public:
        /** @brief Use load kind 6 and a 0x60 setting at 0x2C. */
        FieldClass15B040()
        {
            unk2c = 0x60;
            unk34_0 = 0;
            load_kind = 6;
        }

        /** @brief Clear the context's pointer to this loader unless flag 0 is set. */
        virtual ~FieldClass15B040();

        /**
         * @brief Allocate the next record's buffer and start its read once the field is idle.
         * @param cancel_request Nonzero skips the start while the loader is idle.
         */
        virtual void update_requests(s32 cancel_request);

        u8 unk34_0 : 1;
        u8 unk34_1_7 : 7;
        u8 unk35[3];
};
#endif

#endif
