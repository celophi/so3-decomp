#include "overlays/1067-00/init.h"
#include "main/resident_data.h"

/** @brief Do nothing; mwOverlayInit runs this first from the module's static-initializer table. */
void initialize_statics(void)
{
}

/** @brief Register the module object and install its dispatch table. */
void register_module(void)
{
    resident_program_construct(&g_field_module.registered);
    g_field_module.registered.dispatch = &g_field_program_vtable;
}
