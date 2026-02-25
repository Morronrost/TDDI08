#include <systemc.h>
#include "traffic_controller.h"
#include "traffic_generator.h"
#include "traffic_monitor.h"


int main(int argc, char* argv[]) {
    sc_signal<bool> light_NS, light_SN, light_WE, light_EW;
    sc_signal<bool> sensor_NS, sensor_SN, sensor_WE, sensor_EW;
    sc_signal<int> queue_NS, queue_SN, queue_EW, queue_WE;


    TrafficController controller("controller");
    TrafficGenerator generator("generator");
    TrafficMonitor monitor("monitor");

    // Connect controller
    controller.light_NS(light_NS);
    controller.light_SN(light_SN);
    controller.light_WE(light_WE);
    controller.light_EW(light_EW);

    controller.sensor_NS(sensor_NS);
    controller.sensor_SN(sensor_SN);
    controller.sensor_WE(sensor_WE);
    controller.sensor_EW(sensor_EW);
    controller.queue_NS(queue_NS);
    controller.queue_SN(queue_SN);
    controller.queue_WE(queue_WE);
    controller.queue_EW(queue_EW);

    // Connect generator
    generator.sensor_NS(sensor_NS);
    generator.sensor_SN(sensor_SN);
    generator.sensor_WE(sensor_WE);
    generator.sensor_EW(sensor_EW);

    // Connect monitor
    monitor.light_NS(light_NS);
    monitor.light_SN(light_SN);
    monitor.light_WE(light_WE);
    monitor.light_EW(light_EW);
    monitor.queue_NS(queue_NS);
    monitor.queue_SN(queue_SN);
    monitor.queue_WE(queue_WE);
    monitor.queue_EW(queue_EW);
    
    sc_start(50, SC_SEC);
    
    return 0;
}