#include "traffic_controller.h"

TrafficController::TrafficController(sc_module_name name)
    : sc_module(name)
{
    SC_METHOD(set_light())
}

void TrafficController::set_light() {
    for (light : lights) {
        if 
    }
}