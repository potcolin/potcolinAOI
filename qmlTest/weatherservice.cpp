#include "weatherservice.h"

#include <QHash>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QUrl>

#include <chrono>

namespace {

const QString kEndpoint = QStringLiteral("http://t.weather.itboy.net/api/weather/city/");

struct CityEntry
{
    const char *name;
    const char *key;
};

const CityEntry kCities[] = {
    {"北京", "101010100"}, {"上海", "101020100"}, {"天津", "101030100"}, {"重庆", "101040100"},
    {"广州", "101280101"}, {"深圳", "101280601"}, {"杭州", "101210101"}, {"南京", "101190101"},
    {"苏州", "101190401"}, {"武汉", "101200101"}, {"成都", "101270101"}, {"西安", "101110101"},
    {"沈阳", "101070101"}, {"大连", "101070201"}, {"青岛", "101120201"}, {"郑州", "101180101"},
    {"长沙", "101250101"}, {"合肥", "101220101"}, {"福州", "101230101"}, {"厦门", "101230201"},
    {"昆明", "101290101"}, {"南宁", "101300101"}, {"海口", "101310101"}, {"贵阳", "101260101"},
    {"哈尔滨", "101050101"}, {"长春", "101060101"}, {"石家庄", "101090101"}, {"太原", "101100101"},
    {"济南", "101120101"}, {"南昌", "101240101"}, {"兰州", "101160101"}, {"乌鲁木齐", "101130101"},
};

const QHash<QString, QString> &cityTable()
{
    static const QHash<QString, QString> table = [] {
        QHash<QString, QString> map;
        for (const CityEntry &entry : kCities)
            map.insert(QString::fromUtf8(entry.name), QString::fromLatin1(entry.key));
        return map;
    }();
    return table;
}

} // namespace

WeatherService::WeatherService(QObject *parent)
    : QObject(parent)
    , m_network(new QNetworkAccessManager(this))
{
}

WeatherService::~WeatherService()
{
    if (m_pending) {
        m_pending->disconnect(this);
        m_pending->abort();
    }
}

QStringList WeatherService::supportedCities()
{
    QStringList names;
    names.reserve(int(std::size(kCities)));
    for (const CityEntry &entry : kCities)
        names.append(QString::fromUtf8(entry.name));
    return names;
}

QString WeatherService::cityKeyFor(const QString &cityName)
{
    const QHash<QString, QString> &table = cityTable();
    QString name = cityName.trimmed();
    if (table.contains(name))
        return table.value(name);
    if (name.endsWith(QLatin1Char(u'市')))
        return table.value(name.chopped(1));
    return {};
}

void WeatherService::query(const QString &cityName)
{
    if (m_pending) {
        m_pending->disconnect(this);
        m_pending->abort();
        m_pending->deleteLater();
        m_pending = nullptr;
    }

    const QString cityKey = cityKeyFor(cityName);
    if (cityKey.isEmpty()) {
        emit requestFailed(tr("暂不支持城市“%1”").arg(cityName));
        return;
    }

    QNetworkRequest request(QUrl(kEndpoint + cityKey));
    request.setHeader(QNetworkRequest::UserAgentHeader, QStringLiteral("qmlTest/1.0"));
    request.setAttribute(QNetworkRequest::RedirectPolicyAttribute,
                         QNetworkRequest::NoLessSafeRedirectPolicy);
    request.setTransferTimeout(std::chrono::seconds(8));

    QNetworkReply *reply = m_network->get(request);
    m_pending = reply;

    connect(reply, &QNetworkReply::finished, this, [this, reply] {
        if (m_pending == reply)
            m_pending = nullptr;
        handleReply(reply);
        reply->deleteLater();
    });
}

void WeatherService::handleReply(QNetworkReply *reply)
{
    if (reply->error() == QNetworkReply::OperationCanceledError)
        return;

    if (reply->error() != QNetworkReply::NoError) {
        emit requestFailed(tr("网络请求失败：%1").arg(reply->errorString()));
        return;
    }

    QJsonParseError parseError {};
    const QJsonDocument document = QJsonDocument::fromJson(reply->readAll(), &parseError);
    if (parseError.error != QJsonParseError::NoError || !document.isObject()) {
        emit requestFailed(tr("天气数据解析失败：%1").arg(parseError.errorString()));
        return;
    }

    const QJsonObject root = document.object();
    if (root.value(QStringLiteral("status")).toInt() != 200) {
        emit requestFailed(root.value(QStringLiteral("message")).toString(tr("天气接口返回异常")));
        return;
    }

    const QJsonObject data = root.value(QStringLiteral("data")).toObject();
    const QJsonArray forecast = data.value(QStringLiteral("forecast")).toArray();
    if (forecast.isEmpty()) {
        emit requestFailed(tr("天气接口未返回预报数据"));
        return;
    }

    const QJsonObject today = forecast.first().toObject();
    const QJsonObject cityInfo = root.value(QStringLiteral("cityInfo")).toObject();

    WeatherReport report;
    report.city = cityInfo.value(QStringLiteral("city")).toString();
    report.weather = today.value(QStringLiteral("type")).toString();
    report.temperature = data.value(QStringLiteral("wendu")).toString();
    report.high = today.value(QStringLiteral("high")).toString();
    report.low = today.value(QStringLiteral("low")).toString();
    report.humidity = data.value(QStringLiteral("shidu")).toString();
    report.wind = QStringLiteral("%1 %2")
                      .arg(today.value(QStringLiteral("fx")).toString(),
                           today.value(QStringLiteral("fl")).toString())
                      .trimmed();
    report.airQuality = data.value(QStringLiteral("quality")).toString();
    report.tip = data.value(QStringLiteral("ganmao")).toString();
    report.updateTime = cityInfo.value(QStringLiteral("updateTime")).toString();

    emit reportReady(report);
}
