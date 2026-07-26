#include "mainwindow.h"
#include "./ui_mainwindow.h"


#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , logger(AsyncLogger::getInstance())
{
    ui->setupUi(this);
#ifdef ENABLE_NCNN
    ncnnCtx.setDevice(ncnnContext::GPU);
#endif
    populateCameraList();

}

MainWindow::~MainWindow()
{
    if (activeCamera) {
        activeCamera->close();
    }
    delete ui;
}

void MainWindow::populateCameraList()
{
    ui->m_cbx_camList->clear();
    ui->m_cbx_camList->addItem(tr("USB camera 0"), QStringLiteral("USB"));
#ifdef ENABLE_TOUPCAM
    if (ICamera* camera = CameraFactory::createCamera("Toup")) {
        const auto cameras = camera->getAvailableCameras();
        for (std::size_t index = 0; index < cameras.size(); ++index) {
            ui->m_cbx_camList->addItem(
                QString::fromStdString(cameras[index].displayName),
                QStringLiteral("Toup:%1").arg(index));
        }
    }
#endif
}

void MainWindow::on_m_btn_open_clicked()
{
    if (activeCamera) {
        activeCamera->close();
        activeCamera = nullptr;
    }

    const QString cameraId = ui->m_cbx_camList->currentData().toString();
    const bool isToupCam = cameraId.startsWith(QStringLiteral("Toup:"));
    activeCamera = CameraFactory::createCamera(isToupCam ? "Toup" : "USB");
    if (!activeCamera) {
        QMessageBox::warning(this, tr("Camera"), tr("The selected camera backend is unavailable."));
        return;
    }

    const int index = isToupCam ? cameraId.section(':', 1).toInt() : 0;
    activeCamera->open(index);
    ui->statusbar->showMessage(tr("Camera open requested: %1").arg(ui->m_cbx_camList->currentText()));
}


void MainWindow::on_m_btn_snap_clicked()
{
    if (!activeCamera) {
        QMessageBox::information(this, tr("Capture"), tr("Open a camera before capturing an image."));
        return;
    }

    ImageData frame = activeCamera->captureImage();
    // 处理返回的图像数据
    if (std::holds_alternative<cv::Mat>(frame)) {
        const cv::Mat image = std::get<cv::Mat>(frame);
        cv::Mat rgbImage;
        cv::cvtColor(image, rgbImage, cv::COLOR_BGR2RGB);
        // 将 cv::Mat 转换为 QImage
        QImage qImage(rgbImage.data, rgbImage.cols, rgbImage.rows,
                      rgbImage.step[0], QImage::Format_RGB888);

        // 设置 QImage 到 QLabel
        ui->label->setPixmap(QPixmap::fromImage(qImage.copy()));
        ui->label->setScaledContents(true); // 使 QLabel 根据图像大小缩放
    } else {
        QMessageBox::warning(this, tr("Capture"), tr("No image was received from the camera."));
    }
}


void MainWindow::on_m_cbx_camList_activated(int index)
{
    Q_UNUSED(index);
    if (activeCamera) {
        activeCamera->close();
        activeCamera = nullptr;
    }
    logger.info("cam");
}


void MainWindow::on_comboBox_currentIndexChanged(int index)
{
    Q_UNUSED(index);
}


void MainWindow::on_pushButton_2_toggled(bool checked)
{
    Q_UNUSED(checked);
}
