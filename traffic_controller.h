#ifndef TRAFFIC_CONTROLLER_H
#define TRAFFIC_CONTROLLER_H

#include <systemc.h>
#include <vector>

SC_MODULE(TrafficController) {

public:
    sc_out<bool> light_NS, light_SN, light_EW, light_WE;
    sc_in<bool> sensor_NS, sensor_SN, sensor_EW, sensor_WE;

    sc_out<int> queue_NS, queue_SN, queue_EW, queue_WE;


    SC_HAS_PROCESS(TrafficController);
    TrafficController(sc_module_name name);

private:
    void run();
   
};

#endif