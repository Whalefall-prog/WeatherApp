#include "weatherwidget.h"
#include "ui_weatherwidget.h"
#include <QGraphicsOpacityEffect>
#include <QEasingCurve>
#include <QPropertyAnimation>

#include <QFile>
#include <QTextStream>
#include <QMutex>
#include <QDateTime>
#include <QDir>

QStringList NavigationIconPathList = {
    ":/Icon/Icon/Home.png",
    ":/Icon/Icon/Forecast.png",
    ":/Icon/Icon/Air_Quality.png",
    ":/Icon/Icon/Settings.png",
    ":/Icon/Icon/Log.png"
};
QStringList NavigationStrList = {
    "今日天气",
    "7天预报",
    "空气质量",
    "设置",
    "日志"
};
WeatherWidget::WeatherWidget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::WeatherWidget), m_weatherLoader(new Weather_Loading(this))
{
    ui->setupUi(this);

    m_weatherLoader->SearchCity("广州");
    initChart();
    init24HourCard();
    init7DayList();
    initLog();

    ui->m_navList->installEventFilter(this);
    ui->m_navList->viewport()->installEventFilter(this);

    ui->stackedWidget->setCurrentIndex(0);
    for(int i = 0; i < NavigationStrList.count(); i++)
    {
        QIcon Icon(NavigationIconPathList[i]);
        QListWidgetItem* item = new QListWidgetItem(Icon, NavigationStrList[i]);
        ui->m_navList->addItem(item);
    }
    ui->m_navList->setIconSize(QSize(30, 30));


    for(int i = 0; i < ui->stackedWidget->count(); i++)
    {
        initFadePage(ui->stackedWidget->widget(i));
    }


    connect(ui->btnLocate, &QPushButton::clicked, this, [=](){
        m_weatherLoader->PositioningCity();
    });
    connect(ui->m_navList, &QListWidget::currentRowChanged, this, &WeatherWidget::stackFadeSwitch);
    connect(ui->toolBtnSearch, &QToolButton::clicked, this, [=](){
        if(ui->editSearch->text().isEmpty())
        {
            return;
        }
        QString SearchCityName = ui->editSearch->text().trimmed();
        RefreshCity = SearchCityName;
        m_weatherLoader->SearchCity(SearchCityName);
        ui->editSearch->clear();
    });
    connect(m_weatherLoader, &Weather_Loading::onLoadSuccess, this, &WeatherWidget::updataUI);
    connect(m_weatherLoader, &Weather_Loading::onLoadFailed, this, &WeatherWidget::RequestError);
}

WeatherWidget::~WeatherWidget()
{
    delete ui;
}

void WeatherWidget::stackFadeSwitch(int targetIndex)
{
    if (m_isAnimation)
    {
        return;
    }

    const int currIdx = ui->stackedWidget->currentIndex();
    if (currIdx == targetIndex)
    {
        return;
    }

    QWidget* newPage = ui->stackedWidget->widget(targetIndex);
    QGraphicsOpacityEffect* newEff = qobject_cast<QGraphicsOpacityEffect*>(newPage->graphicsEffect());

    if (!newEff)
    {
        ui->stackedWidget->setCurrentWidget(newPage);
        return;
    }

    m_isAnimation = true;

    newEff->setOpacity(0.0);
    ui->stackedWidget->setCurrentWidget(newPage);

    QPropertyAnimation* aniIn = new QPropertyAnimation(newEff, "opacity", this);
    aniIn->setDuration(300);
    aniIn->setEasingCurve(QEasingCurve::OutCubic);
    aniIn->setStartValue(0.0);
    aniIn->setEndValue(1.0);

    connect(aniIn, &QPropertyAnimation::finished, this, [this, newEff, aniIn]() {
        newEff->setOpacity(1.0);
        m_isAnimation = false;
        aniIn->deleteLater();
    });

    aniIn->start();
}

