#include "traffic_controller.h"

TrafficController::TrafficController(sc_module_name name)
    : sc_module(name)
{
    SC_THREAD(run)
}

void TrafficController::run() {
    enum {VERTICAL, HORIZONTAL} state = VERTICAL;
    //0 = NS, 1 = SN, 2 = EW, 3 = WE


    while (true) {
        if (state == VERTICAL) {

            lights[0].write(false);
            lights[1].write(false);
            lights[2].write(false);
            lights[3].write(false);

            if (sensors[0].read()) {
                lights[0].write(true);
            }

            if (sensors[1].read()) {
                lights[1].write(true);
            }

            wait(5, SC_SEC);

            if (sensors[2].read() || sensors[3].read()) {
                state = HORIZONTAL;
            }
        }
        else if (state == HORIZONTAL) {
            lights[0].write(false);
            lights[1].write(false);
            lights[2].write(false);
            lights[3].write(false);

            if (sensors[2].read()) {
                lights[2].write(true);
            }

            if (sensors[3].read()) {
                lights[3].write(true);
            }

            wait(5, SC_SEC);

            if (sensors[0].read() || sensors[1].read()) {
                state = VERTICAL;
            }
        }
    }
}