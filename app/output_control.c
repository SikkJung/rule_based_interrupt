#include "output_control.h"
#include "../drivers/timer.h"

static RiskLevel last_level = LEVEL_LOW;
static uint32_t  last_lcd_ms = 0;

void output_control_init(void) {
    led_init();
    buzzer_init();
    lcd_init();
    last_level = LEVEL_LOW;
}

void output_control_update(RiskResult *result) {

    // ── LED: 매 호출마다 즉시 갱신 ──────────────────
    switch (result->level) {
        case LEVEL_LOW:    led_green();  break;
        case LEVEL_MEDIUM: led_yellow(); break;
        case LEVEL_HIGH:   led_red();    break;
    }

    // ── 부저: non-blocking 상태머신 트리거 ──────────
    if (result->level == LEVEL_LOW) {
        if (last_level != LEVEL_LOW) {
            buzzer_off();
        }
    } else if (result->level == LEVEL_MEDIUM) {
        if (!buzzer_is_active()) {
            buzzer_short();
        }
    } else { // LEVEL_HIGH
        if (!buzzer_is_active()) {
            buzzer_long();
        }
    }

    // ── LCD: 거리 변화 또는 5초마다 강제 갱신 ──────
    uint32_t now_ms = get_tick_ms();
    if (result->level != last_level || (now_ms - last_lcd_ms) >= 500) {
        lcd_display_status(result->level);
        last_level  = result->level;
        last_lcd_ms = now_ms;
    }
}
