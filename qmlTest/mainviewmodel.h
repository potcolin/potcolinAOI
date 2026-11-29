#pragma once

#include <QObject>
#include <QString>
#include <QStringList>

#include "services/weatherservice.h"

class MainViewModel : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString city READ city NOTIFY cityChanged)
    Q_PROPERTY(QStringList cities READ cities CONSTANT)
    Q_PROPERTY(QString weather READ weather NOTIFY reportChanged)
    Q_PROPERTY(QString temperature READ temperature NOTIFY reportChanged)
    Q_PROPERTY(QString temperatureRange READ temperatureRange NOTIFY reportChanged)
    Q_PROPERTY(QString humidity READ humidity NOTIFY reportChanged)
    Q_PROPERTY(QString wind READ wind NOTIFY reportChanged)
    Q_PROPERTY(QString airQuality READ airQuality NOTIFY reportChanged)
    Q_PROPERTY(QString tip READ tip NOTIFY reportChanged)
    Q_PROPERTY(QString updateTime READ updateTime NOTIFY reportChanged)
    Q_PROPERTY(bool hasReport READ hasReport NOTIFY reportChanged)
    Q_PROPERTY(bool loading READ loading NOTIFY loadingChanged)
    Q_PROPERTY(QString errorMessage READ errorMessage NOTIFY errorMessageChanged)

public:
    explicit MainViewModel(WeatherService *weatherService, QObject *parent = nullptr);

    QString city() const { return m_city; }
    QStringList cities() const { return WeatherService::supportedCities(); }
    QString weather() const { return m_report.weather; }
    QString temperature() const { return m_report.temperature; }
    QString temperatureRange() const;
    QString humidity() const { return m_report.humidity; }
    QString wind() const { return m_report.wind; }
    QString airQuality() const { return m_report.airQuality; }
    QString tip() const { return m_report.tip; }
    QString updateTime() const { return m_report.updateTime; }
    bool hasReport() const { return m_hasReport; }
    bool loading() const { return m_loading; }
    QString errorMessage() const { return m_errorMessage; }

public slots:
    Q_INVOKABLE void refresh();
    Q_INVOKABLE void selectCity(const QString &cityName);

signals:
    void cityChanged();
    void reportChanged();
    void loadingChanged();
    void errorMessageChanged();

private:
    void setLoading(bool loading);
    void setErrorMessage(const QString &message);
    void applyReport(const WeatherReport &report);

    WeatherService *m_weatherService;
    WeatherReport m_report;
    QString m_city;
    QString m_errorMessage;
    bool m_hasReport = false;
    bool m_loading = false;
};
