#ifndef TWI_H
#define TWI_H

#include <avr/io.h>
#include <stdint.h>

// 공유 TWI(I2C) 드라이버 - mpu6050, lcd_i2c 공통 사용
// 16MHz 기준 약 100kHz SCL (TWBR=72, 프리스케일러 1)

void    twi_init(void);
uint8_t twi_start(void);            // START/Repeated-START; 성공 시 1 반환
void    twi_stop(void);
uint8_t twi_write(uint8_t data);    // 1바이트 전송; 타임아웃 시 0 반환
uint8_t twi_read(uint8_t ack, uint8_t *out);  // ack=1→ACK, 0→NACK

#endif // TWI_H
