#include "traffic_controller.h"

TrafficController::TrafficController(sc_module_name name)
    : sc_module(name)
{
    SC_METHOD(run);
    sensitive << update;
}

void TrafficController::run() {

    std::cout << std::to_string(state) << " " << std::to_string(count) << std::endl;

    if (state) {
        if (count < 5 && (sensor_NS.read() || sensor_SN.read())) {
            if (sensor_NS.read()) {
                light_NS.write(true);
            }
            else {
                light_NS.write(false);
            }

            if (sensor_SN.read()) {
                light_SN.write(true);
            }
            else {
                light_SN.write(false);
            }
            count++;
        }
        else {
            light_NS.write(false);
            light_SN.write(false);
            count = 0;
            state = 0;
        }
    }
    else if (!state) {
        if (count < 5 && (sensor_EW.read() || sensor_WE.read()) ) {
            if (sensor_EW.read()) {
                light_EW.write(true);
            }
            else {
                light_EW.write(false);
            }

            if (sensor_WE.read()) {
                light_WE.write(true);
            }
            else {
                light_WE.write(false);
            }
            count++;
        }
        else {
            light_EW.write(false);
            light_WE.write(false);
            count = 0;
            state = 1;
        }
    }
}
