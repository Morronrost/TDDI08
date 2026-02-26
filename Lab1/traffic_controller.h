#ifndef TRAFFIC_CONTROLLER_H
#define TRAFFIC_CONTROLLER_H

#include <systemc.h>
#include <vector>

SC_MODULE(TrafficController) {

public:
    sc_out<bool> light_NS, light_SN, light_EW, light_WE;
    sc_in<bool> sensor_NS, sensor_SN, sensor_EW, sensor_WE;
    sc_in<bool> update;

    SC_HAS_PROCESS(TrafficController);
    TrafficController(sc_module_name name);
    bool state{true};
    int count{0};

private:
    void run();
};

#endif