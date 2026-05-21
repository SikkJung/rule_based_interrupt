#include "timer.h"
#include <util/atomic.h>

static volatile uint32_t g_tick_ms = 0;

// Timer0 CTC 모드, 프리스케일러 64
// OCR0 = 249 → 16MHz / 64 / 250 = 1kHz = 1ms 인터럽트
void timer2_init(void) {
	TCCR0  = (1 << WGM01) | (1 << CS01) | (1 << CS00);  // CTC 모드 + 프리스케일러 64
	OCR0   = 249;
	TIMSK |= (1 << OCIE0);          // 비교일치 인터럽트 활성화
}

// 8비트 MCU에서 32비트 변수를 원자적으로 읽기
uint32_t get_tick_ms(void) {
	uint32_t t;
	ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
		t = g_tick_ms;
	}						// ATmega128A는 8비트 MCU, 
	//32비트 = 4바이트라서 4번에 나눠서 읽어야 해요. 그런데 만약 1바이트, 2바이트째 읽었는데 그 사이에 ISR이 발동해서 g_tick_ms++가 일어나면? → 찢어진 값(torn read) 이 나옵니다.
	//ATOMIC_BLOCK은 그 동안 인터럽트를 잠시 끄고, 끝나면 원래대로 복원합니다. 
	//ATOMIC_RESTORESTATE는 "원래 인터럽트 상태가 켜져있었으면 켜진 채로, 꺼져있었으면 꺼진 채로 복원"한다는 뜻입니다.
	return t;
}

ISR(TIMER0_COMP_vect) {
	g_tick_ms++;
}
// 이 timer가 왜 중요한가? 다른 모든 모듈(buzzer, ultrasonic, output_control)이 get_tick_ms()를 사용해서 "지금 몇 ms?"를 알아내고,
// 그걸로 _delay_ms() 같은 블로킹 함수 없이 "100ms 지났나?"를 판단합니다. 이게 임베디드의 non-blocking 패턴입니다.