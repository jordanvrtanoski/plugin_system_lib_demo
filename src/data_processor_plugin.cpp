#include "data_processor_plugin.h"
#include <iostream>

// Register plugins automatically before main()
REGISTER_PLUGIN(DataProcessorPlugin)

std::string DataProcessorPlugin::getName() const {
    return "DataProcessorPlugin";
}

void DataProcessorPlugin::execute() const {
    std::cout << "DataProcessorPlugin is processing data..." << std::endl;
}
