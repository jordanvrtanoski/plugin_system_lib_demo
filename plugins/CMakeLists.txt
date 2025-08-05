# Plugins directory CMakeLists.txt

# Add shared library for plugins
add_library(plugin_lib SHARED 
    plugin_app1.cpp
    plugin_app2.cpp
    plugin_loader.cpp
)

# Include directories
target_include_directories(plugin_lib
    PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/../include
    PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}
)

# Link with required libraries
find_package(Threads REQUIRED)
target_link_libraries(plugin_lib Threads::Threads)

# Link with plugin system library
target_link_libraries(plugin_lib plugin_system_lib)

# Set output directory for the shared library
set_target_properties(plugin_lib PROPERTIES
    LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/plugins
)