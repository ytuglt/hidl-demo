# HIDL 服务调试指南

本文档提供 HIDL 服务运行时没有日志输出或无法正常工作的调试方法。

## 问题：手动 push 服务后没有日志输出

### 1. 重新编译服务

日志问题已修复，重新编译服务：

```bash
# 在 Android 源码根目录执行
cd frameworks/hidl_demo

# 编译服务
mm -j8

# 或者使用 mma 编译整个模块
mma -j8
```

编译产物位置：
- 服务二进制：`out/target/product/<device>/vendor/bin/hw/vendor.example.calculator@1.0-service`

### 2. 正确 Push 到设备

```bash
# 1. 重新挂载系统分区为可写
adb root
adb remount

# 2. Push 服务二进制
adb push out/target/product/<device>/vendor/bin/hw/vendor.example.calculator@1.0-service \
    /vendor/bin/hw/

# 3. 设置正确的权限和 SELinux 上下文
adb shell chmod 755 /vendor/bin/hw/vendor.example.calculator@1.0-service
adb shell chown root:shell /vendor/bin/hw/vendor.example.calculator@1.0-service
adb shell restorecon /vendor/bin/hw/vendor.example.calculator@1.0-service
```

### 3. 检查 hwservicemanager 是否运行

```bash
# 检查 hwservicemanager 进程
adb shell ps -A | grep hwservicemanager

# 如果没有运行，启动它
adb shell start hwservicemanager
```

### 4. 手动启动服务（前台模式，方便调试）

```bash
# 以 root 权限启动服务（前台运行，可以看到输出）
adb shell

# 在设备上执行
su
cd /vendor/bin/hw
./vendor.example.calculator@1.0-service
```

如果服务正常启动，你应该看到：
```
Calculator HAL service ready
```

如果看不到任何输出，可能是日志级别过滤问题。

### 5. 查看实时日志

在另一个终端查看日志：

```bash
# 查看所有日志
adb logcat

# 只看我们的服务日志
adb logcat | grep calculator

# 或者使用 TAG 过滤
adb logcat -s vendor.example.calculator@1.0-service

# 查看 INFO 级别以上的日志
adb logcat *:I | grep calculator
```

### 6. 检查服务是否成功注册

```bash
# 列出所有 HIDL 服务
adb shell lshal

# 查找我们的服务
adb shell lshal | grep calculator

# 或者使用 hwservicemanager 的 list 命令
adb shell service check vendor.example.calculator@1.0::ICalculator/default
```

如果服务注册成功，应该能看到：
```
Service vendor.example.calculator@1.0::ICalculator/default: found
```

### 7. 常见问题排查

#### 问题 A：服务立即退出，没有任何输出

**可能原因**：
- SELinux 权限拒绝
- 依赖库缺失

**解决方法**：
```bash
# 1. 临时禁用 SELinux（仅用于调试）
adb shell setenforce 0

# 2. 检查依赖库
adb shell ldd /vendor/bin/hw/vendor.example.calculator@1.0-service

# 3. 查看 SELinux 拒绝日志
adb logcat -b events | grep avc
```

#### 问题 B：服务启动但注册失败

**日志特征**：
```
Could not register service for Calculator HAL (-1)
```

**可能原因**：
- hwservicemanager 没有运行
- SELinux 策略阻止注册

**解决方法**：
```bash
# 检查 hwservicemanager
adb shell ps -A | grep hwservicemanager

# 查看服务管理器日志
adb logcat -s hwservicemanager

# 临时禁用 SELinux
adb shell setenforce 0
```

#### 问题 C：服务运行但客户端找不到

**解决方法**：
```bash
# 1. 确认服务已注册
adb shell lshal | grep calculator

# 2. 检查服务名称是否正确
# 服务注册名称：vendor.example.calculator@1.0::ICalculator/default

# 3. 重启 hwservicemanager（会重置所有服务）
adb shell stop hwservicemanager
adb shell start hwservicemanager
```

### 8. 使用后台服务模式

如果前台调试没问题，可以以后台服务方式启动：

```bash
# 方式 1：直接后台启动
adb shell /vendor/bin/hw/vendor.example.calculator@1.0-service &

# 方式 2：使用 init 系统启动
# 需要先 push .rc 文件到 /vendor/etc/init/
adb push hidl_demo/service/vendor.example.calculator@1.0-service.rc \
    /vendor/etc/init/

# 重新加载 init 配置
adb shell stop
adb shell start

# 或者只启动我们的服务
adb shell start vendor.example.calculator-1-0
```

