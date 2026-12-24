// The buffer allocator of the loader class picked for resource_loader_methods.h; it can sit further down the file.

/**
 * @brief Allocate a 128-byte-aligned buffer, retrying after other loaders release storage.
 * @param size Requested buffer size in bytes.
 * @param mode Nonzero takes the highest free library block; zero calls lib_memalign.
 * @return Allocated buffer, or null when allocation or recovery fails after at most eight attempts.
 */
void* FieldListObject::FIELD_LOADER_ALLOCATE(u32 size, s32 mode)
{
    FieldResourceLoaderList* manager = static_cast<FieldResourceLoaderList*>(owner);

    for (s32 attempt = 0; attempt < FIELD_ALLOCATION_ATTEMPTS; attempt++)
    {
        void* result;

        if (mode)
        {
            lib_settle_c_heap();
            result = lib_allocate_highest(size, 0x40);
        }
        else
        {
            result = lib_memalign(0x80, size);
        }

        if (result)
        {
            return result;
        }

        if (manager->node_count == 1 || !field_reclaim_loader_buffers(manager, this))
        {
            break;
        }
    }

    return 0;
}
