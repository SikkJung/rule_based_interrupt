#include "lcd_i2c.h"
#include "twi.h"
#include <util/delay.h>
#include <util/twi.h>

// ── PCF8574 비트 정의 ────────────────────────────────
#define LCD_BL      0x08    // 백라이트
#define LCD_EN      0x04    // Enable
#define LCD_RW      0x02    // Read/Write (항상 0=Write)
#define LCD_RS      0x01    // Register Select (0=cmd, 1=data)

// ── PCF8574로 1바이트 전송 ───────────────────────────

static void lcd_i2c_write(uint8_t data) {
    if (!twi_start()) { twi_stop(); return; }
    if (!twi_write((LCD_ADDR << 1) | 0) || TW_STATUS != TW_MT_SLA_ACK)  { twi_stop(); return; }
    if (!twi_write(data)                 || TW_STATUS != TW_MT_DATA_ACK) { twi_stop(); return; }
    twi_stop();
}

// ── 4비트 니블 전송 ──────────────────────────────────

static void lcd_send_nibble(uint8_t nibble, uint8_t rs) {
    uint8_t data = (nibble & 0xF0) | LCD_BL | rs;
    lcd_i2c_write(data | LCD_EN);  // EN=1 펄스
    _delay_us(1);
    lcd_i2c_write(data);           // EN=0
    _delay_us(50);
}

// ── 명령/데이터 전송 ─────────────────────────────────

static void lcd_send_cmd(uint8_t cmd) {
    lcd_send_nibble(cmd & 0xF0, 0);          // 상위 4비트
    lcd_send_nibble((cmd << 4) & 0xF0, 0);   // 하위 4비트
    if (cmd < 0x04) _delay_ms(2);            // clear/home 대기
}

static void lcd_send_char(char c) {
    lcd_send_nibble((uint8_t)c & 0xF0, LCD_RS);
    lcd_send_nibble(((uint8_t)c << 4) & 0xF0, LCD_RS);
    _delay_us(50);
}

// ── 공개 함수 ────────────────────────────────────────

void lcd_init(void) {
    twi_init();
    _delay_ms(50);

    // 4비트 모드 진입 시퀀스
    lcd_send_nibble(0x30, 0); _delay_ms(5);
    lcd_send_nibble(0x30, 0); _delay_us(200);
    lcd_send_nibble(0x30, 0); _delay_us(200);
    lcd_send_nibble(0x20, 0); _delay_us(200);

    lcd_send_cmd(0x28);  // 2줄, 5x8 폰트
    lcd_send_cmd(0x0C);  // 디스플레이 ON, 커서 OFF
    lcd_send_cmd(0x06);  // 커서 오른쪽 이동
    lcd_send_cmd(0x01);  // 화면 지우기
    _delay_ms(2);
}

void lcd_clear(void) {
    lcd_send_cmd(0x01);
    _delay_ms(2);
}

void lcd_set_cursor(uint8_t col, uint8_t row) {
    uint8_t addr = (row == 0) ? (0x80 + col) : (0xC0 + col);
    lcd_send_cmd(addr);
}

void lcd_print(const char *str) {
    while (*str) {
        lcd_send_char(*str++);
    }
}

void lcd_print_number(int32_t num) {
    char buf[12];
    int8_t i = 0;

    if (num < 0) {
        lcd_send_char('-');
        num = -num;
    }
    if (num == 0) {
        lcd_send_char('0');
        return;
    }
    while (num > 0) {
        buf[i++] = '0' + (num % 10);
        num /= 10;
    }
    while (i > 0) {
        lcd_send_char(buf[--i]);
    }
}

void lcd_display_status(RiskLevel level) {
    lcd_clear();

    // Line 1: 위험 등급
    lcd_set_cursor(0, 0);
    switch (level) {
        case LEVEL_LOW:    lcd_print("STATUS: SAFE    "); break;
        case LEVEL_MEDIUM: lcd_print("STATUS: MEDIUM  "); break;
        case LEVEL_HIGH:   lcd_print("STATUS: HIGH !! "); break;
    }

    // Line 2: 거리 경고 메시지
    lcd_set_cursor(0, 1);
    switch (level) {
        case LEVEL_MEDIUM: lcd_print("It's close!     "); break;
        case LEVEL_HIGH:   lcd_print("Too close!      "); break;
        default:           lcd_print("                "); break;
    }
}
