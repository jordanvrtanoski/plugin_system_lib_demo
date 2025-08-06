#include "configurable_plugin_builder.h"
#include "plugin_factory_manager.h"
#include <iostream>

extern "C" {
    void register_plugins(void* factory_manager_ptr) {
        std::cout << "Registering builders with factory manager..." << std::endl;
        
        // Cast the void pointer to PluginFactoryManager
        auto* factory_manager = static_cast<PluginSystem::PluginFactoryManager*>(factory_manager_ptr);
        
        // Create and register the ConfigurablePluginBuilder
        auto builder = std::make_shared<ConfigurablePluginBuilder>();
        factory_manager->registerBuilder(builder);
        
        std::cout << "ConfigurablePluginBuilder registered with factory manager" << std::endl;
    }
}