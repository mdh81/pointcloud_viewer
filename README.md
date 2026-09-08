## Purpose

This is a opengl-based point cloud viewer

### Design Philospohy

- Focus on core functionality -- use dependencies for everything else
- Radically simple code 
    - Rule-of-zero for design patterns until complexity dictates otherwise 
    - Rule-of-zero for classes until complexity dictates otherwise
- Run on single platform and run well. Portability will be accomplished in separate projects 

### Build

This project uses cmake presets to manage the build

There are two configure presets: debug and release and they can be run this way

```bash 
cmake --preset debug
```

Once the build is configured with the configure preset, run the cmake build command manually. For instance, 

```bash
cmake --build bld/debug --parallel 
```
