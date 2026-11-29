#ifndef WEATHERWIDGET_H
#define WEATHERWIDGET_H

#include <QWidget>
#include "weather_loading.h"
#include <QChart>
#include <QChartView>
#include <QLineSeries>
#include <QCategoryAxis>
#include <QValueAxis>
#include <QAreaSeries>
#include <QLabel>
#include <QHash>

QT_BEGIN_NAMESPACE
namespace Ui {
class WeatherWidget;
}
QT_END_NAMESPACE

struct Weather24HourCardRefs {
    QWidget* card;
    QLabel* lblHour;
    QLabel* lblIcon;
    QLabel* lblTemp;
};

class WeatherWidget : public QWidget
{
    Q_OBJECT

public:
    explicit WeatherWidget(QWidget *parent = nullptr);
    ~WeatherWidget() override;

private slots:
    void stackFadeSwitch(int targetIndex);
    void updataUI(const QString &CityName, WeatherReqType ReqType, const QVariantMap &weatherData);
    void RequestError(WeatherReqType ReqType, const QString &err);

    // QObject interface
    void on_btnRefresh_clicked();

public:
    virtual bool eventFilter(QObject *watched, QEvent *event) override;

private:
    Ui::WeatherWidget *ui;
    Weather_Loading* m_weatherLoader = nullptr;
    bool m_isAnimation = false;
    QString RefreshCity = "";

    QChart* AQIChart = nullptr;
    QChartView* AQIChartView = nullptr;
    QLineSeries* AQIChartNum = nullptr;
    QCategoryAxis* AQIChartX = nullptr;
    QValueAxis* AQIChartY = nullptr;
    QAreaSeries* AQIQArea = nullptr;

    QChart* TempChart = nullptr;
    QChartView* TempChartView = nullptr;
    QLineSeries* TempChartNum = nullptr;
    QCategoryAxis* TempChartX = nullptr;
    QValueAxis* TempChartY = nullptr;
    QAreaSeries* TempQArea = nullptr;

    QChart* Temp7DayChart = nullptr;
    QChartView* Temp7DayChartView = nullptr;
    QLineSeries* Temp7DayMaxNum = nullptr;
    QLineSeries* Temp7DayMinNum = nullptr;
    QCategoryAxis* Temp7DayChartX = nullptr;
    QValueAxis* Temp7DayChartY = nullptr;
    QAreaSeries* MaxTempQArea = nullptr;
    QAreaSeries* MinTempQArea = nullptr;

