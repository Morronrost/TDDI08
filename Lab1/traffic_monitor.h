#ifndef TRAFFIC_MONITOR_H
#define TRAFFIC_MONITOR_H

#include <systemc.h>

SC_MODULE(TrafficMonitor) {

public:
    sc_in<bool> light_NS, light_SN, light_EW, light_WE;
    sc_in<bool> sensor_NS, sensor_SN, sensor_EW, sensor_WE;;
    
    SC_HAS_PROCESS(TrafficMonitor);
    TrafficMonitor(sc_module_name name);

    std::vector<int> queue;

private:
    void check_condition();
    std::string emoji_converter(int input, bool color);
};




#endif