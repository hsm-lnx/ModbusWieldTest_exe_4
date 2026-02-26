#include "discwidget.h"
#include <QDebug>

DiscWidget::DiscWidget(QWidget *parent)
    : QWidget(parent), m_selectedRegion(0) // 添加成员变量初始化
{
    // 设置大小策略为扩展，使控件能够填充父容器
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
}

DiscWidget::~DiscWidget()
{
}

void DiscWidget::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true); // 抗锯齿

    // 获取控件中心和半径
    QPoint center = rect().center();
    int radius = qMin(width(), height()) / 2 - 10;

    // 绘制圆盘背景
    painter.setBrush(Qt::white); // 设置为白色背景
    painter.drawEllipse(center, radius, radius);

    // 定义16个区域的颜色数组
    QColor colors[] = {
        QColor(255, 99, 71),   // 番茄红 (区域1)
        QColor(255, 140, 0),   // 暗橙 (区域2)
        QColor(184, 134, 11),  // 暗金色 (替换区域3的金色)
        QColor(173, 255, 47),  // 绿黄色 (区域4)
        QColor(60, 179, 113),  // 森林绿 (区域5)
        QColor(0, 191, 255),   // 深天蓝 (区域6)
        QColor(70, 130, 180),  // 钢蓝 (区域7)
        QColor(138, 43, 226),  // 蓝紫色 (区域8)
        QColor(255, 0, 0),     // 纯红 (区域9)
        QColor(255, 105, 180), // 热粉红 (区域10)
        QColor(128, 0, 128),   // 紫色 (区域11)
        QColor(75, 0, 130),    // 靛蓝色 (区域12)
        QColor(0, 0, 255),     // 纯蓝 (区域13)
        QColor(0, 255, 0),     // 纯绿 (区域14)
        QColor(139, 69, 19),   // 深棕色 (替换区域15的浅黄色)
        QColor(255, 165, 0)    // 橙色 (区域16)
    };

    QPainterPath path;

    // 在绘制区域前设置画笔颜色为白色
    painter.setPen(Qt::white);
    
    // 绘制16个区域
    // 区域1: 45-90°
    path.moveTo(center);
    path.arcTo(center.x() - radius, center.y() - radius, radius * 2, radius * 2, 45, 45);
    painter.setBrush(m_selectedRegion == 1 ? Qt::gray : colors[0]);
    painter.drawPath(path);
    // 绘制区域编号
    painter.setPen(Qt::white); // 改为白色字
    painter.setFont(QFont("Arial", 10, QFont::Bold));
    double angle1 = 67.5; // 区域1中心角度
    int x1 = center.x() + radius * cos(angle1 * M_PI / 180) * 0.85; // 增加系数到0.85向圆外移动
    int y1 = center.y() - radius * sin(angle1 * M_PI / 180) * 0.85;
    painter.drawText(x1 - 5, y1 + 5, "1");

    // 区域2: 0-45°
    path.clear();
    path.moveTo(center);
    path.arcTo(center.x() - radius, center.y() - radius, radius * 2, radius * 2, 0, 45);
    painter.setBrush(m_selectedRegion == 2 ? Qt::gray : colors[1]);
    painter.drawPath(path);
    // 绘制区域编号
    painter.setPen(Qt::white); // 改为白色字
    double angle2 = 22.5; // 区域2中心角度
    int x2 = center.x() + radius * cos(angle2 * M_PI / 180) * 0.85; // 增加系数到0.85向圆外移动
    int y2 = center.y() - radius * sin(angle2 * M_PI / 180) * 0.85;
    painter.drawText(x2 - 5, y2 + 5, "2");

    // 区域3: 340-360°
    path.clear();
    path.moveTo(center);
    path.arcTo(center.x() - radius, center.y() - radius, radius * 2, radius * 2, 340, 20);
    painter.setBrush(m_selectedRegion == 3 ? Qt::gray : colors[2]);
    painter.drawPath(path);
    // 绘制区域编号
    painter.setPen(Qt::white); // 改为白色字
    double angle3 = 350; // 区域3中心角度
    int x3 = center.x() + radius * cos(angle3 * M_PI / 180) * 0.85; // 增加系数到0.85向圆外移动
    int y3 = center.y() - radius * sin(angle3 * M_PI / 180) * 0.85;
    painter.drawText(x3 - 5, y3 + 5, "3");

    // 区域4: 320-340°
    path.clear();
    path.moveTo(center);
    path.arcTo(center.x() - radius, center.y() - radius, radius * 2, radius * 2, 320, 20);
    painter.setBrush(m_selectedRegion == 4 ? Qt::gray : colors[3]);
    painter.drawPath(path);
    // 绘制区域编号
    painter.setPen(Qt::white); // 改为白色字
    double angle4 = 330; // 区域4中心角度
    int x4 = center.x() + radius * cos(angle4 * M_PI / 180) * 0.85; // 增加系数到0.85向圆外移动
    int y4 = center.y() - radius * sin(angle4 * M_PI / 180) * 0.85;
    painter.drawText(x4 - 5, y4 + 5, "4");

    // 区域5: 300-320°
    path.clear();
    path.moveTo(center);
    path.arcTo(center.x() - radius, center.y() - radius, radius * 2, radius * 2, 300, 20);
    painter.setBrush(m_selectedRegion == 5 ? Qt::gray : colors[4]);
    painter.drawPath(path);
    // 绘制区域编号
    painter.setPen(Qt::white); // 改为白色字
    double angle5 = 310; // 区域5中心角度
    int x5 = center.x() + radius * cos(angle5 * M_PI / 180) * 0.85; // 增加系数到0.85向圆外移动
    int y5 = center.y() - radius * sin(angle5 * M_PI / 180) * 0.85;
    painter.drawText(x5 - 5, y5 + 5, "5");

    // 区域6: 290-300°
    path.clear();
    path.moveTo(center);
    path.arcTo(center.x() - radius, center.y() - radius, radius * 2, radius * 2, 290, 10);
    painter.setBrush(m_selectedRegion == 6 ? Qt::gray : colors[5]);
    painter.drawPath(path);
    // 绘制区域编号
    painter.setPen(Qt::white); // 改为白色字
    double angle6 = 295; // 区域6中心角度
    int x6 = center.x() + radius * cos(angle6 * M_PI / 180) * 0.85; // 增加系数到0.85向圆外移动
    int y6 = center.y() - radius * sin(angle6 * M_PI / 180) * 0.85;
    painter.drawText(x6 - 5, y6 + 5, "6");

    // 区域7: 280-290°
    path.clear();
    path.moveTo(center);
    path.arcTo(center.x() - radius, center.y() - radius, radius * 2, radius * 2, 280, 10);
    painter.setBrush(m_selectedRegion == 7 ? Qt::gray : colors[6]);
    painter.drawPath(path);
    // 绘制区域编号
    painter.setPen(Qt::white); // 改为白色字
    double angle7 = 285; // 区域7中心角度
    int x7 = center.x() + radius * cos(angle7 * M_PI / 180) * 0.85; // 增加系数到0.85向圆外移动
    int y7 = center.y() - radius * sin(angle7 * M_PI / 180) * 0.85;
    painter.drawText(x7 - 5, y7 + 5, "7");

    // 区域8: 270-280°
    path.clear();
    path.moveTo(center);
    path.arcTo(center.x() - radius, center.y() - radius, radius * 2, radius * 2, 270, 10);
    painter.setBrush(m_selectedRegion == 8 ? Qt::gray : colors[7]);
    painter.drawPath(path);
    // 绘制区域编号
    painter.setPen(Qt::white); // 改为白色字
    double angle8 = 275; // 区域8中心角度
    int x8 = center.x() + radius * cos(angle8 * M_PI / 180) * 0.85; // 增加系数到0.85向圆外移动
    int y8 = center.y() - radius * sin(angle8 * M_PI / 180) * 0.85;
    painter.drawText(x8 - 5, y8 + 5, "8");

    // 区域9-16: 90-270°对称分布
    // 区域9: 90-135° (与区域1对称)
    path.clear();
    path.moveTo(center);
    path.arcTo(center.x() - radius, center.y() - radius, radius * 2, radius * 2, 90, 45);
    painter.setBrush(m_selectedRegion == 9 ? Qt::gray : colors[8]);
    painter.drawPath(path);
    // 绘制区域编号
    painter.setPen(Qt::white); // 改为白色字
    double angle9 = 112.5; // 区域9中心角度
    int x9 = center.x() + radius * cos(angle9 * M_PI / 180) * 0.85; // 增加系数到0.85向圆外移动
    int y9 = center.y() - radius * sin(angle9 * M_PI / 180) * 0.85;
    painter.drawText(x9 - 5, y9 + 5, "9");

    // 区域10: 135-180° (与区域2对称)
    path.clear();
    path.moveTo(center);
    path.arcTo(center.x() - radius, center.y() - radius, radius * 2, radius * 2, 135, 45);
    painter.setBrush(m_selectedRegion == 10 ? Qt::gray : colors[9]);
    painter.drawPath(path);
    // 绘制区域编号
    painter.setPen(Qt::white); // 改为白色字
    double angle10 = 157.5; // 区域10中心角度
    int x10 = center.x() + radius * cos(angle10 * M_PI / 180) * 0.85; // 增加系数到0.85向圆外移动
    int y10 = center.y() - radius * sin(angle10 * M_PI / 180) * 0.85;
    painter.drawText(x10 - 5, y10 + 5, "10");

    // 区域11: 180-200° (与区域3对称)
    path.clear();
    path.moveTo(center);
    path.arcTo(center.x() - radius, center.y() - radius, radius * 2, radius * 2, 180, 20);
    painter.setBrush(m_selectedRegion == 11 ? Qt::gray : colors[10]);
    painter.drawPath(path);
    // 绘制区域编号
    painter.setPen(Qt::white); // 改为白色字
    double angle11 = 190; // 区域11中心角度
    int x11 = center.x() + radius * cos(angle11 * M_PI / 180) * 0.85; // 增加系数到0.85向圆外移动
    int y11 = center.y() - radius * sin(angle11 * M_PI / 180) * 0.85;
    painter.drawText(x11 - 5, y11 + 5, "11");

    // 区域12: 200-220° (与区域4对称)
    path.clear();
    path.moveTo(center);
    path.arcTo(center.x() - radius, center.y() - radius, radius * 2, radius * 2, 200, 20);
    painter.setBrush(m_selectedRegion == 12 ? Qt::gray : colors[11]);
    painter.drawPath(path);
    // 绘制区域编号
    painter.setPen(Qt::white); // 改为白色字
    double angle12 = 210; // 区域12中心角度
    int x12 = center.x() + radius * cos(angle12 * M_PI / 180) * 0.85; // 增加系数到0.85向圆外移动
    int y12 = center.y() - radius * sin(angle12 * M_PI / 180) * 0.85;
    painter.drawText(x12 - 5, y12 + 5, "12");

    // 区域13: 220-240° (与区域5对称)
    path.clear();
    path.moveTo(center);
    path.arcTo(center.x() - radius, center.y() - radius, radius * 2, radius * 2, 220, 20);
    painter.setBrush(m_selectedRegion == 13 ? Qt::gray : colors[12]);
    painter.drawPath(path);
    // 绘制区域编号
    painter.setPen(Qt::white); // 改为白色字
    double angle13 = 230; // 区域13中心角度
    int x13 = center.x() + radius * cos(angle13 * M_PI / 180) * 0.85; // 增加系数到0.85向圆外移动
    int y13 = center.y() - radius * sin(angle13 * M_PI / 180) * 0.85;
    painter.drawText(x13 - 5, y13 + 5, "13");

    // 区域14: 240-250° (与区域6对称)
    path.clear();
    path.moveTo(center);
    path.arcTo(center.x() - radius, center.y() - radius, radius * 2, radius * 2, 240, 10);
    painter.setBrush(m_selectedRegion == 14 ? Qt::gray : colors[13]);
    painter.drawPath(path);
    // 绘制区域编号
    painter.setPen(Qt::white); // 改为白色字
    double angle14 = 245; // 区域14中心角度
    int x14 = center.x() + radius * cos(angle14 * M_PI / 180) * 0.85; // 增加系数到0.85向圆外移动
    int y14 = center.y() - radius * sin(angle14 * M_PI / 180) * 0.85;
    painter.drawText(x14 - 5, y14 + 5, "14");

    // 区域15: 250-260° (与区域7对称)
    path.clear();
    path.moveTo(center);
    path.arcTo(center.x() - radius, center.y() - radius, radius * 2, radius * 2, 250, 10);
    painter.setBrush(m_selectedRegion == 15 ? Qt::gray : colors[14]);
    painter.drawPath(path);
    // 绘制区域编号
    painter.setPen(Qt::white); // 改为白色字，确保与深色背景的对比度
    double angle15 = 255; // 区域15中心角度
    int x15 = center.x() + radius * cos(angle15 * M_PI / 180) * 0.85; // 保持向圆外移动的位置
    int y15 = center.y() - radius * sin(angle15 * M_PI / 180) * 0.85;
    painter.drawText(x15 - 5, y15 + 5, "15");

    // 区域16: 260-270° (与区域8对称)
    path.clear();
    path.moveTo(center);
    path.arcTo(center.x() - radius, center.y() - radius, radius * 2, radius * 2, 260, 10);
    painter.setBrush(m_selectedRegion == 16 ? Qt::gray : colors[15]);
    painter.drawPath(path);
    // 绘制区域编号
    painter.setPen(Qt::white); // 改为白色字
    double angle16 = 265; // 区域16中心角度
    int x16 = center.x() + radius * cos(angle16 * M_PI / 180) * 0.85; // 增加系数到0.85向圆外移动
    int y16 = center.y() - radius * sin(angle16 * M_PI / 180) * 0.85;
    painter.drawText(x16 - 5, y16 + 5, "16");
}

