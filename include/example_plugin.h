#ifndef EXAMPLE_PLUGIN_H
#define EXAMPLE_PLUGIN_H

#include "plugin_system.h"

// Example plugin implementation
class ExamplePlugin : public ExternalPlugin {
public:
    std::string getName() const override;
    
    void execute() const override;
};

#endif // EXAMPLE_PLUGIN_H