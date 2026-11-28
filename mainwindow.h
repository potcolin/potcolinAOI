#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class Camera;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(Camera *camera, QWidget *parent = nullptr);
    ~MainWindow() override;

private:
    Ui::MainWindow *ui;
    Camera *_camera = nullptr;
};
#endif // MAINWINDOW_H
