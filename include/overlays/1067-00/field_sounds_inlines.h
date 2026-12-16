#ifndef SO3_OVERLAYS_1067_00_FIELD_SOUNDS_INLINES_H
#define SO3_OVERLAYS_1067_00_FIELD_SOUNDS_INLINES_H

#include "overlays/1067-00/field_sounds.h"

#ifdef __cplusplus
// TODO: The game calls these from some units and inlines them in others. This header is for the ones that inline.
/** @brief Point offset 0x50 at the embedded Lib object. */
inline FieldClass152740::FieldClass152740()
{
    unk50 = &unk60;
}

inline FieldClass152740::~FieldClass152740()
{
}
#endif

#endif
