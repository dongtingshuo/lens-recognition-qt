#include "../src/CameraFactory.h"
#include <iostream>

void testUSBCamera() {
    ICamera* usbCamera = CameraFactory::createCamera("USB");
    if (usbCamera) {
        usbCamera->open();
        std::cout << usbCamera->getCameraType() << std::endl;
        usbCamera->captureImage();
        usbCamera->close();
    } else {
        std::cerr << "Failed to create USB camera." << std::endl;
    }
}

void testToupCamera() {
#ifdef ENABLE_TOUPCAM
    ICamera* toupCamera = CameraFactory::createCamera("Toup");
    if (toupCamera) {
        toupCamera->open();
        std::cout << toupCamera->getCameraType() << std::endl;
        toupCamera->captureImage();
        toupCamera->close();
    } else {
        std::cerr << "Failed to create Toup camera." << std::endl;
    }
#else
    std::cout << "ToupCam support disabled." << std::endl;
#endif
}

int main() {
    std::cout << "Testing USB Camera:" << std::endl;
    testUSBCamera();

    std::cout << "\nTesting Toup Camera:" << std::endl;
    testToupCamera();

    return 0;
}
