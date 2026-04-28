/**
 ****************************************************************************************************
 * @file        lcd_test.c
 * @author      ALIENTEK
 * @version     V1.0
 * @date        2024-04-28
 * @brief       LCD测试代码
 *
 * @license     Copyright (c) 2020-2032, 广州市星翼电子科技有限公司
 ****************************************************************************************************
 */

#include "./BSP/LCD/lcd.h"

/**
 * @brief       LCD测试主函数
 * @param       无
 * @retval      无
 */
void lcd_test(void)
{
    /* 初始化LCD */
    lcd_init();

    /* 清屏为白色 */
    lcd_clear(WHITE);

    /* 显示字符串测试 */
    lcd_show_string(10, 10, 240, 320, 24, "STM32 LCD Test", RED);
    lcd_show_string(10, 50, 240, 320, 16, "CubeIDE HAL Driver", BLUE);

    /* 显示数字测试 */
    lcd_show_num(10, 80, 12345, 5, 16, GREEN);

    /* 画线测试 */
    lcd_draw_line(10, 100, 200, 100, RED);    /* 水平线 */
    lcd_draw_line(10, 100, 10, 200, BLUE);   /* 垂直线 */

    /* 画矩形测试 */
    lcd_draw_rectangle(50, 120, 150, 200, MAGENTA);

    /* 画圆测试 */
    lcd_draw_circle(100, 280, 30, YELLOW);

    /* 填充圆测试 */
    lcd_fill_circle(180, 280, 20, CYAN);

    /* 画点测试 */
    lcd_draw_point(50, 50, BLACK);

    /* 颜色填充区域测试 */
    lcd_fill(10, 220, 100, 250, RED);
    lcd_fill(110, 220, 200, 250, GREEN);

    /* 结束等待 */
    while(1);
}
