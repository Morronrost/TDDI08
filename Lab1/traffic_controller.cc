#include "traffic_controller.h"

TrafficController::TrafficController(sc_module_name name)
    : sc_module(name)
{
    SC_THREAD(run);
}

void TrafficController::run() {
    enum {VERTICAL, HORIZONTAL} state = VERTICAL;
    //0 = NS, 1 = SN, 2 = EW, 3 = WE


    while (true) {
        if (state == VERTICAL) {

            light_NS.write(false);
            light_SN.write(false);
            light_EW.write(false);
            light_WE.write(false);

            if (sensor_NS.read()) queue_NS.write(queue_NS.read() + 1);
            if (sensor_SN.read()) queue_SN.write(queue_SN.read() + 1);
            if (sensor_EW.read()) queue_EW.write(queue_EW.read() + 1);
            if (sensor_WE.read()) queue_WE.write(queue_WE.read() + 1);
            
            for (int i = 5; i > 0; i--) {
                if (queue_NS.read() > 0) {
                    light_NS.write(true);
                    queue_NS.write(queue_NS.read() - 1);
                }
                else {
                    light_NS.write(false);
                }
                
                if (queue_SN.read() > 0) {
                    light_SN.write(true);
                    queue_SN.write(queue_SN.read() - 1);
                }
                else {
                    light_SN.write(false);
                }

                wait(1, SC_SEC);

                
                if (sensor_NS.read()) queue_NS.write(queue_NS.read() + 1);
                if (sensor_SN.read()) queue_SN.write(queue_SN.read() + 1);
                if (sensor_EW.read()) queue_EW.write(queue_EW.read() + 1);
                if (sensor_WE.read()) queue_WE.write(queue_WE.read() + 1);
            }
            

            if (queue_EW.read() > 0 || queue_WE.read() > 0) {
                state = HORIZONTAL;
            }
        }
        else if (state == HORIZONTAL) {

            light_NS.write(false);
            light_SN.write(false);
            light_EW.write(false);
            light_WE.write(false);

           
            if (sensor_NS.read()) queue_NS.write(queue_NS.read() + 1);
            if (sensor_SN.read()) queue_SN.write(queue_SN.read() + 1);
            if (sensor_EW.read()) queue_EW.write(queue_EW.read() + 1);
            if (sensor_WE.read()) queue_WE.write(queue_WE.read() + 1);

            for (int i = 5; i > 0; i--) {
                if (queue_EW.read() > 0) {
                    light_EW.write(true);
                    queue_EW.write(queue_EW.read() - 1);
                }
                else {
                    light_EW.write(false);
                }
                
                if (queue_WE.read() > 0) {
                    light_WE.write(true);
                    queue_WE.write(queue_WE.read() - 1);
                }
                else {
                    light_WE.write(false);
                }

                wait(1, SC_SEC);

                
                if (sensor_NS.read()) queue_NS.write(queue_NS.read() + 1);
                if (sensor_SN.read()) queue_SN.write(queue_SN.read() + 1);
                if (sensor_EW.read()) queue_EW.write(queue_EW.read() + 1);
                if (sensor_WE.read()) queue_WE.write(queue_WE.read() + 1);
            }

            //wait(5, SC_SEC);

            if (queue_NS.read() > 0 || queue_SN.read() > 0) {
                state = VERTICAL;
            }
        }
    }
}

