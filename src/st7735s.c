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
    uint8_t dataL = (uint8_t)(data & 0xFF);


    ST7735S_NSS_L;  // 拉低片选 - 开始通讯
    ST7735S_DC_H;   // 拉高 DC 代表的是数据
    // 先发送高字节，再发送低字节
    HAL_SPI_Transmit(&hspi1, &dataH, 1, 0xFFFF);
    HAL_SPI_Transmit(&hspi1, &dataL, 1, 0xFFFF);
    ST7735S_NSS_H;  // 拉高片选 - 结束通讯
}

void st7735s_write_address(uint8_t xStart, uint8_t xEnd, uint8_t yStart, uint8_t yEnd) {
    st7735s_sendCommand(0x2A);  // Cloumn Address Set
    st7735s_sendData(0x00);
    st7735s_sendData(xStart);
    st7735s_sendData(0x00);
    st7735s_sendData(xEnd);

    st7735s_sendCommand(0x2B);  // Row Address Set
    st7735s_sendData(0x00);
    st7735s_sendData(yStart);
    st7735s_sendData(0x00);
    st7735s_sendData(yEnd);

    st7735s_sendCommand(0x2C);
}

/* PUBLIC FUNCTION */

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

/*
 * @brief 	在指定坐标绘制一个正方形
 * @param	uint8_t x       x 坐标_左上角
 * @param	uint8_t y       y 坐标_左上角
 * @param	uint8_t len     len 正方形边长
 * @param   uint16_t color  填充颜色
 *
 * @return  void
*/
void st7735s_drawBlock(uint8_t x, uint8_t y, uint8_t len, uint16_t color) {
    st7735s_write_address(x, x + len - 1, y, y + len - 1);
    for (int i = 0; i < len; i++) {
        for (int j = 0; j < len; j++) {
            st7735s_sendu16Data(color);
        }
    }
}

/*
 * @brief 	在指定坐标绘制一个点
 * @param	uint8_t x       x 坐标
 * @param	uint8_t y       y 坐标
 * @param   uint16_t color  填充颜色
 *
 * @return  void
*/
void st7735s_drawPoint(uint8_t x, uint8_t y, uint16_t color) {
    st7735s_write_address(x, x, y, y );
    st7735s_sendu16Data(color);
}

void st7735sInit(void) {
    //------------------------------------发送复位信号----------------------------------------------//
    st7735s_sendResetSignal();

    /* 退出睡眠模式 */
    st7735s_sendCommand(0x11);
    HAL_Delay(120);

    /* Frame Rate Control - 帧率控制 */
    st7735s_sendCommand(0xB1);  // Frame Rate Control - In normal Mode/Full colors
    st7735s_sendData(0x05);
    st7735s_sendData(0x3C);
    st7735s_sendData(0x3C);

    st7735s_sendCommand(0xB2);  // Frame Rate Control - In Idle mode/8 - colors
    st7735s_sendData(0x05);
    st7735s_sendData(0x3C);
    st7735s_sendData(0x3C);

    st7735s_sendCommand(0xB3);  // Frame Rate Control - In Partial mdoe/full colors
    st7735s_sendData(0x05);
    st7735s_sendData(0x3C);
    st7735s_sendData(0x3C);

    /* Display Inversion Control - 显示反转控制 */
    st7735s_sendCommand(0xB4);
    st7735s_sendData(0x00);

    /* Power Contrl - 电源配置 */
    st7735s_sendCommand(0xC0);  // Power Control 1
    st7735s_sendData(0x88);
    st7735s_sendData(0x08);
    st7735s_sendData(0x84);

    st7735s_sendCommand(0xC1);  // Power Control 2
    st7735s_sendData(0x69);

    st7735s_sendCommand(0xC2);  // Power Control 3
    st7735s_sendData(0x1B);
    st7735s_sendData(0x40);

    st7735s_sendCommand(0xC3);  // Power Control 4
    st7735s_sendData(0x1B);
    st7735s_sendData(0x40);

    st7735s_sendCommand(0xC4);  // Power Control 5
    st7735s_sendData(0x1B);
    st7735s_sendData(0x40);

    st7735s_sendCommand(0xC5);  // VCOM Voltage
    st7735s_sendData(0x1F);

    /* Memory Data Access Control - 显存数据访问方式 */
    st7735s_sendCommand(0x36);
    // st7735s_sendData(0x00); // 无翻转
    st7735s_sendData(0xC0); // 上下左右翻转

    /* Gamma Correction Characteristics Setting - Gamma 矫正设置 */
    st7735s_sendCommand(0xE0);  // 正极性 Gamma 校正
    st7735s_sendData(0x20);     // VRF0P = 0x20
    st7735s_sendData(0x00);     // SELV0P = 0x00
    st7735s_sendData(0x02);     // SELV1P = 0x02
    st7735s_sendData(0x04);     // SELV2P = 0x04
    st7735s_sendData(0x08);     // SELV3P = 0x08
    st7735s_sendData(0x0E);     // SELV4P = 0x0E
    st7735s_sendData(0x12);     // SELV5P = 0x12
    st7735s_sendData(0x1A);     // SELV6P = 0x1A
    st7735s_sendData(0x24);     // SELV7P = 0x24
    st7735s_sendData(0x2A);     // SELV8P = 0x2A
    st7735s_sendData(0x30);     // SELV9P = 0x30
    st7735s_sendData(0x36);     // SELV10P = 0x36
    st7735s_sendData(0x3C);     // SELV11P = 0x3C
    st7735s_sendData(0x3F);     // SELV12P = 0x3F
    st7735s_sendData(0x00);     // SELV13P = 0x00
    st7735s_sendData(0x00);     // SELV14P = 0x00

    st7735s_sendCommand(0xE1);  // 负极性 Gamma 校正
    st7735s_sendData(0x04);     // VRF0N
    st7735s_sendData(0x16);     // SELV0N
    st7735s_sendData(0x06);     // SELV1N
    st7735s_sendData(0x0D);     // SELV2N
    st7735s_sendData(0x2D);     // SELV3N
    st7735s_sendData(0x26);     // SELV4N
    st7735s_sendData(0x23);     // SELV5N
    st7735s_sendData(0x27);     // SELV6N
    st7735s_sendData(0x27);     // SELV7N
    st7735s_sendData(0x25);     // SELV8N
    st7735s_sendData(0x2D);     // SELV9N
    st7735s_sendData(0x3B);     // SELV10N
    st7735s_sendData(0x02);     // SELV11N
    st7735s_sendData(0x03);     // SELV12N
    st7735s_sendData(0x06);     // SELV13N
    st7735s_sendData(0x13);     // SELV14N

    /* Interface Pixel Format - 接口像素格式 */
    st7735s_sendCommand(0x3A);
    st7735s_sendData(0x05);

    /* Display ON - 开启显示*/
    st7735s_sendCommand(0x29);

    st7735s_RefreshAll(0xFFFF);
    // st7735s_RefreshAll(0x8426);

}