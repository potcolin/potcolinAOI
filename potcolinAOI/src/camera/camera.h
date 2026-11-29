#ifndef CAMERA_H
#define CAMERA_H

#include <QObject>
#include <QString>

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

    QString message() const { return _message; }

protected:
    void setMessage(const QString &message) { _message = message; }

private:
    QString _message;
};

#endif // CAMERA_H
