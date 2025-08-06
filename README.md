# C++ 17 Plugin System Demo

A C++ project using C++ 17 and CMake with a comprehensive plugin system implementation that demonstrates both static and dynamic plugin loading. The plugin system is implemented as a self-sustained library that can be packaged for various Linux distributions.

## Git Repository Structure

This project uses git submodules to manage the plugin system library. The plugin system library is a separate repository that is included as a submodule in this project.

### Initialization

To initialize the git repositories, run the provided script:

```bash
./init-git-repos.sh
```

### Cloning

When cloning this repository, use the `--recursive` flag to initialize the submodule:

```bash
git clone --recursive <repository-url>
```

If you've already cloned the repository without the `--recursive` flag, initialize the submodule with:

```bash
git submodule update --init --recursive
```

For more information about the git workflow, see [README-git.md](README-git.md).

## Project Structure

```
.
├── CMakeLists.txt                 # Main CMake configuration
├── include/
│   ├── cpp_demo.h                 # Main header file
│   ├── example_plugin.h           # Example plugin header
│   └── data_processor_plugin.h    # Data processor plugin header
├── src/
│   ├── CMakeLists.txt             # Source directory CMake configuration
│   ├── main.cpp                   # Main application entry point
│   ├── cpp_demo.cpp               # Implementation files
│   ├── example_plugin.cpp         # Example plugin implementation
│   └── data_processor_plugin.cpp  # Data processor plugin implementation
├── plugin_system_lib/             # Plugin system static library
│   ├── CMakeLists.txt             # Plugin system library CMake configuration
│   ├── plugin_system.h            # Plugin system headers
│   ├── plugin_system.cpp          # Plugin system implementation
│   ├── concrete_plugin_manager.h  # Concrete plugin manager header
│   └── concrete_plugin_manager.cpp# Concrete plugin manager implementation
├── plugins/                       # Dynamic plugins
│   ├── CMakeLists.txt             # Plugins CMake configuration
│   ├── plugin_app1.h              # PluginApp1 header
│   ├── plugin_app1.cpp            # PluginApp1 implementation
│   ├── plugin_app2.h              # PluginApp2 header
│   ├── plugin_app2.cpp            # PluginApp2 implementation
│   └── plugin_loader.cpp          # Plugin loader with extern "C" bridge
└── tests/
    ├── CMakeLists.txt             # Test directory CMake configuration
    └── test_main.cpp              # Test files
```

## Building the Project

### Prerequisites

- CMake 3.10 or higher
- C++ 17 compatible compiler (GCC 7+, Clang 5+, MSVC 2017+)
- Linux/Unix system with dlopen support (for dynamic plugin loading)

### Build Steps

1. Create a build directory:
   ```bash
   mkdir build
   cd build
   ```

2. Configure the project with CMake:
   ```bash
   cmake ..
   ```

3. Build the project:
   ```bash
   cmake --build .
   ```

4. Run the executable:
   ```bash
   ./src/cpp_demo
   ```

5. Run the tests:
   ```bash
   ctest
   ```
   or
   ```bash
   ./tests/test_runner
   ```

## C++ 17 Features Demonstrated

This project demonstrates several C++ 17 features:

- Structured bindings
- If statements with initializer
- Inline variables
- `std::optional` type

## Plugin System Architecture

The project includes a comprehensive plugin system with both static and dynamic plugin loading capabilities. The architecture is designed with separation of concerns in mind, with the plugin system separated into its own static library.

### Core Components

#### ExternalPlugin
An abstract base class that defines the interface for all plugins:
- `getName()`: Virtual method that returns the name of the plugin
- `execute()`: Virtual method to demonstrate plugin functionality

#### PluginManager
An abstract singleton class that manages a collection of plugins:
- Stores plugins in a map with the plugin name as the key
- `getInstance()`: Returns the singleton instance
- `registerPlugin()`: Registers a new plugin
- `unregisterPlugin()`: Removes a plugin by name
- `getPlugin()`: Retrieves a plugin by name
- `listPlugins()`: Lists all registered plugins
- `loadPluginsFromLibrary()`: Loads plugins from a shared library
- `unloadLibrary()`: Unloads a shared library

#### ConcretePluginManager
A concrete implementation of PluginManager that provides the `executePlugin()` method:
- `executePlugin()`: Executes a plugin by name

