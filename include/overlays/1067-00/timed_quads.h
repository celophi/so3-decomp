#ifndef SO3_OVERLAYS_1067_00_TIMED_QUADS_H
#define SO3_OVERLAYS_1067_00_TIMED_QUADS_H

#include "types.h"
#include "overlays/1067-00/context_resource_loader.h"
#include "overlays/1067-00/field_vector4.h"

class FieldTimedQuadController;
class LibDrawBuffer;
class LibTransform;

/** Four vertices retained for a fixed interval, then faded from base_alpha. */
struct FieldTimedQuad
{
    /** @brief Start the quad's hold interval at 120 time units. */
    FieldTimedQuad()
    {
        hold_remaining = 120.0f;
    }

    FieldVector4 vertices[4];
    float hold_remaining;
    u8 base_alpha;
    u8 side : 1;
    u8 unk45_1_7 : 7;
};

class FieldActor;

/**
 * @brief Own a fixed pool of timed, fading textured quads.
 *
 * Each record starts with a 120-unit hold. Once the hold expires, its alpha
 * fades until the record is released. Rendering resources are initialized
 * when the controller first updates.
 */
class FieldTimedQuadController : public FieldController
{
public:
    enum
    {
        RECORD_COUNT = 100
    };

    /** @brief Initialize the quad pool and unset its rendering resources. */
    FieldTimedQuadController();

    /** @brief Release the quad records. */
    virtual ~FieldTimedQuadController();

    /** @brief Release resources, detach the controller and queue it for release. */
    virtual void release();

    /** @brief Advance the quad lifetimes and render surviving records. */
    virtual void update();

    /** @brief Release the quad records and rendering resources. */
    virtual void release_resources();

    /** @brief Set the low flag bit on the attached object. */
    virtual void set_attached_flag();

    /** @brief Clear the low flag bit on the attached object. */
    virtual void clear_attached_flag();

    /**
     * @brief Accept any source for quad generation.
     * @param actor Actor supplying the vertices.
     * @param source Source record associated with the actor.
     * @return Always one.
     */
    virtual s32 accepts_source(const void* actor, const void* source);

    /**
     * @brief Add a timed quad in the first free record slot.
     *
     * Leave the count unchanged when the pool is full or allocation fails.
     * @param vertices Four aligned vertices to copy.
     * @param side Low bit selects the quad's texture orientation.
     * @param alpha Initial alpha for the hold and fade intervals.
     */
    void add_quad(const FieldVector4* vertices, u8 side, u8 alpha);

    /**
     * @brief Add a footprint quad under the first foot an actor has just lifted, with the alpha from the actor's footprint flags.
     * @param object Actor leaving the footprint.
     * @param height Height added to each corner.
     */
    void add_footprint(FieldActor* object, float height);

    FieldTimedQuad* records[RECORD_COUNT];
    LibDrawBuffer* renderer;
    LibTransform* attached_object;
    s32 texture_index;
    s32 record_count;
    u8 renderer_external : 1;
    u8 unk1C0_1_7 : 7;
};

#endif
