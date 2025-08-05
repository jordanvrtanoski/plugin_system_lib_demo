#ifndef DATA_PROCESSOR_PLUGIN_H
#define DATA_PROCESSOR_PLUGIN_H

#include "plugin_system.h"

// Another example plugin implementation
class DataProcessorPlugin : public ExternalPlugin {
public:
    std::string getName() const override;
    
    void execute() const override;
};

#endif // DATA_PROCESSOR_PLUGIN_H