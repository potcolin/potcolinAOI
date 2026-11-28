#ifndef CAMERA_H
#define CAMERA_H

#include <QObject>

class Camera : public QObject
{
    Q_OBJECT

public:
    explicit Camera(QObject *parent = nullptr)
        : QObject(parent)
    {
    }

    ~Camera() override = default;

    virtual bool open() = 0;
    virtual bool close() = 0;
};

#endif // CAMERA_H
