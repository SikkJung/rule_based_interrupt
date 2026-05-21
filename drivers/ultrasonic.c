#include "ultrasonic.h"
#include "timer.h"
#include <util/delay.h>

// ECHO 대기 타임아웃 (ms)
// HIGH 대기: 30ms (초음파 발사 후 ECHO 시작까지)
// ECHO 측정: 25ms (400cm 왕복 ≈ 23.5ms)
#define ECHO_START_TIMEOUT_MS  30
#define ECHO_MEAS_TIMEOUT_MS   25

void ultrasonic_init(void) {
    TRIG_DDR  |=  (1 << TRIG_PIN);
    ECHO_DDR  &= ~(1 << ECHO_PIN);
    TRIG_PORT &= ~(1 << TRIG_PIN);
}

uint16_t ultrasonic_read_cm(void) {
    uint32_t duration = 0;

    // ── TRIG 펄스 10µs ───────────────────────────────
    TRIG_PORT &= ~(1 << TRIG_PIN);
    _delay_us(2);
    TRIG_PORT |=  (1 << TRIG_PIN);
    _delay_us(10);
    TRIG_PORT &= ~(1 << TRIG_PIN);

    // ── ECHO HIGH 될 때까지 대기 (최대 30ms) ─────────
    // 기존: 30000 × _delay_us(1) 루프 → 최대 30ms 블로킹
    // 변경: get_tick_ms() 비교 → 타임아웃 시 즉시 반환
    uint32_t t0 = get_tick_ms();
    while (!(ECHO_PIN_REG & (1 << ECHO_PIN))) {
        if ((get_tick_ms() - t0) >= ECHO_START_TIMEOUT_MS) return 999;
    }

    // ── ECHO HIGH 유지 시간 측정 (최대 25ms) ─────────
    // _delay_us(1) 카운팅으로 µs 정밀도 유지하면서
    // ms 타임아웃으로 최대 블로킹 시간을 25ms로 제한
    t0 = get_tick_ms();
    while (ECHO_PIN_REG & (1 << ECHO_PIN)) {
        duration++;
        _delay_us(1);
        if ((get_tick_ms() - t0) >= ECHO_MEAS_TIMEOUT_MS) return 999;
    }

    // ── 거리 계산 ────────────────────────────────────
    // distance(cm) = duration(µs) / 58
    uint16_t distance = (uint16_t)(duration / 58);

    if (distance < 1 || distance > 400) return 999;
    return distance;
}
