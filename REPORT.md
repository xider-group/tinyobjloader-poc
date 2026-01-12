# Report

## Introduction

This report provides a continuous documentation of the development process for the tinyobjloader proof of concept (POC) project. It includes details about the project's objectives, implementation steps, challenges faced, and solutions devised.
It will be updated each time we work on the project to ensure that all changes and progress are well documented.

```markdown
## Day x: Dummy summary

- Time Spent: 2 hours

### First thing done

- ...
- ...

### And else...
```

## Day 1: Project Initialization

- Time Spent: 1 hour

### Build System Setup

- Initialized a CMake build system to manage project compilation.
- Created a basic `CMakeLists.txt` file to define project structure and build targets.

As we can see on tinyobjloader's GitHub page, it uses CMake as build system. But to get the library's sources, we have 2 options:
1. Use git submodules to include tinyobjloader as a submodule in our repository.
2. Download the tinyobjloader source files directly and include them in our project.

> Note: The page mention that we can also use package managers like vcpkg or Conan to manage tinyobjloader as a dependency.
> But, in order to possibly use the library in a more controlled and portable way, we decided to include the source files directly in our project.

And because `tinyobjloader` is continiously updated, we will use git submodules to be able to easily update the library in our project.

### Git Submodule Addition

- Added tinyobjloader as a git submodule to the project repository.

> First good point for the library: tinyobjloader is a single-header library, which means we only need to include one header file to use it. This simplifies the integration process significantly.
