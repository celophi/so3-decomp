#ifndef SO3_OVERLAYS_1067_00_SHUTDOWN_SEQUENCE_H
#define SO3_OVERLAYS_1067_00_SHUTDOWN_SEQUENCE_H

#include "types.h"
#include "overlays/1067-00/object_lists.h"

#ifdef __cplusplus
/**
 * @brief Run shutdown stages zero through three over four object-list updates.
 *
 * Stage two has no cleanup, but still takes an update. The field loop runs
 * stage four after this sequence requests exit.
 */
class FieldShutdownSequence : public FieldListObject
{
public:
    /** @brief Start the shutdown sequence at stage zero. */
    FieldShutdownSequence() : stage(0)
    {
    }

    virtual ~FieldShutdownSequence();

    /**
     * @brief Report this object's default list kind.
     * @return Always 9.
     */
    virtual s32 get_default_list_kind();

    /** @brief Run the next stage, then request exit and remove the node after stage three. */
    virtual void update();

    s8 stage;
};
#endif

#endif
