#ifndef SO3_OVERLAYS_3454_00_CHARACTERS_NOISE_FILTER_H
#define SO3_OVERLAYS_3454_00_CHARACTERS_NOISE_FILTER_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"

struct Battle269A30Owner;
struct Battle269A30Packet;
struct Battle269CD0Owner;
struct Battle26A5E0Object;

void write_noise_texture_uploads(Battle269A30Owner* self, Battle269A30Packet* packet);

/**
 * @brief Reserve video memory for the two noise textures and set their texture registers.
 * @param self Noise filter.
 */
void acquire_noise_textures(Battle269CD0Owner* self);

void* construct_noise_filter(Battle26A5E0Object* self);

/** @brief Forget the noise filters of the previous battle. */
void reset_noise_filter_count();

#endif
