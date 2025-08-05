cmake_minimum_required(VERSION 3.10)
project(cpp_demo VERSION 1.0.0 LANGUAGES CXX)

# Set C++ standard to 17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Add plugin system library directory
add_subdirectory(plugin_system_lib)

# Add source directory
add_subdirectory(src)

# Add plugins directory
add_subdirectory(plugins)

# Testing
enable_testing()
add_subdirectory(tests)

# Install configuration
include(GNUInstallDirs)
install(TARGETS cpp_demo DESTINATION ${CMAKE_INSTALL_BINDIR})
install(TARGETS plugin_system_lib DESTINATION ${CMAKE_INSTALL_LIBDIR})
install(FILES plugin_system_lib/plugin_system.h plugin_system_lib/concrete_plugin_manager.h DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
install(FILES include/example_plugin.h include/data_processor_plugin.h DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})