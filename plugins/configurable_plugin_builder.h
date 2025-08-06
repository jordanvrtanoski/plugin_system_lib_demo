#ifndef CONFIGURABLE_PLUGIN_BUILDER_H
#define CONFIGURABLE_PLUGIN_BUILDER_H

#include "plugin_builder.h"
#include "configurable_plugin.h"

/**
 * @brief Builder for creating ConfigurablePlugin instances
 * 
 * This builder demonstrates how to implement the PluginBuilder interface
 * to create configurable plugin instances with validation.
 */
class ConfigurablePluginBuilder : public PluginSystem::PluginBuilder {
public:
    std::string getName() const override;
    std::string getPluginTypeName() const override;
    
    std::shared_ptr<ExternalPlugin> createInstance(const PluginSystem::PluginConfig& config) override;
    
    bool validateConfig(const PluginSystem::PluginConfig& config) const override;

private:
    static const std::vector<std::string> REQUIRED_PARAMETERS;
};

#endif // CONFIGURABLE_PLUGIN_BUILDER_H