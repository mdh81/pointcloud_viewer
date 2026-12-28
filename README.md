## Purpose

WebGL-based point cloud viewer

### Design Philosophy

- Focus on core functionality -- use dependencies for everything else
- Radically simple code 
    - Rule-of-zero for classes until complexity dictates otherwise
- Single universal platform - Web Browser 

### Build

This project uses cmake presets to manage the build

There are two configure presets: `web` and `web-debug` and they can be run this way:

```bash 
cmake --preset web-debug
cmake --build --preset web-debug --parallel 
```

### Run

For running the debug build do

```bash
emrun --serve-root . --browser chromimum bld/web-debug/pointcloudviewer.html
```

Chrome, try as I may, will not allow stepping through the c++ sources in dev tools, but chromium does. Omitting --browser will launch
app in default browser