#### PluginConfig
A configuration class that holds parameters for plugin creation:
- `setParameter()`: Sets a configuration parameter with type safety
- `getParameter()`: Retrieves a configuration parameter
- `hasParameter()`: Checks if a parameter exists
- `clear()`: Clears all parameters

#### PluginBuilder
An abstract base class that implements the Builder design pattern for creating plugin instances:
- `createInstance()`: Creates a plugin instance with given configuration
- `getPluginTypeName()`: Returns the plugin type name
- `validateConfig()`: Validates configuration before creation

#### PluginFactoryManager
A singleton class that implements the Factory design pattern for managing plugin builders:
- `registerBuilder()`: Registers a plugin builder
- `unregisterBuilder()`: Removes a registered builder
- `createPlugin()`: Creates a plugin instance using registered builders
- `setConfiguration()`: Sets the configuration for plugin creation
- `listRegisteredBuilders()`: Lists all registered builder types

### Static Plugin Registration

The project includes a `REGISTER_PLUGIN` macro that automatically registers plugins with the PluginManager before main() starts:

```cpp
class MyPlugin : public ExternalPlugin {
public:
    std::string getName() const override {
        return "MyPlugin";
    }
    
    void execute() const override {
        // Plugin implementation
    }
};

// Automatically register the plugin
REGISTER_PLUGIN(MyPlugin)
```

The macro creates a static instance of a registrar class that registers the plugin with the PluginManager singleton during static initialization, which happens before main() is called.

### Dynamic Plugin Loading

The plugin system supports loading plugins from shared libraries at runtime. This is achieved through:

1. **Shared Library Creation**: Plugins are compiled into a shared library (.so file on Linux)
2. **Runtime Loading**: The PluginManager can load shared libraries using dlopen()
3. **Plugin Registration**: Plugins in the shared library are registered through a C interface

## Extern "C" Bridging

One of the key features of this plugin system is the use of extern "C" bridging to enable C++ plugins to be loaded from shared libraries. This technique is essential because:

1. **Name Mangling**: C++ compilers mangle function names to support overloading, making it difficult to locate functions at runtime
2. **ABI Compatibility**: C has a stable ABI, while C++ ABI can vary between compilers
3. **Dynamic Loading**: dlsym() requires unmangled function names to locate symbols in shared libraries

### Implementation

The extern "C" bridging is implemented in the `plugin_loader.cpp` file:

```cpp
#ifdef __cplusplus
extern "C" {
#endif

// Function to register plugins from the shared library
void register_plugins(void* plugin_manager_ptr) {
    std::cout << "Loading plugins from shared library..." << std::endl;
    
    // Cast the void pointer to PluginManager
    PluginManager* plugin_manager = static_cast<PluginManager*>(plugin_manager_ptr);
    
    if (plugin_manager) {
        // Create and register PluginApp1
        auto plugin_app1 = std::make_shared<PluginApp1>();
        plugin_manager->registerPlugin(plugin_app1);
        
        // Create and register PluginApp2
        auto plugin_app2 = std::make_shared<PluginApp2>();
        plugin_manager->registerPlugin(plugin_app2);
        
        std::cout << "Plugins from shared library registered successfully!" << std::endl;
    } else {
        std::cout << "Error: Invalid plugin manager pointer!" << std::endl;
    }
}

#ifdef __cplusplus
}
#endif
```

### How It Works

1. **Function Declaration**: The `register_plugins` function is declared with extern "C" linkage, preventing name mangling
2. **Parameter Passing**: A void pointer is used to pass the PluginManager instance, avoiding C++ type dependencies in the interface
3. **Type Casting**: Inside the function, the void pointer is cast back to a PluginManager pointer
4. **Plugin Registration**: The function creates plugin instances and registers them with the PluginManager

### Loading Process

The PluginManager loads plugins from shared libraries using the following steps:

1. **Library Loading**: Use `dlopen()` to load the shared library
2. **Symbol Resolution**: Use `dlsym()` to locate the `register_plugins` function
3. **Function Invocation**: Call the `register_plugins` function with a pointer to the PluginManager
4. **Library Management**: Keep track of loaded libraries for later unloading

