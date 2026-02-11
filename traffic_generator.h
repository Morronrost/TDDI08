#ifndef TRAFFIC_GENERATOR_H
#define TRAFFIC_GENERATOR_H

#include <systemc.h>

SC_MODULE(TrafficGenerator) {
    sc_out<bool> sensor_NS, sensor_SN, sensor_EW, sensor_WE;

    SC_CTOR(TrafficGenerator);

    void random();
    
}


#endif