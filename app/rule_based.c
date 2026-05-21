#include "rule_based.h"

RiskResult rule_based_judge(SensorData *data) {
	RiskResult result;

	if (data->distance != 999 && data->distance < DIST_HIGH_CM) {
		result.level = LEVEL_HIGH;
		result.type  = RISK_COLLISION;
	} else if (data->distance != 999 && data->distance < DIST_MED_CM) {
		result.level = LEVEL_MEDIUM;
		result.type  = RISK_COLLISION;
	} else {
		result.level = LEVEL_LOW;
		result.type  = RISK_NONE;
	}

	return result;
}