void WeatherWidget::updataUI(const QString &CityName, WeatherReqType ReqType, const QVariantMap &weatherData)
{
    RefreshCity = CityName;
    switch (ReqType) {
        case WeatherReqType::ReqNow:
        {
            ui->labelCity->setText(CityName);
            ui->labelTemp->setText(weatherData["temp"].toString() + "℃");
            ui->labelWeatherDesc->setText(weatherData["text"].toString());
            updataIcon_QLabel(ui->labelMainIcon, weatherData["icon"].toInt(), ReqType);
            ui->HumidityNum->setText(weatherData["humidity"].toString() + "%");
            ui->WindPowerNum->setText(weatherData["windScale"].toString() + "级");
            ui->VisibilityNum->setText(weatherData["vis"].toString() + "km");
            break;
        }
        case WeatherReqType::Req24Hour:
        {
            updataChart(TempChart, weatherData, ReqType);
            break;
        }
        case WeatherReqType::Req7Day:
        {
            double UVI = weatherData["0"].toStringList()[6].toDouble();
            ui->UltravioletRaysNum->setText(UVI <= 2.0 && UVI >=0.0 ? "低": UVI <= 5.0 ? "中": UVI <= 7.0 ? "高": UVI <= 10 ? "很高": "极高");
            updata7Day_List(weatherData);
            updataChart(Temp7DayChart, weatherData, ReqType);
            break;
        }
        case WeatherReqType::ReqAQI24Hour:
        {
            updataChart(AQIChart, weatherData, ReqType);
            break;
        }
        case WeatherReqType::ReqAQINow:
        {
            ui->labelAQINum->setText(weatherData["AQINum"].toString());
            ui->labelAQILevel->setText(weatherData["AQILevel"].toString());
            ui->labelPM2Num->setText(weatherData["pm2p5"].toString());
            ui->labelPM10Num->setText(weatherData["pm10"].toString());
            ui->labelO3Num->setText(weatherData["o3"].toString());
            ui->labelNO2Num->setText(weatherData["no2"].toString());
            break;
        }
        default:
            break;
    }
}

void WeatherWidget::RequestError(WeatherReqType ReqType, const QString &err)
{
    QString typeName;
    switch (ReqType) {
    case WeatherReqType::ReqCity:
        typeName = "搜索城市 请求";
        break;
    case WeatherReqType::ReqNow:
        typeName = "今日天气 请求";
        break;
    case WeatherReqType::ReqPositioningCity:
        typeName = "定位 请求";
        break;
    case WeatherReqType::Req24Hour:
        typeName = "24小时天气预报 请求";
        break;
    case WeatherReqType::Req7Day:
        typeName = "7天天气预报 请求";
        break;
    case WeatherReqType::ReqAQINow:
        typeName = "今日AQI 请求";
        break;
    case WeatherReqType::ReqAQI24Hour:
        typeName = "24小时AQI预报 请求";
        break;
    default:
        typeName = "未知";
        break;
    }

    static QMutex mutex;
    QMutexLocker locker(&mutex);

    const QString logPath = QCoreApplication::applicationDirPath() + "/weather_error.log";
    constexpr qint64 kMaxSize = 5 * 1024 * 1024;

    QFile file(logPath);
    QIODevice::OpenMode mode = QIODevice::WriteOnly | QIODevice::Text;

    if (QFile::exists(logPath)) {
        // 存在：太大就清空，否则追加
        if (QFileInfo(logPath).size() > kMaxSize)
            mode |= QIODevice::Truncate;
        else
            mode |= QIODevice::Append;
    } else {
        // 不存在：WriteOnly 会自动创建
        mode |= QIODevice::Truncate;
    }

    if (file.open(mode)) {
        QTextStream out(&file);
        out << QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss.zzz")
            << " [ERROR] [" << typeName << "] " << err << "\n";
    }
    QString ErrLog = QString("[WeatherError] %1: %2").arg(typeName, err);
    ui->plainTextEditLog->appendPlainText(ErrLog);
    qWarning() << "[WeatherError]" << typeName << err;
}

