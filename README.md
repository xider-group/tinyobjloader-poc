# ETIB tinyobjloader PoC

## Introduction

This repository aims to experiment with the [tinyobjloader](https://github.com/tinyobjloader/tinyobjloader) library, which is a popular C++ library for loading Wavefront .obj 3D model files. The goal is to explore its features, capabilities, and potential use cases in various applications.

This library will be confronted with others like [Assimp](https://github.com/assimp/assimp) or even [rapidobj](https://github.com/guybrush77/rapidobj).

> **Note:** This is a proof of concept (PoC) project and is not intended for production use. So after this PoC done, it will be archived.

Please refer to the [REPORT.md](REPORT.md) file for a detailed log of the development process, challenges faced, and solutions implemented.

## Evaluation Criteria

### Features

- Support for various file formats (beyond .obj)
- Material and texture handling
- Animation support
- Ease of integration into existing projects
- Documentation and community support

### Performance

- Loading speed
- Memory usage
- Scalability with large models

### Usability

- API design and ease of use
- Error handling and debugging support
- Cross-platform compatibility
- Time to be integrated in a project
- Licensing and cost considerations

## Getting Started

### Building the Project

To build the project you only need to run:

```bash
./build.sh
```

This will create a `build/` directory and compile the project using `cmake`.

### Running the Project

To run the compiled project, navigate to the `build/` directory and execute the binary:

```bash
cd build
./tinyobjloader-poc
```
