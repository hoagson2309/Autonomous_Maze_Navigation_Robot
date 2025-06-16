#include "seven-segment.h"

SevenSegment::SevenSegment()
{
    for (auto pin : led_pins)
    {
        gpio_init(pin);
        gpio_set_dir(pin, GPIO_OUT);
        gpio_put(pin, 0);
    }
    for (auto pin : num_pins)
    {
        gpio_init(pin);
        gpio_set_dir(pin, GPIO_OUT);
        gpio_put(pin, 1);
    }
}

void SevenSegment::set_number(uint number)
{
    if (number > 9999)
        number = 9999;
    digits[0] = number / 1000 % 10;
    digits[1] = number / 100 % 10;
    digits[2] = number / 10 % 10;
    digits[3] = number % 10;
}

void SevenSegment::update()
{
    for (auto pin : num_pins)
    {
        gpio_put(pin, 1);
    }
    gpio_put(num_pins[index], 0);
    display_number(digits[index]);
    index = (index + 1) % 4;
}

void SevenSegment::display_number(uint number)
{
    if (number > 9)
        return;
    static const uint pattern[] = {
        0b00111111, 0b00000110, 0b01011011, 0b01001111, 0b01100110,
        0b01101101, 0b01111101, 0b00000111, 0b01111111, 0b01101111};
    for (int i = 0; i < 7; ++i)
    {
        gpio_put(led_pins[i], pattern[number] & (1 << i));
    }
}

void SevenSegment::turn_off()
{
    for (auto pin : num_pins)
        gpio_put(pin, 1);
    for (auto pin : led_pins)
        gpio_put(pin, 1);
}