bool WeatherWidget::eventFilter(QObject *watched, QEvent *event)
{
    if (m_isAnimation)
    {
        const bool isNav = (watched == ui->m_navList) || (watched == ui->m_navList->viewport());
        if (isNav)
        {
            switch (event->type())
            {
            case QEvent::MouseButtonPress:
            case QEvent::MouseButtonRelease:
            case QEvent::MouseButtonDblClick:
            case QEvent::MouseMove:
            case QEvent::KeyPress:
            case QEvent::KeyRelease:
            case QEvent::Wheel:
                return true;
            default:
                break;
            }
        }
    }
    return QWidget::eventFilter(watched, event);
}

void WeatherWidget::initFadePage(QWidget *page)
{
    QGraphicsOpacityEffect* eff = new QGraphicsOpacityEffect(page);
    eff->setOpacity(1.0);
    page->setGraphicsEffect(eff);
}

void WeatherWidget::initChart()
{
    // AQI图表
    AQIChart = new QChart();
    AQIChart->setBackgroundBrush(QBrush(QColor(0x1f, 0x1f, 0x1f)));
    AQIChart->legend()->setVisible(false);

    QFont AQItitleFont;
    AQItitleFont.setPointSize(14);
    AQItitleFont.setBold(true);
    AQIChart->setTitleFont(AQItitleFont);
    AQIChart->setTitle("24小时空气质量趋势");
    AQIChart->setTitleBrush(QBrush(QColor("white")));
    AQIChart->setMargins(QMargins(0, 0, 0, 0));

    AQIChartNum = new QLineSeries(this);
    AQIChartNum->setPointsVisible(true);
    AQIChart->addSeries(AQIChartNum);

    AQIChartX = new QCategoryAxis(this);
    AQIChartX->setLabelsColor(QColor("white"));
    AQIChartX->setGridLineVisible(false);
    AQIChartX->setLabelsPosition(QCategoryAxis::AxisLabelsPositionOnValue);

    AQIChartY = new QValueAxis(this);
    AQIChartY->setLabelsColor(QColor("white"));
    // Y轴主网格：虚线
    QPen AQIpenY(QColor(220, 220, 220), 1, Qt::DashLine);
    AQIChartY->setGridLineVisible(true);
    AQIChartY->setGridLinePen(AQIpenY);


    AQIChart->addAxis(AQIChartX, Qt::AlignBottom);
    AQIChart->addAxis(AQIChartY, Qt::AlignLeft);
    AQIChartNum->attachAxis(AQIChartX);
    AQIChartNum->attachAxis(AQIChartY);
    // 构造函数
    AQIQArea = new QAreaSeries(AQIChartNum);

    QLinearGradient AQIgrad(0, 0, 0, 1);
    AQIgrad.setCoordinateMode(QGradient::ObjectBoundingMode);
    // 顶部：亮蓝色，半透明
    AQIgrad.setColorAt(0.0, QColor(40, 160, 255, 180));
    // 底部：同蓝色，alpha=0 完全透明
    AQIgrad.setColorAt(1.0, QColor(40, 160, 255, 0));

    AQIQArea->setBrush(AQIgrad);
    AQIQArea->setPen(QPen(Qt::transparent));

    AQIChart->addSeries(AQIQArea);
    // 绑定轴
    AQIQArea->attachAxis(AQIChartX);
    AQIQArea->attachAxis(AQIChartY);

    AQIChartView = new QChartView(AQIChart);
    AQIChartView->setRenderHint(QPainter::Antialiasing);
    AQIChartView->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    QVBoxLayout* AQIChartLayout = new QVBoxLayout(ui->widgetMainChartAqi24);
    AQIChartLayout->setContentsMargins(0, 0, 0, 0);
    AQIChartLayout->setSpacing(0);
    AQIChartLayout->addWidget(AQIChartView);

    // Temp图表
    TempChart = new QChart();
    TempChart->setBackgroundBrush(QBrush(QColor(0x1f, 0x1f, 0x1f)));
    TempChart->legend()->setVisible(false);

    QFont TemptitleFont;
    TemptitleFont.setPointSize(14);
    TemptitleFont.setBold(true);
    TempChart->setTitleFont(TemptitleFont);
    TempChart->setTitle("温度趋势");
    TempChart->setTitleBrush(QBrush(QColor("white")));
    TempChart->setMargins(QMargins(0, 0, 0, 0));

    TempChartNum = new QLineSeries(this);
    TempChartNum->setPointsVisible(true);
    TempChart->addSeries(TempChartNum);

    TempChartX = new QCategoryAxis(this);
    TempChartX->setLabelsColor(QColor("white"));
    TempChartX->setGridLineVisible(false);
    TempChartX->setLabelsPosition(QCategoryAxis::AxisLabelsPositionOnValue);

    TempChartY = new QValueAxis(this);
    TempChartY->setLabelsColor(QColor("white"));
    // Y轴主网格：虚线
    QPen TemppenY(QColor(220, 220, 220), 1, Qt::DashLine);
    TempChartY->setGridLineVisible(true);
    TempChartY->setGridLinePen(TemppenY);


    TempChart->addAxis(TempChartX, Qt::AlignBottom);
    TempChart->addAxis(TempChartY, Qt::AlignLeft);
    TempChartNum->attachAxis(TempChartX);
    TempChartNum->attachAxis(TempChartY);
    // 构造函数
    TempQArea = new QAreaSeries(TempChartNum);

    QLinearGradient Tempgrad(0, 0, 0, 1);
    Tempgrad.setCoordinateMode(QGradient::ObjectBoundingMode);
    // 顶部：亮蓝色，半透明
    Tempgrad.setColorAt(0.0, QColor(40, 160, 255, 180));
    // 底部：同蓝色，alpha=0 完全透明
    Tempgrad.setColorAt(1.0, QColor(40, 160, 255, 0));

    TempQArea->setBrush(Tempgrad);
    TempQArea->setPen(QPen(Qt::transparent));

    TempChart->addSeries(TempQArea);
    // 绑定轴
    TempQArea->attachAxis(TempChartX);
    TempQArea->attachAxis(TempChartY);

    TempChartView = new QChartView(TempChart);

    TempChartView->setRenderHint(QPainter::Antialiasing);
    TempChartView->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    QVBoxLayout* TempChartLayout = new QVBoxLayout(ui->widgetTempTrend);
    TempChartLayout->setContentsMargins(0, 0, 0, 0);
    TempChartLayout->setSpacing(0);
    TempChartLayout->addWidget(TempChartView);


    // Temp7Day 图表
    Temp7DayChart = new QChart();
    Temp7DayChart->setBackgroundBrush(QBrush(QColor(0x1f, 0x1f, 0x1f)));
    Temp7DayChart->legend()->setVisible(false);

    QFont Temp7DayTitleFont;
    Temp7DayTitleFont.setPointSize(14);
    Temp7DayTitleFont.setBold(true);
    Temp7DayChart->setTitleFont(Temp7DayTitleFont);
    Temp7DayChart->setTitle("近7天温度区间");
    Temp7DayChart->setTitleBrush(QBrush(QColor("white")));
    Temp7DayChart->setMargins(QMargins(0, 0, 0, 0));

    // 最高温曲线
    Temp7DayMaxNum = new QLineSeries(this);
    Temp7DayMaxNum->setPointsVisible(true);
    Temp7DayChart->addSeries(Temp7DayMaxNum);

    // 最低温曲线（QAreaSeries 构造区间必须有上下两条线）
    Temp7DayMinNum = new QLineSeries(this);
    Temp7DayMinNum->setPointsVisible(true);
    Temp7DayChart->addSeries(Temp7DayMinNum);

    // 坐标轴
    Temp7DayChartX = new QCategoryAxis(this);
    Temp7DayChartX->setLabelsColor(QColor("white"));
    Temp7DayChartX->setGridLineVisible(false);
    Temp7DayChartX->setLabelsPosition(QCategoryAxis::AxisLabelsPositionOnValue);

    Temp7DayChartY = new QValueAxis(this);
    Temp7DayChartY->setLabelsColor(QColor("white"));
    // Y轴主网格：虚线
    QPen Temp7DayPenY(QColor(220, 220, 220), 1, Qt::DashLine);
    Temp7DayChartY->setGridLineVisible(true);
    Temp7DayChartY->setGridLinePen(Temp7DayPenY);

    Temp7DayChart->addAxis(Temp7DayChartX, Qt::AlignBottom);
    Temp7DayChart->addAxis(Temp7DayChartY, Qt::AlignLeft);

    Temp7DayMaxNum->attachAxis(Temp7DayChartX);
    Temp7DayMaxNum->attachAxis(Temp7DayChartY);
    Temp7DayMinNum->attachAxis(Temp7DayChartX);
    Temp7DayMinNum->attachAxis(Temp7DayChartY);

    // 高温区间：最高温曲线 ~ 最低温曲线
    MaxTempQArea = new QAreaSeries(Temp7DayMaxNum, Temp7DayMinNum);

    QLinearGradient TempMaxGrad(0, 0, 0, 1);
    TempMaxGrad.setCoordinateMode(QGradient::ObjectBoundingMode);
    // 顶部：暖橙色，半透明
    TempMaxGrad.setColorAt(0.0, QColor(255, 120, 40, 180));
    // 底部：同色，alpha=0 完全透明
    TempMaxGrad.setColorAt(1.0, QColor(255, 120, 40, 0));

    MaxTempQArea->setBrush(TempMaxGrad);
    MaxTempQArea->setPen(QPen(Qt::transparent));
    Temp7DayChart->addSeries(MaxTempQArea);
    MaxTempQArea->attachAxis(Temp7DayChartX);
    MaxTempQArea->attachAxis(Temp7DayChartY);

    // 低温区间：最低温曲线 ~ Y轴底部
    MinTempQArea = new QAreaSeries(Temp7DayMinNum);

    QLinearGradient TempMinGrad(0, 0, 0, 1);
    TempMinGrad.setCoordinateMode(QGradient::ObjectBoundingMode);
    // 顶部：亮蓝色，半透明
    TempMinGrad.setColorAt(0.0, QColor(40, 160, 255, 180));
    // 底部：同蓝色，alpha=0 完全透明
    TempMinGrad.setColorAt(1.0, QColor(40, 160, 255, 0));

    MinTempQArea->setBrush(TempMinGrad);
    MinTempQArea->setPen(QPen(Qt::transparent));
    Temp7DayChart->addSeries(MinTempQArea);
    MinTempQArea->attachAxis(Temp7DayChartX);
    MinTempQArea->attachAxis(Temp7DayChartY);

    // 视图
    Temp7DayChartView = new QChartView(Temp7DayChart);
    Temp7DayChartView->setRenderHint(QPainter::Antialiasing);
    Temp7DayChartView->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    QVBoxLayout* Temp7DayChartLayout = new QVBoxLayout(ui->widgetMain7DayTemp);
    Temp7DayChartLayout->setContentsMargins(0, 0, 0, 0);
    Temp7DayChartLayout->setSpacing(0);
    Temp7DayChartLayout->addWidget(Temp7DayChartView);
}

