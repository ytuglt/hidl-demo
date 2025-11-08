# HIDL Demo 编译指南

## 编译错误修复

### 错误1：找不到package root

**错误信息：**
```
module "vendor.example.calculator@1.0_interface" cannot find package root 'vendor.example'
```

**解决方案：**
已在 `hidl_demo/Android.bp` 中添加：
```bp
hidl_package_root {
    name: "vendor.example",
    path: "frameworks/hidl_demo/interfaces",
}
```

## 正确的编译步骤

### 方法1：分步编译（推荐用于调试）

```bash
# 1. 进入Android源码根目录
cd $ANDROID_BUILD_TOP

# 2. 设置编译环境
source build/envsetup.sh
lunch <your_target>

# 3. 编译HIDL package root
cd frameworks/hidl_demo
mm

# 4. 编译HIDL接口
cd interfaces/calculator/1.0
mm

# 5. 编译服务端
cd ../../service
mm

# 6. 编译客户端
cd ../client
mm
```

### 方法2：一次性编译所有模块

```bash
cd $ANDROID_BUILD_TOP
m vendor.example.calculator@1.0 \
  vendor.example.calculator@1.0-service \
  calculator_hidl_client
```

### 方法3：编译整个hidl_demo目录

```bash
cd $ANDROID_BUILD_TOP/frameworks/hidl_demo
mm
```

## 编译产物位置

编译成功后，产物位置：

```
# HIDL接口库
out/target/product/<device>/vendor/lib64/vendor.example.calculator@1.0.so

# 服务端二进制
out/target/product/<device>/vendor/bin/hw/vendor.example.calculator@1.0-service

# 客户端二进制
out/target/product/<device>/vendor/bin/calculator_hidl_client

# init.rc配置
out/target/product/<device>/vendor/etc/init/vendor.example.calculator@1.0-service.rc
```

## 验证编译

### 检查生成的文件

```bash
# 检查HIDL生成的C++代码
ls out/soong/.intermediates/frameworks/hidl_demo/interfaces/calculator/1.0/vendor.example.calculator@1.0_genc++_headers/gen/vendor/example/calculator/1.0/

# 应该包含：
# - ICalculator.h
# - IHwCalculator.h  
# - BpHwCalculator.h
# - BnHwCalculator.h
# - hwtypes.h
```

### 检查服务端二进制

```bash
file out/target/product/<device>/vendor/bin/hw/vendor.example.calculator@1.0-service
# 应该输出：ELF 64-bit LSB shared object, ARM aarch64...
```

### 检查库依赖

```bash
readelf -d out/target/product/<device>/vendor/bin/hw/vendor.example.calculator@1.0-service | grep NEEDED

# 应该包含：
# libhidlbase.so
# libhidltransport.so
# libutils.so
# liblog.so
# vendor.example.calculator@1.0.so
```

## 常见编译问题

### 问题1：ninja: error: unknown target

**错误：**
```
ninja: error: unknown target 'vendor.example.calculator@1.0'
```

**原因：**
- hidl_package_root 未正确配置
- 编译缓存需要清理

**解决：**
```bash
# 清理编译缓存
make clean
# 或只清理hidl相关
rm -rf out/soong/.intermediates/frameworks/hidl_demo/

# 重新编译
cd frameworks/hidl_demo
mm
```

### 问题2：找不到生成的头文件

**错误：**
```
fatal error: 'vendor/example/calculator/1.0/ICalculator.h' file not found
```

**原因：**
HIDL接口未先编译

**解决：**
```bash
# 必须先编译HIDL接口
cd frameworks/hidl_demo/interfaces/calculator/1.0
mm

# 然后再编译服务端/客户端
cd ../../service
mm
```

### 问题3：链接错误 - undefined reference

**错误：**
```
undefined reference to 'vendor::example::calculator::V1_0::ICalculator::getService()'
```

**原因：**
缺少HIDL接口库依赖

**解决：**
检查 Android.bp 中是否包含：
```bp
shared_libs: [
    "vendor.example.calculator@1.0",  // 必须包含
    ...
]
```

### 问题4：运行时错误 - cannot register service

**错误（运行时）：**
```
Could not register service for Calculator HAL
```

**原因：**
- SELinux权限问题
- hwservicemanager未运行

**解决：**
```bash
# 临时禁用SELinux（仅用于调试）
adb shell setenforce 0

# 检查hwservicemanager
adb shell ps -A | grep hwservicemanager

# 如果未运行，重启设备
adb reboot
```

## 增量编译

修改代码后的增量编译：

```bash
# 只修改了实现代码（Calculator.cpp）
cd frameworks/hidl_demo/service
mm

# 修改了HIDL接口（ICalculator.hal）
cd frameworks/hidl_demo/interfaces/calculator/1.0
mm
# 然后重新编译服务端和客户端
cd ../../service && mm
cd ../client && mm
```

## 清理编译产物

```bash
# 清理整个hidl_demo
cd frameworks/hidl_demo
mm clean

# 或手动删除
rm -rf out/soong/.intermediates/frameworks/hidl_demo/
rm -rf out/target/product/<device>/vendor/bin/hw/vendor.example.calculator@1.0-service
rm -rf out/target/product/<device>/vendor/bin/calculator_hidl_client
```

## 编译优化

### 并行编译

```bash
# 使用更多CPU核心加速编译
mm -j16  # 使用16个并行任务
```

### 只编译需要的架构

```bash
# 如果只需要arm64
export TARGET_ARCH=arm64
mm
```

## 部署到设备

```bash
# 1. 推送服务端
adb push out/target/product/<device>/vendor/bin/hw/vendor.example.calculator@1.0-service /vendor/bin/hw/

# 2. 推送init.rc
adb push hidl_demo/service/vendor.example.calculator@1.0-service.rc /vendor/etc/init/

# 3. 推送客户端
adb push out/target/product/<device>/vendor/bin/calculator_hidl_client /vendor/bin/

# 4. 推送HIDL接口库
adb push out/target/product/<device>/vendor/lib64/vendor.example.calculator@1.0.so /vendor/lib64/

# 5. 设置权限
adb shell chmod 755 /vendor/bin/hw/vendor.example.calculator@1.0-service
adb shell chmod 755 /vendor/bin/calculator_hidl_client
```

## 验证部署

```bash
# 1. 启动服务
adb shell /vendor/bin/hw/vendor.example.calculator@1.0-service &

# 2. 检查服务注册
adb shell lshal | grep calculator

# 应该看到：
# vendor.example.calculator@1.0::ICalculator/default

# 3. 运行客户端
adb shell /vendor/bin/calculator_hidl_client

# 4. 查看日志
adb logcat | grep calculator
```

## 完整的一键编译脚本

创建 `build.sh`:

```bash
#!/bin/bash

set -e

echo "=== 编译HIDL Demo ==="

# 进入Android源码根目录
cd $ANDROID_BUILD_TOP

echo "1. 清理旧的编译产物..."
rm -rf out/soong/.intermediates/frameworks/hidl_demo/

echo "2. 编译hidl_package_root..."
cd frameworks/hidl_demo
mm

echo "3. 编译HIDL接口..."
cd interfaces/calculator/1.0
mm

echo "4. 编译服务端..."
cd ../../service
mm

echo "5. 编译客户端..."
cd ../client
mm

echo "=== 编译完成 ==="
echo "服务端: out/target/product/<device>/vendor/bin/hw/vendor.example.calculator@1.0-service"
echo "客户端: out/target/product/<device>/vendor/bin/calculator_hidl_client"
```

使脚本可执行：
```bash
chmod +x build.sh
./build.sh
