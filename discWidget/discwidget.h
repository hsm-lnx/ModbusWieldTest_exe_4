#ifndef DISCWIDGET_H
#define DISCWIDGET_H

#include <QWidget>
#include <QPainter>
#include <QMouseEvent>
#include <QPainterPath>
#define LOGDEBUG qDebug()<<__FILE__<<__LINE__

class DiscWidget : public QWidget
{
    Q_OBJECT

public:
    DiscWidget(QWidget *parent = nullptr);
    ~DiscWidget();
    
    // 新增：根据角度更新显示的方法
    void updateRegionByAngle(float angle);
    // 新增：根据角度计算区域
    int getRegionByAngle(float angle);

signals:
    // 16个区域的点击信号
    void region1Clicked();
    void region2Clicked();
    void region3Clicked();
    void region4Clicked();
    void region5Clicked();
    void region6Clicked();
    void region7Clicked();
    void region8Clicked();
    void region9Clicked();
    void region10Clicked();
    void region11Clicked();
    void region12Clicked();
    void region13Clicked();
    void region14Clicked();
    void region15Clicked();
    void region16Clicked();

protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void resizeEvent(QResizeEvent *event) override; // 添加这行

private:
    // 判断点击位置属于哪个区域
    int getClickedRegion(const QPoint &pos);
    


    
    int m_selectedRegion; // 用于记录选中的区域
};

#endif // DISCWIDGET_H
