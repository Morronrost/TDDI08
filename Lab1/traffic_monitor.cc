#include "traffic_monitor.h"
#include <iostream>

TrafficMonitor::TrafficMonitor(sc_module_name name)
    : sc_module(name), queue(4, 0)
{
    SC_METHOD(check_condition);
    //sensitive << light_NS << light_SN << light_WE << light_EW;
    sensitive << sensor_NS << sensor_SN << sensor_WE << sensor_EW;
}

void TrafficMonitor::check_condition() {
    if ((light_NS.read() && light_WE.read()) ||
        (light_NS.read() && light_EW.read()) ||
        (light_SN.read() && light_WE.read()) ||
        (light_SN.read() && light_EW.read()))
    {
        std::cout << "LIGHT VIOLATION at " << sc_time_stamp() << std::endl;
    }

    std::cout << "Time: " << sc_time_stamp() << "\n"
              << "    " << emoji_converter(sensor_NS.read(), 0) << "\n"
              << "    " << emoji_converter(light_NS.read(),1) << "\n"
              << emoji_converter(sensor_WE.read(), 0) << emoji_converter(light_WE.read(),1) << "  " 
              << emoji_converter(light_EW.read(),1) << emoji_converter(sensor_EW.read(), 0) << "\n"
              << "    " << emoji_converter(light_SN.read(),1) << "\n"
              << "    " << emoji_converter(sensor_SN.read(), 0) << std::endl;
}

std::string TrafficMonitor::emoji_converter(int input, bool color) {
    std::string text = "";
    if (color) {
        if (input) {
            text = "🟩";
        }
        else {
            text = "🟥";
        }
    }
    else {
        if (input) {
            text = "🚗";
        }
        else {
            text = "  ";
        }
         
        
    }

    return text;
    
}
