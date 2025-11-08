#ifndef __VTS_PROFILER_vendor_example_calculator_V1_0_ICalculator__
#define __VTS_PROFILER_vendor_example_calculator_V1_0_ICalculator__


#include <android-base/logging.h>
#include <hidl/HidlSupport.h>
#include <linux/limits.h>
#include <test/vts/proto/ComponentSpecificationMessage.pb.h>
#include "VtsProfilingInterface.h"

// HACK: NAN is #defined by math.h which gets included by
// ComponentSpecificationMessage.pb.h, but some HALs use
// enums called NAN.  Undefine NAN to work around it.
#undef NAN

#include <vendor/example/calculator/1.0/ICalculator.h>
#include <android/hidl/base/1.0/types.h>


using namespace vendor::example::calculator::V1_0;
using namespace android::hardware;

namespace android {
namespace vts {
extern "C" {

    void HIDL_INSTRUMENTATION_FUNCTION_vendor_example_calculator_V1_0_ICalculator(
            details::HidlInstrumentor::InstrumentationEvent event,
            const char* package,
            const char* version,
            const char* interface,
            const char* method,
            std::vector<void *> *args);
}

}  // namespace vts
}  // namespace android
#endif
