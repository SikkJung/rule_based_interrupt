#include "twi.h"
#include "../config.h"
#include <util/delay.h>
#include <util/twi.h>

#define TWI_TIMEOUT 10000u  // ~수 ms @ 16MHz

void twi_init(void) {
    TWSR = 0x00;  // 프리스케일러 1
    TWBR = 72;    // 16MHz / (16 + 2*72*1) = 100kHz
}

// TWINT 세트 대기; 타임아웃 시 TWI 하드웨어 리셋 후 0 반환
static uint8_t twi_wait(void) {
    uint16_t t = TWI_TIMEOUT;
    while (!(TWCR & (1 << TWINT))) {
        if (--t == 0) {
            // 타임아웃: TWI 비활성화 후 STOP → 버스 강제 해제
            TWCR = (1 << TWINT) | (1 << TWSTO) | (1 << TWEN);
            _delay_us(100);
            TWCR = 0;
            _delay_us(10);
            twi_init();   // SCL/SDA 재설정
            return 0;
        }
    }
    return 1;
}

uint8_t twi_start(void) {
    TWCR = (1 << TWINT) | (1 << TWSTA) | (1 << TWEN);
    if (!twi_wait()) return 0;
    return (TW_STATUS == TW_START || TW_STATUS == TW_REP_START);
}

void twi_stop(void) {
    TWCR = (1 << TWINT) | (1 << TWSTO) | (1 << TWEN);
    _delay_us(50);
}

uint8_t twi_write(uint8_t data) {
    TWDR = data;
    TWCR = (1 << TWINT) | (1 << TWEN);
    return twi_wait();
}

uint8_t twi_read(uint8_t ack, uint8_t *out) {
    TWCR = (1 << TWINT) | (1 << TWEN) | (ack ? (1 << TWEA) : 0);
    if (!twi_wait()) return 0;
    *out = TWDR;
    return 1;
}
