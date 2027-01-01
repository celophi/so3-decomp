#ifndef SO3_OVERLAYS_LIB_LIGHT_LIST_H
#define SO3_OVERLAYS_LIB_LIGHT_LIST_H

#include "types.h"
#include "main/dma_queue.h"
#include "gs.h"
#include "ee.h"
#include "main/microcode_loader.h"
#include "main/main.h"
#include "sdk/main/libgraph_0012EAC8.h"
#include "main/system.h"
#include "main/utility.h"
#include "sdk/main/libdma_0012B2C8.h"
#include "overlays/lib/light.h"

class LibLightList;
class LibRenderer;

/** Values of LibLight::kind; kinds with LIB_LIGHT_LOCAL set are local lights, the rest directional. */
enum
{
    LIB_LIGHT_LOCAL = 4,
    LIB_LIGHT_KIND_POINT = 5,
    LIB_LIGHT_KIND_SPOT = 6
};

class FieldVec4B;
struct LibShadowLightList;
struct LibVector4;

/**
 * The scene's lights: a 0x390-byte update list with vtable D_179690 in main data (constructor 0x4E95C0), made once by
 * Lib's initialization and kept in g_light_list. The renderer holds it as light_list and calls into it before drawing
 * models and at the end of the frame; the scene builder appends a scene's lights to it and sets its ambient colour.
 */
class LibLightList : public LibUpdateList, public LibListObject
{
    public:
        /** @brief Start with no lights, a (0, 0, 0, 1) ambient colour and white light scales. */
        LibLightList();

        virtual ~LibLightList();

        /**
         * @brief Return the list's kind.
         * @return Eight.
         */
        virtual s32 get_default_list_kind();

        /** @brief Update the listed nodes. */
        virtual void update();

        /**
         * @brief Give each enabled spotlight its own bit (8 up to 31) in its mask, then set that bit on every model in the
         * renderer that shares one of the light's groups and whose bounding sphere reaches into the light's cone.
         * @param renderer Renderer whose models are tested.
         */
        void assign_spot_lights(class LibRenderer* renderer);

    /**
     * @brief Light a model with the list's local lights.
     * @param sphere Model's bounding sphere.
     * @param color Model colour, lit in place.
     * @param position Model position.
     * @param mask Model's light mask.
     * @param shadow_lights Model's shadow light list to fill, or null.
     */
    void func_004E7AA0(LibVector4* sphere, LibVector4* color, FieldVec4B* position, u32 mask, LibShadowLightList* shadow_lights);

    /**
     * @brief Light a model with the list's directional lights.
     * @param color Model colour, lit in place.
     * @param position Model position.
     * @param mask Model's light mask.
     * @param shadow_lights Model's shadow light list to fill, or null.
     */
    void func_004E8510(LibVector4* color, FieldVec4B* position, u32 mask, LibShadowLightList* shadow_lights);

    /**
     * @brief Light step run before the renderer tests its models: refresh the list's light matrices and sort its lights.
     */
    void func_004E9290();

        u8 unk8c[4];
        LibMatrix44Value unk90;
        LibMatrix44Value unkd0;
        LibVector4 directions[4];
        float colors[4][4];
        u8 unk190[0x40];
        LibMatrix44Value unk1d0;
        LibVector4 unk210[3];
        LibMatrix44Value unk240;
        LibVector4 unk280;
        unsigned __int128 unk290[2];
        unsigned __int128 unk2b0[2];
        unsigned __int128 unk2d0[2];
        unsigned __int128 unk2f0[2];
        FieldVec4B ambient;
        FieldVec4B unk320;
        FieldVec4B unk330;
        LibVector4 light_scale;
        unsigned __int128 unk350;
        LibDisplayManager* manager;
        LibLight* unk364[3];
        u32 mask;
        float unk374;
        s16 light_count;
        s16 unk364_count;
        s8 unk37c;
        s8 unk37d;
        u8 unk37e;
        u8 has_local_lights;
        u8 unk380;
        u8 unk381;
        u8 unk382;
        u8 unk383[0xD];
};

/**
 * @brief View one row of a matrix as a vector.
 * @param matrix Matrix.
 * @param row Row index.
 * @return The row.
 */
static inline const LibVector4* matrix_row(const LibMatrix44Value* matrix, s32 row)
{
    return (const LibVector4*)matrix->m[row];
}

#endif
