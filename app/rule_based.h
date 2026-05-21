#ifndef RULE_BASED_H
#define RULE_BASED_H

#include <avr/io.h>
#include "../config.h"
#include "sensor_fusion.h"

// 판단 결과 묶음
typedef struct {
	RiskLevel level;    // 최종 위험 등급
	RiskType  type;     // 위험 종류
} RiskResult;

RiskResult rule_based_judge(SensorData *data);

#endif // RULE_BASED_H