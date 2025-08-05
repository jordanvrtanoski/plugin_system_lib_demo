#include "example_plugin.h"
#include <iostream>

// Register plugins automatically before main()
REGISTER_PLUGIN(ExamplePlugin)

std::string ExamplePlugin::getName() const {
    return "ExamplePlugin";
}

void ExamplePlugin::execute() const {
    std::cout << "ExamplePlugin is executing with custom functionality!" << std::endl;
}

