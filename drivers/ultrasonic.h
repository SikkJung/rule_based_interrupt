#ifndef ULTRASONIC_H
#define ULTRASONIC_H

#include <avr/io.h>
#include "../config.h"

void ultrasonic_init(void);
uint16_t ultrasonic_read_cm(void);  // 거리 반환 (cm), 실패시 999

#endif // ULTRASONIC_H