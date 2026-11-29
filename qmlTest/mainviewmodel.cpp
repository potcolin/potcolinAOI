#include "mainviewmodel.h"

#include <QRegularExpression>

MainViewModel::MainViewModel(WeatherService *weatherService, QObject *parent)
    : QObject(parent)
    , m_weatherService(weatherService)
    , m_city(WeatherService::supportedCities().value(0))
{
    connect(m_weatherService, &WeatherService::reportReady,
            this, &MainViewModel::applyReport);
    connect(m_weatherService, &WeatherService::requestFailed,
            this, [this](const QString &message) {
                setLoading(false);
                setErrorMessage(message);
            });
}

QString MainViewModel::temperatureRange() const
{
    const auto format = [](const QString &source) {
        static const QRegularExpression pattern(QStringLiteral("-?\\d+"));
        const QRegularExpressionMatch match = pattern.match(source);
        return match.hasMatch() ? match.captured(0) + QStringLiteral("℃") : source;
    };

    if (m_report.high.isEmpty() || m_report.low.isEmpty())
        return {};
    return QStringLiteral("%1 / %2").arg(format(m_report.high), format(m_report.low));
}

void MainViewModel::refresh()
{
    if (m_loading)
        return;

    setErrorMessage({});
    setLoading(true);
    m_weatherService->query(m_city);
}

void MainViewModel::selectCity(const QString &cityName)
{
    if (cityName.isEmpty() || cityName == m_city)
        return;

    m_city = cityName;
    emit cityChanged();

    setErrorMessage({});
    setLoading(true);
    m_weatherService->query(m_city);
}

void MainViewModel::setLoading(bool loading)
{
    if (m_loading == loading)
        return;
    m_loading = loading;
    emit loadingChanged();
}

void MainViewModel::setErrorMessage(const QString &message)
{
    if (m_errorMessage == message)
        return;
    m_errorMessage = message;
    emit errorMessageChanged();
}

void MainViewModel::applyReport(const WeatherReport &report)
{
    m_report = report;
    m_hasReport = true;
    setLoading(false);
    setErrorMessage({});
    emit reportChanged();
}
