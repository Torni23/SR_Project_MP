#include "lcd_control.h"

//const uint8_t seg[3][4] = {
//    { 4, 23, 22,  3},
//    { 6, 13, 12,  5},
//    {15, 29, 28, 14}
//};
//const uint8_t font[10] = {
//    0x5F, 0x42, 0xF5, 0x67, 0xEA, 0xAF, 0xBF, 0x46, 0xFF, 0xEF
//};
//
//void LCD_ShowInt(uint32_t dpi_value)
//{
//    uint32_t com[2] = {0, 0};
//
//    for (int pos = 2; pos >= 0; pos--)
//    {
//        uint8_t digit_font = font[dpi_value % 10U];
//        for (int line = 0; line < 4; line++)
//        {
//            if ((digit_font >> (line + 4)) & 1U)
//            	com[0] = com[0] | (1U << seg[pos][line]);
//            if ((digit_font >> line) & 1U)
//            	com[1] = com[1] | (1U << seg[pos][line]);
//        }
//        dpi_value /= 10U;
//        if (dpi_value == 0U) break;
//    }
//
//    HAL_LCD_Write(&hlcd, LCD_RAM_REGISTER0, 0x0U, com[0]);
//    HAL_LCD_Write(&hlcd, LCD_RAM_REGISTER2, 0x0U, com[1]);
//    HAL_LCD_UpdateDisplayRequest(&hlcd);
//}


//////////////


const uint8_t seg[6][4] = {
    { 4, 23, 22,  3},
	{ 6, 13, 12,  5},
	{15, 29, 28, 14},
    {31, 33, 32, 30},
	{35, 25, 24, 34},
	{17,  8,  9, 26}
};

const uint8_t num_font[10] = {0x5F, 0x42, 0xF5, 0x67, 0xEA, 0xAF, 0xBF, 0x46, 0xFF, 0xEF};

const uint8_t dpi_font[3] = {0xF3, 0xFC, 0x18};

void LCD_ShowDPI(uint32_t dpi_value)
{
    uint64_t com[2] = {0, 0};

    for (int pos = 0; pos < 3; pos++)
    {
        uint8_t letter_font = dpi_font[pos];
        for (int line = 0; line < 4; line++)
        {
            if ((letter_font >> (line + 4)) & 1U)
                com[0] |= 1ULL << seg[pos][line];
            if ((letter_font >> line) & 1U)
                com[1] |= 1ULL << seg[pos][line];
        }
    }

    for (int pos = 5; pos >= 3; pos--)
    {
        uint8_t digit_font = num_font[dpi_value % 10U];
        for (int line = 0; line < 4; line++)
        {
            if ((digit_font >> (line + 4)) & 1U)
                com[0] |= 1ULL << seg[pos][line];
            if ((digit_font >> line) & 1U)
                com[1] |= 1ULL << seg[pos][line];
        }
        dpi_value /= 10U;
        if (dpi_value == 0U) break;
    }

    HAL_LCD_Write(&hlcd, LCD_RAM_REGISTER0, 0x0U,        (uint32_t)com[0]);
    HAL_LCD_Write(&hlcd, LCD_RAM_REGISTER1, 0xFFFFFFF0U, (uint32_t)(com[0] >> 32));
    HAL_LCD_Write(&hlcd, LCD_RAM_REGISTER2, 0x0U,        (uint32_t)com[1]);
    HAL_LCD_Write(&hlcd, LCD_RAM_REGISTER3, 0xFFFFFFF0U, (uint32_t)(com[1] >> 32));
    HAL_LCD_UpdateDisplayRequest(&hlcd);
}
