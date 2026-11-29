#pragma once

#include <QObject>
#include <QString>
#include <QStringList>

class QNetworkAccessManager;
class QNetworkReply;

struct WeatherReport
{
    QString city;
    QString weather;
    QString temperature;
    QString high;
    QString low;
    QString humidity;
    QString wind;
    QString airQuality;
    QString tip;
    QString updateTime;
};

class WeatherService : public QObject
{
    Q_OBJECT

public:
    explicit WeatherService(QObject *parent = nullptr);
    ~WeatherService() override;

    static QStringList supportedCities();
    static QString cityKeyFor(const QString &cityName);

    void query(const QString &cityName);

signals:
    void reportReady(const WeatherReport &report);
    void requestFailed(const QString &message);

private:
    void handleReply(QNetworkReply *reply);

    QNetworkAccessManager *m_network;
    QNetworkReply *m_pending = nullptr;
};
