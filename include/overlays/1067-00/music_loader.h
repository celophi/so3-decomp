#ifndef SO3_OVERLAYS_1067_00_MUSIC_LOADER_H
#define SO3_OVERLAYS_1067_00_MUSIC_LOADER_H

#include "types.h"
#include "overlays/1067-00/resource_requests.h"

/** The field sound list's music file loader, with vtable D_15B040 in main data. */
class FieldMusicLoader : public FieldResourceLoader
{
    public:
        /** @brief Use the music load kind. */
        FieldMusicLoader()
        {
            unk2c = 0x60;
            replaced = 0;
            load_kind = FIELD_LOAD_KIND_MUSIC;
        }

        /** @brief Clear the sound list's pointer to this loader unless a newer loader replaced it. */
        virtual ~FieldMusicLoader();

        /**
         * @brief Allocate the next record's buffer and start its read once the field is idle.
         * @param must_wait One while another loader goes first, which drops a running read; zero to go on.
         */
        virtual void update_requests(s32 must_wait);

        u8 replaced : 1;
        u8 unk34_1_7 : 7;
        u8 unk35[3];
};

#endif
