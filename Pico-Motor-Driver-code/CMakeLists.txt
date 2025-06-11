cmake_minimum_required(VERSION 3.12)
include(pico_sdk_import.cmake)
project(Pico_ePaper_Code)
add_compile_options(-Wall -Wextra -Werror)
pico_sdk_init()

# Add compilation subdirectory
add_subdirectory(lib/Config)
add_subdirectory(Devices)

# Add header file directory
include_directories(./lib/Config)
include_directories(./Devices/Motors)
include_directories(./Devices/Sensor)
include_directories(./Devices/Servo)
include_directories(./Devices/Infrared-sensor)
include_directories(./Devices/MazeSolver)
include_directories(./Devices/MazeExplorer)
include_directories(./Devices/MazeMap)
include_directories(./Devices/Maze_)

# Generate executable file
add_executable(main main.cpp)

# enable usb output, disable uart output
pico_enable_stdio_usb(main 1)
pico_enable_stdio_uart(main 0)

# create map/bin/hex/uf2 file etc.
pico_add_extra_outputs(main)

target_link_libraries(main Config Devices pico_stdlib hardware_i2c hardware_spi hardware_pwm hardware_adc)
