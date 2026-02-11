#ifndef TRAFFIC_CONTROLLER_H
#define TRAFFIC_CONTROLLER_H

#include <systemc.h>

SC_MODULE(TrafficController) {

public:
    //0 = NS, 1 = SN, 2 = EW, 3 = WE
    sc_signal<bool> lights[4];
    sc_signal<bool> sensors[4];


    SC_CTOR(TrafficController);

private:
    void run();
    
}

#endif