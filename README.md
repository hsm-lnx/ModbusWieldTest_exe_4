<img width="472" height="922" alt="image" src="https://github.com/user-attachments/assets/d259d085-6b94-4dc7-a571-9dc838492ead" />  

# 版本 v1.1 功能更新
## 1. 代码模块化重构
将 `mainwindow.cpp` 中的代码拆分至 8 个独立模块源文件，简化主文件逻辑：
- `mainwindow_modbus.cpp`
- `mainwindow_robot.cpp`
- `mainwindow_database.cpp`
- `mainwindow_image.cpp`
- `mainwindow_path.cpp`
- `mainwindow_ui.cpp`
- `mainwindow_welding.cpp`
- `mainwindow_chuck.cpp`

> 注：`mainwindow.cpp` 仅保留**构造函数、析构函数、事件过滤函数**。

## 2. 新增 TCP 心跳检测功能
在以下文件中实现 TCP 心跳检测逻辑：
- `mainwindow_modbus.cpp`
- `mainwindow_robot.cpp`
- `robot/robot.cpp`
- `robot/robot.h`

> 配套修改：`mainwindow.h` 中新增/更新对应槽函数，所有修改均已添加注释。

## 3. 核心算法归集
FROSAC 核心算法代码全部集中至 `mainwindow_image.cpp`。
