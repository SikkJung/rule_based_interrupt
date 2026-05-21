#ifndef CONFIG_H
#define CONFIG_H

#include <avr/io.h>

// ── 클럭 ────────────────────────────────────────────
#define F_CPU               16000000UL

// ── LCD I2C ─────────────────────────────────────────
#define LCD_ADDR            0x27    // LCD I2C 주소 // 안되면 0x3F 로 변경

// ── 핀 정의 ─────────────────────────────────────────
// 초음파 HC-SR04
#define TRIG_DDR            DDRB	//초음파를 발생시키는 핀, PORTB의 0번 핀(PB0)을 사용
#define TRIG_PORT           PORTB
#define TRIG_PIN            PB0

#define ECHO_DDR            DDRB	//반사된 초음파를 수신하는 핀, PORTB의 1번 핀(PB1)을 사용
#define ECHO_PIN_REG        PINB
#define ECHO_PIN            PB1

// LED								//상태 표시용 LED들을 PORTC에 연결
#define LED_DDR             DDRC
#define LED_PORT            PORTC
#define LED_GREEN           PC0		//녹색 LED는 PC0 핀
#define LED_YELLOW          PC1		//노란색 LED는 PC1 핀
#define LED_RED             PC2		//빨간색 LED는 PC2 핀

// 부저								//부저 PORTB의 5번 핀(PB5)
#define BUZZER_DDR          DDRB
#define BUZZER_PORT         PORTB
#define BUZZER_PIN          PB5

// ── 위험 판단 임계값 ─────────────────────────────────
// 거리 (cm)
#define DIST_MED_CM         6		// 6cm 이하면 MEDIUM
#define DIST_HIGH_CM        3		// 3cm 이하면 HIGH

// ── 공통 타입 ────────────────────────────────────────
typedef enum {
	LEVEL_LOW,
	LEVEL_MEDIUM,
	LEVEL_HIGH
} RiskLevel;

typedef enum {
	RISK_NONE,
	RISK_COLLISION
} RiskType;

#endif // CONFIG_H
