#ifndef PLUGIN_APP2_H
#define PLUGIN_APP2_H

#include "plugin_system.h"

// PluginApp2 implementation
class PluginApp2 : public ExternalPlugin {
public:
    std::string getName() const override;
    
    void execute() const override;
};

#endif // PLUGIN_APP2_H