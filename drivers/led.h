#ifndef LED_H
#define LED_H

#include <avr/io.h>
#include "../config.h"

void led_init(void);
void led_green(void);
void led_yellow(void);
void led_red(void);
void led_off(void);

#endif // LED_H