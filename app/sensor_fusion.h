#ifndef SENSOR_FUSION_H
#define SENSOR_FUSION_H

#include <avr/io.h>
#include "../config.h"
#include "../drivers/ultrasonic.h"

// 전체 센서 데이터 묶음
typedef struct {
	uint16_t distance;  // 거리 (cm)
} SensorData;

void sensor_fusion_init(void);
void sensor_fusion_read(SensorData *data);

#endif // SENSOR_FUSION_H
