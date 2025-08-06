#include "configurable_plugin_builder.h"
#include <iostream>

// Define required parameters for this plugin type
const std::vector<std::string> ConfigurablePluginBuilder::REQUIRED_PARAMETERS = {
    "name", "message", "priority"
};

std::string ConfigurablePluginBuilder::getName() const {
    return "ConfigurablePluginBuilder";
}

std::string ConfigurablePluginBuilder::getPluginTypeName() const {
    return "ConfigurablePlugin";
}

std::shared_ptr<ExternalPlugin> ConfigurablePluginBuilder::createInstance(const PluginSystem::PluginConfig& config) {
    // Extract configuration parameters
    auto name = config.getParameter<std::string>("name");
    auto message = config.getParameter<std::string>("message");
    auto priority = config.getParameter<int>("priority");
    
    // Create and return the plugin instance
    return std::make_shared<ConfigurablePlugin>(
        name.value_or("DefaultConfigurablePlugin"),
        message.value_or("Default message"),
        priority.value_or(0)
    );
}

bool ConfigurablePluginBuilder::validateConfig(const PluginSystem::PluginConfig& config) const {
    // Check if all required parameters are present
    if (!hasRequiredParameters(config, REQUIRED_PARAMETERS)) {
        std::cout << "Validation failed: Missing required parameters" << std::endl;
        return false;
    }
    
    // Validate parameter types and values
    auto name = config.getParameter<std::string>("name");
    auto message = config.getParameter<std::string>("message");
    auto priority = config.getParameter<int>("priority");
    
    if (!name || name->empty()) {
        std::cout << "Validation failed: Invalid or empty name" << std::endl;
        return false;
    }
    
    if (!message) {
        std::cout << "Validation failed: Invalid message" << std::endl;
        return false;
    }
    
    if (!priority || *priority < 0 || *priority > 100) {
        std::cout << "Validation failed: Priority must be between 0 and 100" << std::endl;
        return false;
    }
    
    return true;
}

// Register the builder as a plugin
REGISTER_PLUGIN(ConfigurablePluginBuilder)
