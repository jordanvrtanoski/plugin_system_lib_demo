#include "plugin_app2.h"
#include <iostream>

std::string PluginApp2::getName() const {
    return "PluginApp2";
}

void PluginApp2::execute() const {
    std::cout << "PluginApp2 is processing application-specific data..." << std::endl;
}