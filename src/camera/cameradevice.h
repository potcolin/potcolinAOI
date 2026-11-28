#ifndef CAMERADEVICE_H
#define CAMERADEVICE_H

#include "camera.h"

class CameraDevice final : public Camera
{
    Q_OBJECT

public:
    explicit CameraDevice(QObject *parent = nullptr);
    ~CameraDevice() override;

    bool open() override;
    bool close() override;

private:
    void logMessage();
};

#endif // CAMERADEVICE_H
