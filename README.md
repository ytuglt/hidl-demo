# HIDL Demo - Calculator Service

这是一个完整的HIDL（Hardware Interface Definition Language）示例，展示如何在Android中实现HAL层服务。

## 项目概述

本项目实现了一个计算器HIDL服务，提供加减乘除四则运算功能。

### 主要特性

- ✅ 使用HIDL定义HAL接口
- ✅ C++服务端实现（HAL层）
- ✅ C++客户端调用
- ✅ 错误处理（除以零）
- ✅ hwBinder IPC通信
- ✅ init.rc服务配置

## 目录结构

```
hidl_demo/
├── interfaces/                    # HIDL接口定义
│   └── calculator/
│       └── 1.0/
│           ├── ICalculator.hal    # 接口定义文件
│           └── Android.bp         # 接口编译配置
├── service/                       # 服务端实现
│   ├── Calculator.h               # 实现类头文件
│   ├── Calculator.cpp             # 实现类源文件
│   ├── service.cpp                # 服务主程序
│   ├── Android.bp                 # 服务编译配置
│   └── vendor.example.calculator@1.0-service.rc  # init.rc配置
├── client/                        # 客户端实现
│   ├── client.cpp                 # 客户端测试程序
│   └── Android.bp                 # 客户端编译配置
└── README.md                      # 本文档
```

## HIDL接口定义

### ICalculator.hal

```java
package vendor.example.calculator@1.0;

interface ICalculator {
    add(int32_t a, int32_t b) generates (int32_t result);
    subtract(int32_t a, int32_t b) generates (int32_t result);
    multiply(int32_t a, int32_t b) generates (int32_t result);
    divide(int32_t a, int32_t b) generates (int32_t status, int32_t result);
    getVersion() generates (string version);
};
```

## 编译步骤

### 1. 设置HIDL路径

```bash
# 在Android源码根目录执行
export HIDL_ROOT=vendor/example
```

### 2. 编译HIDL接口

```bash
# 生成C++代码
hidl-gen -o $ANDROID_BUILD_TOP/out/soong/.intermediates/frameworks/hidl_demo/interfaces/calculator/1.0/vendor.example.calculator@1.0_genc++/gen \
    -Lc++-sources \
    -rvendor.example:frameworks/hidl_demo/interfaces \
    -randroid.hidl:system/libhidl/transport \
    vendor.example.calculator@1.0

# 或使用mm编译
cd frameworks/hidl_demo/interfaces/calculator/1.0
mm
```

### 3. 编译服务端

```bash
cd frameworks/hidl_demo/service
mm
```

### 4. 编译客户端

```bash
cd frameworks/hidl_demo/client
mm
```

## HIDL代码生成

HIDL工具会自动生成以下文件：

```
out/soong/.intermediates/.../vendor.example.calculator@1.0/
├── ICalculator.h          # 接口基类
├── IHwCalculator.h        # Hardware Binder接口
├── BpHwCalculator.h       # Proxy（客户端使用）
├── BnHwCalculator.h       # Stub（服务端继承）
├── CalculatorAll.cpp      # 所有实现
└── ...
```

## 运行方法

### 方法一：通过init.rc自动启动

1. 将服务配置推送到设备：

```bash
adb root
adb remount
adb push vendor.example.calculator@1.0-service.rc /vendor/etc/init/
```

2. 启动服务：

```bash
adb shell start vendor.example.calculator-1-0
```

3. 运行客户端：

```bash
adb shell
calculator_hidl_client
```

### 方法二：手动运行

1. 启动服务端（终端1）：

```bash
adb shell
/vendor/bin/hw/vendor.example.calculator@1.0-service
```

2. 运行客户端（终端2）：

```bash
adb shell
calculator_hidl_client
```

## 预期输出

### 服务端日志

```
Calculator HAL service ready.
Calculator::getVersion()
Calculator::add(10, 20)
Calculator::subtract(50, 15)
Calculator::multiply(6, 7)
Calculator::divide(100, 4)
Calculator::divide(10, 0)
Division by zero attempted
```

### 客户端日志

```
Successfully connected to Calculator service
Service Version: Calculator HIDL Service v1.0
10 + 20 = 30
50 - 15 = 35
6 * 7 = 42
100 / 4 = 25
Expected error for division by zero, status: -1
Calculator client completed
```

## 关键代码解析

### 1. 服务端实现

```cpp
// Calculator.cpp
Return<int32_t> Calculator::add(int32_t a, int32_t b) {
    return a + b;
}

Return<void> Calculator::divide(int32_t a, int32_t b, divide_cb _hidl_cb) {
    if (b == 0) {
        _hidl_cb(-1, 0);  // 返回错误状态
    } else {
        _hidl_cb(0, a / b);  // 返回成功状态和结果
    }
    return Void();
}
```