void WeatherWidget::init24HourCard()
{
    QWidget *contents = ui->hourScroll->widget();
    if (!contents) {
        contents = new QWidget;
        ui->hourScroll->setWidget(contents);
    }

    // 防止重复调用导致布局叠加和内存泄漏
    if (QLayout *oldLayout = contents->layout()) {
        while (QLayoutItem *item = oldLayout->takeAt(0)) {
            if (QWidget *w = item->widget()) w->deleteLater();
            delete item;
        }
        delete oldLayout;
    }
    Weather24hourRefs.clear();

    // 重新创建布局
    QHBoxLayout *hLayout = new QHBoxLayout(contents);
    hLayout->setContentsMargins(3, 3, 3, 3);
    hLayout->setSpacing(7);
    hLayout->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);

    for (int i = 0; i < 24; i++) {
        Weather24HourCardRefs refs;

        // 创建卡片本体
        refs.card = new QWidget(contents);
        refs.card->setFixedWidth(202);
        refs.card->setFixedHeight(110);
        refs.card->setStyleSheet("background-color: #2f2f2f; border-radius: 15px;");

        QVBoxLayout *cardLayout = new QVBoxLayout(refs.card);
        cardLayout->setContentsMargins(4, 8, 4, 8);

        // 创建内部的 Label
        refs.lblHour = new QLabel(QString("--:--"));
        refs.lblHour->setStyleSheet("font-size: 15px; color: white; font-weight: bold;");
        refs.lblHour->setAlignment(Qt::AlignCenter);

        refs.lblIcon = new QLabel;
        refs.lblIcon->setText("☀️");
        refs.lblIcon->setAlignment(Qt::AlignCenter);

        refs.lblTemp = new QLabel("--℃");
        refs.lblTemp->setStyleSheet("font-size: 20px; color: white; font-weight: bold;");
        refs.lblTemp->setAlignment(Qt::AlignCenter);

        // 添加到卡片布局
        cardLayout->addWidget(refs.lblHour);
        cardLayout->addWidget(refs.lblIcon);
        cardLayout->addWidget(refs.lblTemp);

        // 比例索引（0:时间, 1:图标, 2:温度）
        cardLayout->setStretch(0, 1);
        cardLayout->setStretch(1, 3);
        cardLayout->setStretch(2, 1);

        hLayout->addWidget(refs.card);

        Weather24hourRefs.append(refs);
    }

    ui->hourScroll->setWidgetResizable(true);
    ui->hourScroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    ui->hourScroll->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    ui->hourScroll->setFrameShape(QFrame::NoFrame);

    ui->hourScroll->setStyleSheet(R"(
        QScrollBar:horizontal {
            border: none;
            background: transparent;
            height: 7px;
            margin: 0px 0px 0px 0px;
        }
        QScrollBar::handle:horizontal {
            background: #666666;
            border-radius: 3px;
            min-width: 30px;
        }
        QScrollBar::handle:horizontal:hover {
            background: #888888;
        }
        QScrollBar::add-line:horizontal, QScrollBar::sub-line:horizontal {
            border: none;
            background: none;
            width: 0px;
        }
        QScrollBar::add-page:horizontal, QScrollBar::sub-page:horizontal {
            background: none;
        }
    )");
}

