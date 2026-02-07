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

- Time Spent: 3 hours

Here we simply based on what we already did for evan, and refactored the Vulkan Base repository. We also found that we
forget about making the `_mipLevels` property as a map instead of a single value, to be able to handle multiple textures with different mip levels in the same project, so we created an issue in evan.

Now we are able to pass multiple texture paths when initializing Vulkan Base, and specify different mip levels for each texture.
-> So we can try now !

And it works perfectly ! We are now able to load and display a 3D object using tinyobjloader in our Vulkan POC project.

Now we have to find out how to measure the performance of tinyobjloader in this context.

We logs the time taken to load and process the model data using `std::chrono` library.

I think we will probably use the same codebase for the next usecases, it will be only the model file that will change.

We reported the samples used and the loading times in the debug log file generated at the end of the application execution, it is stored in `docs/samples/` folder.

### Memory Usage Measurement

To measure memory usage, we implemented a function to get the current memory usage of the application in kilobytes.

### Testing simplification

As we have a solid base now, we will move the base code and simply implement different main files for each usecase, reusing the same base code.

### Next Steps

Now we can search for more complex 3D models to test tinyobjloader's performance and capabilities further.

Examples:
- [Cryptek Sponza](https://github.com/jimmiebergmann/Sponza)
- [Bistro Scene](https://github.com/zeux/niagara_bistro)
- [San Miguel (download from)](https://casual-effects.com/data/index.html)

I think with these models, we can cover a wide range of scenarios and evaluate tinyobjloader's performance effectively.\

### cryptek-sponza usecase

So before working on it, we first simplified again the base code, so we do not have to specify the model path in the code anymore.

We now simply load the first model found in the `models/` folder.

But for the cryptek-sponza usecase, we will directly copy the sponza model into the `models/` folder using cmake post-build commands.

But it does not seems to work... We have to check that.

It is like stb_image can not read the .tga texture files, so we had debug logs showing when an error occurs, which file it is.

So after investigating, we found that it was simply a .db file (originally in the sponza textures folder) that was trying to be loaded as a texture.

Now it works ! But not really, it seems that the descriptor set creation fails for some reason... We have to check that.

## Day 5: Fix cryptek-sponza usecase

- Time Spent: 4 hours (mostly working on VulkanBase repository)

### Debugging Descriptor Set Creation Failure

We finally found the issue causing the descriptor set creation failure in the cryptek-sponza usecase.

So basically, we did not understood that in Vulkan, each descriptor set layout must match the resources used in the shaders.
In our case, the sponza model uses multiple textures, so we had to create a descriptor set layout that can handle multiple combined image samplers.
We modified the Vulkan Base repository to support multiple textures in the descriptor set layout.
This involved updating the descriptor sets creation code to include multiple bindings for combined image samplers,
as well as ensuring that the shaders are correctly set up to use these multiple textures.

After making these changes, we were able to successfully create the descriptor sets for the cryptek-sponza usecase, and the model rendered correctly with all its textures applied.

### Performance Measurement

We ran the cryptek-sponza usecase and recorded the loading time and memory usage for the model.

## Day 6: Last usecases

- Time Spent: 1.5 hours

### bistro-scene usecase

We talk about the bistro-scene usecase. But it seems that the model is in .gltf format, so we can not use tinyobjloader to load it. (Mayber tinygltf could be a good alternative to test later ?)

### san-miguel usecase

For this usecase, we had to download the san-miguel model from the Casual Effects website. It is not in the repository directly because of its size (around 0.5 GB).

So we downloaded it manually, and extracted the contents into the `models/san-miguel/` folder in our project.

-> Here is the [download link](https://casual-effects.com/g3d/data10/research/model/San_Miguel/San_Miguel.zip).

For this usecase, we will use only the main model file, not the low-poly or the ultra-high-poly versions.

It works perfectly, we are able to load and display the san-miguel model using tinyobjloader in our Vulkan POC project.

## Conclusion

I think 3 usecases are enough to evaluate the performance of tinyobjloader in different scenarios.
We have successfully integrated tinyobjloader into our Vulkan POC project and tested it with multiple complex 3D models.

You will find in the `docs/samples/` folder the debug log files generated for each usecase,
containing the loading times and memory usage measurements for each model.

You will also find in the `docs/RESULT.md` file a summary of the performance measurements for each usecase, and also the features supported by tinyobjloader that we identified during our testing.

## Next Steps

We could monitor the stack/heap memory usage during the model loading process for more detailed insights.
