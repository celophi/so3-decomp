// Part of resource_loader_methods.h, which picks its place in the file.

/** @brief Move on to the next request that isn't loaded once the current read finishes. */
void FIELD_LOADER::advance_requests()
{
    if (!static_cast<const FIELD_LOADER*>(this)->callback_ready)
    {
        return;
    }

    callback_ready = 0;

    if (request_state == FIELD_REQUEST_READING)
    {
        while (current_request < request_count)
        {
            current_request++;

            if (!requests[current_request].is_loaded)
            {
                break;
            }
        }

        if (current_request >= request_count)
        {
            request_state = FIELD_REQUEST_COMPLETE;
        }
        else
        {
            request_state = FIELD_REQUEST_IDLE;
        }
    }
}
