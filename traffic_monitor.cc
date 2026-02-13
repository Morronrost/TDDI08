#include "traffic_monitor.h"
#include <iostream>

TrafficMonitor::TrafficMonitor(sc_module_name name)
    : sc_module(name), queue(4, 0)
{
    SC_METHOD(check_condition);
    //sensitive << light_NS << light_SN << light_WE << light_EW;
    sensitive << queue_NS << queue_SN << queue_WE << queue_EW;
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
              << "     " << emoji_converter(queue_NS.read(), 0) << "\n"
              << "     " << emoji_converter(light_NS.read(),1) << "\n"
              << emoji_converter(queue_WE.read(), 0) << emoji_converter(light_WE.read(),1) << "  " 
              << emoji_converter(light_EW.read(),1) << emoji_converter(queue_EW.read(), 0) << "\n"
              << "     " << emoji_converter(light_SN.read(),1) << "\n"
              << "     " << emoji_converter(queue_SN.read(), 0) << std::endl;
}

std::string TrafficMonitor::emoji_converter(int input, bool color) {
    std::string text = "";
    int cars = 0;
    if (color) {
        if (input) {
            text = "🟩";
        }
        else {
            text = "🟥";
        }
    }
    else {
        text = std::to_string(input) + "🚗"; 
    }

    return text;
    
}