void WeatherWidget::init7DayList()
{
    for(int i = 0; i < 7; i++)
    {
        QIcon icon(IdToIcon[100]);
        QString ListItemStr = QString("--\t早上:--\t晚上:--\t--℃/--℃");
        QListWidgetItem* item = new QListWidgetItem(icon, ListItemStr);
        item->setForeground(QBrush(Qt::white));
        ui->listWidgetForecast->addItem(item);
    }
    ui->listWidgetForecast->setIconSize(QSize(50, 50));
    ui->listWidgetForecast->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    ui->listWidgetForecast->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    ui->listWidgetForecast->setFrameShape(QFrame::NoFrame);
    ui->listWidgetForecast->setStyleSheet(R"(
        QListWidget {
            background-color: rgb(31, 31, 31);
            border-radius: 10px;
            font-size: 17px;
            font-weight: bold;
            border: none;
        }
        /* 垂直滚动条整体 */
        QScrollBar:vertical {
            width: 8px;
            background: transparent;
            margin: 0px;
        }
        /* 滑块 */
        QScrollBar::handle:vertical {
            background: rgba(255,255,255,0.25);
            border-radius: 4px;
            min-height: 15px;
        }
        /* 悬浮滑块 */
        QScrollBar::handle:vertical:hover {
            background: rgba(255,255,255,0.45);
        }
        /* 按下滑块 */
        QScrollBar::handle:vertical:pressed {
            background: rgba(255,255,255,0.6);
        }
        /* 上下空白区域 */
        QScrollBar::sub-page:vertical, QScrollBar::add-page:vertical {
            background: transparent;
        }
        /* 上下箭头隐藏 */
        QScrollBar::sub-line:vertical, QScrollBar::add-line:vertical {
            height: 0px;
            background: transparent;
        }
    )");
}

