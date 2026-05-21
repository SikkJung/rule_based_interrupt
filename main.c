#include <avr/io.h>
#include <avr/interrupt.h>
#include "config.h"

#include "drivers/timer.h"
#include "drivers/buzzer.h"
#include "app/sensor_fusion.h"
#include "app/rule_based.h"
#include "app/output_control.h"

int main(void) {
    timer2_init();
    sensor_fusion_init();
    output_control_init();

    sei();

    SensorData data;
    RiskResult result;
    result.level = LEVEL_LOW;
    result.type  = RISK_NONE;

    uint32_t last_sensor_ms = 0;

    while (1) {
        buzzer_update();

        uint32_t now = get_tick_ms();
        if ((now - last_sensor_ms) >= 100) {
            last_sensor_ms = now;

            sensor_fusion_read(&data);
            result = rule_based_judge(&data);
            output_control_update(&result);
        }
    }

    return 0;
}
