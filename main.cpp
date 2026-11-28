#include "mainwindow.h"

#include <QApplication>
#include <QDir>
#include <spdlog/sinks/rotating_file_sink.h>
#include <spdlog/spdlog.h>

#include "camera/cameradevice.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    // 目录必须自己建，sink 不会自动创建，路径不存在会抛 spdlog_ex
    QDir().mkpath(QStringLiteral("logs"));

    auto logger = spdlog::rotating_logger_mt("aoi", "logs/aoi.log", 5 * 1024 * 1024, 3);
    logger->set_pattern("[%Y-%m-%d %H:%M:%S.%e] [%l] [%t] %v");
    logger->set_level(spdlog::level::debug);

    // 组合根：实现类只在这里出现一次，其余代码只认 Camera 接口。
    // 将来换成厂商 SDK 的相机，只改下面这一行。
    CameraDevice camera;

    MainWindow w(&camera);
    w.show();

    return QApplication::exec();
}