void WeatherWidget::initLog()
{
    QString header =QString("# WeatherApp 错误日志\n| 创建时间: %1\n| 时区: %2\n| 编码: UTF-8\n| 上限: 5MB（超限自动重建）\n# 格式: 时间戳 [级别] [请求类型] 错误信息\n| 示例: 2026-11-29 12:00:00.000 [ERROR] [今日天气 请求] timeout\n")
            .arg(QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss.zzz"),
            QString::fromUtf8(QTimeZone::systemTimeZoneId())
        );
    ui->plainTextEditLog->appendPlainText(header);
}

void WeatherWidget::updataIcon_QLabel(QLabel *label, int icon, WeatherReqType ReqType)
{
    switch (ReqType) {
    case WeatherReqType::ReqNow:
    {
        if(IdToIcon.contains(icon))
        {
            QPixmap pixmap(IdToIcon[icon]);
            label->setPixmap(pixmap);
        }
        else
        {
            QPixmap pixmap(IdToIcon[icon - 50]);
            label->setPixmap(pixmap);
        }
        break;
    }
    case WeatherReqType::Req24Hour:
    {
        if(IdToIcon.contains(icon))
        {
            QPixmap pixmap(IdToIcon[icon]);
            QPixmap scaledPix = pixmap.scaled(QSize(50, 50), Qt::KeepAspectRatio, Qt::SmoothTransformation);
            label->setPixmap(scaledPix);
        }
        else
        {
            QPixmap pixmap(IdToIcon[icon - 50]);
            QPixmap scaledPix = pixmap.scaled(QSize(50, 50), Qt::KeepAspectRatio, Qt::SmoothTransformation);
            label->setPixmap(scaledPix);
        }
        break;
    }
    default:
        break;
    }

}

