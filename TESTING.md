# v1.0.0 测试记录 / Test notes

Windows x64 · CloudCompare 2.14.0 · Qt 6.8.3 · MSVC 2022

测试使用独立的 CloudCompare 副本和 1,681 个合成点。测试程序向实际三维视窗发送 Qt 鼠标事件，读取相机参数和点的屏幕投影。安装后另行检查了正常启动时的 DLL 加载。

The integration check sent Qt events to a real CloudCompare viewport with a synthetic 41 × 41 point cloud. The view used an object-centered orthographic projection. The installed application also loaded the plugin on a normal launch.

| 手势 / Gesture | 观测结果 / Result |
| --- | --- |
| 左键向右拖动 / Left drag 80 px right | 画面右移 80 px，旋转矩阵未变 / 80 px right, no rotation |
| 左键向左下拖动 / Left drag 80 px left and 36 px down | 画面同向移动 / 80 px left and 36 px down |
| 右键向上拖动 / Right drag 36 px up | 画面上移 36 px / 36 px up |
| 中键拖动 / Middle drag | 旋转矩阵变化，焦距保持 61.8332 / Rotation changed, focal distance unchanged |
| 滚轮向前、向后 / Wheel forward and back | 每像素对应的场景距离 / World units per pixel 0.0388327 → 0.0368911 → 0.0387357 |
| Ctrl + 左键 / Ctrl + left drag | 保留原生拖动行为 / Native drag behavior retained |
| 分割交互模式 / Segmentation interaction mode | 左键和中键拖动未改变相机 / Camera unchanged for both drags |

## 手动复测 / Manual checks

1. 在普通三维视图中载入点云，左键向右拖动。确认点云向右移动，朝向保持不变。
2. 双击点云上的一点，再按住中键左右、上下拖动。确认视角绕该点转动。
3. 前后滚动滚轮，确认画面放大、缩小。单击选择实体，检查原有选择行为。
4. 进入图形分割工具，确认左键仍可画多边形，右键可闭合边界。取消分割后再次测试平移。

These steps exercise pan, orbit, wheel zoom, native selection and the segmentation tool. The automated check covered the segmentation interaction flags only. It did not draw a complete polygon or test physical mouse hardware.
