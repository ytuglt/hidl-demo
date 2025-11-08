#ifndef VENDOR_EXAMPLE_CALCULATOR_V1_0_CALCULATOR_H
#define VENDOR_EXAMPLE_CALCULATOR_V1_0_CALCULATOR_H

#include <vendor/example/calculator/1.0/ICalculator.h>
#include <hidl/MQDescriptor.h>
#include <hidl/Status.h>

namespace vendor {
namespace example {
namespace calculator {
namespace V1_0 {
namespace implementation {

using ::android::hardware::hidl_string;
using ::android::hardware::Return;
using ::android::hardware::Void;

struct Calculator : public ICalculator {
    // Methods from ::vendor::example::calculator::V1_0::ICalculator follow.
    Return<int32_t> add(int32_t a, int32_t b) override;
    Return<int32_t> subtract(int32_t a, int32_t b) override;
    Return<int32_t> multiply(int32_t a, int32_t b) override;
    Return<void> divide(int32_t a, int32_t b, divide_cb _hidl_cb) override;
    Return<void> getVersion(getVersion_cb _hidl_cb) override;
};

}  // namespace implementation
}  // namespace V1_0
}  // namespace calculator
}  // namespace example
}  // namespace vendor

#endif  // VENDOR_EXAMPLE_CALCULATOR_V1_0_CALCULATOR_H