void DiscWidget::mousePressEvent(QMouseEvent *event)
{
    //LOGDEBUG << "mousePressEvent called";
    if (event->button() == Qt::LeftButton) {
        int region = getClickedRegion(event->pos());
        if (region != 0) {
            // 如果点击的是已选中的区域，则取消选中；否则选中该区域
            if (region == m_selectedRegion) {
                m_selectedRegion = 0; // 取消选中，恢复原色
            } else {
                m_selectedRegion = region; // 更新选中区域
            }
            update(); // 触发重绘
        }
        // 发送对应区域的点击信号
        switch (region) {
        case 1: emit region1Clicked(); break;
        case 2: emit region2Clicked(); break;
        case 3: emit region3Clicked(); break;
        case 4: emit region4Clicked(); break;
        case 5: emit region5Clicked(); break;
        case 6: emit region6Clicked(); break;
        case 7: emit region7Clicked(); break;
        case 8: emit region8Clicked(); break;
        case 9: emit region9Clicked(); break;
        case 10: emit region10Clicked(); break;
        case 11: emit region11Clicked(); break;
        case 12: emit region12Clicked(); break;
        case 13: emit region13Clicked(); break;
        case 14: emit region14Clicked(); break;
        case 15: emit region15Clicked(); break;
        case 16: emit region16Clicked(); break;
        default: break;
        }
    }
    QWidget::mousePressEvent(event);
}

