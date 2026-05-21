#include "led.h"

void led_init(void) {
	// 초록/노랑/빨강 핀 출력 설정
	LED_DDR |= (1 << LED_GREEN) | (1 << LED_YELLOW) | (1 << LED_RED);
	led_off();
}

void led_green(void) {
	LED_PORT &= ~((1 << LED_YELLOW) | (1 << LED_RED));
	LED_PORT |=  (1 << LED_GREEN);
}

void led_yellow(void) {
	LED_PORT &= ~((1 << LED_GREEN) | (1 << LED_RED));
	LED_PORT |=  (1 << LED_YELLOW);
}

void led_red(void) {
	LED_PORT &= ~((1 << LED_GREEN) | (1 << LED_YELLOW));
	LED_PORT |=  (1 << LED_RED);
}

void led_off(void) {
	LED_PORT &= ~((1 << LED_GREEN) | (1 << LED_YELLOW) | (1 << LED_RED));
}