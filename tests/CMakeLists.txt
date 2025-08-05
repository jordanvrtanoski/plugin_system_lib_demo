# Tests directory CMakeLists.txt

# Add test executable
add_executable(test_runner test_main.cpp)

# Link with the plugin system library
target_link_libraries(test_runner plugin_system_lib)

# Include directories
target_include_directories(test_runner
    PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../include
    PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../plugin_system_lib
)

# Add test to CTest
add_test(NAME basic_test COMMAND test_runner)