#ifndef HIDL_GENERATED_VENDOR_EXAMPLE_CALCULATOR_V1_0_ACALCULATOR_H
#define HIDL_GENERATED_VENDOR_EXAMPLE_CALCULATOR_V1_0_ACALCULATOR_H

#include <vendor/example/calculator/1.0/ICalculator.h>
namespace vendor {
namespace example {
namespace calculator {
namespace V1_0 {

class ACalculator : public ::vendor::example::calculator::V1_0::ICalculator {
    public:
    typedef ::vendor::example::calculator::V1_0::ICalculator Pure;
    ACalculator(const ::android::sp<::vendor::example::calculator::V1_0::ICalculator>& impl);
    // Methods from ::vendor::example::calculator::V1_0::ICalculator follow.
    virtual ::android::hardware::Return<int32_t> add(int32_t a, int32_t b) override;
    virtual ::android::hardware::Return<int32_t> subtract(int32_t a, int32_t b) override;
    virtual ::android::hardware::Return<int32_t> multiply(int32_t a, int32_t b) override;
    virtual ::android::hardware::Return<void> divide(int32_t a, int32_t b, divide_cb _hidl_cb) override;
    virtual ::android::hardware::Return<void> getVersion(getVersion_cb _hidl_cb) override;

    // Methods from ::android::hidl::base::V1_0::IBase follow.

    private:
    ::android::sp<::vendor::example::calculator::V1_0::ICalculator> mImpl;
};

}  // namespace V1_0
}  // namespace calculator
}  // namespace example
}  // namespace vendor
#endif // HIDL_GENERATED_VENDOR_EXAMPLE_CALCULATOR_V1_0_ACALCULATOR_H
