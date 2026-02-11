#include "traffic_controller.h"

TrafficController::TrafficController(sc_module_name name)
    : sc_module(name)
{
    SC_THREAD(run)
}

void TrafficController::run() {
    enum {VERTICAL, HORIZONTAL} state = VERTICAL;
    //0 = NS, 1 = SN, 2 = EW, 3 = WE


    while (true) {
        if (state == VERTICAL) {

            light_NS.write(false);
            light_SN.write(false);
            light_EW.write(false);
            light_WE.write(false);

            if (light_NS.read()) {
                sensor_NS.write(true);
            }

            if (light_SN.read()) {
                sensor_SN.write(true);
            }

            wait(5, SC_SEC);

            if (sensor_EW.read() || sensor_WE.read()) {
                state = HORIZONTAL;
            }
        }
        else if (state == HORIZONTAL) {
            light_NS.write(false);
            light_SN.write(false);
            light_EW.write(false);
            light_WE.write(false);

            if (sensor_EW.read()) {
                light_EW.write(true);
            }

            if (sensor_WE.read()) {
                light_WE.write(true);
            }

            wait(5, SC_SEC);

            if (sensor_NS.read() || sensor_SN.read()) {
                state = VERTICAL;
            }
        }
    }
}