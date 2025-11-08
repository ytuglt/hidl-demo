#include <vendor/example/calculator/1.0/ACalculator.h>
#include <hidladapter/HidlBinderAdapter.h>
#include <vendor/example/calculator/1.0/ICalculator.h>
#include <android/hidl/base/1.0/ABase.h>

namespace vendor {
namespace example {
namespace calculator {
namespace V1_0 {

ACalculator::ACalculator(const ::android::sp<::vendor::example::calculator::V1_0::ICalculator>& impl) : mImpl(impl) {}// Methods from ::vendor::example::calculator::V1_0::ICalculator follow.
::android::hardware::Return<int32_t> ACalculator::add(int32_t a, int32_t b){
    auto _hidl_out = mImpl->add(
        a,
        b);
    if (!_hidl_out.isOkUnchecked()) {
        return _hidl_out;
    }return _hidl_out;
}
::android::hardware::Return<int32_t> ACalculator::subtract(int32_t a, int32_t b){
    auto _hidl_out = mImpl->subtract(
        a,
        b);
    if (!_hidl_out.isOkUnchecked()) {
        return _hidl_out;
    }return _hidl_out;
}
::android::hardware::Return<int32_t> ACalculator::multiply(int32_t a, int32_t b){
    auto _hidl_out = mImpl->multiply(
        a,
        b);
    if (!_hidl_out.isOkUnchecked()) {
        return _hidl_out;
    }return _hidl_out;
}
::android::hardware::Return<void> ACalculator::divide(int32_t a, int32_t b, divide_cb _hidl_cb){
    divide_cb _hidl_cb_wrapped = [&](int32_t status, int32_t result) {
        return _hidl_cb(
            status,
            result);
    };
    auto _hidl_out = mImpl->divide(
        a,
        b,
        _hidl_cb_wrapped);
    return _hidl_out;
}
::android::hardware::Return<void> ACalculator::getVersion(getVersion_cb _hidl_cb){
    getVersion_cb _hidl_cb_wrapped = [&](const ::android::hardware::hidl_string& version) {
        return _hidl_cb(
            version);
    };
    auto _hidl_out = mImpl->getVersion(
        _hidl_cb_wrapped);
    return _hidl_out;
}

// Methods from ::android::hidl::base::V1_0::IBase follow.

}  // namespace V1_0
}  // namespace calculator
}  // namespace example
}  // namespace vendor

