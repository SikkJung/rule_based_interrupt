#ifndef TIMER_H
#define TIMER_H

#include <avr/io.h>
#include <avr/interrupt.h>
#include <stdint.h>

// Timer0 CTC 1ms 틱 카운터 (ATmega128A)
// 16MHz / 64 / 250 = 1000 Hz
// main()에서 timer2_init() 호출 후 반드시 sei() 호출 필요

void     timer2_init(void);
uint32_t get_tick_ms(void);   // 원자적(atomic) 32비트 읽기

#endif // TIMER_H
