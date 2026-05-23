/*
 * mainApp.h
 *
 * Created on: Sep 8, 2017
 * Author: dkhairnar
 */

#ifndef MAINAPP_H_
#define MAINAPP_H_

#include "stm32f1xx_hal.h"
#include "sx1276_7_8.h"
#include "mpu6050.h"

// Declarações externas das variáveis
extern char strBuf[128];
extern u16 SysTime;
extern u16 time2_count;
extern u16 key1_time_count;
extern u16 key2_time_count;
extern u8 rf_rx_packet_length;

extern MPU6050_t MPU6050;

void mainApp();

#endif /* MAINAPP_H_ */
