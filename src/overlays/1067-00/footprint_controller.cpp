#include "overlays/1067-00/footprint_controller.h"
#include "overlays/1067-00/FldCharacter.h"
#include "main/resident_data.h"

/** @brief Leave a footprint for every actor that makes them and isn't flying. */
void FieldFootprintController::update()
{
    if (!quads)
    {
        return;
    }

    FieldListLinks* head = g_field_context_ref->context->object_manager->list_head();
    FieldListLinks* current = head;

    while (true)
    {
        current = current->next;

        if (head == current)
        {
            break;
        }

        FieldActor* object = static_cast<FieldActor*>(current);

        // TODO: the game tests (!type_flags) & 8, which is never set; I think it meant !(type_flags & 8).
        if (!object->type_flags & FIELD_TYPE_CHARACTER)
        {
            continue;
        }

        if (!(object->footprint_flags & FOOTPRINT_FLAG_ENABLED))
        {
            continue;
        }

        if (object->has_actor_flags(ACTOR_FLAG_FLYING))
        {
            continue;
        }

        quads->add_footprint(object, 0.0f);
    }
}

/** @brief Destroy the controller; the quads stay with the field's controllers. */
FieldFootprintController::~FieldFootprintController()
{
}

/** @brief Create the quads for the footprints and list them with the field's controllers. */
FieldFootprintController::FieldFootprintController()
{
    quads = new FieldTimedQuadController;
    g_field_context_ref->context->controllers->append_node(quads, -1);
}
