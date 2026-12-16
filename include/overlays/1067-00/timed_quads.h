#ifndef SO3_OVERLAYS_1067_00_TIMED_QUADS_H
#define SO3_OVERLAYS_1067_00_TIMED_QUADS_H

#include "types.h"
#include "overlays/1067-00/context_resource_loader.h"
#include "overlays/1067-00/field_vector4.h"

#ifdef __cplusplus
class FieldTimedQuadController;
class LibDrawBuffer;
class LibTransform;
#else
typedef struct FieldTimedQuadController FieldTimedQuadController;
typedef struct LibDrawBuffer LibDrawBuffer;
typedef struct LibTransform LibTransform;
#endif

#ifdef __cplusplus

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

/**
 * @brief Own a fixed pool of timed, fading textured quads.
 *
 * Each record starts with a 120-unit hold. Once the hold expires, its alpha
 * fades until the record is released. Rendering resources are initialized
 * when the controller first updates.
 */
class FieldTimedQuadController : public FieldClass1553B0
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
    virtual void func_001DD7B0();

    /** @brief Advance the quad lifetimes and render surviving records. */
    virtual void update();

    /** @brief Release the quad records and rendering resources. */
    virtual void func_00272220();

    /** @brief Set the low flag bit on the attached object. */
    virtual void func_00272130();

    /** @brief Clear the low flag bit on the attached object. */
    virtual void func_002721A0();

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

    FieldTimedQuad* records[RECORD_COUNT];
    LibDrawBuffer* renderer;
    LibTransform* attached_object;
    s32 texture_index;
    s32 record_count;
    u8 renderer_external : 1;
    u8 unk1C0_1_7 : 7;
};
#endif

#endif
