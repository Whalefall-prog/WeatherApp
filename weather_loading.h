#ifndef WEATHER_LOADING_H
#define WEATHER_LOADING_H

#include <QObject>
#include <QNetworkAccessManager>
#include <QVariantMap>

enum class WeatherReqType
{
    ReqPositioningCity,
    ReqCity,
    ReqNow,
    Req24Hour,
    Req7Day,
    ReqAQINow,
    ReqAQI24Hour
};
Q_DECLARE_METATYPE(WeatherReqType)
class Weather_Loading : public QObject
{
    Q_OBJECT
public:
    explicit Weather_Loading(QObject *parent = nullptr);

    void SearchCity(const QString &City);
    void PositioningCity();

    void requestNow(const QString &CityName, const QString &Citylat, const QString &Citylon);
    void request7Day(const QString &CityName, const QString &Citylat, const QString &Citylon);
    void request24Hour(const QString &CityName, const QString &Citylat, const QString &Citylon);

    void requestAQINow(const QString &CityName, const QString &Citylat, const QString &Citylon);
    void requestAQI24Hour(const QString &CityName, const QString &Citylat, const QString &Citylon);

    void SendRequest(const QString &CityName, const QUrl &url, WeatherReqType reqType);

    void WeatherData_Handling(const QJsonObject &data, const QString &CityName, WeatherReqType ReqType);

signals:
    void onLoadSuccess(const QString &CityName, WeatherReqType ReqType, const QVariantMap &weatherData);
    void onLoadFailed(WeatherReqType ReqType, const QString &err);
private:
    QNetworkAccessManager* manager = nullptr;

    QString API_Host = ""; // 填入和风天气的API_Host
    QByteArray API_KEY = ""; // 填入和风天气的API_KEY

    QString SearchCityAPI_Path = "/geo/v2/city/lookup";
    int SearchCity_Number = 1;
    QString CityRange = "cn";

    QString CityNowWeatherAPI_Path = "/v7/weather/now";

    QString City24HourWeatherAPI_Path = "/v7/weather/24h";

    QString City7DayWeatherAPI_Path = "/v7/weather/7d";

    QString CityAQINow_WeatherAPI_Path = "/airquality/v1/current";

    QString CityAQI24Hour_WeatherAPI_Path = "/airquality/v1/hourly";

    QString PositioningHost = "https://ip.czl.net/api/query";
};

#endif // WEATHER_LOADING_H
