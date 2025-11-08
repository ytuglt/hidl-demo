#include "vendor/example/calculator/1.0/Calculator.vts.h"
#include "vts_measurement.h"
#include <android-base/logging.h>
#include <android/hidl/allocator/1.0/IAllocator.h>
#include <fmq/MessageQueue.h>
#include <sys/stat.h>
#include <unistd.h>


using namespace vendor::example::calculator::V1_0;
namespace android {
namespace vts {
bool FuzzerExtended_vendor_example_calculator_V1_0_ICalculator::GetService(bool get_stub, const char* service_name) {
    static bool initialized = false;
    if (!initialized) {
        LOG(INFO) << "HIDL getService";
        if (service_name) {
          LOG(INFO) << "  - service name: " << service_name;
        }
        hw_binder_proxy_ = ::vendor::example::calculator::V1_0::ICalculator::getService(service_name, get_stub);
        if (hw_binder_proxy_ == nullptr) {
            LOG(ERROR) << "getService() returned a null pointer.";
            return false;
        }
        LOG(DEBUG) << "hw_binder_proxy_ = " << hw_binder_proxy_.get();
        initialized = true;
    }
    return true;
}


::android::hardware::Return<int32_t> Vts_vendor_example_calculator_V1_0_ICalculator::add(
    int32_t arg0 __attribute__((__unused__)),
    int32_t arg1 __attribute__((__unused__))) {
    LOG(INFO) << "add called";
    AndroidSystemCallbackRequestMessage callback_message;
    callback_message.set_id(GetCallbackID("add"));
    callback_message.set_name("Vts_vendor_example_calculator_V1_0_ICalculator::add");
    VariableSpecificationMessage* var_msg0 = callback_message.add_arg();
    var_msg0->set_type(TYPE_SCALAR);
    var_msg0->set_scalar_type("int32_t");
    var_msg0->mutable_scalar_value()->set_int32_t(arg0);
    VariableSpecificationMessage* var_msg1 = callback_message.add_arg();
    var_msg1->set_type(TYPE_SCALAR);
    var_msg1->set_scalar_type("int32_t");
    var_msg1->mutable_scalar_value()->set_int32_t(arg1);
    RpcCallToAgent(callback_message, callback_socket_name_);
    return static_cast<int32_t>(0);
}

::android::hardware::Return<int32_t> Vts_vendor_example_calculator_V1_0_ICalculator::subtract(
    int32_t arg0 __attribute__((__unused__)),
    int32_t arg1 __attribute__((__unused__))) {
    LOG(INFO) << "subtract called";
    AndroidSystemCallbackRequestMessage callback_message;
    callback_message.set_id(GetCallbackID("subtract"));
    callback_message.set_name("Vts_vendor_example_calculator_V1_0_ICalculator::subtract");
    VariableSpecificationMessage* var_msg0 = callback_message.add_arg();
    var_msg0->set_type(TYPE_SCALAR);
    var_msg0->set_scalar_type("int32_t");
    var_msg0->mutable_scalar_value()->set_int32_t(arg0);
    VariableSpecificationMessage* var_msg1 = callback_message.add_arg();
    var_msg1->set_type(TYPE_SCALAR);
    var_msg1->set_scalar_type("int32_t");
    var_msg1->mutable_scalar_value()->set_int32_t(arg1);
    RpcCallToAgent(callback_message, callback_socket_name_);
    return static_cast<int32_t>(0);
}

::android::hardware::Return<int32_t> Vts_vendor_example_calculator_V1_0_ICalculator::multiply(
    int32_t arg0 __attribute__((__unused__)),
    int32_t arg1 __attribute__((__unused__))) {
    LOG(INFO) << "multiply called";
    AndroidSystemCallbackRequestMessage callback_message;
    callback_message.set_id(GetCallbackID("multiply"));
    callback_message.set_name("Vts_vendor_example_calculator_V1_0_ICalculator::multiply");
    VariableSpecificationMessage* var_msg0 = callback_message.add_arg();
    var_msg0->set_type(TYPE_SCALAR);
    var_msg0->set_scalar_type("int32_t");
    var_msg0->mutable_scalar_value()->set_int32_t(arg0);
    VariableSpecificationMessage* var_msg1 = callback_message.add_arg();
    var_msg1->set_type(TYPE_SCALAR);
    var_msg1->set_scalar_type("int32_t");
    var_msg1->mutable_scalar_value()->set_int32_t(arg1);
    RpcCallToAgent(callback_message, callback_socket_name_);
    return static_cast<int32_t>(0);
}

::android::hardware::Return<void> Vts_vendor_example_calculator_V1_0_ICalculator::divide(
    int32_t arg0 __attribute__((__unused__)),
    int32_t arg1 __attribute__((__unused__)), std::function<void(int32_t arg0,int32_t arg1)> cb) {
    LOG(INFO) << "divide called";
    AndroidSystemCallbackRequestMessage callback_message;
    callback_message.set_id(GetCallbackID("divide"));
    callback_message.set_name("Vts_vendor_example_calculator_V1_0_ICalculator::divide");
    VariableSpecificationMessage* var_msg0 = callback_message.add_arg();
    var_msg0->set_type(TYPE_SCALAR);
    var_msg0->set_scalar_type("int32_t");
    var_msg0->mutable_scalar_value()->set_int32_t(arg0);
    VariableSpecificationMessage* var_msg1 = callback_message.add_arg();
    var_msg1->set_type(TYPE_SCALAR);
    var_msg1->set_scalar_type("int32_t");
    var_msg1->mutable_scalar_value()->set_int32_t(arg1);
    RpcCallToAgent(callback_message, callback_socket_name_);
    cb(static_cast<int32_t>(0), static_cast<int32_t>(0));
    return ::android::hardware::Void();
}

::android::hardware::Return<void> Vts_vendor_example_calculator_V1_0_ICalculator::getVersion(
    std::function<void(const ::android::hardware::hidl_string& arg0)> cb) {
    LOG(INFO) << "getVersion called";
    AndroidSystemCallbackRequestMessage callback_message;
    callback_message.set_id(GetCallbackID("getVersion"));
    callback_message.set_name("Vts_vendor_example_calculator_V1_0_ICalculator::getVersion");
    RpcCallToAgent(callback_message, callback_socket_name_);
    cb(::android::hardware::hidl_string());
    return ::android::hardware::Void();
}

sp<::vendor::example::calculator::V1_0::ICalculator> VtsFuzzerCreateVts_vendor_example_calculator_V1_0_ICalculator(const string& callback_socket_name) {
    static sp<::vendor::example::calculator::V1_0::ICalculator> result;
    result = new Vts_vendor_example_calculator_V1_0_ICalculator(callback_socket_name);
    return result;
}

bool FuzzerExtended_vendor_example_calculator_V1_0_ICalculator::Fuzz(
    FunctionSpecificationMessage* /*func_msg*/,
    void** /*result*/, const string& /*callback_socket_name*/) {
    return true;
}
bool FuzzerExtended_vendor_example_calculator_V1_0_ICalculator::GetAttribute(
    FunctionSpecificationMessage* /*func_msg*/,
    void** /*result*/) {
    LOG(ERROR) << "attribute not found.";
    return false;
}
bool FuzzerExtended_vendor_example_calculator_V1_0_ICalculator::CallFunction(
    const FunctionSpecificationMessage& func_msg,
    const string& callback_socket_name __attribute__((__unused__)),
    FunctionSpecificationMessage* result_msg) {
    const char* func_name = func_msg.name().c_str();
    if (hw_binder_proxy_ == nullptr) {
        LOG(ERROR) << "hw_binder_proxy_ is null. ";
        return false;
    }
    if (!strcmp(func_name, "add")) {
        int32_t arg0 = 0;
        arg0 = func_msg.arg(0).scalar_value().int32_t();
        int32_t arg1 = 0;
        arg1 = func_msg.arg(1).scalar_value().int32_t();
        LOG(DEBUG) << "local_device = " << hw_binder_proxy_.get();
        int32_t result0 = hw_binder_proxy_->add(arg0, arg1);
        result_msg->set_name("add");
        VariableSpecificationMessage* result_val_0 = result_msg->add_return_type_hidl();
        result_val_0->set_type(TYPE_SCALAR);
        result_val_0->set_scalar_type("int32_t");
        result_val_0->mutable_scalar_value()->set_int32_t(result0);
        return true;
    }
    if (!strcmp(func_name, "subtract")) {
        int32_t arg0 = 0;
        arg0 = func_msg.arg(0).scalar_value().int32_t();
        int32_t arg1 = 0;
        arg1 = func_msg.arg(1).scalar_value().int32_t();
        LOG(DEBUG) << "local_device = " << hw_binder_proxy_.get();
        int32_t result0 = hw_binder_proxy_->subtract(arg0, arg1);
        result_msg->set_name("subtract");
        VariableSpecificationMessage* result_val_0 = result_msg->add_return_type_hidl();
        result_val_0->set_type(TYPE_SCALAR);
        result_val_0->set_scalar_type("int32_t");
        result_val_0->mutable_scalar_value()->set_int32_t(result0);
        return true;
    }
    if (!strcmp(func_name, "multiply")) {
        int32_t arg0 = 0;
        arg0 = func_msg.arg(0).scalar_value().int32_t();
        int32_t arg1 = 0;
        arg1 = func_msg.arg(1).scalar_value().int32_t();
        LOG(DEBUG) << "local_device = " << hw_binder_proxy_.get();
        int32_t result0 = hw_binder_proxy_->multiply(arg0, arg1);
        result_msg->set_name("multiply");
        VariableSpecificationMessage* result_val_0 = result_msg->add_return_type_hidl();
        result_val_0->set_type(TYPE_SCALAR);
        result_val_0->set_scalar_type("int32_t");
        result_val_0->mutable_scalar_value()->set_int32_t(result0);
        return true;
    }
    if (!strcmp(func_name, "divide")) {
        int32_t arg0 = 0;
        arg0 = func_msg.arg(0).scalar_value().int32_t();
        int32_t arg1 = 0;
        arg1 = func_msg.arg(1).scalar_value().int32_t();
        LOG(DEBUG) << "local_device = " << hw_binder_proxy_.get();
        hw_binder_proxy_->divide(arg0, arg1, [&](int32_t arg0 __attribute__((__unused__)),int32_t arg1 __attribute__((__unused__))){
            LOG(INFO) << "callback divide called";
            result_msg->set_name("divide");
            VariableSpecificationMessage* result_val_0 = result_msg->add_return_type_hidl();
            result_val_0->set_type(TYPE_SCALAR);
            result_val_0->set_scalar_type("int32_t");
            result_val_0->mutable_scalar_value()->set_int32_t(arg0);
            VariableSpecificationMessage* result_val_1 = result_msg->add_return_type_hidl();
            result_val_1->set_type(TYPE_SCALAR);
            result_val_1->set_scalar_type("int32_t");
            result_val_1->mutable_scalar_value()->set_int32_t(arg1);
        });
        return true;
    }
    if (!strcmp(func_name, "getVersion")) {
        LOG(DEBUG) << "local_device = " << hw_binder_proxy_.get();
        hw_binder_proxy_->getVersion([&](const ::android::hardware::hidl_string& arg0 __attribute__((__unused__))){
            LOG(INFO) << "callback getVersion called";
            result_msg->set_name("getVersion");
            VariableSpecificationMessage* result_val_0 = result_msg->add_return_type_hidl();
            result_val_0->set_type(TYPE_STRING);
            result_val_0->mutable_string_value()->set_message(arg0.c_str());
            result_val_0->mutable_string_value()->set_length(arg0.size());
        });
        return true;
    }
    if (!strcmp(func_name, "notifySyspropsChanged")) {
        LOG(INFO) << "Call notifySyspropsChanged";
        hw_binder_proxy_->notifySyspropsChanged();
        result_msg->set_name("notifySyspropsChanged");
        return true;
    }
    return false;
}

bool FuzzerExtended_vendor_example_calculator_V1_0_ICalculator::VerifyResults(const FunctionSpecificationMessage& expected_result __attribute__((__unused__)),
    const FunctionSpecificationMessage& actual_result __attribute__((__unused__))) {
    if (!strcmp(actual_result.name().c_str(), "add")) {
        if (actual_result.return_type_hidl_size() != expected_result.return_type_hidl_size() ) { return false; }
        if (actual_result.return_type_hidl(0).scalar_value().int32_t() != expected_result.return_type_hidl(0).scalar_value().int32_t()) { return false; }
        return true;
    }
    if (!strcmp(actual_result.name().c_str(), "subtract")) {
        if (actual_result.return_type_hidl_size() != expected_result.return_type_hidl_size() ) { return false; }
        if (actual_result.return_type_hidl(0).scalar_value().int32_t() != expected_result.return_type_hidl(0).scalar_value().int32_t()) { return false; }
        return true;
    }
    if (!strcmp(actual_result.name().c_str(), "multiply")) {
        if (actual_result.return_type_hidl_size() != expected_result.return_type_hidl_size() ) { return false; }
        if (actual_result.return_type_hidl(0).scalar_value().int32_t() != expected_result.return_type_hidl(0).scalar_value().int32_t()) { return false; }
        return true;
    }
    if (!strcmp(actual_result.name().c_str(), "divide")) {
        if (actual_result.return_type_hidl_size() != expected_result.return_type_hidl_size() ) { return false; }
        if (actual_result.return_type_hidl(0).scalar_value().int32_t() != expected_result.return_type_hidl(0).scalar_value().int32_t()) { return false; }
        if (actual_result.return_type_hidl(1).scalar_value().int32_t() != expected_result.return_type_hidl(1).scalar_value().int32_t()) { return false; }
        return true;
    }
    if (!strcmp(actual_result.name().c_str(), "getVersion")) {
        if (actual_result.return_type_hidl_size() != expected_result.return_type_hidl_size() ) { return false; }
        if (strcmp(actual_result.return_type_hidl(0).string_value().message().c_str(), expected_result.return_type_hidl(0).string_value().message().c_str())!= 0){ return false; }
        return true;
    }
    return false;
}

extern "C" {
android::vts::DriverBase* vts_func_4_vendor_example_calculator_V1_0_ICalculator_() {
    return (android::vts::DriverBase*) new android::vts::FuzzerExtended_vendor_example_calculator_V1_0_ICalculator();
}

android::vts::DriverBase* vts_func_4_vendor_example_calculator_V1_0_ICalculator_with_arg(uint64_t hw_binder_proxy) {
    ::vendor::example::calculator::V1_0::ICalculator* arg = nullptr;
    if (hw_binder_proxy) {
        arg = reinterpret_cast<::vendor::example::calculator::V1_0::ICalculator*>(hw_binder_proxy);
    } else {
        LOG(INFO) << " Creating DriverBase with null proxy.";
    }
    android::vts::DriverBase* result =
        new android::vts::FuzzerExtended_vendor_example_calculator_V1_0_ICalculator(
            arg);
    if (arg != nullptr) {
        arg->decStrong(arg);
    }
    return result;
}

}
}  // namespace vts
}  // namespace android
