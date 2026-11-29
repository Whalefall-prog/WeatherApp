#include "weather_loading.h"
#include <QNetworkRequest>
#include <QNetworkReply>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QUrlQuery>
#include <QDate>
#include <QLocale>

Weather_Loading::Weather_Loading(QObject *parent)
    : QObject{parent}, manager(new QNetworkAccessManager(this))
{}

void Weather_Loading::SearchCity(const QString &City)
{
    QUrl url(API_Host + SearchCityAPI_Path);
    QUrlQuery query;
    query.addQueryItem("location", City);
    query.addQueryItem("range", CityRange);
    query.addQueryItem("number", QString::number(SearchCity_Number));
    query.addQueryItem("lang", "zh");
    url.setQuery(query);

    QNetworkRequest request(url);
    request.setRawHeader("X-QW-Api-Key", API_KEY);
    request.setRawHeader("accept", "application/json");

    QNetworkReply* reply = manager->get(request);
    connect(reply, &QNetworkReply::finished, this, [this, reply](){
        if (reply->error() != QNetworkReply::NoError)
        {
            emit onLoadFailed(WeatherReqType::ReqCity, QString("网络请求失败：%1").arg(reply->errorString()));
            reply->deleteLater();
            return;
        }

        QJsonDocument SearchCityJson = QJsonDocument::fromJson(reply->readAll());
        if (!SearchCityJson.isObject())
        {
            emit onLoadFailed(WeatherReqType::ReqCity, "JSON解析失败");
            reply->deleteLater();
            return;
        }
        QJsonObject root = SearchCityJson.object();
        QString code = root.value("code").toString();
        if(code != "200")
        {
            QString errMsg = "发生错误: ";
            if(code == "400")
                errMsg += "错误的参数;缺失参数;没有查询到地点信息或不支持的位置;数据暂时不可用";
            else if(code == "401")
                errMsg += "身份认证失败";
            else if(code == "403")
                errMsg += "没有足够的可用额度;帐号内有逾期未支付的账单;帐号被冻结等";
            else if(code == "404")
                errMsg += "输入了错误的路径或错误的路径参数";
            else if(code == "405")
                errMsg += "使用了GET以外的方法请求API";
            else if(code == "429")
                errMsg += "短时间内请求过多";
            else
                errMsg += "服务发生了未知故障";
            emit onLoadFailed(WeatherReqType::ReqCity, errMsg);
            reply->deleteLater();
            return;
        }
        QJsonArray CityArr = root.value("location").toArray();
        if(CityArr.isEmpty())
        {
            emit onLoadFailed(WeatherReqType::ReqCity, "未找到城市");
            reply->deleteLater();
            return;
        }
        QJsonObject firstCity = CityArr.at(0).toObject();
        QString CityName = firstCity.value("name").toString();
        QString Citylat = firstCity.value("lat").toString();
        QString Citylon = firstCity.value("lon").toString();
        requestNow(CityName, Citylon, Citylat);
        request24Hour(CityName, Citylon, Citylat);
        request7Day(CityName, Citylon, Citylat);
        requestAQI24Hour(CityName, Citylat, Citylon);
        requestAQINow(CityName, Citylat, Citylon);
        reply->deleteLater();
    });
}

void Weather_Loading::PositioningCity()
{
    QUrl url(PositioningHost);
    QNetworkRequest request(url);
    QNetworkReply* reply = manager->get(request);
    connect(reply, &QNetworkReply::finished, this, [=](){
        if (reply->error() != QNetworkReply::NoError)
        {
            emit onLoadFailed(WeatherReqType::ReqPositioningCity, QString("网络请求失败：%1").arg(reply->errorString()));
            reply->deleteLater();
            return;
        }

        QJsonDocument RequestJson = QJsonDocument::fromJson(reply->readAll());
        if (!RequestJson.isObject())
        {
            emit onLoadFailed(WeatherReqType::ReqPositioningCity, "JSON解析失败");
            reply->deleteLater();
            return;
        }
        QJsonObject root = RequestJson.object();
        int code = root.value("code").toInt();
        if(code != 200)
        {
            QString errMsg = "发生错误: ";
            if(code == 400)
                errMsg += "错误的参数;缺失参数;没有查询到地点信息或不支持的位置;数据暂时不可用";
            else if(code == 401)
                errMsg += "身份认证失败";
            else if(code == 403)
                errMsg += "没有足够的可用额度;帐号内有逾期未支付的账单;帐号被冻结等";
            else if(code == 404)
                errMsg += "输入了错误的路径或错误的路径参数";
            else if(code == 405)
                errMsg += "使用了GET以外的方法请求API";
            else if(code == 429)
                errMsg += "短时间内请求过多";
            else
                errMsg += "服务发生了未知故障";
            emit onLoadFailed(WeatherReqType::ReqPositioningCity, errMsg);
            reply->deleteLater();
            return;
        }
        QJsonObject data = root.value("data").toObject();
        QString city = data.value("city").toString();
        SearchCity(city);
        reply->deleteLater();
    });
}

