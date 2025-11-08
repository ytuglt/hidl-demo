#ifndef HIDL_GENERATED_VENDOR_EXAMPLE_CALCULATOR_V1_0_BPHWCALCULATOR_H
#define HIDL_GENERATED_VENDOR_EXAMPLE_CALCULATOR_V1_0_BPHWCALCULATOR_H

#include <hidl/HidlTransportSupport.h>

#include <vendor/example/calculator/1.0/IHwCalculator.h>

namespace vendor {
namespace example {
namespace calculator {
namespace V1_0 {

struct BpHwCalculator : public ::android::hardware::BpInterface<ICalculator>, public ::android::hardware::details::HidlInstrumentor {
    explicit BpHwCalculator(const ::android::sp<::android::hardware::IBinder> &_hidl_impl);

    /**
     * The pure class is what this class wraps.
     */
    typedef ICalculator Pure;

    /**
     * Type tag for use in template logic that indicates this is a 'proxy' class.
     */
    typedef ::android::hardware::details::bphw_tag _hidl_tag;

    virtual bool isRemote() const override { return true; }

    void onLastStrongRef(const void* id) override;

    // Methods from ::vendor::example::calculator::V1_0::ICalculator follow.
    static ::android::hardware::Return<int32_t>  _hidl_add(::android::hardware::IInterface* _hidl_this, ::android::hardware::details::HidlInstrumentor *_hidl_this_instrumentor, int32_t a, int32_t b);
    static ::android::hardware::Return<int32_t>  _hidl_subtract(::android::hardware::IInterface* _hidl_this, ::android::hardware::details::HidlInstrumentor *_hidl_this_instrumentor, int32_t a, int32_t b);
    static ::android::hardware::Return<int32_t>  _hidl_multiply(::android::hardware::IInterface* _hidl_this, ::android::hardware::details::HidlInstrumentor *_hidl_this_instrumentor, int32_t a, int32_t b);
    static ::android::hardware::Return<void>  _hidl_divide(::android::hardware::IInterface* _hidl_this, ::android::hardware::details::HidlInstrumentor *_hidl_this_instrumentor, int32_t a, int32_t b, divide_cb _hidl_cb);
    static ::android::hardware::Return<void>  _hidl_getVersion(::android::hardware::IInterface* _hidl_this, ::android::hardware::details::HidlInstrumentor *_hidl_this_instrumentor, getVersion_cb _hidl_cb);

    // Methods from ::vendor::example::calculator::V1_0::ICalculator follow.
    ::android::hardware::Return<int32_t> add(int32_t a, int32_t b) override;
    ::android::hardware::Return<int32_t> subtract(int32_t a, int32_t b) override;
    ::android::hardware::Return<int32_t> multiply(int32_t a, int32_t b) override;
    ::android::hardware::Return<void> divide(int32_t a, int32_t b, divide_cb _hidl_cb) override;
    ::android::hardware::Return<void> getVersion(getVersion_cb _hidl_cb) override;

    // Methods from ::android::hidl::base::V1_0::IBase follow.
    ::android::hardware::Return<void> interfaceChain(interfaceChain_cb _hidl_cb) override;
    ::android::hardware::Return<void> debug(const ::android::hardware::hidl_handle& fd, const ::android::hardware::hidl_vec<::android::hardware::hidl_string>& options) override;
    ::android::hardware::Return<void> interfaceDescriptor(interfaceDescriptor_cb _hidl_cb) override;
    ::android::hardware::Return<void> getHashChain(getHashChain_cb _hidl_cb) override;
    ::android::hardware::Return<void> setHALInstrumentation() override;
    ::android::hardware::Return<bool> linkToDeath(const ::android::sp<::android::hardware::hidl_death_recipient>& recipient, uint64_t cookie) override;
    ::android::hardware::Return<void> ping() override;
    ::android::hardware::Return<void> getDebugInfo(getDebugInfo_cb _hidl_cb) override;
    ::android::hardware::Return<void> notifySyspropsChanged() override;
    ::android::hardware::Return<bool> unlinkToDeath(const ::android::sp<::android::hardware::hidl_death_recipient>& recipient) override;

private:
    std::mutex _hidl_mMutex;
    std::vector<::android::sp<::android::hardware::hidl_binder_death_recipient>> _hidl_mDeathRecipients;
};

}  // namespace V1_0
}  // namespace calculator
}  // namespace example
}  // namespace vendor

#endif  // HIDL_GENERATED_VENDOR_EXAMPLE_CALCULATOR_V1_0_BPHWCALCULATOR_H
