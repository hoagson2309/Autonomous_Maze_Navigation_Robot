#include "lcd.h"

LCD::LCD()
{
    // Initialize pins as outputs
    gpio_init(LCD_D4);
    gpio_set_dir(LCD_D4, GPIO_OUT);

    gpio_init(LCD_D5);
    gpio_set_dir(LCD_D5, GPIO_OUT);

    gpio_init(LCD_D6);
    gpio_set_dir(LCD_D6, GPIO_OUT);

    gpio_init(LCD_D7);
    gpio_set_dir(LCD_D7, GPIO_OUT);

    gpio_init(LCD_RS);
    gpio_set_dir(LCD_RS, GPIO_OUT);

    gpio_init(LCD_E);
    gpio_set_dir(LCD_E, GPIO_OUT);

    gpio_init(LCD_BL);
    gpio_set_dir(LCD_BL, GPIO_OUT);
    gpio_put(LCD_BL, 1);
}

void LCD::send_nibble(uint8_t nibble)
{
    gpio_put(LCD_D4, (nibble >> 0) & 1);
    gpio_put(LCD_D5, (nibble >> 1) & 1);
    gpio_put(LCD_D6, (nibble >> 2) & 1);
    gpio_put(LCD_D7, (nibble >> 3) & 1);
    gpio_put(LCD::LCD_E, 1);
    sleep_us(1);
    gpio_put(LCD::LCD_E, 0);
    sleep_us(50);
}

void LCD::send_byte(uint8_t byte)
{
    send_nibble(byte >> 4);   // Send upper nibble
    send_nibble(byte & 0x0F); // Send lower nibble
}

void LCD::send_command(uint8_t cmd)
{
    gpio_put(LCD_RS, 0);
    send_byte(cmd);
    sleep_us(2000); // Commands need delay
}

void LCD::send_data(uint8_t data)
{
    gpio_put(LCD_RS, 1);
    send_byte(data);
    sleep_us(50);
}

void LCD::init()
{
    // Wait for LCD to power up
    sleep_ms(50);

    // Function set: 4-bit mode
    gpio_put(LCD_RS, 0);
    send_nibble(0x03);
    sleep_ms(5);
    send_nibble(0x03);
    sleep_us(150);
    send_nibble(0x03);
    sleep_us(150);
    send_nibble(0x02); // Set to 4-bit mode

    // Function set: 4-bit, 2 lines, 5x8 dots
    send_command(0x28);
    // Display ON, cursor OFF, blink OFF
    send_command(0x0C);
    // Clear display
    clear();
    // Entry mode set: increment cursor, no shift
    send_command(0x06);
}

void LCD::clear()
{
    send_command(0x01); // Clear display command
    sleep_ms(2);        // This command takes longer
}

void LCD::print(const char *str)
{
    while (*str)
    {
        send_data(*str++);
    }
}

void LCD::set_cursor(int col, int row)
{
    static const uint8_t row_offsets[] = {0x00, 0x40, 0x14, 0x54};
    if (row > 3)
        row = 3; // Limit to 4 rows max
    send_command(0x80 | (col + row_offsets[row]));
}

void LCD::print_wrapped(const char *str)
{
    int col = 0;
    int row = 0;
    while (*str)
    {
        set_cursor(col, row);
        send_data(*str++);
        col++;
        if (col >= 16)
        { // assuming 16 chars width, adjust if needed
            col = 0;
            row++;
            if (row > 1)
                row = 0; // assuming 2 lines, adjust if needed
        }
    }
}

void LCD::set_backlight(bool on)
{
    gpio_put(LCD_BL, on);
}
