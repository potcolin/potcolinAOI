#include "cameradevice.h"

#include <spdlog/spdlog.h>

CameraDevice::CameraDevice(QObject *parent)
    : Camera(parent)
{
}

CameraDevice::~CameraDevice() = default;

bool CameraDevice::open()
{
    setMessage(QStringLiteral("相机连接成功，序列号 SN12345 in camera"));
    logMessage();

    return true;
}

bool CameraDevice::close()
{
    setMessage(QStringLiteral("相机已断开连接"));
    logMessage();

    return true;
}

void CameraDevice::logMessage()
{
    if (auto logger = spdlog::get("aoi"); logger)
        logger->info("{}", message().toStdString());
}
