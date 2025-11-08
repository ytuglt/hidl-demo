#define LOG_TAG "vendor.example.calculator@1.0-service"

#include <android-base/logging.h>
#include <hidl/HidlTransportSupport.h>
#include <hidl/LegacySupport.h>
#include "Calculator.h"

using android::hardware::configureRpcThreadpool;
using android::hardware::joinRpcThreadpool;
using vendor::example::calculator::V1_0::ICalculator;
using vendor::example::calculator::V1_0::implementation::Calculator;

int main() {
    android::sp<ICalculator> service = new Calculator();
    
    // 配置RPC线程池
    configureRpcThreadpool(1, true /* callerWillJoin */);
    
    // 注册服务到hwservicemanager
    android::status_t status = service->registerAsService();
    if (status != android::OK) {
        LOG(ERROR) << "Could not register service for Calculator HAL (" << status << ")";
        return -1;
    }
    
    LOG(INFO) << "Calculator HAL service ready";
    
    // 加入线程池，等待客户端请求
    joinRpcThreadpool();
    
    // 不应该到达这里
    LOG(ERROR) << "Calculator HAL service exited unexpectedly";
    return 1;
}
