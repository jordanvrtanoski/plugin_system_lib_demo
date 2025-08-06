#ifndef CONFIGURABLE_PLUGIN_H
#define CONFIGURABLE_PLUGIN_H

#include "plugin_system.h"
#include <string>

/**
 * @brief Example of a configurable plugin
 * 
 * This plugin demonstrates how to create plugins that can be customized
 * through configuration parameters during creation.
 */
class ConfigurablePlugin : public ExternalPlugin {
public:
    ConfigurablePlugin(const std::string& name, const std::string& message, int priority);
    
    std::string getName() const override;
    void execute() const override;
    
    // Getters for configuration parameters
    std::string getMessage() const;
    int getPriority() const;

private:
    std::string pluginName;
    std::string customMessage;
    int pluginPriority;
};

#endif // CONFIGURABLE_PLUGIN_H