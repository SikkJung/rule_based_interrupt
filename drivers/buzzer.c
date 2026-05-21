#include "buzzer.h"
#include "timer.h"

// Timer1 CTC 모드, OC1A 토글 → 2kHz PWM
// OCR1A = F_CPU / (2 * prescaler * freq) - 1 = 16000000 / (2*8*2000) - 1 = 499
#define BUZZER_OCR   499
#define PRESCALER_8  (1 << CS11)

// ── 부저 상태머신 ────────────────────────────────────
typedef enum {
    BUZ_IDLE,
    BUZ_SHORT_ON1,   // 첫 번째 beep ON  (100ms)
    BUZ_SHORT_OFF,   // 첫 번째 beep OFF (100ms)
    BUZ_SHORT_ON2,   // 두 번째 beep ON  (100ms)
    BUZ_LONG_ON      // 긴 beep ON       (800ms)
} BuzzerState;

static BuzzerState buz_state = BUZ_IDLE;
static uint32_t    buz_tick  = 0;       // 현재 상태 시작 시각 (ms)

static void buzzer_hw_on(void) {
    TCCR1A = (1 << COM1A0);
    TCCR1B = (1 << WGM12) | PRESCALER_8;
    OCR1A  = BUZZER_OCR;
}

static void buzzer_hw_off(void) {
    TCCR1A = 0;
    TCCR1B = 0;
    BUZZER_PORT &= ~(1 << BUZZER_PIN);
}

void buzzer_init(void) {
    BUZZER_DDR  |= (1 << BUZZER_PIN);
    BUZZER_PORT &= ~(1 << BUZZER_PIN);
    TCCR1A = 0;
    TCCR1B = 0;
    buz_state = BUZ_IDLE;
}

void buzzer_off(void) {
    buz_state = BUZ_IDLE;
    buzzer_hw_off();
}

// 짧게 두 번 (MEDIUM): 100ms ON → 100ms OFF → 100ms ON = 총 300ms
void buzzer_short(void) {
    buz_state = BUZ_SHORT_ON1;
    buz_tick  = get_tick_ms();
    buzzer_hw_on();
}

// 길게 한 번 (HIGH): 800ms ON
void buzzer_long(void) {
    buz_state = BUZ_LONG_ON;
    buz_tick  = get_tick_ms();
    buzzer_hw_on();
}

uint8_t buzzer_is_active(void) {
    return (buz_state != BUZ_IDLE) ? 1 : 0;
}

// 메인 루프에서 매 반복 호출 - _delay 없이 상태 전이만 수행
void buzzer_update(void) {
    uint32_t now     = get_tick_ms();
    uint32_t elapsed = now - buz_tick;

    switch (buz_state) {
        case BUZ_SHORT_ON1:
            if (elapsed >= 100) {
                buzzer_hw_off();
                buz_state = BUZ_SHORT_OFF;
                buz_tick  = now;
            }
            break;

        case BUZ_SHORT_OFF:
            if (elapsed >= 100) {
                buzzer_hw_on();
                buz_state = BUZ_SHORT_ON2;
                buz_tick  = now;
            }
            break;

        case BUZ_SHORT_ON2:
            if (elapsed >= 100) {
                buzzer_hw_off();
                buz_state = BUZ_IDLE;
            }
            break;

        case BUZ_LONG_ON:
            if (elapsed >= 800) {
                buzzer_hw_off();
                buz_state = BUZ_IDLE;
            }
            break;

        case BUZ_IDLE:
            break;
    }
}