void WeatherWidget::updata7Day_List(const QVariantMap &weatherData)
{
    // listWidgetForecast
    for(int i = 0; i < 7; i++)
    {
        QString key = QString("%1").arg(i);
        QStringList DataList = weatherData[key].toStringList();
        QString ListItemStr = QString("%1\t早上:%2\t晚上:%3\t%4℃/%5℃").arg(
            DataList[0],
            DataList[4],
            DataList[5],
            DataList[1],
            DataList[2]
        );
        int IconId = DataList[3].toInt();
        QIcon icon(IdToIcon[IconId]);
        QListWidgetItem* item = ui->listWidgetForecast->item(i);
        item->setIcon(icon);
        item->setText(ListItemStr);
    }
}

void WeatherWidget::updataChart(const QChart *chart, const QVariantMap &weatherData, WeatherReqType ReqType)
{
    switch (ReqType) {
    case WeatherReqType::ReqAQI24Hour:
    {
        // 清理旧数据
        const QStringList labels = AQIChartX->categoriesLabels();
        for (const QString &label : labels) {
            AQIChartX->remove(label);
        }
        AQIChartNum->clear();

        QList<QPointF> dataPoints;
        int minVal = 9999;
        int maxVal = -1;

        // 统一遍历 0~23 小时
        for(int i = 0; i < 24; i++)
        {
            QString key = QString("%1").arg(i);
            if (!weatherData.contains(key)) continue;

            QStringList item = weatherData[key].toStringList();
            if (item.size() < 2) continue;

            QString timeStr = item[0];
            int val = item[1].toInt();

            if(val < minVal) minVal = val;
            if(val > maxVal) maxVal = val;

            if (i % 4 == 0) {
                AQIChartX->append(QString("%1时").arg(timeStr.left(2)), i);
                dataPoints.append(QPointF(i, val));
            }
        }
        AQIChartNum->replace(dataPoints);

        // 设置坐标轴范围
        AQIChartX->setMin(0);
        AQIChartX->setMax(21);

        // 防止如果没取到数据导致 min/max 异常
        if (minVal == 9999) { minVal = 0; maxVal = 100; }
        AQIChartY->setMin(qMax(0, minVal - 5));
        AQIChartY->setMax(maxVal + 5);

        AQIChart->setMargins(QMargins(0, 0, 0, 0));
        break;
    }
    case WeatherReqType::Req24Hour:
    {
        const QStringList labels = TempChartX->categoriesLabels();
        for (const QString &label : labels) {
            TempChartX->remove(label);
        }
        TempChartNum->clear();

        QList<QPointF> dataPoints;
        int minVal = 9999;
        int maxVal = -9999;

        for(int i = 0; i < 24; i++)
        {
            QString key = QString("%1").arg(i);
            if (!weatherData.contains(key)) continue;

            QStringList item = weatherData[key].toStringList();
            if (item.size() < 4) continue;

            QString timeStr = item[0];
            QString text = item[3];
            int val = item[2].toInt();
            int icon = item[1].toInt();

            if (i < Weather24hourRefs.count()) {
                Weather24hourRefs[i].lblHour->setText(timeStr);
                updataIcon_QLabel(Weather24hourRefs[i].lblIcon, icon, ReqType);
                Weather24hourRefs[i].lblTemp->setText(QString("%1℃").arg(val));
            }

            if(val < minVal) minVal = val;
            if(val > maxVal) maxVal = val;

            if (i % 4 == 0) {
                TempChartX->append(QString("%1时").arg(timeStr.left(2)), i);
                dataPoints.append(QPointF(i, val));
            }
        }
        QString MaxMinTemp = QString("最高 %1℃ / 最低 %2℃").arg(maxVal).arg(minVal);
        ui->labelMAXMINTemp->setText(MaxMinTemp);
        TempChartNum->replace(dataPoints);

        TempChartX->setMin(0);
        TempChartX->setMax(21);

        TempChartY->setMin(minVal - 5);
        TempChartY->setMax(maxVal + 5);
        TempChart->setMargins(QMargins(0, 0, 0, 0));
        break;
    }
    case WeatherReqType::Req7Day:
    {
        // 清理旧数据
        const QStringList labels = Temp7DayChartX->categoriesLabels();
        for (const QString &label : labels) {
            Temp7DayChartX->remove(label);
        }
        Temp7DayMaxNum->clear();
        Temp7DayMinNum->clear();

        QList<QPointF> maxPoints;
        QList<QPointF> minPoints;
        int minVal = 9999;
        int maxVal = -9999;

        // 统一遍历 0~6 天
        for (int i = 0; i < 7; i++)
        {
            QString key = QString("%1").arg(i);
            if (!weatherData.contains(key)) continue;

            QStringList item = weatherData[key].toStringList();
            if (item.size() < 6) continue;

            QString dateStr = item[0];
            int maxT = item[1].toInt();
            int minT = item[2].toInt();

            if (minT < minVal) minVal = minT;
            if (maxT > maxVal) maxVal = maxT;

            Temp7DayChartX->append(dateStr, i);
            maxPoints.append(QPointF(i, maxT));
            minPoints.append(QPointF(i, minT));
        }

        Temp7DayMaxNum->replace(maxPoints);
        Temp7DayMinNum->replace(minPoints);

        Temp7DayChartX->setMin(0);
        Temp7DayChartX->setMax(6.1);

        if (minVal == 9999) { minVal = 0; maxVal = 100; }

        Temp7DayChartY->setMin(minVal - 5);
        Temp7DayChartY->setMax(maxVal + 5);

        Temp7DayChart->setMargins(QMargins(0, 0, 0, 0));
        break;
    }
    default:
        break;
    }
}

void WeatherWidget::on_btnRefresh_clicked()
{
    if(!RefreshCity.isEmpty())
    {
        m_weatherLoader->SearchCity(RefreshCity);
    }
}