int DiscWidget::getClickedRegion(const QPoint &pos)
{
    QPoint center = rect().center();
    int dx = pos.x() - center.x();
    int dy = pos.y() - center.y();

    // 计算与中心点的距离，如果超出半径则返回0
    double distance = qSqrt(dx * dx + dy * dy);
    int radius = qMin(width(), height()) / 2 - 10;
    if (distance > radius) {
        return 0;
    }

    // 计算角度 - 注意Qt坐标系中y轴向下，需要调整角度计算
    double angle = qAtan2(-dy, dx) * 180 / M_PI; // 这里使用-dy来修正y轴方向
    if (angle < 0) {
        angle += 360;
    }

    // // 添加调试日志
    // LOGDEBUG << "点击位置: (" << pos.x() << ", " << pos.y() << ")";
    // LOGDEBUG << "中心点: (" << center.x() << ", " << center.y() << ")";
    // LOGDEBUG << "dx: " << dx << ", dy: " << dy;
    // LOGDEBUG << "计算角度: " << angle << "°";

    // 判断区域
    if (angle >= 45 && angle < 90) {
        //LOGDEBUG << "返回区域1";
        return 1; // 区域1: 45-90°
    } else if (angle >= 0 && angle < 45) {
        //LOGDEBUG << "返回区域2";
        return 2; // 区域2: 0-45°
    } else if ((angle >= 340 && angle < 360) || angle == 360) {
        //LOGDEBUG << "返回区域3";
        return 3; // 区域3: 340-360°
    } else if (angle >= 320 && angle < 340) {
        //LOGDEBUG << "返回区域4";
        return 4; // 区域4: 320-340°
    } else if (angle >= 300 && angle < 320) {
        //LOGDEBUG << "返回区域5";
        return 5; // 区域5: 300-320°
    } else if (angle >= 290 && angle < 300) {
        //LOGDEBUG << "返回区域6";
        return 6; // 区域6: 290-300°
    } else if (angle >= 280 && angle < 290) {
        //LOGDEBUG << "返回区域7";
        return 7; // 区域7: 280-290°
    } else if (angle >= 270 && angle < 280) {
        //LOGDEBUG << "返回区域8";
        return 8; // 区域8: 270-280°
    } else if (angle >= 90 && angle < 135) {
        //LOGDEBUG << "返回区域9";
        return 9; // 区域9: 90-135°
    } else if (angle >= 135 && angle < 180) {
        //LOGDEBUG << "返回区域10";
        return 10; // 区域10: 135-180°
    } else if (angle >= 180 && angle < 200) {
        //LOGDEBUG << "返回区域11";
        return 11; // 区域11: 180-200°
    } else if (angle >= 200 && angle < 220) {
        //LOGDEBUG << "返回区域12";
        return 12; // 区域12: 200-220°
    } else if (angle >= 220 && angle < 240) {
        //LOGDEBUG << "返回区域13";
        return 13; // 区域13: 220-240°
    } else if (angle >= 240 && angle < 250) {
        //LOGDEBUG << "返回区域14";
        return 14; // 区域14: 240-250°
    } else if (angle >= 250 && angle < 260) {
        //LOGDEBUG << "返回区域15";
        return 15; // 区域15: 250-260°
    } else if (angle >= 260 && angle < 270) {
        //LOGDEBUG << "返回区域16";
        return 16; // 区域16: 260-270°
    }

    return 0;
}

