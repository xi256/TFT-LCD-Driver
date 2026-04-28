/**
 ****************************************************************************************************
 * @file        lcd.h
 * @author      ALIENTEK
 * @version     V1.2
 * @date        2023-05-31
 * @brief       2.8"/3.5"/4.3"/7" TFTLCD(MCU屏) 驱动代码
 *              支持的IC型号包括:ILI9341/NT35310/NT35510/SSD1963/ST7789/ST7796/ILI9806 等
 *
 * @license     Copyright (c) 2020-2032, 广州市星翼电子科技有限公司
 ****************************************************************************************************
 */

#ifndef __LCD_H
#define __LCD_H

#include "stdlib.h"
#include "stm32f1xx_hal.h"

/******************************************************************************************/
/* LCD RST/WR/RD/BL/CS/RS 引脚定义
 * LCD_D0~D15,如果使用的是阿波罗STM32F767开发板或STM32F103开发板,不必设置这个宏,直接在lcd_init
 * 函数里面修改.LCD驱动需要占用6个IO口, 另外LCD驱动芯片的寄存器操作需要占用D0~D15,共16个IO口.
 */

#define LCD_BL_GPIO_PORT                GPIOC
#define LCD_BL_GPIO_PIN                 GPIO_PIN_10

#define LCD_WR_GPIO_PORT                GPIOC
#define LCD_WR_GPIO_PIN                 GPIO_PIN_7

#define LCD_RD_GPIO_PORT                GPIOC
#define LCD_RD_GPIO_PIN                 GPIO_PIN_6

#define LCD_CS_GPIO_PORT                GPIOC
#define LCD_CS_GPIO_PIN                 GPIO_PIN_9

#define LCD_RS_GPIO_PORT                GPIOC
#define LCD_RS_GPIO_PIN                 GPIO_PIN_8

#define LCD_DATA_GPIO_PORT              GPIOB
#define LCD_DATA_GPIO_PIN               GPIO_PIN_All

/* LCD 引脚控制宏定义 */
#define LCD_BL(x)       HAL_GPIO_WritePin(LCD_BL_GPIO_PORT, LCD_BL_GPIO_PIN, (GPIO_PinState)(x))      /* BL控制 */
#define LCD_WR(x)       HAL_GPIO_WritePin(LCD_WR_GPIO_PORT, LCD_WR_GPIO_PIN, (GPIO_PinState)(x))       /* WR控制 */
#define LCD_RD(x)       HAL_GPIO_WritePin(LCD_RD_GPIO_PORT, LCD_RD_GPIO_PIN, (GPIO_PinState)(x))       /* RD控制 */
#define LCD_CS(x)       HAL_GPIO_WritePin(LCD_CS_GPIO_PORT, LCD_CS_GPIO_PIN, (GPIO_PinState)(x))       /* CS控制 */
#define LCD_RS(x)       HAL_GPIO_WritePin(LCD_RS_GPIO_PORT, LCD_RS_GPIO_PIN, (GPIO_PinState)(x))       /* RS控制 */

#define LCD_DATA_OUT(x) LCD_DATA_GPIO_PORT->ODR = x                                                    /* 数据输出 */
#define LCD_DATA_IN     LCD_DATA_GPIO_PORT->IDR                                                        /* 数据输入 */

/* LCD写数据宏 - 用于lcd.c中的高速数据写入 */
#define lcd_wr_data(data) \
    { \
        LCD_RS(1); \
        LCD_CS(0); \
        LCD_DATA_OUT(data); \
        LCD_WR(0); \
        LCD_WR(1); \
        LCD_CS(1); \
    }

/******************************************************************************************/

/* LCD 重要参数结构体 */
typedef struct
{
    uint16_t width;     /* LCD 宽度 */
    uint16_t height;    /* LCD 高度 */
    uint16_t id;        /* LCD ID */
    uint8_t dir;        /* 横屏/竖屏方向:0,竖屏;1,横屏 */
    uint16_t wramcmd;   /* 开始写gram指令 */
    uint16_t setxcmd;   /* 设置x坐标指令 */
    uint16_t setycmd;   /* 设置y坐标指令 */
} _lcd_dev;

/* LCD参数 */
extern _lcd_dev lcddev; /* 记录LCD重要参数 */

/* LCD画笔颜色和背景颜色 */
extern uint32_t  g_point_color;     /* 默认画笔颜色 */
extern uint32_t  g_back_color;      /* 背景颜色.默认为白色 */

/******************************************************************************************/
/* LCD扫描方向和颜色定义 */

/* 扫描方向定义 */
#define L2R_U2D         0           /* 从左到右,从上到下 */
#define L2R_D2U         1           /* 从左到右,从下到上 */
#define R2L_U2D         2           /* 从右到左,从上到下 */
#define R2L_D2U         3           /* 从右到左,从下到上 */

#define U2D_L2R         4           /* 从上到下,从左到右 */
#define U2D_R2L         5           /* 从上到下,从右到左 */
#define D2U_L2R         6           /* 从下到上,从左到右 */
#define D2U_R2L         7           /* 从下到上,从右到左 */

#define DFT_SCAN_DIR    L2R_U2D     /* 默认的扫描方向 */

