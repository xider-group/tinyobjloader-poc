# Result of the PoC research

This document summarizes the results of the Proof of Concept (PoC) research conducted on tinyobjloader.
The research aimed to evaluate the feasibility, performance, and potential applications of the subject under investigation.

## Features

Here are the features we wanted to evaluate:
- Support for various file formats (beyond .obj)
- Material and texture handling
- Animation support
- Ease of integration into existing projects
- Documentation and community support

### Supported File Format

- OBJ (Wavefront Object) files

### Material and Texture Handling

- Basic support for materials defined in MTL files
- Texture loading capabilities (using external libraries, already integrated)

### Animation Support

- No native support for animations in tinyobjloader

### Ease of Integration

- Simple API for loading OBJ files
  - Only 1 line to load an obj file, few lines to setup its data in your application

### Documentation and Community Support

- Comprehensive documentation available on GitHub
- Active community for support and contributions

## Performance

You will find the performance samples in **samples** directory.

### Loading Speed

| Model                | Load Time (ms)  | Number of Vertices |
|----------------------|-----------------|--------------------|
| tutorial_example.obj | 9               | 11484              |
| sponza.obj           | 763             | 786801             |
| san-miguel.obj       | 33745           | 29942097           |

```mermaid
xychart
    title "Loading Speed (ms)"
    x-axis "Number of Vertices" [11484,786801,29942097]
    y-axis "Time (ms)"
    line [9,763,33745]
```

| Model                    | Time / Vertex (ms) | Time / Vertex (µs)  |
|--------------------------|--------------------|---------------------|
| tutorial_example.obj     | 0.000784 ms        | 0.784 µs            |
| sponza.obj               | 0.000970 ms        | 0.970 µs            |
| san-miguel.obj           | 0.001127 ms        | 1.127 µs            |

```mermaid
xychart
    title "Time per Vertex (µs)"
    x-axis "Number of Vertices" [11484,786801,29942097]
    y-axis "Time (µs)"
    line [0.784,0.970,1.127]
```

| Model                | ms / 1M vertices |
|----------------------|------------------|
| tutorial_example.obj | ~784 ms          |
| sponza.obj           | ~970 ms          |
| san-miguel.obj       | ~1127 ms         |

```mermaid
xychart
    title "Milliseconds per 1M Vertices"
    x-axis "Number of Vertices" [11484,786801,29942097]
    y-axis "ms / 1M vertices"
    line [0.784,0.970,1.127]
```


### Memory Usage

| Model                | Memory Used (MB) | Number of Vertices |
|----------------------|------------------|--------------------|
| tutorial_example.obj | 512              | 11484              |
| sponza.obj           | 1056             | 786801             |
| san-miguel.obj       | 605264           | 29942097           |

```mermaid
xychart
    title "Memory Usage (MB - Log Scale)"
    x-axis "Number of Vertices" [11484,786801,29942097]
    y-axis "Memory (MB)"
    bar [512,1056,605264]
```

### Summary

Pearson correlation coefficient between number of vertices and load time: 0.999

Pearson correlation coefficient between number of vertices and memory used: 0.998


```mermaid
xychart
    title "Load Time vs Memory Usage"
    x-axis "Load Time (ms)" [9,763,33745]
    y-axis "Memory Used (MB)"
    line [512,1056,605264]
```