```cpp
bool PluginManager::loadPluginsFromLibrary(const std::string& libraryPath) {
    // Load the shared library
    void* handle = dlopen(libraryPath.c_str(), RTLD_LAZY);
    if (!handle) {
        std::cerr << "Cannot load library: " << dlerror() << std::endl;
        return false;
    }
    
    // Clear any existing error
    dlerror();
    
    // Load the register_plugins function
    RegisterPluginsFunc registerFunc = (RegisterPluginsFunc)dlsym(handle, "register_plugins");
    const char* dlsym_error = dlerror();
    if (dlsym_error) {
        std::cerr << "Cannot load symbol: " << dlsym_error << std::endl;
        dlclose(handle);
        return false;
    }
    
    // Call the function to register plugins
    registerFunc(this);
    
    // Store the handle for later unloading
    loadedLibraries[libraryPath] = handle;
    
    return true;
}
```

## Plugin System Benefits

1. **Separation of Concerns**: The plugin system is separated into its own static library, promoting modularity
2. **Extensibility**: New plugins can be added without modifying the core application
3. **Dynamic Loading**: Plugins can be loaded at runtime without restarting the application
4. **Type Safety**: C++ interfaces ensure type safety while maintaining flexibility
5. **Cross-Language Compatibility**: The extern "C" bridge allows plugins to be written in other languages

## Builder and Factory Pattern Implementation

The plugin system has been extended with Builder and Factory design patterns to enable more flexible plugin creation with configuration-based customization. This implementation demonstrates a real-world scenario where different types of plugins are loaded from separate shared libraries, providing a clean separation of concerns and modular architecture.

### Architecture Overview

The enhanced plugin system now consists of two main managers:

1. **PluginManager**: Manages basic plugins that can be executed directly
2. **PluginFactoryManager**: Manages plugin builders that create configured plugin instances

These managers load plugins from separate shared libraries:
- `libplugin_lib.so`: Contains basic plugins (PluginApp1, PluginApp2)
- `libconfigurable_plugin_builder_lib.so`: Contains ConfigurablePlugin and ConfigurablePluginBuilder

### Builder Pattern Implementation

The Builder pattern is implemented through the `PluginBuilder` abstract class, which provides a structured approach to creating plugin instances with configuration validation:

#### Key Components

1. **PluginBuilder Abstract Class** ([`plugin_builder.h`](plugin_system_lib/plugin_builder.h:1)):
   - Inherits from `ExternalPlugin`, making builders themselves plugins
   - Defines interface for creating configured plugin instances
   - Provides validation mechanism for configuration parameters

2. **Concrete Builder Implementation** ([`configurable_plugin_builder.h`](plugins/configurable_plugin_builder.h:1)):
   - Implements the builder interface for specific plugin types
   - Validates required parameters before creation
   - Creates plugin instances with the provided configuration

#### Builder Pattern Benefits

- **Step-by-step Construction**: Plugins are constructed in a controlled manner with validation at each step
- **Parameter Validation**: Ensures all required parameters are present and valid before creation
- **Type Safety**: Uses template-based parameter storage with `std::any` for type-safe configuration
- **Reusability**: The same builder can create multiple plugin instances with different configurations

#### Implementation Example

```cpp
class ConfigurablePluginBuilder : public PluginSystem::PluginBuilder {
public:
    std::string getName() const override {
        return "ConfigurablePluginBuilder";
    }
    
    std::string getPluginTypeName() const override {
        return "ConfigurablePlugin";
    }
    
    std::shared_ptr<ExternalPlugin> createInstance(const PluginSystem::PluginConfig& config) override {
        auto name = config.getParameter<std::string>("name");
        auto message = config.getParameter<std::string>("message");
        auto priority = config.getParameter<int>("priority");
        
        return std::make_shared<ConfigurablePlugin>(
            name.value_or("DefaultPlugin"),
            message.value_or("Default message"),
            priority.value_or(0)
        );
    }
    
    bool validateConfig(const PluginSystem::PluginConfig& config) const override {
        // Check if all required parameters are present
        if (!hasRequiredParameters(config, REQUIRED_PARAMETERS)) {
            return false;
        }
        
        // Validate parameter values
        auto name = config.getParameter<std::string>("name");
        auto priority = config.getParameter<int>("priority");
        
        return name && !name->empty() && priority && *priority >= 0 && *priority <= 100;
    }
};
```

### Factory Pattern Implementation

The Factory pattern is implemented through the `PluginFactoryManager` singleton, which manages registered builders and provides a clean interface for creating configured plugin instances:

#### Key Components

