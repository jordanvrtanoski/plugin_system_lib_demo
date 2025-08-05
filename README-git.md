# Git Workflow for Plugin System Library

This document describes the git workflow for the plugin system library and the main project.

## Repository Structure

The project consists of two git repositories:

1. **Main Project**: A C++17 demo application that uses the plugin system library
2. **Plugin System Library**: A self-sustained library that provides plugin functionality

The plugin system library is included as a git submodule in the main project.

## Initialization

To initialize the git repositories, run the provided script:

```bash
./init-git-repos.sh
```

This script will:
1. Create a separate git repository for the plugin system library
2. Create a git repository for the main project
3. Add the plugin system library as a submodule to the main project

## Working with the Submodule

### Cloning the Project

When cloning the project for the first time, use the `--recursive` flag to initialize the submodule:

```bash
git clone --recursive <main-project-url>
```

If you've already cloned the project without the `--recursive` flag, initialize the submodule with:

```bash
git submodule update --init --recursive
```

### Updating the Submodule

To update the submodule to the latest version:

```bash
git submodule update --remote plugin_system_lib
git add plugin_system_lib
git commit -m "Update plugin_system_lib submodule"
```

### Making Changes to the Submodule

If you need to make changes to the plugin system library:

1. Navigate to the submodule directory:
   ```bash
   cd plugin_system_lib
   ```

2. Checkout the main branch:
   ```bash
   git checkout main
   ```

3. Make your changes and commit them:
   ```bash
   # Make your changes
   git add .
   git commit -m "Your changes"
   ```

4. Push the changes to the submodule repository:
   ```bash
   git push origin main
   ```

5. Go back to the main project directory and update the submodule reference:
   ```bash
   cd ..
   git add plugin_system_lib
   git commit -m "Update plugin_system_lib submodule"
   ```

## Building Packages

The plugin system library includes GitHub Actions workflows to build packages for various Linux distributions:

### Triggering Package Builds

Package builds are triggered when:
- A new tag is pushed to the repository (format: `v*`)
- A pull request is made that changes files in the `plugin_system_lib` directory
- The workflow is manually triggered

### Package Types

The workflow builds the following package types:
- **Tarball**: A source tarball for manual compilation
- **Debian**: `.deb` packages for Debian/Ubuntu systems
- **RPM**: `.rpm` packages for Redhat/Fedora systems
- **Arch Linux**: `.pkg.tar.*` packages for Arch Linux systems

### Releasing Packages

To create a new release:

1. Update the version in `plugin_system_lib/CMakeLists.txt`
2. Update the changelog in `plugin_system_lib/debian/changelog`
3. Commit the changes:
   ```bash
   cd plugin_system_lib
   git add .
   git commit -m "Bump version to X.Y.Z"
   ```

4. Tag the release:
   ```bash
   git tag -a vX.Y.Z -m "Plugin System Library vX.Y.Z"
   ```

5. Push the changes and tags:
   ```bash
   git push origin main
   git push origin vX.Y.Z
   ```

6. The GitHub Actions workflow will automatically build and publish the packages

## CI/CD Workflows

### Main Project

The main project has a workflow that:
- Builds and tests the project
- Tests building with the plugin system library as a submodule
- Runs the demo application

### Plugin System Library

The plugin system library has a workflow that:
- Builds packages for various Linux distributions
- Creates GitHub releases with the built packages
- Runs tests to ensure the library works correctly

## Best Practices

1. **Keep Submodule Changes Separate**: Make changes to the submodule in its own repository and then update the submodule reference in the main project.

2. **Use Semantic Versioning**: Use semantic versioning for the plugin system library (e.g., `v0.1.0`, `v0.1.1`, `v0.2.0`).

3. **Test Before Releasing**: Always run tests before creating a new release.

4. **Document Changes**: Update the changelog and version information when making changes.

5. **Use Branches**: Use feature branches for new developments and merge them into the main branch when ready.

## Troubleshooting

### Submodule is in Detached HEAD State

If you find the submodule in a detached HEAD state:

```bash
cd plugin_system_lib
git checkout main
```

### Submodule is Out of Date

If the submodule is out of date:

```bash
git submodule update --remote plugin_system_lib
```

### Package Build Fails

If a package build fails:
1. Check the GitHub Actions logs for error messages
2. Ensure all dependencies are correctly specified
3. Test the build process locally if possible