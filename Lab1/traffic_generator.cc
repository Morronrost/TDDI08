#include "traffic_generator.h"

TrafficGenerator::TrafficGenerator(sc_module_name name) 
    : sc_module(name)
{
    SC_THREAD(random);
}

void TrafficGenerator::random() {
    while(true) {
        update.write(!update.read());
        sensor_NS.write(rand() %2);
        sensor_SN.write(rand() %2);
        sensor_EW.write(rand() %2);
        sensor_WE.write(rand() %2);

        wait(5, SC_SEC);
    }
}