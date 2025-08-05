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

## Example Usage

The main application demonstrates both static and dynamic plugin usage:

```cpp
int main() {
    // Get the plugin manager singleton
    auto& pluginManager = PluginManager::getInstance();
    
    // List all registered plugins (static plugins are already registered)
    pluginManager.listPlugins();
    
    // Execute static plugins
    pluginManager.executePlugin("ExamplePlugin");
    pluginManager.executePlugin("DataProcessorPlugin");
    
    // Load plugins from shared library
    if (pluginManager.loadPluginsFromLibrary("./plugins/libplugin_lib.so")) {
        // Execute dynamic plugins
        pluginManager.executePlugin("PluginApp1");
        pluginManager.executePlugin("PluginApp2");
        
        // Unload the shared library
        pluginManager.unloadLibrary("./plugins/libplugin_lib.so");
    }
    
    return 0;
}
```

## License

This project is open source and available under the MIT License.