void Weather_Loading::requestNow(const QString &CityName, const QString &Citylat, const QString &Citylon)
{
    QUrl url(API_Host + CityNowWeatherAPI_Path);
    QUrlQuery query;
    query.addQueryItem("location", Citylat + "," + Citylon);
    query.addQueryItem("lang", "zh");
    url.setQuery(query);
    SendRequest(CityName, url, WeatherReqType::ReqNow);
}

void Weather_Loading::request7Day(const QString &CityName, const QString &Citylat, const QString &Citylon)
{
    QUrl url(API_Host + City7DayWeatherAPI_Path);
    QUrlQuery query;
    query.addQueryItem("location", Citylat + "," + Citylon);
    query.addQueryItem("lang", "zh");
    url.setQuery(query);
    SendRequest(CityName, url, WeatherReqType::Req7Day);
}

void Weather_Loading::request24Hour(const QString &CityName, const QString &Citylat, const QString &Citylon)
{
    QUrl url(API_Host + City24HourWeatherAPI_Path);
    QUrlQuery query;
    query.addQueryItem("location", Citylat + "," + Citylon);
    query.addQueryItem("lang", "zh");
    url.setQuery(query);
    SendRequest(CityName, url, WeatherReqType::Req24Hour);
}

void Weather_Loading::requestAQINow(const QString &CityName, const QString &Citylat, const QString &Citylon)
{
    QString Url = QString("%1%2/%3/%4").arg(
        API_Host,
        CityAQINow_WeatherAPI_Path,
        QString::fromLatin1(QUrl::toPercentEncoding(Citylat)),
        QString::fromLatin1(QUrl::toPercentEncoding(Citylon))
        );
    QUrl url(Url);
    QUrlQuery query;
    query.addQueryItem("lang", "zh");
    url.setQuery(query);
    SendRequest(CityName, url, WeatherReqType::ReqAQINow);
}

void Weather_Loading::requestAQI24Hour(const QString &CityName, const QString &Citylat, const QString &Citylon)
{
    QString Url = QString("%1%2/%3/%4").arg(
        API_Host,
        CityAQI24Hour_WeatherAPI_Path,
        QString::fromLatin1(QUrl::toPercentEncoding(Citylat)),
        QString::fromLatin1(QUrl::toPercentEncoding(Citylon))
        );
    QUrl url(Url);
    QUrlQuery query;
    query.addQueryItem("lang", "zh");
    url.setQuery(query);
    SendRequest(CityName, url, WeatherReqType::ReqAQI24Hour);
}

void Weather_Loading::SendRequest(const QString &CityName, const QUrl &url, WeatherReqType reqType)
{
    QNetworkRequest request(url);
    request.setRawHeader("X-QW-Api-Key", API_KEY);
    request.setRawHeader("accept", "application/json");

    QNetworkReply* reply = manager->get(request);
    connect(reply, &QNetworkReply::finished, this, [=](){
        if (reply->error() != QNetworkReply::NoError)
        {
            emit onLoadFailed(reqType, QString("网络请求失败：%1").arg(reply->errorString()));
            reply->deleteLater();
            return;
        }

        QJsonDocument RequestJson = QJsonDocument::fromJson(reply->readAll());
        if (!RequestJson.isObject())
        {
            emit onLoadFailed(reqType, "JSON解析失败");
            reply->deleteLater();
            return;
        }
        QJsonObject root = RequestJson.object();
        if(reqType == WeatherReqType::ReqNow || reqType == WeatherReqType::Req24Hour || reqType == WeatherReqType::Req7Day)
        {
            QString code = root.value("code").toString();
            if(code != "200")
            {
                QString errMsg = "发生错误: ";
                if(code == "400")
                    errMsg += "错误的参数;缺失参数;没有查询到地点信息或不支持的位置;数据暂时不可用";
                else if(code == "401")
                    errMsg += "身份认证失败";
                else if(code == "403")
                    errMsg += "没有足够的可用额度;帐号内有逾期未支付的账单;帐号被冻结等";
                else if(code == "404")
                    errMsg += "输入了错误的路径或错误的路径参数";
                else if(code == "405")
                    errMsg += "使用了GET以外的方法请求API";
                else if(code == "429")
                    errMsg += "短时间内请求过多";
                else
                    errMsg += "服务发生了未知故障";
                emit onLoadFailed(reqType, errMsg);
                reply->deleteLater();
                return;
            }
        }
        WeatherData_Handling(root, CityName, reqType);
        reply->deleteLater();
    });
}

