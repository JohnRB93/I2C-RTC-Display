#ifndef I2C_H_
#define I2C_H_

#include"stm32f4xx.h"

#define I2C_MASTER_SPEED_STANDARD			0
#define I2C_MASTER_SPEED_FAST				1

#define I2C_FAST_MODE_DUTY_CYCLE_2			0
#define I2C_FAST_MODE_DUTY_CYCLE_9_16		1

/*******************************************************************************************************************
* 										APIs supported by this driver											   *
*******************************************************************************************************************/

// Initialization
void I2C_Init(I2C_TypeDef* I2Cx);
void I2C_DeInit(I2C_TypeDef* I2Cx);

// Peripheral Settings
void I2C_SetSpeedMode(I2C_TypeDef* I2Cx, uint8_t speedMode);
void I2C_SetFastModeDutyCycle(I2C_TypeDef* I2Cx, uint8_t fmDc);
void I2C_SetPeripheralFrequency(I2C_TypeDef* I2Cx, uint16_t freq);

// I2C Master/Slave Mode Data Transmission/Reception
void I2C_TransmitMasterMode(I2C_TypeDef* I2Cx);
void I2C_ReceiveMasterMode(I2C_TypeDef* I2Cx);
void I2C_TransmitSlaveMode(I2C_TypeDef* I2Cx);
void I2C_ReceiveSlaveMode(I2C_TypeDef* I2Cx);

#endif /* I2C_H_ */
