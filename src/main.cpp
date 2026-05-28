#include "ui/mainwindow.h"
#include <QApplication>

/**
 * @brief 程序的主入口点。
 *
 * 创建 QApplication 实例和主窗口，并启动事件循环。
 *
 * @param argc 命令行参数计数
 * @param argv 命令行参数数组
 * @return 程序的退出状态
 */
int main(int argc, char *argv[])
{
    QApplication a(argc, argv); // 创建 QApplication 实例

    QApplication::setStyle("Fusion"); // 设置全局样式

    MainWindow w; // 创建主窗口实例
    w.setWindowTitle("My Qt Application"); // 设置窗口标题
    w.resize(800, 600); // 设置窗口大小

    // 设置应用程序图标
    // a.setWindowIcon(QIcon(":/icons/app_icon.png")); // 设置窗口图标

    // 加载样式表以自定义界面
    // QFile file(":/styles/style.qss");
    // if (file.open(QFile::ReadOnly)) {
    //     QString styleSheet = QLatin1String(file.readAll());
    //     a.setStyleSheet(styleSheet); // 应用样式表
    // }

    w.show(); // 显示主窗口

    return a.exec(); // 启动事件循环
}
