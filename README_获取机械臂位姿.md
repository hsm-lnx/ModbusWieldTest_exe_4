# 获取机械臂当前位姿并保存到origin.JSON文件

## 功能说明

本功能可以获取机械臂的当前位姿信息，并将其保存到`origin.JSON`文件的第一行位置。

## 实现原理

### 1. 获取机械臂当前位姿
使用`rm_get_current_arm_state(robot->handle, &current_state)`函数获取机械臂的当前状态，包括：
- 位置信息：`current_state.pose.position.x/y/z`
- 欧拉角：`current_state.pose.euler.rx/ry/rz`

### 2. 保存到JSON文件
将获取到的位姿数据保存到`origin.JSON`文件的`pose`数组的第一行，格式为：
```json
{
  "pose": [
    [x, y, z, rx, ry, rz],  // 新保存的位姿数据（第一行）
    [x1, y1, z1, rx1, ry1, rz1],  // 原有数据
    ...
  ]
}
```

## 使用方法

### 方法1：通过"回零位"按钮
点击界面上的"回零位"按钮，系统会：
1. 自动连接所有设备
2. 获取当前机械臂位姿并保存到origin.JSON第一行
3. 控制机械臂移动到origin位置

### 方法2：直接调用函数
在代码中直接调用：
```cpp
saveCurrentPoseToOrigin();
```

### 方法3：通过专用按钮（需要添加UI按钮）
如果添加了专用的保存按钮，点击即可保存当前位姿。

## 函数说明

### `saveCurrentPoseToOrigin()`
- **功能**：获取机械臂当前位姿并保存到origin.JSON文件第一行
- **参数**：无
- **返回值**：无
- **异常处理**：
  - 检查机械臂连接状态
  - 检查文件读写权限
  - 显示相应的错误提示

### 主要步骤：
1. 检查机械臂连接状态
2. 调用`rm_get_current_arm_state()`获取当前位姿
3. 读取现有的origin.JSON文件
4. 将新位姿插入到pose数组的第一位
5. 保存更新后的JSON文件
6. 更新内存中的origin变量

## 注意事项

1. **机械臂连接**：使用前确保机械臂已正确连接
2. **文件权限**：确保程序有读写origin.JSON文件的权限
3. **数据格式**：保存的数据格式为[x, y, z, rx, ry, rz]，其中：
   - x, y, z：位置坐标（单位：米）
   - rx, ry, rz：欧拉角（单位：弧度）
4. **文件路径**：文件保存在`rootPath + "\\origin.JSON"`

## 示例代码

```cpp
// 获取机械臂当前位姿
rm_current_arm_state_t current_state;
int ret = rm_get_current_arm_state(robot->handle, &current_state);

if (ret == 0) {
    // 成功获取位姿
    float x = current_state.pose.position.x;
    float y = current_state.pose.position.y;
    float z = current_state.pose.position.z;
    float rx = current_state.pose.euler.rx;
    float ry = current_state.pose.euler.ry;
    float rz = current_state.pose.euler.rz;
    
    // 保存到文件
    saveCurrentPoseToOrigin();
}
```

## 错误处理

函数包含完整的错误处理机制：
- 机械臂未连接时显示警告
- 获取位姿失败时显示错误
- 文件操作失败时显示相应提示
- 成功时显示确认信息 