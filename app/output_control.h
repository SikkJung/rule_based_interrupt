#ifndef OUTPUT_CONTROL_H
#define OUTPUT_CONTROL_H

#include <avr/io.h>
#include "../config.h"
#include "../drivers/led.h"
#include "../drivers/buzzer.h"
#include "../drivers/lcd_i2c.h"
#include "rule_based.h"

void output_control_init(void);
void output_control_update(RiskResult *result);

#endif // OUTPUT_CONTROL_H
