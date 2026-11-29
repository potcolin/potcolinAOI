#include "mainwindow.h"
#include "ui_mainwindow.h"

#include "camera/camera.h"

#include <QStatusBar>

MainWindow::MainWindow(Camera *camera, QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , _camera(camera)
{
    ui->setupUi(this);

    if (_camera) {
        _camera->open();
        statusBar()->showMessage(_camera->message());
    }
}

MainWindow::~MainWindow()
{
    if (_camera)
        _camera->close();

    delete ui;
}
