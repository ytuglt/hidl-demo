#include <hidladapter/HidlBinderAdapter.h>
#include <vendor/example/calculator/1.0/ACalculator.h>
int main(int argc, char** argv) {
    return ::android::hardware::adapterMain<
        ::vendor::example::calculator::V1_0::ACalculator>("vendor.example.calculator@1.0", argc, argv);
}
