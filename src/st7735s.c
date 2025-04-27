#include "st7735s.h"
#include "spi.h"

/* PRIVATE FUNCTION */

/*
 * @brief 	发送 ST7735s 重置信号，先拉低 RES 脚电平 1ms 再拉高后等待 120ms
 * @param	void
 *
 * @return  void
*/
void st7735s_sendResetSignal(void) {
    ST7735S_RES_H;
    HAL_Delay(1);
    ST7735S_RES_L;
    HAL_Delay(120);
}

/*
 * @brief 	向 st7735s 发送 8bit 指令
 * @param	uint8_t byte    主机发送的指令
 *
 * @return  void
*/
void st7735s_sendCommand(uint8_t command) {
    ST7735S_NSS_L;  // 拉低片选 - 开始通讯
    ST7735S_DC_L;   // 拉低 DC 代表的是命令
    HAL_SPI_Transmit(&hspi1, &command, 1, 0xFFFF);
    ST7735S_NSS_H;  // 拉高片选 - 结束通讯
}

/*
 * @brief 	向 st7735s 发送 8bit 数据
 * @param	uint8_t byte    主机发送的数据
 *
 * @return  void
*/
void st7735s_sendData(uint8_t data) {
    ST7735S_NSS_L;  // 拉低片选 - 开始通讯
    ST7735S_DC_H;   // 拉高 DC 代表的是数据
    HAL_SPI_Transmit(&hspi1, &data, 1, 0xFFFF);
    ST7735S_NSS_H;  // 拉高片选 - 结束通讯
}

/*
 * @brief 	向 st7735s 发送 16bit 数据
 * @param	uint8_t byte    主机发送的数据
 *
 * @return  void
*/
void st7735s_sendu16Data(uint16_t data) {
    // 将 16bit 数据拆分为两个 8bit 数据用于发送
    uint8_t dataH = (uint8_t)(data >> 8);
    uint8_t dataL = (uint8_t)(data * 0xFF);


    ST7735S_NSS_L;  // 拉低片选 - 开始通讯
    ST7735S_DC_H;   // 拉高 DC 代表的是数据
    // 先发送高字节，再发送低字节
    HAL_SPI_Transmit(&hspi1, &dataH, 1, 0xFFFF);
    HAL_SPI_Transmit(&hspi1, &dataL, 1, 0xFFFF);
    ST7735S_NSS_H;  // 拉高片选 - 结束通讯
}

// TODO 博客写到这再改
void st7735s_write_address(uint8_t xStart, uint8_t xEnd, uint8_t yStart, uint8_t yEnd) {
    st7735s_sendCommand(0x2A);
    st7735s_sendData(0x00);
    st7735s_sendData(xStart);
    st7735s_sendData(0x00);
    st7735s_sendData(xEnd);

    st7735s_sendCommand(0x2B);
    st7735s_sendData(0x00);
    st7735s_sendData(yStart);
    st7735s_sendData(0x00);
    st7735s_sendData(yEnd);

    st7735s_sendCommand(0x2C);
}

// TODO 博客写到这再改
/*
 * @brief 	屏幕填充颜色
 * @param	uint16_t rgb    16进制 RGB 颜色值
 *
 * @return  void
*/
void st7735s_RefreshAll(uint16_t rgb) {
    st7735s_write_address(0, 127, 0, 159);
    for(uint16_t j = 0; j < 160; j++) {
        for(uint16_t i = 0; i < 128; i++) {
            st7735s_sendu16Data(rgb);
        }
    }
}

void st7735sInit(void) {
    //------------------------------------发送复位信号----------------------------------------------//
    st7735s_sendResetSignal();
    //------------------------------------退出睡眠模式----------------------------------------------//
    st7735s_sendCommand(0x11);
    HAL_Delay(120);
    //------------------------------------ST7735S 帧率设置-----------------------------------------//
    st7735s_sendCommand(0xB1); // 帧率控制
    st7735s_sendData(0x05);
    st7735s_sendData(0x3C);
    st7735s_sendData(0x3C);

    st7735s_sendCommand(0xB2); // 帧率控制（部分模式）
    st7735s_sendData(0x05);
    st7735s_sendData(0x3C);
    st7735s_sendData(0x3C);

    st7735s_sendCommand(0xB3); // 帧率控制（Idle 模式）
    st7735s_sendData(0x05);
    st7735s_sendData(0x3C);
    st7735s_sendData(0x3C);

    st7735s_sendCommand(0xB4); // 点反转
    st7735s_sendData(0x03);

    st7735s_sendCommand(0xB0);
    st7735s_sendData(0x00);
    st7735s_sendData(0x18);

    /* Power Contrl - 电源配置 */
    st7735s_sendCommand(0xC0);  // Power Control 1
    st7735s_sendData(0x88);
    st7735s_sendData(0x08);
    st7735s_sendData(0x84);

    st7735s_sendCommand(0xC1);  // Power Control 2
    st7735s_sendData(0x69);

    st7735s_sendCommand(0xC2);  // Power Control 2
    st7735s_sendData(0x0D);
    st7735s_sendData(0x00);







    st7735s_sendCommand(0xC3); // 电源控制 4
    st7735s_sendData(0x8D);
    st7735s_sendData(0x2A);

    st7735s_sendCommand(0xC4); // 电源控制 5
    st7735s_sendData(0x8D);
    st7735s_sendData(0xEE);

    /* Memory Data Access Control - 显存数据访问方式 */
    st7735s_sendCommand(0x36);
    st7735s_sendData(0x00);

    //------------------------------------结束电源序列---------------------------------------------//
    st7735s_sendCommand(0xC5); // VCOM 设置
    st7735s_sendData(0x1A);

    //------------------------------------ST7735S Gamma 校正----------------------------------------//
    st7735s_sendCommand(0xE0); // 正极性 Gamma 校正
    st7735s_sendData(0x04);
    st7735s_sendData(0x22);
    st7735s_sendData(0x07);
    st7735s_sendData(0x0A);
    st7735s_sendData(0x2E);
    st7735s_sendData(0x30);
    st7735s_sendData(0x25);
    st7735s_sendData(0x2A);
    st7735s_sendData(0x28);
    st7735s_sendData(0x26);
    st7735s_sendData(0x2E);
    st7735s_sendData(0x3A);
    st7735s_sendData(0x00);
    st7735s_sendData(0x01);
    st7735s_sendData(0x03);
    st7735s_sendData(0x13);

    st7735s_sendCommand(0xE1); // 负极性 Gamma 校正
    st7735s_sendData(0x04);
    st7735s_sendData(0x16);
    st7735s_sendData(0x06);
    st7735s_sendData(0x0D);
    st7735s_sendData(0x2D);
    st7735s_sendData(0x26);
    st7735s_sendData(0x23);
    st7735s_sendData(0x27);
    st7735s_sendData(0x27);
    st7735s_sendData(0x25);
    st7735s_sendData(0x2D);
    st7735s_sendData(0x3B);
    st7735s_sendData(0x00);
    st7735s_sendData(0x01);
    st7735s_sendData(0x04);
    st7735s_sendData(0x13);
    //------------------------------------结束 Gamma 校正-------------------------------------------//

    st7735s_sendCommand(0x3A); // 设置颜色格式为 16 位 RGB565 模式
    st7735s_sendData(0x05);

    st7735s_sendCommand(0x29); // 开启显示

    // st7735s_RefreshAll(0xFFFF);
    st7735s_RefreshAll(0x3A);
}
