#include "overlays/1067-00/init.h"
#include "main/resident_data.h"

void func_0032A880(void)
{
}

void register_module(void)
{
    resident_program_construct(&g_field_module.registered);
    g_field_module.registered.dispatch = &g_field_program_vtable;
}
