/*
 * Captures.h
 *
 *  Created on: Dec 29, 2026
 *      Author: bronsonf
 */

#ifndef CAPTURES_H
#define CAPTURES_H

#include <stdint.h>
#include "TIM.h"

// Input Capture

#define IC_RISING    0U
#define IC_FALLING   1U
#define IC_BOTH      2U

void InputCapture_Init(TIM_TypeDef *tim, uint8_t channel);
void InputCapture_Start(TIM_TypeDef *tim, uint8_t channel);
void InputCapture_Stop(TIM_TypeDef *tim, uint8_t channel);
void InputCapture_SetEdge(TIM_TypeDef *tim, uint8_t channel, uint8_t edge);

uint32_t InputCapture_Read(TIM_TypeDef *tim, uint8_t channel);
uint8_t InputCapture_Available(TIM_TypeDef *tim, uint8_t channel);
uint8_t InputCapture_Overcapture(TIM_TypeDef *tim, uint8_t channel);

void InputCapture_ClearFlag(TIM_TypeDef *tim, uint8_t channel);
void InputCapture_ClearOvercapture(TIM_TypeDef *tim, uint8_t channel);


// Output Capture

#define OC_FROZEN           0U
#define OC_ACTIVE           1U
#define OC_INACTIVE         2U
#define OC_TOGGLE           3U
#define OC_FORCE_INACTIVE   4U
#define OC_FORCE_ACTIVE     5U

void OutputCompare_Init(TIM_TypeDef *tim, uint8_t channel);
void OutputCompare_Start(TIM_TypeDef *tim, uint8_t channel);
void OutputCompare_Stop(TIM_TypeDef *tim, uint8_t channel);

void OutputCompare_SetMode(TIM_TypeDef *tim, uint8_t channel, uint8_t mode);

void OutputCompare_SetValue(TIM_TypeDef *tim, uint8_t channel, uint32_t value);

uint8_t OutputCompare_Matched(TIM_TypeDef *tim, uint8_t channel);

void OutputCompare_ClearFlag(TIM_TypeDef *tim, uint8_t channel);


#endif
