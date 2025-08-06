# Plugins directory CMakeLists.txt

# Add shared library for basic plugins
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

# Add separate shared library for configurable plugin builder
add_library(configurable_plugin_builder_lib SHARED
    configurable_plugin.cpp
    configurable_plugin_builder.cpp
    builder_plugin_loader.cpp
)

# Include directories for builder library
target_include_directories(configurable_plugin_builder_lib
    PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/../include
    PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}
)

# Link with required libraries for builder library
target_link_libraries(configurable_plugin_builder_lib Threads::Threads)
target_link_libraries(configurable_plugin_builder_lib plugin_system_lib)

# Set output directory for the builder shared library
set_target_properties(configurable_plugin_builder_lib PROPERTIES
    LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/plugins
)