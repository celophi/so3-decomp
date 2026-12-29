#ifndef SO3_OVERLAYS_1067_00_FOOTPRINT_CONTROLLER_H
#define SO3_OVERLAYS_1067_00_FOOTPRINT_CONTROLLER_H

#include "types.h"
#include "overlays/1067-00/timed_quads.h"

/** Controller that leaves footprints under the actors that make them. */
class FieldFootprintController : public FieldController
{
public:
    /** @brief Create the quads for the footprints and list them with the field's controllers. */
    FieldFootprintController();

    /** @brief Destroy the controller; the quads stay with the field's controllers. */
    virtual ~FieldFootprintController();

    /** @brief Leave a footprint for every actor that makes them and isn't flying. */
    virtual void update();

    FieldTimedQuadController* quads;
};

#endif
