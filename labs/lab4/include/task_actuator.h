#ifndef TASK_ACTUATOR_H
#define TASK_ACTUATOR_H

#include <Arduino.h>

#define NEO_PIN    45
#define LED_COUNT  1

// Module LED 4 den: 2 chan D5=GPIO5, D6=GPIO6
#define LED_MOD_A  5
#define LED_MOD_B  6

void neo_blinky(void *pvParameters);
void TaskFanLED(void *pvParameters);

#endif
