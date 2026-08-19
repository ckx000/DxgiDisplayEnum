# DxgiDisplayEnum

DXGI Display / Adapter Mapping Tool

用于检测 Windows 系统中 DXGI Adapter、显示输出（DISPLAY）以及物理显示器之间对应关系的小型 C++ 工具。

## 功能

- 枚举系统中的 DXGI Adapter
- 显示 GPU 名称、Vendor ID、Device ID、Subsystem ID
- 获取 Adapter LUID
- 枚举每个 Adapter 对应的 DXGI Output
- 显示 Output 对应的 `\\.\DISPLAYx`
- 获取显示器分辨率、坐标、旋转状态等信息
- 使用 `EnumAdapterByGpuPreference` 分别查看节能和高性能 GPU 的枚举顺序
- 使用 Win32 `EnumDisplayDevicesW` 查看 Windows 显示设备信息
- 建立 HMONITOR、DISPLAY 与 DXGI Output 的对应关系

## 使用场景

适用于排查以下问题：

- 混合显卡 / Optimus 架构下的 GPU 与显示器对应关系
- 某个 DISPLAY 实际由哪块 GPU 输出
- DXGI Adapter LUID 与实际 GPU 的对应关系
- 远程桌面、录屏、串流软件选择错误 GPU 的问题

## 示例

典型结果可能类似：

```text
DXGI Adapter Index : 0
GPU Name           : Intel(R) UHD Graphics 630
Adapter LUID       : 88787

Output 0
DeviceName         : \\.\DISPLAY1
Attached           : TRUE
```

这表示 DISPLAY1 由该 DXGI Adapter 提供。

## 环境
- Windows
- C++
- DirectX / DXGI
- Visual Studio

本项目主要用于硬件与图形栈问题的诊断，不修改系统设置，也不会改变 GPU 配置。