#include "sensor_fusion.h"

void sensor_fusion_init(void) {
	ultrasonic_init();
}

void sensor_fusion_read(SensorData *data) {
	data->distance = ultrasonic_read_cm();
}
