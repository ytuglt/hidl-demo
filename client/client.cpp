#define LOG_TAG "calculator-client"

#include <android-base/logging.h>
#include <vendor/example/calculator/1.0/ICalculator.h>

using vendor::example::calculator::V1_0::ICalculator;
using android::sp;
using android::hardware::Return;

int main() {
    android::sp<ICalculator> service = ICalculator::getService();
    if (service == nullptr) {
        LOG(ERROR) << "Failed to get Calculator service";
        return -1;
    }
    
    LOG(INFO) << "Successfully connected to Calculator service";
    
    // 测试getVersion
    service->getVersion([](const android::hardware::hidl_string& version) {
        LOG(INFO) << "Service Version: " << version.c_str();
    });
    
    // 测试add
    int32_t result = service->add(10, 20);
    LOG(INFO) << "10 + 20 = " << result;
    
    // 测试subtract
    result = service->subtract(50, 15);
    LOG(INFO) << "50 - 15 = " << result;
    
    // 测试multiply
    result = service->multiply(6, 7);
    LOG(INFO) << "6 * 7 = " << result;
    
    // 测试divide
    service->divide(100, 4, [](int32_t status, int32_t result) {
        if (status == 0) {
            LOG(INFO) << "100 / 4 = " << result;
        } else {
            LOG(ERROR) << "Division failed with status: " << status;
        }
    });
    
    // 测试除以零
    service->divide(10, 0, [](int32_t status, int32_t result) {
        if (status == 0) {
            LOG(INFO) << "10 / 0 = " << result;
        } else {
            LOG(INFO) << "Expected error for division by zero, status: " << status;
        }
    });
    
    LOG(INFO) << "Calculator client completed";
    return 0;
}
