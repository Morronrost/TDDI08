#ifndef TRAFFIC_MONITOR_H
#define TRAFFIC_MONITOR_H

#include <systemc.h>

SC_MODULE(TrafficMonitor) {
    sc_out<bool> light_NS, light_SN, light_EW, light_WE;
    
    SC_CTOR(TrafficMonitor);

    void check_condition();
}




#endif