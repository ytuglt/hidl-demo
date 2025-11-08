#ifndef HIDL_GENERATED_VENDOR_EXAMPLE_CALCULATOR_V1_0_BNHWCALCULATOR_H
#define HIDL_GENERATED_VENDOR_EXAMPLE_CALCULATOR_V1_0_BNHWCALCULATOR_H

#include <vendor/example/calculator/1.0/IHwCalculator.h>

namespace vendor {
namespace example {
namespace calculator {
namespace V1_0 {

struct BnHwCalculator : public ::android::hidl::base::V1_0::BnHwBase {
    explicit BnHwCalculator(const ::android::sp<ICalculator> &_hidl_impl);
    explicit BnHwCalculator(const ::android::sp<ICalculator> &_hidl_impl, const std::string& HidlInstrumentor_package, const std::string& HidlInstrumentor_interface);

    virtual ~BnHwCalculator();

    ::android::status_t onTransact(
            uint32_t _hidl_code,
            const ::android::hardware::Parcel &_hidl_data,
            ::android::hardware::Parcel *_hidl_reply,
            uint32_t _hidl_flags = 0,
            TransactCallback _hidl_cb = nullptr) override;


    /**
     * The pure class is what this class wraps.
     */
    typedef ICalculator Pure;

    /**
     * Type tag for use in template logic that indicates this is a 'native' class.
     */
    typedef ::android::hardware::details::bnhw_tag _hidl_tag;

    ::android::sp<ICalculator> getImpl() { return _hidl_mImpl; }
    // Methods from ::vendor::example::calculator::V1_0::ICalculator follow.
    static ::android::status_t _hidl_add(
            ::android::hidl::base::V1_0::BnHwBase* _hidl_this,
            const ::android::hardware::Parcel &_hidl_data,
            ::android::hardware::Parcel *_hidl_reply,
            TransactCallback _hidl_cb);


    static ::android::status_t _hidl_subtract(
            ::android::hidl::base::V1_0::BnHwBase* _hidl_this,
            const ::android::hardware::Parcel &_hidl_data,
            ::android::hardware::Parcel *_hidl_reply,
            TransactCallback _hidl_cb);


    static ::android::status_t _hidl_multiply(
            ::android::hidl::base::V1_0::BnHwBase* _hidl_this,
            const ::android::hardware::Parcel &_hidl_data,
            ::android::hardware::Parcel *_hidl_reply,
            TransactCallback _hidl_cb);


    static ::android::status_t _hidl_divide(
            ::android::hidl::base::V1_0::BnHwBase* _hidl_this,
            const ::android::hardware::Parcel &_hidl_data,
            ::android::hardware::Parcel *_hidl_reply,
            TransactCallback _hidl_cb);


    static ::android::status_t _hidl_getVersion(
            ::android::hidl::base::V1_0::BnHwBase* _hidl_this,
            const ::android::hardware::Parcel &_hidl_data,
            ::android::hardware::Parcel *_hidl_reply,
            TransactCallback _hidl_cb);



private:
    // Methods from ::vendor::example::calculator::V1_0::ICalculator follow.

    // Methods from ::android::hidl::base::V1_0::IBase follow.
    ::android::hardware::Return<void> ping();
    using getDebugInfo_cb = ::android::hidl::base::V1_0::IBase::getDebugInfo_cb;
    ::android::hardware::Return<void> getDebugInfo(getDebugInfo_cb _hidl_cb);

    ::android::sp<ICalculator> _hidl_mImpl;
};

}  // namespace V1_0
}  // namespace calculator
}  // namespace example
}  // namespace vendor

#endif  // HIDL_GENERATED_VENDOR_EXAMPLE_CALCULATOR_V1_0_BNHWCALCULATOR_H
