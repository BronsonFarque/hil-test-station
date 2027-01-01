/*
 * PulseCounter.h
 *
 *  Created on: Dec 30, 2026
 *      Author: bronsonf
 */

#ifndef PULSECOUNTER_H
#define PULSECOUNTER_H

void PulseCounter_Init(TIM_TypeDef *tim, uint8_t channel);
void PulseCounter_Start(TIM_TypeDef *tim);
void PulseCounter_Stop(TIM_TypeDef *tim);
void PulseCounter_Reset(TIM_TypeDef *tim);
uint32_t PulseCounter_Read(TIM_TypeDef *tim);

#endif /* DRIVERS_INC_PULSECOUNTER_H_ */
