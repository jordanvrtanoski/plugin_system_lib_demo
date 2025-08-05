#include "plugin_app1.h"
#include "plugin_app2.h"
#include "plugin_system.h"
#include <iostream>

#ifdef __cplusplus
extern "C" {
#endif

// Function to register plugins from the shared library
void register_plugins(void* plugin_manager_ptr) {
    std::cout << "Loading plugins from shared library..." << std::endl;
    
    // Cast the void pointer to PluginManager
    PluginManager* plugin_manager = static_cast<PluginManager*>(plugin_manager_ptr);
    
    if (plugin_manager) {
        // Create and register PluginApp1
        auto plugin_app1 = std::make_shared<PluginApp1>();
        plugin_manager->registerPlugin(plugin_app1);
        
        // Create and register PluginApp2
        auto plugin_app2 = std::make_shared<PluginApp2>();
        plugin_manager->registerPlugin(plugin_app2);
        
        std::cout << "Plugins from shared library registered successfully!" << std::endl;
    } else {
        std::cout << "Error: Invalid plugin manager pointer!" << std::endl;
    }
}

#ifdef __cplusplus
}
#endif