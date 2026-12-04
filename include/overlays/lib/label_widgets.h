#ifndef SO3_OVERLAYS_LIB_LABEL_WIDGETS_H
#define SO3_OVERLAYS_LIB_LABEL_WIDGETS_H

#include "types.h"
#include "main/item_category.h"
#include "main/main.h"
#include "main/decode.h"
#include "overlays/lib/model_base.h"
#include "overlays/lib/ui_object.h"

#ifdef __cplusplus
class ItemCreationClass1746A0;
class LibCallbackTransform;
class LibContainer;
struct LibTextExtent;
struct LibTextWidget;
#else
typedef struct ItemCreationClass1746A0 ItemCreationClass1746A0;
typedef struct LibCallbackTransform LibCallbackTransform;
typedef struct LibContainer LibContainer;
typedef struct LibTextWidget LibTextWidget;
#endif

#ifdef __cplusplus

typedef ItemCreationClass1746A0 LibClass1746A0;

/** Text extent kept at a text widget's offset 0xE8. */
typedef struct LibTextExtent
{
    float unk00;
    float unk04;
    float width;
    float height;
} LibTextExtent;
#endif

#ifdef __cplusplus
extern "C" {
#endif

void func_00412C40(void* object);

/**
 * @brief Detach the transform once and mark it released.
 * @param object Transform receiver.
 */
void func_0044B1C0(LibCallbackTransform* object);

/**
 * @brief Detach the transform receiver from its parent container when attached.
 * @param object Transform receiver to detach.
 */
void func_0044B210(LibCallbackTransform* object);
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus

/**
 * @brief Initialize storage that restores the runtime clipping bounds.
 * @param object Clipping widget.
 * @param code Unused initialization argument.
 * @return True when drawing storage was allocated.
 */
extern "C" bool lib_scissor_init_reset(ItemCreationClass1746A0* object, s32 code);

/**
 * @brief Initialize clipping rectangle geometry and drawing storage.
 * @param object Clipping widget.
 * @param x Horizontal position.
 * @param y Vertical position.
 * @param width Drawing width.
 * @param height Drawing height.
 * @return True when drawing storage was allocated.
 */
extern "C" bool lib_scissor_init_rectangle(ItemCreationClass1746A0* object, float x, float y, float width, float height);
#endif

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Attach a widget to the container.
 * @param object Container receiver.
 * @param child Widget to attach.
 */
void lib_container_attach_widget(LibContainer* object, LibWidget* child);
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus

/**
 * @brief Configure the container transform and modes.
 * @param object Container receiver.
 * @param first First mode value.
 * @param second Second mode value.
 * @param third Third mode value.
 * @param x First transform component.
 * @param y Second transform component.
 * @param z Third transform component.
 * @return Configuration status.
 */
/**
 * @brief Allocate container drawing storage and initialize its transform.
 * @param object Container receiver.
 * @param code Transform code.
 * @param first First byte value.
 * @param second Word value.
 * @param x First coordinate.
 * @param y Second coordinate.
 * @param z Third coordinate.
 * @return One on success, or zero if storage cannot be allocated.
 */
extern "C" s32 lib_container_init(LibContainer* object, s32 code, float x, float y, s32 first, float z, s32 second);
#endif

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Rebuild the receiver's data and return its scalar bounds.
 * @param object Lib text receiver to rebuild.
 * @return Bounds at offset 0xE8, or null when rebuilding fails.
 */
LibTextExtent* lib_text_measure_bounds(LibTextWidget* object);
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus

/** Clipping widget with resident vtable at 0x1746A0. */
class ItemCreationClass1746A0 : public LibWidget
{
public:
    /** @brief Initialize the widget storage and select kind 4. */
    inline ItemCreationClass1746A0();

    /**
     * @brief Initialize clipping rectangle geometry and drawing storage.
     * @param x Horizontal position.
     * @param y Vertical position.
     * @param width Drawing width.
     * @param height Drawing height.
     */
    inline ItemCreationClass1746A0(float x, float y, float width, float height);

    /**
     * @brief Initialize storage that restores the runtime clipping bounds.
     * @param code Initialization code passed to the resident routine.
     */
    inline ItemCreationClass1746A0(s32 code);

    virtual ~ItemCreationClass1746A0();

    /** @brief Write the widget clipping bounds into its drawing packet. */
    virtual void draw();

    LibStorageBlock0C unk40;
    u8 unk4c[4];
    u8 unk50;
};

/**
 * @brief Initialize clipping rectangle geometry and drawing storage.
 * @param x Horizontal position.
 * @param y Vertical position.
 * @param width Drawing width.
 * @param height Drawing height.
 */
inline ItemCreationClass1746A0::ItemCreationClass1746A0(float x, float y, float width, float height)
{
    unk38 = 4;
    lib_scissor_init_rectangle(this, x, y, width, height);
}

/**
 * @brief Initialize storage that restores the runtime clipping bounds.
 * @param code Initialization code passed to the resident routine.
 */
inline ItemCreationClass1746A0::ItemCreationClass1746A0(s32 code)
{
    unk38 = 4;
    lib_scissor_init_reset(this, code);
}

/**
 * @brief Read the runtime's frame rate.
 * @param runtime Field runtime.
 * @return Frames elapsed this update.
 */
static inline float field_rate(const FieldRuntime* runtime)
{
    return runtime->rate;
}

/** Partial transform and secondary interface, constructed by func_0044B2D0. */
class LibCallbackTransform : public LibClass172000, public LibDmaCallbacks
{
public:
    /** @brief Initialize the transform and callback interface. */
    LibCallbackTransform();

    virtual ~LibCallbackTransform();

    /** @brief Copy the stored transform state byte into the active state. */
    virtual void set_default_draw_bucket();

    /** @brief Queue the transform receiver for release. */
    virtual void destroy();

    /**
     * @brief Dispatch the transform state flags.
     * @param matrix Unused matrix argument.
     * @param context Unused context argument.
     */
    virtual void build_packet(const void* matrix, void* context);

    /**
     * @brief Run the default transform state hook.
     * @param first First state value.
     * @param second Second state value.
     * @param third Third state value.
     */
    virtual void func_0044B100(bool first, bool second, bool third);

    /**
     * @brief Set the transform codes and its third coordinate.
     * @param code Transform code.
     * @param first First byte value.
     * @param z Third coordinate.
     * @param second Word value.
     * @param third Second byte value.
     */
    void set_codes_and_z(s32 code, u32 first, float z, u32 second, u32 third);

    /**
     * @brief Move the transform in x and y, keeping its z, and mark its geometry for rebuilding.
     * @param x Horizontal position.
     * @param y Vertical position.
     */
    void set_position(float x, float y);

    void* unk94;
    u8 unk98[8];
    s32 unka0;
    u32 unka4;
    u8 unka8;
    u8 unka9;
    u8 unkaa;
    u8 unkab;
    u8 unkac;
    u8 unkad;
    u8 geometry_dirty;
    u8 unkaf;
};
#endif

#endif
