#include"i2c.h"


/*********************Peripheral Clock Setup***************************************/

/*
 * @fn			- I2C_Init
 *
 * @brief		- This function enables peripheral clock for the given I2C peripheral.
 *
 * @param[in]	- Base address of the I2C peripheral.
 *
 * @return		- None.
 *
 * @note		- Setting the required GPIO port to alternate functionality 4 will be
 * 				  necessary.
 * 				  __________________________________________________________________________________________
 * 				  GPIO Port ------>| GPIO Pin, I2Cx Pin                                                    |
 * 				  _________________________________________________________________________________________
 * 				  GPIOA ---------->| PA8, I2C3_SCL   | PA9, I2C3_SMBA  |                 |                 |
 * 				  GPIOB ---------->| PB5, I2C1_SMBA  | PB6, I2C1_SCL   | PB7, I2C1_SDA   | PB8, I2C1_SCL   |
 * 				                   | PB9, I2C1_SDA   | PB10, I2C2_SCL  | PB11, I2C2_SDA  | PB12, I2C2_SMBA |
 * 				  GPIOC ---------->| PC9, I2C3_SDA   |                 |                 |                 |
 * 				  GPIOF ---------->| PF0, I2C2_SDA   | PF1, I2C2_SCL   | PF2, I2C2_SMBA  |                 |
 * 				  GPIOH ---------->| PH4, I2C2_SCL   | PH5, I2C2_SDA   | PH6, I2C2_SMBA  | PH7, I2C3_SCL   |
 * 				                   | PH8, I2C3_SDA   | PH9, I2C3_SMBA  |                 |                 |
 * 				  _________________________________________________________________________________________|
 */
void I2C_Init(I2C_TypeDef* I2Cx)
{
	//Enable clock for the I2C peripheral.
	if(I2Cx == I2C1)
		RCC->APB1ENR |= RCC_APB1ENR_I2C1EN;
	else if(I2Cx == I2C2)
		RCC->APB1ENR |= RCC_APB1ENR_I2C2EN;
	else if(I2Cx == I2C3)
		RCC->APB1ENR |= RCC_APB1ENR_I2C3EN;

	//Reset and set the I2C peripheral.
	I2Cx->CR1 |= I2C_CR1_SWRST;
	I2Cx->CR1 &= ~I2C_CR1_SWRST;

	//Configure pheripheral clock frequency to match APB1 clock.
	I2Cx->CR2 |= (16 << I2C_CR2_FREQ_Pos);
}

/*
 * @fn			- I2C_DeInit
 *
 * @brief		- This function disables peripheral clock for the given I2C peripheral.
 *
 * @param[in]	- Base address of the I2C peripheral.
 *
 * @return		- None.
 *
 * @note		- None.
 */
void I2C_DeInit(I2C_TypeDef* I2Cx)
{
	if(I2Cx == I2C1)
		RCC->APB1ENR &= ~RCC_APB1ENR_I2C1EN;
	else if(I2Cx == I2C2)
		RCC->APB1ENR &= ~RCC_APB1ENR_I2C2EN;
	else if(I2Cx == I2C3)
		RCC->APB1ENR &= ~RCC_APB1ENR_I2C3EN;
}

/*
 * @fn			- I2C_SetSpeedMode
 *
 * @brief		- This function sets the master speed mode.
 *
 * @param[in]	- Base address of the I2C peripheral.
 * @param[in]	- Master speed mode
 * 				  (I2C_MASTER_SPEED_STANDARD, I2C_MASTER_SPEED_FAST).
 *
 * @return		- None.
 *
 * @note		- None.
 */
void I2C_SetSpeedMode(I2C_TypeDef* I2Cx, uint8_t speedMode)
{
	if(speedMode == I2C_MASTER_SPEED_FAST)
		I2Cx->CCR |= I2C_CCR_FS;
	else if(speedMode == I2C_MASTER_SPEED_STANDARD)
		I2Cx->CCR &= ~I2C_CCR_FS;
}

