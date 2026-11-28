#include "mainwindow.h"

#include <QApplication>
#include <spdlog/spdlog.h>
#include <spdlog/sinks/rotating_file_sink.h>
#include <QDir>


int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    MainWindow w;
    w.show();

    // 目录必须自己建，sink 不会自动创建，路径不存在会抛 spdlog_ex
    QDir().mkpath(QStringLiteral("logs"));

    auto logger = spdlog::rotating_logger_mt("aoi", "logs/aoi.log", 5 * 1024 * 1024, 3);
    logger->set_pattern("[%Y-%m-%d %H:%M:%S.%e] [%l] [%t] %v");
    logger->set_level(spdlog::level::debug);

    logger->info("相机连接成功，序列号 {}", "SN12345");

    return QApplication::exec();
}
