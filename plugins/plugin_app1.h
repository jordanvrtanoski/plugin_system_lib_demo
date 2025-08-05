#ifndef PLUGIN_APP1_H
#define PLUGIN_APP1_H

#include "plugin_system.h"

// PluginApp1 implementation
class PluginApp1 : public ExternalPlugin {
public:
    std::string getName() const override;
    
    void execute() const override;
};

#endif // PLUGIN_APP1_H