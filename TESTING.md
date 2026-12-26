# Testing Mouse Navigation

**Environment** — CloudCompare 2.14.0 on Windows x64, Qt 6.8.3, MSVC 2022.

## Integration test

The test used a separate copy of CloudCompare and a synthetic 41 × 41 point cloud. A test plugin sent Qt mouse events to the 3D viewport and measured the projected position of a point, the view matrix and the focal distance. The view used an object-centered orthographic projection.

| Gesture | Observed result |
| --- | --- |
| Drag left button 80 px right | The scene moved 80 px right with no rotation. |
| Drag left button 80 px left and 36 px down | The scene moved 80 px left and 36 px down. |
| Drag right button 36 px up | The scene moved 36 px up. |
| Drag middle button 75 px right and 52 px down | The view rotated. The focal distance stayed at 61.8332. |
| Scroll forward, then back | World units per pixel changed from 0.0388327 to 0.0368911 and then to 0.0387357. |
| Ctrl + left drag | CloudCompare retained its native behavior. |
| Left and middle drags in segmentation mode | The camera stayed still. |

The automated test covered segmentation interaction flags. It did not draw a complete polygon or test physical mouse hardware.

## Manual checks

1. Load a point cloud in the standard 3D view. Drag right with the left button held down. The scene should move right without turning.
2. Double-click a point to set the pivot. Hold the middle button and drag horizontally and vertically. The view should orbit around that point.
3. Scroll in both directions to check zoom. Click an entity to check selection.
4. Start graphical segmentation and draw a polygon with left clicks. Right-click to close the boundary. Cancel segmentation and check that left-drag panning resumes.
