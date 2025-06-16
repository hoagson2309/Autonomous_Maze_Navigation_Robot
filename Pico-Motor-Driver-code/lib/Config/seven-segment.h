#include "pico/stdlib.h"
#include <array>

class SevenSegment
{
public:
    SevenSegment();

    void set_number(uint number);
    void update();
    void display_number(uint number);
    void turn_off();

private:
    std::array<uint, 7> led_pins = {8, 9, 10, 11, 12, 13, 14};
    std::array<uint, 4> num_pins = {16, 17, 18, 19};
    uint8_t digits[4] = {0, 0, 0, 0};
    int index = 0;
};