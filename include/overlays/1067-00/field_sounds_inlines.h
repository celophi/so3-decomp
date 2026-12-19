#ifndef SO3_OVERLAYS_1067_00_FIELD_SOUNDS_INLINES_H
#define SO3_OVERLAYS_1067_00_FIELD_SOUNDS_INLINES_H

#include "overlays/1067-00/field_sounds.h"

// TODO: The game calls these from some units and inlines them in others. This header is for the ones that inline.
/** @brief Use the sound's own transform as its emitter. */
inline FieldPlacedSound::FieldPlacedSound()
{
    emitter = &transform;
}

inline FieldPlacedSound::~FieldPlacedSound()
{
}

#endif
