#include "cameradevice.h"

CameraDevice::CameraDevice(QObject *parent)
    : Camera(parent)
{
}

CameraDevice::~CameraDevice() = default;

bool CameraDevice::open()
{
    return false;
}

bool CameraDevice::close()
{
    return false;
}
