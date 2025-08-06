#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <memory>
#include <optional>
#include <dlfcn.h>

// Include project headers
#include "plugin_system.h"
#include "example_plugin.h"
#include "data_processor_plugin.h"
#include "plugin_factory_manager.h"
#include "plugin_config.h"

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
    bool libraryLoaded = pluginManager.loadPluginsFromLibrary("./plugins/libplugin_lib.so");
    if (libraryLoaded) {
        // List all plugins after loading from shared library
        std::cout << "\nAll plugins after loading from shared library:" << std::endl;
        pluginManager.listPlugins();
        
        // Check if ConfigurablePluginBuilder is registered
        auto builder = pluginManager.getPlugin("ConfigurablePluginBuilder");
        if (builder) {
            std::cout << "ConfigurablePluginBuilder found in PluginManager!" << std::endl;
        } else {
            std::cout << "ConfigurablePluginBuilder NOT found in PluginManager!" << std::endl;
        }
        
        // Execute plugins from shared library
        std::cout << "\nExecuting plugins from shared library:" << std::endl;
        pluginManager.executePlugin("PluginApp1");
        pluginManager.executePlugin("PluginApp2");
        
        // The ConfigurablePluginBuilder should be automatically registered as a plugin
        // when the shared library is loaded, so we don't need to manually register it
        
        // Note: We won't unload the library yet since we need it for the factory demo
    }
    
    // Demonstrate Builder and Factory Pattern with Shared Library
    std::cout << "\nDemonstrating Builder and Factory Pattern with Shared Library" << std::endl;
    std::cout << "=============================================================" << std::endl;
    
    // Get the plugin factory manager singleton
    auto& factoryManager = PluginSystem::PluginFactoryManager::getInstance();
    
    // Load builders from separate shared library
    bool builderLibraryLoaded = factoryManager.loadBuildersFromLibrary("./plugins/libconfigurable_plugin_builder_lib.so");
    if (builderLibraryLoaded) {
        // The ConfigurablePluginBuilder should be registered
        std::cout << "\nAvailable builders in factory:" << std::endl;
        factoryManager.listRegisteredBuilders();
        
        // Create a configuration for the plugin
        PluginSystem::PluginConfig config;
        config.setParameter("name", std::string("MyCustomPlugin"));
        config.setParameter("message", std::string("Hello from configurable plugin in shared library!"));
        config.setParameter("priority", 42);
        
        // Create a plugin instance using the factory
        try {
            std::cout << "\nCreating plugin using factory pattern from shared library:" << std::endl;
            auto configurablePlugin = factoryManager.createPlugin("ConfigurablePlugin", config);
            
            // Execute the created plugin
            configurablePlugin->execute();
            
            // Create another plugin with different configuration
            PluginSystem::PluginConfig config2;
            config2.setParameter("name", std::string("HighPriorityPlugin"));
            config2.setParameter("message", std::string("This is a high priority plugin from shared library!"));
            config2.setParameter("priority", 95);
            
            auto highPriorityPlugin = factoryManager.createPlugin("ConfigurablePlugin", config2);
            highPriorityPlugin->execute();
            
            std::cout << "\nSuccessfully created and executed plugins using factory pattern!" << std::endl;
            // Try to create a plugin with invalid configuration
            PluginSystem::PluginConfig invalidConfig;
            invalidConfig.setParameter("name", std::string("InvalidPlugin"));
            // Missing required "message" and "priority" parameters
            
            std::cout << "\nAttempting to create plugin with invalid configuration:" << std::endl;
            auto invalidPlugin = factoryManager.createPlugin("ConfigurablePlugin", invalidConfig);
        } catch (const std::exception& e) {
            std::cout << "Expected error: " << e.what() << std::endl;
        }
        
        // Finally, unload the builder library
        factoryManager.unloadBuilderLibrary("./plugins/libconfigurable_plugin_builder_lib.so");
    } else {
        std::cout << "Builder library not loaded, skipping factory pattern demonstration" << std::endl;
    }
    
    // Unload the plugin library
    if (libraryLoaded) {
        pluginManager.unloadLibrary("./plugins/libplugin_lib.so");
    }
    
    return 0;
}