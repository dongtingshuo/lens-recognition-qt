#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "logging/logger.h"
#ifdef ENABLE_NCNN
#include "ncnn/ncnnContext.h"
#endif
#include <opencv2/opencv.hpp>
#include "camera/ICamera.h"
#include "camera/CameraFactory.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_m_btn_open_clicked();

    void on_m_btn_snap_clicked();

    void on_m_cbx_camList_activated(int index);

    void on_comboBox_currentIndexChanged(int index);

    void on_pushButton_2_toggled(bool checked);

private:
    Ui::MainWindow *ui;
    AsyncLogger& logger;
#ifdef ENABLE_NCNN
    ncnnContext ncnnCtx;
#endif
    ICamera* activeCamera = nullptr;
    void populateCameraList();

};
#endif // MAINWINDOW_H
