#include "configurable_plugin.h"
#include <iostream>

ConfigurablePlugin::ConfigurablePlugin(const std::string& name, const std::string& message, int priority)
    : pluginName(name), customMessage(message), pluginPriority(priority) {
}

std::string ConfigurablePlugin::getName() const {
    return pluginName;
}

void ConfigurablePlugin::execute() const {
    std::cout << "ConfigurablePlugin '" << pluginName << "' executing with priority " << pluginPriority << std::endl;
    std::cout << "Message: " << customMessage << std::endl;
}

std::string ConfigurablePlugin::getMessage() const {
    return customMessage;
}

int ConfigurablePlugin::getPriority() const {
    return pluginPriority;
}