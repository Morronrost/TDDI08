#ifndef TRAFFIC_CONTROLLER_H
#define TRAFFIC_CONTROLLER_H

#include <systemc.h>

SC_MODULE(TrafficController) {
    sc_signal<bool> NS_sensor;
    sc_signal<bool> SN_sensor;
    sc_signal<bool> EW_sensor;
    sc_signal<bool> WE_sensor;
    std::vector<sc_signal<bool>> lights{NS_light, SN_light, EW_light, WE_light}; 

    SC_CTOR(TrafficController);

    void set_light();
    
}






#endif