void DiscWidget::resizeEvent(QResizeEvent *event)
{
    //LOGDEBUG << "resizeEvent called";
    QWidget::resizeEvent(event);

    update(); // 触发重绘
}

// 根据角度计算对应的区域
int DiscWidget::getRegionByAngle(float angle)
{
    // 标准化角度到[0, 360)范围
    angle = fmodf(angle, 360.0f);
    if (angle < 0) {
        angle += 360.0f;
    }

    // 判断区域
   if (angle >= 45.0f && angle < 90.0f) {
        return 1; // 区域1: 45-90°
    } else if (angle >= 0.0f && angle < 45.0f) {
        return 2; // 区域2: 0-45°
    } else if ((angle >= 340.0f && angle < 360.0f) || qFuzzyCompare(angle, 360.0f)) {
        return 3; // 区域3: 340-360°
    } else if (angle >= 320.0f && angle < 340.0f) {
        return 4; // 区域4: 320-340°
    } else if (angle >= 300.0f && angle < 320.0f) {
        return 5; // 区域5: 300-320°
    } else if (angle >= 290.0f && angle < 300.0f) {
        return 6; // 区域6: 290-300°
    } else if (angle >= 280.0f && angle < 290.0f) {
        return 7; // 区域7: 280-290°
    } else if (angle >= 270.0f && angle < 280.0f) {
        return 8; // 区域8: 270-280°
    } else if (angle >= 90.0f && angle < 135.0f) {
        return 9; // 区域9: 90-135°
    } else if (angle >= 135.0f && angle < 180.0f) {
        return 10; // 区域10: 135-180°
    } else if (angle >= 180.0f && angle < 200.0f) {
        return 11; // 区域11: 180-200°
    } else if (angle >= 200.0f && angle < 220.0f) {
        return 12; // 区域12: 200-220°
    } else if (angle >= 220.0f && angle < 240.0f) {
        return 13; // 区域13: 220-240°
    } else if (angle >= 240.0f && angle < 250.0f) {
        return 14; // 区域14: 240-250°
    } else if (angle >= 250.0f && angle < 260.0f) {
        return 15; // 区域15: 250-260°
    } else if (angle >= 260.0f && angle < 270.0f) {
        return 16; // 区域16: 260-270°
    }

    return 0; // 默认返回0，表示无效角度
}

// 根据传入的角度更新显示区域
void DiscWidget::updateRegionByAngle(float angle)
{
    int region = getRegionByAngle(angle);
    if (region != 0) {
        m_selectedRegion = region;
        update(); // 触发重绘
    }
}
