#include "plugin_app1.h"
#include <iostream>

std::string PluginApp1::getName() const {
    return "PluginApp1";
}

void PluginApp1::execute() const {
    std::cout << "PluginApp1 is executing with application-specific functionality!" << std::endl;
}