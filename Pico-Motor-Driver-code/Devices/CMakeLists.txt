# Search for all source files in the current directory
# and save the names to the DIR_Pico_Servo_Driver_SRCS variable
aux_source_directory(. DIR_Pico_Servo_Driver_SRCS)
aux_source_directory(./Sensor DIR_Pico_Servo_Driver_SRCS)
aux_source_directory(./Motors DIR_Pico_Servo_Driver_SRCS)
aux_source_directory(./Servo DIR_Pico_Servo_Driver_SRCS)
aux_source_directory(./Infrared-sensor DIR_Pico_Servo_Driver_SRCS)
aux_source_directory(./MazeMap DIR_Pico_Servo_Driver_SRCS)
aux_source_directory(./MazeSolver DIR_Pico_Servo_Driver_SRCS)
aux_source_directory(./MazeExplorer DIR_Pico_Servo_Driver_SRCS)
# aux_source_directory(./MazeMap DIR_Pico_Servo_Driver_SRCS)

include_directories(../lib/Config)

# Generate link library
add_library(Devices ${DIR_Pico_Servo_Driver_SRCS})
target_link_libraries(Devices PUBLIC Config)