### 9. 完整的调试流程

```bash
# 步骤 1：重新编译
cd frameworks/hidl_demo
mm -j8

# 步骤 2：重启设备为 root + remount
adb root
adb remount

# 步骤 3：Push 文件
adb push out/target/product/<device>/vendor/bin/hw/vendor.example.calculator@1.0-service \
    /vendor/bin/hw/
adb shell chmod 755 /vendor/bin/hw/vendor.example.calculator@1.0-service
adb shell restorecon /vendor/bin/hw/vendor.example.calculator@1.0-service

# 步骤 4：临时禁用 SELinux（仅用于调试）
adb shell setenforce 0

# 步骤 5：启动日志监控（在另一个终端）
adb logcat -c
adb logcat | grep -i calculator

# 步骤 6：前台启动服务
adb shell /vendor/bin/hw/vendor.example.calculator@1.0-service

# 步骤 7：如果成功，在另一个终端测试客户端
adb shell /vendor/bin/hw/vendor.example.calculator@1.0-client
```

### 10. 日志级别说明

我们的服务使用以下日志级别：
- `LOG(INFO)` - 常规信息（方法调用等）
- `LOG(WARNING)` - 警告信息（除零等）
- `LOG(ERROR)` - 错误信息（服务注册失败等）

确保 logcat 过滤级别设置正确：
```bash
# 显示 INFO 及以上级别
adb logcat *:I

# 显示所有级别（包括 VERBOSE 和 DEBUG）
adb logcat *:V
```

## 客户端调试

### 测试客户端

```bash
# 编译客户端
cd frameworks/hidl_demo
mm -j8

# Push 客户端到设备
adb push out/target/product/<device>/vendor/bin/hw/vendor.example.calculator@1.0-client \
    /vendor/bin/hw/
adb shell chmod 755 /vendor/bin/hw/vendor.example.calculator@1.0-client

# 运行客户端
adb shell /vendor/bin/hw/vendor.example.calculator@1.0-client
```

### 客户端常见错误

1. **找不到服务**
   ```
   Failed to get service: Transport endpoint is not connected
   ```
   解决：确保服务已启动并注册

2. **权限拒绝**
   ```
   PERMISSION_DENIED
   ```
   解决：检查 SELinux 策略，或临时禁用 SELinux

## SELinux 策略配置（生产环境）

如果要在生产环境使用，需要正确配置 SELinux 策略。

### 1. 查看 SELinux 拒绝日志

```bash
adb logcat -b events | grep avc | grep calculator
```

### 2. 生成策略建议

```bash
# 在设备上收集拒绝日志
adb shell dmesg | grep avc > avc.log

# 使用 audit2allow 生成策略（需要在编译主机上）
audit2allow -i avc.log
```

### 3. 添加策略文件

创建 `device/<manufacturer>/<device>/sepolicy/vendor/calculator_hal.te`：

```
type calculator_hal, domain;
type calculator_hal_exec, exec_type, vendor_file_type, file_type;

init_daemon_domain(calculator_hal)

# 允许注册到 hwservicemanager
add_hwservice(calculator_hal, calculator_hwservice)
allow calculator_hal hwservicemanager_prop:file { read open getattr map };
```

## 性能分析

### 查看服务性能

```bash
# 查看服务 CPU 使用率
adb shell top -n 1 | grep calculator

# 查看服务内存使用
adb shell dumpsys meminfo | grep calculator

# 跟踪系统调用
adb shell strace -p $(adb shell pidof vendor.example.calculator@1.0-service)
```

## 总结

最常见的问题和解决方案：

| 问题 | 原因 | 解决方案 |
|------|------|----------|
| 没有日志输出 | 日志宏错误 | 使用 LOG() 宏而不是 ALOGE/ALOGI |
| 服务立即退出 | SELinux 拒绝 | `adb shell setenforce 0` |
| 注册失败 | hwservicemanager 未运行 | `adb shell start hwservicemanager` |
| 客户端找不到服务 | 服务未注册 | 使用 `lshal` 确认服务状态 |
| 权限拒绝 | 文件权限/SELinux | 设置正确权限和 SELinux 上下文 |

记住：生产环境中不要禁用 SELinux，应该正确配置 SELinux 策略！
