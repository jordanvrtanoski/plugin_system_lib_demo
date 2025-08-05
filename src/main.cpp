#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <memory>
#include <optional>

// Include project headers
#include "plugin_system.h"
#include "example_plugin.h"
#include "data_processor_plugin.h"

// Inline variable to demonstrate C++17 features
inline const char* project_version = "1.0.0";

// Function to demonstrate std::optional
std::optional<std::string> getName() {
    return "C++17 Dynamic Library Plugin Demo";
}

int main() {
    std::cout << "C++ 17 Plugin System Demo" << std::endl;
    std::cout << "=========================" << std::endl;

    // Demonstrate C++17 features
    
    // 1. Structured bindings
    auto [min, max] = std::minmax({1, 2, 3, 4, 5});
    std::cout << "Min: " << min << ", Max: " << max << std::endl;
        
    // 3. Inline variables
    std::cout << "Project version: " << project_version << std::endl;
    
    // 4. Using std::optional
    std::optional<std::string> name = getName();
    if (name) {
        std::cout << "Name: " << *name << std::endl;
    } else {
        std::cout << "No name provided" << std::endl;
    }
    
    // Demonstrate Plugin System
    std::cout << "\nDemonstrating Plugin System" << std::endl;
    std::cout << "==========================" << std::endl;
    
    // Get the plugin manager singleton
    auto& pluginManager = PluginManager::getInstance();
    
    // List all registered plugins (they are already registered automatically)
    pluginManager.listPlugins();
    
    // Execute plugins
    std::cout << "\nExecuting plugins:" << std::endl;
    pluginManager.executePlugin("ExamplePlugin");
    pluginManager.executePlugin("DataProcessorPlugin");
    
    // Try to execute a non-existent plugin
    pluginManager.executePlugin("NonExistentPlugin");
    
    // Unregister a plugin
    std::cout << "\nUnregistering ExamplePlugin:" << std::endl;
    pluginManager.unregisterPlugin("ExamplePlugin");
    pluginManager.listPlugins();
    
    // Load plugins from shared library
    std::cout << "\nLoading plugins from shared library" << std::endl;
    std::cout << "===================================" << std::endl;
    
    // Load plugins using the PluginManager
    if (pluginManager.loadPluginsFromLibrary("./plugins/libplugin_lib.so")) {
        // List all plugins after loading from shared library
        std::cout << "\nAll plugins after loading from shared library:" << std::endl;
        pluginManager.listPlugins();
        
        // Execute plugins from shared library
        std::cout << "\nExecuting plugins from shared library:" << std::endl;
        pluginManager.executePlugin("PluginApp1");
        pluginManager.executePlugin("PluginApp2");
        
        // Unload the shared library
        pluginManager.unloadLibrary("./plugins/libplugin_lib.so");
    }
    
    return 0;
}