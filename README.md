# CloudCompare Mouse Navigation

[English](README.en.md) · [下载 Windows x64 插件](https://github.com/Wang-jy6/CloudCompare-MouseNavigation/releases/download/v1.0.0/MouseNavigation.dll) · [查看发布版本](https://github.com/Wang-jy6/CloudCompare-MouseNavigation/releases)

CloudCompare 的鼠标导航插件。左键拖动时，点云跟着鼠标平移。按住滚轮拖动时，三维视图绕旋转中心转动。

| 鼠标操作 | CloudCompare 默认行为 | 安装插件后 |
| --- | --- | --- |
| 左键拖动 | 旋转 | **平移** |
| 按住中键（滚轮）拖动 | 连续缩放 | **旋转** |
| 滚动滚轮 | 缩放 | 缩放 |
| 右键拖动 | 平移 | 平移 |
| 左键单击、双击 | 选择、设置旋转中心 | 保留原操作 |

## 安装

已在 **CloudCompare 2.14.0，Windows x64，Qt 6.8.3** 上测试。其他版本可能需要重新编译。

1. 关闭 CloudCompare，下载 [MouseNavigation.dll](https://github.com/Wang-jy6/CloudCompare-MouseNavigation/releases/download/v1.0.0/MouseNavigation.dll)。
2. 右键单击 CloudCompare 快捷方式，选择“打开文件所在的位置”。
3. 将 DLL 放进 `CloudCompare.exe` 旁边的 `plugins` 文件夹。
4. 重新打开 CloudCompare，加载点云，在三维视窗中直接拖动。

插件启动时自动生效，不增加工具栏按钮，不修改系统鼠标设置。卸载时，关闭 CloudCompare 并移除 `plugins/MouseNavigation.dll` 即可。

## 使用范围

插件只改变普通相机浏览模式下的无修饰键拖动。单击、双击、滚轮、组合键以及多键同时按下仍由 CloudCompare 处理。图形分割、实体变换和专用拾取模式沿用各工具原有操作。

在普通浏览模式下，如果要拖动已选中的二维标签，可以按住 Ctrl 再用左键拖动。想把旋转中心放在某个点上，可以先双击该点，再按住中键拖动。

## 从源码构建

1. 准备 [CloudCompare v2.14.0 源码](https://github.com/CloudCompare/CloudCompare/tree/v2.14.0) 和对应子模块，按上游说明配置 Qt 与 CMake。
2. 将本仓库的 `MouseNavigation` 文件夹复制到上游源码的 `plugins/private/` 下，确保路径为 `plugins/private/MouseNavigation/CMakeLists.txt`。
3. 重新运行 CMake 配置，用与目标程序匹配的工具链构建 `MouseNavigation` 目标。Windows 官方发行版使用 x64 Release 配置。

## 验证与许可

[测试记录及复测方法](TESTING.md) · [CloudCompare 鼠标处理源码](https://github.com/CloudCompare/CloudCompare/blob/v2.14.0/libs/qCC_glWindow/src/ccGLWindowInterface.cpp)

本项目是独立的第三方插件，遵循 [GNU GPL v2](LICENSE)。