### 2. 服务注册

```cpp
// service.cpp
android::sp<ICalculator> service = new Calculator();
configureRpcThreadpool(1, true);
service->registerAsService();  // 注册到hwservicemanager
joinRpcThreadpool();
```

### 3. 客户端调用

```cpp
// client.cpp
android::sp<ICalculator> service = ICalculator::getService();
int32_t result = service->add(10, 20);

service->divide(100, 4, [](int32_t status, int32_t result) {
    if (status == 0) {
        ALOGI("Result: %d", result);
    }
});
```

## HIDL vs AIDL 对比

| 特性 | AIDL | HIDL |
|------|------|------|
| 用途 | Framework内部IPC | Framework-HAL通信 |
| Binder类型 | Binder | hwBinder |
| 进程隔离 | 同一进程或跨进程 | 强制跨进程 |
| 版本管理 | 无内置机制 | 内置版本控制 |
| 向后兼容 | 需手动处理 | 自动向后兼容 |
| Passthrough | 不支持 | 支持 |
| 适用场景 | App-Framework | Framework-HAL |

## HIDL服务注册流程

```
服务端:
1. 创建服务实例: new Calculator()
2. 配置线程池: configureRpcThreadpool()
3. 注册服务: registerAsService()
4. 加入线程池: joinRpcThreadpool()
   ↓
hwservicemanager (记录服务信息)
   ↓
客户端:
1. 获取服务: ICalculator::getService()
2. 调用方法: service->add(10, 20)
```

## HIDL数据类型

### 基本类型
- `int8_t`, `int16_t`, `int32_t`, `int64_t`
- `uint8_t`, `uint16_t`, `uint32_t`, `uint64_t`
- `float`, `double`
- `bool`, `string`

### 复合类型
- `vec<T>`: 动态数组
- `array<T, N>`: 固定大小数组
- `struct`: 结构体
- `enum`: 枚举

### 特殊类型
- `handle`: 文件描述符
- `fmq_sync<T>`: Fast Message Queue（同步）
- `fmq_unsync<T>`: Fast Message Queue（非同步）

## 调试技巧

### 1. 查看HIDL服务

```bash
# 列出所有HIDL服务
adb shell lshal

# 查看特定服务
adb shell lshal | grep calculator
```

### 2. 查看服务状态

```bash
# 查看hwservicemanager
adb shell ps -A | grep hwservicemanager

# 查看calculator服务进程
adb shell ps -A | grep calculator
```

### 3. 查看日志

```bash
# 查看所有日志
adb logcat

# 过滤calculator相关日志
adb logcat | grep -i calculator

# 查看hwBinder相关日志
adb logcat | grep HwBinder
```

### 4. 测试服务连接

```bash
# 使用hidl_test测试接口
adb shell /system/bin/vts_treble_vintf_test
```

## 常见问题

### 1. 服务注册失败

**错误**: `Could not register service for Calculator HAL`

**原因**: hwservicemanager未运行或权限问题

**解决**:
```bash
# 检查hwservicemanager
adb shell ps -A | grep hwservicemanager

# 检查SELinux权限
adb shell getenforce
```

### 2. 客户端无法连接

**错误**: `Failed to get Calculator service`

**原因**: 服务未启动或接口版本不匹配

**解决**:
```bash
# 检查服务是否注册
adb shell lshal | grep calculator

# 手动启动服务
adb shell /vendor/bin/hw/vendor.example.calculator@1.0-service
```

### 3. SELinux权限问题

**解决**: 添加SELinux策略

```
# calculator_service.te
type calculator_service, domain;
type calculator_service_exec, exec_type, vendor_file_type, file_type;

init_daemon_domain(calculator_service)
hwbinder_use(calculator_service)

add_hwservice(calculator_service, calculator_hwservice)
```

## 扩展功能建议

1. **添加异步回调**: 实现oneway方法和回调接口
2. **添加复杂数据类型**: 定义struct和enum
3. **添加FMQ**: 使用Fast Message Queue传输大数据
4. **添加hidl_death_recipient**: 监听服务死亡
5. **添加Passthrough模式**: 支持同进程调用

## 参考资料

- [HIDL官方文档](https://source.android.com/devices/architecture/hidl)
- [HIDL C++用户指南](https://source.android.com/devices/architecture/hidl-cpp)
- [Treble项目](https://source.android.com/devices/architecture)
- Android源码：`hardware/interfaces/`

## 许可证

本示例代码遵循Apache 2.0许可证。
