#ifndef LCD_DISPLAY_H
#define LCD_DISPLAY_H

#include "pico/stdlib.h"

class LCD
{
public:
    LCD();

    void init();
    void clear();
    void print(const char *str);
    void print_wrapped(const char *str);
    void set_cursor(int col, int row);
    void set_backlight(bool on);

private:
    void send_command(uint8_t cmd);
    void send_data(uint8_t data);
    void send_byte(uint8_t byte);
    void send_nibble(uint8_t nibble);

    // Pin definitions - change these if needed

    // VSS - GND
    // VDD - 5V
    // VO - Potentiometer (GND/5V)
    // RW - GND
    // A - 3V3
    // K - resistor to LCD_BL
    static constexpr uint LCD_D4 = 2;
    static constexpr uint LCD_D5 = 3;
    static constexpr uint LCD_D6 = 4;
    static constexpr uint LCD_D7 = 5;
    static constexpr uint LCD_RS = 14;
    static constexpr uint LCD_E = 15;
    static constexpr uint LCD_BL = 16;
};

#endif
