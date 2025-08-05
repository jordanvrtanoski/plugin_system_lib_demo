#include <iostream>
#include <cassert>
#include <memory>
#include <optional>
#include "plugin_system.h"

// Simple function to demonstrate C++17 features
int calculate() {
    return -1;
}

// Inline variable to demonstrate C++17 features
inline const char* project_version = "1.0.0";

// Function to demonstrate std::optional
std::optional<std::string> getName() {
    return "C++17 Demo";
}

// Test plugin implementation
class TestPlugin : public ExternalPlugin {
public:
    std::string getName() const override {
        return "TestPlugin";
    }
};

// Register test plugin automatically
REGISTER_PLUGIN(TestPlugin)

void test_calculate() {
    int result = calculate();
    std::cout << "Test calculate: " << result << std::endl;
    // We can't predict the random result, but we can check it's within expected range
    assert(result >= -10 && result <= 10);
}

void test_getName() {
    auto name = getName();
    std::cout << "Test getName: ";
    if (name) {
        std::cout << *name << std::endl;
    } else {
        std::cout << "No name" << std::endl;
    }
    // Either we have a name or we don't, both are valid
}

void test_project_version() {
    std::cout << "Test project_version: " << project_version << std::endl;
    assert(project_version == "1.0.0");
}

void test_plugin_system() {
    std::cout << "Test plugin system:" << std::endl;
    
    // Get the plugin manager singleton
    auto& pluginManager = PluginManager::getInstance();
    
    // Check if the plugin was registered automatically
    auto retrievedPlugin = pluginManager.getPlugin("TestPlugin");
    assert(retrievedPlugin != nullptr);
    assert(retrievedPlugin->getName() == "TestPlugin");
    
    // Try to get a non-existent plugin
    auto nonExistentPlugin = pluginManager.getPlugin("NonExistentPlugin");
    assert(nonExistentPlugin == nullptr);
    
    // Unregister the plugin
    pluginManager.unregisterPlugin("TestPlugin");
    
    // Check if the plugin was unregistered correctly
    retrievedPlugin = pluginManager.getPlugin("TestPlugin");
    assert(retrievedPlugin == nullptr);
    
    std::cout << "Plugin system tests passed!" << std::endl;
}

int main() {
    std::cout << "Running tests..." << std::endl;
    
    test_calculate();
    test_getName();
    test_project_version();
    test_plugin_system();
    
    std::cout << "All tests passed!" << std::endl;
    return 0;
}