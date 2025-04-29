/*
* Copyright (C) 2025 JRNitre nichinichisou67@outlook.com
 * @file 	spi.h
 * @brief	st7735s 驱动库
 *
 * @author 	JRNitre
 * @email	nichinichisou67@outlook.com
 * @version	v1.0
 * @date	2025-04-19
 * @license	MIT
*/

#ifndef ST7735S_H
#define ST7735S_H

#include "stm32f4xx_hal.h"

/* 硬件操纵接口 */
#define ST7735S_RES_H       HAL_GPIO_WritePin(GPIOA, GPIO_PIN_2, GPIO_PIN_RESET)
#define ST7735S_RES_L       HAL_GPIO_WritePin(GPIOA, GPIO_PIN_2, GPIO_PIN_SET)

#define ST7735S_DC_H        HAL_GPIO_WritePin(ST7735S_DC_GRP, ST7735S_DC_PIN, GPIO_PIN_SET)
#define ST7735S_DC_L        HAL_GPIO_WritePin(ST7735S_DC_GRP, ST7735S_DC_PIN, GPIO_PIN_RESET)

#define ST7735S_NSS_H       HAL_GPIO_WritePin(ST7735S_NSS_GRP, ST7735S_NSS_PIN, GPIO_PIN_SET)
#define ST7735S_NSS_L       HAL_GPIO_WritePin(ST7735S_NSS_GRP, ST7735S_NSS_PIN, GPIO_PIN_RESET)


/* DEFINE */
#define ST7735S_NSS_PIN     GPIO_PIN_4
#define ST7735S_NSS_GRP     GPIOA

#define ST7735S_DC_PIN      GPIO_PIN_1
#define ST7735S_DC_GRP      GPIOA

#define ST7735S_RES_PIN     GPIO_PIN_2
#define ST7735S_RES_GRP     GPIOA

/* FUNCTION */
void st7735sInit(void);







void st7735s_write_address(uint8_t xStart, uint8_t xEnd, uint8_t yStart, uint8_t yEnd);
void st7735s_drawPoint(uint16_t color);
#endif //ST7735S_H
