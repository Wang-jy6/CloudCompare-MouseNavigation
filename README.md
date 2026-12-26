# CloudCompare Mouse Navigation

**Drag with the left button to pan. Hold the scroll wheel and drag to orbit. Scroll to zoom.**

[Download for Windows x64](https://github.com/Wang-jy6/CloudCompare-MouseNavigation/releases/latest/download/MouseNavigation.dll) · [Release notes](https://github.com/Wang-jy6/CloudCompare-MouseNavigation/releases) · [简体中文](README.zh-CN.md)

This native CloudCompare plugin changes two mouse gestures in the 3D viewport. It loads automatically and needs no configuration.

## Controls

| Gesture | CloudCompare default | With the plugin |
| --- | --- | --- |
| Left drag | Orbit | **Pan** |
| Middle drag | Smooth zoom | **Orbit** |
| Scroll wheel | Zoom | Zoom |
| Right drag | Pan | Pan |
| Left click or double-click | Select or set pivot | Unchanged |

## Install

Tested on **CloudCompare 2.14.0 for Windows x64 with Qt 6.8.3**. Other versions may require a rebuild.

1. Close CloudCompare and download [MouseNavigation.dll](https://github.com/Wang-jy6/CloudCompare-MouseNavigation/releases/latest/download/MouseNavigation.dll).
2. Right-click the CloudCompare shortcut and choose **Open file location**.
3. Place the DLL in the `plugins` folder next to `CloudCompare.exe`.
4. Start CloudCompare, load a point cloud and drag in the 3D viewport.

There is no toolbar button. The plugin leaves system mouse settings unchanged. To uninstall, close CloudCompare and remove `plugins/MouseNavigation.dll`.

## Scope

The plugin remaps unmodified single-button drags in the standard 3D camera mode. Clicks, double-clicks, wheel events, modifier keys and multi-button gestures pass through. Graphical segmentation, entity transformation and dedicated picking modes keep their usual controls.

To move a selected 2D label in the standard view, hold Ctrl while dragging with the left button. To orbit around a specific point, double-click it first.

## Build from source

1. Prepare the [CloudCompare v2.14.0 source tree](https://github.com/CloudCompare/CloudCompare/tree/v2.14.0) and its submodules. Set up Qt and CMake following the upstream instructions.
2. Copy this repository's `MouseNavigation` folder into `plugins/private/` in the CloudCompare source tree. The plugin's CMake file should be at `plugins/private/MouseNavigation/CMakeLists.txt`.
3. Reconfigure CloudCompare with CMake and build the `MouseNavigation` target using the host application's toolchain. For the official Windows x64 release, use the x64 Release configuration.

[Test notes](TESTING.md) · [Upstream mouse handling](https://github.com/CloudCompare/CloudCompare/blob/v2.14.0/libs/qCC_glWindow/src/ccGLWindowInterface.cpp)

This independent third-party plugin is licensed under the [GNU GPL v2](LICENSE).
