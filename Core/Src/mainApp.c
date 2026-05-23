/*
 * mainApp.c
 *
 * Created on: Sep 8, 2017
 * Author: dkhairnar
 */

#include "mainApp.h"
#include "sx1276_7_8.h"
#include "mpu6050.h"
#include <stdio.h>
#include <string.h>

extern I2C_HandleTypeDef hi2c1;

char strBuf[128];
u16 SysTime;
u16 time2_count;
u16 key1_time_count;
u16 key2_time_count;
u8 rf_rx_packet_length;
u8 mode;//lora--1/FSK--0
u8 Freq_Sel;//
u8 Power_Sel;//
u8 Lora_Rate_Sel;//
u8 BandWide_Sel;//
u8 Fsk_Rate_Sel;//
u8 key1_count;
u8 time_flag;
u8	operation_flag;
u8 key_flag;

// Variaveis para a Média Móvel
#define BUFFER_SIZE 10 //controla as medições a serem consideradas
float kalmanY_buffer[BUFFER_SIZE];
int buffer_index = 0;
float kalmanY_avg = 0;

// Declaração do protótipo da função de transmissão corrigida
extern u8 sx1276_7_8_LoRaTxPacket(u8 size);

void mainApp()
{
	SysTime = 0;
	operation_flag = 0x00;
	key1_count = 0x00;
	mode = 0x01;//lora mode
	Freq_Sel = 0x00;//433M
	Power_Sel = 0x00;//
	Lora_Rate_Sel = 0x01;//
	BandWide_Sel = 0x07;
	Fsk_Rate_Sel = 0x00;

	HAL_Delay(500);

	HAL_GPIO_WritePin(Reset_GPIO_Port,Reset_Pin,GPIO_PIN_RESET);
	HAL_Delay(10);
	HAL_GPIO_WritePin(Reset_GPIO_Port,Reset_Pin,GPIO_PIN_SET);

	while (MPU6050_Init(&hi2c1) == 1);

	sx1276_7_8_Config();
	sx1276_7_8_LoRaEntryTx();

	for(int i = 0; i < BUFFER_SIZE; i++){
		kalmanY_buffer[i] = 0;
	}

	while (1)
	{
		// Lê todos os dados da IMU (incluindo o cálculo do Kalman para Pitch e Roll)
		MPU6050_Read_All(&hi2c1, &MPU6050);

		// *** Alteração: Usando o valor de inclinação vertical (KalmanAngleY) ***
		// O KalmanAngleY (Pitch) é o valor de inclinação mais coerente
		// e que foi calculado pelo código anterior.
		kalmanY_buffer[buffer_index] = MPU6050.KalmanAngleY;
		buffer_index = (buffer_index + 1) % BUFFER_SIZE;

		// Calcula a média das leituras no buffer
		kalmanY_avg = 0;
		for(int i = 0; i < BUFFER_SIZE; i++){
			kalmanY_avg += kalmanY_buffer[i];
		}
		kalmanY_avg /= BUFFER_SIZE;

		unsigned int kalmanY_tx;
		kalmanY_tx =  (int)(kalmanY_avg*1000);

		// Formata os dados na string.
		// Use "IMUZ" para indicar que este é o ângulo vertical (Pitch) filtrado
		// que você deseja monitorar na sua boia.
		sprintf((char*)sx1276_7_8Data, "IMU2:%d:", kalmanY_tx);

		// O tamanho do pacote é o tamanho exato da string, obtido com strlen
		uint8_t packetSize = strlen((char*)sx1276_7_8Data);

		// Envia o pacote LoRa, passando o tamanho correto
		sx1276_7_8_LoRaTxPacket(packetSize);
	}
}
