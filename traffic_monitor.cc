#include "traffic_monitor.h"
#include <iostream>

TrafficMonitor::TrafficMonitor(sc_module_name name)
    : sc_module(name)
{
    SC_METHOD(check_condition);
    sensitive << light_NS << light_SN << light_WE << light_EW;
}

void TrafficMonitor::check_condition() {
    if ((light_NS.read() && light_WE.read()) ||
        (light_NS.read() && light_EW.read()) ||
        (light_SN.read() && light_WE.read()) ||
        (light_SN.read() && light_EW.read()))
    {
        std::cout << "LIGHT VIOLATION at " << sc_time_stamp() << std::endl;
    }

    std::cout << "Time: " << sc_time_stamp()
              << " NS=" << light_NS.read()
              << " SN=" << light_SN.read()
              << " WE=" << light_WE.read()
              << " EW=" << light_EW.read() << std::endl;
}