# Report

## Introduction

This report provides a continuous documentation of the development process for the tinyobjloader proof of concept (POC) project. It includes details about the project's objectives, implementation steps,
challenges faced, and solutions devised.
It will be updated each time we work on the project to ensure that all changes and progress are well documented.

*Example of a day entry:*

```markdown
## Day x: Dummy summary

- Time Spent: 2 hours

### First thing done

- ...
- ...

### And else...
```

## Day 1: Project Initialization

- Time Spent: 3 hour (mostly working on the Vulkan poc project setup)

### Build System Setup

- Initialized a CMake build system to manage project compilation.
- Created a basic `CMakeLists.txt` file to define project structure and build targets.

As we can see on tinyobjloader's GitHub page, it uses CMake as build system.
But to get the library's sources, we have 2 options:
1. Use git submodules to include tinyobjloader as a submodule in our repository.
2. Download the tinyobjloader source files directly and include them in our project.

> Note: The page mention that we can also use package managers like vcpkg or Conan to manage tinyobjloader as a dependency.
> But, in order to possibly use the library in a more controlled and portable way,
we decided to include the source files directly in our project.

And because `tinyobjloader` is continiously updated,
we will use git submodules to be able to easily update the library in our project.

### Git Submodule Addition

- Added tinyobjloader as a git submodule to the project repository.

> First good point for the library: tinyobjloader is a single-header library,
which means we only need to include one header file to use it. This simplifies the integration process significantly.

### First try

In order to integrate the 3d object loader into [Evan](https://github.com/etib-corp/evan),
we need to use vulkan as graphics API. But, as Evan is still in early development,
we decided to use my own [Vulkan poc project](https://github.com/MAILLOTNathan/VulkanTutorial)
as base for the tinyobjloader poc.

It was a bit changed (because I coded it while testing xcode ide, so the project was xcode specific),
but the main structure is still the same as the original poc.

A huge part of this day was to adapt my old poc to a more generic and portable structure,
using cmake as build system, and being able to compile it on both macOS and Linux.

## Day 2: Merge repositories

- Time Spent: 1.5 hours

### Merging Vulkan poc into tinyobjloader POC

Here we have to merge my old Vulkan poc repository into the tinyobjloader POC repository.

Because my old poc was building a binary directly from the source files,
we need to adapt it for making it coherent with the usecases and metrics we want to measure for the tinyobjloader POC.

For each usecase, we will create a directory in the `src/usecases` folder.
Each usecase will have its own CMake target, allowing us to build and run them independently.

This structure will help us to isolate different scenarios and test the tinyobjloader library in various contexts.

### Refactoring Codebase

After reflecting on the best way to structure the project, we will fork my old Vulkan poc repository into a ETIB-VulkanTutorial repository.

And in this repository, we will refactor the codebase to separate the core Vulkan setup and rendering logic from the specific usecases we want to test with tinyobjloader.

-> See [ETIB-VulkanTutorial repository](https://github.com/etib-corp/VulkanBase)

So we will fetch this new repository as a dependency into our tinyobjloader POC repository.
Then, we will create a new usecase in the `src/usecases` folder of the tinyobjloader POC repository,
and implement the tinyobjloader integration there, for each usecase.

## Day 3: First Usecases - Reproduce the Vulkan Tutorial example

- Time Spent: 1 hours

While trying to make the first usecase working, I faced several challenges related to Vulkan Base setup and tinyobjloader integration.

However it is done now ! But...

### Challenge Faced

In the Vulkan Base repository, we use a macro `TEXTURE_PATH` to define the path to the textures used in the examples.
This macro was initially set up for a specific project structure, and when integrating tinyobjloader,

But we can not redefine a macro from an other project directly. So we had to find a workaround for this.
We decided to modify the Vulkan Base code to accept a texture path as a parameter,
allowing us to specify the correct path when initializing the Vulkan Base in our tinyobjloader POC project.

-> We will simply pass the path to the texture file when initializing Vulkan Base in our tinyobjloader POC project. And maybe later when we will need multiple textures, we will refactor Vulkan Base to handle multiple texture paths more elegantly.

## Day 4: Refactoring (again) the Vulkan Base repository

- Time Spent: 1 hour

Here we simply based on what we already did for evan, and refactored the Vulkan Base repository. We also found that we
forget about making the `_mipLevels` property as a map instead of a single value, to be able to handle multiple textures with different mip levels in the same project, so we created an issue in evan.

Now we are able to pass multiple texture paths when initializing Vulkan Base, and specify different mip levels for each texture.
-> So we can try now !

And it works perfectly ! We are now able to load and display a 3D object using tinyobjloader in our Vulkan POC project.

Now we have to find out how to measure the performance of tinyobjloader in this context.

We logs the time taken to load and process the model data using `std::chrono` library.

I think we will probably use the same codebase for the next usecases, it will be only the model file that will change.

We reported the samples used and the loading times in the debug log file generated at the end of the application execution, it is stored in `docs/samples/` folder.
