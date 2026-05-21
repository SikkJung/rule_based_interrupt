#ifndef BUZZER_H
#define BUZZER_H

#include <avr/io.h>
#include "../config.h"

// 부저 드라이버 - non-blocking 상태머신
// buzzer_short() / buzzer_long() 은 패턴 시작만 하고 즉시 반환
// 메인 루프에서 buzzer_update()를 매 반복마다 호출해야 패턴이 진행됨

void    buzzer_init(void);
void    buzzer_short(void);         // MEDIUM 경고음 시작 (beep-beep, 300ms)
void    buzzer_long(void);          // HIGH 위험음 시작 (long beep, 800ms)
void    buzzer_off(void);           // 즉시 정지
void    buzzer_update(void);        // 메인 루프에서 매 호출 (상태머신 진행)
uint8_t buzzer_is_active(void);     // 패턴 재생 중이면 1

#endif // BUZZER_H