    QHash<int, QString> IdToIcon = {
        {100, ":/WeatherIcon/WeatherIcon/Sunny.png"},
        {101, ":/WeatherIcon/WeatherIcon/Cloudy.png"},
        {102, ":/WeatherIcon/WeatherIcon/Partly_Cloudy.png"},
        {103, ":/WeatherIcon/WeatherIcon/Sunny_Partly_Cloudy.png"},
        {104, ":/WeatherIcon/WeatherIcon/Gloomy.png"},
        {300, ":/WeatherIcon/WeatherIcon/Showers.png"},
        {301, ":/WeatherIcon/WeatherIcon/Heavy_Shower.png"},
        {302, ":/WeatherIcon/WeatherIcon/Thunder_Showers.png"},
        {303, ":/WeatherIcon/WeatherIcon/Heavy_Thunderstorm.png"},
        {304, ":/WeatherIcon/WeatherIcon/Thunder_Showers_With_Hail.png"},
        {305, ":/WeatherIcon/WeatherIcon/Light_Rain.png"},
        {306, ":/WeatherIcon/WeatherIcon/Moderate_Rain.png"},
        {307, ":/WeatherIcon/WeatherIcon/Heavy_Rain.png"},
        {308, ":/WeatherIcon/WeatherIcon/Extreme_Rainfall.png"},
        {309, ":/WeatherIcon/WeatherIcon/Drizzle.png"},
        {310, ":/WeatherIcon/WeatherIcon/Torrential_Rain.png"},
        {311, ":/WeatherIcon/WeatherIcon/Torrential_Rain.png"},
        {312, ":/WeatherIcon/WeatherIcon/Torrential_Rain.png"},
        {313, ":/WeatherIcon/WeatherIcon/Freezing_Rain.png"},
        {314, ":/WeatherIcon/WeatherIcon/Light_Rain.png"},
        {315, ":/WeatherIcon/WeatherIcon/Moderate_Rain.png"},
        {316, ":/WeatherIcon/WeatherIcon/Heavy_Rain.png"},
        {317, ":/WeatherIcon/WeatherIcon/Extreme_Rainfall.png"},
        {318, ":/WeatherIcon/WeatherIcon/Extreme_Rainfall.png"},
        {399, ":/WeatherIcon/WeatherIcon/Moderate_Rain.png"},
        {400, ":/WeatherIcon/WeatherIcon/Light_Snow.png"},
        {401, ":/WeatherIcon/WeatherIcon/Moderate_Snow.png"},
        {402, ":/WeatherIcon/WeatherIcon/Heavy_Snow.png"},
        {403, ":/WeatherIcon/WeatherIcon/Heavy_Snow.png"},
        {404, ":/WeatherIcon/WeatherIcon/Rain_And_Snow.png"},
        {405, ":/WeatherIcon/WeatherIcon/Rain_And_Snow.png"},
        {406, ":/WeatherIcon/WeatherIcon/Rain_And_Snow.png"},
        {407, ":/WeatherIcon/WeatherIcon/Snow_Showers.png"},
        {408, ":/WeatherIcon/WeatherIcon/Light_Snow.png"},
        {409, ":/WeatherIcon/WeatherIcon/Moderate_Snow.png"},
        {410, ":/WeatherIcon/WeatherIcon/Heavy_Snow.png"},
        {499, ":/WeatherIcon/WeatherIcon/Moderate_Snow.png"},
        {500, ":/WeatherIcon/WeatherIcon/Light_Fog.png"},
        {501, ":/WeatherIcon/WeatherIcon/Fog.png"},
        {502, ":/WeatherIcon/WeatherIcon/Haze.png"},
        {503, ":/WeatherIcon/WeatherIcon/Blowing_Sand.png"},
        {504, ":/WeatherIcon/WeatherIcon/Dust.png"},
        {507, ":/WeatherIcon/WeatherIcon/Sandstorm.png"},
        {508, ":/WeatherIcon/WeatherIcon/Severe_Sandstorm.png"},
        {509, ":/WeatherIcon/WeatherIcon/Thick_Fog.png"},
        {510, ":/WeatherIcon/WeatherIcon/Thick_Fog.png"},
        {511, ":/WeatherIcon/WeatherIcon/Moderate_Haze.png"},
        {512, ":/WeatherIcon/WeatherIcon/Heavy_Haze.png"},
        {513, ":/WeatherIcon/WeatherIcon/Severe_Haze.png"},
        {514, ":/WeatherIcon/WeatherIcon/Thick_Fog.png"},
        {515, ":/WeatherIcon/WeatherIcon/Thick_Fog.png"},
        {900, ":/WeatherIcon/WeatherIcon/Hot.png"},
        {901, ":/WeatherIcon/WeatherIcon/Cold.png"},
        {999, ":/WeatherIcon/WeatherIcon/Unknown.png"},
    };
    QVector<Weather24HourCardRefs> Weather24hourRefs;

    void initFadePage(QWidget* page);
    void initChart();
    void init24HourCard();
    void init7DayList();
    void initLog();
    void updataIcon_QLabel(QLabel* label, int icon, WeatherReqType ReqType);
    void updata7Day_List(const QVariantMap &weatherData);
    void updataChart(const QChart* chart, const QVariantMap &weatherData, WeatherReqType ReqType);
};
#endif // WEATHERWIDGET_H
