cmake_minimum_required(VERSION 3.16)
project(custom_buildroot_media_kiosk_system LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_library(kiosk_image_core
  src/KioskImage.cpp
)
target_include_directories(kiosk_image_core PUBLIC include)
target_compile_options(kiosk_image_core PRIVATE -Wall -Wextra -Wpedantic)

add_executable(${PROJECT_NAME} src/main.cpp)
target_link_libraries(${PROJECT_NAME} PRIVATE kiosk_image_core)
target_compile_options(${PROJECT_NAME} PRIVATE -Wall -Wextra -Wpedantic)

add_executable(kiosk_image_tests tests/KioskImageTests.cpp)
target_link_libraries(kiosk_image_tests PRIVATE kiosk_image_core)
target_compile_options(kiosk_image_tests PRIVATE -Wall -Wextra -Wpedantic)
add_test(NAME kiosk_image_tests COMMAND kiosk_image_tests)
