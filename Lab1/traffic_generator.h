#ifndef TRAFFIC_GENERATOR_H
#define TRAFFIC_GENERATOR_H

#include <systemc.h>

SC_MODULE(TrafficGenerator) {

public:
    sc_out<bool> sensor_NS, sensor_SN, sensor_EW, sensor_WE;
    sc_out<bool> update;

    SC_HAS_PROCESS(TrafficGenerator);
    TrafficGenerator(sc_module_name name);

private:
    void random();
    
    
};


#endif