/*
 * @fn			- I2C_SetFastModeDutyCycle
 *
 * @brief		- This function configures the Duty Cycle setting for the
 * 				  I2C peripheral if it's in fast mode.
 *
 * @param[in]	- Base address of the I2C peripheral.
 * @param[in]	- Fast mode duty cycle (I2C_FAST_MODE_DUTY_CYCLE_2,
 * 				  I2C_FAST_MODE_DUTY_CYCLE_9_16).
 *
 * @return		- None.
 *
 * @note		- Fast mode (F/S bit from I2C CR1 register set) must be activated.
 */
void I2C_SetFastModeDutyCycle(I2C_TypeDef* I2Cx, uint8_t fmDc)
{
	if(fmDc == I2C_FAST_MODE_DUTY_CYCLE_2)
		I2Cx->CCR &= ~I2C_CCR_DUTY;
	else if(fmDc == I2C_FAST_MODE_DUTY_CYCLE_9_16)
		I2Cx->CCR |= I2C_CCR_DUTY;
}

/*
 * @fn			- I2C_SetPeripheralFrequency
 *
 * @brief		- This function sets the frequency of the I2C peripheral.
 *
 * @param[in]	- Base address of the I2C peripheral.
 * @param[in]	- Desired frequency.
 *
 * @return		- None.
 *
 * @note		- As of now, this function assumes we are using the default internal
 * 				  source clock of 16MHz with all prescalers set to divide by 1.
 */
void I2C_SetPeripheralFrequency(I2C_TypeDef* I2Cx, uint16_t freq)
{
	if(((I2Cx->CCR >> I2C_CCR_FS_Pos) & 0x1U) == I2C_MASTER_SPEED_FAST)//TODO: Implement this branch.
		return;
	else if(((I2Cx->CCR >> I2C_CCR_FS_Pos) & 0x1U) == I2C_MASTER_SPEED_STANDARD)
	{
		uint32_t tmp = (uint32_t)((1.0 / freq) / ((1.0 / (16000000 / 2)))); //CRR = T(highFreq) / T(pclk1)
		I2Cx->CCR &= ~I2C_CCR_CCR;
		I2Cx->CCR |= (tmp << I2C_CCR_CCR_Pos);
		tmp = 0;
		tmp = (uint32_t)(1000 / (1.0 / 16));
		I2Cx->TRISE &= ~I2C_TRISE_TRISE;
		I2Cx->TRISE |= (tmp << I2C_TRISE_TRISE_Pos);
	}
}

/*
 * @fn			- I2C_TransmitMasterMode
 *
 * @brief		- This function starts transmission of data in master mode.
 *
 * @param[in]	- Base address of the I2C peripheral.
 *
 * @return		- None.
 *
 * @note		- The peripheral input clock frequency must be at least:
 *					• 2 MHz in Sm mode
 *					• 4 MHz in Fm mode
 */
void I2C_TransmitMasterMode(I2C_TypeDef* I2Cx)
{
	//Program the I2C_CR1 register to enable the peripheral
	I2Cx->CR1 |= CR1_PE;
	//Set the START bit in the I2C_CR1 register to generate a Start condition


}

/*
 * @fn			- I2C_ReceiveMasterMode
 *
 * @brief		- This function starts the receiving of data in master mode.
 *
 * @param[in]	- Base address of the I2C peripheral.
 *
 * @return		- None.
 *
 * @note		- None.
 */
void I2C_ReceiveMasterMode(I2C_TypeDef* I2Cx)
{

}

/*
 * @fn			- I2C_TransmitSlaveMode
 *
 * @brief		- This function starts transmission of data in slave mode.
 *
 * @param[in]	- Base address of the I2C peripheral.
 *
 * @return		- None.
 *
 * @note		- None.
 */
void I2C_TransmitSlaveMode(I2C_TypeDef* I2Cx)
{

}

/*
 * @fn			- I2C_ReceiveSlaveMode
 *
 * @brief		- This function starts the receiving of data in slave mode.
 *
 * @param[in]	- Base address of the I2C peripheral.
 *
 * @return		- None.
 *
 * @note		- None.
 */
void I2C_ReceiveSlaveMode(I2C_TypeDef* I2Cx)
{

}
