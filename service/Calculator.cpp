#include "Calculator.h"
#include <android-base/logging.h>

namespace vendor {
namespace example {
namespace calculator {
namespace V1_0 {
namespace implementation {

// Methods from ::vendor::example::calculator::V1_0::ICalculator follow.
Return<int32_t> Calculator::add(int32_t a, int32_t b) {
    LOG(INFO) << "Calculator::add(" << a << ", " << b << ")";
    return a + b;
}

Return<int32_t> Calculator::subtract(int32_t a, int32_t b) {
    LOG(INFO) << "Calculator::subtract(" << a << ", " << b << ")";
    return a - b;
}

Return<int32_t> Calculator::multiply(int32_t a, int32_t b) {
    LOG(INFO) << "Calculator::multiply(" << a << ", " << b << ")";
    return a * b;
}

Return<void> Calculator::divide(int32_t a, int32_t b, divide_cb _hidl_cb) {
    LOG(INFO) << "Calculator::divide(" << a << ", " << b << ")";
    
    if (b == 0) {
        LOG(WARNING) << "Division by zero attempted";
        _hidl_cb(-1, 0);  // 返回错误状态
    } else {
        _hidl_cb(0, a / b);  // 返回成功状态和结果
    }
    
    return Void();
}

Return<void> Calculator::getVersion(getVersion_cb _hidl_cb) {
    LOG(INFO) << "Calculator::getVersion()";
    _hidl_cb("Calculator HIDL Service v1.0");
    return Void();
}

}  // namespace implementation
}  // namespace V1_0
}  // namespace calculator
}  // namespace example
}  // namespace vendor
