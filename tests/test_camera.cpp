#include "camera/CameraFactory.h"

#include <cassert>

int main() {
    ICamera* usbCamera = CameraFactory::createCamera("USB");
    assert(usbCamera != nullptr);
    assert(usbCamera->getCameraType() == "USB Camera");
    assert(CameraFactory::createCamera("unsupported") == nullptr);

    return 0;
}