1. **PluginFactoryManager Class** ([`plugin_factory_manager.h`](plugin_system_lib/plugin_factory_manager.h:1)):
   - Singleton pattern ensuring a single point of access
   - Manages a collection of registered builders
   - Provides methods for creating plugin instances with specific configurations
   - Supports loading builders from separate shared libraries

2. **Dynamic Library Loading** ([`plugin_factory_manager.cpp`](plugin_system_lib/plugin_factory_manager.cpp:104)):
   - Loads builder libraries at runtime using `dlopen()`
   - Uses extern "C" bridging for cross-library compatibility
   - Tracks loaded libraries for proper cleanup

#### Factory Pattern Benefits

- **Centralized Management**: All builders are managed in one place
- **Dynamic Loading**: Builders can be loaded from separate libraries at runtime
- **Abstraction**: Clients don't need to know the concrete implementation of plugins
- **Extensibility**: New builders can be added without modifying the factory code

#### Implementation Example

```cpp
// Get the factory manager singleton
auto& factoryManager = PluginSystem::PluginFactoryManager::getInstance();

// Load builders from shared library
factoryManager.loadBuildersFromLibrary("./plugins/libconfigurable_plugin_builder_lib.so");

// Create configuration
PluginSystem::PluginConfig config;
config.setParameter("name", std::string("MyCustomPlugin"));
config.setParameter("message", std::string("Hello from configurable plugin!"));
config.setParameter("priority", 42);

// Create plugin instance
auto plugin = factoryManager.createPlugin("ConfigurablePlugin", config);
plugin->execute();
```

### Integration with Plugin System

The builder and factory patterns are seamlessly integrated with the existing plugin system:

1. **Builders as Plugins**: PluginBuilder inherits from ExternalPlugin, allowing builders to be managed by the PluginManager
2. **Separate Libraries**: Different types of plugins are loaded from different shared libraries
3. **Extern "C" Bridging**: Uses the same technique as the basic plugin system for cross-library compatibility
4. **Error Handling**: Comprehensive error handling for invalid configurations and missing libraries

### Library Separation

The implementation demonstrates a real-world approach to plugin architecture:

1. **Basic Plugin Library** (`libplugin_lib.so`):
   - Contains simple plugins that can be executed directly
   - Loaded by PluginManager
   - Suitable for plugins that don't require complex configuration

2. **Builder Library** (`libconfigurable_plugin_builder_lib.so`):
   - Contains configurable plugins and their builders
   - Loaded by PluginFactoryManager
   - Suitable for plugins that require complex configuration and validation

This separation allows for:
- **Modular Development**: Different teams can work on different types of plugins
- **Selective Loading**: Only load the libraries needed for specific functionality
- **Independent Updates**: Libraries can be updated independently without affecting others
- **Clean Architecture**: Clear separation between simple and configurable plugins

### Method Naming Conventions

The implementation follows established design pattern naming conventions:

- **Builder Pattern Methods**:
  - `createInstance()`: Creates an instance using the builder (specific to builder pattern)
  - `validateConfig()`: Validates configuration before creation
  - `getPluginTypeName()`: Identifies the type of plugin being built
  - `getName()`: Returns the builder's own name (since builders are also plugins)

- **Factory Pattern Methods**:
  - `createPlugin()`: Creates a plugin instance (factory pattern terminology)
  - `registerBuilder()`: Registers a builder with the factory
  - `unregisterBuilder()`: Removes a builder from the factory
  - `loadBuildersFromLibrary()`: Loads builders from a shared library
  - `unloadBuilderLibrary()`: Unloads a builder library
  - `listRegisteredBuilders()`: Shows available builder types

## Example Usage

The main application demonstrates both traditional plugin usage and the new Builder/Factory patterns:

```cpp
int main() {
    // Traditional plugin manager usage
    auto& pluginManager = PluginManager::getInstance();
    pluginManager.executePlugin("ExamplePlugin");
    
    // Builder and Factory pattern usage
    auto& factoryManager = PluginSystem::PluginFactoryManager::getInstance();
    
    // Configure and create a plugin
    PluginSystem::PluginConfig config;
    config.setParameter("name", std::string("MyCustomPlugin"));
    config.setParameter("message", std::string("Hello from configurable plugin!"));
    config.setParameter("priority", 42);
    
    auto configurablePlugin = factoryManager.createPlugin("ConfigurablePlugin", config);
    configurablePlugin->execute();
    
    return 0;
}
```

## License

This project is open source and available under the MIT License.