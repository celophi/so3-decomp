#ifndef SO3_OVERLAYS_1067_00_TEXT_0025E420_H
#define SO3_OVERLAYS_1067_00_TEXT_0025E420_H

#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Find the first record of a kind whose buffer address is nonzero.
 * @param loader Loader whose records are searched.
 * @param kind Record kind to find.
 * @return The record, or null when none qualifies.
 */
struct FieldSceneResourceRequest* func_0025F240(struct FieldSceneResourceLoader* loader, u8 kind);

#ifdef __cplusplus
}
#endif

#endif