/* 用户自定义颜色 */
#define WHITE           0xFFFF      /* 白色 */
#define BLACK           0x0000      /* 黑色 */
#define RED             0xF800      /* 红色 */
#define GREEN           0x07E0      /* 绿色 */
#define BLUE            0x001F      /* 蓝色 */
#define MAGENTA         0XF81F      /* 品红色/粉红色 = BLUE + RED */
#define YELLOW          0XFFE0      /* 黄色 = GREEN + RED */
#define CYAN            0X07FF      /* 青色 = GREEN + BLUE */

/* 非常用颜色定义 */
#define BROWN           0XBC40      /* 棕色 */
#define BRRED           0XFC07      /* 红棕色 */
#define GRAY            0X8430      /* 灰色 */
#define DARKBLUE        0X01CF      /* 深蓝色 */
#define LIGHTBLUE       0X7D7C      /* 浅蓝色 */
#define GRAYBLUE        0X5458      /* 灰蓝色 */
#define LIGHTGREEN      0X841F      /* 浅绿色 */
#define LGRAY           0XC618      /* 浅灰色(PANNEL),属于膜颜色 */
#define LGRAYBLUE       0XA651      /* 浅蓝灰色(中间层的颜色) */
#define LBBLUE          0X2B12      /* 浅蓝灰色(选择项目的背景颜色) */

/******************************************************************************************/
/* SSD1963 LCD相关参数配置(一般不用修改) */

/* LCD分辨率设置 */
#define SSD_HOR_RESOLUTION      800     /* LCD水平分辨率 */
#define SSD_VER_RESOLUTION      480     /* LCD垂直分辨率 */

/* LCDTiming参数设置 */
#define SSD_HOR_PULSE_WIDTH     1       /* 水平脉宽 */
#define SSD_HOR_BACK_PORCH      46      /* 水平前廊 */
#define SSD_HOR_FRONT_PORCH     210     /* 水平后廊 */

#define SSD_VER_PULSE_WIDTH     1       /* 垂直脉宽 */
#define SSD_VER_BACK_PORCH      23      /* 垂直前廊 */
#define SSD_VER_FRONT_PORCH     22      /* 垂直前廊 */

/* 计算相关参数 */
#define SSD_HT          (SSD_HOR_RESOLUTION + SSD_HOR_BACK_PORCH + SSD_HOR_FRONT_PORCH)
#define SSD_HPS         (SSD_HOR_BACK_PORCH)
#define SSD_VT          (SSD_VER_RESOLUTION + SSD_VER_BACK_PORCH + SSD_VER_FRONT_PORCH)
#define SSD_VPS         (SSD_VER_BACK_PORCH)

/******************************************************************************************/
/* 导出函数 */

void lcd_wr_xdata(uint16_t data);                   /* LCD写数据 */
void lcd_wr_regno(volatile uint16_t regno);         /* LCD写寄存器地址/指令 */
void lcd_write_reg(uint16_t regno, uint16_t data);  /* LCD写寄存器值 */

void lcd_init(void);                        /* 初始化LCD */
void lcd_display_on(void);                  /* 开启显示 */
void lcd_display_off(void);                 /* 关闭显示 */
void lcd_scan_dir(uint8_t dir);             /* 调整LCD扫描方式 */
void lcd_display_dir(uint8_t dir);          /* 设置LCD显示方向 */
void lcd_ssd_backlight_set(uint8_t pwm);    /* SSD1963 背光设置 */

void lcd_write_ram_prepare(void);                           /* 开始写GRAM */
void lcd_set_cursor(uint16_t x, uint16_t y);                /* 设置光标位置 */
uint32_t lcd_read_point(uint16_t x, uint16_t y);            /* 读取颜色(32位颜色,兼容LTDC) */
void lcd_draw_point(uint16_t x, uint16_t y, uint32_t color);/* 画点(32位颜色,兼容LTDC) */

void lcd_clear(uint16_t color);                                                             /* LCD清屏 */
void lcd_fill_circle(uint16_t x, uint16_t y, uint16_t r, uint16_t color);                   /* 填充圆 */
void lcd_draw_circle(uint16_t x0, uint16_t y0, uint8_t r, uint16_t color);                  /* 画圆 */
void lcd_draw_hline(uint16_t x, uint16_t y, uint16_t len, uint16_t color);                  /* 画水平线 */
void lcd_set_window(uint16_t sx, uint16_t sy, uint16_t width, uint16_t height);             /* 设置窗口 */
void lcd_fill(uint16_t sx, uint16_t sy, uint16_t ex, uint16_t ey, uint32_t color);          /* 颜色填充(32位颜色,兼容LTDC) */
void lcd_color_fill(uint16_t sx, uint16_t sy, uint16_t ex, uint16_t ey, uint16_t *color);   /* 颜色填充 */
void lcd_draw_line(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2, uint16_t color);     /* 画直线 */
void lcd_draw_rectangle(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2, uint16_t color);/* 画矩形 */

void lcd_show_char(uint16_t x, uint16_t y, char chr, uint8_t size, uint8_t mode, uint16_t color);                       /* 显示一个字符 */
void lcd_show_num(uint16_t x, uint16_t y, uint32_t num, uint8_t len, uint8_t size, uint16_t color);                     /* 显示数字 */
void lcd_show_xnum(uint16_t x, uint16_t y, uint32_t num, uint8_t len, uint8_t size, uint8_t mode, uint16_t color);      /* 扩展显示数字 */
void lcd_show_string(uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint8_t size, char *p, uint16_t color);   /* 显示字符串 */

void lcd_test(void);                        /* LCD测试函数 */

#endif