void Weather_Loading::WeatherData_Handling(const QJsonObject &data, const QString &CityName, WeatherReqType reqType)
{
    QVariantMap outData;
    switch (reqType) {
    case WeatherReqType::ReqNow:
    {
        QJsonObject nowObj = data["now"].toObject();
        outData["temp"] = nowObj["temp"].toString();
        outData["icon"] = nowObj["icon"].toString();
        outData["text"] = nowObj["text"].toString();
        outData["windScale"] = nowObj["windScale"].toString();
        outData["humidity"] = nowObj["humidity"].toString();
        outData["vis"] = nowObj["vis"].toString();
        break;
    }
    case WeatherReqType::Req24Hour:
    {
        QJsonArray Weather24HourArr = data.value("hourly").toArray();
        for(int i = 0; i < 24; i++)
        {
            QString numStr = QString("%1").arg(i);
            QJsonObject item = Weather24HourArr.at(i).toObject();
            QString hourly = item["fxTime"].toString().mid(11, 5);
            QString temp = item["temp"].toString();
            QString icon = item["icon"].toString();
            QString text = item["text"].toString();

            QStringList Weather24HourData;
            Weather24HourData << hourly << icon << temp << text;
            outData[numStr] = Weather24HourData;
        }
        break;
    }
    case WeatherReqType::Req7Day:
    {
        QJsonArray Weather7DayArr = data.value("daily").toArray();
        for(int i = 0; i < 7; i++)
        {
            QString numStr = QString("%1").arg(i);
            QJsonObject item = Weather7DayArr.at(i).toObject();
            int d = QDate::fromString(item["fxDate"].toString(), Qt::ISODate).dayOfWeek();
            QLocale zh(QLocale::Chinese);
            QString day = zh.dayName(d, QLocale::ShortFormat);
            QString MaxTemp = item["tempMax"].toString();
            QString MinTemp = item["tempMin"].toString();
            QString icon = item["iconDay"].toString();
            QString textDay = item["textDay"].toString();
            QString textNight = item["textNight"].toString();
            QString uvIndex = item["uvIndex"].toString();

            QStringList Weather7DayData;
            Weather7DayData << day << MaxTemp << MinTemp << icon << textDay << textNight << uvIndex;
            outData[numStr] = Weather7DayData;
        }
        break;
    }
    case WeatherReqType::ReqAQI24Hour:
    {
        QJsonArray AQI24HourArr = data.value("hours").toArray();
        for(int i = 0; i < 24; i++)
        {
            QString numStr = QString("%1").arg(i);
            QJsonObject item = AQI24HourArr.at(i).toObject();
            QString hour = item["forecastTime"].toString().mid(11, 2);
            QJsonObject AQINumObject = item["indexes"].toArray().at(0).toObject();
            QString AQINum = AQINumObject["aqiDisplay"].toString();

            QStringList ChartData;
            ChartData << hour << AQINum;
            outData[numStr] = ChartData;
        }
        break;
    }
    case WeatherReqType::ReqAQINow:
    {
        QJsonArray AQIArr = data.value("indexes").toArray();
        QJsonObject AQI = AQIArr.at(0).toObject();
        outData["AQINum"] = AQI["aqiDisplay"].toString();
        outData["AQILevel"] = AQI["category"].toString();

        QJsonArray PollutantsArr = data.value("pollutants").toArray();
        for(int i = 0; i < 4; i++)
        {
            QJsonObject item = PollutantsArr.at(i).toObject();
            outData[item["code"].toString()] = item["concentration"].toObject()["value"].toDouble();
        }
        break;
    }
    default:
        break;
    }
    emit onLoadSuccess(CityName, reqType, outData);
}
