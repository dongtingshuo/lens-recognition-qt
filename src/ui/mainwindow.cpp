#include "mainwindow.h"
#include "./ui_mainwindow.h"


#include <thread> // 包含线程库
#include <chrono> // 包含时间库

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent),logger(AsyncLogger::getInstance())
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
#ifdef ENABLE_TOUPCAM
    toupCamera = CameraFactory::createCamera("Toup");
#endif
#ifdef ENABLE_NCNN
    ncnnCtx.setDevice(ncnnContext::GPU);
#endif
    testCamera();

}

MainWindow::~MainWindow()
{
    // logger.info("hello!end;");

    delete ui;
}

void MainWindow::testCamera()
{
    std::cout << "Testing USB Camera:" << std::endl;
    ICamera* usbCamera = CameraFactory::createCamera("USB");
    spdlog::info(usbCamera->getAvailableCameras().size());
    if (usbCamera && usbCamera->getAvailableCameras().size()) {
        usbCamera->open();
        std::cout << usbCamera->getCameraType() << std::endl;
        usbCamera->captureImage();
        usbCamera->close();
    } else {
        std::cerr << "Failed to create USB camera." << std::endl;
    }


#ifdef ENABLE_TOUPCAM
    std::cout << "\nTesting Toup Camera:" << std::endl;

    if (toupCamera && toupCamera->getAvailableCameras().size()) {
        auto cameras = toupCamera->getAvailableCameras();
        for (const auto& camera : cameras) {
            std::cout << "Camera ID: " << camera.id
                      << ", Display Name: " << camera.displayName << std::endl;
        }
        toupCamera->open();
        std::vector<std::string> resolutionList;
        toupCamera->getResolution(resolutionList);
        std::cout << "Available resolutions:" << std::endl;
        for (const auto& resolution : resolutionList) {
            std::cout << resolution << std::endl;
        }
        // toupCamera->close();
    } else {
        std::cerr << "Failed to create Toup camera." << std::endl;
    }
#endif
}

void MainWindow::on_m_btn_open_clicked()
{
    // ui->m_btn_open
}


void MainWindow::on_m_btn_snap_clicked()
{
    // 暂停 30 毫秒
    std::this_thread::sleep_for(std::chrono::milliseconds(30));
    ImageData frame =  toupCamera->captureImage();
    // 处理返回的图像数据
    if (std::holds_alternative<cv::Mat>(frame)) {
        cv::Mat image = std::get<cv::Mat>(frame);
    // cv::cvtColor(image, image, cv::COLOR_RGB2BGR);
        // 将 cv::Mat 转换为 QImage
        QImage qImage(image.data, image.cols, image.rows, image.step[0], QImage::Format_RGB888);

        // 设置 QImage 到 QLabel
        ui->label->setPixmap(QPixmap::fromImage(qImage));
        ui->label->setScaledContents(true); // 使 QLabel 根据图像大小缩放
    } else {
        std::cerr << "Failed to capture image." << std::endl;
    }
}


void MainWindow::on_m_cbx_camList_activated(int index)
{
    qDebug() << ui->m_cbx_camList->currentText();
    logger.info("cam");
}


void MainWindow::on_comboBox_currentIndexChanged(int index)
{

}


void MainWindow::on_pushButton_2_toggled(bool checked)
{

}

