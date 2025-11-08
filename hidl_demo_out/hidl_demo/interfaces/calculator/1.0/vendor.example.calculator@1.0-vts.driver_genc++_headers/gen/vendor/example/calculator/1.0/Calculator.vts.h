#ifndef __VTS_DRIVER__vendor_example_calculator_V1_0_ICalculator__
#define __VTS_DRIVER__vendor_example_calculator_V1_0_ICalculator__

#undef LOG_TAG
#define LOG_TAG "FuzzerExtended_vendor_example_calculator_V1_0_ICalculator"

#include <log/log.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <driver_base/DriverBase.h>
#include <driver_base/DriverCallbackBase.h>

#include <VtsDriverCommUtil.h>

#include <vendor/example/calculator/1.0/ICalculator.h>
#include <hidl/HidlSupport.h>
#include <android/hidl/base/1.0/types.h>


using namespace vendor::example::calculator::V1_0;
namespace android {
namespace vts {

class Vts_vendor_example_calculator_V1_0_ICalculator : public ::vendor::example::calculator::V1_0::ICalculator, public DriverCallbackBase {
 public:
    Vts_vendor_example_calculator_V1_0_ICalculator(const string& callback_socket_name)
        : callback_socket_name_(callback_socket_name) {};

    virtual ~Vts_vendor_example_calculator_V1_0_ICalculator() = default;

    ::android::hardware::Return<int32_t> add(
        int32_t arg0,
        int32_t arg1) override;

    ::android::hardware::Return<int32_t> subtract(
        int32_t arg0,
        int32_t arg1) override;

    ::android::hardware::Return<int32_t> multiply(
        int32_t arg0,
        int32_t arg1) override;

    ::android::hardware::Return<void> divide(
        int32_t arg0,
        int32_t arg1, std::function<void(int32_t arg0,int32_t arg1)> cb) override;

    ::android::hardware::Return<void> getVersion(
        std::function<void(const ::android::hardware::hidl_string& arg0)> cb) override;


 private:
    string callback_socket_name_;
};

sp<::vendor::example::calculator::V1_0::ICalculator> VtsFuzzerCreateVts_vendor_example_calculator_V1_0_ICalculator(const string& callback_socket_name);

class FuzzerExtended_vendor_example_calculator_V1_0_ICalculator : public DriverBase {
 public:
    FuzzerExtended_vendor_example_calculator_V1_0_ICalculator() : DriverBase(HAL_HIDL), hw_binder_proxy_() {}

    explicit FuzzerExtended_vendor_example_calculator_V1_0_ICalculator(::vendor::example::calculator::V1_0::ICalculator* hw_binder_proxy) : DriverBase(HAL_HIDL), hw_binder_proxy_(hw_binder_proxy) {}
    uint64_t GetHidlInterfaceProxy() const {
        return reinterpret_cast<uintptr_t>(hw_binder_proxy_.get());
    }
 protected:
    bool Fuzz(FunctionSpecificationMessage* func_msg, void** result, const string& callback_socket_name);
    bool CallFunction(const FunctionSpecificationMessage& func_msg, const string& callback_socket_name, FunctionSpecificationMessage* result_msg);
    bool VerifyResults(const FunctionSpecificationMessage& expected_result, const FunctionSpecificationMessage& actual_result);
    bool GetAttribute(FunctionSpecificationMessage* func_msg, void** result);
    bool GetService(bool get_stub, const char* service_name);

 private:
    sp<::vendor::example::calculator::V1_0::ICalculator> hw_binder_proxy_;
};


extern "C" {
extern android::vts::DriverBase* vts_func_4_vendor_example_calculator_V1_0_ICalculator_();
extern android::vts::DriverBase* vts_func_4_vendor_example_calculator_V1_0_ICalculator_with_arg(uint64_t hw_binder_proxy);
}
}  // namespace vts
}  // namespace android
#endif
