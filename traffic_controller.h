#ifndef TRAFFIC_CONTROLLER_H
#define TRAFFIC_CONTROLLER_H

#include <systemc.h>

SC_MODULE(TrafficController) {

public:
    sc_signal<bool> light_NS, light_SN, light_EW, light_WE;
    sc_signal<bool> sensor_NS, sensor_SN, sensor_EW, sensor_WE;


    SC_CTOR(TrafficController);

private:
    void run();
    
}

#endif