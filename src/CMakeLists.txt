# Source directory CMakeLists.txt

# Add executable
add_executable(cpp_demo main.cpp example_plugin.cpp data_processor_plugin.cpp)

# Link with plugin system library
target_link_libraries(cpp_demo plugin_system_lib)

# Link with dl library for dynamic loading
target_link_libraries(cpp_demo dl)

# Include directories
target_include_directories(cpp_demo
    PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../include
    PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../plugin_system_lib
)

# Find and link required packages
find_package(Threads REQUIRED)
target_link_libraries(cpp_demo Threads::Threads)